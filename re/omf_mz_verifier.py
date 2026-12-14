#!/usr/bin/env python3
"""Compare a 16-bit OMF contribution against the bytes and loader sites in an MZ image."""

from __future__ import annotations

import struct
from collections import Counter
from dataclasses import dataclass, field, replace
from enum import Enum
from typing import List, Mapping, Set, Tuple

from omf_records import OmfFixup, OmfModule, parse_omf_obj


class VerdictStatus(Enum):
    MATCH = "MATCH"
    MISMATCH = "MISMATCH"
    INCONCLUSIVE = "INCONCLUSIVE"


@dataclass(frozen=True)
class SymbolBinding:
    """Linked address of a symbol, object contribution or group.

    ``segment:offset`` specifies the target. For a symbol whose PUBDEF selects a
    different frame, ``frame_segment`` supplies that frame's segment value.
    Absolute symbols and segments use ``relocatable=False``.
    """

    segment: int
    offset: int
    relocatable: bool = True
    frame_segment: int | None = None

    def __post_init__(self) -> None:
        if not (0 <= self.segment <= 0xFFFF and 0 <= self.offset <= 0xFFFF):
            raise ValueError(f"Invalid 16-bit binding {self.segment:X}:{self.offset:X}")
        if self.frame_segment is not None and not 0 <= self.frame_segment <= 0xFFFF:
            raise ValueError(f"Invalid 16-bit frame segment {self.frame_segment:X}")

    @property
    def linear(self) -> int:
        return self.segment * 16 + self.offset


@dataclass(frozen=True)
class RoutineSpec:
    name: str
    segment: int
    offset: int
    length: int

    @property
    def image_offset(self) -> int:
        return self.segment * 16 + self.offset


@dataclass
class MzImage:
    header_bytes: int
    load_image: bytes
    reloc_offsets: Set[int]
    reloc_records: tuple[tuple[int, int], ...] = ()  # Ordered (segment, offset) pairs.

    def slice_routine(self, spec: RoutineSpec) -> tuple[bytes, set[int]]:
        """Return the bytes and relative word starts for all intersecting relocations."""
        start = spec.image_offset
        end = start + spec.length
        if (not 0 <= spec.segment <= 0xFFFF or not 0 <= spec.offset <= 0xFFFF
                or spec.length < 0 or spec.offset + spec.length > 0x10000 or end > len(self.load_image)):
            raise ValueError(f"Routine {spec.name} out of MZ load-image or segment bounds")
        return self.load_image[start:end], {offset - start for offset in self.reloc_offsets
                                           if start < end and start - 1 <= offset < end}

    def _relocation_counts(self, spec: RoutineSpec) -> Counter[int]:
        start = spec.image_offset
        end = start + spec.length
        if start == end:
            return Counter()
        offsets = ((seg * 16 + off for seg, off in self.reloc_records)
                   if self.reloc_records else self.reloc_offsets)
        return Counter(offset - start for offset in offsets if start - 1 <= offset < end)


@dataclass
class VerificationResult:
    status: VerdictStatus
    reasons: list[str] = field(default_factory=list)
    diagnostics: list[str] = field(default_factory=list)


def parse_mz_exe(data: bytes) -> MzImage:
    """Parse a standalone DOS MZ image and preserve the original relocation directory."""
    if len(data) < 28 or data[:2] not in (b"MZ", b"ZM"):
        raise ValueError("Not a valid MZ executable")
    final_page, pages, reloc_count, paragraphs = struct.unpack_from("<HHHH", data, 2)
    table_start = struct.unpack_from("<H", data, 24)[0]
    if not pages or final_page >= 512:
        raise ValueError("Invalid MZ page count or final-page length")
    image_end = (pages - 1) * 512 + (final_page or 512)
    header_end = paragraphs * 16
    if not 28 <= header_end <= image_end:
        raise ValueError("Invalid MZ header size for the declared executable length")
    if image_end > len(data):
        raise ValueError("MZ page count declares bytes past end of file")
    if image_end < len(data):
        raise ValueError(f"MZ file contains {len(data) - image_end} trailing byte(s) beyond its declared length")
    table_end = table_start + reloc_count * 4
    if table_end > header_end or (table_start < 28 and (reloc_count or table_start)):
        raise ValueError("MZ relocation table lies outside the header")

    image = data[header_end:image_end]
    records = []
    sites = set()
    for pos in range(table_start, table_end, 4):
        offset, segment = struct.unpack_from("<HH", data, pos)
        site = segment * 16 + offset
        if site + 2 > len(image):
            raise ValueError(f"MZ relocation {segment:04X}:{offset:04X} at file 0x{pos:X} lies outside the load image")
        records.append((segment, offset))
        sites.add(site)
    return MzImage(header_end, image, sites, tuple(records))


