#!/usr/bin/env python3
"""Authenticate a structural-only call-sequence checkpoint, without strict credit.

This deliberately supports the simple named-function/literal-range manifests
used by the general expression assembler diagnostics. A different extent is
allowed here, never in the strict partial comparator or its selected suite.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import sys

import match_probe as matcher
import match_structure as structure


def decoded_instructions(code, address, text):
    """Validate complete disassembly and retain instruction boundaries."""
    instructions = []
    consumed = 0
    for line in text.splitlines():
        parts = line.split("\t")
        if len(parts) < 3 or not re.fullmatch(r"\s*[0-9a-f]+:", parts[0]):
            continue
        offset = int(parts[0].strip()[:-1], 16) - address
        insn = bytes.fromhex(parts[1])
        if offset != consumed or not insn or code[offset:offset + len(insn)] != insn:
            raise ValueError("call diagnostic disassembly mismatch")
        consumed += len(insn)
        instructions.append((offset, insn, parts[2].split()[0]))
    if consumed != len(code):
        raise ValueError("incomplete call diagnostic disassembly")
    return instructions


def direct_calls(code, address, text):
    """Return ordered (offset, destination) pairs from complete disassembly."""
    calls = []
    for offset, insn, mnemonic in decoded_instructions(code, address, text):
        if insn[0] == 0xe8:
            if len(insn) != 5 or mnemonic != "call":
                raise ValueError("invalid direct-call instruction")
            destination = address + offset + 5 + int.from_bytes(insn[1:], "little", signed=True)
            calls.append((offset, destination))
    return calls


def audit_memory_arguments(instructions, calls, indexed):
    """Track actual stack arguments across the three memory-setup calls.

    This intentionally accepts only the observed straight-line i386 MOV/LEA
    and call sequence. Caller-clobbered registers and outgoing arguments
    are invalidated at each call; a matching LEA elsewhere is insufficient.
    """
    offsets = {o: i for i, (o, _, _) in enumerate(instructions)}
    first, copy, assemble = calls
    if any(o not in offsets for o in calls):
        raise ValueError("memory setup call is not at an instruction boundary")
    k = offsets[first]
    starts = [i for i in range(max(0, k - 10), k)
              if len(instructions[i][1]) == 3
              and instructions[i][1][0] == 0x8d
              and instructions[i][1][1] & 0xc7 == 0x45
              and instructions[i][1][2] == 0xa8]
    if len(starts) != 1:
        raise ValueError("memory setup missing unique temporary-name address")
    registers = {r: ("entry", r) for r in range(8)}
    stack = {}
    name = ("slot", -0x58)
    target = ("slot", -0x38)
    result = ("slot", -0x68)
    expr = ("load", ("frame", -0x210) if indexed else ("entry", 3))
    mask = ("entry", 3 if indexed else 7)
    zero_channel = False
    adjusted = False
    literal = None

    def require(condition, detail):
        if not condition:
            raise ValueError("memory setup " + detail)

    for offset, insn, mnemonic in instructions[starts[0]:offsets[assemble] + 1]:
        if offset in calls:
            require(len(insn) == 5 and insn[0] == 0xe8 and mnemonic == "call",
                    "invalid call")
            if offset == first:
                literal = stack.get(4)
                require(stack.get(0) == name and literal is not None
                        and literal[0] == "imm", "GenTmp arguments changed")
            elif offset == copy:
                require(adjusted and stack == {0: target, 4: name},
                        "string copy arguments changed")
            else:
                require(zero_channel and stack == {
                    0: result, 4: target, 8: expr, 12: ("frame", 0x14),
                    16: mask}, "recursive assembly arguments changed")
            stack.clear()
            for r in (0, 1, 2):
                registers.pop(r, None)
            continue
        if insn == b"\x83\xec\x04":
            require(offset == first + 5 and not adjusted,
                    "unexpected stack adjustment")
            adjusted = True
        elif len(insn) == 3 and insn[0] == 0x8d and insn[1] & 0xc7 == 0x45:
            registers[(insn[1] >> 3) & 7] = (
                "slot", int.from_bytes(insn[2:], "little", signed=True))
        elif len(insn) == 5 and 0xb8 <= insn[0] <= 0xbf:
            registers[insn[0] - 0xb8] = ("imm", int.from_bytes(insn[1:], "little"))
        elif insn[0] == 0x8b and ((len(insn) == 3 and insn[1] & 0xc7 == 0x45)
                                  or (len(insn) == 6 and insn[1] & 0xc7 == 0x85)):
            registers[(insn[1] >> 3) & 7] = (
                "frame", int.from_bytes(insn[2:], "little", signed=True))
        elif len(insn) == 2 and insn[0] == 0x8b and insn[1] & 0xc0 == 0:
            base = insn[1] & 7
            require(base not in (4, 5) and base in registers,
                    "invalid expression field base")
            registers[(insn[1] >> 3) & 7] = ("load", registers[base])
        elif insn[0] == 0x89 and insn[2:3] == b"\x24" and (
                (len(insn) == 3 and insn[1] & 0xc7 == 0x04)
                or (len(insn) == 4 and insn[1] & 0xc7 == 0x44)):
            reg = (insn[1] >> 3) & 7
            require(reg in registers, "use of clobbered argument register")
            stack[0 if len(insn) == 3 else insn[3]] = registers[reg]
        elif insn == bytes.fromhex("c745cc00000000"):
            require(copy < offset < assemble and not zero_channel,
                    "unexpected target channel initialization")
            zero_channel = True
        else:
            raise ValueError("memory setup unexpected instruction at " + hex(offset))
    return dict(start=instructions[starts[0]][0], end=assemble + 5,
                call_offsets=list(calls), name_slot=-0x58, target_slot=-0x38,
                result_slot=-0x68, mask_register="ebx" if indexed else "edi",
                name_literal=hex(literal[1]))


def verify_placed_memory_setup(original, candidate, oi, ci, oc, cc, relocations):
    """Authenticate unindexed placement and both paths' temporary stack reuse."""
    destinations = [int(relocations[name], 0) for name in (
        "_ZN15InstructionList6GenTmpEPKc", "_ZN12MLGameStringC1ERKS_",
        "_Z15AssembleExprRegRKN2IR8RegisterEPNS_9Expr_DataER15InstructionListi")]
    result = {}
    for name, index in (("unindexed", 2), ("indexed", 33)):
        if any([d for _, d in calls[index:index + 3]] != destinations
               for calls in (oc, cc)):
            raise ValueError("memory setup call targets changed")
        a = audit_memory_arguments(oi, [o for o, _ in oc[index:index + 3]], index == 33)
        b = audit_memory_arguments(ci, [o for o, _ in cc[index:index + 3]], index == 33)
        if a["name_literal"] != b["name_literal"]:
            raise ValueError("memory setup temporary-name literal changed")
        result[name] = dict(original=a, candidate=b)
    a, b = result["unindexed"]["original"], result["unindexed"]["candidate"]
    if (a["start"], a["end"], b["start"], b["end"]) != (0xdb, 0x12b, 0xdb, 0x12b):
        raise ValueError("memory setup unindexed placement changed")
    if original[0xdb:0x12b] != candidate[0xdb:0x12b]:
        raise ValueError("memory setup unindexed instruction bytes changed")
    result["unindexed"]["exact_original_offset_bytes"] = 80
    return result


