"""Validate the independently verified expression-checker data checkpoint."""
import hashlib
import json
from pathlib import Path
import struct
import sys
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "vuc/scripts"))
import verify_checker_tables as checker


class CheckerTablesTests(unittest.TestCase):
    def test_record_authenticates_original_tables(self):
        raw, info = checker.match.decomp.load()
        record = json.loads((ROOT / "vuc/config/checker_operator_data_verification.json").read_text())
        self.assertEqual(record["scope"], "checker_operator_data_not_function_match")
        self.assertEqual(record["original_sha256"], checker.match.decomp.CANONICAL_SHA256)
        self.assertEqual(record["source_sha256"], hashlib.sha256(checker.SOURCE.read_bytes()).hexdigest())
        self.assertEqual(record["function"], checker.FUNCTION)
        self.assertEqual(record["flags"], list(checker.FLAGS))
        self.assertEqual(record["original_extent"], checker.SIZE)
        self.assertEqual(record["candidate_extent"], 19297)
        self.assertEqual(record["verified_bytes"], 112)
        self.assertEqual({t["name"] for t in record["tables"]}, set(checker.TABLES))
        self.assertEqual(sum(t["size"] for t in record["tables"]), 112)
        for row in record["tables"]:
            address, _, refs = checker.TABLES[row["name"]]
            self.assertEqual(int(row["address"], 16), address)
            self.assertEqual(row["size"], checker.TABLE_SIZE)
            self.assertEqual(row["resolved_relocations"], 12 if row["name"] == "operator_names" else 0)
            data = checker.original_bytes(raw, info, ".rodata", address, row["size"])
            self.assertEqual(hashlib.sha256(data).hexdigest(), row["sha256"])
            self.assertEqual(row["original_references"], [hex(p) for p in refs])
            self.assertEqual(len(row["candidate_reference_offsets"]), len(refs))
            for p in refs:
                self.assertEqual(checker.original_bytes(raw, info, ".text", p, 5),
                                 b"\xbe" + struct.pack("<I", address))

    def test_rejects_linked_executable_as_candidate(self):
        raw, info = checker.match.decomp.load()
        with self.assertRaisesRegex(ValueError, "relocatable ELF32"):
            checker.verify(raw, info, raw)

    def test_rejects_out_of_section_range(self):
        raw, info = checker.match.decomp.load()
        with self.assertRaisesRegex(ValueError, "outside"):
            checker.original_bytes(raw, info, ".rodata", 0, 56)


if __name__ == "__main__":
    unittest.main()
