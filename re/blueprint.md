# Reconstructing CURSE.EXE in 8086 assembly

The goal is a readable 16-bit assembly project that builds a byte-for-byte copy of the supplied DOS `CURSE.EXE`. Work on this executable alone. Keep the original in `game/` as a read-only reference. A clean build must succeed without reading it. Only the analysis and comparison steps need the original.

**Result.** Two independent source-only builds produced equivalent object records and byte-identical detailed maps and executables. TASM can vary the [order of public definitions](tools.md#object-record-order). The complete file matches the release below, including all 28 relocation records in order. [Source guide](assembly.md) covers the four modules, naming conventions, data formats and evidence limits. The names and module boundaries are reconstructed.

## Build and verify

Use Python 3.10 or later. Supply the local emu2 runner, TASM 2.51 and TLINK 4.0 as described in [tool setup and probes](tools.md). The build uses only the assembly tree, the symbol catalog and the two Python build scripts. Generated files stay in ignored `re/work/`.

```sh
python3 -B re/build.py
python3 -B re/verify.py --existing
```

[Build](build.py) writes `re/work/build/CURSE.EXE`. [Verification](verify.py) checks the source listings, the [manifest](manifest.json), the [object and link map](verify_link.py), the complete header and the full file against the original. Run `python3 -B re/verify.py` for the incremental build and verification together.

For the full reproduction test, start at the repository root.

```sh
python3 -B -m unittest discover -s re
python3 -B re/check_target.py
python3 -B re/probes/run.py
python3 -B re/verify_input.py
python3 -B re/verify.py --clean
node re/smoke/play.mjs re/work/build/CURSE.EXE
```

The [reference check](check_target.py) needs only the supplied release. [Phase 3](input.md) uses a separate partial link. The [DOSBox route](smoke/README.md) additionally needs the game data, Sound Blaster configuration and Node emulator. The route passed for the original and the rebuilt file, with nine visual checkpoints through the guard corridor and nonzero audio in the intro and dungeon.

### Verified coverage

| Check | Result |
| --- | ---: |
| Instruction bytes | 57,876 in 19,169 instructions |
| Embedded data in the code segment | 4,348 bytes |
| Initialized data segment | 48,870 bytes |
| Union of verified image ranges | 111,094 of 111,094 bytes |
| Header | 512 of 512 bytes |
| Direct near calls and dispatch tables | 689 and 7 |
| Assembler bindings and OMF fixups | 1,718 and 9,411 |

All byte ranges are covered. The meanings of some fields, animation commands and apparently unused code paths remain uncertain. Keep the distinction between byte equality and interpretation when extending this work.

## Reference layout

| Property | Supplied release |
| --- | --- |
| SHA-256 | `f2c0046e07b25f408516edae5d6a66c06107971fb95c55ed770fa52a6b4ecd8d` |
| File | 111,606 bytes, plain DOS MZ |
| Header and load image | 512 bytes and 111,094 bytes |
| Entry CS:IP | `0000:001A`, file `0x021A` |
| Initial SS:SP | `1B20:0400`, relative to the load base |
| Relocation directory | File `0x003E`, 28 entries, all patched words initially `0x0F31` |
| Initial data segment | `0F31:0000`, file `0xF510` |

Segment and offset strings are hexadecimal and relative to the DOS load base. Lengths are decimal bytes. Use half-open ranges. For example, the entry point lies 26 bytes into the load image. Preserve the preceding code-segment data when laying out the first module.

```text
image offset = 16 * segment + offset
file offset  = 0x200 + image offset
relative relocation site = 16 * relocation.segment + relocation.offset - routine image offset
```

Keep a copy of the original ordered relocation records in the local analysis index. A set of sites is useful for routine checks but discards ordering, duplicates and alternate segment:offset encodings that matter for file equality.

## Phase 1 — Prove the verifier

Begin with small, independently linked test objects. Use a known link map and explicit symbol bindings. Compare both the original operands and the positions that DOS relocates. The [verifier tests](test_verifier.py) retain these cases, and [tool tests](test_tools.py) exercise a real two-object specimen.

| Regression test | Required result |
| --- | --- |
| Move a near callee from `0000:7957` to `0001:7957` without changing the operand | Reject the old match. The new physical target is 16 bytes farther away. |
| Change a data reference's frame while keeping its target fixed | Recalculate the offset in the new frame or report an unresolved frame. |
| Remove a required segment relocation and leave an unrelated call unresolved | Report the proven relocation mismatch. |
| Move a routine away from offset zero in an OBJ and split it over two LEDATA records | Recover the precise slice and rebase its fixups once. |
| Insert a hole, a crossing fixup, a threaded reference or an unsupported record | Never certify guessed bytes. Diagnose invalid input or return an inconclusive verdict. |
| Corrupt the MZ page count or place a relocation outside the declared image | Reject the malformed input before comparing routines. |

The [OMF parser](omf_records.py) and [range verifier](omf_mz_verifier.py) enforce these checks.

1. Bound the MZ image by its page count and final-page length. Validate header, relocation table, word boundaries and any trailing data. Keep duplicate records visible.
2. Preserve OMF segment lengths, alignment, combine rules, group membership, record coverage and public/external symbols. Resolve FIXUPP threads and handle SEGDEF, GRPDEF and EXTDEF targets. Unsupported records affecting a candidate must prevent a match.
3. Map each object's segment contributions to the linked addresses. Resolve frame and target independently. Include explicit displacements and inline addends. For far pointers check both words and require a loader relocation on the segment word when relocatable.
4. For a near call, determine the target in the caller's CS before calculating the displacement. Check reachability before truncating to 16 bits. Compare all ordinary bytes exactly. Require relocation equality in both directions, including at the edges of slices.

Use the startup call as a worked test. The instruction at file `0x027E` has IP `007E`. The operand starts at `007F`, the next IP is `0081` and the target IP is `7957`. The expected displacement is `7957h - 0081h = 78D6h`. Moving the target up one paragraph changes it to `78E6h`. The regression test rejects a candidate that ignores that paragraph change.

**Verdict order.** A proven difference wins **MISMATCH**. If no difference is proven but any byte, binding, frame or relocation remains uncertain, return **INCONCLUSIVE**. Only complete agreement earns **MATCH**. On a difference, show the first divergent file and logical addresses, unmasked instructions, original operands, resolved bindings and relocation sites.

**Exit criterion.** The clean synthetic module passes, every mutation gives the intended verdict, and comparisons agree with an actual linked specimen. Preserve the failing cases as regression tests.

## Phase 2 — Compare assemblers and linkers independently

The [toolchain evidence](../docs/toolchain.md) supports hand-written 8086 code and Borland TLINK. The header marker alone cannot distinguish TLINK 3.0 from 4.0. Treat the assembler release as an open research question.

The selected build uses TASM 2.51 and TLINK 4.0. TASM 3.0 and 3.1 also reproduced the complete file with this linker. Compare TASM 2.0 and TLINK 3.0, then cross-pair the tools when their object formats permit. Keep one variable fixed while changing the other. Record missing tools as untested. If multiple pairings produce identical evidence, choose a reproducible build configuration and retain the tie in the historical record.

Use the small-probe and caching strategy from [flagprobe](flagprobe.md). For this target retain assembly routines, port I/O and segment changes in the sample. Reserve the C compiler matrix for a range with independent evidence of compiled code.

| Probe | Compare |
| --- | --- |
| Register moves, zeroing, immediate arithmetic and accumulator loads | Opcode direction, immediate width, short forms and segment overrides |
| Two delay jumps to the following instructions and conditional branches across short range limits | Jump widths, relaxation, inverted conditions and pass settings |
| Near procedures, locals, register saves and shared exits | Explicit instructions versus automatically emitted prologues and epilogues |
| Two objects with near calls, SEG, OFFSET, group-relative references and a far pointer | OMF fields, inline addends, linked operands and loader sites |
| Multiple code/data contributions, alignment gaps, uninitialized data and stack | Segment order, padding, minimum allocation, SS:SP, header bytes and relocation order |

Assemble each small source in an isolated DOS working directory. Keep source, command lines, runner version, tool hashes and observations reproducible. Save listings and OBJ files before linking. Link the same objects with each candidate and compare the map and MZ separately. Cache by source, includes, tool hashes, options and object order. Measure cold and warm timings before optimizing the runner.

**Exit criterion.** Pick a working assembler/linker pair that passes the object and link tests. Document the settings and any unresolved alternatives. A compatible build is useful even if the historical version stays unknown.

## Phase 3 — Reconstruct the first module

Use explicit 8086 instructions, named labels and documented register contracts. The module name `joystick` is an organizational choice. The original source-file boundaries are unknown.

| Routine | CS:IP | File range, end excluded | Bytes | Near caller IP |
| --- | --- | --- | ---: | --- |
| `read_joystick_buttons` | `0000:69BE` | `0x6BBE–0x6BCD` | 15 | `8C62` |
| `read_joystick_axes` | `0000:69CD` | `0x6BCD–0x6C4E` | 129 | `8C70` |

1. Start with the button reader. Preserve DX, the port read, both delay jumps and the mask in AL. Compare all 15 bytes and require zero fixups and zero loader relocations.
2. Trace the axis reader through both exits. Record its local stack slots, register saves, CX/DX outputs and carry flag. The branch at IP `6A14` reaches `6A4B` beyond the first RET. Include that path and its jump back to the shared epilogue.
3. Assemble the two procedures consecutively. Verify their individual ranges and the combined 144 bytes. Check that the second entry is exactly 15 bytes after the first. Verify both incoming near calls once the caller is reconstructed.
4. Exercise relocation handling on the startup block from file `0x021A` through `0x0280` inclusive. This is a 103-byte prefix ending after a call. Its segment words at image offsets `002C` and `0034` are at block-relative offsets `+12h` and `+1Ah`. Bind the configuration filename at `0F31:0DFD` and the call at `0000:007E` symbolically.

**Exit criterion.** Obtain independent object and linked comparisons for the input module, then verify both relocations and the call in the startup prefix. A partial link may use a documented test layout. Exclude all test scaffolding from progress.

## Phase 4 — Expand by dependency and preserve layout

- Grow [manifest.json](manifest.json) with independently checked boundaries, callers, module, evidence and range hashes. Track code, tables, strings, padding and unknown intervals separately. Follow branches, interrupt vectors and indirect tables before declaring an end. Keep shared tails under a single owner.
- Create `re/symbols.json` as bindings are established. Record the logical segment, offset, frame, kind and evidence for each name. Include the load-relative data base, code-segment variables, far pointers and handler addresses. Generate shared assembler declarations from these bindings.
- Keep readable sources under `re/asm/`, probe sources under `re/probes/` and tool settings and observations beside them. Keep vintage binaries, temporary files, listings, generated indexes and linked output under ignored `re/work/`.
- Work outward from leaves to callers. For each procedure document register and stack inputs, outputs, flags, preserved registers, segment assumptions and timing-sensitive behavior. Use the [asset format findings](../docs/formats.md) to cross-check file I/O, decompression, sprite, palette and audio routines.
- Prefer mnemonics for instructions and symbolic operands for addresses. Use data directives for identified data and evidenced padding. Never count original byte slices, opaque binary includes, placeholder bodies or post-link patches as reconstructed code.
- Record every toolchain quirk with a minimal reproducer. Keep one build configuration per evidenced module. Recheck all dependent ranges after any change to symbols, includes, ordering or alignment.

## Phase 5 — Prove the full build

Track the union of verified image ranges against 111,094 bytes. Report code and data separately, list unresolved ranges and keep header equality as a separate check. During development, compare each module's contributions, its incoming calls and the affected relocation entries after every link.

For the final test, build twice from clean directories without access to the reference file. Compare the two results, then compare the rebuilt file with the supplied executable from the repository root.

```sh
cmp game/CURSE.EXE re/work/build/CURSE.EXE
shasum -a 256 game/CURSE.EXE re/work/build/CURSE.EXE
```

Completion requires identical 111,606-byte files, including the header, ordered relocation records and padding. As a separate behavior check, run the result in an isolated DOS environment with a disposable copy of the data. Exercise startup, input, room changes, graphics and audio. Keep the original installation untouched.