@dataclass(frozen=True)
class _Frame:
    segment: int
    relocatable: bool

    @property
    def linear(self) -> int:
        return self.segment * 16


@dataclass(frozen=True)
class _Reference:
    address: SymbolBinding | None
    frame: _Frame | None


def _reference(binding: SymbolBinding | None) -> _Reference:
    if binding is None:
        return _Reference(None, None)
    frame = binding.segment if binding.frame_segment is None else binding.frame_segment
    return _Reference(binding, _Frame(frame, binding.relocatable))


@dataclass(frozen=True)
class _Bindings:
    symbols: Mapping[str, SymbolBinding]
    source: SymbolBinding | None
    obj: OmfModule | None = None
    segments: Mapping[int, SymbolBinding] = field(default_factory=dict)
    groups: Mapping[int, SymbolBinding] = field(default_factory=dict)

    def segment(self, index: int) -> _Reference:
        binding = self.segments.get(index)
        if binding is None and self.obj is not None:
            definition = self.obj.segments[index - 1]
            if definition.absolute_frame is not None:
                binding = SymbolBinding(definition.absolute_frame, definition.absolute_offset or 0, False)
        return _reference(binding)

    def external(self, index: int, name: str | None) -> _Reference:
        local = self.obj is not None and index in self.obj.local_externals
        if not local and name in self.symbols:
            return _reference(self.symbols[name])
        if self.obj is None or name is None:
            return _Reference(None, None)
        for public in self.obj.publics:
            if public.name != name or public.local != local:
                continue
            if public.segment:
                base = self.segment(public.segment)
                frame = _reference(self.groups.get(public.group)).frame if public.group else base.frame
                if base.address is None:
                    return _Reference(None, frame)
                offset = base.address.offset + public.offset
                if offset > 0xFFFF:
                    return _Reference(None, frame)
                return _Reference(replace(base.address, offset=offset), frame)
            if public.absolute_frame is not None and not public.group:
                return _reference(SymbolBinding(public.absolute_frame, public.offset, False))
        return _Reference(None, None)

    def reference(self, method: int, datum: int | None, name: str | None = None) -> _Reference:
        if datum is None:
            return _Reference(None, None)
        if method == 0:
            return self.segment(datum)
        if method == 1:
            return _reference(self.groups.get(datum))
        if method == 2:
            if name is None and self.obj is not None:
                name = self.obj.extdefs[datum - 1]
            return self.external(datum, name)
        if method == 3:
            return _reference(SymbolBinding(datum, 0, False))
        return _Reference(None, None)

    def frame(self, fixup: OmfFixup, target: _Reference) -> _Frame | None:
        if fixup.frame_method == 4:
            return _reference(self.source).frame
        if fixup.frame_method == 5:
            return target.frame
        return self.reference(fixup.frame_method, fixup.frame_datum).frame


