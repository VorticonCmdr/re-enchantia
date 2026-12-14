#!/usr/bin/env python3
"""Verify a 16-bit TLINK /s map and its OMF inputs against a linked MZ executable."""

from __future__ import annotations

import argparse
import re
import struct
from collections import defaultdict
from dataclasses import dataclass
from pathlib import Path, PureWindowsPath

from omf_mz_verifier import (RoutineSpec, SymbolBinding, VerdictStatus, parse_mz_exe,
                            parse_omf_obj, verify_object_range)
from omf_records import OmfModule


@dataclass(frozen=True)
class _Segment:
    name: str
    class_name: str
    start: int
    length: int


@dataclass(frozen=True)
class _Contribution:
    name: str
    class_name: str
    group: str | None
    module: str
    address: SymbolBinding
    length: int
    acbp: int


@dataclass
class _LinkMap:
    segments: list[_Segment]
    contributions: list[_Contribution]
    publics: dict[str, SymbolBinding]
    entry: tuple[int, int]


_ADDRESS = r"([0-9A-Fa-f]{4}):([0-9A-Fa-f]{4})"
_DETAIL = re.compile(_ADDRESS + r"\s+([0-9A-Fa-f]+)\s+C=(\S*)\s+S=(\S*)\s+G=(\S+)\s+M=(\S+)\s+ACBP=([0-9A-Fa-f]{2})")
_SUMMARY = re.compile(r"([0-9A-Fa-f]+)H\s+([0-9A-Fa-f]+)H\s+([0-9A-Fa-f]+)H\s+(\S+)\s+(\S+)")
_PUBLIC = re.compile(_ADDRESS + r"\s+(?:idle\s+)?(\S+)")
_ENTRY = re.compile(r"Program entry point at " + _ADDRESS, re.IGNORECASE)


def _address(segment: str, offset: str) -> SymbolBinding:
    return SymbolBinding(int(segment, 16), int(offset, 16))


def _read_map(path: Path) -> _LinkMap:
    segments, contributions = [], []
    by_name: dict[str, SymbolBinding] = {}
    by_value: dict[str, SymbolBinding] = {}
    section, entry = None, None
    for number, line in enumerate(path.read_text(encoding='latin-1').splitlines(), 1):
        line = line.strip()
        if not line:
            continue
        columns = line.lower().split()
        if columns[:3] == ['start', 'stop', 'length']:
            section = 'summary'
        elif line == 'Detailed map of segments':
            section = 'detailed'
        elif columns == ['address', 'publics', 'by', 'name']:
            section = 'name'
        elif columns == ['address', 'publics', 'by', 'value']:
            section = 'value'
        elif match := _ENTRY.fullmatch(line):
            entry = tuple(int(value, 16) for value in match.groups())
            section = None
        elif section == 'summary' and (match := _SUMMARY.fullmatch(line)):
            start, stop, length = (int(value, 16) for value in match.groups()[:3])
            if length and stop != start + length - 1:
                raise ValueError(f"{path.name}:{number} has inconsistent segment bounds")
            segments.append(_Segment(*match.groups()[3:], start, length))
        elif section == 'detailed' and (match := _DETAIL.fullmatch(line)):
            seg, off, length, cls, name, group, mod, acbp = match.groups()
            contributions.append(_Contribution(name, cls, None if group == '(none)' else group, mod,
                                               _address(seg, off), int(length, 16), int(acbp, 16)))
        elif section in ('name', 'value') and (match := _PUBLIC.fullmatch(line)):
            seg, off, name = match.groups()
            publics = by_name if section == 'name' else by_value
            if name in publics:
                raise ValueError(f"{path.name}:{number} duplicates public {name}")
            publics[name] = _address(seg, off)
        elif section is not None:
            raise ValueError(f"{path.name}:{number} has an unrecognized {section} row {line!r}")
    if entry is None or not segments or not contributions:
        raise ValueError(f"{path.name} requires TLINK's detailed segment map (/s) and entry address")
    if by_name != by_value:
        raise ValueError(f"{path.name} public symbol listings disagree")
    return _LinkMap(segments, contributions, by_name, entry)


def _object_name(name: str) -> str:
    return PureWindowsPath(name).stem.casefold()


