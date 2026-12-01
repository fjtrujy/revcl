# AssembleAssign: memory operand contracts and structural protection

The selected `AssembleAssignOperandPatternDec01.cpp` improves the protected
original-offset checkpoint from 2442 to 2458 of 5110 bytes. The old source
and its manifest remain available. No alignment-only score is credited.

The unindexed integer store now captures the type field address before
checking the RHS cast, captures the base expression by value, and retains
an address of the unary operand field. The channel mask is computed before
`GenTmp`. The indexed stores retain the value's name separately before
formatting the remaining operands. The neighboring unit definitions are
unchanged provisional reconstruction context, not accepted exact functions.

All three historical compiler configurations reproduce the same relocated
instruction digest for each of the following experiments:

| Source | Strict bytes | Original extent | Frame | LSDA | Audited slots | Protected union |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| MemoryUnit | 2442 | 5110 | 408 | 34/34 | 35/35 | 566/566 |
| OperandPattern (selected) | 2458 | 5110 | 408 | 34/34 | 35/35 | 566/566 |
| MaskSchedule (diagnostic only) | 2722 | 5110 | 408 | 34/34 | 35/35 | 560/566 |

Selected digest: `f5334cbcb0f769f26f7126fa55ee9f5651a38f1b7e2079c2ad13391c65ce3d8b`.
Diagnostic digest: `a6333b0a3d5622fefa226947f4cbaa8320515d8bd2b2f0757f4021d8bb717640`.
Both resolve 214 relocations; the selected unit authenticates 885 literal
bytes, and the standalone diagnostic authenticates 216.

## Remaining scheduling obstacle

A source-level separation of the two vector masks from temporary generation,
with the type and RHS held as field references, produced a 2697-byte
intermediate with both unindexed-vector GenTmp calls one byte early. The
further MaskSchedule experiment reaches 2722. It is not selected because
six instruction bytes within `[307,873)` change spill displacements by four.
This is not a reduction in the frame or an exception-table difference.

A complementary indexed integer experiment binds `Expr_Data *const &operand`
from the unary expression **before** cloning the constant. This restores all
566 previously exact bytes with the new vector mask schedule, but produces
5105 bytes and only 31/34 matching LSDA bytes. The candidate is therefore
not eligible for strict original-length credit. This isolates an important
lifetime dependency; recovering the remaining five-byte extent through
real source semantics is preferable to artificial padding.

## Enforced structural requirements

`match_structure.py` adds opt-in verification against the authenticated
original ELF and the compiled object's actual function FDE/LSDA relocation.
The selected partial manifest now requires the original 408-byte frame,
34-byte LSDA (five call-site ranges), complete 566-byte text interval, and
35 known stack argument locations across 17 direct calls. The partial
checkpoint verifier rejects a missing or changed structural report. The
slot analysis is a linear disassembly audit, not a proof of runtime behavior
or general control-flow equivalence. The diagnostic manifest verifies the
frame, LSDA and call slots but deliberately does not require the protected
text interval; it is excluded from the selected partial list. The original
strict scoring rule is unchanged.

The region-relative overlap measurements used during exploration are
research diagnostics only: neither shifted instructions nor wrong-length
functions are counted in the strict checkpoint. No inline assembly,
artificial padding or forced register allocation was introduced.

The extended search recorded 1688 trials, of which 431 produced strict
original-length comparisons and 19 recorded errors. The last targeted
campaigns restored the protected interval in multiple forms but did not
reconcile the five-byte extent. All 261 host unit tests passed; the Jan 25
and Dec 06 configured partial suites each passed all 11 checkpoints with
11562/27612 original-offset bytes, zero unverified results and zero
regressions. Both newly preserved sources were reproduced with the Jan 25,
Dec 06 and period historical configurations.