@dataclass
class _Comparison:
    mz: MzImage
    spec: RoutineSpec
    candidate: bytes
    target: bytes
    reasons: list[tuple[int, str]] = field(default_factory=list)
    uncertain: list[str] = field(default_factory=list)
    unknown: set[int] = field(default_factory=set)
    covered: set[int] = field(default_factory=set)
    expected_sites: Counter[int] = field(default_factory=Counter)
    maybe_sites: set[int] = field(default_factory=set)
    fixup_details: dict[int, str] = field(default_factory=dict)

    def unknown_span(self, start: int, end: int, reason: str) -> None:
        self.uncertain.append(reason)
        self.unknown.update(range(start, end))
        # A relocation word may also start one byte before the uncertain span.
        self.maybe_sites.update(range(start - 1, end))

    def check_operand(self, offset: int, width: int, value: int, label: str) -> None:
        expected = value.to_bytes(width, 'little')
        actual = self.target[offset:offset + width]
        if actual != expected:
            first = next(i for i, (a, b) in enumerate(zip(expected, actual)) if a != b)
            self.reasons.append((offset + first, f"{label} mismatch at +0x{offset:04X}: "
                                 f"expected 0x{value:0{width * 2}X}, target has "
                                 f"0x{int.from_bytes(actual, 'little'):0{width * 2}X}"))

    def result(self) -> VerificationResult:
        target_sites = self.mz._relocation_counts(self.spec)
        for site in sorted(target_sites.keys() | self.expected_sites.keys()):
            actual, expected = target_sites[site], self.expected_sites[site]
            if actual == expected or site in self.maybe_sites:
                continue
            label = ("Target has MZ relocation(s) absent in candidate" if actual > expected else
                     "Candidate expects MZ relocation(s) absent in target")
            self.reasons.append((site, f"{label}: {site:+#06x} (target {actual}, candidate {expected})"))
        if not self.reasons:
            if self.uncertain:
                return VerificationResult(VerdictStatus.INCONCLUSIVE, self.uncertain,
                                          list(dict.fromkeys(self.fixup_details.values())))
            return VerificationResult(VerdictStatus.MATCH)

        self.reasons.sort(key=lambda item: item[0])
        first = self.reasons[0][0]
        window_start, window_end = max(0, first - 8), min(len(self.target), first + 9)
        image_address = self.spec.image_offset + first
        logical_offset = self.spec.offset + first
        segment = self.spec.segment
        if logical_offset < 0:
            segment, logical_offset = divmod(image_address, 16)
        diagnostics = [
            f"First divergence at MZ file 0x{self.mz.header_bytes + image_address:X}, "
            f"{segment:04X}:{logical_offset:04X} ({first:+#06x} in {self.spec.name})",
            f"Unmasked instruction/data bytes +0x{window_start:X}..+0x{window_end:X}: "
            f"OBJ [{self.candidate[window_start:window_end].hex(' ').upper()}], "
            f"MZ [{self.target[window_start:window_end].hex(' ').upper()}]",
            f"Loader relocation sites (relative offset: multiplicity), "
            f"OBJ {dict(sorted(self.expected_sites.items()))}, MZ {dict(sorted(target_sites.items()))}",
        ]
        if first in self.fixup_details:
            diagnostics.append(self.fixup_details[first])
        diagnostics.extend(detail for detail in dict.fromkeys(self.fixup_details.values()) if detail not in diagnostics)
        return VerificationResult(VerdictStatus.MISMATCH,
                                  [reason for _, reason in self.reasons] + self.uncertain, diagnostics)


def _comparison(mz: MzImage, spec: RoutineSpec, candidate: bytes) -> _Comparison:
    target, _ = mz.slice_routine(spec)
    return _Comparison(mz, spec, candidate, target)


def _at(fixup: OmfFixup) -> str:
    return f"at +0x{fixup.offset:04X}"