def audit_checked_scalar_memory(instructions, call_offsets):
    """Trace the independently checked receiver/type through the load calls.

    This is deliberately a restricted straight-line interpreter. It validates
    the two rejecting edges and the actual values reaching each call, not just
    the presence of the original stack displacements.
    """
    def require(ok, detail):
        if not ok:
            raise ValueError("checked scalar memory " + detail)

    pos = {o: i for i, (o, _, _) in enumerate(instructions)}
    require(len(call_offsets) == 5 and all(o in pos for o in call_offsets),
            "call boundaries changed")
    first = pos[call_offsets[0]]
    starts = []
    for i in range(max(0, first - 26), first - 3):
        b = instructions[i][1]
        if len(b) == 3 and b[0] == 0x8b and b[1] & 0xc7 == 0x47 and b[2] == 12:
            reg = (b[1] >> 3) & 7
            cmp = bytes((0x83, 0x78 | reg, 4, 1))
            if any(x[1] == cmp for x in instructions[i+1:i+4]):
                starts.append(i)
    require(len(starts) == 1, "receiver check not unique")
    begin = starts[0]
    regs = {7: ("expr",)}
    slots, args = {}, {}
    checks, rejects, spills = [], [], []
    pending = None
    phase = 0
    adjustments = []
    address_read = None
    node, ty = ("node",), ("checked_type",)
    literal = ("imm", 0x080726ff)
    name, target, result = ("slot", -88), ("slot", -56), ("slot", -104)

    def reg(r):
        require(r in regs, "untracked register")
        return regs[r]

    def read(base, disp, off):
        nonlocal address_read
        if base == 5:
            if disp in slots:
                return slots[disp]
            require(disp in (8, 12, 16, 20), "untracked frame read")
            return ("param", disp)
        value = reg(base)
        if value == ("expr",) and disp == 12 and phase == 0:
            return node
        if value == node and disp == 8 and phase == 0:
            return ty
        if value == node and disp == 12 and phase == 2:
            require(address_read is None, "duplicate address read")
            address_read = off
            return ("address",)
        if value == ty and disp == 8 and phase == 5:
            return ("width",)
        raise ValueError("checked scalar memory unexpected field read")

    def operand(b):
        require(len(b) >= 2, "truncated operand")
        mod, r, base = b[1] >> 6, (b[1] >> 3) & 7, b[1] & 7
        k = 2
        if mod == 3:
            return r, base, None, k
        if base == 4:
            require(b[k:k+1] == b"\x24", "unsupported SIB")
            k += 1
        require(mod != 0 or base != 5, "absolute operand")
        n = (0, 1, 4)[mod]
        require(k + n <= len(b), "truncated displacement")
        disp = int.from_bytes(b[k:k+n], "little", signed=True)
        return r, base, disp, k+n

    for off, b, mnemonic in instructions[begin:]:
        if mnemonic == "call":
            require(phase < 5 and off == call_offsets[phase]
                    and len(b) == 5 and b[0] == 0xe8, "unexpected call")
            expected = ({0: name, 4: literal}, {0: target, 4: name},
                        {0: result, 4: target, 8: ("address",),
                         12: ("param", 20), 16: ("imm", 15)},
                        {0: result}, {0: ("param", 12)})
            require(args == expected[phase], "outgoing arguments changed")
            if phase == 0:
                require(checks == [(node, 1), (ty, 4)] and pending is None
                        and len(rejects) == 2 and rejects[0] == rejects[1]
                        and rejects[0] in pos and rejects[0] < instructions[begin][0],
                        "independent guard edges changed")
                require(spills == [(node, -484), (ty, -488)], "checked spills changed")
            elif phase == 2:
                require(slots.get(-52) == ("imm", 0) and address_read is not None,
                        "temporary initialization changed")
                require(adjustments == [1], "name return stack adjustment changed")
            elif phase == 3:
                require(adjustments == [1, 3], "recursive return stack adjustment changed")
            phase += 1
            args.clear()
            for r in (0, 1, 2):
                regs.pop(r, None)
            regs[0] = ("result", phase)
        elif b[0] in (0x8b, 0x89, 0x8d):
            r, base, disp, k = operand(b)
            require(k == len(b), "move extent changed")
            if b[0] == 0x8b:
                regs[r] = reg(base) if disp is None else read(base, disp, off)
                if regs[r] == ("width",):
                    require(phase == 5 and slots.get(-492) == ("result", 4)
                            and slots.get(-496) == ("result", 5),
                            "width or string lifetime changed")
                    return dict(start=instructions[begin][0], calls=list(call_offsets),
                                node_spill=-484, type_spill=-488,
                                reject_target=rejects[0], address_read=address_read,
                                width_read=off, name_literal=hex(literal[1]),
                                result_text_spill=-492, target_text_spill=-496)
            elif b[0] == 0x8d:
                require(base == 5 and disp is not None, "nonframe LEA")
                regs[r] = ("slot", disp)
            elif disp is None:
                regs[base] = reg(r)
            elif base == 5:
                value = reg(r)
                slots[disp] = value
                if phase == 0 and value in (node, ty):
                    spills.append((value, disp))
            else:
                require(base == 4, "unexpected store")
                args[disp] = reg(r)
        elif len(b) == 5 and 0xb8 <= b[0] <= 0xbf:
            regs[b[0]-0xb8] = ("imm", int.from_bytes(b[1:], "little"))
        elif b[0] == 0xc7:
            r, base, disp, k = operand(b)
            require(r == 0 and base in (4, 5) and disp is not None
                    and k + 4 == len(b), "immediate store changed")
            (slots if base == 5 else args)[disp] = ("imm", int.from_bytes(b[k:], "little"))
        elif b == b"\x83\xec\x04":
            require(phase in (1, 3) and off == call_offsets[phase-1] + 5,
                    "stack adjustment changed")
            adjustments.append(phase)
        elif b[0] == 0x83 and phase == 0:
            r, base, disp, k = operand(b)
            require(r == 7 and disp == 4 and k+1 == len(b) and pending is None,
                    "comparison changed")
            pending = (reg(base), b[k])
        elif phase == 0 and len(b) == 6 and b[:2] == b"\x0f\x85":
            require(pending is not None, "missing comparison")
            checks.append(pending)
            pending = None
            rejects.append(off + 6 + int.from_bytes(b[2:], "little", signed=True))
        else:
            raise ValueError("checked scalar memory unsupported instruction at " + hex(off))
    raise ValueError("checked scalar memory missing final width read")


