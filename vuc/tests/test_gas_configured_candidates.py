"""Additional exact and partial identities retain separate compiler provenance."""
import json
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[2]
CONFIG = ROOT / "vuc/config"


def entries(name):
    paths = json.loads((CONFIG / name).read_text())
    records = [json.loads((ROOT / path).read_text()) for path in paths]
    keys = {(r["function"], int(r["address"], 0), r["size"]) for r in records}
    if len(keys) != len(records):
        raise ValueError("duplicate function identity")
    return keys, records


class GasConfiguredCandidatesTests(unittest.TestCase):
    def test_exact_suites_are_disjoint(self):
        old, _ = entries("exact_candidates.json")
        new, records = entries("gas_configured_exact_candidates.json")
        self.assertFalse(old & new)
        self.assertEqual(len(new), 61)
        self.assertEqual(sum(r["size"] for r in records), 64745)
        self.assertEqual({r["address"] for r in records},
                         {"0x0806a330", "0x0806a840", "0x0805b040", "0x0806bdd0",
                          "0x0806e0a0", "0x0806e190", "0x0806e5b0", "0x080511e0", "0x0805b770", "0x08050460", "0x0806e9b0", "0x0806ec50", "0x0806f6f0", "0x0804ec50", "0x080507c0", "0x0805a3f0", "0x0806f340", "0x0805c4f0", "0x0806ae20", "0x0806ada0", "0x08054550", "0x0805c7f0", "0x0805b7e0", "0x0805c0a0", "0x08051980", "0x0804aad0", "0x0804fa50", "0x0804e980", "0x0806f8b0", "0x08050f00", "0x080611c0", "0x0806a9b0", "0x0804ffb0", "0x08050120", "0x08051b30", "0x0805abc0", "0x0806e7d0", "0x08069be0", "0x08060810", "0x0804ac00", "0x08049e70", "0x0806fa80", "0x0804ee10", "0x0806af20", "0x0806dd90", "0x0806bf00", "0x0806ab10", "0x0804bf80", "0x0804ca30", "0x0804cd30", "0x0804f690", "0x0804bbf0", "0x0806c8d0", "0x08062470", "0x08050d30", "0x080502c0", "0x08051cd0", "0x08054720", "0x08061a20", "0x08070340", "0x08054da0"})
        for r in records:
            self.assertTrue(r["source"].startswith("vuc/src/"))
            self.assertTrue((ROOT / r["source"]).is_file())

    def test_assignment_exact_preserves_operand_contract_and_structure(self):
        _, records = entries("gas_configured_exact_candidates.json")
        record = next(r for r in records if r["address"] == "0x08054da0")
        self.assertEqual(record["size"], 5110)
        self.assertEqual(record["flags"], ["-O2", "-frename-registers"])
        self.assertEqual(sum(r["size"] for rows in record["relocation_literals"].values()
                             for r in rows), 885)
        self.assertEqual(record["protected_structure"], json.loads((CONFIG /
            "assemble_assign_operand_pattern_partial_dec01.json").read_text())["protected_structure"])
        source = (ROOT / record["source"]).read_text()
        self.assertIn("static void AssembleAssign(", source)
        self.assertIn("MatchInteger(", source)
        self.assertIn("const unsigned &", source)
        self.assertNotIn("vuc/config/assemble_assign_operand_pattern_partial_dec01.json",
                         json.loads((CONFIG / "gas_configured_partial_candidates.json").read_text()))

    def test_parameter_checker_exact_recipe_keeps_type_return_owner(self):
        _, records = entries("gas_configured_exact_candidates.json")
        record = next(r for r in records if r["address"] == "0x08061a20")
        self.assertEqual(record["size"], 2510)
        self.assertEqual(record["flags"], ["-O2", "-frename-registers"])
        self.assertEqual(sum(r["size"] for rows in record["relocation_literals"].values()
                             for r in rows), 144)
        source = (ROOT / record["source"]).read_text()
        self.assertIn("return actual;", source)
        self.assertIn("CheckEqual(Check(args[i]),params[i]);", source)
        self.assertNotIn("vuc/config/check_actual_param_list_packed_copy_partial_nov29.json",
                         json.loads((CONFIG / "gas_configured_partial_candidates.json").read_text()))

    def test_statement_assembler_exact_recipe_keeps_fragment_context(self):
        _, records = entries("gas_configured_exact_candidates.json")
        record = next(r for r in records if r["address"] == "0x08054720")
        self.assertEqual(record["size"], 1654)
        self.assertEqual(record["flags"], ["-O2", "-frename-registers"])
        self.assertEqual(sum(r["size"] for rows in record["relocation_literals"].values()
                             for r in rows), 173)
        source = (ROOT / record["source"]).read_text()
        self.assertLess(source.index("void Assemble(IR::Fragment_Data *fragment,"),
                        source.index("void Assemble(IR::Stmt_Data *stmt,"))
        self.assertNotIn("vuc/config/assemble_stmt_fragment_context_partial_nov30.json",
                         json.loads((CONFIG / "gas_configured_partial_candidates.json").read_text()))

    def test_assemble_expr_reg_exact_recipe_keeps_real_predecessor(self):
        _, records = entries("gas_configured_exact_candidates.json")
        record = next(r for r in records if r["address"] == "0x08051cd0")
        self.assertEqual(record["size"], 1315)
        self.assertEqual(record["flags"], ["-O2", "-frename-registers"])
        self.assertEqual(sum(r["size"] for rows in record["relocation_literals"].values()
                             for r in rows), 500)
        source = (ROOT / record["source"]).read_text()
        self.assertLess(source.index("IR::Register Assemble(const IR::Register &target,"),
                        source.index("IR::Register AssembleExprReg(const IR::Register &target,"))
        self.assertNotIn("vuc/config/assemble_expr_reg_shared_unit_partial_nov30.json",
                         json.loads((CONFIG / "gas_configured_partial_candidates.json").read_text()))

    def test_fold_exact_recipe_retains_real_conversion_context(self):
        _, records = entries("gas_configured_exact_candidates.json")
        record = next(r for r in records if r["function"] == "_Z17Canonize_FoldExprPN2IR9Expr_DataE")
        self.assertEqual(record["address"], "0x080502c0")
        self.assertEqual(record["size"], 410)
        self.assertEqual(record["flags"], ["-O2", "-frename-registers", "-finline-functions", "-falign-jumps=1"])
        self.assertEqual(record["relocation_literals"][".rodata.str1.32"],
                         [{"offset": 0, "size": 31, "address": "0x08072460"}])
        source = (ROOT / record["source"]).read_text()
        for name in ("float", "int", "unsigned"):
            self.assertIn("ConvVal(const MLGameString &string, " + name + " &value)", source)

    def test_inline_asm_exact_recipe_authenticates_both_scanner_buffers(self):
        _, records = entries("gas_configured_exact_candidates.json")
        record = next(r for r in records if r["function"] == "_Z13BindInlineAsmP10ASTAsmStmtR11SymbolTable")
        self.assertEqual(record["address"], "0x08050d30")
        self.assertEqual(record["size"], 450)
        self.assertEqual(record["flags"], ["-O2", "-frename-registers", "-fno-zero-initialized-in-bss"])
        tables = [json.loads((ROOT / p).read_text()) for p in record["referenced_data_manifests"]]
        self.assertEqual({(d["symbol"], d["address"]) for d in tables},
                         {("line", "0x08077040"), ("word", "0x08077440")})
        for data in tables:
            self.assertEqual(data["source"], record["source"])
            self.assertEqual(data["flags"], record["flags"])
            self.assertEqual(data["section"], ".data")
            self.assertEqual(data["size"], 1024)
            self.assertEqual(data["relocations"], {})

    def test_statement_checker_exact_recipe_authenticates_shared_data(self):
        _, records = entries("gas_configured_exact_candidates.json")
        record = next(r for r in records if r["function"] == "_Z5CheckP7ASTStmt")
        self.assertEqual(record["address"], "0x08062470")
        self.assertEqual(record["size"], 6119)
        self.assertEqual(record["flags"], ["-O2", "-frename-registers"])
        self.assertEqual(record["relocation_jump_tables"][".rodata"]["entries"], 10)
        table, = record["referenced_data_manifests"]
        data = json.loads((ROOT / table).read_text())
        self.assertEqual(data["source"], record["source"])
        self.assertEqual(data["flags"], record["flags"])
        self.assertEqual(data["size"], 28)
        self.assertEqual(len(data["relocations"]), 7)

    def test_archived_exact_suite_preserves_compatibility_checkpoint(self):
        old, _ = entries("exact_candidates.json")
        new, _ = entries("gas_configured_exact_candidates.json")
        archival, records = entries("archived_exact_candidates.json")
        partials, _ = entries("gas_configured_partial_candidates.json")
        self.assertFalse(archival & (old | new))
        self.assertEqual(len(archival), 10)
        self.assertEqual(records[0]["address"], "0x08049c70")
        self.assertEqual(records[0]["size"], 382)
        self.assertEqual(records[1]["address"], "0x0806fb30")
        self.assertEqual(records[1]["size"], 2059)
        self.assertIn("-finline-functions", records[1]["flags"])
        self.assertTrue((ROOT / records[1]["source"]).is_file())
        self.assertIn("-finline-functions", records[0]["flags"])
        self.assertEqual(records[2]["address"], "0x0805a610")
        self.assertEqual(records[2]["size"], 1206)
        self.assertIn("-finline-functions", records[2]["flags"])
        self.assertTrue((ROOT / records[2]["source"]).is_file())
        self.assertEqual(records[3]["address"], "0x0806a550")
        self.assertEqual(records[3]["size"], 746)
        self.assertIn("-finline-functions", records[3]["flags"])
        self.assertTrue((ROOT / records[3]["source"]).is_file())
        self.assertEqual(records[4]["address"], "0x0804f420")
        self.assertEqual(records[4]["size"], 166)
        self.assertIn("-finline-functions", records[4]["flags"])
        self.assertTrue((ROOT / records[4]["source"]).is_file())
        self.assertEqual(records[5]["address"], "0x0806d2c0")
        self.assertEqual(records[5]["size"], 2659)
        self.assertIn("-finline-functions", records[5]["flags"])
        self.assertTrue((ROOT / records[5]["source"]).is_file())
        self.assertEqual(records[6]["address"], "0x0806ce20")
        self.assertEqual(records[6]["size"], 1170)
        self.assertEqual(records[6]["source"], records[5]["source"])
        self.assertIn("-finline-functions", records[6]["flags"])
        self.assertEqual(records[7]["address"], "0x0804f2a0")
        self.assertEqual(records[7]["size"], 369)
        self.assertIn("-finline-functions", records[7]["flags"])
        self.assertTrue((ROOT / records[7]["source"]).is_file())
        table, = records[7]["referenced_data_manifests"]
        data = json.loads((ROOT / table).read_text())
        self.assertEqual(data["source"], records[7]["source"])
        self.assertEqual(data["flags"], records[7]["flags"])
        self.assertEqual(data["size"], 28)
        self.assertEqual(len(data["relocations"]), 7)
        self.assertEqual(records[8]["address"], "0x080541b0")
        self.assertEqual(records[8]["size"], 919)
        self.assertIn("-finline-functions", records[8]["flags"])
        self.assertTrue((ROOT / records[8]["source"]).is_file())
        self.assertEqual(records[9]["address"], "0x0805b3e0")
        self.assertEqual(records[9]["size"], 777)
        self.assertIn("-finline-functions", records[9]["flags"])
        self.assertEqual(len(records[9]["referenced_data_manifests"]), 3)
        unit = json.loads((CONFIG / "units/ParseArguments.json").read_text())
        self.assertEqual(unit["source"], records[9]["source"])
        self.assertEqual(unit["plain_text_base"], "0x0805b390")
        self.assertEqual(sum(m["minimum_exact_bytes"] for m in unit["members"]), 890)
        legacy = json.loads((CONFIG / "partial_byte_checkpoints.json").read_text())
        legacy_keys = {(r["function"], int(r["address"], 0), r["original_size"])
                       for r in legacy.values()}
        self.assertTrue(archival <= partials | legacy_keys)
        self.assertTrue((ROOT / records[0]["source"]).is_file())

    def test_symboltable_unit_has_complete_code_section_order(self):
        unit = json.loads((CONFIG / "units/SymbolTable.json").read_text())
        members = [json.loads((ROOT / m["manifest"]).read_text())
                   for m in unit["members"]]
        self.assertEqual(len(members), 10)
        self.assertEqual(sum(m["size"] for m in members), 1589)
        groups = unit["code_sections"]
        self.assertEqual(len(groups), 4)
        self.assertEqual(groups[0]["name"], ".text")
        self.assertEqual([g["base"] for g in groups],
                         ["0x0806a2e0", "0x0806a550", "0x0806a840", "0x0806a8e0"])
        self.assertEqual([a for g in groups for a in g["members"]],
                         [m["address"] for m in members])

    def test_asmoutput_unit_covers_contiguous_text_extent(self):
        unit = json.loads((CONFIG / "units/AsmOutput.json").read_text())
        members = [(json.loads((ROOT / m["manifest"]).read_text()),
                    m["minimum_exact_bytes"]) for m in unit["members"]]
        self.assertEqual(len(members), 10)
        self.assertTrue(all(c["size"] == floor for c, floor in members))
        self.assertEqual(sum(floor for _, floor in members), 3064)
        start = int(unit["plain_text_base"], 0)
        self.assertEqual(min(int(c["address"], 0) for c, _ in members), start)
        self.assertEqual(max(int(c["address"], 0) + c["size"] for c, _ in members) - start, 3119)

    def test_export_symbols_exact_restores_unit_context_and_data(self):
        _, records = entries("gas_configured_exact_candidates.json")
        record = next(r for r in records if r["address"] == "0x08070340")
        self.assertEqual(record["size"], 4583)
        self.assertEqual(record["flags"], ["-O2", "-frename-registers"])
        source = (ROOT / record["source"]).read_text()
        self.assertIn("{ ScopedNode scope(f);", source)
        self.assertIn("return WriteInt(", source)
        self.assertIn("__attribute__((always_inline)) const char *ChannelSuffix", source)
        table, = record["referenced_data_manifests"]
        data = json.loads((ROOT / table).read_text())
        self.assertEqual(data["source"], record["source"])
        self.assertEqual(data["flags"], record["flags"])
        self.assertEqual(data["size"], 28)
        self.assertEqual(len(data["relocations"]), 7)
        self.assertLess(source.index("int ParseFile()"), source.index("void ExportSymbols(ASTModule *module)"))
        self.assertIn("capacity=expanded;\n        length=previous;", source)
        partials = json.loads((CONFIG / "gas_configured_partial_candidates.json").read_text())
        self.assertNotIn("vuc/config/export_symbols_scope_cleanup_partial_nov30.json", partials)

    def test_general_assembler_diagnostic_does_not_receive_partial_credit(self):
        selected = json.loads((CONFIG / "gas_configured_partial_candidates.json").read_text())
        floors = json.loads((CONFIG / "gas_configured_partial_checkpoints.json").read_text())
        manifest = "vuc/config/assemble_expr_general_ir2asm_unit_partial_dec02.json"
        self.assertIn(manifest, selected)
        for suffix in ("memory_ownership", "grouped_ownership", "negation_extent", "shared_recursive", "independent_memory", "independent_call_sequence", "independent_emission_layout", "checked_constant_receiver", "named_memory_lsda", "negation_spill_owner", "negation_spill_extent", "shared_recursive_extent", "shared_recursive_likely", "shared_recursive_near", "shared_float_emission", "shared_float_unit_near", "shared_float_unit_extent", "shared_float_mask_lifetime", "shared_float_placed", "shared_float_register_owner", "shared_float_register_suffix", "shared_float_register_return", "shared_float_uniform_displacement", "shared_float_original_placement", "shared_float_exact_exception", "shared_float_exact_return", "shared_float_default_flags", "shared_float_canonical_flags", "shared_float_scalar_first_bit", "shared_float_checked_register"):
            diagnostic = f"vuc/config/assemble_expr_general_{suffix}_diagnostic_dec01.json"
            self.assertNotIn(diagnostic, selected)
            self.assertNotIn(diagnostic, floors)
        self.assertNotIn("vuc/config/assemble_expr_general_ir2asm_unit_diagnostic_dec02.json", selected)
        self.assertNotIn("vuc/config/assemble_expr_general_ir2asm_unit_diagnostic_dec02.json", floors)
        self.assertEqual(floors[manifest]["exact_bytes_floor"], 3851)
        self.assertEqual(floors[manifest]["relocations"], 440)
        self.assertEqual(floors[manifest]["verified_literal_bytes"], 885)

    def test_separate_partial_suite_does_not_overlap_any_exact(self):
        old, _ = entries("exact_candidates.json")
        new, _ = entries("gas_configured_exact_candidates.json")
        partials, records = entries("gas_configured_partial_candidates.json")
        self.assertFalse(partials & (old | new))
        for r in records:
            self.assertTrue(r["source"].startswith("vuc/probes/"))
            self.assertTrue((ROOT / r["source"]).is_file())
