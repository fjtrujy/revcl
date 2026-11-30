# November 30: statement assembler shared stack slots

The selected strict checkpoint remains 165/1654 at `0x08054720`. The
new preferred diagnostic is `probes/AssembleStmtSharedSlotsNov30.cpp`,
with `config/assemble_stmt_shared_slots_diagnostic_nov30.json` and
`-O2 -frename-registers`. Both GAS-configured snapshots independently
emit 1657 bytes, 83 authenticated relocations and 1160/1635 mapped
non-padding bytes (previous 795). The strict matcher still rejects the
three-byte extent excess. No shifted bytes are added to coverage.

## Recovery sequence

| Diagnostic | Extent | Mapped non-padding bytes |
| --- | ---: | ---: |
| Prior constant clone | 1580 | 795 |
| Pointer owner, named target | 1679 | 867 |
| Cold loop and result ownership | 1679 | 960 |
| Temporary lifetimes | 1657 | 1047 |
| Raw For and If fields | 1657 | 1144 |
| Final direct runtime target | 1657 | 1160 |

A same-size pointer-owner hypothesis for the Do condition and a cached
initial statement, combined with genuine named constant-target lifetime,
recover the original 0xac frame and entry/epilogue layout. The successful
source uses raw pointers again for the For and If conditions. The unused
Assign pointer wrapper was removed from the permanent diagnostic, and
independent builds confirm identical relocated bodies. This is a source
hypothesis, not evidence that the original used the class name Ref.

Real branch-likelihood annotations on the optional initial statement,
condition and step restore the cold-block layout of the for loop. A
named string temporary for the do condition, a named register value in
the constant arm and a direct runtime-if target restore the corresponding
object lifetimes and shared slots. The complete original 64-call callee
histogram is reproduced, without an extra unwind call. Exception support
remains enabled. Both original alignment regions (13 NOP bytes at +0x53
and a six-byte LEA no-op at +0x31a) are reproduced at their original offsets.

The constant-if arm has identical non-padding instruction encodings and
mapped call/branch destinations over original +0x572..+0x676 and candidate
+0x575..+0x679. The candidate retains the original GenTmp -> target copy
-> allocation -> Assemble order, including the original -0x38 GenTmp slot,
-0x28 target and -0x48 result. These are diagnostic correspondences,
not strict byte equality of the shifted region.

## Remaining differences

The candidate has 445 non-padding instructions versus the original 444.
Its three-byte excess is a redundant compiler-generated
`lea esi,[ebp-0x28]` at candidate +0x493, between argument preparation and
the runtime-if MLGameString copy constructor. The preceding address was
already loaded at +0x46c. The remainder of the function is shifted by
three bytes. This is a genuine compiler allocation/lifetime problem;
removing the instruction in the binary is not an acceptable solution.
The current candidate matches the extent of the original up through the
runtime-if prefix. It still has 46 rejected control-transfer bytes in
the read-only mapping; it is not semantically validated or byte-exact.

Further register differences persist in inline assembly, recursive
sequence, function-call argument ordering and for/do condition formatting.
The original early spills are now at matching stack offsets. The
strongest next experiment is to recover the actual destination-object
address reuse in the runtime-if arm through source lifetime and genuine
compilation-unit context, then refine register allocation using the
historical RTL dumps. A direct compiler-control sweep, reference/value
constructors, raw/wrapped field contracts, conditional hints and real
neighboring assembler functions were explored without obtaining an
original-length strict match. No artificial padding, forced registers,
inline assembly, binary patching or matcher changes were used.

## Experiment ledger

1667 recorded generated source/flag trials across 14 families,
including rejected extents, compilation failures and repeated emitted
code; no original-length strict comparison completed in this round.
Local generators and results remain in `tmp/vuc-agent80/`.

| Family | Trials | Strict comparisons |
| --- | ---: | ---: |
| branch-result | 100 | 0 |
| constant-call | 156 | 0 |
| do-slots | 128 | 0 |
| for-flow | 139 | 0 |
| for-refine | 157 | 0 |
| if-layout | 134 | 0 |
| near-context | 31 | 0 |
| near-controls | 120 | 0 |
| near-refine | 149 | 0 |
| pointer-contract | 114 | 0 |
| pointer-refine | 114 | 0 |
| register-lifetime | 136 | 0 |
| runtime-format | 94 | 0 |
| runtime-slots | 95 | 0 |
| **Total** | **1667** | **0** |

## Validation

Both configured partial regression suites reproduce 14/14 experiments
(10986/36359 original-offset bytes), with no unverified candidates and
no regressions. All 252 unit tests pass. Both diagnostic builds reproduce
the same relocated body at the permanent repository path. Exact and
archived suites were not rerun because their recipes were unchanged.
Exact inventory remains 287/298 bodies; full linked ELF is unavailable.
