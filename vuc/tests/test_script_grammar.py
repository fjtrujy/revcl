"""Validate the archived grammar verification record without requiring Bison."""
import hashlib
import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "vuc/scripts"))
import verify_script_grammar as grammar


class GrammarVerificationTests(unittest.TestCase):
    def test_record_authenticates_original_tables_and_grammar(self):
        record = json.loads((ROOT / "vuc/config/script_grammar_verification.json").read_text())
        raw, info = grammar.decomp.load()
        self.assertEqual(record["scope"], "parser_grammar_data_not_function_match")
        self.assertEqual(record["original_sha256"], grammar.decomp.CANONICAL_SHA256)
        self.assertEqual(record["grammar_sha256"], hashlib.sha256(grammar.GRAMMAR.read_bytes()).hexdigest())
        self.assertEqual({r["symbol"] for r in record["verified_tables"]}, set(grammar.TABLES))
        self.assertEqual(sum(r["size"] for r in record["verified_tables"]), 4247)
        for row in record["verified_tables"]:
            sym, data = grammar.original_symbol_bytes(raw, info, row["symbol"])
            self.assertEqual(int(row["address"], 16), sym["address"])
            self.assertEqual(len(data), row["size"])
            self.assertEqual(hashlib.sha256(data).hexdigest(), row["sha256"])

    def test_rejects_incorrect_generated_table(self):
        raw, info = grammar.decomp.load()
        with self.assertRaisesRegex(ValueError, "generated parser table differs"):
            grammar.verify("signed char yytranslate[] = { 0 };", raw, info)


if __name__ == "__main__":
    unittest.main()