def _compare_offset(result: _Comparison, fixup: OmfFixup, target: SymbolBinding,
                    frame: _Frame | None, width: int) -> None:
    offset = fixup.offset
    inline = result.candidate[offset:offset + width]
    if fixup.is_seg_relative:
        if frame is None:
            return
        logical = target.linear + fixup.displacement - frame.linear
        if target.relocatable != frame.relocatable or not 0 <= logical <= 0xFFFF:
            result.reasons.append((offset, f"Target outside 16-bit frame {_at(fixup)}"))
            return
        value = logical + int.from_bytes(inline, 'little')
    else:
        # rel16 can wrap IP, but the resolved destination must first be in the caller's CS.
        target_linear = target.linear + fixup.displacement + int.from_bytes(inline, 'little', signed=True)
        target_ip = target_linear - result.spec.segment * 16
        if not target.relocatable or not 0 <= target_ip <= 0xFFFF:
            result.reasons.append((offset, f"Near target is unreachable in caller's CS {_at(fixup)}"))
            return
        if frame is not None and (not frame.relocatable or not 0 <= target_linear - frame.linear <= 0xFFFF
                                  or not 0 <= result.spec.image_offset + offset - frame.linear <= 0xFFFF):
            result.reasons.append((offset, f"Self-relative FIXUPP falls outside its declared frame {_at(fixup)}"))
            return
        next_ip = result.spec.offset + offset + width
        value = target_ip - next_ip
        signed_delta = (value + 0x8000) % 0x10000 - 0x8000
        if width == 1 and not -128 <= signed_delta <= 127:
            result.reasons.append((offset, f"Near target is outside rel8 reach {_at(fixup)}"))
            return
    result.check_operand(offset, width, value & ((1 << (width * 8)) - 1), "OFFSET")


def _compare_fixup(result: _Comparison, fixup: OmfFixup, bindings: _Bindings) -> None:
    offset, loc, width = fixup.offset, fixup.loc, fixup.width
    end = offset + width
    if offset < 0 or end > len(result.candidate):
        result.reasons.append((max(0, offset), f"Out-of-bounds FIXUPP {_at(fixup)} (width {width})"))
        return
    if not width:
        result.unknown_span(0, len(result.candidate), f"Unsupported FIXUPP loc={loc} {_at(fixup)}")
        return
    if result.covered.intersection(range(offset, end)):
        result.reasons.append((offset, f"Overlapping FIXUPP {_at(fixup)}"))
        return
    result.covered.update(range(offset, end))
    if result.unknown.intersection(range(offset, end)):
        result.unknown_span(offset, end, f"FIXUPP intersects unverified bytes {_at(fixup)}")
        return
    if loc not in (0, 1, 2, 3, 5) or (loc in (2, 3) and not fixup.is_seg_relative):
        result.unknown_span(offset, end, f"Unsupported FIXUPP loc={loc}, M={int(fixup.is_seg_relative)} {_at(fixup)}")
        return

    target = bindings.reference(fixup.target_method, fixup.target_datum, fixup.symbol_name)
    frame = bindings.frame(fixup, target)
    name = fixup.symbol_name or f"method {fixup.target_method}, datum {fixup.target_datum}"
    target_label = (f"{target.address.segment:04X}:{target.address.offset:04X}"
                    if target.address is not None else "unresolved")
    frame_label = f"{frame.segment:04X} ({'relocatable' if frame.relocatable else 'absolute'})" if frame else "unresolved"
    detail = (f"FIXUPP {_at(fixup)} ({name}), target {target_label}, "
              f"frame method {fixup.frame_method} datum {fixup.frame_datum} = {frame_label}, "
              f"displacement 0x{fixup.displacement:04X}, original OBJ operand "
              f"[{result.candidate[offset:end].hex(' ').upper()}], "
              f"unmasked MZ operand [{result.target[offset:end].hex(' ').upper()}]")
    for i in range(offset, end):
        result.fixup_details[i] = detail

    if target.address is None:
        result.uncertain.append(f"Unresolved symbol or target ({name}) {_at(fixup)}")
    if frame is None:
        result.uncertain.append(f"Unresolved frame method {fixup.frame_method} datum {fixup.frame_datum} {_at(fixup)}")
    if loc != 2 and target.address is not None:
        _compare_offset(result, fixup, target.address, frame, 1 if loc == 0 else 2)
    if loc in (2, 3):
        site = offset if loc == 2 else offset + 2
        if frame is None:
            result.maybe_sites.add(site)
            return
        if frame.relocatable:
            result.expected_sites[site] += 1
        inline_segment = int.from_bytes(result.candidate[site:site + 2], 'little')
        result.check_operand(site, 2, (frame.segment + inline_segment) & 0xFFFF,
                             "BASE segment" if loc == 2 else "FAR PTR segment")


