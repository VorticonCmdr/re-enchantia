"""Synthetic and mutation tests for the standalone OMF-to-MZ verifier."""

import io
import struct
import tempfile
import unittest
from contextlib import redirect_stdout
from pathlib import Path

from omf_mz_verifier import (
    RoutineSpec, SymbolBinding, VerdictStatus, VerificationResult,
    _omf_record, _omf_str, build_synthetic_mz, build_synthetic_omf, parse_mz_exe,
    parse_omf_obj, verify_object_range, verify_routine,
)
from verify_link import verify_link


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
        with self.assertRaisesRegex(ValueError, "Out-of-bounds FIXUPP"):
            self._run_omf(self.good_cand, bad_fixups)

    def test_missing_relocation_wins_over_unresolved_near_call(self) -> None:
        candidate = bytearray(self.good_cand)
        candidate[1:3] = bytes.fromhex('20 00')
        fixups = [fixup for fixup in self.good_fixups if fixup[0] != 1]
        obj = parse_omf_obj(build_synthetic_omf(candidate, self.extdefs, fixups))
        del self.symbols['_callee_a']
        result = verify_object_range(self.mz, self.spec, obj, 1, 0, self.symbols)
        self.assertEqual(result.status, VerdictStatus.MISMATCH)
        self.assertTrue(any('absent in candidate' in reason for reason in result.reasons))
        self.assertTrue(any('Unresolved symbol' in reason for reason in result.reasons))

    def test_candidate_relocation_absent_in_target(self) -> None:
        without_far_relocation = parse_mz_exe(build_synthetic_mz(self.mz.load_image, [(0, 0x0201)]))
        obj = parse_omf_obj(build_synthetic_omf(self.good_cand, self.extdefs, self.good_fixups))
        result = verify_object_range(without_far_relocation, self.spec, obj, 1, 0, self.symbols)
        self.assertEqual(result.status, VerdictStatus.MISMATCH)
        self.assertTrue(any('absent in target' in reason for reason in result.reasons))

    def test_far_pointer_segment_and_offset_compared_independently(self) -> None:
        for offset, label in ((0x0A, 'OFFSET'), (0x0C, 'FAR PTR segment')):
            with self.subTest(offset=offset):
                candidate = bytearray(self.good_cand)
                candidate[offset] = 1
                result = self._run_omf(candidate, self.good_fixups)
                self.assertEqual(result.status, VerdictStatus.MISMATCH)
                self.assertTrue(any(label in reason for reason in result.reasons))

    def test_relocation_aliases_preserved_and_duplicates_mismatch(self) -> None:
        records = [(0x0010, 0x010C), (0x0010, 0x0101), (0, 0x0201)]
        mz = parse_mz_exe(build_synthetic_mz(self.mz.load_image, records))
        self.assertEqual(mz.reloc_records, tuple(records))
        self.assertEqual(mz.reloc_offsets, {0x0201, 0x020C})
        obj = parse_omf_obj(build_synthetic_omf(self.good_cand, self.extdefs, self.good_fixups))
        result = verify_object_range(mz, self.spec, obj, 1, 0, self.symbols)
        self.assertEqual(result.status, VerdictStatus.MISMATCH)
        self.assertTrue(any('target 2, candidate 1' in reason for reason in result.reasons))


def _ledata(segment, offset, data):
    return _omf_record(0xA0, struct.pack('<BH', segment, offset) + data)


def _module(length, records, *, declarations=b''):
    return parse_omf_obj(b''.join((
        _omf_record(0x80, _omf_str('mutation')),
        _omf_record(0x96, b''.join(map(_omf_str, ('', 'CODE', 'DATA', 'DGROUP')))),
        _omf_record(0x98, struct.pack('<BHBBB', 0x48, length, 2, 1, 1)),
        declarations, *records, _omf_record(0x8A, b'\x00'),
    )))


