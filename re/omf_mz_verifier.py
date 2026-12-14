#!/usr/bin/env python3
"""
Bidirectional 16-bit OMF-to-MZ byte-exact verifier with full FIXUPP semantics,
rel16 displacement math, inline addend handling, and a mutation test suite.
"""

from __future__ import annotations

import struct
import unittest
from dataclasses import dataclass, field
from enum import Enum
from typing import Dict, List, Optional, Set, Tuple


# ============================================================================
# 1. Data Models & Verdict Types
# ============================================================================

class VerdictStatus(Enum):
    MATCH = "MATCH"
    MISMATCH = "MISMATCH"
    INCONCLUSIVE = "INCONCLUSIVE"


@dataclass(frozen=True)
class SymbolBinding:
    """Known target address for a symbol in the original MZ executable."""
    segment: int   # Logical segment (relative to MZ load image base)
    offset: int    # 16-bit offset within segment


@dataclass(frozen=True)
class RoutineSpec:
    """Manifest entry for a single target routine in the MZ executable."""
    name: str
    segment: int       # Logical CS segment in MZ load image
    offset: int        # Routine start IP within CS
    length: int        # Independently verified byte length


@dataclass(frozen=True)
class OmfFixup:
    """Full OMF86 FIXUPP subrecord metadata bound to a routine-relative offset."""
    offset: int                  # Byte offset within the routine's code buffer
    loc: int                     # 0=LOBYTE, 1/5=OFFSET(16), 2=BASE(16), 3=PTR(16:16)
    is_seg_relative: bool        # M bit: True=segment-relative, False=self-relative
    frame_method: int            # 0..5
    frame_datum: Optional[int]   # Index if F=0 and method in (0,1,2)
    target_method: int           # 0..3 (0=SEGDEF, 1=GRPDEF, 2=EXTDEF, 3=FRAME)
    target_datum: int            # 1-based index
    displacement: int            # Explicit FIXUPP target displacement (unsigned 16-bit)
    symbol_name: Optional[str]   # Resolved EXTDEF name (if target_method == 2)

    @property
    def width(self) -> int:
        if self.loc == 0:
            return 1
        if self.loc in (1, 2, 5):
            return 2
        if self.loc == 3:
            return 4
        return 0


@dataclass
class OmfModule:
    """Parsed 16-bit OMF object module."""
    lnames: List[str] = field(default_factory=list)       # 1-based via index - 1
    segdefs: List[str] = field(default_factory=list)      # Segment names (1-based)
    extdefs: List[str] = field(default_factory=list)      # External names (1-based)
    pubdefs: Dict[str, Tuple[int, int]] = field(default_factory=dict)  # name -> (seg_idx, off)
    seg_data: Dict[int, bytearray] = field(default_factory=dict)       # seg_idx -> bytes
    seg_fixups: Dict[int, List[OmfFixup]] = field(default_factory=dict)


@dataclass
class MzImage:
    """Indexed MS-DOS MZ executable."""
    header_bytes: int
    load_image: bytes
    reloc_offsets: Set[int]  # Load-image byte offsets of every 16-bit segment relocation

    def slice_routine(self, spec: RoutineSpec) -> Tuple[bytes, Set[int]]:
        """Return (target_bytes, slice_relative_reloc_offsets) for a routine."""
        start = (spec.segment << 4) + spec.offset
        end = start + spec.length
        if start < 0 or end > len(self.load_image):
            raise ValueError(f"Routine {spec.name} out of MZ load-image bounds")
        relocs = {r - start for r in self.reloc_offsets if start <= r < end}
        return self.load_image[start:end], relocs


@dataclass
class VerificationResult:
    status: VerdictStatus
    reasons: List[str] = field(default_factory=list)
    diagnostics: List[str] = field(default_factory=list)


# ============================================================================
# 2. MZ Executable Parser
# ============================================================================

