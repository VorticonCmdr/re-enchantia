"""Build the four contributions from assembly sources, with no reference input."""
from __future__ import annotations

import argparse
import json
import re
from pathlib import Path

from dos_tools import CACHE, ToolError, assemble, link, sha256

HERE = Path(__file__).resolve().parent
ASM = HERE / "asm"
BUILD = HERE / "work/build"
ORDER = ("core", "system", "logic", "tables")
INCLUDE = re.compile(r"^\s*include\s+([a-z0-9_]+\.(?:asm|inc))\s*$", re.I | re.M)


def sources(name):
    """Collect nested INCLUDEs for the DOS sandbox and assembly cache key."""
    result = {}
    pending = [ASM / f"{name}.asm"]
    while pending:
        source = pending.pop()
        if source.name in result:
            continue
        result[source.name] = source
        pending.extend(ASM / child for child in INCLUDE.findall(source.read_text("ascii")))
    return list(result.values())


def declarations(module, symbols, directory):
    # Only names and types enter the assembler. TLINK computes addresses from
    # actual contribution sizes, even when a label has moved in the source.
    by_frame = {"CURSE_CODE": [], "CURSE_DATA": []}
    for name, binding in symbols["bindings"].items():
        lines = by_frame[binding["frame"]]
        if module in binding.get("users", []):
            lines.append(f"extrn {name}:{binding['type']}")
        elif module == binding["owner"] and binding.get("users") and not binding.get("declared"):
            lines.append(f"public {name}")

    result = []
    for frame, lines in by_frame.items():
        path = directory / (frame.split("_")[1].lower() + ".def")
        path.write_text("\n".join(sorted(lines)) + "\n", encoding="ascii")
        result.append(path)
    return result


def build(directory=BUILD, cache=CACHE):
    directory.mkdir(parents=True, exist_ok=True)
    symbols = json.loads((HERE / "symbols.json").read_text())
    objects = []
    for module in ORDER:
        staging = directory / module
        staging.mkdir(exist_ok=True)
        main, *includes = sources(module)
        includes.extend(declarations(module, symbols, staging))
        obj = directory / f"{module}.obj"
        result = assemble(main, obj, includes=includes, options=("/m3", "/la"), cache_dir=cache)
        (staging / "assembly.json").write_text(json.dumps(result.metadata, indent=2) + "\n")
        objects.append(obj)
        print(f"{module:8} {obj.stat().st_size:6,} object bytes   "
              f"{'cached' if result.cache_hit else 'assembled'} in {result.seconds:.3f}s")

    output = directory / "CURSE.EXE"
    result = link(objects, output, cache_dir=cache)
    (directory / "link.json").write_text(json.dumps(result.metadata, indent=2) + "\n")
    print(f"{output}  {sha256(output.read_bytes())}")
    return output


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--out", type=Path, default=BUILD)
    parser.add_argument("--cache", type=Path, default=CACHE)
    args = parser.parse_args()
    try:
        build(args.out, args.cache)
    except (OSError, ValueError, ToolError) as error:
        parser.exit(1, f"Build failed: {error}\n")
