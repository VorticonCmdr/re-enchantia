# Rust game runtime

## What runs

[engine/build.rs](../engine/build.rs) reads the reconstructed core, system and logic assembly, including their source files. It resolves direct calls and jumps into a closed table of typed operations and builds a lookup for indirect game callbacks. The build checks the instruction count against the reconstruction manifest. The engine interprets that table in Rust. This preserves the game's control flow, 16-bit arithmetic, flags and original data layout.

The player needs the matching DOS release. It checks the executable digest and copies the data ranges described by the manifest into game memory. The instruction stream comes from the assembly at build time. The runtime has no MZ code loader, x86 instruction decoder or DOSBox dependency. The translated routines handle RNC unpacking, room transitions, actors, actions, menus and music sequencing. The Rust host provides the DOS file operations the game uses, memory allocation, VGA planes and palette, input, timing, FM synthesis and digital sample playback.

The browser uses keyboard input by default, AdLib music and Sound Blaster effects. These settings are supplied in memory. The engine replaces hardware detection and timing loops with host services. It does not attempt cycle-accurate PC hardware emulation. The web player advances past the Core logo to the title before waiting for a user gesture to enable audio.

## Builds

Both `npm run dev` and `npm run build` first build the Rust crate for `wasm32-unknown-unknown`. After editing Rust or assembly while Vite is running, run `npm run build:game` and reload the page. The build reads the tracked reconstruction and Cargo dependencies. It needs no original game installation or vintage compiler. The copied `web/engine.wasm` and Cargo target directory are ignored by Git.

The [WebAssembly interface](../engine/src/web.rs) owns a single game session. [runtime.js](../web/runtime.js) copies game files into staging memory, presents the frame and sample views and copies persistent data out of the module. [session.js](../web/session.js) advances a fixed-step clock independently of the display refresh rate. [files.js](../web/files.js) connects the two read-only file sources and manages browser saves.

## Native hosts and Bevy

The [Game API](../engine/src/lib.rs) builds as a normal Rust library on the host. I kept the web shell small because the game already owns a scene renderer and produces a complete framebuffer and mixed audio. A future Bevy desktop shell can own a single Game instance without moving game logic into Bevy systems.

1. Read the original files into an `Assets` map with uppercase basenames. Include `CURSE.EXE` and optionally a separate user save file. Call `Game::new`.
2. Collect keyboard scan codes and button edges each frame. Feed `key` and `pointer` with game coordinates, including letterboxing when mapping screen coordinates to 320 × 200. Call `release` on focus loss.
3. In a 70 Hz fixed update, call `tick`. Queue all 630 mono samples from `samples()` in a 44,100 Hz audio stream after each tick, including updates between draws.
4. Call `render` with a 256,000-byte RGBA image buffer. Upload it to a nearest-filtered texture and present at 4:3.
5. Persist `take_save()` changes in the user's save directory. Use `snapshot()` and `restore()` for checkpoints. Restoring resets input and rebuilds the FM synthesizer from register values, so the exact audio phase can change. Game slots remain independent.

There is no native windowing dependency or desktop executable in this version. The native tests run the same engine as the web build.

## Verification limits

The DOSBox and WebAssembly smoke tests share input choices and nine reference regions. The keyboard route plays through the intro, releases the shackles, opens the wall and door and enters the corridor. The WebAssembly test also checks sound, checkpoint recovery, a named game slot across reboot and mouse input. The native test starts each of 126 entrance presets independently from a saved dungeon state, waits for the compositor and checks for visible output in the expected layout. These tests cover 75 distinct layouts. Later puzzles and the ending still need a continuous playthrough.

## FM audio

Nuked OPL3 © 2013–2020 Nuke.YKT. Rust port © 2026 Tony Gies. The engine links the unmodified [nuked-opl3 0.1.0 source](https://crates.io/crates/nuked-opl3/0.1.0) under [LGPL 2.1 or later](../public/LGPL-2.1.txt). The dependency version is locked in Cargo.lock. To rebuild with a modified library, point the dependency in engine/Cargo.toml at its local source, update Cargo.lock and run `npm run build`.