def parse_mz_exe(data: bytes) -> MzImage:
    """Parse an MS-DOS MZ executable header and relocation table."""
    if len(data) < 28 or data[:2] not in (b"MZ", b"ZM"):
        raise ValueError("Not a valid MZ executable")

    e_crlc, e_cparhdr = struct.unpack_from("<HH", data, 6)
    e_lfarlc = struct.unpack_from("<H", data, 24)[0]
    header_bytes = e_cparhdr * 16

    if header_bytes > len(data):
        raise ValueError("MZ header size exceeds file length")

    reloc_offsets: Set[int] = set()
    for i in range(e_crlc):
        entry_pos = e_lfarlc + i * 4
        if entry_pos + 4 > len(data):
            raise ValueError("MZ relocation table truncated")
        off, seg = struct.unpack_from("<HH", data, entry_pos)
        reloc_offsets.add((seg << 4) + off)

    return MzImage(
        header_bytes=header_bytes,
        load_image=data[header_bytes:],
        reloc_offsets=reloc_offsets,
    )


# ============================================================================
# 3. OMF86 (.OBJ) Parser
# ============================================================================

def _read_index(buf: bytes, pos: int) -> Tuple[int, int]:
    b0 = buf[pos]
    if b0 & 0x80:
        return (((b0 & 0x7F) << 8) | buf[pos + 1]), pos + 2
    return b0, pos + 1


def _read_string(buf: bytes, pos: int) -> Tuple[str, int]:
    n = buf[pos]
    return buf[pos + 1 : pos + 1 + n].decode("ascii", errors="replace"), pos + 1 + n


