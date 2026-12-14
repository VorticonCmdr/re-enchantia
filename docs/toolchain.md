# Curse of Enchantia DOS build tools

The strongest reconstruction is hand-written 16-bit x86 assembly linked with Borland Turbo Link. The exact assembler and linker releases remain unresolved. No conventional C or C++ runtime was identified.

## Reconstruction result

[Full assembly builds](../re/tools.md) using TASM 2.51, 3.0 and 3.1 with TLINK 4.0 all reproduce every byte of the supplied CURSE.EXE. Their object files differ. The TASM 2.51 and TLINK 4.0 combination is a reproducible choice. The original source syntax, use of assembler macros and exact historical versions remain unknown.

## Evidence from this installation

All addresses below are hexadecimal file offsets.

| File | Length | Entry offset | SHA-256 |
| --- | ---: | --- | --- |
| CURSE.EXE | 111,606 | 0x021A | `f2c0046e07b25f408516edae5d6a66c06107971fb95c55ed770fa52a6b4ecd8d` |
| SETUP.EXE | 2,348 | 0x0200 | `f82e04824abc6c437d9d933c51cdb4036485555583c1802efa417ed65048852b` |

Both MZ files carry `01 00 FB 30 6A 72` at 0x1C, have relocation tables at 0x3E and have a 512-byte header. All 28 game relocations point to the same data segment, 0x0F31. The MZ lengths account for the entire files. There is no appended symbol trailer.

At entry, both programs compute a DOS allocation size from SS and ES and invoke interrupt 21h with AH=4Ah. CURSE.EXE saves segment values in the code segment, sets DS, then opens and reads the configuration directly via DOS. The filename at 0x1030D is `curse.cfg`. Both files share 144 identical bytes of joystick polling and timing code at 0x6BBE and 0x06FC respectively. At 0x6F8C the game uses a stack frame but also consumes arguments in AX and DS:SI, reads a sprite header with LODSW and accesses stack arguments. These conventions and the startup sequence support the assembly interpretation. They cannot exclude individual compiled modules.

The in-game credits at 0x1ACE2 identify Ian Sabine for 8086 code. The [game manual](https://www.mocagh.org/miscgame/enchantia-manual.pdf#page=9) also credits him for the IBM PC version. This establishes authorship, not a tool version.

I compared the code ranges [0x200, 0xF510) and [0x200, 0x790) against Borland C++ 2.0, 3.0 and 3.1 startup objects (`c0?.obj`) and runtime libraries (`c?.lib`). For exact 16-byte windows with at least six distinct byte values, the sole match was `0123456789ABCDEF` at 0x7C36 in CURSE.EXE. This is a digit table. The comparison cannot rule out relocated, customized or other library code.

## Why the version byte is ambiguous

[Ralf Brown's Interrupt List](https://fd.lod.bz/rbil/interrup/dos_kernel/214b.html) identifies 0x1E as the TLINK marker and interprets 0x1F as packed major and minor numbers. Taken literally, 0x30 would imply 3.0. Checking the linker's own output routine shows why that inference is unsafe.

The Borland C++ 2.0 copy of TLINK.EXE has SHA-256 `81701462d0c3f59d774dd7b0f193eb9945ef9568dfec14b5abacf5a4d02c837c`. Its version banner at 0x464 identifies **4.0**. Its code at 0x7A89 writes these words to the output header buffer.

```asm
mov word ptr [049Ah], 5A4Dh    ; MZ
mov word ptr [04B8h], 30FBh    ; offset 1Eh
mov word ptr [04BAh], 726Ah    ; offset 20h
```

These stores emit exactly the game's signature. This is independent of the header on TLINK.EXE itself. As a control, the inspected TLINK 5.0 and 5.1 output routines both write `FB 50 6A 72`.

Two plausible period combinations are [Turbo Assembler 2.0 with TLINK 3.0](https://bitsavers.trailing-edge.com/pdf/borland/turbo_assembler/Turbo_Assembler_Version_2.0_Users_Guide_1990.pdf#page=27) and [Turbo Assembler 2.51 with TLINK 4.0](https://github.com/abedegno/borland-reborn/blob/main/docs/SETUP.md). A compatible assembler could also be used independently of the linker. The executables do not establish which pairing was used. A surviving build log, versioned object records or a developer account would help distinguish them.
