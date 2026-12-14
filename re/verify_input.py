"""Assemble, link and check the phase 3 specimen against the supplied CURSE.EXE."""

import hashlib
import json
import struct
from pathlib import Path

from dos_tools import ToolError, assemble, link
from omf_mz_verifier import (
    RoutineSpec,
    SymbolBinding,
    VerdictStatus,
    parse_mz_exe,
    parse_omf_obj,
    verify_object_range,
)


RE = Path(__file__).resolve().parent
WORK = RE / "work/input"
CODE = "CURSE_CODE"
DATA = "CURSE_DATA"
DATA_SEGMENT = 0x0F31

# The placeholder procedure, variables and gaps are link scaffolding.
SOURCE = """\
.8086
CURSE_CODE SEGMENT PARA PUBLIC 'CODE'
ASSUME CS:CURSE_CODE, DS:CURSE_DATA

saved_data_segment DW 0
saved_code_segment DW 0
ORG 001Ah
INCLUDE STARTUP.ASM

ORG 69BEh
INCLUDE JOYSTICK.ASM

ORG 7957h
clear_text_screen PROC NEAR
    ret
clear_text_screen ENDP

ORG 8C51h
INCLUDE IRQINPUT.ASM

ORG 0F310h
CURSE_CODE ENDS

CURSE_DATA SEGMENT PARA PUBLIC 'DATA'
ORG 0081h
psp_segment DW 0
ORG 0AD3h
config_option_ad3 DB 0
config_option_ad4 DB 0
input_device DB 0
config_option_ad6 DB 0
ORG 0DFDh
curse_config_filename DB 'curse.cfg', 0
ORG 99BAh
joystick_calibration DW 2 DUP (0)
joystick_calibration_y DW 2 DUP (0)
ORG 99C3h
joystick_buttons DB 0
joystick_x DW 0
joystick_y DW 0
CURSE_DATA ENDS

CURSE_STACK SEGMENT PARA STACK 'STACK'
DW 200h DUP (?)
CURSE_STACK ENDS
END startup
"""

RANGES = (
    RoutineSpec("startup", 0, 0x001A, 103),
    RoutineSpec("read_joystick_buttons", 0, 0x69BE, 15),
    RoutineSpec("read_joystick_axes", 0, 0x69CD, 129),
    RoutineSpec("joystick", 0, 0x69BE, 144),
    RoutineSpec("joystick_timer_interrupt", 0, 0x8C51, 67),
    RoutineSpec("saved_timer_vector", 0, 0x8C94, 4),
)
RELOCATIONS = ((0, 0x002C), (0, 0x0034), (0, 0x8C57))
NEAR_CALLS = ((0x007E, 0x7957), (0x8C62, 0x69BE), (0x8C70, 0x69CD))


def build():
    WORK.mkdir(parents=True, exist_ok=True)
    source = WORK / "input.asm"
    source.write_text(SOURCE, encoding="ascii")
    obj = WORK / "input.obj"
    exe = WORK / "input.exe"
    includes = [RE / "asm" / name for name in ("startup.asm", "joystick.asm", "irqinput.asm")]
    assembly = assemble(source, obj, includes=includes)
    linked = link([obj], exe)
    for action, run in (("assemble", assembly), ("link", linked)):
        (WORK / f"{action}.json").write_text(json.dumps(run.metadata, indent=2) + "\n")
    return parse_omf_obj(obj.read_bytes()), parse_mz_exe(exe.read_bytes())


def require(condition, message):
    if not condition:
        raise ValueError(message)


def check_object(reference, obj):
    code = obj.segdefs.index(CODE) + 1
    data = obj.segdefs.index(DATA) + 1
    segments = {code: SymbolBinding(0, 0), data: SymbolBinding(DATA_SEGMENT, 0)}
    for spec in RANGES:
        if spec.name != "joystick":
            require(obj.pubdefs.get(spec.name.upper()) == (code, spec.offset),
                    f"Unexpected OBJ label address for {spec.name}")
        result = verify_object_range(reference, spec, obj, code, spec.offset, {}, segments=segments)
        require(result.status == VerdictStatus.MATCH,
                f"OBJ {spec.name} {result.status.value}\n" + "\n".join(result.reasons + result.diagnostics))
        print(f"OBJ {spec.name:<25} MATCH  {spec.length:3} bytes")

    buttons, axes, combined = RANGES[1:4]
    require(axes.offset - buttons.offset == 15, "Joystick entries must be 15 bytes apart")
    require(not any(combined.offset <= fixup.offset < combined.offset + combined.length
                    for fixup in obj.seg_fixups.get(code, ())), "Unexpected joystick OBJ fixup")


def check_linked(reference, linked):
    expected_records = tuple((segment, offset) for segment, offset in reference.reloc_records
                             if any(spec.segment == segment and spec.offset <= offset < spec.offset + spec.length
                                    for spec in RANGES))
    require(expected_records == RELOCATIONS, "Unexpected reference relocations in phase 3 ranges")
    require(linked.reloc_records == expected_records,
            f"Linked relocation records differ: {linked.reloc_records!r} != {expected_records!r}")

    for spec in RANGES:
        start = spec.offset + 16 * spec.segment
        end = start + spec.length
        require(end <= len(linked.load_image), f"Linked image ends before {spec.name}")
        expected = reference.load_image[start:end]
        actual = linked.load_image[start:end]
        for index, (reference_byte, linked_byte) in enumerate(zip(expected, actual)):
            if reference_byte != linked_byte:
                raise ValueError(f"Linked {spec.name} differs at reference file "
                                 f"{reference.header_bytes + start + index:05X}, "
                                 f"{spec.segment:04X}:{spec.offset + index:04X} "
                                 f"({reference_byte:02X} != {linked_byte:02X})")
        print(f"MZ  {spec.name:<25} MATCH  {spec.length:3} bytes")

    for ip, target_ip in NEAR_CALLS:
        opcode, displacement = struct.unpack_from("<Bh", linked.load_image, ip)
        require(opcode == 0xE8 and (ip + 3 + displacement) & 0xFFFF == target_ip,
                f"Linked near call at 0000:{ip:04X} does not reach 0000:{target_ip:04X}")
        print(f"MZ  near call 0000:{ip:04X} -> 0000:{target_ip:04X}")
    print("MZ  loader relocations " + ", ".join(f"{segment:04X}:{offset:04X}"
                                                for segment, offset in linked.reloc_records))


def main():
    try:
        obj, linked = build()
        manifest = json.loads((RE / "manifest.json").read_text())
        reference_bytes = (RE.parent / manifest["target"]).read_bytes()
        require(hashlib.sha256(reference_bytes).hexdigest() == manifest["sha256"],
                "Unexpected reference executable SHA-256")
        reference = parse_mz_exe(reference_bytes)
        check_object(reference, obj)
        check_linked(reference, linked)
    except (OSError, ValueError, ToolError) as error:
        raise SystemExit(f"Input verification failed: {error}") from error


if __name__ == "__main__":
    main()
