Design Document: Compact 16-Bit DOS Compiler-Flag Prober (flagprobe)

1. Objective & Scope

Signature scanners (diec, TrID, FLIRT) identify the compiler family and packer, but they rarely determine the exact minor version, memory model, CPU target, and optimization flags needed for byte-exact matching decompilation.

flagprobe closes that gap. Given a target DOS binary (or a specific code segment) and a local library of vintage toolchains, it sweeps a compact suite of synthetic source probes across candidate (compiler, version, flag_set) tuples, extracts structural codegen features from the resulting OMF .OBJ files, and ranks which toolchain configuration best explains the target binary.

Non-goals:

⚬ Replacing diec or TrID for packer detection or general file identification.
⚬ Achieving byte-exact matches on game functions (this runs before you decompile any game code).
⚬ Supporting 32-bit PE/ELF binaries in v1 (scoped to 16-bit MZ and NE code segments).

2. Core Design Principle

You do not have source code for the target binary yet, so you cannot diff bytes directly. Instead, flagprobe treats compiler code generation as an observable fingerprint:

1. Hard discriminators immediately eliminate impossible configurations (e.g., 8086-only flags cannot emit 186/286 ENTER, PUSH imm, or SHL reg, imm8; Small memory model cannot emit RETF on normal functions).
2. Soft discriminators score fine-grained flag choices (e.g., register save order, stack-frame omission, switch jump-table layout, for vs. while loop inversion, runtime math helper names, and peephole idioms like XOR AX, AX vs. MOV AX, 0).

Because many DOS games mix C/Pascal game logic with hand-written assembly blitters or third-party sound drivers, flagprobe operates at the segment or address-range level rather than assuming the entire executable shares one compiler configuration.

3. System Architecture

The tool is organized into four decoupled stages:

1. Target Analyzer (analyze_target)
  ⚬ Reads an unpacked MZ or NE binary plus an optional segment/range filter.
  ⚬ Disassembles the target range in 16-bit mode (iced_x86) and extracts a normalized Feature Profile (prologue/epilogue histograms, instruction-set level, call-site conventions, jump-table structures, and idiom ratios).
  ⚬ Runs once per target and caches the profile to JSON.
2. Synthetic Probe Corpus (probes/)
  ⚬ A fixed set of 8–10 tiny, self-contained source files (10–30 lines each) written in the target language (C, Pascal, or Modula-2).
  ⚬ Each probe isolates one orthogonal axis of compiler behavior so flag interactions remain readable.
3. Two-Stage Matrix Runner (runner)
  ⚬ Compiles probes inside a headless user-space DOS runner (emu2 on macOS/Linux; dosemu2 fallback for DPMI compilers) using a RAM disk for scratch .OBJ output.
  ⚬ Parses the resulting OMF .OBJ files (LEDATA, FIXUPP, EXTDEF) directly—no linking required.
  ⚬ Uses a two-stage sweep to avoid combinatorial explosion:
    ⚬ Stage A (Coarse Prune): Runs 2–3 fast probes across all (toolchain, memory_model, cpu_target, opt_level) tuples and eliminates configs that violate hard constraints.
    ⚬ Stage B (Fine Sweep): Expands secondary flags (stack checks, register variables, frame pointers, word alignment, math emulation) only for the top-K Stage A survivors across the full probe corpus.
  ⚬ Caches every compiled probe's Feature Profile keyed by sha256(compiler_binary + flags + probe_source).
4. Scorer & Explainer (scorer)
  ⚬ Compares each candidate's aggregated probe features against the target's Feature Profile.
  ⚬ Outputs a ranked leaderboard with a per-feature breakdown showing why candidate #1 beat candidate #2.

4. Synthetic Probe Corpus

Each probe is designed to emit a distinct, easily recognized pattern in OMF LEDATA and EXTDEF:

Probe File	Construct Tested	Flags / Traits Discriminated
p01_frames.c	Empty leaf function, 2-arg function, local array function	Standard frame (PUSH BP; MOV BP, SP) vs. ENTER, frame-pointer omission, stack-probe calls (__chkstk / N_SCOPY@), RET vs. RETF, callee vs. caller stack cleanup.
p02_regs.c	High register-pressure loop with pointer walks	Callee-saved register push order (SI, DI vs. DI, SI), register keyword honoring, auto-register allocation (-r, -Oe).
p03_isa.c	Bit shifts by constant, immediate pushes, IMUL by constant	CPU target flag: 8086 (MOV CL, 4; SHL AX, CL) vs. 186/286 (SHL AX, 4, PUSH 0x10, IMUL AX, BX, 10).
p04_switch.c	Dense 8-case switch and sparse 5-case switch	Jump-table placement (in CS vs. DS), range-check branch style, binary-search vs. linear CMP/JE chains, size vs. speed optimization (-Os vs. -Ot).
p05_loops.c	Counted for, while, and do-while loops	Loop inversion (jump-to-bottom test vs. top test), LOOP instruction usage vs. DEC/JNZ, induction-variable strength reduction.
p06_math32.c	32-bit long multiply, signed/unsigned divide, shifts	Exact runtime helper symbol names in OMF EXTDEF (e.g., N_LXMUL@ vs. __aNlmul vs. __I4M) and calling convention (stack vs. DX:AX + CX:BX).
p07_struct.c	16-byte struct copy and array-of-struct indexing	Inline REP MOVSW vs. helper call (SCOPY@), SHL/ADD vs. MUL for struct stride, byte vs. word alignment padding.
p08_farptr.c	Far pointer dereference and far function call	LES/LDS usage, segment reload cadence, memory model (Small/Medium/Compact/Large/Huge).