def _map_placements(obj: OmfModule, rows: list[_Contribution], link_map: _LinkMap):
    segments: dict[int, SymbolBinding] = {}
    groups: dict[int, SymbolBinding] = {}
    unmapped = list(rows)
    for index, definition in enumerate(obj.segments, 1):
        members = [(group_index, group.name) for group_index, group in enumerate(obj.groups, 1)
                   if index in group.segments]
        if len(members) > 1:
            raise ValueError(f"{obj.name} SEGDEF {definition.name} belongs to multiple groups")
        member_index, group_name = members[0] if members else (0, None)
        matches = [row for row in unmapped if (row.name, row.class_name, row.length, row.acbp) ==
                   (definition.name, definition.class_name, definition.length, definition.acbp)
                   and (group_name is None or group_name == row.group)]
        if len(matches) != 1:
            raise ValueError(f"{obj.name} SEGDEF {index} {definition.name} has {len(matches)} detailed map matches")
        row = matches[0]
        unmapped.remove(row)
        start = row.address.linear
        logical_segments = [seg for seg in link_map.segments
                            if (seg.name, seg.class_name) == (row.name, row.class_name)
                            and seg.start <= start and start + row.length <= seg.start + seg.length]
        if len(logical_segments) != 1 and (row.length or row.group is not None):
            raise ValueError(f"{obj.name} SEGDEF {row.name} does not fit exactly one logical map segment")
        if definition.absolute_frame is not None:
            address = SymbolBinding(definition.absolute_frame, definition.absolute_offset or 0, False)
            if address.linear != start:
                raise ValueError(f"{obj.name} absolute SEGDEF {row.name} disagrees with the map")
        elif row.group is not None:
            group = SymbolBinding(row.address.segment, 0)
            if member_index and groups.setdefault(member_index, group) != group:
                raise ValueError(f"{obj.name} group {row.group} has multiple frames in its detailed map")
            # TLINK reports grouped contributions in the group frame. F0 uses
            # the frame of the logical segment from the summary table.
            segment = logical_segments[0].start // 16
            address = SymbolBinding(segment, start - 16 * segment)
        else:
            address = row.address
        segments[index] = address
    if unmapped:
        raise ValueError(f"{obj.name} has extra detailed map contribution(s)")
    return segments, groups


def _public_bindings(objects, link_map: _LinkMap) -> dict[str, SymbolBinding]:
    bindings = {}
    for obj, segments, groups in objects:
        for public in obj.publics:
            if public.local:
                continue
            if public.segment:
                base = segments[public.segment]
                frame = groups[public.group].segment if public.group else base.segment
                linear = base.linear + public.offset
                relocatable = base.relocatable
            else:
                if public.group:
                    raise ValueError(f"{obj.name} public {public.name} has an unsupported group-only address")
                frame = public.absolute_frame
                linear = frame * 16 + public.offset
                relocatable = False
            address = link_map.publics.get(public.name)
            if address is None or address.linear != linear:
                raise ValueError(f"{obj.name} public {public.name} does not agree with the mapped physical address")
            if public.name in bindings:
                raise ValueError(f"Multiple objects define public {public.name}")
            bindings[public.name] = SymbolBinding(address.segment, address.offset, relocatable, frame)
    unmapped = link_map.publics.keys() - bindings.keys()
    if unmapped:
        raise ValueError(f"Map public {min(unmapped)} has no examined OMF definition")
    return bindings


def _case_path(directory: Path, name: str) -> Path:
    candidates = [path for path in directory.iterdir() if path.is_file() and path.name.casefold() == name.casefold()]
    if len(candidates) != 1:
        raise ValueError(f"Expected one file named {name!r} in {directory}, found {len(candidates)}")
    return candidates[0]


def _objects(directory: Path, link_map: _LinkMap):
    by_module = defaultdict(list)
    for row in link_map.contributions:
        by_module[_object_name(row.module)].append(row)
    modules = {}
    for path in sorted(directory.iterdir()):
        if path.suffix.casefold() != '.obj' or _object_name(path.name) not in by_module:
            continue
        module = parse_omf_obj(path.read_bytes())
        key = _object_name(module.name or path.name)
        if key not in by_module or key in modules:
            raise ValueError(f"{path.name} does not identify a unique module in the map")
        modules[key] = module
    if missing := by_module.keys() - modules.keys():
        raise ValueError(f"Missing OMF input(s) for mapped modules {', '.join(sorted(missing))}")
    memberships = {(obj.segments[index - 1].name, obj.segments[index - 1].class_name, group.name)
                   for obj in modules.values() for group in obj.groups for index in group.segments}
    for row in link_map.contributions:
        if row.group and (row.name, row.class_name, row.group) not in memberships:
            raise ValueError(f"{row.module} segment {row.name} has no OMF membership in mapped group {row.group}")
    return [(obj, *_map_placements(obj, by_module[key], link_map)) for key, obj in modules.items()]


def _data_ranges(obj: OmfModule, index: int) -> list[tuple[int, int]]:
    ranges: list[tuple[int, int]] = []
    for start, end in sorted((record.start, record.end) for record in obj.data_records
                             if record.segment == index and record.start != record.end):
        if ranges and start == ranges[-1][1]:
            ranges[-1] = ranges[-1][0], end
        else:
            ranges.append((start, end))
    return ranges