def verify_checked_scalar_memory(oi, ci, oc, cc, relocations):
    """Require the original independently checked scalar path in both bodies."""
    destinations = [int(relocations[name], 0) for name in (
        "_ZN15InstructionList6GenTmpEPKc", "_ZN12MLGameStringC1ERKS_",
        "_Z15AssembleExprRegRKN2IR8RegisterEPNS_9Expr_DataER15InstructionListi",
        "_ZNK12MLGameString5c_strEv", "_ZNK12MLGameString5c_strEv")]
    index = 140
    results = {}
    for name, instructions, calls in (("original", oi, oc), ("candidate", ci, cc)):
        selected = calls[index:index+5]
        if [d for _, d in selected] != destinations:
            raise ValueError("checked scalar memory call anchors changed")
        results[name] = audit_checked_scalar_memory(instructions, [o for o, _ in selected])
    return results


def verify_negation_spills(original, candidate, original_calls, candidate_calls,
                           original_instructions, candidate_instructions, relocations):
    """Audit the three allocation owners, independently of function extent.

    The uniquely occurring seven-call sequence identifies integer negation.
    Require complete original instructions at their corresponding allocation
    intervals, including the complete post-copy interval. No credit is granted.
    """
    allocate = int(relocations["_Znwj"], 0)
    literal = int(relocations["_ZN12MLGameStringC1EPKcb"], 0)
    copy = int(relocations["_ZN12MLGameStringC1ERKS_"], 0)
    pattern = [allocate, allocate, literal, allocate, allocate, copy, allocate]

    def locate(calls):
        destinations = [d for _, d in calls]
        matches = [i for i in range(len(calls) - 6) if destinations[i:i + 7] == pattern]
        if len(matches) != 1:
            raise ValueError("integer negation call sequence is not unique")
        return [o for o, _ in calls[matches[0]:matches[0] + 7]]

    a, b = locate(original_calls), locate(candidate_calls)
    storage = ((0, "89c3"),          # mov ebx,eax: first Int
               (1, "895808"),        # mov [eax+8],ebx: Sub owns first Int
               (1, "89853cfeffff"),  # mov [ebp-0x1c4],eax: Sub
               (3, "898538feffff"))  # mov [ebp-0x1c8],eax: second Int
    for interval, encoding in storage:
        instruction = bytes.fromhex(encoding)
        for offsets, instructions in ((a, original_instructions), (b, candidate_instructions)):
            matches = [o for o, insn, _ in instructions
                       if offsets[interval] + 5 <= o < offsets[interval + 1]
                       and insn == instruction]
            if len(matches) != 1:
                raise ValueError("integer negation allocation storage changed: " + encoding)
    post = original[a[5] + 5:a[6]]
    if post != bytes.fromhex("8b9538feffff89560cc7042414000000"):
        raise ValueError("original integer negation post-copy interval changed")
    if candidate[b[5] + 5:b[6]] != post:
        raise ValueError("integer negation post-copy interval changed")
    return dict(original_call_offsets=a, candidate_call_offsets=b,
                first_int_register="ebx", sub_slot=-0x1c4, second_int_slot=-0x1c8,
                post_copy_bytes=post.hex(), post_copy_size=len(post))



