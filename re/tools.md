# DOS assembly and linker probes

The reconstruction uses Turbo Assembler 2.51 and Turbo Link 4.0 with emu2 2021.01. TASM runs in 8086 mode as declared in the sources. The assembler wrapper requests a listing with `/l`. The linker uses `/m /s /n` for publics, contribution addresses and no automatic default libraries. The working link leaves uninitialized segments for DOS to allocate. The [historical toolchain evidence](../docs/toolchain.md) remains compatible with several assembler and linker releases.

## Run the tools

From the repository root with Python 3 and a local copy of each vintage tool:

```sh
python3 -B re/dos_tools.py assemble re/probes/fix_a.asm -o re/work/manual/fix_a.obj
python3 -B re/dos_tools.py assemble re/probes/fix_b.asm -o re/work/manual/fix_b.obj
python3 -B re/dos_tools.py link re/work/manual/fix_a.obj re/work/manual/fix_b.obj -o re/work/manual/fixture.exe
python3 -B re/probes/run.py
python3 -B re/test_tools.py -v
```

The wrapper writes `.lst` files beside `.obj` files and `.map` files beside `.exe` files. Use `--include FILE` for each included source file, `--option /m2` to append a tool switch, and `--metadata FILE` for the binary hashes, DOS command and response text. Include basenames must be unique DOS 8.3 names. Each tool runs in a newly staged DOS directory with a controlled environment and the files passed to that invocation.

`ENCHANTIA_EMU2`, `ENCHANTIA_TASM` and `ENCHANTIA_TLINK` can point to installed tools. The wrapper also checks `re/work/tools/emu2`, `re/work/tools/tasm.exe`, and `re/work/tools/tlink.exe`, then `emu2` on `PATH` and the existing neighboring project installations. This run used `../Reachfor/compiler/bin/emu2` and `../CKeen4/work/tc/bc20/BIN/{tasm,tlink}.exe`. For the matrix, `--tasm20` and `--tlink30` supply the older alternatives if they become available. They are also discovered at `re/work/tools/tasm20.exe` and `re/work/tools/tlink30.exe`.

| Binary | SHA-256 |
| --- | --- |
| Native arm64 emu2 2021.01, build of Dec 10 2026 | `1393d9c5f536b2642dd42493098607e151569fc24cfc6a0a25646be8b3de2f61` |
| TASM 2.51 | `712e4127e470e056c8b7ddda802039f1fe64b509941ba8d820ff8bc7a955c57a` |
| TLINK 4.0 | `81701462d0c3f59d774dd7b0f193eb9945ef9568dfec14b5abacf5a4d02c837c` |

## Results

`re/work/probes/report.json` contains the matrix, OMF fields, link headers, ordered relocation records, comparisons and timing samples. Each pair's output directory contains the OBJ and listing artifacts, the link map and executable, and JSON command metadata and DOS logs. The same objects are passed to each linker under test. TASM 3.0 and 3.1 were available as assembler controls while holding TLINK 4.0 fixed.

| Assembler | Linker | Observation |
| --- | --- | --- |
| TASM 2.51 | TLINK 4.0 | Selected pair. The real linked fixture passed the verifier. |
| TASM 3.0 or 3.1 | TLINK 4.0 | OBJ hashes differed. The compared 16-bit OMF segment, symbol, data and fixup fields agreed for all probes. Detailed maps and MZ files were byte-identical. |
| TASM 2.0 | TLINK 4.0 | Untested. No local TASM 2.0 was available. |
| TASM 2.51 | TLINK 3.0 | Untested. No local TLINK 3.0 was available. |
| TASM 2.0 | TLINK 3.0 | Untested. |

### Instruction encoding

- [`encodes.asm`](probes/encodes.asm) emits `8B C3`, `8B D8` and `8B EC` for the three register moves. TASM emits `33 C0` for `XOR AX,AX`, `2B C0` for `SUB AX,AX` and `B8 00 00` for `MOV AX,0`. `ADD AX,127` uses the accumulator form `05 7F 00`, and `ADD BX,-128` uses `83 C3 80`. `ADD BX,-129` needs `81 C3 7F FF`. Absolute accumulator loads use `A0` and `A1`. An explicit `DS:` on the absolute operand produces no segment-prefix byte. `ES:` and `CS:` produce `26` and `2E`. The probe also retains DS/ES loads and port I/O.
- [`branches.asm`](probes/branches.asm) emits `EB 00` for both explicit delay jumps. The inferred forward jump occupies `EB 01 90` with one pass and `EB 00` with `/m2`. The signed limits +127 and −128 fit `74 7F` and `74 80`. With `JUMPS`, +128 and −129 use an inverted short branch over a near `JMP`, yielding `75 03 E9 80 00` and `75 03 E9 7C FF`. The extra three bytes in the long backward form move its displacement to −132.
- [`frames.asm`](probes/frames.asm) emits identical 25-byte procedure bodies for the explicit frame and the `.MODEL SMALL, C` procedure using `ARG`, `LOCAL` and `USES`. The shared exit restores SI/BX and BP, and both procedures use a near return. The managed procedure's register saves depend on the language declaration.

### Real object and link specimen

[`fix_a.asm`](probes/fix_a.asm) and [`fix_b.asm`](probes/fix_b.asm) assemble independently. `fixture_start` begins at OBJ segment offset `0004` and linked address `0000:0004`. The checked slice ends at `0000:0020`. The linker map gives near target `0000:0033`, far target `0004:0002` and datum `0005:0013`. The physical `DATAEND` segment frame is `0006:0000`, independently of the `DGROUP` frame `0005:0000`.