def _compare(result: _Comparison, fixups: list[OmfFixup], bindings: _Bindings) -> VerificationResult:
    if len(result.candidate) != len(result.target):
        boundary = min(len(result.candidate), len(result.target))
        result.reasons.append((boundary, f"Length mismatch: candidate={len(result.candidate)} bytes, "
                               f"target={len(result.target)} bytes"))
        return result.result()
    for fixup in fixups:
        _compare_fixup(result, fixup, bindings)
    for offset, (candidate, target) in enumerate(zip(result.candidate, result.target)):
        if offset not in result.covered and offset not in result.unknown and candidate != target:
            result.reasons.append((offset, f"Byte mismatch at +0x{offset:04X}: "
                                   f"candidate=0x{candidate:02X}, target=0x{target:02X}"))
    return result.result()


def verify_routine(mz: MzImage, spec: RoutineSpec, cand_bytes: bytes, cand_fixups: list[OmfFixup],
                   symbols: Mapping[str, SymbolBinding]) -> VerificationResult:
    """Compare a flat buffer whose bytes are known and whose fixups are already rebased.

    Object file callers should use ``verify_object_range`` for record coverage and
    SEGDEF/GRPDEF fixups.
    """
    return _compare(_comparison(mz, spec, cand_bytes), cand_fixups,
                    _Bindings(symbols, SymbolBinding(spec.segment, 0)))


def verify_object_range(mz: MzImage, spec: RoutineSpec, obj: OmfModule, segment: int | str,
                        offset: int, symbols: Mapping[str, SymbolBinding], *,
                        segments: Mapping[int, SymbolBinding] | None = None,
                        groups: Mapping[int, SymbolBinding] | None = None) -> VerificationResult:
    """Compare an OBJ contribution slice at its independently established MZ address.

    Keys in ``segments`` and ``groups`` are this OBJ's one-based indices. A segment
    binding denotes the start of the OBJ contribution within the linked segment.
    The selected contribution's binding can be inferred from ``spec`` and ``offset``.
    """
    if isinstance(segment, str):
        matches = [i for i, name in enumerate(obj.segdefs, 1) if name == segment]
        if len(matches) != 1:
            raise ValueError(f"Expected a unique OMF segment named {segment!r}, found {len(matches)}")
        segment = matches[0]
    if not 1 <= segment <= len(obj.segments):
        raise ValueError(f"Invalid OMF SEGDEF index {segment}")
    end = offset + spec.length
    if not 0 <= offset <= end <= obj.segments[segment - 1].length:
        raise ValueError(f"Routine {spec.name} out of OMF SEGDEF {segment} bounds")
    target, _ = mz.slice_routine(spec)
    placements = dict(segments or {})
    source = placements.get(segment)
    if source is None and spec.offset >= offset:
        source = placements[segment] = SymbolBinding(spec.segment, spec.offset - offset)

    # The zero padding here gives unknown bytes a position. Only decoded data records
    # can make those positions eligible for comparison.
    candidate = bytes(obj.seg_data.get(segment, b'')[offset:end]).ljust(spec.length, b'\0')
    result = _Comparison(mz, spec, candidate, target)
    if source is None:
        result.uncertain.append(f"Missing linked placement for source SEGDEF {segment}")
    elif not source.relocatable or source.linear + offset != spec.image_offset:
        result.reasons.append((0, f"Source SEGDEF {segment} starts at {source.segment:04X}:{source.offset:04X}, "
                               f"which places the slice outside its expected MZ address"))
    for issue in obj.issues:
        if issue.segment in (None, segment):
            start = max(offset, issue.start)
            issue_end = min(end, issue.end) if issue.end is not None else end
            if start < issue_end:
                result.unknown_span(start - offset, issue_end - offset, issue.reason)

    cursor = offset
    covered = sorted((max(offset, d.start), min(end, d.end)) for d in obj.data_records
                     if d.segment == segment and d.decoded and offset < d.end and d.start < end)
    for start, stop in [*covered, (end, end)]:
        if start > cursor and any(i - offset not in result.unknown for i in range(cursor, start)):
            result.unknown_span(cursor - offset, start - offset,
                                f"Missing LEDATA coverage at SEGDEF {segment} 0x{cursor:X}..0x{start:X}")
        cursor = stop

    fixups = []
    for fixup in obj.seg_fixups.get(segment, []):
        start, stop = fixup.offset, fixup.offset + fixup.width
        if offset >= stop or start >= end:
            continue
        if start < offset or stop > end:
            result.unknown_span(max(start, offset) - offset, min(stop, end) - offset,
                                f"FIXUPP at SEGDEF {segment}:0x{start:X} crosses the slice boundary")
        else:
            fixups.append(replace(fixup, offset=start - offset))
    return _compare(result, fixups, _Bindings(symbols, source, obj, placements, groups or {}))
