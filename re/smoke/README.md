# DOS gameplay smoke test

Run the test with an explicit DOS executable path. The game directory is read-only. The supplied `DATA` and Sound Blaster configuration and the selected executable go into the emulator's disposable in-memory filesystem. The emulator writes no files back to `game/`.

```sh
node re/smoke/play.mjs game/CURSE.EXE
node re/smoke/play.mjs re/work/build/CURSE.EXE
```

The runner uses Node and the `emulators` package from js-dos. The tested version is 8.5.3. It can use the copy already installed under the neighboring `elvira1` project. Set `ENCHANTIA_EMULATORS` to the installed package directory or its `dist/emulators.js` if using a different installation. The script runs with fixed 16,000 DOSBox cycles, VGA-only graphics and Sound Blaster 16 sound.

The test checks the Core logo, title, starting cell and icon bar, then uses keyboard input to free the character, open the broken part of the wall, pick up the paperclip and enter the guard corridor. The VGA checkpoints compare RGB digests of small regions in the 640 × 400 framebuffer. The test also checks for nonzero audio before and after the first room appears. [PC manual](https://www.mocagh.org/miscgame/enchantia-manual.pdf#page=5) · [Dungeon walkthrough](https://gamefaqs.gamespot.com/pc/564679-curse-of-enchantia/faqs/51539)

Each run leaves a `report.json`, framebuffer snapshots and a DOSBox log under `re/work/smoke/run-*/`. The command exits with a nonzero status when any checkpoint or sound check fails. The byte-for-byte reconstruction check uses the separate executable comparison.