| Site in `PROBETXT` | Reference | Inline OMF addend | Linked operand |
| --- | --- | ---: | --- |
| `0005` | Near call to `near_target` | `0000` | `002C` displacement |
| `0008` | `SEG datum`, framed in `DATAEND` | `0000` | `0006` plus DOS relocation |
| `000D` | `OFFSET DGROUP:datum + 1` | `0001` | `0014` group offset |
| `0010` | `OFFSET DATAEND:datum + 1` | `0001` | `0004` segment offset |
| `0014` | `[datum + 2]` in the group | `0002` | `0015` group offset |
| `0018` | `call far_target`, assembled as `PUSH CS` plus near `CALL` | `0000` | `0028` displacement |
| `001C` | `dd far_target`, pointer fixup framed in `PROBETXT` | `0000:0000` | `0000:0042` plus DOS relocation on the segment word |

`fixture.exe` has 615 bytes and a 512-byte header. The ordered loader records are `0000:0008` and `0000:001E`, with the table at file `003E`. The header carries `01 00 FB 30 6A 72` at `001C`, the same marker as CURSE.EXE. Paragraph alignment places the second code contribution at `0000:0030`, data at file-image offsets `0050` and `0060`, BSS at `0070` and stack at `0090`. The entry is `0000:0004` and initial `SS:SP` is `0009:0100`.

Linking the same objects with `/i` retained the map, ordered relocation sites and initial `SS:SP`. It grew the file to 912 bytes and changed minimum allocation from `0013` paragraphs to `0000`. Reversing the input objects reports a fixup overflow for `FAR_TARGET`, which demonstrates why object order belongs in the link cache and build configuration.

## Cache and timings

The cache includes source and include bytes, ordered object inputs, response text, switches, and hashes of the DOS binary and emu2. Staged file times are fixed because TASM records source file times in OMF comments. Listings preserve the assembler's wall-clock page headings. The test suite compares the OBJ, MZ and map artifacts from two independent cold builds.

The matrix measures fresh caches and immediate cache hits on the same filesystem. One local arm64 macOS run recorded medians of **15.8 ms cold / 1.3 ms warm** per assembly (10 samples per condition) and **12.1 ms cold / 1.1 ms warm** per link (5 per condition). These are elapsed times through the Python wrapper, including hashing, staging or cache reads, and writing the artifacts. The measured runner is fast enough to use without a RAM disk or a persistent emulator process.

## Whole-program controls

The four [assembly units](assembly.md) use TASM `/l /m3 /la` and TLINK `/m /s /n`. The latter reads a response file with the ordered inputs. The build retains the tool hashes, command options, input hashes and response contents in `re/work/build/*/assembly.json` and `re/work/build/link.json`. The per-tool cache uses independent DOS working directories. Always start vintage tools with empty output directories. Reusing an old file in a manual emu2 run left trailing bytes after MODEND when a replacement object grew shorter.

Keeping TLINK 4.0 fixed, I repeated the entire four-object build with the following local assemblers. Each executable matched the full reference hash in the [blueprint](blueprint.md). Each link independently passed strict OMF coverage, with 9,411 fixups and all 28 MZ relocations. The version tie survives a whole-program comparison.

| Assembler | Assembler SHA-256 |
| --- | --- |
| 2.51 | `712e4127e470e056c8b7ddda802039f1fe64b509941ba8d820ff8bc7a955c57a` |
| 3.0 | `c338721a4280f0302a4ba5505a94da2057fa155a83fa512379eecc83738013df` |
| 3.1 | `80534cd6a1e2c2b4376ae3f21954c6dbfa77a6998d5e0bf8b8bee6153f3174ea` |

To test another installation, point `ENCHANTIA_TASM` at that assembler. Leave `ENCHANTIA_TLINK` fixed.

```sh
python3 -B re/build.py --out re/work/alternative
python3 -B re/verify_link.py --require-full-coverage re/work/alternative game/CURSE.EXE
```

### Preserving instruction widths

[widths.asm](probes/widths.asm) reproduces the choices that affected the complete program. Run `python3 -B re/test_tools.py` to compare its object bytes. These observations are from local TASM listings.

| Source | Encoding and reason |
| --- | --- |
| `or si, 1` | `83 CE 01` normally. Surround the instruction with `nosmart` and `smart` for `81 CE 01 00`. |
| `jmp near ptr target` | TASM still relaxes a nearby target. Six jumps in this release use E9 within short range. Writing `target - 10000h` keeps the same 16-bit IP while forcing the full displacement. The probe emits `E9 7E 00`. |
| `rep movs byte ptr es:[di], byte ptr es:[si]` | `F3 26 A4` in the RNC2 copy path. Both operands use ES. |
| `xchg ah, al` and `test al, dl` | `86 E0` and `84 C2`. Swapping the source operands changes the encoding even where the operation is symmetric. |

The combined code segment is byte-aligned across objects. The system contribution starts at odd IP `6345`. TASM's local `EVEN` would align its contribution-relative position, so the final data byte at `989D` is an explicit zero before the next even IP. The data and stack segments use paragraph alignment.

### Object record order

Across twelve fresh assemblies of the final `tables.asm`, eleven objects were byte-identical. One changed the order of three consecutive PUBDEF records for `TRACK_B4AB`, `STATE_1A36` and `TRACK_14C1`. The 27 differing byte positions fell entirely within those three records. The symbol names, offsets, checksums and other records were unchanged. The cause of the variation inside TASM is unknown.

To repeat the experiment, run `python3 -B re/verify.py --clean` multiple times. For each object the clean test first compares raw bytes. If they differ, it checks whether the only change is a permutation inside a contiguous run of 16-bit PUBDEF records. This comparison retains duplicate records and verifies raw record checksums. Every other difference fails the check. The original, unmodified objects go to TLINK. The detailed maps and MZ files must always be byte-identical.
