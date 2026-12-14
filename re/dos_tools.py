#!/usr/bin/env python3
"""Run real-mode Borland tools headlessly in isolated emu2 DOS directories."""

import argparse
import hashlib
import json
import os
import re
import shutil
import subprocess
import tempfile
import time
from dataclasses import dataclass
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
WORK = ROOT / "re/work/tools"
CACHE = WORK / "cache"
DEFAULT_TOOL_PATHS = {
    "emu2": ROOT.parent / "Reachfor/compiler/bin/emu2",
    "tasm": ROOT.parent / "CKeen4/work/tc/bc20/BIN/tasm.exe",
    "tlink": ROOT.parent / "CKeen4/work/tc/bc20/BIN/tlink.exe",
}
DOS_BASENAME = re.compile(r"[A-Z0-9_]{1,8}(?:\.[A-Z0-9_]{1,3})?")
DOS_OPTION = re.compile(r"/[A-Za-z0-9_./:=+\\-]+")
DOS_ENV = ("PATH=C:\\", "TEMP=C:\\")
SOURCE_MTIME = 946684800  # 2000-01-01 UTC, representable as a DOS file date.


class ToolError(RuntimeError):
    pass


@dataclass(frozen=True)
class ToolRun:
    key: str
    cache_hit: bool
    seconds: float
    log: str
    metadata: dict


def locate(name, requested=None):
    explicit = requested or os.environ.get(f"ENCHANTIA_{name.upper()}")
    if explicit:
        path = Path(explicit).expanduser().resolve()
        if path.is_file():
            return path
        raise ToolError(f"{name} does not exist at {path}")
    local = WORK / ("emu2" if name == "emu2" else f"{name}.exe")
    installed = shutil.which(name) if name == "emu2" else None
    for candidate in (local, installed, DEFAULT_TOOL_PATHS[name]):
        if candidate and Path(candidate).is_file():
            return Path(candidate).resolve()
    raise ToolError(f"Locate {name} with ENCHANTIA_{name.upper()} or install it at {local}")


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def _json(data):
    return (json.dumps(data, indent=2, sort_keys=True) + "\n").encode("utf-8")


def _dos_source(name):
    upper_name = name.upper()
    if DOS_BASENAME.fullmatch(upper_name) and upper_name.endswith(".ASM"):
        return upper_name
    return "SOURCE.ASM"


def _run_process(argv, directory, environment, timeout):
    try:
        return subprocess.run(argv, cwd=directory, env=environment,
                              stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                              stderr=subprocess.STDOUT, timeout=timeout, check=False)
    except subprocess.TimeoutExpired as err:
        raise ToolError(f"{Path(argv[0]).name} timed out after {timeout:g}s") from err
    except OSError as err:
        raise ToolError(f"Cannot run {argv[0]} ({err})") from err


