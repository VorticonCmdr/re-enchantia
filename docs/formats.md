# DOS format notes

These observations are for the installation supplied with this project. Offsets into the executable refer to the 111,606-byte CURSE.EXE. Friendly names, the gallery order and category labels are editorial. Each entry also displays its original filename.

| Files | Count | Interpretation |
| --- | ---: | --- |
| MAP | 56 | 737 compressed background strips |
| SPR | 57 | 2,058 scene, icon, mouse and font frames |
| BRD | 29 | 637 character frames |
| DAT graphics | 19 | Intro images, title, logo and menu |
| PAL | 6 | 256-entry VGA palettes |
| SFX | 19 | 109 unsigned 8-bit mono samples |
| RS1 through RS5 | 5 | Five sequences with 6,304 note starts |
| BOXDET.DAT | 1 | 79 sets containing 2,411 rectangle records |

## Graphics

MAP begins with 192 RGB triples, then a little-endian paragraph count. At byte 578 a table of 16-byte paragraph offsets points to RNC blocks relative to that table. Each block gives a 32 × 200 strip in row order. The first 192 colors are scene-specific. SPRITES.PAL supplies the upper 64. VGA channel values are scaled from 0–63 to 0–255.

The other compressed graphics are single RNC blocks. The menu is 320 × 32 and the other screens are 320 × 200. The decoder supports RNC methods 1 and 2, checking both the compressed and decoded CRCs. The [ScummVM RNC decoder](https://github.com/scummvm/scummvm/blob/master/common/compression/rnc_deco.cpp) was consulted for the bitstream conventions.

SPR and BRD start with paragraph offsets to frames. Each frame has little-endian width and height, then three offsets for the remaining VGA planes in descending order. For each of four interleaved planes, a signed run length of zero ends a row, a negative run skips transparent pixels, and a positive run copies literal indices. The viewer uses index zero as transparent. Character banks that use scene colors can depend on context. The default scene assignments for CASTLE, EMERGE and PLUNGE are inferred. Override the scene palette when investigating them. Frame playback is a contact-sheet inspection aid and does not interpret animation scripts.

## Rooms

The room-to-file associations in the catalog follow the table starting at file offset 0x16D5E. When the matching executable is available, the viewer reads the strip-order pointer table at 0x16A8E with data segment base 0xF510. Each list has a count followed by strip indices. Index 0xFF represents padding. This explains why CORRIDOR.MAP contains 21 strips but the displayed room uses 38. Multiple rooms can use the same stored background. The viewer shows the stored image first.

BOXDET.DAT contains a little-endian offset directory. A set has a record count followed by five words per rectangle, comprising a code and two inclusive corner coordinates. The viewer exposes raw values without assigning gameplay semantics. Some entries are empty. Set 78 references GRAVEYD.MAP, absent from this DATA directory, so it displays coordinates alone. Some rectangles extend beyond a scene boundary. The JSON export retains their full coordinates.

## Audio

SFX files have a little-endian byte-offset table and length-prefixed PCM samples. Sample rates are external to the banks. The viewer uses the first matching cue rate from the executable's playback tables (0x184E3 for standard cues and the directory at 0x1852E for room cues), falling back to 8,000 Hz. Some original cues reuse samples at different pitches or with trimmed ends. WAV exports contain the full sample at the selected rate.

RS files use timed MIDI-like messages with running status, expression, program changes and note-on messages including zero velocity. 0xF8 supplies a 240-tick overflow and 0xF9 separates bars. Observed bars span 480 ticks. The viewer assumes 120 ticks per quarter note and defaults to 120 BPM. It previews one pass of the events using simple synthesized voices and percussion. Instrument patches, exact tempo and loop behavior on the original hardware are unverified. MIDI export uses the selected tempo and preserves the program numbers.