def verify_recursive_continuation(original, candidate, original_instructions,
                                  candidate_instructions, spills, address, relocations):
    """Audit the shared unary-plus/negation continuation at instruction boundaries.

    Only the observed i386 MOV/JMP/CALL shape is supported. Register allocation
    may differ; verify actual argument data flow, not an arbitrary byte substring.
    This structural diagnostic does not establish semantic or strict byte identity.
    """
    vtable = (int(relocations["_ZTVN2IR10BinOp_DataE"], 0) + 8).to_bytes(4, "little")

    def audit(code, instructions, calls):
        def require(condition, detail):
            if not condition:
                raise ValueError("recursive continuation " + detail)

        positions = {o: i for i, (o, _, _) in enumerate(instructions)}

        def target(offset, insn, opcode):
            require(insn.startswith(opcode) and len(insn) == len(opcode) + 4,
                    "invalid relative branch")
            return offset + len(insn) + int.from_bytes(insn[len(opcode):], "little", signed=True)

        def frame_load(insn, displacement):
            require(len(insn) == 3 and insn[0] == 0x8b and
                    (insn[1] & 0xc7) == 0x45 and insn[2] == displacement,
                    "frame load changed")
            reg = (insn[1] >> 3) & 7
            require(reg not in (4, 5), "invalid argument register")
            return reg

        def stack_store(insn, reg, displacement):
            encoding = (bytes((0x89, (reg << 3) | 4, 0x24)) if displacement == 0
                        else bytes((0x89, (reg << 3) | 0x44, 0x24, displacement)))
            require(insn == encoding, "outgoing argument store changed")

        start = calls[-1] + 5
        require(start in positions, "allocation return is not an instruction boundary")
        seq = instructions[positions[start]:positions[start] + 10]
        require(len(seq) == 10, "missing negation tail")
        ins = [x[1] for x in seq]
        require(ins[0] == bytes.fromhex("89700c"), "left operand store changed")
        require(len(ins[1]) == 6 and ins[1][0] == 0x8b and
                (ins[1][1] & 0xc7) == 0x85 and ins[1][2:] == bytes.fromhex("3cfeffff"),
                "Sub spill load changed")
        sub = (ins[1][1] >> 3) & 7
        require(len(ins[2]) == 3 and ins[2][0] == 0x8b and
                (ins[2][1] & 0xc7) == 0x47 and ins[2][2] == 0x0c,
                "right operand load changed")
        rhs = (ins[2][1] >> 3) & 7
        require(sub != rhs and sub not in (0, 4, 5, 7) and rhs not in (0, 4, 5, 7),
                "operand register conflict")
        require(ins[3] == bytes.fromhex("c7400405000000") and
                ins[4] == bytes.fromhex("8b7d14") and
                ins[5] == b"\xc7\x00" + vtable and
                ins[6] == bytes((0x89, 0x40 | (sub << 3), 8)) and
                ins[7] == bytes((0x89, 0x40 | (rhs << 3), 16)),
                "BinOp initialization changed")
        stack_store(ins[8], 7, 12)
        shared = target(seq[9][0], ins[9], b"\xe9")
        require(seq[9][0] + len(ins[9]) - start == 43, "negation tail extent changed")
        require(shared in positions, "negation jump misses an instruction boundary")

        # The alternate predecessor is the unary-plus (operator kind 1) path.
        k = positions[shared]
        require(k >= 3, "missing unary-plus prefix")
        prefix = instructions[k-3:k]
        p = [x[1] for x in prefix]
        stack_store(p[1], frame_load(p[0], 20), 12)
        require(p[2] == bytes.fromhex("8b470c"), "unary-plus child load changed")
        plus = prefix[0][0]
        require(shared - plus == 10, "unary-plus prefix extent changed")
        branches = [o for i, (o, b, _) in enumerate(instructions)
                    if i and b.startswith(b"\x0f\x84") and len(b) == 6 and
                    target(o, b, b"\x0f\x84") == plus and
                    instructions[i-1][1] == bytes.fromhex("83f801")]
        require(len(branches) == 1, "unary-plus branch is not unique")

        tail = instructions[k:k+6]
        require(len(tail) == 6, "missing recursive call")
        a = [x[1] for x in tail]
        stack_store(a[0], 0, 8)
        # Both stack arguments are loaded from their incoming frame slots
        # and stored using the same registers before the shared direct call.
        loads = {}
        stores = set()
        for b in a[1:5]:
            if b[0] == 0x8b:
                require(b[-1] in (8, 12), "unexpected frame argument")
                reg = frame_load(b, b[-1])
                require(reg not in loads and b[-1] not in loads.values(),
                        "duplicate frame argument")
                loads[reg] = b[-1]
            else:
                require(b[0] == 0x89 and len(b) in (3, 4), "unexpected setup instruction")
                reg = (b[1] >> 3) & 7
                require(reg in loads and loads[reg] not in stores, "argument store before load")
                stack_store(b, reg, loads[reg] - 8)
                stores.add(loads[reg])
        require(stores == {8, 12}, "incomplete recursive arguments")
        call = tail[5][0]
        require(call - shared == 17, "shared setup extent changed")
        require(target(call, a[5], b"\xe8") == 0, "shared call is not self-recursive")
        return dict(negation_tail_offset=start, negation_tail_size=43,
                    negation_jump_offset=seq[9][0], unary_plus_branch_offset=branches[0],
                    unary_plus_prefix_offset=plus, shared_setup_offset=shared,
                    recursive_call_offset=call, shared_setup_size=17,
                    shared_setup_bytes=code[shared:call].hex(),
                    negation_tail_bytes=code[start:seq[9][0]+5].hex())

    a = audit(original, original_instructions, spills["original_call_offsets"])
    b = audit(candidate, candidate_instructions, spills["candidate_call_offsets"])
    require_original = "894424088b4d0c8b7d08894c2404893c24"
    if a["shared_setup_bytes"] != require_original:
        raise ValueError("original recursive continuation setup changed")
    equal = sum(x == y for x, y in zip(bytes.fromhex(a["shared_setup_bytes"]),
                                      bytes.fromhex(b["shared_setup_bytes"])))
    return dict(original=a, candidate=b, shared_setup_equal_bytes=equal,
                shared_setup_exact=(equal == 17))



