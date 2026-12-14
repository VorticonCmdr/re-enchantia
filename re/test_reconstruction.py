"""Regression cases for the CURSE-specific index, link and listing checks."""
import copy
import json
import tempfile
import unittest
from pathlib import Path

from build import HERE, ORDER, build, declarations
from check_target import check, reference
from dos_tools import ToolError, locate
from verify import check_listings, verify


class DeclarationsTest(unittest.TestCase):
    def test_no_operand_values_in_generated_declarations(self):
        symbols = json.loads((HERE / "symbols.json").read_text())
        moved = copy.deepcopy(symbols)
        for binding in moved["bindings"].values():
            binding.update(offset="0001", segment="FFF0")
        with tempfile.TemporaryDirectory() as work:
            for module in ORDER:
                paths = declarations(module, symbols, Path(work))
                first = [file.read_bytes() for file in paths]
                declarations(module, moved, Path(work))
                self.assertEqual(first, [file.read_bytes() for file in paths])


@unittest.skipUnless((HERE.parent / "game/CURSE.EXE").is_file(), "Local reference unavailable")
class IndexTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        path, cls.manifest, cls.counts, cls.calls = reference()
        cls.data = path.read_bytes()

    def test_layout_and_opcodes(self):
        self.assertEqual(sum(self.counts.values()), 111094)
        self.assertEqual(self.counts["code"], 57876)
        self.assertEqual(len(self.calls), 689)
        self.assertEqual(self.calls[0x007E], 0x7957)
        self.assertEqual(self.calls[0x8C62], 0x69BE)
        self.assertEqual(self.calls[0x8C70], 0x69CD)

    def test_mutated_evidence(self):
        for key in ("boundary", "hash", "relocation", "caller", "order", "table"):
            with self.subTest(key=key):
                index = copy.deepcopy(self.manifest)
                entries = {item["name"]: item for item in index["routines"]}
                if key == "boundary":
                    entries["startup"]["offset"] = "001B"
                elif key == "hash":
                    entries["startup"]["sha256"] = "0" * 64
                elif key == "relocation":
                    entries["startup"]["relocations"].pop()
                elif key == "caller":
                    entries["read_joystick_buttons"]["callers"] = ["8C70"]
                elif key == "order":
                    index["relocations"].reverse()
                else:
                    index["dispatch"][0]["targets"][0] = "0001"
                with self.assertRaises(ValueError):
                    check(self.data, index)

    def test_full_build_and_listing_drift(self):
        try:
            for name in ("emu2", "tasm", "tlink"):
                locate(name)
        except ToolError as error:
            self.skipTest(str(error))
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            build(directory)
            verify(directory)
            listing = directory / "core.lst"
            listing.write_bytes(listing.read_bytes().replace(b"call clear_text_screen", b"call main_loop"))
            with self.assertRaisesRegex(ValueError, "Wrong callee at 007E"):
                check_listings(directory, self.manifest, self.calls)


if __name__ == "__main__":
    unittest.main()
