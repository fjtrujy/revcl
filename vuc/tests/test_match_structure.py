import importlib.util
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location(
    "vuc_match_structure", ROOT / "vuc/scripts/match_structure.py")
structure = importlib.util.module_from_spec(spec)
spec.loader.exec_module(structure)


class ProtectedStructureTests(unittest.TestCase):
    def setUp(self):
        self.table = bytes.fromhex(
            "ffff011eb302b4030000860605e427009e06c2010000f90705e427009108e51f0000")
        self.prologue = bytes.fromhex("5589e581ec98010000")
        self.original = self.prologue + b"abcdefghij"
        self.requirements = {
            "stack_frame": 408, "exact_ranges": [{"offset": 9, "size": 4}]
        }

    def test_exact_lsda_extent_and_call_rows(self):
        table, rows = structure.lsda_bytes(self.table + b"unrelated")
        self.assertEqual(table, self.table)
        self.assertEqual(rows, [[307, 436, 0, 0], [774, 5, 5092, 0],
                                [798, 194, 0, 0], [1017, 5, 5092, 0],
                                [1041, 4069, 0, 0]])

    def test_reject_malformed_lsda(self):
        for table in (b"", self.table[:-1], b"\xff\xff\x01\x80",
                      b"\xff\xff\x01\x04\x00\x01\x00\x01"):
            with self.subTest(table=table), self.assertRaises(ValueError):
                structure.lsda_bytes(table)

    def test_frame_and_protected_text(self):
        self.assertEqual(structure.verify_frame_ranges(
            self.original, self.original, self.requirements), 4)
        later_change = self.original[:-1] + b"!"
        self.assertEqual(structure.verify_frame_ranges(
            self.original, later_change, self.requirements), 4)
        with self.assertRaisesRegex(ValueError, "stack frame changed"):
            structure.verify_frame_ranges(self.original,
                self.original[:5] + b"\x88" + self.original[6:], self.requirements)
        with self.assertRaisesRegex(ValueError, "exact text range changed"):
            structure.verify_frame_ranges(self.original,
                self.original[:9] + b"!" + self.original[10:], self.requirements)

    def test_reject_overlapping_or_out_of_range_protection(self):
        for ranges in ([{"offset": 9, "size": 4}, {"offset": 12, "size": 1}],
                       [{"offset": 9, "size": 99}],
                       [{"offset": -1, "size": 1}]):
            with self.subTest(ranges=ranges), self.assertRaises(ValueError):
                structure.verify_frame_ranges(self.original, self.original,
                    dict(self.requirements, exact_ranges=ranges))

    def test_stack_call_audit(self):
        code = bytes.fromhex("8d45a8890424e800000000")
        text = ("  1000:\t8d 45 a8\tlea eax,[ebp-0x58]\n"
                "  1003:\t89 04 24\tmov DWORD PTR [esp],eax\n"
                "  1006:\te8 00 00 00 00\tcall 0x100b\n")
        rows = structure.call_slots(code, 0x1000, text, {0x100b: [0, 4]})
        self.assertEqual(rows, [(0x100b, "[ebp-0x58]", None)])
        self.assertEqual(structure.compare_slots(rows, rows, 1), 1)
        with self.assertRaisesRegex(ValueError, "slots changed"):
            structure.compare_slots(rows, [(0x100b, "[ebp-0x48]", None)], 1)
        with self.assertRaisesRegex(ValueError, "sequence changed"):
            structure.compare_slots(rows, [(0x100c, "[ebp-0x58]", None)], 1)
        with self.assertRaisesRegex(ValueError, "incomplete"):
            structure.call_slots(code, 0x1000, text.splitlines()[0], {0x100b: [0]})
        with self.assertRaisesRegex(ValueError, "disassembly mismatch"):
            structure.call_slots(code, 0x1000, text.replace("8d 45 a8", "8d 45 b8"),
                                 {0x100b: [0]})


if __name__ == "__main__":
    unittest.main()