def verify_float_emission_continuation(original, candidate, original_calls, candidate_calls,
                                       original_instructions, candidate_instructions, relocations):
    """Audit the common Float4/scalar subtraction emission.

    This narrow contract checks all four argument-producing paths, the empty
    and nonempty suffix edges, and the same exact outgoing-argument tail.
    The original ordered call sequence is a prerequisite. This is diagnostic
    evidence, not proof of semantic equivalence or strict byte identity.
    """
    add = int(relocations["_ZN15InstructionList3AddEPKcz"], 0)
    cstr = int(relocations["_ZNK12MLGameString5c_strEv"], 0)
    append = int(relocations["_ZN12MLTempStringpLERKS_"], 0)
    setup = bytes.fromhex("89442408bac62b07088b4514894c240c89542404890424")

    def require(ok, detail):
        if not ok:
            raise ValueError("float emission continuation " + detail)

    def audit(blob, calls, instructions):
        require(len(calls) == 252, "ordered call extent changed")
        for index, dest in ((199, cstr), (200, add), (209, append),
                            (211, cstr), (220, append), (228, cstr),
                            (237, append), (239, cstr), (248, append)):
            require(calls[index][1] == dest, "call anchor changed")
        pos = {o: i for i, (o, _, _) in enumerate(instructions)}

        def branch(o, b):
            if len(b) == 5 and b[0] == 0xe9:
                return o + 5 + int.from_bytes(b[1:], "little", signed=True)
            if len(b) == 2 and b[0] in (0x74, 0x75, 0xeb):
                return o + 2 + int.from_bytes(b[1:], "little", signed=True)
            raise ValueError("float emission continuation unsupported branch")

        def interval(start, end):
            require(start in pos and end in pos and start <= end,
                    "invalid instruction interval")
            return instructions[pos[start]:pos[end]]

        def interpret(seq, values, registers, stores):
            # The verified prefix is only MOV instructions. Track values
            # originating in the actual frame slots or original literals.
            for _, b, _ in seq:
                if len(b) == 5 and 0xb8 <= b[0] <= 0xbf:
                    literal = int.from_bytes(b[1:], "little")
                    require(literal in values, "unexpected immediate")
                    registers[b[0] - 0xb8] = values[literal]
                elif len(b) == 6 and b[0] == 0x8b and (b[1] & 0xc7) == 0x85:
                    slot = int.from_bytes(b[2:], "little", signed=True)
                    require(slot in values, "unexpected frame slot")
                    registers[(b[1] >> 3) & 7] = values[slot]
                elif len(b) == 3 and b[0] == 0x8b and (b[1] & 0xc7) == 0x45:
                    require(b[2] in values, "unexpected incoming frame argument")
                    registers[(b[1] >> 3) & 7] = values[b[2]]
                elif len(b) == 4 and b[0] == 0x89 and (b[1] & 0xc7) == 0x44 and b[2] == 0x24:
                    reg, slot = (b[1] >> 3) & 7, b[3]
                    require(reg in registers and slot not in stores,
                            "unowned or duplicate outgoing argument")
                    stores[slot] = registers[reg]
                elif len(b) == 3 and b[0] == 0x89 and (b[1] & 0xc7) == 0x04 and b[2] == 0x24:
                    reg = (b[1] >> 3) & 7
                    require(reg in registers and 0 not in stores,
                            "unowned or duplicate list argument")
                    stores[0] = registers[reg]
                else:
                    require(False, "unexpected argument instruction")

        call = calls[200][0]
        shared = call - len(setup)
        require(blob[shared:call] == setup, "shared setup bytes changed")
        tail = interval(shared, call)
        require(len(tail) == 6, "shared setup boundaries changed")
        prefixes = []
        # Scalar with a generated zero register falls through to the
        # shared tail. Both vf00 paths jump directly to that tail. Float4
        # with a generated zero register prepares the complete argument
        # vector and jumps directly to the shared Add call instead.
        for anchor, end, frame_dest, frame_value, frame_zero, suffix_call, suffix_slot, entry in (
            (199, shared, -0x1b8, -0x1b0, -0x1b4, 209, -0x94, None),
            (239, calls[240][0], -0x1ac, -0x1a8, None, 248, -0x80, shared),
            (211, calls[212][0], -0x1c0, -0x1bc, None, 220, -0xa8, shared),
            (228, calls[229][0], -0x1a4, -0x19c, -0x1a0, 237, -0x6c, call),
        ):
            region = interval(calls[anchor][0] + 5, end)
            require(region[0][1] == b"\x89\x85" + frame_dest.to_bytes(4, "little", signed=True),
                    "destination text storage changed")
            empty = bytes.fromhex("b886220708")
            found = [i for i, (_, b, _) in enumerate(region) if b == empty]
            require(len(found) == 1, "empty suffix entry changed")
            k = found[0]
            require(k >= 4, "missing suffix guard")
            cmp, je, test, jne = region[k-4:k]
            require(len(cmp[1]) == 3, "suffix comparison extent changed")
            reg = cmp[1][1] & 7
            require(cmp[1] == bytes((0x83, 0xf8 | reg, 15)) and
                    test[1] == bytes((0x85, 0xc0 | (reg << 3) | reg)),
                    "suffix guard changed")
            require(je[1][0] == 0x74 and jne[1][0] == 0x75 and
                    branch(je[0], je[1]) == region[k][0],
                    "empty suffix branch changed")
            nonempty = branch(jne[0], jne[1])
            require(nonempty in pos and nonempty < calls[suffix_call][0],
                    "nonempty suffix entry changed")
            # The actual suffix result rejoins after the empty literal load.
            suffix_result = calls[suffix_call][0] + 5
            seq = instructions[pos[suffix_result]:pos[suffix_result]+2]
            expected_load = (b"\x8b\x45" + suffix_slot.to_bytes(1, "little", signed=True)
                             if suffix_slot >= -128 else
                             b"\x8b\x85" + suffix_slot.to_bytes(4, "little", signed=True))
            require(seq[0][1] == expected_load and seq[1][1][0] == 0xe9 and
                    branch(seq[1][0], seq[1][1]) == region[k][0] + 5,
                    "nonempty suffix return changed")
            if entry is not None:
                jumps = [i for i in range(k, len(region)) if region[i][1][0] == 0xe9]
                require(len(jumps) == 1, "predecessor jump is not unique")
                j = jumps[0]
                require(branch(region[j][0], region[j][1]) == entry,
                        "predecessor jump does not reach shared emission")
                prefix = region[k:j]
                jump = region[j][0]
                require(nonempty == jump + 5, "suffix path does not follow jump")
            else:
                prefix = region[k:]
                jump = None
                after_call = instructions[pos[call]+1]
                require(after_call[1][0] == 0xe9 and
                        nonempty == after_call[0] + len(after_call[1]),
                        "scalar suffix path does not follow emission return")
            values = {0x08072286: "empty", 0x0807285d: "vf00",
                      frame_dest: "destination", frame_value: "value",
                      0x08072bc6: "format", 20: "list"}
            if frame_zero is not None:
                values[frame_zero] = "zero"
            expected_zero = "zero" if frame_zero is not None else "vf00"
            for suffix in ("empty", "suffix"):
                regs, outgoing = {}, {}
                if suffix == "empty":
                    interpret(prefix, values, regs, outgoing)
                else:
                    regs[0] = "suffix"
                    interpret(prefix[1:], values, regs, outgoing)
                if entry != call:
                    require(regs.get(0) == suffix and regs.get(1) == "destination" and
                            outgoing == {16: expected_zero, 20: "value"},
                            "predecessor argument ownership changed")
                    interpret(tail, values, regs, outgoing)
                require(outgoing == {0: "list", 4: "format", 8: suffix,
                                     12: "destination", 16: expected_zero, 20: "value"},
                        "shared outgoing arguments changed")
            prefixes.append(dict(empty_suffix_offset=region[k][0],
                                 nonempty_suffix_offset=nonempty,
                                 suffix_return_offset=seq[1][0],
                                 jump_offset=jump,
                                 prefix_bytes=b"".join(x[1] for x in prefix).hex()))
        return dict(shared_setup_offset=shared, shared_call_offset=call,
                    shared_setup_size=len(setup), shared_setup_bytes=setup.hex(),
                    scalar_prefix=prefixes[0], float4_prefix=prefixes[1],
                    scalar_vf00_prefix=prefixes[2], float4_generated_zero_prefix=prefixes[3],
                    float4_call_interval=calls[240][0] - calls[239][0])

    require([d for _, d in original_calls] == [d for _, d in candidate_calls],
            "ordered call sequence changed")
    a = audit(original, original_calls, original_instructions)
    b = audit(candidate, candidate_calls, candidate_instructions)
    return dict(original=a, candidate=b, shared_setup_equal_bytes=len(setup),
                shared_setup_exact=True)



