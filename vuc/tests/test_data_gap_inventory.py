"""Deterministic, conservative original-ELF named-data gap inventory."""
import importlib.util
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location(
    "vuc_data_gaps", ROOT/"vuc/scripts/data_gap_inventory.py")
module = importlib.util.module_from_spec(spec)
spec.loader.exec_module(module)


class DataGapInventoryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.report = module.inventory()

    def test_only_explicitly_accepted_data_objects_count_as_exact(self):
        self.assertEqual(self.report["named_data_symbols"], 334)
        self.assertEqual(self.report["exact_data_symbols"], 248)
        self.assertEqual(self.report["unresolved_data_symbols"], 86)
        self.assertIsNone(self.report["whole_binary_score"])

    def test_section_counts_are_not_a_whole_binary_data_coverage_claim(self):
        self.assertEqual(self.report["unresolved_by_section"],
                         {".bss": 66, ".rodata": 20})
        self.assertEqual(sum(self.report["unresolved_by_section"].values()), 86)

    def test_type_name_tables_from_exact_owners_are_accepted(self):
        outstanding = {
            (r["symbol"], r["address"]): r
            for r in self.report["unresolved"]
        }
        self.assertNotIn(("_ZZrsRSiR4TypeE2tn", "0x0807700c"), outstanding)
        self.assertNotIn(("_ZZlsRSo4TypeE2tn", "0x08077b60"), outstanding)
        self.assertTrue(all(r["status"] == "UNRESOLVED"
                            for r in self.report["unresolved"]))

    def test_probe_configs_cannot_silently_enter_the_exact_manifest(self):
        import json
        exact = set(json.loads(
            (ROOT/"vuc/config/exact_data_candidates.json").read_text()))
        for name in ("input", "output"):
            probe = "vuc/config/type_stream_%s_names_oct12_probe.json" % name
            self.assertNotIn(probe, exact)
            record = json.loads((ROOT/probe).read_text())
            self.assertTrue(record["source"].startswith("vuc/probes/"))


if __name__ == "__main__":
    unittest.main()