5. Configuration & Feature Schemas

Toolchain Matrix (toolchains.toml)

[[toolchain]]
id = "bcc31"
runner = "emu2"
compiler = "/opt/dos/bcc31/BIN/BCC.EXE"
include_dir = "/opt/dos/bcc31/INCLUDE"
base_args = ["-c", "-I{include_dir}", "-o{out_obj}", "{src}"]

# Orthogonal flag axes expanded by the two-stage runner
[toolchain.axes]
model = ["-ms", "-mm", "-mc", "-ml"]
cpu   = ["-1-", "-1", "-2"]
opt   = ["-Od", "-O1", "-O2", "-O -G", "-O -Z"]
frame = ["-k", "-k-"]
stack = ["-N-", "-N"]
regs  = ["-r", "-r-"]


Normalized Feature Profile (FeatureProfile)

Both the target analyzer and the OMF probe analyzer emit the same schema so scoring is symmetric:

{
  "isa_features": {
    "uses_enter_leave": false,
    "uses_push_imm": true,
    "uses_shift_imm_gt1": true,
    "uses_imul_imm": true
  },
  "abi_features": {
    "dominant_ret": "near",
    "prologue_patterns": {"push_bp_mov_bp_sp_sub_sp": 0.72, "push_bp_mov_bp_sp": 0.21},
    "callee_save_order": ["SI_DI"],
    "stack_cleanup": "caller_add_sp"
  },
  "idiom_ratios": {
    "zero_reg_xor_vs_mov": 0.88,
    "loop_instr_vs_dec_jnz": 0.05,
    "rep_movsw_present": true,
    "cs_jump_tables_present": true
  },
  "runtime_helpers": ["N_LXMUL@", "N_LDIV@", "SCOPY@"]
}


(Note: For the stripped target binary, runtime_helpers is populated only if symbol names exist or if a lightweight runtime-stub hash matcher identifies known .LIB helpers; otherwise, the scorer gracefully skips name matching and relies on call-site conventions and instruction features.)

6. Scoring & Hard-Elimination Logic

1. Hard Elimination Gates (Pass/Fail):
  ⚬ ISA Ceiling: If the target range uses 186/286 instructions (and they are not isolated inside a single hand-written ASM routine), flag sets restricted to 8086-only are penalized heavily or eliminated. Conversely, if a candidate emits 286 instructions (ENTER, PUSH imm) and the target has zero occurrences across 50+ functions, eliminate the candidate.
  ⚬ Memory Model Consistency: Compare RET vs. RETF ratios and far-call frequency against model axis candidates.
  ⚬ Stack-Check Probes: If a candidate emits a stack-check call in every non-leaf prologue (-N / -Gs-) and the target prologues never call a shared guard stub at function entry, eliminate stack-checking flags.
2. Weighted Soft Scoring (0.0 to 1.0):
  ⚬ Prologue/Epilogue Distribution (30%): Cosine similarity between normalized prologue/epilogue templates and callee-save register order (SI, DI vs. DI, SI).
  ⚬ Idiom & Peephole Signatures (30%): Weighted L1 agreement on binary/ratio features (XOR reg, reg vs. MOV reg, 0, ADD SP, 2 vs. POP CX, LOOP vs. DEC/JNZ, SHL vs. ADD reg, reg).
  ⚬ Control-Flow & Jump-Table Shape (25%): Match on switch table placement (CS: vs. DS:) and loop-test position (top vs. bottom).
  ⚬ Struct/Math Codegen Patterns (15%): REP MOVSW emission, 32-bit helper call patterns, and stack alignment behavior.
3. Handling Mixed-Toolchain Noise:
  ⚬ Before scoring, the target analyzer filters out obvious hand-written assembly routines (functions lacking standard compiler prologues/epilogues, using IN/OUT port I/O, or manipulating ES/DS segment registers directly in tight loops) so they do not skew C/Pascal compiler statistics.

7. Validation & Performance Strategy

Ground-Truth Self-Test Suite

Do not trust the scorer until it passes a blind recovery test:

1. Compile a 300-line synthetic C benchmark (containing structs, switches, loops, and 32-bit math) with 5 known (compiler, flags) configurations, link into stripped MZ executables, and discard symbols.
2. Run flagprobe against each stripped .EXE.
3. Acceptance criterion: The exact ground-truth (compiler, model, cpu, opt) tuple must rank #1 (or within the top 2 when two flags produce identical code on the benchmark), with zero false hard-eliminations.

Host Performance & Caching

⚬ Parallel execution: Dispatch emu2 invocations via Python ProcessPoolExecutor with isolated per-worker temp directories on a RAM disk (tmpfs on Linux; hdiutil/diskutil RAM disk on macOS) so DOS temp files never collide or touch SSD storage.
⚬ Persistent fingerprint cache: Because the probe corpus is static, a local SQLite cache of (toolchain_id, flags, probe_hash) -> FeatureProfile means you only pay the compilation cost once per installed toolchain. Probing a new DOS game against an already-indexed library of 10 compilers and 2,000 flag combinations takes under 1 second (pure target disassembly + in-memory scoring).
