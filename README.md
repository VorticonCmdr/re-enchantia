# Enchantia Asset Explorer and Game Player

Explore or play the DOS edition of *Curse of Enchantia* (Core Design, 1992). [Asset Explorer](https://vorticoncmdr.github.io/re-enchantia/) and [Game Player](https://vorticoncmdr.github.io/re-enchantia/game.html) read the original binary files in memory. Neither writes to the game directory.

Bring your own copy of the game. On GitHub Pages, choose the installation folder containing `CURSE.EXE` and `DATA`. The browser reads the files locally.

## Run on a trusted LAN

Use Node.js 22.12 or newer, npm and stable Rust with Cargo and rustup. From this directory run

```sh
rustup target add wasm32-unknown-unknown
npm ci
npm run dev
```

Open the Local address Vite prints, or the Network address on a second device. The development server binds to all interfaces. Anyone who can reach it can request the original files. Keep this server on a trusted network.

Place the original installation under `game/` and restart Vite after adding files. The explorer can use `DATA/` alone for most assets. The game requires all 192 [data files](engine/data-files.txt) and the supported 111,606-byte `CURSE.EXE`. The player verifies its SHA-256 against [the reconstruction manifest](re/manifest.json) and reads its data tables. No disc image, setup utility or DOS installation is needed.

## Play

Select **Play** in the explorer, or visit `/game.html`. The first screen comes from the game's title routine. Press **Play game** to watch the intro or **Skip intro** once it starts to go straight to the cell.

| Control | Action |
| --- | --- |
| Arrow keys | Move or highlight an icon |
| Enter | Select an action, object or target |
| Esc or X | Open the action bar or back out. Use X if the browser reserves Esc for fullscreen |
| M / K | Switch to mouse or keyboard control. Left-click to walk or select, right-click for actions |
| Space / F | Pause or resume / toggle fullscreen |
| F5 / F9 | Save or load the browser checkpoint |
| ? | Open controls and pause play |

The toolbar has volume, mute, ½×, 1× and 2× speed, restart and fullscreen. Speed also changes audio pitch. Switching tabs or leaving the window pauses play. Touchscreens get a directional pad and Actions and Select buttons.

**Save** replaces the single browser checkpoint. The floppy-disk icon in the original action bar offers separate named slots. Press Esc on the title screen to load a slot. The player stores both kinds of saves in IndexedDB for the current browser and site address. A different hostname or port has separate saves. Clearing site data removes them. When picking a local folder the player can read an existing `CURSE.SAV` if no browser slots exist.

See [the Rust runtime guide](docs/player.md) for the assembly translation, desktop integration and test coverage.

## Browse the collection

- Start in Maps. Open a card for its full image, source dimensions, palette and related files. The gallery crops long scenes to fit its thumbnails.
- Use + and − to zoom. Drag to pan. Click the percentage for actual size or use Fit. Click any pixel to select its VGA palette index. Click the color readout to copy its hex value.
- On maps with repeated or padded strips, **Room layout** toggles the assembled view. **Regions** overlays the room records. Select alternate sets where available. Hover a box to see its raw code. Cyan means zero and amber means nonzero. The PNG export excludes overlays.
- In Sprites or Characters, select a frame, play the bank in storage order, or choose **Sheet** to compare all frames and export the sheet. Use the scene palette selector to test alternate colors.
- In Sound effects, choose a sample and playback rate. Music includes a piano roll, synthesized preview, adjustable tempo and MIDI export. Click or drag the timeline to seek.
- Search across types with Cmd/Ctrl + K or /. Use arrows in the viewer to move between files, F to star a file and Escape to close. Stars and display settings stay in local storage. A file's URL fragment identifies it by DOS filename.

## Static hosting and GitHub Pages

```sh
npm run build
npm run preview
```

The [Pages workflow](.github/workflows/pages.yml) builds on pushes to `main` and publishes only `dist/`. Vite uses relative asset URLs so the site can live under a repository subpath. The build contains the viewer, player, compiled game logic, fonts, icons and license notices. Original game files are excluded, and `game/` is ignored by Git.

On a static site, use **Open game folder** in the player or **Open folder** in the viewer and select the installed game directory containing `CURSE.EXE` and `DATA`. Selecting just `DATA` works for the asset files. Some assembled layouts require the executable. Folder selection uses the browser's directory picker. The viewer reads supported files locally without uploading them. Reloading the static site requires selecting the folder again.

## Verification

Run `npm run test:game` with the original files present for the WebAssembly gameplay, audio, save and native room tests. The [smoke test guide](re/smoke/README.md) also covers optional DOSBox and browser checks.

Run `npm test`. Synthetic tests run everywhere. The corpus test runs when `game/DATA` is present and expects this release's 192 files. See [format notes](docs/formats.md) for the decoding details and known limits.

## DOS reconstruction research

The [assembly-first blueprint](re/blueprint.md) and [source guide](re/assembly.md) cover `CURSE.EXE`. With the [DOS tools](re/tools.md) available, run `python3 -B re/build.py` to assemble and link without the original. Run `python3 -B re/verify.py --clean` to reproduce the build twice and compare with your local release. The viewer and its static build are independent of this workflow.

## License

Valentin Pletzer’s original code for the explorer, player, Rust runtime and research tools is available under the [MIT License](LICENSE).

The MIT grant excludes *Curse of Enchantia*, its game data and assets, and the reconstructed game code and tables in [re/asm](re/asm), including their translated forms. Those materials remain the property of their respective rights holders. This is an independent research project.

Third-party libraries, fonts and icons retain their own licenses. See the [audio notice](public/NOTICE.txt) and the [dependency notices](https://vorticoncmdr.github.io/re-enchantia/THIRD-PARTY.txt) included in the site build.
