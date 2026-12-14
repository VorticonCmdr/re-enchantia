A reusable blueprint for taking a stripped 16-bit DOS binary to a byte-exact, matching reconstruction.

Phase 0: Target Triage & Toolchain Lock

Establish ground truth before writing any game code or automation.

⚬ Identify binary format & layout: Determine whether the target is a plain MZ executable, an NE segmented executable, or an overlay-based binary. Unpack any executable compression (LZEXE, PKLITE, EXEPACK) first and verify the unpacked binary runs identically.
⚬ Fingerprint the exact toolchain: Pin the compiler, minor version, linker, and memory model (Tiny, Small, Medium, Compact, Large, Huge) using runtime signatures, copyright strings, floating-point stubs, and prologue/epilogue conventions.
⚬ Lock compiler flags with micro-probes: Compile 5–10 line test snippets (for vs. while, switch jump tables, signed/unsigned division, struct copies) against candidate optimization flags until baseline codegen matches the target binary.
⚬ Filter runtime & middleware noise: Match standard compiler .LIB routines (startup, malloc, string/math helpers) and third-party drivers (sound, decompression) early so you never waste time reconstructing boilerplate.

Phase 1: Target Indexing & Manifest Setup

Separate static target facts from your decompilation loop so the verifier stays fast and deterministic.

⚬ Create a routine manifest (manifest.json): Record each routine's segment, offset, independently verified byte length, and target module/translation unit.
⚬ Index target bytes and relocations once: Pre-parse the target executable into a fast lookup structure:
  ⚬ For MZ: Map each seg:off relocation entry to its load-image offset (16 * seg + off), add 16 * e_cparhdr for the file offset, and subtract the routine's file start to get slice-relative relocation indices.
  ⚬ For NE: Index per-segment relocation tables and resolve additive chains into exact site maps.
⚬ Initialize a central symbol table (symbols.json): Track known function addresses, global data offsets, and segment bases. Start sparse and grow it as routines are solved.

Phase 2: Verification Harness & Self-Testing

Build and prove the verifier before trusting it on real game code.

⚬ Headless execution wrapper: Run the vintage compiler via a fast user-space DOS runner compatible with your host (e.g., emu2 on macOS/Linux; dosemu2 if DPMI/286+ protected mode is required) with compiler binaries and scratch files on a RAM disk.
⚬ Full OMF .OBJ parser: Extract LEDATA at its declared segment offset and retain complete FIXUPP metadata (location, width, mode, frame, target, displacement) plus any inline addends encoded in LEDATA.
⚬ Sound 3-state comparator:
  ⚬ Compare non-fixup bytes strictly.
  ⚬ For each fixup, compute the exact expected target operand from symbols.json (including rel16 end-of-instruction displacement math (callee_ip - (routine_ip + off + 2)) & 0xFFFF and inline addends).
  ⚬ Enforce bidirectional loader-relocation equality (expected_reloc_sites == target_reloc_sites).
  ⚬ Return MATCH (all bytes, bindings, and relocations verified), MISMATCH (proven difference or out-of-bounds fixup), or INCONCLUSIVE (unresolved symbol binding or unsupported fixup type).
  ⚬ Disassemble unmasked original bytes with fixup/symbol annotations only on MISMATCH.
⚬ Mutation-test the verifier: Micro-link a tiny synthetic module with known layout, assert MATCH, then intentionally break it (swap two callees, drop a segment fixup, alter an inline addend) and assert MISMATCH.
⚬ Benchmark the loop: Measure cold and warm p50/p95 latency from edited source to final verdict on your actual host machine.

Phase 3: Bottom-Up Reconstruction Loop

Work systematically to minimize register-allocation guesswork.

1. Attack in dependency order: Start with leaf functions (zero callees) to lock down global variable types and struct field offsets. Group work by .OBJ module/segment to preserve static data and constant-pool ordering.
2. Maintain shared headers (types.h / globals.h): Fix struct layouts and integer signedness early; one corrected field width often snaps multiple downstream routines into a match.
3. Keep a compiler-quirk log (QUIRKS.md): Document non-obvious source idioms required to coax exact instruction selection (e.g., register variable ordering, loop inversion triggers, cast idioms).
4. Automate with guardrails (if using AI agents): Expose the verifier as a single CLI/MCP tool. Forbid inline assembly, raw byte emission, and per-function flag overrides in the harness so MATCH always means genuine source-level equivalence.

Phase 4: Module Linking & Regression Gates

Transition from isolated routine matches to a working, reproducible binary.

⚬ Parallel regression gate: Run all MATCH routines across CPU cores on every header or shared-type change (verify.py --all) to catch accidental regressions immediately.
⚬ Module-level link checks: Periodically link completed .OBJ files together with the original linker to verify cross-function call distances, segment packing, and static data layout.
⚬ Milestone tracking: Track progress by bytes matched per segment (matched_bytes / total_game_bytes) rather than function count, keeping INCONCLUSIVE routines visibly separated from verified MATCH routines.