def verify_displaced_instruction_region(original_instructions, candidate_instructions,
                                        address, original_range, candidate_range,
                                        original_exits=(), candidate_exits=(),
                                        normalize_verified_exits=False):
    """Compare complete instruction boundaries, with only direct call relocation.

    Branch encodings, immediates, memory operands and register selections must
    be identical. Direct calls may have different relative displacements, but
    must resolve to the same canonical address. External branch exits must
    be explicitly established by the surrounding continuation audit. The
    optional diagnostic-only mode normalizes those verified exits by role;
    all existing strict structural contracts retain the default.
    """
    def require(ok, detail):
        if not ok:
            raise ValueError("displaced instruction region " + detail)

    def decode(instructions, bounds, exits):
        start, end = bounds
        pos = {o: i for i, (o, _, _) in enumerate(instructions)}
        require(start in pos and end in pos and start < end, "invalid boundaries")
        region = instructions[pos[start]:pos[end]]
        normalized = bytearray()
        calls, external = [], []
        for o, b, mnemonic in region:
            if b[0] == 0xe8:
                require(len(b) == 5 and mnemonic == "call", "invalid call")
                dest = address + o + 5 + int.from_bytes(b[1:], "little", signed=True)
                calls.append((o - start, dest))
                normalized.extend(b[:1] + dest.to_bytes(4, "little"))
            else:
                normalized.extend(b)
                n = (1 if b[0] in (0xe9, 0xeb) or 0x70 <= b[0] <= 0x7f else
                     2 if len(b) > 1 and b[0] == 0x0f and 0x80 <= b[1] <= 0x8f else 0)
                if n:
                    dest = o + len(b) + int.from_bytes(b[n:], "little", signed=True)
                    require(dest in pos, "branch destination is not an instruction boundary")
                    if not start <= dest < end:
                        require(dest in exits, "unverified external branch exit")
                        external.append((o - start, list(exits).index(dest)))
                        if normalize_verified_exits:
                            normalized[-(len(b)-n):] = bytes(len(b)-n)
        return ([(o - start, len(b)) for o, b, _ in region],
                bytes(normalized), calls, external)

    a, ab, ac, ae = decode(original_instructions, original_range, original_exits)
    b, bb, bc, be = decode(candidate_instructions, candidate_range, candidate_exits)
    require(a == b, "instruction boundaries changed")
    require(ac == bc, "direct call targets changed")
    require(ae == be, "external branch destinations changed")
    require(ab == bb, "non-call instruction bytes changed")
    result = dict(original_start=original_range[0], candidate_start=candidate_range[0],
                  size=len(ab), instruction_count=len(a), direct_calls=len(ac),
                  non_call_bytes=len(ab) - 5 * len(ac), external_branch_count=len(ae),
                  normalized_sha256=hashlib.sha256(ab).hexdigest())
    if normalize_verified_exits:
        result["exact_after_call_and_verified_exit_relocation"] = True
    else:
        result["exact_after_call_relocation"] = True
    return result


