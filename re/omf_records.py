"""Read the 16-bit OMF records needed to compare a linked contribution."""

from __future__ import annotations

import struct
from dataclasses import dataclass, field


@dataclass(frozen=True)
class OmfFixup:
    offset: int
    loc: int
    is_seg_relative: bool
    frame_method: int
    frame_datum: int | None
    target_method: int
    target_datum: int
    displacement: int
    symbol_name: str | None
    record_offset: int | None = None

    @property
    def width(self) -> int:
        return {0: 1, 1: 2, 2: 2, 3: 4, 4: 1, 5: 2, 9: 4, 11: 6, 13: 4}.get(self.loc, 0)


@dataclass(frozen=True)
class SegmentDefinition:
    name: str
    class_name: str
    overlay_name: str
    length: int
    alignment: int
    combine: int
    use32: bool
    absolute_frame: int | None
    absolute_offset: int | None
    record_offset: int
    acbp: int


@dataclass(frozen=True)
class GroupDefinition:
    name: str
    segments: tuple[int, ...]


@dataclass(frozen=True)
class PublicDefinition:
    name: str
    group: int
    segment: int
    offset: int
    absolute_frame: int | None
    type_index: int
    local: bool


@dataclass(frozen=True)
class DataRecord:
    segment: int
    start: int
    end: int
    record_offset: int
    enumerated: bool
    decoded: bool


@dataclass(frozen=True)
class OmfIssue:
    reason: str
    segment: int | None = None
    start: int = 0
    end: int | None = None


@dataclass
class OmfModule:
    lnames: list[str] = field(default_factory=list)
    segdefs: list[str] = field(default_factory=list)
    extdefs: list[str] = field(default_factory=list)
    pubdefs: dict[str, tuple[int, int]] = field(default_factory=dict)
    seg_data: dict[int, bytearray] = field(default_factory=dict)
    seg_fixups: dict[int, list[OmfFixup]] = field(default_factory=dict)
    segments: list[SegmentDefinition] = field(default_factory=list)
    groups: list[GroupDefinition] = field(default_factory=list)
    publics: list[PublicDefinition] = field(default_factory=list)
    external_types: list[int] = field(default_factory=list)
    local_externals: set[int] = field(default_factory=set)
    data_records: list[DataRecord] = field(default_factory=list)
    issues: list[OmfIssue] = field(default_factory=list)
    name: str | None = None


@dataclass
class _Record:
    kind: int
    offset: int
    payload: bytes
    pos: int = 0

    def error(self, detail: str) -> ValueError:
        return ValueError(f"OMF record 0x{self.kind:02X} at OBJ file 0x{self.offset:X}: {detail}")

    def __bool__(self) -> bool:
        return self.pos < len(self.payload)

    def take(self, length: int) -> bytes:
        end = self.pos + length
        if end > len(self.payload):
            raise self.error(f"truncated field at payload offset 0x{self.pos:X}")
        value = self.payload[self.pos:end]
        self.pos = end
        return value

    def uint(self, width: int = 1) -> int:
        return int.from_bytes(self.take(width), "little")

    def index(self) -> int:
        first = self.uint()
        if first & 0x80:
            return ((first & 0x7F) << 8) | self.uint()
        return first

    def name(self) -> str:
        # Preserve non-ASCII toolchain name bytes without aliasing distinct names.
        return self.take(self.uint()).decode("latin-1")

    def check_index(self, index: int, values: list, label: str, *, optional: bool = False) -> int:
        if not (optional and index == 0) and not 1 <= index <= len(values):
            raise self.error(f"invalid {label} index {index}")
        return index

    def check_end(self) -> None:
        if self:
            raise self.error(f"unexpected bytes at payload offset 0x{self.pos:X}")


