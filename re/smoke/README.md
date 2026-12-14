# DOS gameplay smoke test

Run the test with an explicit DOS executable path. The game directory is read-only. The supplied `DATA` and Sound Blaster configuration and the selected executable go into the emulator's disposable in-memory filesystem. The emulator writes no files back to `game/`.

```sh
node re/smoke/play.mjs game/CURSE.EXE
node re/smoke/play.mjs re/work/build/CURSE.EXE
```

The runner uses Node and the `emulators` package from js-dos. The tested version is 8.5.3. It can use the copy already installed under the neighboring `elvira1` project. Set `ENCHANTIA_EMULATORS` to the installed package directory or its `dist/emulators.js` if using a different installation. The script runs with fixed 16,000 DOSBox cycles, VGA-only graphics and Sound Blaster 16 sound.

The test checks the Core logo, title, starting cell and icon bar, then uses keyboard input to free the character, open the broken part of the wall, pick up the paperclip and enter the guard corridor. The VGA checkpoints compare RGB digests of small regions in the 640 × 400 framebuffer. The test also checks for nonzero audio before and after the first room appears. [PC manual](https://www.mocagh.org/miscgame/enchantia-manual.pdf#page=5) · [Dungeon walkthrough](https://gamefaqs.gamespot.com/pc/564679-curse-of-enchantia/faqs/51539)

Each run leaves a `report.json`, framebuffer snapshots and a DOSBox log under `re/work/smoke/run-*/`. The command exits with a nonzero status when any checkpoint or sound check fails. The byte-for-byte reconstruction check uses the separate executable comparison.

## WebAssembly and native tests

Run `npm run test:game` from the project root with the original installation available. It builds the WebAssembly engine, runs the shared [route](route.mjs) in Node, then runs the Rust tests including the entrance sweep. It needs no DOSBox or browser. The Node test normalizes the frame to DOSBox's doubled RGB565 pixels for comparison. Timing is in simulation ticks, with extra settling time after icon choices.

## Optional browser test

Start `npm run dev` and, in a second terminal, run `npm run build && npm run preview`. With Playwright and its Chromium browser installed, pass the two local server ports in that order. For example, if the ports are 5173 and 4173, run

```sh
node re/smoke/browser.cjs 5173 4173
```

Set `ENCHANTIA_PLAYWRIGHT` to an absolute Playwright package directory and `CHROMIUM_PATH` to a browser executable if needed. This test opens the viewer's Play link, loads the originals through Vite and the static directory picker, skips the intro, opens the action bar, exercises the toolbar, reloads and compares the restored icon strip. It also checks touch input on a mobile viewport. Captures go under `re/work/browser/`.
