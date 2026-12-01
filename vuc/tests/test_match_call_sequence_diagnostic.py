import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "vuc/scripts"))
import match_call_sequence_diagnostic as diagnostic


class CallSequenceDiagnosticTests(unittest.TestCase):
    def test_ordered_calls_and_signed_displacements(self):
        code = bytes.fromhex("b8e8000000e80500000090e8f0ffffff")
        text = ("  1000:\tb8 e8 00 00 00\tmov eax,0xe8\n"
                "  1005:\te8 05 00 00 00\tcall 0x100f\n"
                "  100a:\t90\tnop\n"
                "  100b:\te8 f0 ff ff ff\tcall 0x1000\n")
        self.assertEqual(diagnostic.direct_calls(code, 0x1000, text),
                         [(5, 0x100f), (11, 0x1000)])
        with self.assertRaisesRegex(ValueError, "incomplete"):
            diagnostic.direct_calls(code, 0x1000, text.rsplit("  100b:", 1)[0])
        with self.assertRaisesRegex(ValueError, "disassembly mismatch"):
            diagnostic.direct_calls(code, 0x1000, text.replace("100a:", "100b:"))
        with self.assertRaisesRegex(ValueError, "disassembly mismatch"):
            diagnostic.direct_calls(code, 0x1000, text.replace("05 00 00 00", "06 00 00 00"))
        with self.assertRaisesRegex(ValueError, "invalid direct-call"):
            diagnostic.direct_calls(code, 0x1000, text.replace("call 0x100f", "jmp 0x100f"))

    def test_retained_contracts_are_not_selected_for_strict_credit(self):
        config = ROOT / "vuc/config"
        selected = json.loads((config / "gas_configured_partial_candidates.json").read_text())
        floors = json.loads((config / "gas_configured_partial_checkpoints.json").read_text())
        for suffix, extent, overlap in (("independent_call_sequence", 7990, 699),
                                        ("independent_emission_layout", 7986, 1527),
                                        ("checked_constant_receiver", 7976, 389),
                                        ("named_memory_lsda", 7974, 616)):
            path = config / ("assemble_expr_general_" + suffix + "_diagnostic_dec01.json")
            record = json.loads(path.read_text())
            contract = record["call_sequence_diagnostic"]
            self.assertEqual(record["size"], 7990)
            self.assertEqual(contract["candidate_extent"], extent)
            self.assertEqual(contract["equal_offset_bytes"], overlap)
            self.assertEqual(contract["frame"], 588)
            self.assertEqual(contract["direct_calls"], 252)
            self.assertNotIn(str(path.relative_to(ROOT)), selected)
            self.assertNotIn(str(path.relative_to(ROOT)), floors)


if __name__ == "__main__":
    unittest.main()