def verify_typed_negation_regions(original_instructions, candidate_instructions,
                                   original_calls, candidate_calls, address,
                                   spills, continuation, emission):
    """Authenticate displaced integer and Float4 negation instruction regions."""
    a, b = continuation["original"], continuation["candidate"]
    integer = verify_displaced_instruction_region(
        original_instructions, candidate_instructions, address,
        (spills["original_call_offsets"][0] - 12, a["negation_jump_offset"] + 5),
        (spills["candidate_call_offsets"][0] - 12, b["negation_jump_offset"] + 5),
        (a["shared_setup_offset"],), (b["shared_setup_offset"],))
    fa, fb = emission["original"], emission["candidate"]
    vector = verify_displaced_instruction_region(
        original_instructions, candidate_instructions, address,
        (original_calls[221][0], original_calls[249][0]),
        (candidate_calls[221][0], candidate_calls[249][0]),
        (fa["shared_setup_offset"], fa["shared_call_offset"]),
        (fb["shared_setup_offset"], fb["shared_call_offset"]))
    if integer["size"] != 227 or vector["size"] != 767:
        raise ValueError("typed negation region extent changed")
    for key in ("scalar_vf00_prefix", "float4_prefix"):
        if fa[key]["prefix_bytes"] != fb[key]["prefix_bytes"]:
            raise ValueError("typed negation region predecessor prefix changed")
    return dict(integer=integer, float4=vector,
                scalar_vf00_prefix_exact=True, float4_vf00_prefix_exact=True)


def verify_placed_typed_negation(original, candidate, oi, ci, oc, cc, address,
                                 spills, continuation, emission):
    """Require the entire Float4 region at its original offset, plus integer body.

    The integer's final jump is independently checked by the recursive
    continuation contract; its displacement is not credited here.
    """
    a, b = continuation["original"], continuation["candidate"]
    integer = verify_displaced_instruction_region(
        oi, ci, address,
        (spills["original_call_offsets"][0] - 12, a["negation_jump_offset"]),
        (spills["candidate_call_offsets"][0] - 12, b["negation_jump_offset"]))
    fa, fb = emission["original"], emission["candidate"]
    vector = verify_displaced_instruction_region(
        oi, ci, address, (oc[221][0], oc[249][0]), (cc[221][0], cc[249][0]),
        (fa["shared_setup_offset"], fa["shared_call_offset"]),
        (fb["shared_setup_offset"], fb["shared_call_offset"]))
    if (integer["size"] != 222 or vector["size"] != 767 or
            vector["original_start"] != vector["candidate_start"] or
            original[oc[221][0]:oc[249][0]] != candidate[cc[221][0]:cc[249][0]]):
        raise ValueError("placed typed negation region changed")
    for key in ("scalar_vf00_prefix", "float4_prefix"):
        if fa[key]["prefix_bytes"] != fb[key]["prefix_bytes"]:
            raise ValueError("placed typed negation predecessor prefix changed")
    return dict(integer_body=integer, float4=vector,
                float4_original_offset_exact=True,
                scalar_vf00_prefix_exact=True, float4_vf00_prefix_exact=True)