def parse_omf_obj(data: bytes) -> OmfModule:
    """Parse relevant 16-bit OMF records (LNAMES, SEGDEF, EXTDEF, PUBDEF, LEDATA, FIXUPP)."""
    mod = OmfModule()
    pos = 0
    last_ledata_seg: Optional[int] = None
    last_ledata_off: int = 0

    while pos + 3 <= len(data):
        rec_type = data[pos]
        rec_len = struct.unpack_from("<H", data, pos + 1)[0]
        rec_start = pos + 3
        rec_end = rec_start + rec_len - 1  # Exclude trailing checksum byte
        if rec_end + 1 > len(data):
            raise ValueError(f"Truncated OMF record 0x{rec_type:02X} at 0x{pos:X}")

        payload = data[rec_start:rec_end]
        p = 0

        if rec_type == 0x96:  # LNAMES
            while p < len(payload):
                name, p = _read_string(payload, p)
                mod.lnames.append(name)

        elif rec_type == 0x98:  # SEGDEF (16-bit)
            acbp = payload[p]
            p += 1
            alignment = (acbp >> 5) & 0x07
            if alignment == 0:
                p += 3  # Absolute frame (2) + offset (1)
            p += 2  # Segment length (2)
            seg_name_idx, p = _read_index(payload, p)
            seg_name = mod.lnames[seg_name_idx - 1] if 1 <= seg_name_idx <= len(mod.lnames) else ""
            mod.segdefs.append(seg_name)

        elif rec_type == 0x8C:  # EXTDEF
            while p < len(payload):
                name, p = _read_string(payload, p)
                _, p = _read_index(payload, p)  # type index
                mod.extdefs.append(name)

        elif rec_type == 0x90:  # PUBDEF (16-bit)
            _, p = _read_index(payload, p)  # base group
            base_seg, p = _read_index(payload, p)
            if base_seg == 0:
                p += 2  # base frame
            while p < len(payload):
                name, p = _read_string(payload, p)
                pub_off = struct.unpack_from("<H", payload, p)[0]
                p += 2
                _, p = _read_index(payload, p)  # type index
                mod.pubdefs[name] = (base_seg, pub_off)

        elif rec_type == 0xA0:  # LEDATA (16-bit)
            seg_idx, p = _read_index(payload, p)
            data_off = struct.unpack_from("<H", payload, p)[0]
            p += 2
            chunk = payload[p:]

            buf = mod.seg_data.setdefault(seg_idx, bytearray())
            needed = data_off + len(chunk)
            if len(buf) < needed:
                buf.extend(b"\x00" * (needed - len(buf)))
            buf[data_off:needed] = chunk

            last_ledata_seg = seg_idx
            last_ledata_off = data_off

        elif rec_type == 0x9C:  # FIXUPP (16-bit)
            if last_ledata_seg is None:
                raise ValueError("FIXUPP encountered without preceding LEDATA")
            while p < len(payload):
                b0 = payload[p]
                if (b0 & 0x80) == 0:
                    # THREAD subrecord: skip (not used in minimal explicit fixups)
                    p += 1
                    method = (b0 >> 2) & 0x07
                    is_frame = (b0 >> 6) & 1
                    if (is_frame and method in (0, 1, 2)) or (not is_frame):
                        _, p = _read_index(payload, p)
                    continue

                b1 = payload[p + 1]
                p += 2
                is_seg_rel = bool((b0 >> 6) & 1)
                loc = (b0 >> 2) & 0x0F
                rec_off = ((b0 & 0x03) << 8) | b1

                fixdat = payload[p]
                p += 1
                f_bit = (fixdat >> 7) & 1
                frame_method = (fixdat >> 4) & 0x07
                t_bit = (fixdat >> 3) & 1
                p_bit = (fixdat >> 2) & 1
                target_method = fixdat & 0x03

                if f_bit or t_bit:
                    raise NotImplementedError("OMF THREAD references in FIXUPP not implemented")

                frame_datum = None
                if frame_method in (0, 1, 2):
                    frame_datum, p = _read_index(payload, p)

                target_datum, p = _read_index(payload, p)

                displacement = 0
                if p_bit == 0:
                    displacement = struct.unpack_from("<H", payload, p)[0]
                    p += 2

                sym_name = None
                if target_method == 2 and 1 <= target_datum <= len(mod.extdefs):
                    sym_name = mod.extdefs[target_datum - 1]

                fixup = OmfFixup(
                    offset=last_ledata_off + rec_off,
                    loc=loc,
                    is_seg_relative=is_seg_rel,
                    frame_method=frame_method,
                    frame_datum=frame_datum,
                    target_method=target_method,
                    target_datum=target_datum,
                    displacement=displacement,
                    symbol_name=sym_name,
                )
                mod.seg_fixups.setdefault(last_ledata_seg, []).append(fixup)

        pos = rec_end + 1

    return mod


# ============================================================================
# 4. Bidirectional OMF-to-MZ Verifier
# ============================================================================