def _write_atomic(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as pending:
        temporary = Path(pending.name)
        try:
            pending.write(data)
            pending.close()
            temporary.replace(path)
        finally:
            temporary.unlink(missing_ok=True)


def _run(name, source_files, arguments, options, outputs, *, runner, tool, cache_dir, timeout):
    started = time.monotonic()
    if any(not DOS_OPTION.fullmatch(option) for option in options):
        raise ToolError("Expected a DOS switch in each option, e.g. /m2")
    runner = locate("emu2", runner)
    tool = locate(name, tool)
    tool_bytes = tool.read_bytes()
    identity = {
        "schema": 3,
        "runner_sha256": sha256(runner.read_bytes()),
        "tool": name,
        "tool_sha256": sha256(tool_bytes),
        "dos_environment": list(DOS_ENV),
        "source_mtime": SOURCE_MTIME,
        "options": list(options),
        "arguments": list(arguments),
        "inputs": [{"name": filename, "sha256": sha256(data)} for filename, data in source_files],
    }
    key = sha256(_json(identity))
    cache_dir = Path(cache_dir).resolve()
    entry = cache_dir / key
    expected = (*outputs, "metadata.json", "dos.log")
    cache_hit = all((entry / filename).is_file() for filename in expected)
    if not cache_hit:
        cache_dir.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory(prefix="dos-", dir=cache_dir) as temporary:
            directory = Path(temporary)
            dos_directory = directory / "drive"
            publication = directory / "result"
            dos_directory.mkdir()
            publication.mkdir()
            for filename, data in source_files:
                staged = dos_directory / filename
                staged.write_bytes(data)
                os.utime(staged, (SOURCE_MTIME, SOURCE_MTIME))
            program = f"{name.upper()}.EXE"
            (dos_directory / program).write_bytes(tool_bytes)
            environment = {"LC_ALL": "C", "TZ": "UTC", "EMU2_DRIVE_C": os.fspath(dos_directory),
                           "EMU2_CWD": "C:\\", "EMU2_DEFAULT_DRIVE": "C:",
                           "EMU2_PROGNAME": f"C:\\{program}"}
            version = _run_process([runner, "-h"], dos_directory, environment, timeout)
            argv = [runner, program, *options, *arguments, "--", *DOS_ENV]
            result = _run_process(argv, dos_directory, environment, timeout)
            # emu2 writes DOS output filenames in lowercase on case-sensitive hosts.
            files = {path.name.upper(): path for path in dos_directory.iterdir()}
            if result.returncode or any(filename not in files for filename in outputs):
                decoded = result.stdout.decode("cp437", errors="replace").strip()
                details = decoded or "No DOS diagnostics"
                missing = ", ".join(filename for filename in outputs if filename not in files)
                raise ToolError(f"{program} exited with status {result.returncode}"
                                f"{f' and did not generate {missing}' if missing else ''}\n{details}")
            for filename in outputs:
                shutil.copyfile(files[filename], publication / filename)
            (publication / "dos.log").write_bytes(result.stdout)
            metadata = {
                **identity,
                "runner_version": version.stdout.decode("utf-8", errors="replace").split("\n", 1)[0].strip(),
                "dos_command": argv[1:-len(DOS_ENV) - 1],
                "response_files": {filename: data.decode("ascii") for filename, data in source_files
                                   if filename == "LINK.RSP"},
                "tool_banner": result.stdout.decode("cp437", errors="replace").split("\n", 1)[0].strip(),
                "outputs": {filename: sha256((publication / filename).read_bytes()) for filename in outputs},
            }
            (publication / "metadata.json").write_bytes(_json(metadata))
            try:
                publication.rename(entry)
            except OSError:
                if not all((entry / filename).is_file() for filename in expected):
                    raise

    metadata = json.loads((entry / "metadata.json").read_bytes())
    for filename, destination in outputs.items():
        _write_atomic(destination, (entry / filename).read_bytes())
    log = (entry / "dos.log").read_bytes().decode("cp437", errors="replace")
    return ToolRun(key, cache_hit, time.monotonic() - started, log, metadata)


def assemble(source, output, *, includes=(), options=(), runner=None, tool=None,
             cache_dir=CACHE, timeout=30):
    source = Path(source)
    output = Path(output)
    if output.suffix.lower() != ".obj":
        raise ToolError("The assembler output must have an .obj extension")
    source_name = _dos_source(source.name)
    source_files = [(source_name, source.read_bytes())]
    seen = {source_name, "TASM.EXE", "OUTPUT.OBJ", "OUTPUT.LST"}
    for include in map(Path, includes):
        filename = include.name.upper()
        if not DOS_BASENAME.fullmatch(filename) or filename in seen:
            raise ToolError(f"Include must have a unique DOS 8.3 filename, found {include.name}")
        seen.add(filename)
        source_files.append((filename, include.read_bytes()))
    return _run("tasm", source_files, (f"{source_name},OUTPUT.OBJ,OUTPUT.LST",),
                ("/l", *options), {"OUTPUT.OBJ": output, "OUTPUT.LST": output.with_suffix(".lst")},
                runner=runner, tool=tool, cache_dir=cache_dir, timeout=timeout)


def link(objects, output, *, options=(), runner=None, tool=None, cache_dir=CACHE, timeout=30):
    output = Path(output)
    if output.suffix.lower() != ".exe":
        raise ToolError("The linker output must have an .exe extension")
    sources = [(f"O{index:07d}.OBJ", Path(path).read_bytes())
               for index, path in enumerate(objects, 1)]
    if not sources:
        raise ToolError("Pass at least one object to link")
    # TLINK accepts a plus at the end of a response-file line to continue an object list.
    objects_list = "+\r\n".join(filename for filename, _ in sources)
    response = f"{objects_list},OUTPUT.EXE,OUTPUT.MAP\r\n".encode("ascii")
    sources.append(("LINK.RSP", response))
    return _run("tlink", sources, ("@LINK.RSP",), ("/m", "/s", "/n", *options),
                {"OUTPUT.EXE": output, "OUTPUT.MAP": output.with_suffix(".map")},
                runner=runner, tool=tool, cache_dir=cache_dir, timeout=timeout)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="action", required=True)
    assembly = commands.add_parser("assemble", help="write an OMF object and listing")
    assembly.add_argument("source", type=Path)
    assembly.add_argument("-I", "--include", type=Path, action="append", default=[])
    linker = commands.add_parser("link", help="write a DOS MZ image and detailed map")
    linker.add_argument("objects", type=Path, nargs="+")
    for command in (assembly, linker):
        command.add_argument("-o", "--output", type=Path, required=True)
        command.add_argument("--option", action="append", default=[], help="append a DOS tool switch")
        command.add_argument("--emu2", type=Path, help="override the emu2 executable")
        command.add_argument("--tool", type=Path, help="override the TASM or TLINK DOS executable")
        command.add_argument("--cache-dir", type=Path, default=CACHE)
        command.add_argument("--timeout", type=float, default=30)
        command.add_argument("--metadata", type=Path, help="write hashes and DOS command to JSON")
    args = parser.parse_args()
    kwargs = {"options": args.option, "runner": args.emu2, "tool": args.tool,
              "cache_dir": args.cache_dir, "timeout": args.timeout}
    try:
        if args.action == "assemble":
            run = assemble(args.source, args.output, includes=args.include, **kwargs)
        else:
            run = link(args.objects, args.output, **kwargs)
        if args.metadata is not None:
            _write_atomic(args.metadata, _json(run.metadata))
    except (OSError, ToolError) as err:
        parser.exit(1, f"{err}\n")
    print(run.log, end="")
    status = "cached" if run.cache_hit else "ran DOS tool"
    print(f"{args.output} ({status}, {run.seconds:.3f}s)")


if __name__ == "__main__":
    main()