class TestObjectRange(unittest.TestCase):
    def test_near_call_uses_caller_cs_and_reports_first_differing_byte(self):
        image = b'\0' * 0x7E + bytes.fromhex('E8 D6 78')
        mz = parse_mz_exe(build_synthetic_mz(image, []))
        obj = parse_omf_obj(build_synthetic_omf(b'\xE8\0\0', ['callee'], [(1, 1, False, 1, 0)]))
        spec = RoutineSpec('startup_call', 0, 0x007E, 3)
        for destination, status in ((SymbolBinding(0, 0x7957), VerdictStatus.MATCH),
                                    (SymbolBinding(1, 0x7947), VerdictStatus.MATCH),
                                    (SymbolBinding(1, 0x7957), VerdictStatus.MISMATCH),
                                    (SymbolBinding(0x1000, 0), VerdictStatus.MISMATCH)):
            with self.subTest(destination=destination):
                result = verify_object_range(mz, spec, obj, 'CODE', 0, {'callee': destination})
                self.assertEqual(result.status, status, result.reasons)
                if destination == SymbolBinding(1, 0x7957):
                    self.assertIn('expected 0x78E6', result.reasons[0])
                    self.assertIn('file 0x9F, 0000:007F', result.diagnostics[0])
                    self.assertIn('OBJ [E8 00 00], MZ [E8 D6 78]', result.diagnostics[1])
                    self.assertTrue(any('0001:7957' in item for item in result.diagnostics))
                if destination == SymbolBinding(0x1000, 0):
                    self.assertIn('unreachable', result.reasons[0])

    def test_near_call_can_wrap_ip_at_end_of_segment(self):
        image = bytearray(0x10000)
        image[-3:] = bytes.fromhex('E8 01 00')
        mz = parse_mz_exe(build_synthetic_mz(image, []))
        obj = parse_omf_obj(build_synthetic_omf(b'\xE8\0\0', ['callee'], [(1, 1, False, 1, 0)]))
        result = verify_object_range(mz, RoutineSpec('wrap', 0, 0xFFFD, 3), obj, 1, 0,
                                     {'callee': SymbolBinding(0, 1)})
        self.assertEqual(result.status, VerdictStatus.MATCH, result.reasons)

    def test_segment_relative_frame_can_change_independently_of_target(self):
        mz = parse_mz_exe(build_synthetic_mz(b'\xA1\x26\x00', []))
        declarations = (
            _omf_record(0x98, struct.pack('<BHBBB', 0x68, 0x40, 3, 1, 1)) +
            _omf_record(0x9A, b'\x04\xFF\x02') + _omf_record(0x8C, _omf_str('value') + b'\0')
        )
        obj = _module(3, [_ledata(1, 0, b'\xA1\x02\0'), _omf_record(0x9C, b'\xC4\x01\x12\x01\x01\x04\0')],
                      declarations=declarations)
        spec = RoutineSpec('load', 0, 0, 3)
        symbols = {'value': SymbolBinding(5, 0x20)}
        result = verify_object_range(mz, spec, obj, 1, 0, symbols, groups={1: SymbolBinding(5, 0)})
        self.assertEqual(result.status, VerdictStatus.MATCH, result.reasons)
        result = verify_object_range(mz, spec, obj, 1, 0, symbols, groups={1: SymbolBinding(6, 0)})
        self.assertEqual(result.status, VerdictStatus.MISMATCH)
        self.assertIn('expected 0x0016', result.reasons[0])
        result = verify_object_range(mz, spec, obj, 1, 0, symbols)
        self.assertEqual(result.status, VerdictStatus.INCONCLUSIVE)
        self.assertTrue(any('Unresolved frame' in reason for reason in result.reasons))

    def test_threads_across_fixupp_records_resolve_group_target_and_frame(self):
        declarations = (_omf_record(0x98, struct.pack('<BHBBB', 0x68, 0x40, 3, 1, 1)) +
                        _omf_record(0x9A, b'\x04\xFF\x02'))
        threads = _omf_record(0x9C, b'\x45\x01\x06\x01')  # Frame 1 and target 2 both use GRPDEF 1.
        data = _ledata(1, 0, bytes.fromhex('a1 02 00'))
        fixups = _omf_record(0x9C, bytes.fromhex('c4 01 9a 34 00'))
        obj = _module(3, [threads, data, fixups], declarations=declarations)
        mz = parse_mz_exe(build_synthetic_mz(bytes.fromhex('a1 36 00'), []))
        result = verify_object_range(mz, RoutineSpec('load', 0, 0, 3), obj, 1, 0, {},
                                     groups={1: SymbolBinding(5, 0)})
        self.assertEqual(result.status, VerdictStatus.MATCH, result.reasons)
        undefined = _omf_record(0x9C, bytes.fromhex('c4 01 9b 34 00'))
        with self.assertRaisesRegex(ValueError, 'undefined FIXUPP thread'):
            _module(3, [threads, data, undefined], declarations=declarations)

    def test_slice_split_between_ledata_with_nonzero_contribution(self):
        declarations = _omf_record(0x8C, _omf_str('callee') + b'\0')
        data = _ledata(1, 6, bytes.fromhex('e8 00 00 c3'))
        fixups = _omf_record(0x9C, bytes.fromhex('84 01 56 01'))
        start = _ledata(1, 2, bytes.fromhex('de ad 50 51'))
        obj = _module(10, [start, data, fixups], declarations=declarations)
        spec = RoutineSpec('split', 0x10, 0xF4, 6)
        symbols = {'callee': SymbolBinding(0x10, 0x120)}
        mz = parse_mz_exe(build_synthetic_mz(bytes(0x1F4) + bytes.fromhex('50 51 e8 27 00 c3'), []))
        result = verify_object_range(mz, spec, obj, 1, 4, symbols, segments={1: SymbolBinding(0x10, 0xF0)})
        self.assertEqual(result.status, VerdictStatus.MATCH, result.reasons)

        obj = _module(10, [_ledata(1, 4, b'\x50'), data, fixups], declarations=declarations)
        result = verify_object_range(mz, spec, obj, 1, 4, symbols)
        self.assertEqual(result.status, VerdictStatus.INCONCLUSIVE)
        self.assertIn('Missing LEDATA coverage', result.reasons[0])

    def test_fixup_must_fit_the_led_record_and_the_selected_slice(self):
        declarations = _omf_record(0x8C, _omf_str('value') + b'\0')
        fixup = _omf_record(0x9C, bytes.fromhex('c4 00 56 01'))
        with self.assertRaisesRegex(ValueError, 'Out-of-bounds FIXUPP'):
            _module(3, [_ledata(1, 0, b'\0'), fixup, _ledata(1, 1, b'\0\xC3')], declarations=declarations)
        obj = _module(3, [_ledata(1, 0, b'\0\0\xC3'), fixup], declarations=declarations)
        mz = parse_mz_exe(build_synthetic_mz(b'\0\0\xC3', []))
        for offset, length in ((1, 2), (0, 1)):
            with self.subTest(offset=offset, length=length):
                result = verify_object_range(mz, RoutineSpec('crossing', 0, offset, length), obj, 1,
                                             offset, {'value': SymbolBinding(0, 0)})
                self.assertEqual(result.status, VerdictStatus.INCONCLUSIVE)
                self.assertIn('crosses the slice boundary', result.reasons[0])

    def test_unsupported_records_cannot_certify_bytes(self):
        mz = parse_mz_exe(build_synthetic_mz(b'\x90\xC3', []))
        obj = _module(2, [_ledata(1, 0, b'\x90\xC3'), _omf_record(0xCE, b'\x02\0')])
        result = verify_object_range(mz, RoutineSpec('vendor', 0, 0, 2), obj, 1, 0, {})
        self.assertEqual(result.status, VerdictStatus.INCONCLUSIVE)
        self.assertIn('Unsupported OMF record 0xCE', result.reasons[0])

    def test_nested_lidata_expands_and_a_lidata_fixup_is_inconclusive(self):
        nested = bytes.fromhex('02 00 02 00 02 00 00 00 01 90 01 00 00 00 01 cc')
        iterated = _omf_record(0xA2, bytes.fromhex('01 00 00') + nested)
        led = _ledata(1, 6, b'\xC3')
        mz = parse_mz_exe(build_synthetic_mz(bytes.fromhex('90 90 cc 90 90 cc c3'), []))
        spec = RoutineSpec('nested', 0, 0, 7)
        obj = _module(7, [iterated, led])
        result = verify_object_range(mz, spec, obj, 1, 0, {})
        self.assertEqual(result.status, VerdictStatus.MATCH, result.reasons)
        fixup = _omf_record(0x9C, bytes.fromhex('c4 09 54 01'))
        obj = _module(7, [iterated, fixup, led])
        result = verify_object_range(mz, spec, obj, 1, 0, {})
        self.assertEqual(result.status, VerdictStatus.INCONCLUSIVE)
        self.assertIn('Unsupported FIXUPP on LIDATA', result.reasons[0])
        result = verify_object_range(mz, RoutineSpec('led', 0, 6, 1), obj, 1, 6, {})
        self.assertEqual(result.status, VerdictStatus.MATCH)

    def test_absolute_far_pointer_has_no_loader_relocation(self):
        absolute = bytes.fromhex('00 00 b8 00 00 10 03 01 01')
        data = _ledata(1, 0, bytes.fromhex('02 00 00 00'))
        fixup = _omf_record(0x9C, bytes.fromhex('cc 00 50 02 06 00'))
        obj = _module(4, [data, fixup], declarations=_omf_record(0x98, absolute))
        mz = parse_mz_exe(build_synthetic_mz(bytes.fromhex('08 00 00 b8'), []))
        result = verify_object_range(mz, RoutineSpec('ptr', 0, 0, 4), obj, 1, 0, {})
        self.assertEqual(result.status, VerdictStatus.MATCH, result.reasons)

    def test_local_public_uses_its_group_as_external_frame(self):
        declarations = (
            _omf_record(0x98, struct.pack('<BHBBB', 0x68, 0x40, 3, 1, 1)) +
            _omf_record(0x9A, b'\x04\xFF\x02') +
            _omf_record(0xB6, bytes.fromhex('01 02') + _omf_str('value') + bytes.fromhex('03 00 00')) +
            _omf_record(0xB4, _omf_str('value') + b'\0')
        )
        obj = _module(3, [_ledata(1, 0, b'\xA1\0\0'), _omf_record(0x9C, bytes.fromhex('c4 01 56 01'))],
                      declarations=declarations)
        mz = parse_mz_exe(build_synthetic_mz(bytes.fromhex('a1 13 00'), []))
        spec = RoutineSpec('local', 0, 0, 3)
        wrong_global = {'value': SymbolBinding(5, 8)}
        result = verify_object_range(mz, spec, obj, 1, 0, wrong_global, segments={2: SymbolBinding(6, 0)},
                                     groups={1: SymbolBinding(5, 0)})
        self.assertEqual(result.status, VerdictStatus.MATCH, result.reasons)

    def test_relocations_that_straddle_both_edges(self):
        mz = parse_mz_exe(build_synthetic_mz(b'\0\0\0\0\0', [(0, 0), (0, 3)]))
        spec = RoutineSpec('edges', 0, 1, 3)
        self.assertEqual(mz.slice_routine(spec), (b'\0\0\0', {-1, 2}))
        result = verify_routine(mz, spec, b'\0\0\0', [], {})
        self.assertEqual(result.status, VerdictStatus.MISMATCH)
        self.assertIn('0000:0000', result.diagnostics[0])
        self.assertEqual(len(result.reasons), 2)


