"""Verify the assembled CURSE.EXE. Optionally reproduce it in two source-only trees."""
from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

from build import BUILD, HERE, ORDER, build
from check_target import position, ranges, reference, require
from dos_tools import ToolError, locate
from omf_records import same_except_public_order
from verify_link import verify_link

LABEL = re.compile(r"^([A-Z_0-9]+)\s+(Near|Far|Byte|Word|Dword)\s+(CURSE_\w+):([0-9A-F]{4})", re.M)
INSTRUCTION = re.compile(r"^\d?\s*\d+\t([0-9A-F]{4})  ([0-9A-F]{2})[ :>\t](.*)")
CONTRIBUTION = re.compile(r"^ (\w{4}):(\w{4}) [0-9A-F]+ C=(CODE|DATA)\s+S=(\w+)\s+G=\S+\s+M=(\w+)\.ASM", re.M)


def check_listings(directory, manifest, calls):
    """Use actual TASM addresses and TLINK placements, including private labels."""
    symbols = json.loads((HERE / "symbols.json").read_text())
    layout = (directory / "CURSE.map").read_text(encoding="latin-1")
    bases = {}
    for segment, offset, _, frame, module in CONTRIBUTION.findall(layout):
        require(segment == symbols["frames"][frame], f"Wrong {frame} paragraph")
        bases[module.lower(), frame] = int(offset, 16)
    labels = {}
    instructions = {}
    listed_calls = {}
    for module in ORDER:
        listing = (directory / f"{module}.lst").read_text(encoding="latin-1")
        for name, kind, frame, offset in LABEL.findall(listing):
            address = bases[module, frame] + int(offset, 16)
            labels[module, name] = (kind.lower(), frame, address)
        if module == "tables":
            continue
        for line in listing.splitlines():
            if match := INSTRUCTION.match(line):
                ip = bases[module, "CURSE_CODE"] + int(match[1], 16)
                instructions[ip] = line
                if match[2] == "E8" and (callee := re.search(r"\bcall\s+(\w+)", match[3], re.I)):
                    listed_calls[ip] = callee[1].lower()
    for name, symbol in symbols["bindings"].items():
        key = symbol["owner"], name.upper()
        frame = symbol["frame"]
        expected = symbol["type"], frame, int(symbol["offset"], 16)
        require(symbol["segment"] == symbols["frames"][frame] and labels.get(key) == expected,
                f"Listing disagrees with {name}: {labels.get(key)} versus {expected}")
    require(listed_calls.keys() == calls.keys(), "Near call sites disagree with the TASM listings")
    for ip, name in listed_calls.items():
        require(int(symbols["bindings"][name]["offset"], 16) == calls[ip], f"Wrong callee at {ip:04X}")
    total = 0
    for item in ranges(manifest):
        if item["kind"] != "code":
            continue
        start = position(item)
        sites = [p for p in range(start, start + item["length"]) if p in instructions]
        require(sites and sites[0] == start and len(sites) == item["instructions"],
                f"Instruction boundaries disagree at {start:04X}")
        total += len(sites)
    print(f"Listings match {len(symbols['bindings']):,} bindings, {total:,} instructions and {len(calls)} calls")


def clean_builds(directory):
    """The isolated builders get no game files, analysis scripts, fixtures or cache."""
    with tempfile.TemporaryDirectory(prefix="curse-rebuild-") as tmp:
        trees = []
        for number in (1, 2):
            print(f"Source-only build {number}", flush=True)
            tree = Path(tmp) / str(number)
            src = tree / "re"
            shutil.copytree(HERE / "asm", src / "asm")
            for name in ("build.py", "dos_tools.py", "symbols.json"):
                shutil.copyfile(HERE / name, src / name)
            tools = src / "work/tools"
            tools.mkdir(parents=True)
            for name in ("emu2", "tasm", "tlink"):
                shutil.copy2(locate(name), tools / (name if name == "emu2" else name + ".exe"))
            subprocess.run([sys.executable, "-B", "-E", "-s", "-S", "re/build.py"],
                           cwd=tree, env={"PATH": os.defpath, "TMPDIR": str(tree)}, check=True)
            trees.append(src / "work/build")
        for name in ["CURSE.EXE", "CURSE.map", *(m + ".obj" for m in ORDER)]:
            left, right = ((tree / name).read_bytes() for tree in trees)
            if left == right:
                continue
            if name.endswith(".obj") and same_except_public_order(left, right):
                print(f"{name} differs only in the order of consecutive PUBDEF records")
            else:
                # Preserve both artifacts for inspection before the temporary trees disappear.
                evidence = HERE / "work/divergence"
                evidence.mkdir(parents=True, exist_ok=True)
                for n, data in enumerate((left, right), 1):
                    (evidence / f"{n}-{name}").write_bytes(data)
                offset = next((i for i, (a, b) in enumerate(zip(left, right)) if a != b),
                              min(len(left), len(right)))
                raise ValueError(f"Clean builds differ at {name} +0x{offset:X}. See {evidence}")
        print("Equivalent OMF records and byte-identical detailed maps and executables")
        shutil.copytree(trees[0], directory, dirs_exist_ok=True)


def verify(directory):
    path, manifest, counts, calls = reference()
    verify_link(directory, path, require_full_coverage=True)
    check_listings(directory, manifest, calls)
    total = sum(counts.values())
    print(f"Verified image {total:,}/111,094 bytes, {counts['code']:,} code and "
          f"{total - counts['code']:,} data including padding. No uncovered ranges.")
    print("  ".join(f"{key} {count:,}" for key, count in sorted(counts.items())))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--clean", action="store_true", help="build twice with fresh source and tool copies")
    mode.add_argument("--existing", action="store_true", help="check the current build without assembling")
    args = parser.parse_args()
    try:
        if args.clean:
            clean_builds(BUILD)
        elif not args.existing:
            build()
        verify(BUILD)
    except (OSError, KeyError, ValueError, ToolError, subprocess.CalledProcessError) as error:
        parser.exit(1, f"Verification failed: {error}\n")
