# Enchantia Asset Explorer

A local research viewer for the DOS edition of *Curse of Enchantia* (Core Design, 1992). The browser reads the original binary files and decodes them in memory. It never writes to the game directory.

## Run on a trusted LAN

Use Node.js 22.12 or newer and npm. From this directory run

```sh
npm ci
npm run dev
```

Open the Local address Vite prints, or the Network address on a second device. The development server binds to all interfaces. Anyone who can reach it can request the original files. Keep this server on a trusted network.

The server looks for `game/DATA/` and optionally `game/CURSE.EXE`. Restart Vite after adding files. The disc image, installers and configuration files are unnecessary. The optional executable is read as data only. The viewer never runs DOS code.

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

Publish only the contents of `dist/` as the Pages artifact. Vite uses relative asset URLs so the site can live under a repository subpath. The build contains the viewer, fonts and icons. Original game files are excluded, and `game/` is ignored by Git.

In the static viewer, use **Open folder** and select the installed game directory containing `CURSE.EXE` and `DATA`. Selecting just `DATA` works for the asset files. Some assembled layouts require the executable. Folder selection uses the browser's directory picker. The viewer reads supported files locally without uploading them. Reloading the static site requires selecting the folder again.

## Verification

Run `npm test`. Synthetic tests run everywhere. The corpus test runs when `game/DATA` is present and expects this release's 192 files. See [format notes](docs/formats.md) for the decoding details and known limits.

## DOS reconstruction research

The [assembly-first blueprint](re/blueprint.md) and [source guide](re/assembly.md) cover `CURSE.EXE`. With the [DOS tools](re/tools.md) available, run `python3 -B re/build.py` to assemble and link without the original. Run `python3 -B re/verify.py --clean` to reproduce the build twice and compare with your local release. The viewer and its static build are independent of this workflow.