class TestMalformedInputs(unittest.TestCase):
    def test_mz_page_count_and_declared_boundaries(self):
        good = build_synthetic_mz(bytes(480), [])
        self.assertEqual(len(parse_mz_exe(good).load_image), 480)  # Final page length zero means 512.
        for field, value, message in ((2, 512, 'page count'), (4, 0, 'page count'),
                                      (4, 2, 'past end of file'), (2, 500, 'trailing byte'),
                                      (8, 1, 'header size')):
            with self.subTest(field=field, value=value):
                damaged = bytearray(good)
                struct.pack_into('<H', damaged, field, value)
                with self.assertRaisesRegex(ValueError, message):
                    parse_mz_exe(damaged)

    def test_mz_relocation_table_and_word_must_fit_their_regions(self):
        for offset in (3, 4, 100):
            with self.subTest(offset=offset):
                with self.assertRaisesRegex(ValueError, 'outside the load image'):
                    parse_mz_exe(build_synthetic_mz(bytes(4), [(0, offset)]))
        damaged = bytearray(build_synthetic_mz(bytes(4), [(0, 2)]))
        struct.pack_into('<H', damaged, 24, 31)
        with self.assertRaisesRegex(ValueError, 'outside the header'):
            parse_mz_exe(damaged)

    def test_omf_truncation_and_checksum_validation(self):
        good = build_synthetic_omf(b'\xC3', [], [])
        for damaged, message in ((good[:-1], 'Invalid length'), (good + b'\0', 'Truncated OMF record header')):
            with self.subTest(message=message):
                with self.assertRaisesRegex(ValueError, message):
                    parse_omf_obj(damaged)
        damaged = bytearray(good)
        damaged[5] ^= 0x20
        with self.assertRaisesRegex(ValueError, 'Invalid OMF checksum'):
            parse_omf_obj(damaged)


