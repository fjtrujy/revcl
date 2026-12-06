import json
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "vuc/scripts"))
import match_call_sequence_diagnostic as diagnostic


class CallSequenceDiagnosticTests(unittest.TestCase):
    def test_memory_temporary_argument_ownership(self):
        # Actual indexed setup shape: the mask survives both calls in EBX.
        # The three LEAs alone would not prove that the correct values reach
        # the outgoing argument slots.
        encoded = (
            "8d75a8", "bfff260708", "897c2404", "8d7dc8", "893424",
            "e800000000", "83ec04", "8d55c8", "89742404", "891424",
            "e800000000", "895c2410", "8b4514", "8d5598",
            "c745cc00000000", "8b9df0fdffff", "8944240c", "8b0b",
            "891424", "897c2404", "894c2408", "e800000000",
        )

        def verify(mutation=None):
            instructions, calls = [], []
            offset = 0x4e3
            for i, encoding in enumerate(encoded):
                if mutation and i == mutation[0]:
                    encoding = mutation[1]
                insn = bytes.fromhex(encoding)
                mnemonic = "call" if i in (5, 10, 21) else "fixture"
                if mnemonic == "call":
                    calls.append(offset)
                instructions.append((offset, insn, mnemonic))
                offset += len(insn)
            return diagnostic.audit_memory_arguments(instructions, calls, indexed=True)

        result = verify()
        self.assertEqual(result["call_offsets"], [0x4f5, 0x507, 0x534])
        self.assertEqual(result["name_slot"], -0x58)
        self.assertEqual(result["target_slot"], -0x38)
        self.assertEqual(result["result_slot"], -0x68)
        self.assertEqual(result["name_literal"], "0x80726ff")
        for mutation in (
                (0, "8d75ac"),         # wrong generated-name storage
                (8, "897c2404"),       # copy reads target, not generated name
                (9, "893424"),         # copy overwrites generated name
                (11, "89442410"),      # clobbered mask
                (13, "8d5594"),        # wrong result storage
                (14, "c745cc01000000"), # wrong target channels
                (15, "8b9decfdffff"),  # wrong field-reference owner
                (19, "89542404")):    # recursive target points to result
            with self.subTest(mutation=mutation):
                with self.assertRaisesRegex(ValueError, "memory setup"):
                    verify(mutation)

    def test_checked_scalar_memory_independent_guards_and_lifetimes(self):
        # The two rejecting branches reach the same earlier instruction.
        # All five calls consume actual argument values, not just slot LEAs.
        encoded = (
            "90", "8b4f0c", "83790401", "898d1cfeffff", "reject",
            "8b4108", "83780404", "898518feffff", "reject",
            "8d55a8", "b8ff260708", "8d7dc8", "891424", "be0f000000",
            "89442404", "call", "83ec04", "8d4da8", "894c2404", "893c24",
            "call", "89742410", "8b5d14", "8d7598", "c745cc00000000",
            "8b851cfeffff", "895c240c", "8b480c", "897c2404", "8d7d98",
            "894c2408", "893c24", "call", "83ec04", "893424", "call",
            "898514feffff", "8b550c", "891424", "call", "898510feffff",
            "8b8d18feffff", "8b7908",
        )

        def verify(mutation=None):
            instructions, calls = [], []
            off = 0
            for i, value in enumerate(encoded):
                if mutation and i == mutation[0]:
                    value = mutation[1]
                if value == "reject":
                    b = b"\x0f\x85" + (-off-6).to_bytes(4, "little", signed=True)
                    mnemonic = "jne"
                elif value == "call":
                    b = b"\xe8\x00\x00\x00\x00"
                    mnemonic = "call"
                    calls.append(off)
                else:
                    b = bytes.fromhex(value)
                    mnemonic = "fixture"
                instructions.append((off, b, mnemonic))
                off += len(b)
            return diagnostic.audit_checked_scalar_memory(instructions, calls)

        result = verify()
        self.assertEqual(result["node_spill"], -484)
        self.assertEqual(result["type_spill"], -488)
        self.assertEqual(result["reject_target"], 0)
        self.assertEqual(result["result_text_spill"], -492)
        self.assertEqual(result["target_text_spill"], -496)
        self.assertLess(result["calls"][1], result["address_read"])
        self.assertLess(result["address_read"], result["calls"][2])
        self.assertLess(result["calls"][4], result["width_read"])
        for mutation in (
                (2, "83790402"),        # wrong receiver kind
                (3, "898d18feffff"),    # wrong checked node slot
                (4, "0f8500000000"),   # rejecting branch falls through
                (6, "83780403"),        # wrong checked type kind
                (7, "89851cfeffff"),    # overwrites checked node
                (10, "b8fe260708"),     # wrong generated-name literal
                (13, "be0e000000"),     # wrong recursive mask
                (16, "83ec08"),         # wrong stack adjustment
                (24, "c745cc01000000"), # wrong target channels
                (25, "8b8518feffff"),   # uses type instead of receiver
                (27, "8b4808"),        # uses type instead of address
                (31, "891c24"),        # result points to another slot
                (36, "898510feffff"),   # wrong result string spill
                (41, "8b8d1cfeffff"),   # width from receiver
        ):
            with self.subTest(mutation=mutation):
                with self.assertRaisesRegex(ValueError, "checked scalar memory"):
                    verify(mutation)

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

    def test_float_emission_continuation_checks_all_suffix_predecessors(self):
        def build(alternative=False):
            blob, instructions, calls, labels, fixups = bytearray(), [], [], {}, []
            def emit(encoded):
                b = bytes.fromhex(encoded)
                instructions.append((len(blob), b, "fixture"))
                blob.extend(b)
            def label(name):
                labels[name] = len(blob)
            def jump(opcode, dest, length=4):
                fixups.append((len(instructions), dest, length))
                emit(opcode + "00" * length)
            def call(index):
                self.assertEqual(len(calls), index)
                dest = {199: 0x1000, 200: 0x2000, 209: 0x3000,
                        211: 0x1000, 220: 0x3000, 228: 0x1000,
                        237: 0x3000, 239: 0x1000, 248: 0x3000}.get(index, 0x4000)
                calls.append((len(blob), dest))
                emit("e8" + (dest - len(blob) - 5).to_bytes(4, "little", signed=True).hex())
            for i in range(199):
                call(i)
            call(199)
            emit("898548feffff")
            emit("83ff0f")
            jump("74", "scalar_empty", 1)
            emit("85ff")
            jump("75", "scalar_suffix", 1)
            label("scalar_empty")
            emit("b886220708")
            label("scalar_args")
            for x in ("8b8d4cfeffff", "8b9550feffff", "894c2410",
                      "8b8d48feffff", "89542414"):
                emit(x)
            label("shared")
            for x in ("89442408", "bac62b0708", "8b4514", "894c240c",
                      "89542404", "890424"):
                emit(x)
            label("shared_call")
            call(200)
            jump("e9", "after_scalar")
            label("scalar_suffix")
            for i in range(201, 210):
                call(i)
            emit("8b856cffffff")
            jump("e9", "scalar_args")
            label("after_scalar")
            for i in range(210, 212):
                call(i)
            emit("898540feffff")
            emit("83ff0f")
            jump("74", "scalar_vf00_empty", 1)
            emit("85ff")
            jump("75", "scalar_vf00_suffix", 1)
            label("scalar_vf00_empty")
            emit("b886220708")
            label("scalar_vf00_args")
            for x in ("b95d280708", "8bb544feffff", "894c2410", "8b8d40feffff", "89742414"):
                emit(x)
            label("scalar_vf00_jump")
            jump("e9", "shared")
            label("scalar_vf00_suffix")
            for i in range(212, 221):
                call(i)
            emit("8b8558ffffff")
            jump("e9", "scalar_vf00_args")
            for i in range(221, 229):
                call(i)
            emit("89855cfeffff")
            emit("83fe0f")
            jump("74", "float_generated_empty", 1)
            emit("85f6")
            jump("75", "float_generated_suffix", 1)
            label("float_generated_empty")
            emit("b886220708")
            label("float_generated_args")
            for x in ("89442408", "8bb564feffff", "b8c62b0708", "89442404",
                      "8b9d60feffff", "8b955cfeffff", "89742414", "8b4d14",
                      "895c2410", "8954240c", "890c24"):
                emit(x)
            label("float_generated_jump")
            jump("e9", "shared_call")
            label("float_generated_suffix")
            for i in range(229, 238):
                call(i)
            emit("8b4594")
            jump("e9", "float_generated_args")
            for i in range(238, 240):
                call(i)
            emit("898554feffff")
            emit("83fe0f")
            jump("74", "float_empty", 1)
            emit("85f6")
            jump("75", "float_suffix", 1)
            label("float_empty")
            emit("b886220708")
            label("float_args")
            prefix = (("8b8d58feffff", "be5d280708", "89742410", "894c2414", "8b8d54feffff")
                      if alternative else ("b95d280708", "8b9d58feffff",
                      "894c2410", "8b8d54feffff", "895c2414"))
            for x in prefix:
                emit(x)
            label("float_jump")
            jump("e9", "shared")
            label("float_suffix")
            for i in range(240, 249):
                call(i)
            emit("8b4580")
            label("suffix_return")
            jump("e9", "float_args")
            for i in range(249, 252):
                call(i)
            for i, dest, n in fixups:
                offset, old, mnemonic = instructions[i]
                replacement = old[:-n] + (labels[dest] - offset - len(old)).to_bytes(n, "little", signed=True)
                blob[offset:offset+len(old)] = replacement
                instructions[i] = (offset, replacement, mnemonic)
            return bytes(blob), instructions, calls, labels

        original, oi, oc, _ = build()
        relocations = {"_ZN15InstructionList3AddEPKcz": "0x2000",
                       "_ZNK12MLGameString5c_strEv": "0x1000",
                       "_ZN12MLTempStringpLERKS_": "0x3000"}
        def verify(alternative=False, mutate=None):
            b, bi, bc, labels = build(alternative)
            if mutate:
                key, relative, replacement = mutate
                offset = labels[key] + relative
                i = next(i for i, x in enumerate(bi) if x[0] == offset)
                old = bi[i][1]
                new = bytes.fromhex(replacement)
                self.assertEqual(len(old), len(new))
                bi[i] = (offset, new, "fixture")
                b = b[:offset] + new + b[offset+len(old):]
            return diagnostic.verify_float_emission_continuation(
                original, b, oc, bc, oi, bi, relocations)
        self.assertTrue(verify()["shared_setup_exact"])
        result = verify(True)
        self.assertEqual(result["shared_setup_equal_bytes"], 23)
        self.assertNotEqual(result["candidate"]["float4_prefix"]["prefix_bytes"],
                            result["original"]["float4_prefix"]["prefix_bytes"])
        for mutation in (("float_empty", 0, "b887220708"),
                         ("float_args", 0, "b95e280708"),
                         ("float_args", 11, "894c2414"),
                         ("float_jump", 0, "e900000000"),
                         ("scalar_vf00_jump", 0, "e900000000"),
                         ("scalar_vf00_args", 5, "8bb540feffff"),
                         ("float_generated_jump", 0, "e900000000"),
                         ("float_generated_args", 0, "8944240c"),
                         ("suffix_return", 0, "e900000000"),
                         ("shared", 0, "8944240c"),
                         ("scalar_args", 0, "8b8d50feffff")):
            with self.subTest(mutation=mutation):
                with self.assertRaisesRegex(ValueError, "float emission continuation"):
                    verify(mutate=mutation)

    def test_displaced_instruction_region_normalizes_only_direct_calls(self):
        def build(shift, mutate=None):
            # External branch at +12 targets the established continuation.
            # Internal conditional branch targets an actual instruction.
            start = 10 + shift
            target = 0x1234
            call = b"\xe8" + (target - 0x1000 - start - 8).to_bytes(4, "little", signed=True)
            insns = [(start - 4, b"\x90", "nop"),
                     (start, bytes.fromhex("890424"), "mov"),
                     (start + 3, call, "call"),
                     (start + 8, bytes.fromhex("7402"), "je"),
                     (start + 10, bytes.fromhex("89c3"), "mov"),
                     (start + 12, bytes.fromhex("ebec"), "jmp"),
                     (start + 14, b"\x90", "nop")]
            # Use a valid external destination at start-4.
            insns[-2] = (start + 12, bytes.fromhex("ebee"), "jmp")
            if mutate is not None:
                index, replacement = mutate
                o, _, m = insns[index]
                insns[index] = (o, bytes.fromhex(replacement), m)
            return insns, (start, start + 14), (start - 4,)

        a, ab, ae = build(0)
        b, bb, be = build(3)
        result = diagnostic.verify_displaced_instruction_region(a, b, 0x1000, ab, bb, ae, be)
        self.assertTrue(result["exact_after_call_relocation"])
        self.assertEqual(result["size"], 14)
        self.assertEqual(result["direct_calls"], 1)
        self.assertEqual(result["external_branch_count"], 1)
        for mutation in ((1, "891424"), (2, "e800000000"),
                         (3, "7401"), (4, "89c6"), (5, "eb00")):
            b, bb, be = build(3, mutation)
            with self.subTest(mutation=mutation):
                with self.assertRaisesRegex(ValueError, "displaced instruction region"):
                    diagnostic.verify_displaced_instruction_region(a, b, 0x1000, ab, bb, ae, be)
        b, bb, be = build(3)
        with self.assertRaisesRegex(ValueError, "unverified external"):
            diagnostic.verify_displaced_instruction_region(a, b, 0x1000, ab, bb, ae, ())

    def test_displaced_region_requires_verified_external_exit_roles(self):
        # The internal body is displaced by 8, the external continuation
        # only by 3. Default verification must reject the changed jump.
        a = [(0, b"\x90", "nop"), (10, b"\x89\xc3", "mov"),
             (12, b"\xeb\xf2", "jmp"), (14, b"\x90", "nop")]
        b = [(3, b"\x90", "nop"), (18, b"\x89\xc3", "mov"),
             (20, b"\xeb\xed", "jmp"), (22, b"\x90", "nop")]
        with self.assertRaisesRegex(ValueError, "non-call instruction bytes"):
            diagnostic.verify_displaced_instruction_region(a, b, 0, (10, 14), (18, 22), (0,), (3,))
        result = diagnostic.verify_displaced_instruction_region(
            a, b, 0, (10, 14), (18, 22), (0,), (3,), normalize_verified_exits=True)
        self.assertTrue(result["exact_after_call_and_verified_exit_relocation"])
        self.assertNotIn("exact_after_call_relocation", result)
        self.assertEqual(result["external_branch_count"], 1)
        with self.assertRaisesRegex(ValueError, "unverified external"):
            diagnostic.verify_displaced_instruction_region(
                a, b, 0, (10, 14), (18, 22), (0,), (),
                normalize_verified_exits=True)
        with self.assertRaisesRegex(ValueError, "external branch destinations"):
            diagnostic.verify_displaced_instruction_region(
                a, b, 0, (10, 14), (18, 22), (0, 3), (0, 3),
                normalize_verified_exits=True)
        changed = list(b)
        changed[1] = (18, b"\x89\xc6", "mov")
        with self.assertRaisesRegex(ValueError, "non-call instruction bytes"):
            diagnostic.verify_displaced_instruction_region(
                a, changed, 0, (10, 14), (18, 22), (0,), (3,),
                normalize_verified_exits=True)

    def test_independent_scalar_diagnostics_are_structural_only(self):
        config = ROOT / "vuc/config"
        selected = json.loads((config / "gas_configured_partial_candidates.json").read_text())
        floors = json.loads((config / "gas_configured_partial_checkpoints.json").read_text())
        for suffix, extent, overlap in (("ordered", 7958, 798), ("near_extent", 7974, 809)):
            path = config / ("assemble_expr_general_independent_scalar_" + suffix + "_diagnostic_dec06.json")
            data = json.loads(path.read_text())
            contract = data["call_sequence_diagnostic"]
            self.assertEqual(data["size"], 7990)
            self.assertEqual(contract["candidate_extent"], extent)
            self.assertEqual(contract["equal_offset_bytes"], overlap)
            self.assertEqual(contract["frame"], 588)
            self.assertEqual(contract["direct_calls"], 252)
            self.assertEqual(contract["placed_memory_setup"]["unindexed"]["exact_original_offset_bytes"], 80)
            scalar = contract["checked_scalar_memory"]["candidate"]
            self.assertEqual((scalar["node_spill"], scalar["type_spill"]), (-484, -488))
            self.assertEqual((scalar["result_text_spill"], scalar["target_text_spill"]), (-492, -496))
            self.assertTrue(contract["recursive_continuation"]["shared_setup_exact"])
            self.assertTrue(contract["float_emission_continuation"]["shared_setup_exact"])
            vector = contract["displaced_float4"]
            self.assertEqual(vector["size"], 767)
            self.assertEqual(vector["instruction_count"], 193)
            self.assertEqual(vector["candidate_start"] - vector["original_start"], extent - 7990)
            self.assertTrue(vector["exact_after_call_and_verified_exit_relocation"])
            self.assertNotIn("exact_after_call_relocation", vector)
            self.assertNotIn("placed_typed_negation", contract)
            self.assertNotIn(str(path.relative_to(ROOT)), selected)
            self.assertNotIn(str(path.relative_to(ROOT)), floors)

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
                                        ("shared_recursive_near", 8014, 1889),
                                        ("shared_float_emission", 7996, 794),
                                        ("shared_float_unit_near", 7992, 1434),
                                        ("shared_float_unit_extent", 7990, 951),
                                        ("shared_float_mask_lifetime", 7994, 795),
                                        ("shared_float_placed", 7990, 1970),
                                        ("shared_float_register_owner", 7990, 2004),
                                        ("shared_float_register_suffix", 7990, 2009),
                                        ("shared_float_register_return", 7990, 2022),
                                        ("shared_float_uniform_displacement", 7990, 1981),
                                        ("shared_float_original_placement", 7990, 2921),
                                        ("shared_float_exact_exception", 7990, 2955),
                                        ("shared_float_exact_return", 7990, 3704),
                                        ("shared_float_default_flags", 7990, 3605),
                                        ("shared_float_canonical_flags", 7990, 3704),
                                        ("shared_float_scalar_first_bit", 7990, 3715),
                                        ("shared_float_checked_register", 7990, 3811)):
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
        path = config / "assemble_expr_general_ir2asm_unit_diagnostic_dec02.json"
        record = json.loads(path.read_text())
        contract = record["call_sequence_diagnostic"]
        self.assertEqual(record["size"], 7990)
        self.assertEqual(contract["candidate_extent"], 7990)
        self.assertEqual(contract["equal_offset_bytes"], 3852)
        self.assertEqual(contract["frame"], 588)
        self.assertEqual(contract["direct_calls"], 252)
        self.assertEqual(contract["lsda_equal_bytes"], 21)
        self.assertNotIn(str(path.relative_to(ROOT)), selected)
        self.assertNotIn(str(path.relative_to(ROOT)), floors)



if __name__ == "__main__":
    unittest.main()
