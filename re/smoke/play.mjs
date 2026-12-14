import assert from "node:assert/strict";
import { createHash } from "node:crypto";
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

// Rectangles in DOSBox's 640 × 400 framebuffer. Hash the stable RGB pixels
// away from the character, cursor and animated torch or water when possible.
const checkpoints = {
  "core-logo": [[220, 136, 120, 40], "8af9f480ea55e9b15bb728ba97f32d09cb2d4e530f99d6d057cb7109c2635476"],
  "title": [[60, 90, 100, 24], "083709d30d221430d2412a49048e511fe6710899d7b806a2a77d6d00dc9a4e70"],
  "cell": [[440, 65, 120, 32], "011e6591291570d33f4b370c0be28f8d200810bc14d579cbce01850e05e1d134"],
  "action-bar": [[328, 13, 39, 23], "f017dafc079758e4b5b958b4edd6c4fcf7684d169d97fd98b2825410b17e03e6"],
  "key-dropped": [[284, 302, 16, 14], "5a97c8ac3900c945b8b0939e60768ca9619e51dbf991e440b05121e2d1bd3229"],
  "chains-released": [[253, 196, 27, 19], "833c0cd02e4bc911a6d936ec465c803793c96df59d8d843f05d8a3689508bd87"],
  "wall-open": [[447, 259, 13, 22], "66d08eee23243f4108c7efe65658b9e814e229991a8b21e160a9cbfb29edd3e9"],
  "door-open": [[128, 186, 22, 29], "c9bcfa6da3aed4fd17561addf08e0f5bbbc5251017ca2cab4cc24d15f5daeb5d"],
  "corridor": [[440, 65, 120, 32], "ffe039a6d5fc6cc1c085acd421bb6388e815972ab2fce6aeba62d189e4cb67da"],
};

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

function rgbPixels(frame) {
  if (frame.channels === 3) return frame.pixels;
  const rgb = Buffer.alloc(frame.width * frame.height * 3);
  for (let source = 0, target = 0; source < frame.pixels.length; source += 4, target += 3) {
    frame.pixels.copy(rgb, target, source, source + 3);
  }
  return rgb;
}

function matches(frame, [[x, y, width, height], digest]) {
  if (frame?.width !== 640 || frame.height !== 400) return false;
  const pixels = rgbPixels(frame);
  const hash = createHash("sha256");
  for (let row = y; row < y + height; row++) {
    const start = (row * frame.width + x) * 3;
    hash.update(pixels.subarray(start, start + width * 3));
  }
  return hash.digest("hex") === digest;
}

function highlightedColumn(frame) {
  if (frame?.width !== 640 || frame.height !== 400) return undefined;
  const pixels = rgbPixels(frame);
  for (let column = 0; column < 10; column++) {
    // The top edge of the selected icon flashes a saturated primary color.
    const start = (6 * frame.width + column * 64 + 6) * 3;
    const [red, green, blue] = pixels.subarray(start, start + 3);
    const high = Math.max(red, green, blue);
    if (!high || red + green + blue !== high) continue;
    let offset = start + 3;
    const end = start + 52 * 3;
    while (offset < end && pixels[offset] === red && pixels[offset + 1] === green && pixels[offset + 2] === blue) {
      offset += 3;
    }
    if (offset === end) return column;
  }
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
    await see("core-logo", 12000);
    await press("Back");
    await see("title", 45000);
    await press("Select");
    await see("cell", 100000);
    audio = soundtrack.dungeon;

    await press("Keyboard");
    await press("Back");
    await see("action-bar");
    await choose(4); // Talk
    await choose(1); // Help
    await see("key-dropped", 20000);
    await sleep(750);

    await press("Back");
    await choose(1); // Get
    await choose(0); // Key
    await press("Back");
    await choose(2); // Use
    await choose(0); // Unlock
    await choose(0); // Inventory
    await choose(0); // Key
    await choose(1); // Shackles
    await see("chains-released");
    await sleep(2600);

    await press("Right", 1250);
    await press("Right", 650);
    await press("Up", 650);
    await press("Back");
    await choose(2); // Use
    await choose(2); // Push or pull
    await choose(1); // Wall
    await see("wall-open");
    await sleep(850);

    await press("Back");
    await choose(1); // Get
    await choose(0); // Paperclip
    await press("Left", 3200);
    await press("Up", 650);
    await press("Back");
    await choose(2); // Use
    await choose(0); // Unlock
    await choose(0); // Inventory
    await choose(1); // Paperclip
    await choose(1); // Cell door
    await see("door-open");
    await sleep(800);

    await press("Left", 840);
    await press("Up", 1300);
    await see("corridor");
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