class TestWholeLinkVerification(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        self.build = self.root / 'build'
        self.build.mkdir()
        self.map = self.build / 'IMAGE.MAP'
        self.map.write_text(
            'Start Stop Length Name Class\n'
            '00000H 00002H 00003H PROBE CODE\n'
            '\nDetailed map of segments\n'
            '0000:0000 0003 C=CODE S=PROBE G=(none) M=Test.ASM ACBP=48\n'
            '\nAddress Publics by Name\n'
            '0000:0000 idle SAMPLE\n'
            '\nAddress Publics by Value\n'
            '0000:0000 idle SAMPLE\n'
            '\nProgram entry point at 0000:0000\n', encoding='ascii',
        )
        obj = b''.join((
            _omf_record(0x80, _omf_str('Test.ASM')),
            _omf_record(0x96, b''.join(map(_omf_str, ('', 'PROBE', 'CODE')))),
            _omf_record(0x98, struct.pack('<BHBBB', 0x48, 3, 2, 3, 1)),
            _omf_record(0x90, b'\0\1' + _omf_str('SAMPLE') + b'\0\0\0'),
            _ledata(1, 0, bytes.fromhex('90 90 c3')),
            _omf_record(0x8A, b'\0'),
        ))
        (self.build / 'Test.oBj').write_bytes(obj)
        self.reference = self.root / 'image.ExE'
        self.output = self.build / 'IMAGE.EXE'

    def _write_images(self, data: bytes) -> None:
        image = build_synthetic_mz(data, [])
        self.reference.write_bytes(image)
        self.output.write_bytes(image)

    def test_strict_coverage_and_case_insensitive_artifact_names(self):
        with redirect_stdout(io.StringIO()) as output:
            self._write_images(bytes.fromhex('90 90 c3'))
            verify_link(self.build, self.reference, require_full_coverage=True)
            self.assertIn('Object coverage 3/3 image bytes', output.getvalue())
            self._write_images(bytes.fromhex('90 90 c3 00'))
            verify_link(self.build, self.reference)
            self.assertIn('Object coverage 3/4 image bytes', output.getvalue())
            with self.assertRaisesRegex(ValueError, 'Incomplete OMF coverage.*0x3'):
                verify_link(self.build, self.reference, require_full_coverage=True)

    def test_map_public_addresses_and_contributions_must_agree_with_obj(self):
        self._write_images(bytes.fromhex('90 90 c3'))
        correct = self.map.read_text()
        for old, new, error in (('0000:0000 idle', '0000:0001 idle', 'SAMPLE does not agree'),
                                ('ACBP=48', 'ACBP=28', '0 detailed map matches'),
                                ('entry point at 0000:0000', 'entry point at 0000:0001', 'disagrees with the map')):
            with self.subTest(error=error):
                self.map.write_text(correct.replace(old, new))
                with self.assertRaisesRegex(ValueError, error):
                    verify_link(self.build, self.reference)

    def test_only_adjacent_public_definitions_may_change_order(self):
        from omf_records import same_except_public_order

        first = _omf_record(0x90, b'\0\1' + _omf_str('FIRST') + b'\0\0\0')
        second = _omf_record(0x90, b'\0\1' + _omf_str('SECOND') + b'\1\0\0')
        data = _ledata(1, 0, b'AB')
        other = _ledata(1, 0, b'BA')
        self.assertTrue(same_except_public_order(first + second + data, second + first + data))
        self.assertFalse(same_except_public_order(first + data + second, second + data + first))
        self.assertFalse(same_except_public_order(first + second + data, first + first + data))
        self.assertFalse(same_except_public_order(first + second + data, second + first + other))
        self.assertFalse(same_except_public_order(data + other, other + data))

    def test_whole_file_reports_the_diverging_object_range(self):
        self._write_images(bytes.fromhex('90 90 c3'))
        self.reference.write_bytes(build_synthetic_mz(bytes.fromhex('90 91 c3'), []))
        with redirect_stdout(io.StringIO()), self.assertRaisesRegex(ValueError, '0000:0001'):
            verify_link(self.build, self.reference)

    def test_whole_file_compares_bytes_outside_object_coverage(self):
        self._write_images(bytes.fromhex('90 90 c3 00'))
        self.reference.write_bytes(build_synthetic_mz(bytes.fromhex('90 90 c3 ff'), []))
        with redirect_stdout(io.StringIO()), self.assertRaisesRegex(ValueError, 'MZ files differ at file 0x23'):
            verify_link(self.build, self.reference)
