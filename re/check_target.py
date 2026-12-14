"""Check the supplied DOS release and reconstruction index without a candidate build."""
from __future__ import annotations

import hashlib
import json
import struct
from collections import Counter
from pathlib import Path

from omf_mz_verifier import parse_mz_exe


HERE = Path(__file__).resolve().parent


def require(condition, message):
    if not condition:
        raise ValueError(message)


def position(item):
    return int(item["segment"], 16) * 16 + int(item["offset"], 16)


def ranges(manifest):
    return sorted(manifest["routines"] + manifest["blocks"], key=position)


def check(data, manifest):
    mz = parse_mz_exe(data)
    image = mz.load_image
    require(mz.header_bytes == 512 and len(image) == 111094, "Unexpected image layout")
    require(struct.unpack_from("<HH", data, 14) == (0x1B20, 0x400), "Unexpected SS:SP")
    require(struct.unpack_from("<HHH", data, 20) == (0x1A, 0, 0x3E), "Unexpected entry or relocation table")
    ordered = [f"{seg:04X}:{off:04X}" for seg, off in mz.reloc_records]
    require(len(ordered) == 28 and ordered == manifest["relocations"], "Wrong ordered relocations")
    for pos in mz.reloc_offsets:
        require(struct.unpack_from("<H", image, pos)[0] == 0x0F31, f"Unexpected segment at {pos:04X}")

    cursor = 0
    code = set()
    counts = Counter()
    calls = {}
    for item in ranges(manifest):
        start = position(item)
        length = item["length"]
        end = start + length
        where = f"{item['module']} {item['segment']}:{item['offset']}"
        require(item["segment"] == ("0000" if start < 0xF310 else "0F31"), f"Wrong frame for {where}")
        require(start == cursor and 0 < length and end <= len(image), f"Gap, overlap or invalid range at {where}")
        require(item["evidence"] and int(item["offset"], 16) + length <= 65536, f"Bad boundary at {where}")
        require(start - 1 not in mz.reloc_offsets and end - 1 not in mz.reloc_offsets, f"Split relocation at {where}")
        sites = [f"{p-start:04X}" for p in sorted(mz.reloc_offsets) if start <= p < end]
        require(sites == item.get("relocations", []), f"Wrong loader sites in {where}")
        require(hashlib.sha256(image[start:end]).hexdigest() == item["sha256"], f"Wrong bytes for {where}")
        kind = item["kind"]
        if kind == "code":
            require(end <= 0xF310 and item["instructions"] > 0, f"Invalid code range at {where}")
            code.add(start)
            for caller in item["callers"]:
                ip = int(caller, 16)
                opcode, delta = struct.unpack_from("<Bh", image, ip)
                require(ip not in calls and opcode == 0xE8 and (ip + 3 + delta) & 0xFFFF == start,
                        f"Wrong near call from 0000:{caller} to {where}")
                calls[ip] = start
        elif kind == "padding":
            require(not any(image[start:end]) and end % 2 == 0, f"Unexpected alignment at {where}")
        else:
            require(kind in {"state", "tables", "strings"}, f"Unclassified range at {where}")
        counts[kind] += length
        cursor = end
    require(cursor == len(image), f"Coverage ends at 0x{cursor:X}")
    for table in manifest["dispatch"]:
        targets = struct.unpack_from(f"<{table['count']}H", image, position(table))
        require([f"{ip:04X}" for ip in targets] == table["targets"], f"Changed dispatch at {table['offset']}")
        require(all(not ip or ip in code for ip in targets), f"Unbound dispatch target at {table['offset']}")
    require(hashlib.sha256(data).hexdigest() == manifest["sha256"], "Unexpected CURSE.EXE SHA-256")
    return counts, calls


def reference():
    manifest = json.loads((HERE / "manifest.json").read_text())
    path = HERE.parent / manifest["target"]
    counts, calls = check(path.read_bytes(), manifest)
    return path, manifest, counts, calls


if __name__ == "__main__":
    try:
        path, manifest, counts, calls = reference()
    except (OSError, ValueError, struct.error) as error:
        raise SystemExit(f"Reference check failed: {error}")
    print(f"{path.name} reference verified. {len(ranges(manifest))} ranges, {len(calls)} direct near calls, "
          f"{len(manifest['dispatch'])} dispatch tables. No candidate compared.")
