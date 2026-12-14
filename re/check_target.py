"""Check the reference executable and manifest. This does not verify candidate code."""

import hashlib
import json
import struct
from pathlib import Path

from omf_mz_verifier import RoutineSpec, parse_mz_exe


def require(condition, message):
    if not condition:
        raise ValueError(message)


def check(data, manifest):
    require(hashlib.sha256(data).hexdigest() == manifest["sha256"], "Unexpected CURSE.EXE SHA-256")
    image = parse_mz_exe(data)
    require(image.header_bytes == 512 and len(image.load_image) == 111094, "Unexpected image layout")
    require(struct.unpack_from("<HH", data, 20) == (0x1A, 0), "Unexpected entry IP and CS")
    require(len(image.reloc_offsets) == 28, "Expected 28 distinct loader relocations")
    for pos in image.reloc_offsets:
        word = struct.unpack_from("<H", image.load_image, pos)[0]
        require(word == 0x0F31, f"Unexpected segment at image offset {pos:04X}")

    spans = []
    for item in manifest["routines"]:
        spec = RoutineSpec(item["name"], int(item["segment"], 16), int(item["offset"], 16), item["length"])
        start = (spec.segment << 4) + spec.offset
        end = start + spec.length
        require(spec.length > 0 and spec.offset + spec.length <= 65536, f"Invalid range for {spec.name}")
        require(all(end <= a or b <= start for a, b in spans), f"Overlap at {spec.name}")
        spans.append((start, end))
        code, sites = image.slice_routine(spec)
        require(not sites and start - 1 not in image.reloc_offsets, f"Relocation touches {spec.name}")
        require(hashlib.sha256(code).hexdigest() == item["sha256"], f"Wrong slice for {spec.name}")
        ip = int(item["caller_ip"], 16)
        opcode, delta = struct.unpack_from("<Bh", image.load_image, (spec.segment << 4) + ip)
        require(opcode == 0xE8 and (ip + 3 + delta) & 0xFFFF == spec.offset, f"Wrong caller for {spec.name}")
        print(f"{spec.name}  {spec.segment:04X}:{spec.offset:04X}  {spec.length} bytes")


if __name__ == "__main__":
    directory = Path(__file__).resolve().parent
    manifest = json.loads((directory / "manifest.json").read_text())
    try:
        check((directory.parent / manifest["target"]).read_bytes(), manifest)
    except (OSError, ValueError, struct.error) as error:
        raise SystemExit(f"Reference check failed: {error}")
    print("Reference checks passed. No reconstructed code was compared.")
