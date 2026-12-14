# Joystick input and startup

Run the independent object and linked comparisons with TASM 2.51 and TLINK 4.0 via [the DOS runner](dos_tools.py).

```sh
python3 -B re/verify_input.py
```

The verifier writes its test layout, OBJ, listing, MZ, map and tool metadata to `re/work/input/`. The build places the code and data contributions at `0000:0000` and `0F31:0000` and reads the reference after linking. The fixture supplies a stack, gaps, placeholder variables and a one-instruction definition of `clear_text_screen` at `0000:7957`. These are scaffolding and are excluded from the comparison. The code slices, stored timer vector and loader relocation records below match both the object comparison and the independent linked-byte comparison.

| Source | Logical start | File range, end excluded | Bytes | Loader relocation IPs |
| --- | --- | --- | ---: | --- |
| [Startup prefix](asm/startup.asm) | `0000:001A` | `021A–0281` | 103 | `002C`, `0034` |
| [Joystick buttons](asm/joystick.asm) | `0000:69BE` | `6BBE–6BCD` | 15 | None |
| [Joystick axes](asm/joystick.asm) | `0000:69CD` | `6BCD–6C4E` | 129 | None |
| [IRQ0 input handler](asm/irqinput.asm) | `0000:8C51` | `8E51–8E94` | 67 | `8C57` |
| [Saved IRQ0 vector](asm/irqinput.asm) | `0000:8C94` | `8E94–8E98` | 4 | None |

The two joystick readers occupy consecutive bytes and have zero object fixups. Their caller instructions at `0000:8C62` and `0000:8C70` resolve to `0000:69BE` and `0000:69CD`. The startup call at `0000:007E` resolves to `0000:7957` with displacement `78D6h`. The specimen links all three `SEG` words to `0F31h` and emits the same three relocation records in the same relative order as the reference.

## Joystick readers

`read_joystick_buttons` reads game port `201h`, delays with two `EB 00` jumps, complements the reading and keeps bits 4 and 5. The button result is active high in AL. DX and AH are preserved, and `AND` defines the arithmetic flags on return. The routine takes no register or stack arguments.

`read_joystick_axes` latches PIT channel 0 through port `43h`, reads the two bytes through port `40h` and keeps the initial 16-bit count in SI. It triggers the axes by writing to port `201h`, then polls the timer and both axis bits. The two-jump delays separate the hardware operations. Interrupts are disabled around each PIT latch and enabled after both bytes have been read. The reference encodes the exchange after the initial latch as `86 E0`. TASM 2.51 emits this for `xchg ah, al`.

The timer counts down. After `sub cx, si`, the signed `jge` at `0000:6A14` selects the error exit at `0000:6A4B`. Otherwise the code negates CX and records the elapsed tick count at the falling edge of each game port bit. The stack locals are X at `[BP-2]` and Y at `[BP-4]`. When both bits have cleared, the routine returns X in CX, Y in DX and carry clear. On error, CX and DX carry no measurement and carry is set. Both exits preserve AX, BX, SI and BP through a shared epilogue and return with interrupts enabled. The routine takes no register or stack arguments.

## IRQ0 handler

The preceding routines at `0000:8C26` and `0000:8C44` install and remove the INT `08h` hook via DOS functions `35h` and `25h`. They write and read the saved far vector at `CS:8C94`. The handler runs on the interrupted program's stack, enables interrupts and saves AX, CX, DX and DS. It reloads DS, then calls the joystick routines only when `input_device` equals two. It shifts the button bits into bits 0 and 1 and stores them. It stores the axis counts on success or the calibration words at `DS:99BA` and `DS:99BE` on carry. After restoring registers it far-jumps through the saved vector. The old handler still owns the interrupt return.

## Startup prefix

The DOS loader supplies ES at the program segment prefix and SS:SP from the executable header. The prefix resizes the DOS block using `SS + 40h - ES` paragraphs. It saves the linked data segment and run-time code segment in the first two CS words and sets DS to the linked data segment. It saves the PSP segment at `DS:0081`.

The block opens `curse.cfg` at `DS:0DFD` for reading. A failed open skips to the display clear call. A successful open reads eight calibration bytes into `DS:99BA`, then four single-byte configuration values into `DS:0AD3–0AD6`, then closes the handle. The reconstructed interval ends just after the common display clear call and execution continues at `0000:0081`.
