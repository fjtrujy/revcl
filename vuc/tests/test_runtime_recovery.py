"""Keep zero-st_size runtime recovery distinct from application acceptance."""
import json
from pathlib import Path
import sys
import unittest

SCRIPTS = Path(__file__).resolve().parents[1] / "scripts"
sys.path.insert(0, str(SCRIPTS))
import recover_runtime_functions as runtime


class RuntimeRecoveryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.original, cls.info = runtime.decomp.load()
        cls.rows = json.loads(runtime.CONFIG.read_text())

    def test_real_original_boundaries_and_alignment(self):
        sizes = []
        padding = []
        for row in self.rows:
            with self.subTest(symbol=row["symbol"]):
                terminal = 0xf4 if row["symbol"] == "_start" else 0xc3
                offset, body, tail = runtime.bounded_body(
                    self.original, row["symbol"], row["size"], terminal, True)
                self.assertEqual(offset + self.info["text"]["address"],
                                 int(row["address"], 0))
                sizes.append(len(body))
                padding.append(tail)
        self.assertEqual(sum(sizes), 234)
        self.assertEqual(sum(padding), 38)

    def test_wrong_extent_is_rejected(self):
        for row in self.rows:
            terminal = 0xf4 if row["symbol"] == "_start" else 0xc3
            with self.subTest(symbol=row["symbol"]):
                with self.assertRaises(ValueError):
                    runtime.bounded_body(self.original, row["symbol"],
                                         row["size"] + 1, terminal, True)

    def test_gmon_slot_is_derived_from_real_dynamic_relocation(self):
        sections, headers = runtime.match.elf_sections(self.original)
        self.assertEqual(runtime.gmon_got(self.original, sections, headers),
                         0x0808a780)

    def test_padding_is_not_arbitrary_bytes(self):
        self.assertTrue(runtime.padding_only(b"\x89\xf6\x90"))
        self.assertFalse(runtime.padding_only(b"\x90\xc3"))


if __name__ == "__main__":
    unittest.main()
