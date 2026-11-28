"""Preserve the recovered source-emitted checker table order."""
import hashlib
import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "vuc/scripts"))
import verify_checker_tables as checker


class CheckerClassOwnerTests(unittest.TestCase):
    def test_explicit_owner_layout(self):
        old_source, old = checker.source_variant("baseline")
        source, new = checker.source_variant("class-owner")
        self.assertNotEqual(source, old_source)
        self.assertEqual(new["operator_names"][1], 0)
        self.assertEqual(new["operator_classes"][1], checker.TABLE_SIZE)
        self.assertEqual(old["operator_names"][1], checker.TABLE_SIZE)
        self.assertEqual(old["operator_classes"][1], 0)
        for key in new:
            self.assertEqual(new[key][0], old[key][0])
            self.assertEqual(new[key][2], old[key][2])
        with self.assertRaises(ValueError):
            checker.source_variant("unknown")

    def test_record_retains_data_and_improves_instruction_match(self):
        source, _ = checker.source_variant("class-owner")
        digest = hashlib.sha256(source.read_bytes()).hexdigest()
        records = ROOT / "vuc/config"
        tables = json.loads((records / "checker_class_owner_operator_data.json").read_text())
        previous = json.loads((records / "checker_operator_data_verification.json").read_text())
        for record in (tables, previous):
            self.assertEqual(record["scope"], "checker_operator_data_not_function_match")
            self.assertEqual(record["original_sha256"], checker.match.decomp.CANONICAL_SHA256)
            self.assertEqual(record["verified_bytes"], 112)
        self.assertEqual(tables["source_sha256"], digest)
        for current, original in zip(tables["tables"], previous["tables"]):
            for key in ("name", "address", "size", "sha256", "resolved_relocations"):
                self.assertEqual(current[key], original[key])
        regions = json.loads((records / "checker_class_owner_instruction_regions.json").read_text())
        self.assertEqual(regions["scope"], "checker_instruction_regions_not_function_match")
        self.assertEqual(regions["source_sha256"], digest)
        self.assertEqual(regions["candidate_extent"], 19297)
        self.assertEqual(regions["original_extent"], 19262)
        self.assertEqual(regions["matched_instruction_bytes"], 469)
        self.assertEqual(regions["authenticated_instruction_relocations"], 1154)
        self.assertEqual(regions["excluded_dispatch_relocations"], [48, 9712])
        self.assertEqual(sum(b - a for a, b in regions["regions"]), 469)


if __name__ == "__main__":
    unittest.main()