def verify_routine(
    mz: MzImage,
    spec: RoutineSpec,
    cand_bytes: bytes,
    cand_fixups: List[OmfFixup],
    symbols: Dict[str, SymbolBinding],
) -> VerificationResult:
    """
    Verify candidate OMF code bytes + fixups against an MZ target routine.

    Returns:
      - MATCH: Every byte, symbol binding, inline addend, rel16 displacement,
               and loader relocation site agrees in both directions.
      - MISMATCH: Proven difference in length, bytes, operand value,
                  relocation site set, or out-of-bounds fixup.
      - INCONCLUSIVE: Unresolved symbol binding or unsupported fixup form.
    """
    target_bytes, target_relocs = mz.slice_routine(spec)
    reasons: List[str] = []
    inconclusive_reasons: List[str] = []

    if len(cand_bytes) != len(target_bytes):
        reasons.append(
            f"Length mismatch: candidate={len(cand_bytes)} bytes, target={len(target_bytes)} bytes"
        )
        return VerificationResult(VerdictStatus.MISMATCH, reasons=reasons)

    # Track bytes owned by fixups and expected MZ loader-relocation sites
    covered_bytes: Set[int] = set()
    expected_relocs: Set[int] = set()

    for fx in cand_fixups:
        w = fx.width
        if w == 0:
            inconclusive_reasons.append(
                f"Unsupported FIXUPP loc={fx.loc} at +0x{fx.offset:04X}"
            )
            continue

        if fx.offset < 0 or fx.offset + w > len(cand_bytes):
            reasons.append(
                f"Out-of-bounds FIXUPP at +0x{fx.offset:04X} (width={w}, len={len(cand_bytes)})"
            )
            continue

        for i in range(fx.offset, fx.offset + w):
            if i in covered_bytes:
                reasons.append(f"Overlapping FIXUPP at +0x{i:04X}")
            covered_bytes.add(i)

        # Resolve symbol binding
        if fx.target_method != 2 or fx.symbol_name is None:
            inconclusive_reasons.append(
                f"Non-EXTDEF fixup target_method={fx.target_method} at +0x{fx.offset:04X}"
            )
            continue

        binding = symbols.get(fx.symbol_name)
        if binding is None:
            inconclusive_reasons.append(
                f"Unresolved symbol '{fx.symbol_name}' at +0x{fx.offset:04X}"
            )
            continue

        # Compute expected target operand(s) including LEDATA inline addends
        if fx.loc in (1, 5):  # 16-bit OFFSET
            inline_addend = struct.unpack_from("<H", cand_bytes, fx.offset)[0]
            actual_word = struct.unpack_from("<H", target_bytes, fx.offset)[0]

            if not fx.is_seg_relative:
                # Self-relative near CALL/JMP: displacement from END of 2-byte operand
                next_ip = (spec.offset + fx.offset + 2) & 0xFFFF
                target_ip = (binding.offset + fx.displacement + inline_addend) & 0xFFFF
                expected_word = (target_ip - next_ip) & 0xFFFF
            else:
                # Segment-relative 16-bit offset (e.g., DS-relative global or offset)
                expected_word = (binding.offset + fx.displacement + inline_addend) & 0xFFFF

            if actual_word != expected_word:
                reasons.append(
                    f"OFFSET mismatch at +0x{fx.offset:04X} ({fx.symbol_name}): "
                    f"expected 0x{expected_word:04X}, target has 0x{actual_word:04X}"
                )

        elif fx.loc == 2:  # 16-bit BASE (segment)
            if not fx.is_seg_relative:
                inconclusive_reasons.append(f"Self-relative BASE fixup at +0x{fx.offset:04X}")
                continue
            inline_addend = struct.unpack_from("<H", cand_bytes, fx.offset)[0]
            actual_seg = struct.unpack_from("<H", target_bytes, fx.offset)[0]
            expected_seg = (binding.segment + inline_addend) & 0xFFFF
            expected_relocs.add(fx.offset)

            if actual_seg != expected_seg:
                reasons.append(
                    f"BASE segment mismatch at +0x{fx.offset:04X} ({fx.symbol_name}): "
                    f"expected 0x{expected_seg:04X}, target has 0x{actual_seg:04X}"
                )

        elif fx.loc == 3:  # 16:16 FAR POINTER (offset + segment)
            if not fx.is_seg_relative:
                inconclusive_reasons.append(f"Self-relative POINTER fixup at +0x{fx.offset:04X}")
                continue
            inline_off, inline_seg = struct.unpack_from("<HH", cand_bytes, fx.offset)
            actual_off, actual_seg = struct.unpack_from("<HH", target_bytes, fx.offset)

            expected_off = (binding.offset + fx.displacement + inline_off) & 0xFFFF
            expected_seg = (binding.segment + inline_seg) & 0xFFFF
            expected_relocs.add(fx.offset + 2)  # Segment half requires MZ relocation

            if actual_off != expected_off or actual_seg != expected_seg:
                reasons.append(
                    f"FAR PTR mismatch at +0x{fx.offset:04X} ({fx.symbol_name}): "
                    f"expected {expected_seg:04X}:{expected_off:04X}, "
                    f"target has {actual_seg:04X}:{actual_off:04X}"
                )
        else:
            inconclusive_reasons.append(
                f"Unhandled FIXUPP loc={fx.loc} at +0x{fx.offset:04X}"
            )

    # Compare all ordinary (non-fixup) bytes strictly
    for i in range(len(target_bytes)):
        if i in covered_bytes:
            continue
        if cand_bytes[i] != target_bytes[i]:
            reasons.append(
                f"Byte mismatch at +0x{i:04X}: "
                f"candidate=0x{cand_bytes[i]:02X}, target=0x{target_bytes[i]:02X}"
            )

    # Bidirectional loader-relocation check (only if no inconclusive fixups hide relocs)
    if not inconclusive_reasons:
        missing_in_cand = sorted(target_relocs - expected_relocs)
        extra_in_cand = sorted(expected_relocs - target_relocs)
        if missing_in_cand:
            sites = ", ".join(f"+0x{x:04X}" for x in missing_in_cand)
            reasons.append(f"Target has MZ relocation(s) absent in candidate: {sites}")
        if extra_in_cand:
            sites = ", ".join(f"+0x{x:04X}" for x in extra_in_cand)
            reasons.append(f"Candidate expects MZ relocation(s) absent in target: {sites}")

    if reasons:
        return VerificationResult(VerdictStatus.MISMATCH, reasons=reasons)
    if inconclusive_reasons:
        return VerificationResult(VerdictStatus.INCONCLUSIVE, reasons=inconclusive_reasons)
    return VerificationResult(VerdictStatus.MATCH)


