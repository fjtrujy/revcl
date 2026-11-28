"""Regression tests for the separate unresolved checker instruction evidence."""
import hashlib
import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "vuc/scripts"))
import verify_checker_instruction_regions as regions


class CheckerInstructionRegionTests(unittest.TestCase):
    def test_instruction_comparison_requires_boundaries_and_whole_bytes(self):
        original = b"\x90\x90\x55\x89\xe5\xc3"
        lengths = {0: 1, 1: 1, 2: 1, 3: 2, 5: 1}
        self.assertEqual(regions.compare_instructions(original, original, lengths, lengths, []),
                         [[0, 6]])
        changed = original[:4] + b"\xe4" + original[5:]
        self.assertEqual(regions.compare_instructions(original, changed, lengths, lengths, []),
                         [[0, 3], [5, 6]])
        shifted = dict(lengths)
        shifted[3] = 1
        self.assertEqual(regions.compare_instructions(original, original, lengths, shifted, []),
                         [[0, 3], [5, 6]])
        self.assertEqual(regions.compare_instructions(original, original, lengths, lengths, [4]),
                         [[0, 3], [5, 6]])

    def test_array_addresses_are_not_string_literals(self):
        raw, info = regions.m.decomp.load()
        refs = regions.literal_references(raw, info,
            "mov esi,0x8075eec\nmov ebx,0x8072286\njmp 0x8075f24\n")
        self.assertEqual(refs, {b"\0": {0x8072286}})

    def test_record_is_independent_of_function_inventory(self):
        record = json.loads((ROOT / "vuc/config/checker_instruction_region_verification.json").read_text())
        self.assertEqual(record["scope"], "checker_instruction_regions_not_function_match")
        self.assertEqual(record["original_sha256"], regions.m.decomp.CANONICAL_SHA256)
        self.assertEqual(record["source_sha256"], hashlib.sha256(regions.SOURCE.read_bytes()).hexdigest())
        self.assertEqual(record["function"], regions.FUNCTION)
        self.assertEqual(record["original_extent"], 19262)
        self.assertEqual(record["candidate_extent"], 19297)
        self.assertEqual(record["authenticated_instruction_relocations"], 1154)
        self.assertEqual(record["excluded_dispatch_relocations"], [48, 9712])
        self.assertEqual(record["matched_instruction_bytes"], 465)
        self.assertEqual(record["verified_operator_data_bytes"], 112)
        self.assertEqual(record["verified_type_name_data_bytes"], 28)
        last = -1
        for start, end in record["regions"]:
            self.assertTrue(last < start < end <= record["original_extent"])
            self.assertFalse(any(start <= p < end for p in record["excluded_dispatch_relocations"]))
            last = end
        self.assertEqual(sum(b - a for a, b in record["regions"]), 465)


if __name__ == "__main__":
    unittest.main()
