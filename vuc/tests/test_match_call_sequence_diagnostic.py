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

    def test_negation_spill_contract_requires_complete_original_instructions(self):
        relocations = {"_Znwj": "0x2000", "_ZN12MLGameStringC1EPKcb": "0x3000",
                       "_ZN12MLGameStringC1ERKS_": "0x4000"}
        destinations = [0x2000, 0x2000, 0x3000, 0x2000, 0x2000, 0x4000, 0x2000]
        intervals = [["89c3"], ["895808", "89853cfeffff"], [], ["898538feffff"], [],
                     ["8b9538feffff", "89560c", "c7042414000000"], []]

        def build(prefix=0, changed=None):
            code = bytearray(b"\x90" * prefix)
            calls, instructions = [], [(i, b"\x90", "nop") for i in range(prefix)]
            for i, destination in enumerate(destinations):
                offset = len(code)
                call = b"\xe8" + (destination - 0x1000 - offset - 5).to_bytes(4, "little", signed=True)
                calls.append((offset, destination))
                instructions.append((offset, call, "call"))
                code.extend(call)
                for j, encoding in enumerate(intervals[i]):
                    if changed and changed[:2] == (i, j):
                        encoding = changed[2]
                    insn = bytes.fromhex(encoding)
                    instructions.append((len(code), insn, "mov"))
                    code.extend(insn)
            return bytes(code), calls, instructions

        a, ac, ai = build()
        b, bc, bi = build(prefix=3)
        result = diagnostic.verify_negation_spills(a, b, ac, bc, ai, bi, relocations)
        self.assertEqual(result["second_int_slot"], -0x1c8)
        self.assertEqual(result["post_copy_size"], 16)
        self.assertEqual(result["candidate_call_offsets"], [o + 3 for o, _ in ac])
        for changed in ((0, 0, "89c6"), (1, 0, "895008"), (1, 1, "898538feffff"),
                        (3, 0, "898534feffff"), (5, 0, "8b8d38feffff")):
            with self.subTest(changed=changed):
                b, bc, bi = build(changed=changed)
                with self.assertRaisesRegex(ValueError, "integer negation .* changed"):
                    diagnostic.verify_negation_spills(a, b, ac, bc, ai, bi, relocations)
        with self.assertRaisesRegex(ValueError, "not unique"):
            diagnostic.verify_negation_spills(a, a, ac, ac + ac, ai, ai, relocations)

    def test_recursive_continuation_verifies_both_predecessors_and_argument_flow(self):
        def build(alternative=False, corrupt=None):
            code = bytearray()
            instructions = []
            def emit(encoded):
                b = bytes.fromhex(encoded)
                instructions.append((len(code), b, "fixture"))
                code.extend(b)
            def branch(opcode, dest):
                emit(opcode + (dest - len(code) - len(bytes.fromhex(opcode)) - 4)
                     .to_bytes(4, "little", signed=True).hex())
            emit("83f801")
            branch("0f84", 9)
            for x in ("8b4514", "8944240c", "8b470c", "89442408"):
                emit(x)
            setup = (("8b7d08", "8b450c", "893c24", "89442404") if alternative
                     else ("8b4d0c", "8b7d08", "894c2404", "893c24"))
            for x in setup:
                emit(x)
            branch("e8", 0)
            alloc = len(code)
            branch("e8", 0x1000)
            for x in ("89700c", "8b9d3cfeffff", "8b4f0c", "c7400405000000",
                      "8b7d14", "c70008300000", "895808", "894810", "897c240c"):
                emit(x)
            branch("e9", 19)
            if corrupt:
                index, replacement = corrupt
                offset, old, mnemonic = instructions[index]
                new = bytes.fromhex(replacement)
                self.assertEqual(len(old), len(new))
                instructions[index] = (offset, new, mnemonic)
                code[offset:offset+len(new)] = new
            return bytes(code), instructions, [alloc]

        original, oi, oc = build()
        def verify(alternative=False, corrupt=None):
            b, bi, bc = build(alternative, corrupt)
            return diagnostic.verify_recursive_continuation(
                original, b, oi, bi, {"original_call_offsets": oc,
                                      "candidate_call_offsets": bc},
                0, {"_ZTVN2IR10BinOp_DataE": "0x3000"})

        self.assertTrue(verify()["shared_setup_exact"])
        changed = verify(True)
        self.assertFalse(changed["shared_setup_exact"])
        self.assertEqual(changed["shared_setup_equal_bytes"], 8)
        self.assertEqual(changed["candidate"]["shared_setup_size"], 17)
        self.assertEqual(changed["candidate"]["negation_tail_size"], 43)
        for mutation in ((1, "0f8401000000"),   # wrong unary-plus entry
                         (3, "8954240c"),       # wrong outgoing list register
                         (4, "8b460c"),         # wrong unary-plus receiver
                         (5, "8944240c"),       # overwrite list, not expression
                         (8, "89442404"),       # target not from its frame slot
                         (10, "e800000000"),    # wrong recursive destination
                         (14, "8b4e0c"),       # wrong negation rhs receiver
                         (20, "8974240c"),      # wrong negation list store
                         (21, "e900000000")):   # wrong negation jump target
            with self.subTest(mutation=mutation):
                with self.assertRaisesRegex(ValueError, "recursive continuation"):
                    verify(corrupt=mutation)

    def test_retained_contracts_are_not_selected_for_strict_credit(self):
        config = ROOT / "vuc/config"
        selected = json.loads((config / "gas_configured_partial_candidates.json").read_text())
        floors = json.loads((config / "gas_configured_partial_checkpoints.json").read_text())
        for suffix, extent, overlap in (("independent_call_sequence", 7990, 699),
                                        ("independent_emission_layout", 7986, 1527),
                                        ("checked_constant_receiver", 7976, 389),
                                        ("named_memory_lsda", 7974, 616),
                                        ("negation_spill_owner", 7984, 412),
                                        ("negation_spill_extent", 7990, 988),
                                        ("shared_recursive_extent", 7990, 1043),
                                        ("shared_recursive_likely", 7990, 1079),
                                        ("shared_recursive_near", 8014, 1889)):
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
