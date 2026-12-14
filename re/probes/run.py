#!/usr/bin/env python3
"""Build the assembly probes and compare their object, map and MZ artifacts."""

import argparse
from dataclasses import asdict
import json
from pathlib import Path
import statistics
import struct
import sys
import tempfile


SOURCES = Path(__file__).resolve().parent
sys.path.insert(0, str(SOURCES.parent))

from dos_tools import ToolError, assemble, link, sha256
from omf_mz_verifier import parse_mz_exe, parse_omf_obj


WORK = SOURCES.parent / "work/probes"
LOCAL_TOOLS = SOURCES.parent / "work/tools"
NEIGHBOR = SOURCES.parent.parent.parent / "CKeen4/work/tc"
ASSEMBLER_PROBES = [
    ("encodes", "encodes", (), ("values.inc",)),
    ("branches", "branches", (), ()),
    ("branches2", "branches", ("/m2",), ()),
    ("frames", "frames", (), ()),
    ("fix_a", "fix_a", (), ()),
    ("fix_b", "fix_b", (), ()),
]


def artifacts(run, destination):
    result = {"cache_key": run.key, **run.metadata}
    destination.write_text(json.dumps(result, indent=2, sort_keys=True) + "\n")
    destination.with_suffix(".log").write_text(run.log)
    return result


def omf_fields(path):
    raw = path.read_bytes()
    module = parse_omf_obj(raw)
    data = []
    for record in module.data_records:
        pos = record.record_offset
        length = struct.unpack_from("<H", raw, pos + 1)[0]
        payload = raw[pos + 3:pos + 2 + length]
        data.append({**asdict(record), "payload_sha256": sha256(payload)})
    fields = {
        "segments": [asdict(item) for item in module.segments],
        "groups": [asdict(item) for item in module.groups],
        "externals": list(zip(module.extdefs, module.external_types)),
        "publics": [asdict(item) for item in module.publics],
        "data_records": data,
        "fixups": [{"segment": segment, **asdict(item)}
                   for segment, items in module.seg_fixups.items() for item in items],
    }
    for record_type in ("segments", "data_records", "fixups"):
        for item in fields[record_type]:
            item.pop("record_offset")
    return fields


def build_objects(destination, tool, runner):
    destination.mkdir(parents=True, exist_ok=True)
    results = {}
    for name, source, options, includes in ASSEMBLER_PROBES:
        output = destination / f"{name}.obj"
        run = assemble(SOURCES / f"{source}.asm", output,
                       options=options, includes=[SOURCES / item for item in includes],
                       tool=tool, runner=runner)
        results[name] = artifacts(run, destination / f"{name}.asm.json")
        results[name]["omf_fields"] = omf_fields(output)
    return results


def compare_objects(baseline, candidate):
    return {name: {"obj_equal": baseline[name]["outputs"]["OUTPUT.OBJ"] == run["outputs"]["OUTPUT.OBJ"],
                   "omf_fields_equal": baseline[name]["omf_fields"] == run["omf_fields"]}
            for name, run in candidate.items()}


def link_case(destination, name, objects, *, options=(), tool=None, runner=None):
    output = destination / f"{name}.exe"
    run = link(objects, output, options=options, tool=tool, runner=runner)
    evidence = artifacts(run, destination / f"{name}.link.json")
    blob = output.read_bytes()
    mz = parse_mz_exe(blob)
    min_alloc, max_alloc, ss, sp, _, ip, cs, reloc_table = struct.unpack_from("<8H", blob, 10)
    return {
        "run": evidence,
        "file_bytes": len(blob),
        "header_bytes": mz.header_bytes,
        "header_sha256": sha256(blob[:mz.header_bytes]),
        "header_marker": blob[0x1C:0x22].hex(" "),
        "load_bytes": len(mz.load_image),
        "load_sha256": sha256(mz.load_image),
        "minimum_allocation_paragraphs": min_alloc,
        "maximum_allocation_paragraphs": max_alloc,
        "entry": f"{cs:04X}:{ip:04X}",
        "initial_stack": f"{ss:04X}:{sp:04X}",
        "relocation_table_file_offset": reloc_table,
        "relocations": [f"{seg:04X}:{off:04X}" for seg, off in mz.reloc_records],
    }


def compare_links(baseline, candidate):
    return {
        "map_equal": baseline["run"]["outputs"]["OUTPUT.MAP"] == candidate["run"]["outputs"]["OUTPUT.MAP"],
        "mz_equal": baseline["run"]["outputs"]["OUTPUT.EXE"] == candidate["run"]["outputs"]["OUTPUT.EXE"],
        "header_equal": baseline["header_sha256"] == candidate["header_sha256"],
        "load_image_equal": baseline["load_sha256"] == candidate["load_sha256"],
        "ordered_relocations_equal": baseline["relocations"] == candidate["relocations"],
    }