# ============================================================================
# 5. Synthetic OMF & MZ Builders (For Mutation Testing)
# ============================================================================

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
    struct.pack_into("<HH", header, 6, len(relocs), e_cparhdr)
    struct.pack_into("<H", header, 24, e_lfarlc)
    header[e_lfarlc : e_lfarlc + len(reloc_table)] = reloc_table
    return bytes(header) + load_image


def build_synthetic_omf(code: bytes, extdefs: List[str], fixups: List[Tuple[int, int, bool, int, int]]) -> bytes:
    """
    Build a minimal valid OMF86 .OBJ file.
    fixups: list of (offset, loc, is_seg_rel, extdef_1based_idx, displacement)
    """
    recs = []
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


# ============================================================================
# 6. Mutation Test Suite
# ============================================================================

class TestOmfMzVerifier(unittest.TestCase):
    def setUp(self) -> None:
        # Routine at CS=0x0010, IP=0x0100 (load-image offset = 0x0200)
        self.spec = RoutineSpec(name="test_fn", segment=0x0010, offset=0x0100, length=15)
        self.symbols = {
            "_callee_a": SymbolBinding(segment=0x0010, offset=0x0400),
            "_callee_b": SymbolBinding(segment=0x0010, offset=0x0500),
            "_global_arr": SymbolBinding(segment=0x0020, offset=0x0050),
            "_far_helper": SymbolBinding(segment=0x0030, offset=0x0012),
        }

        # Target machine code (15 bytes):
        # +0x00: B8 20 00       MOV AX, seg _global_arr   (MZ reloc at +0x01)
        # +0x03: E8 FA 02       CALL near _callee_a       (next_ip=0x0106, 0x0400-0x0106 = 0x02FA)
        # +0x06: A1 54 00       MOV AX, [_global_arr + 4] (0x0050 + inline addend 4 = 0x0054)
        # +0x09: 9A 12 00 30 00 CALL far 0030:0012        (MZ reloc at +0x0C)
        # +0x0E: C3             RET
        target_code = bytes([
            0xB8, 0x20, 0x00,
            0xE8, 0xFA, 0x02,
            0xA1, 0x54, 0x00,
            0x9A, 0x12, 0x00, 0x30, 0x00,
            0xC3,
        ])

        load_image = bytearray(0x0200) + target_code
        # MZ relocations at (0x0010, 0x0101) and (0x0010, 0x010C)
        mz_bytes = build_synthetic_mz(bytes(load_image), [(0x0010, 0x0101), (0x0010, 0x010C)])
        self.mz = parse_mz_exe(mz_bytes)

        # Matching candidate LEDATA (with inline addend 0x0004 at +0x07)
        self.good_cand = bytes([
            0xB8, 0x00, 0x00,
            0xE8, 0x00, 0x00,
            0xA1, 0x04, 0x00,
            0x9A, 0x00, 0x00, 0x00, 0x00,
            0xC3,
        ])
        self.extdefs = ["_global_arr", "_callee_a", "_far_helper", "_callee_b"]
        self.good_fixups = [
            (0x01, 2, True, 1, 0),   # BASE _global_arr
            (0x04, 1, False, 2, 0),  # NEAR_REL _callee_a
            (0x07, 1, True, 1, 0),   # DATA_OFF _global_arr (+ inline addend 4)
            (0x0A, 3, True, 3, 0),   # FAR PTR _far_helper
        ]

    def _run_omf(self, code: bytes, fixups: list) -> VerificationResult:
        obj = parse_omf_obj(build_synthetic_omf(code, self.extdefs, fixups))
        return verify_routine(
            self.mz, self.spec, bytes(obj.seg_data[1]), obj.seg_fixups.get(1, []), self.symbols
        )

    def test_clean_match(self) -> None:
        res = self._run_omf(self.good_cand, self.good_fixups)
        self.assertEqual(res.status, VerdictStatus.MATCH, res.reasons)

    def test_missing_candidate_segment_reloc_fails(self) -> None:
        # Target has MZ reloc at +0x01 (MOV AX, seg), candidate emits literal MOV AX, 0x0020
        mut_code = bytearray(self.good_cand)
        mut_code[1:3] = struct.pack("<H", 0x0020)
        mut_fixups = [f for f in self.good_fixups if f[0] != 0x01]
        res = self._run_omf(bytes(mut_code), mut_fixups)
        self.assertEqual(res.status, VerdictStatus.MISMATCH)
        self.assertTrue(any("absent in candidate" in r for r in res.reasons))

    def test_swapped_near_callee_fails(self) -> None:
        # Swap _callee_a (idx 2) -> _callee_b (idx 4)
        mut_fixups = [(o, l, m, 4 if o == 0x04 else idx, d) for (o, l, m, idx, d) in self.good_fixups]
        res = self._run_omf(self.good_cand, mut_fixups)
        self.assertEqual(res.status, VerdictStatus.MISMATCH)
        self.assertTrue(any("OFFSET mismatch" in r for r in res.reasons))

    def test_wrong_inline_addend_fails(self) -> None:
        # Change inline addend from +4 to +6
        mut_code = bytearray(self.good_cand)
        mut_code[7:9] = struct.pack("<H", 0x0006)
        res = self._run_omf(bytes(mut_code), self.good_fixups)
        self.assertEqual(res.status, VerdictStatus.MISMATCH)
        self.assertTrue(any("OFFSET mismatch" in r for r in res.reasons))

    def test_unresolved_symbol_is_inconclusive(self) -> None:
        partial_syms = {k: v for k, v in self.symbols.items() if k != "_callee_a"}
        obj = parse_omf_obj(build_synthetic_omf(self.good_cand, self.extdefs, self.good_fixups))
        res = verify_routine(self.mz, self.spec, bytes(obj.seg_data[1]), obj.seg_fixups[1], partial_syms)
        self.assertEqual(res.status, VerdictStatus.INCONCLUSIVE)

    def test_out_of_bounds_fixup_fails(self) -> None:
        bad_fixups = self.good_fixups + [(0x0E, 1, True, 1, 0)]  # 2-byte fixup at last byte
        res = self._run_omf(self.good_cand, bad_fixups)
        self.assertEqual(res.status, VerdictStatus.MISMATCH)
        self.assertTrue(any("Out-of-bounds" in r for r in res.reasons))


if __name__ == "__main__":
    unittest.main(verbosity=2)