def _records(data: bytes):
    pos = 0
    while pos < len(data):
        if len(data) - pos < 3:
            raise ValueError(f"Truncated OMF record header at OBJ file 0x{pos:X}")
        kind, length = struct.unpack_from("<BH", data, pos)
        end = pos + 3 + length
        if not length or end > len(data):
            raise ValueError(f"Invalid length for OMF record 0x{kind:02X} at OBJ file 0x{pos:X}")
        # The TIS specification permits translators to omit checksums by writing zero.
        if data[end - 1] and sum(data[pos:end]) & 0xFF:
            raise ValueError(f"Invalid OMF checksum for record 0x{kind:02X} at OBJ file 0x{pos:X}")
        yield _Record(kind, pos, data[pos + 3:end - 1])
        pos = end


def same_except_public_order(left: bytes, right: bytes) -> bool:
    """Compare full records, allowing permutations within consecutive PUBDEF runs."""
    def groups(data):
        publics = []
        for record in _records(data):
            start = record.offset
            raw = data[start:start + len(record.payload) + 4]
            if record.kind == 0x90:
                publics.append(raw)
                continue
            if publics:
                yield sorted(publics)
                publics.clear()
            yield raw
        if publics:
            yield sorted(publics)

    return list(groups(left)) == list(groups(right))


def _read_segment(record: _Record, mod: OmfModule) -> None:
    acbp = record.uint()
    alignment = acbp >> 5
    absolute_frame = record.uint(2) if alignment == 0 else None
    absolute_offset = record.uint() if alignment == 0 else None
    width = 4 if record.kind == 0x99 else 2
    length = record.uint(width)
    if acbp & 2:
        if length:
            raise record.error("SEGDEF big bit requires a zero length field")
        length = 1 << (8 * width)
    name, class_name, overlay = (record.check_index(record.index(), mod.lnames, "LNAME", optional=True)
                                 for _ in range(3))
    record.check_end()
    names = [mod.lnames[index - 1] if index else "" for index in (name, class_name, overlay)]
    mod.segdefs.append(names[0])
    mod.segments.append(SegmentDefinition(*names, length, alignment, (acbp >> 2) & 7,
                                          bool(acbp & 1), absolute_frame, absolute_offset, record.offset, acbp))
    if acbp & 1 or length > 0x10000 or alignment >= 6 or names[2]:
        mod.issues.append(OmfIssue(f"Unsupported SEGDEF attributes at OBJ file 0x{record.offset:X}",
                                   len(mod.segments)))


def _read_group(record: _Record, mod: OmfModule) -> None:
    name = record.check_index(record.index(), mod.lnames, "LNAME")
    members = []
    while record:
        if record.uint() != 0xFF:
            raise record.error("unsupported GRPDEF component (expected SEGDEF index)")
        members.append(record.check_index(record.index(), mod.segments, "SEGDEF"))
    mod.groups.append(GroupDefinition(mod.lnames[name - 1], tuple(members)))


def _read_publics(record: _Record, mod: OmfModule) -> None:
    group = record.check_index(record.index(), mod.groups, "GRPDEF", optional=True)
    segment = record.check_index(record.index(), mod.segments, "SEGDEF", optional=True)
    absolute_frame = None if segment else record.uint(2)
    local = record.kind == 0xB6
    while record:
        name, offset, type_index = record.name(), record.uint(2), record.index()
        if segment and offset > mod.segments[segment - 1].length:
            raise record.error(f"public {name!r} is outside SEGDEF {segment}")
        if not local:
            if name in mod.pubdefs:
                raise record.error(f"duplicate public {name!r}")
            mod.pubdefs[name] = (segment, offset)
        mod.publics.append(PublicDefinition(name, group, segment, offset, absolute_frame, type_index, local))