def run(object_path, config_path):
    config = json.loads(Path(config_path).read_text())
    expected = config["call_sequence_diagnostic"]
    if any(key in config for key in ("pic_got", "compiler_generated_unit", "relocation_objects",
                                     "relocation_jump_tables", "relocation_shared_jump_tables",
                                     "protected_structure", "referenced_data_manifests")):
        raise ValueError("unsupported call diagnostic relocation contract")
    original_elf, target = matcher.decomp.load()
    name, address, size = config["function"], int(config["address"], 0), config["size"]
    symbols = [s for s in target["functions"] if (s["name"], s["address"], s["size"]) == (name, address, size)]
    if len(symbols) != 1:
        raise ValueError("call diagnostic symbol does not match canonical VUC")
    section = next(s for s in target["sections"] if s["name"] == ".text")
    offset = address - section["address"]
    if offset < 0 or offset + size > section["size"]:
        raise ValueError("original function outside .text")
    start = section["offset"] + offset
    original = original_elf[start:start + size]
    raw = Path(object_path).read_bytes()
    references = config["verified_reference_objects"]
    relocations = config["relocations"]
    for objects in references.values():
        for symbol, location in objects.items():
            if relocations.get(symbol) != location:
                raise ValueError("verified original object relocation mismatch")
    matcher.verify_original_objects(original_elf, target, references)
    ranges = config["relocation_literals"]
    if set(ranges) & set(relocations):
        raise ValueError("ambiguous literal mapping")
    literals = matcher.compare_string_sections(raw, relocations, original_elf, target)
    literals += matcher.verify_literal_ranges(raw, original_elf, target, ranges)
    candidate, relocated = matcher.prepare_named_function(raw, name, relocations, address,
                                                          literal_ranges=ranges)
    # This function saves EDI/ESI/EBX before allocating its local frame.
    prologue = bytes.fromhex("5589e557565381ec")
    if original[:8] != prologue or candidate[:12] != original[:12]:
        raise ValueError("call diagnostic stack frame changed")
    original_text = structure.disassemble(original, address)
    candidate_text = structure.disassemble(candidate, address)
    calls_original = direct_calls(original, address, original_text)
    calls_candidate = direct_calls(candidate, address, candidate_text)
    if [d for _, d in calls_candidate] != [d for _, d in calls_original]:
        raise ValueError("ordered direct call sequence changed")
    table = next(s for s in target["sections"] if s["name"] == ".gcc_except_table")
    offset = int(expected["original_lsda_address"], 0) - table["address"]
    if not 0 <= offset < table["size"]:
        raise ValueError("original LSDA outside exception table")
    canonical, original_rows = structure.lsda_bytes(original_elf[table["offset"] + offset:table["offset"] + table["size"]])
    actual, rows = structure.object_lsda(raw, name, matcher)
    result = {
        "candidate_extent": len(candidate),
        "equal_offset_bytes": sum(a == b for a, b in zip(original, candidate)),
        "frame": int.from_bytes(candidate[8:12], "little"),
        "direct_calls": len(calls_candidate),
        "lsda_rows": rows,
        "lsda_equal_bytes": sum(a == b for a, b in zip(canonical, actual)),
        "relocations": relocated,
        "verified_literal_bytes": literals,
        "relocated_sha256": hashlib.sha256(candidate).hexdigest(),
    }
    for key, value in result.items():
        if expected[key] != value:
            raise ValueError("call diagnostic checkpoint changed: " + key)
    if "placed_memory_setup" in expected:
        memory = verify_placed_memory_setup(
            original, candidate, decoded_instructions(original, address, original_text),
            decoded_instructions(candidate, address, candidate_text),
            calls_original, calls_candidate, relocations)
        if memory != expected["placed_memory_setup"]:
            raise ValueError("placed memory setup checkpoint changed")
        result["placed_memory_setup"] = memory
    if "checked_scalar_memory" in expected:
        scalar = verify_checked_scalar_memory(
            decoded_instructions(original, address, original_text),
            decoded_instructions(candidate, address, candidate_text),
            calls_original, calls_candidate, relocations)
        if scalar != expected["checked_scalar_memory"]:
            raise ValueError("checked scalar memory checkpoint changed")
        result["checked_scalar_memory"] = scalar
    if "negation_spills" in expected:
        spills = verify_negation_spills(
            original, candidate, calls_original, calls_candidate,
            decoded_instructions(original, address, original_text),
            decoded_instructions(candidate, address, candidate_text), relocations)
        if spills != expected["negation_spills"]:
            raise ValueError("integer negation spill checkpoint changed")
        result["negation_spills"] = spills
    if "recursive_continuation" in expected:
        if "negation_spills" not in result:
            raise ValueError("recursive continuation requires negation spill contract")
        continuation = verify_recursive_continuation(
            original, candidate, decoded_instructions(original, address, original_text),
            decoded_instructions(candidate, address, candidate_text), spills, address, relocations)
        if continuation != expected["recursive_continuation"]:
            raise ValueError("recursive continuation checkpoint changed")
        result["recursive_continuation"] = continuation
    if "float_emission_continuation" in expected:
        if "recursive_continuation" not in result:
            raise ValueError("float emission continuation requires recursive contract")
        emission = verify_float_emission_continuation(
            original, candidate, calls_original, calls_candidate,
            decoded_instructions(original, address, original_text),
            decoded_instructions(candidate, address, candidate_text), relocations)
        if emission != expected["float_emission_continuation"]:
            raise ValueError("float emission continuation checkpoint changed")
        result["float_emission_continuation"] = emission
    if "displaced_float4" in expected:
        if "float_emission_continuation" not in result:
            raise ValueError("displaced Float4 requires verified emission continuation")
        fa, fb = emission["original"], emission["candidate"]
        vector = verify_displaced_instruction_region(
            decoded_instructions(original, address, original_text),
            decoded_instructions(candidate, address, candidate_text), address,
            (calls_original[221][0], calls_original[249][0]),
            (calls_candidate[221][0], calls_candidate[249][0]),
            (fa["shared_setup_offset"], fa["shared_call_offset"]),
            (fb["shared_setup_offset"], fb["shared_call_offset"]),
            normalize_verified_exits=True)
        if vector["size"] != 767 or vector != expected["displaced_float4"]:
            raise ValueError("displaced Float4 checkpoint changed")
        result["displaced_float4"] = vector
    if "typed_negation_regions" in expected:
        if "float_emission_continuation" not in result:
            raise ValueError("typed negation regions require float emission contract")
        regions = verify_typed_negation_regions(
            decoded_instructions(original, address, original_text),
            decoded_instructions(candidate, address, candidate_text),
            calls_original, calls_candidate, address, spills, continuation, emission)
        if regions != expected["typed_negation_regions"]:
            raise ValueError("typed negation region checkpoint changed")
        result["typed_negation_regions"] = regions
    if "placed_typed_negation" in expected:
        if "float_emission_continuation" not in result:
            raise ValueError("placed typed negation requires float emission contract")
        placed = verify_placed_typed_negation(
            original, candidate, decoded_instructions(original, address, original_text),
            decoded_instructions(candidate, address, candidate_text),
            calls_original, calls_candidate, address, spills, continuation, emission)
        if placed != expected["placed_typed_negation"]:
            raise ValueError("placed typed negation checkpoint changed")
        result["placed_typed_negation"] = placed
    return dict(result, original_extent=size, original_lsda_rows=original_rows,
                ordered_calls_equal=True, strict_partial_credit=False,
                equal_call_offsets=sum(a == b for a, b in zip(calls_original, calls_candidate)))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--object", required=True)
    parser.add_argument("--config", required=True)
    args = parser.parse_args()
    print(json.dumps(run(args.object, args.config), indent=2))


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, KeyError) as exc:
        print("call-sequence-diagnostic:", exc, file=sys.stderr)
        sys.exit(1)
