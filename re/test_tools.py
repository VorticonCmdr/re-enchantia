"""Integration checks against real DOS OMF and MZ artifacts."""

from pathlib import Path
import tempfile
import unittest

from dos_tools import ToolError, assemble, link, locate
from omf_mz_verifier import (RoutineSpec, SymbolBinding, VerdictStatus, parse_mz_exe,
                            parse_omf_obj, verify_object_range)


PROBES = Path(__file__).with_name("probes")


class DosToolTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        try:
            for name in ("emu2", "tasm", "tlink"):
                locate(name)
        except ToolError as err:
            raise unittest.SkipTest(str(err)) from err

    def setUp(self):
        temporary = tempfile.TemporaryDirectory(prefix="test-enchantia-dos-")
        self.addCleanup(temporary.cleanup)
        self.directory = Path(temporary.name)
        self.cache = self.directory / "cache"

    def assemble_probe(self, source, output=None, **options):
        output = self.directory / (output or f"{source}.obj")
        return assemble(PROBES / f"{source}.asm", output, cache_dir=self.cache, **options)

    def test_linked_fixture_matches_bound_object_range(self):
        for module in ("fix_a", "fix_b"):
            self.assemble_probe(module)
            self.assertTrue((self.directory / f"{module}.lst").is_file())
        objects = [self.directory / name for name in ("fix_a.obj", "fix_b.obj")]
        output = self.directory / "fixture.exe"
        run = link(objects, output, cache_dir=self.cache)
        self.assertFalse(run.cache_hit)
        self.assertTrue(link(objects, output, cache_dir=self.cache).cache_hit)
        self.assertIn("O0000001.OBJ+\r\nO0000002.OBJ", run.metadata["response_files"]["LINK.RSP"])
        link_map = output.with_suffix(".map").read_text()
        for value in ("0000:0033       NEAR_TARGET", "0005:0013       DATUM", "0004:0002       FAR_TARGET"):
            self.assertIn(value, link_map)

        raw = output.read_bytes()
        self.assertEqual(raw[0x1C:0x22], bytes.fromhex("01 00 fb 30 6a 72"))
        mz = parse_mz_exe(raw)
        self.assertEqual(mz.reloc_records, ((0, 0x08), (0, 0x1E)))
        obj = parse_omf_obj(objects[0].read_bytes())
        spec = RoutineSpec("fixture_start", 0, 4, 0x1C)
        # The map prints grouped DATUM as 0005:0013. DATAEND's own frame is 0006.
        symbols = {"NEAR_TARGET": SymbolBinding(0, 0x33), "DATUM": SymbolBinding(5, 0x13),
                   "FAR_TARGET": SymbolBinding(4, 2)}
        segments = {1: SymbolBinding(0, 0), 2: SymbolBinding(5, 0), 3: SymbolBinding(6, 0)}
        groups = {1: SymbolBinding(5, 0)}
        result = verify_object_range(mz, spec, obj, "PROBETXT", 4, symbols,
                                     segments=segments, groups=groups)
        self.assertEqual(result.status, VerdictStatus.MATCH, result.reasons)
        segments[3] = SymbolBinding(5, 0x10)
        result = verify_object_range(mz, spec, obj, "PROBETXT", 4, symbols,
                                     segments=segments, groups=groups)
        self.assertEqual(result.status, VerdictStatus.MISMATCH)
        with self.assertRaisesRegex(ToolError, "Fixup overflow.*FAR_TARGET"):
            link(list(reversed(objects)), output, cache_dir=self.cache)
        self.assertEqual(output.read_bytes(), raw)

    def test_cold_builds_have_identical_object_map_and_image(self):
        builds = []
        for name in ("left", "right"):
            folder = self.directory / name
            cache = folder / "cache"
            objects = [folder / f"fix_{module}.obj" for module in ("a", "b")]
            for output in objects:
                run = assemble(PROBES / f"{output.stem}.asm", output, cache_dir=cache)
                self.assertFalse(run.cache_hit)
            image = folder / "fixture.exe"
            self.assertFalse(link(objects, image, cache_dir=cache).cache_hit)
            builds.append([path.read_bytes() for path in (*objects, image, image.with_suffix(".map"))])
        self.assertEqual(*builds)

    def test_include_content_invalidates_the_assembly_cache(self):
        include = self.directory / "values.inc"
        original = (PROBES / "values.inc").read_bytes()
        include.write_bytes(original)
        first = self.assemble_probe("encodes", includes=[include])
        self.assertFalse(first.cache_hit)
        self.assertTrue(self.assemble_probe("encodes", includes=[include]).cache_hit)
        include.write_bytes(original.replace(b"0201h", b"0202h"))
        second = self.assemble_probe("encodes", includes=[include])
        self.assertFalse(second.cache_hit)
        self.assertNotEqual(first.key, second.key)
        obj = parse_omf_obj((self.directory / "encodes.obj").read_bytes())
        self.assertEqual(obj.seg_data[1][0x31:0x36], bytes.fromhex("ba 02 02 ec ee"))

    def test_preserve_full_width_and_overrides(self):
        self.assemble_probe("widths", options=("/m3",))
        obj = parse_omf_obj((self.directory / "widths.obj").read_bytes())
        self.assertEqual(obj.seg_data[1], bytes.fromhex(
            "83 ce 01 81 ce 01 00 f3 26 a4 86 e0 84 c2 eb 00 e9 7e 00"
        ) + bytes(126) + b"\xc3")

    def test_explicit_and_inferred_delay_widths(self):
        first = self.assemble_probe("branches")
        other = self.assemble_probe("branches", "branches2.obj", options=("/m2",))
        self.assertNotEqual(first.key, other.key)
        one = parse_omf_obj((self.directory / "branches.obj").read_bytes())
        two = parse_omf_obj((self.directory / "branches2.obj").read_bytes())
        self.assertEqual(one.seg_data[1][:8], bytes.fromhex("eb 00 eb 00 eb 01 90 c3"))
        self.assertEqual(two.seg_data[1][:7], bytes.fromhex("eb 00 eb 00 eb 00 c3"))
        self.assertEqual(one.seg_data[1][0x109:0x10E], bytes.fromhex("75 03 e9 80 00"))
        self.assertEqual(two.seg_data[1][0x108:0x10D], bytes.fromhex("75 03 e9 80 00"))


if __name__ == "__main__":
    unittest.main()