def _read_iterated(record: _Record, width: int, limit: int, decode: bool) -> tuple[int, bytes]:
    # Keep a size even when expansion is unsupported or an enclosing repeat is zero.
    # Capping intermediate sizes prevents a compact record from allocating huge buffers.
    stack: list[tuple[int, int, int, bytearray]] = []
    total, chunk = 0, bytearray()
    while record:
        repeats, children = record.uint(width), record.uint(2)
        if children:
            stack.append((repeats, children, 0, bytearray()))
            continue
        leaf = record.take(record.uint())
        size = min(limit + 1, repeats * len(leaf))
        expanded = leaf * repeats if decode and size <= limit else b''
        while stack:
            repeats, children, accumulated, contents = stack.pop()
            accumulated = min(limit + 1, accumulated + size)
            if decode and accumulated <= limit:
                contents.extend(expanded)
            if children > 1:
                stack.append((repeats, children - 1, accumulated, contents))
                break
            size = min(limit + 1, repeats * accumulated)
            expanded = contents * repeats if decode and size <= limit else b''
        else:
            total += size
            if decode and total <= limit:
                chunk.extend(expanded)
    if stack:
        raise record.error("truncated nested LIDATA block")
    return total, bytes(chunk)


def _read_data(record: _Record, mod: OmfModule) -> DataRecord:
    segment = record.check_index(record.index(), mod.segments, "SEGDEF")
    width = 4 if record.kind & 1 else 2
    start = record.uint(width)
    definition = mod.segments[segment - 1]
    if start > definition.length:
        raise record.error(f"data starts outside SEGDEF {segment}")
    led = record.kind in (0xA0, 0xA1)
    usable = width == 2 and definition.length <= 0x10000
    if led:
        chunk = record.payload[record.pos:]
        size = len(chunk)
    else:
        size, chunk = _read_iterated(record, width, definition.length - start, usable)
    end = start + size
    if end > definition.length:
        raise record.error(f"data ends outside SEGDEF {segment}")
    coverage = DataRecord(segment, start, end, record.offset, led, usable)
    if start < end and any(d.segment == segment and d.start < d.end and start < d.end and d.start < end
                           for d in mod.data_records):
        raise record.error(f"overlapping data records in SEGDEF {segment}")
    mod.data_records.append(coverage)
    if usable:
        data = mod.seg_data.setdefault(segment, bytearray())
        if end > len(data):
            data.extend(b"\0" * (end - len(data)))
        data[start:end] = chunk
    else:
        mod.issues.append(OmfIssue(f"Unsupported data record 0x{record.kind:02X} at OBJ file 0x{record.offset:X}",
                                   segment, start, end))
    return coverage


def _datum(record: _Record, mod: OmfModule, method: int) -> int | None:
    if method < 3:
        names = ("SEGDEF", "GRPDEF", "EXTDEF")
        values = (mod.segments, mod.groups, mod.extdefs)
        return record.check_index(record.index(), values[method], names[method])
    # Intel absolute-frame references use a literal word in place of an index.
    if method == 3:
        return record.uint(2)
    return None


def _read_fixups(record: _Record, mod: OmfModule, data: DataRecord | None,
                 frames: dict, targets: dict, *, unsupported_data: bool = False) -> None:
    while record:
        locat = record.uint()
        if not locat & 0x80:
            if locat & 0x20:
                raise record.error("reserved FIXUPP thread bit set")
            is_frame = bool(locat & 0x40)
            method = (locat >> 2) & (7 if is_frame else 3)
            threads = frames if is_frame else targets
            threads[locat & 3] = (method, _datum(record, mod, method))
            continue

        loc = (locat >> 2) & 15
        offset = ((locat & 3) << 8) | record.uint()
        fixdat = record.uint()
        frame_method, target_method = (fixdat >> 4) & 7, fixdat & 3
        try:
            frame_method, frame_datum = (frames[frame_method & 3] if fixdat & 0x80 else
                                         (frame_method, _datum(record, mod, frame_method)))
            target_method, target_datum = (targets[target_method] if fixdat & 8 else
                                           (target_method, _datum(record, mod, target_method)))
        except KeyError:
            raise record.error("undefined FIXUPP thread") from None
        displacement = 0 if fixdat & 4 else record.uint(4 if record.kind == 0x9D else 2)
        if data is None and not unsupported_data:
            raise record.error("FIXUPP without preceding data record")
        if data is None or not data.decoded:
            continue
        if not data.enumerated:
            issue = OmfIssue(f"Unsupported FIXUPP on LIDATA at OBJ file 0x{data.record_offset:X}",
                             data.segment, data.start, data.end)
            if issue not in mod.issues:
                mod.issues.append(issue)
            continue
        fixup = OmfFixup(data.start + offset, loc, bool(locat & 0x40), frame_method,
                        frame_datum, target_method, target_datum, displacement,
                        mod.extdefs[target_datum - 1] if target_method == 2 else None,
                        record.offset)
        if offset + max(1, fixup.width) > data.end - data.start:
            raise record.error(f"Out-of-bounds FIXUPP at LEDATA offset 0x{offset:X}")
        if not fixup.width or record.kind == 0x9D:
            mod.issues.append(OmfIssue(f"Unsupported FIXUPP form (location {loc}) at OBJ file 0x{record.offset:X}",
                                       data.segment, data.start, data.end))
        else:
            mod.seg_fixups.setdefault(data.segment, []).append(fixup)