def _omf_record(rec_type: int, payload: bytes) -> bytes:
    rec_len = len(payload) + 1
    header = struct.pack("<BH", rec_type, rec_len)
    checksum = (-sum(header) - sum(payload)) & 0xFF
    return header + payload + bytes([checksum])


def _omf_str(s: str) -> bytes:
    b = s.encode("ascii")
    return bytes([len(b)]) + b


def build_synthetic_mz(load_image: bytes, relocs: List[Tuple[int, int]]) -> bytes:
    """Build a minimal valid MZ executable with the given load image and (seg, off) relocs."""
    e_lfarlc = 28
    reloc_table = b"".join(struct.pack("<HH", off, seg) for seg, off in relocs)
    header_min = e_lfarlc + len(reloc_table)
    e_cparhdr = (header_min + 15) // 16
    header_size = e_cparhdr * 16

    header = bytearray(header_size)
    header[0:2] = b"MZ"
    pages, final_page = divmod(header_size + len(load_image), 512)
    struct.pack_into("<HHHH", header, 2, final_page, pages + bool(final_page), len(relocs), e_cparhdr)
    struct.pack_into("<H", header, 24, e_lfarlc)
    header[e_lfarlc : e_lfarlc + len(reloc_table)] = reloc_table
    return bytes(header) + load_image


def build_synthetic_omf(code: bytes, extdefs: List[str], fixups: List[Tuple[int, int, bool, int, int]]) -> bytes:
    """
    Build a minimal valid OMF86 .OBJ file.
    fixups: list of (offset, loc, is_seg_rel, extdef_1based_idx, displacement)
    """
    recs = []
    recs.append(_omf_record(0x80, _omf_str("synthetic")))
    recs.append(_omf_record(0x96, _omf_str("") + _omf_str("CODE")))  # LNAMES
    recs.append(_omf_record(0x98, bytes([0x48]) + struct.pack("<H", len(code)) + bytes([2, 1, 1])))  # SEGDEF

    ext_payload = b"".join(_omf_str(name) + bytes([0]) for name in extdefs)
    if ext_payload:
        recs.append(_omf_record(0x8C, ext_payload))

    recs.append(_omf_record(0xA0, bytes([1]) + struct.pack("<H", 0) + code))  # LEDATA

    if fixups:
        fx_payload = bytearray()
        for off, loc, is_seg_rel, ext_idx, disp in fixups:
            b0 = 0x80 | ((1 if is_seg_rel else 0) << 6) | ((loc & 0x0F) << 2) | ((off >> 8) & 0x03)
            b1 = off & 0xFF
            p_bit = 1 if disp == 0 else 0
            # F=0, frame_method=5 (TARGET), T=0, P=p_bit, target_method=2 (EXTDEF)
            fixdat = (5 << 4) | (p_bit << 2) | 2
            fx_payload.extend([b0, b1, fixdat, ext_idx])
            if p_bit == 0:
                fx_payload.extend(struct.pack("<H", disp))
        recs.append(_omf_record(0x9C, bytes(fx_payload)))

    recs.append(_omf_record(0x8A, bytes([0x00])))  # MODEND
    return b"".join(recs)


if __name__ == "__main__":
    import unittest
    unittest.main(module='test_verifier', verbosity=2)
