"""Protect the independently authenticated parser region checkpoints."""
import hashlib
import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "vuc/scripts"))
import verify_script_parser_regions as parser


class ScriptParserRegionsTests(unittest.TestCase):
    def test_records_are_independent_of_function_acceptance(self):
        for variant, stem, extent, destinations, matched in (
            ("reduction-owner", "reduction_owner", 14922, 2, 904),
            ("early-owner", "early_owner", 14858, 51, 2493),
            ("declaration-owner", "declaration_owner", 14922, 59, 3738),
            ("typed-list-owner", "typed_list_owner", 14810, 50, 3900),
        ):
            with self.subTest(variant=variant):
                record = json.loads((ROOT / "vuc/config" /
                    ("script_parser_" + stem + "_regions.json")).read_text())
                self.assertEqual(record["scope"], "parser_instruction_regions_not_function_match")
                self.assertEqual(record["variant"], variant)
                self.assertEqual(record["original_sha256"], parser.m.decomp.CANONICAL_SHA256)
                self.assertEqual(record["original_extent"], parser.SIZE)
                self.assertEqual(record["candidate_extent"], extent)
                self.assertEqual(record["matched_instruction_bytes"], matched)
                self.assertEqual(record["matching_dispatch_destinations"], destinations)
                self.assertEqual(len(record["dispatch_deltas"]), parser.DISPATCH_ENTRIES)
                self.assertEqual(sum(d == 0 for d in record["dispatch_deltas"]), destinations)
                self.assertEqual(record["verified_numeric_bytes"], 4247)
                self.assertEqual(record["verified_token_name_pointers"], 82)
                self.assertEqual(record["authenticated_instruction_relocations"], 399)
                self.assertEqual(record["authenticated_literal_relocations"], 28)
                self.assertEqual(record["excluded_dispatch_relocations"], [375])
                self.assertEqual(record["flags"], parser.FLAGS)
                source, nodes = (parser.PROBES / n for n in parser.SOURCES[variant])
                self.assertEqual(record["grammar_sha256"], hashlib.sha256(source.read_bytes()).hexdigest())
                self.assertEqual(record["nodes_sha256"], hashlib.sha256(nodes.read_bytes()).hexdigest())
                self.assertEqual(sum(b - a for a, b in record["regions"]), matched)
                last = -1
                for a, b in record["regions"]:
                    self.assertTrue(last < a < b <= min(extent, parser.SIZE))
                    self.assertFalse(any(a <= p < b for p in record["excluded_dispatch_relocations"]))
                    last = b

    def test_original_range_bounds(self):
        raw, info = parser.m.decomp.load()
        with self.assertRaisesRegex(ValueError, "outside"):
            parser.original_range(raw, info, ".rodata", 0, 360)
        with self.assertRaisesRegex(ValueError, "outside"):
            parser.original_literal(raw, info, 0)
        self.assertEqual(len(parser.original_range(raw, info, ".text",
                                                 parser.ADDRESS, parser.SIZE)), parser.SIZE)


if __name__ == "__main__":
    unittest.main()