def _unsupported_comment(record: _Record) -> str | None:
    record.uint()  # Attribute bits control copying the comment itself.
    kind = record.uint()
    # Link order/placement directives are already accounted for by the supplied map.
    if kind in (0, 1, 0x81, 0x9C, 0x9D, 0x9E, 0x9F, 0xA1, 0xA3, 0xA7,
                0xDA, 0xDB, 0xDC, 0xDD, 0xDF, 0xE9, 0xFF):
        return None
    if kind == 0xA2 and record.uint() == 1:
        return None
    return f"Unsupported COMENT class 0x{kind:02X} at OBJ file 0x{record.offset:X}"


def parse_omf_obj(data: bytes) -> OmfModule:
    """Index one OMF object, preserving unverified coverage separately from LEDATA."""
    mod = OmfModule()
    last_data = None
    frames: dict[int, tuple[int, int | None]] = {}
    targets: dict[int, tuple[int, int]] = {}
    ended = False
    unsupported_data = False
    for record in _records(data):
        kind = record.kind
        if ended:
            raise record.error("data follows MODEND")
        if kind in (0x9C, 0x9D):
            _read_fixups(record, mod, last_data, frames, targets, unsupported_data=unsupported_data)
            continue
        last_data = None
        unsupported_data = kind in (0xC2, 0xC3)  # COMDAT also permits following FIXUPP.
        if kind in (0x80, 0x82):  # THEADR, LHEADR
            if record.offset:
                raise record.error("unexpected module header")
            mod.name = record.name()
            record.check_end()
        elif kind == 0x96:
            while record:
                mod.lnames.append(record.name())
        elif kind in (0x98, 0x99):
            _read_segment(record, mod)
        elif kind in (0x8C, 0xB4):  # EXTDEF, LEXTDEF
            while record:
                mod.extdefs.append(record.name())
                mod.external_types.append(record.index())
                if kind == 0xB4:
                    mod.local_externals.add(len(mod.extdefs))
        elif kind in (0x90, 0xB6):  # PUBDEF, LPUBDEF
            _read_publics(record, mod)
        elif kind == 0x9A:
            _read_group(record, mod)
        elif kind in (0xA0, 0xA1, 0xA2, 0xA3):
            last_data = _read_data(record, mod)
        elif kind in (0x8A, 0x8B):
            flags = record.uint()
            if flags & 0x40:
                if not record:
                    raise record.error("missing MODEND start address")
            else:
                record.check_end()
            ended = True
        elif kind == 0x88:
            if issue := _unsupported_comment(record):
                mod.issues.append(OmfIssue(issue))
        elif kind not in (0x94, 0x95, 0xC4, 0xC5, 0xCC):  # Line/symbol and version metadata
            mod.issues.append(OmfIssue(f"Unsupported OMF record 0x{kind:02X} at OBJ file 0x{record.offset:X}"))
    if not ended:
        raise ValueError("OMF object is missing MODEND")
    return mod