def benchmark(destination, runner, assembler, linker):
    samples = {"assemble": {"cold": [], "warm": []}, "link": {"cold": [], "warm": []}}
    destination.mkdir(parents=True, exist_ok=True)
    for _ in range(5):
        with tempfile.TemporaryDirectory(prefix="timing-", dir=destination) as folder:
            work = Path(folder)
            outputs = [work / "fix_a.obj", work / "fix_b.obj"]
            for run_type in ("cold", "warm"):
                for name, output in zip(("fix_a", "fix_b"), outputs):
                    run = assemble(SOURCES / f"{name}.asm", output,
                                   cache_dir=work / "cache", runner=runner, tool=assembler)
                    if run.cache_hit != (run_type == "warm"):
                        raise ValueError(f"Expected a {run_type} assembly cache for {name}")
                    samples["assemble"][run_type].append(run.seconds * 1000)
                run = link(outputs, work / "fixture.exe", cache_dir=work / "cache",
                           runner=runner, tool=linker)
                if run.cache_hit != (run_type == "warm"):
                    raise ValueError(f"Expected a {run_type} link cache")
                samples["link"][run_type].append(run.seconds * 1000)
    return {stage: {kind: {"samples_ms": [round(x, 3) for x in values],
                           "median_ms": round(statistics.median(values), 3)}
                    for kind, values in by_kind.items()} for stage, by_kind in samples.items()}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, default=WORK)
    parser.add_argument("--emu2", type=Path)
    parser.add_argument("--tasm251", type=Path)
    parser.add_argument("--tlink40", type=Path)
    parser.add_argument("--tasm20", type=Path)
    parser.add_argument("--tlink30", type=Path)
    args = parser.parse_args()

    assemblers = {
        "tasm251": args.tasm251,
        "tasm20": args.tasm20 or LOCAL_TOOLS / "tasm20.exe",
        "tasm30": NEIGHBOR / "bc30/BIN/tasm.exe",
        "tasm31": NEIGHBOR / "bc31/BIN/tasm.exe",
    }
    linkers = {"tlink40": args.tlink40, "tlink30": args.tlink30 or LOCAL_TOOLS / "tlink30.exe"}
    assemble_evidence = {}
    link_evidence = {}
    failures = {}
    untested = []
    try:
        for assembler_name, assembler in assemblers.items():
            if assembler_name != "tasm251" and not assembler.is_file():
                untested.append(f"{assembler_name} unavailable at {assembler}")
                continue
            directory = args.output / f"{assembler_name}-tlink40"
            try:
                assemble_evidence[assembler_name] = build_objects(directory, assembler, args.emu2)
            except (ToolError, ValueError) as err:
                if assembler_name == "tasm251":
                    raise
                failures[assembler_name] = str(err)
                continue
            objects = [directory / "fix_a.obj", directory / "fix_b.obj"]
            for linker_name, linker in linkers.items():
                if linker_name != "tlink40" and not linker.is_file():
                    continue
                pair = f"{assembler_name}-{linker_name}"
                try:
                    link_evidence[pair] = link_case(args.output / pair, "fixture", objects,
                                                    tool=linker, runner=args.emu2)
                except (ToolError, ValueError) as err:
                    if pair == "tasm251-tlink40":
                        raise
                    failures[pair] = str(err)
        if not linkers["tlink30"].is_file():
            untested.append(f"tlink30 unavailable at {linkers['tlink30']}")
        baseline_dir = args.output / "tasm251-tlink40"
        new_order = [baseline_dir / "fix_b.obj", baseline_dir / "fix_a.obj"]
        try:
            link_case(baseline_dir, "reversed", new_order, tool=args.tlink40, runner=args.emu2)
        except ToolError as err:
            (baseline_dir / "reversed.log").write_text(f"{err}\n")
            reversed_link = {"error": str(err)}
        else:
            reversed_link = {"result": "linked successfully", "output": "reversed.exe"}
        initialization = link_case(baseline_dir, "initialize", list(reversed(new_order)),
                                   options=("/i",), tool=args.tlink40, runner=args.emu2)
        baseline = link_evidence["tasm251-tlink40"]
        report = {
            "untested": untested,
            "failures": failures,
            "assemblies": assemble_evidence,
            "object_comparisons": {name: compare_objects(assemble_evidence["tasm251"], results)
                                   for name, results in assemble_evidence.items() if name != "tasm251"},
            "links": link_evidence,
            "link_comparisons": {pair: compare_links(baseline, result)
                                 for pair, result in link_evidence.items() if result is not baseline},
            "initialize": {"link": initialization, "comparison": compare_links(baseline, initialization)},
            "reverse": reversed_link,
            "timing": benchmark(args.output, args.emu2, args.tasm251, args.tlink40),
        }
        output = args.output / "report.json"
        output.write_text(json.dumps(report, indent=2, sort_keys=True) + "\n")
    except (OSError, ToolError, ValueError) as err:
        parser.exit(1, f"{err}\n")
    for pair, observation in link_evidence.items():
        print(f"{pair}: {observation['file_bytes']} bytes, MZ marker {observation['header_marker']}")
    for reason in untested:
        print(f"Untested: {reason}")
    for candidate, error in failures.items():
        print(f"{candidate} failed\n{error}")
    print(output)


if __name__ == "__main__":
    main()
