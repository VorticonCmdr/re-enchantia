import { createHash } from "node:crypto";
import assert from "node:assert/strict";
import { checkpoints, rgbPixels, matches, highlightedColumn, playRoute } from "./route.mjs";
import { mkdir, mkdtemp, readdir, readFile, writeFile } from "node:fs/promises";
import { createRequire } from "node:module";
import { dirname, join, relative, resolve } from "node:path";
import { fileURLToPath } from "node:url";
import { setTimeout as sleep } from "node:timers/promises";

const root = fileURLToPath(new URL("../../", import.meta.url));
const game = join(root, "game");
const work = join(root, "re/work/smoke");
const require = createRequire(import.meta.url);
const keys = { Back: 256, Select: 257, Right: 262, Left: 263, Up: 265, Keyboard: 75 };

function emulator() {
  const override = process.env.ENCHANTIA_EMULATORS;
  let bundle;
  if (override) {
    bundle = require.resolve(resolve(override));
  } else {
    try {
      bundle = require.resolve("emulators");
    } catch (error) {
      if (error.code !== "MODULE_NOT_FOUND") throw error;
      const sibling = join(root, "../elvira1/node_modules/emulators");
      try {
        bundle = require.resolve(sibling);
      } catch (missing) {
        if (missing.code !== "MODULE_NOT_FOUND") throw missing;
        throw new Error("Set ENCHANTIA_EMULATORS to an installed emulators package (tested with 8.5.3)");
      }
    }
  }
  require(bundle);
  const emulators = globalThis.emulators;
  assert.equal(typeof emulators?.dosboxNode, "function", "The emulators package must support DOSBox in Node");
  emulators.pathPrefix = dirname(bundle);
  return emulators;
}

async function openGame(emulators, exeBytes) {
  const config = await readFile(join(game, "sb16/CURSE.CFG"));
  const entries = await readdir(join(game, "DATA"), { withFileTypes: true });
  const data = await Promise.all(entries.filter((entry) => entry.isFile() && !entry.name.startsWith("."))
    .map(async ({ name }) => ({ path: `DATA/${name}`, contents: await readFile(join(game, "DATA", name)) })));
  return emulators.dosboxNode([{
    dosboxConf: `[dosbox]
machine=vgaonly
[cpu]
cycles=fixed 16000
[sblaster]
sbtype=sb16
[autoexec]
mount c .
c:
curse
`,
    jsdosConf: { version: "8.0" },
  }, { path: "CURSE.EXE", contents: exeBytes }, { path: "CURSE.CFG", contents: config }, ...data]);
}

async function screenshot(directory, label, frame) {
  const header = Buffer.from(`P6\n${frame.width} ${frame.height}\n255\n`);
  await writeFile(join(directory, `${label}.ppm`), Buffer.concat([header, rgbPixels(frame)]));
}

async function smoke(ci, directory, report) {
  const events = ci.events();
  let frame;
  const soundtrack = { intro: { activeSamples: 0, peak: 0 }, dungeon: { activeSamples: 0, peak: 0 } };
  let audio = soundtrack.intro;
  const started = Date.now();
  const log = [];
  events.onStdout((message) => log.push(message));
  events.onMessage((type, ...messages) => log.push(`${type} ${messages.join(" ")}`));
  events.onFrame((rgb, rgba) => {
    const pixels = rgb ?? rgba;
    if (pixels) frame = { width: ci.width(), height: ci.height(), pixels: Buffer.from(pixels), channels: rgb ? 3 : 4 };
  });
  events.onSoundPush((samples) => {
    for (const sample of samples) {
      const amplitude = Math.abs(sample);
      if (amplitude > 0.0001) audio.activeSamples++;
      audio.peak = Math.max(audio.peak, amplitude);
    }
  });

  async function see(label, timeout = 12000) {
    const deadline = Date.now() + timeout;
    while (!matches(frame, checkpoints[label])) {
      if (Date.now() >= deadline) throw new Error(`Timed out waiting for ${label}`);
      await sleep(50);
    }
    await screenshot(directory, label, frame);
    report.checkpoints.push({ label, elapsedMs: Date.now() - started });
    console.log(`PASS ${label}`);
  }

  async function press(key, hold = 100, settle = 120) {
    ci.sendKeyEvent(keys[key], true);
    await sleep(hold);
    ci.sendKeyEvent(keys[key], false);
    await sleep(settle);
  }

  async function selectedColumn() {
    for (let attempt = 0; attempt < 30; attempt++) {
      const current = highlightedColumn(frame);
      if (current !== undefined) return current;
      await sleep(50);
    }
    throw new Error("The keyboard icon bar has no highlighted column");
  }

  async function choose(column) {
    for (let attempt = 0; attempt < 12; attempt++) {
      const current = await selectedColumn();
      if (current === column) {
        await press("Select", 100, 450);
        return;
      }
      await press(current < column ? "Right" : "Left");
    }
    throw new Error(`Could not select icon column ${column + 1}`);
  }

  try {
    await playRoute({ see, press, choose, sleep, dungeon: () => { audio = soundtrack.dungeon } });
    for (const [phase, signal] of Object.entries(soundtrack)) {
      assert(signal.activeSamples >= 256, `Expected nonzero Sound Blaster samples in ${phase}`);
      console.log(`PASS ${phase} audio (${signal.activeSamples} nonzero samples)`);
    }
  } catch (error) {
    if (frame) await screenshot(directory, "last-frame", frame);
    throw error;
  } finally {
    report.audio = { sampleRate: ci.soundFrequency(), ...soundtrack };
    await ci.exit();
    await writeFile(join(directory, "dosbox.log"), log.join("\n") + "\n");
  }
}

async function main() {
  if (process.argv.length !== 3) throw new Error("Usage: node re/smoke/play.mjs PATH_TO_CURSE.EXE");
  const candidate = resolve(process.argv[2]);
  const exeBytes = await readFile(candidate);
  assert(exeBytes.subarray(0, 2).equals(Buffer.from("MZ")), "Expected an MZ executable");
  const emulators = emulator();
  await mkdir(work, { recursive: true });
  const directory = await mkdtemp(join(work, "run-"));
  console.log(`Artifacts ${relative(root, directory)}`);
  const report = {
    candidate, sha256: createHash("sha256").update(exeBytes).digest("hex"),
    emulator: emulators.version, checkpoints: [],
  };
  try {
    const ci = await openGame(emulators, exeBytes);
    await smoke(ci, directory, report);
    report.status = "PASS";
  } catch (error) {
    report.status = "FAIL";
    report.error = error.message;
    throw error;
  } finally {
    await writeFile(join(directory, "report.json"), JSON.stringify(report, null, 2) + "\n");
  }
}

main().catch((error) => {
  console.error(error.message);
  process.exitCode = 1;
});