def _check_objects(mz, objects, symbols, *, require_full_coverage: bool):
    coverage: dict[str, set[int]] = defaultdict(set)
    checked_fixups, contributions = 0, 0
    for obj, segments, groups in objects:
        for index, definition in enumerate(obj.segments, 1):
            placement = segments[index]
            for start, end in _data_ranges(obj, index):
                name = f'{obj.name}:{definition.name}'
                spec = RoutineSpec(name, placement.segment, placement.offset + start, end - start)
                result = verify_object_range(mz, spec, obj, index, start, symbols, segments=segments, groups=groups)
                if result.status is not VerdictStatus.MATCH:
                    details = '\n'.join(result.reasons[:8] + result.diagnostics[:8])
                    raise ValueError(f"{name} {result.status.value}\n{details}")
                coverage[definition.class_name].update(range(spec.image_offset, spec.image_offset + spec.length))
            checked_fixups += len(obj.seg_fixups.get(index, ()))
            contributions += bool(definition.length)
    initialized = set().union(*coverage.values())
    if uncovered := sorted(site for site in mz.reloc_offsets if site not in initialized or site + 1 not in initialized):
        raise ValueError(f"MZ loader relocation at image 0x{uncovered[0]:X} is outside verified OMF data")
    if require_full_coverage and len(initialized) != len(mz.load_image):
        first = next(site for site in range(len(mz.load_image)) if site not in initialized)
        missing = len(mz.load_image) - len(initialized)
        raise ValueError(f"Incomplete OMF coverage, {missing:,} uncovered image byte(s) starting at 0x{first:X}")
    counts = ', '.join(f'{name or "unnamed class"} {len(sites):,}' for name, sites in sorted(coverage.items()))
    print(f"OMF MATCH for {len(objects)} modules, {contributions} nonempty contributions, {len(symbols)} public bindings, "
          f"and {checked_fixups:,} fixups")
    print(f"Object coverage {len(initialized):,}/{len(mz.load_image):,} image bytes ({counts})")


def verify_link(directory: Path, reference: Path, *, image_name: str | None = None,
                require_full_coverage: bool = False) -> None:
    """Check linked object contributions, the map and an expected standalone MZ file."""
    image = _case_path(directory, image_name or reference.name)
    link_map = _read_map(_case_path(directory, image.with_suffix('.map').name))
    linked_data = image.read_bytes()
    expected_data = reference.read_bytes()
    linked = parse_mz_exe(linked_data)
    expected = parse_mz_exe(expected_data)
    ip, cs = struct.unpack_from('<HH', linked_data, 20)
    if (cs, ip) != link_map.entry:
        raise ValueError(f"MZ entry point {cs:04X}:{ip:04X} disagrees with the map")
    objects = _objects(directory, link_map)
    symbols = _public_bindings(objects, link_map)
    _check_objects(linked, objects, symbols, require_full_coverage=require_full_coverage)
    if linked.reloc_records != expected.reloc_records:
        index = next((i for i, (actual, wanted) in enumerate(zip(linked.reloc_records, expected.reloc_records))
                      if actual != wanted), min(len(linked.reloc_records), len(expected.reloc_records)))
        raise ValueError(f"Ordered relocation records differ at entry {index + 1}, "
                         f"linked {linked.reloc_records[index:index + 1]!r}, "
                         f"reference {expected.reloc_records[index:index + 1]!r}")
    if linked_data != expected_data:
        pos = next((i for i, (actual, wanted) in enumerate(zip(linked_data, expected_data)) if actual != wanted),
                   min(len(linked_data), len(expected_data)))
        # A consistent link can still encode a wrong operand. Revisit the owning
        # OMF range against the reference to show the binding and original bytes.
        details = ""
        if linked.header_bytes == expected.header_bytes and pos >= linked.header_bytes:
            site = pos - linked.header_bytes
            for obj, segments, groups in objects:
                for index, placement in segments.items():
                    for start, end in _data_ranges(obj, index):
                        if not placement.linear + start <= site < placement.linear + end <= len(expected.load_image):
                            continue
                        spec = RoutineSpec(obj.name, placement.segment, placement.offset + start, end - start)
                        result = verify_object_range(expected, spec, obj, index, start, symbols,
                                                     segments=segments, groups=groups)
                        details = "\n" + "\n".join(result.reasons[:3] + result.diagnostics[:5])
        raise ValueError(f"MZ files differ at file 0x{pos:X}, linked [{linked_data[pos:pos + 8].hex(' ')}], "
                         f"reference [{expected_data[pos:pos + 8].hex(' ')}]{details}")
    print(f"MZ MATCH for {len(linked_data):,} file bytes, including {linked.header_bytes:,} header bytes "
          f"and {len(linked.reloc_records)} ordered loader relocations")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directory', type=Path, help='Directory with the linked MZ, map and OMF inputs')
    parser.add_argument('reference', type=Path, help='Expected MZ executable')
    parser.add_argument('--image', help='Linked MZ filename when it differs from the reference filename')
    parser.add_argument('--require-full-coverage', action='store_true',
                        help='Require object coverage of every MZ load-image byte')
    args = parser.parse_args()
    try:
        verify_link(args.directory, args.reference, image_name=args.image,
                    require_full_coverage=args.require_full_coverage)
    except (OSError, ValueError) as error:
        raise SystemExit(f"Link verification failed: {error}") from error


if __name__ == '__main__':
    main()
