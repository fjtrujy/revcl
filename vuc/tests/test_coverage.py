"""Every original VUC function must have an explicit reconstruction status."""
import importlib.util
import json
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location("vuc_coverage", ROOT / "vuc/scripts/coverage.py")
coverage = importlib.util.module_from_spec(spec)
spec.loader.exec_module(coverage)


class CoverageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        _, info = coverage.decomp.load()
        cls.info = info
        cls.exact, cls.exploratory = coverage.combined_manifests()
        cls.rows = coverage.classify(info, cls.exact, cls.exploratory)

    def test_every_original_function_is_accounted_for(self):
        self.assertEqual(len(self.rows), 298)
        self.assertEqual(sum(r[2] == "EXACT" for r in self.rows), 282)
        self.assertEqual(sum(r[2] == "EXPERIMENTAL" for r in self.rows), 10)
        self.assertEqual(sum(r[2] == "UNRESOLVED" for r in self.rows), 0)

    def test_zero_size_runtime_symbols_have_independent_verified_extents(self):
        runtime = [r for r in self.rows if r[2] == "RUNTIME_EXACT"]
        self.assertEqual(len(runtime), 6)
        self.assertEqual(sum(r[1] for r in runtime), 234)
        self.assertEqual({r[0] for r in runtime},
                         {f["address"] for f in self.info["functions"] if f["size"] == 0})
        self.assertTrue(all(r[1] > 0 for r in runtime))

    def test_documented_status_matches_current_inventory(self):
        report = (ROOT / "vuc/docs/FUNCTION_BYTE_MATCH_STATUS.md").read_text()
        readme = (ROOT / "vuc/README.md").read_text()
        exact = [r for r in self.rows if r[2] == "EXACT"]
        experimental = [r for r in self.rows if r[2] == "EXPERIMENTAL"]
        unresolved = [r for r in self.rows if r[2] == "UNRESOLVED"]
        floors = {}
        for filename in ("partial_byte_checkpoints.json",
                         "gas_configured_partial_checkpoints.json"):
            floors.update(json.loads((coverage.CONFIG / filename).read_text()))
        verified = [floors[r[3]] for r in experimental if r[3] in floors]
        exact_bytes = sum(r[1] for r in exact)
        matched = sum(r["exact_bytes_floor"] for r in verified)
        partial_size = sum(r["original_size"] for r in verified)
        self.assertIn(f"**{len(exact)}** exact functions", report)
        self.assertIn(f"**{exact_bytes:,}** verified exact instruction bytes", report)
        self.assertIn(f"**{len(experimental)}** selected experimental functions", report)
        self.assertIn(f"**{matched:,}/{partial_size:,}** bytes", report)
        self.assertIn(f"**{len(unresolved)}** unresolved symbols", report)
        self.assertIn(f"**{len(exact)} ({len(exact) / len(self.rows):.2%})**", readme)
        self.assertIn(f"**{exact_bytes:,}**", readme)
        self.assertIn(f"| Authenticated partial | {len(verified)} | {matched:,} / {partial_size:,} |", readme)
        self.assertIn(f"| Unresolved | {len(unresolved)} |", readme)
        for address, size, state, manifest, _, _ in self.rows:
            prefix = f"| {address:#010x} | "
            lines = [line for line in report.splitlines() if line.startswith(prefix)]
            self.assertEqual(len(lines), 1, prefix)
            if state in ("EXACT", "RUNTIME_EXACT"):
                self.assertTrue(lines[0].endswith(f"| {size}/{size} |"), prefix)
            elif state == "EXPERIMENTAL" and manifest in floors:
                score = floors[manifest]["exact_bytes_floor"]
                self.assertTrue(lines[0].endswith(f"| {score}/{size} | {size - score} |"), prefix)
            elif state == "EXPERIMENTAL":
                record = coverage.region_checkpoint(manifest)
                self.assertTrue(lines[0].endswith(
                    f"| {record['candidate_extent']} | {record['matched_instruction_bytes']}/{size} |"), prefix)

    def test_size_independent_region_experiments(self):
        regions = [coverage.region_checkpoint(p) for p in coverage.region_manifests()]
        self.assertEqual(len(regions), 5)
        self.assertEqual(sum(r["matched_instruction_bytes"] for r in regions), 8875)
        self.assertEqual(sum(r["original_extent"] for r in regions), 55568)
        self.assertTrue(any(r["candidate_extent"] < r["original_extent"] for r in regions))
        larger = coverage.region_checkpoint("vuc/config/experimental_expression_checker_type_result_reference_regions.json")
        self.assertGreater(larger["candidate_extent"], larger["original_extent"])
        self.assertTrue(any(r["excluded_dispatch_relocations"] for r in regions))
        self.assertTrue(set(coverage.region_manifests()).isdisjoint(self.exact))

    def test_region_record_rejects_bad_evidence(self):
        import tempfile
        original = json.loads((ROOT / coverage.region_manifests()[0]).read_text())
        for field, value in (("matched_instruction_bytes", -1),
                             ("source_sha256", "0" * 64),
                             ("candidate_extent", 0),
                             ("regions", [[0, 1000000]]),
                             ("scope", "exact")):
            with self.subTest(field=field), tempfile.TemporaryDirectory() as td:
                record = json.loads(json.dumps(original))
                record["verification"][field] = value
                path = Path(td) / "bad.json"
                path.write_text(json.dumps(record))
                with self.assertRaises(ValueError):
                    coverage.region_checkpoint(str(path))

    def test_ir_operator_dispatch_is_exact(self):
        op = next(r for r in self.rows if r[0] == 0x0806e310)
        self.assertEqual(op[1], 663)
        self.assertEqual(op[2], "EXACT")
        self.assertEqual(op[4], "vuc/src/TranslateOperatorDispatch.cpp")

    def test_original_glibc_init_and_fini_are_both_exact(self):
        for name, address in (("__libc_csu_init", 0x08071f70),
                              ("__libc_csu_fini", 0x08071fd0)):
            with self.subTest(symbol=name):
                row = next(r for r in self.rows if r[0] == address)
                self.assertEqual(row[2], "EXACT")
                self.assertEqual(row[5], name)
                self.assertEqual(row[4], "vuc/src/LibcCsu.c")
        self.assertEqual(coverage.OUTPUT.read_text(), coverage.table(self.rows))

    def test_complete_mlgamestring_member_cluster_is_exact(self):
        # The Itanium C++ mangled class-name prefix excludes MLGameStringData,
        # MLGameStringTable, MLTempString and hash-table template functions.
        methods = [r for r in self.rows if r[5].startswith(("_ZN12MLGameString", "_ZNK12MLGameString"))]
        self.assertEqual(len(methods), 9)
        self.assertTrue(all(r[2] == "EXACT" for r in methods))

    def test_prologue_is_now_byte_exact(self):
        prologue = next(r for r in self.rows if r[0] == 0x08049b40)
        self.assertEqual(prologue[2], "EXACT")
        self.assertEqual(prologue[1], 30)
        self.assertEqual(prologue[4], "vuc/src/AsmOutputPrologueExactOwner.cpp")

    def test_duplicate_exact_manifest_is_rejected(self):
        with self.assertRaisesRegex(ValueError, "duplicate"):
            coverage.classify(self.info, self.exact + self.exact[:1], self.exploratory)

    def test_invalid_manifest_is_rejected(self):
        with self.assertRaises((ValueError, OSError)):
            coverage.classify(self.info, ["vuc/config/does-not-exist.json"], [])


if __name__ == "__main__":
    unittest.main()
