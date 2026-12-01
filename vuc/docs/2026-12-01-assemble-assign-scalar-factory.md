# AssembleAssign — scalar factory ownership and exact range starts

The protected 1226/5110 unit checkpoint and earlier 777/5110 vector-frame
diagnostic remain unchanged. Two separately authenticated source recipes
recover substantially more of the original exception topology.

## Original-frame scalar factory

`probes/AssembleAssignScalarFactoryDec01.cpp` with
`config/assemble_assign_scalar_factory_diagnostic_dec01.json` reproduces
1182/5110 strict original-offset bytes, the original 0x198 frame and all
35 audited call-slot arguments. The source introduces an inline Reg_Data
factory consumed directly by Assemble and AssembleExprReg; type allocation
remains separate from register allocation. Capturing the scalar source name
before allocation and using the factory in the call expression restores the
original address lifetime and instruction scheduling.

The entire relocated instruction interval [586,873) is byte-exact
(287 consecutive bytes), including the scalar protected constructor at
+774, the target string copy at +798, Assemble and BroadcastMove.
The first exception range [307,743) is also byte-exact (436 bytes).
These intervals overlap and must not be added as independent coverage.
The memory base expressions in the unindexed integer, indexed vector and
unindexed vector stores are captured by pointer value, rather than field
reference. This restores the original extent and cleanup pad after the
factory changes.

All three historical compilers reproduce SHA256
`c36018684fb28295d91a0af874cc3bcb17b9d68544a69969cd47028398659641`
for the relocated function. 214 authenticated relocations and 216
literal bytes; mapped non-padding diagnostic 3570/5090, 86 rejected
transfer bytes. The original 1226-byte selected floor is not replaced.
Genuine neighboring unit context also yields 1206/5110 with the same
exception ranges and exact scalar interval (unit/15), but the standalone
1182-byte recipe is preserved as the simpler structural experiment.

## Exact range starts

`probes/AssembleAssignExactRangeStartsDec01.cpp` with
`config/assemble_assign_exact_range_starts_diagnostic_dec01.json` uses
a second factory taking the checked Float4_Data by const reference and
the real source-name reference. The vector source type and name survive
allocation in registers, without the separate field reload. Both
constructor calls and all five exception range starts are exact.
Subsequent real memory operand and temporary bindings reduce the extent
to 5111 bytes, one byte longer than the original. The frame is 0x188;
the cleanup pad is one byte late. All 35 audited slots, 214 relocations,
216 literal bytes and five records with one shared pad are retained.

All three historical compilers reproduce relocated SHA256
`0d21cba76c1cbcedb36add4a9965c4d47fa2df48cfea79a1f451f9b5275a751d`.
The original-length gate rejects this recipe. No strict credit is claimed.
Mapped non-padding diagnostic: 3584/5090, 112 rejected transfer bytes.
Raw overlap is 1962, not a strict matching score.

## Exception table comparison

All offsets and lengths are decimal, function-relative. Rows show
start, length, landing pad, action.

| Original | Prior frame diagnostic | Scalar factory | Exact starts |
| --- | --- | --- | --- |
| 307,436,0,0 | 310,424,0,0 | 307,436,0,0 | 307,436,0,0 |
| 774,5,5092,0 | 774,5,5092,0 | 774,5,5092,0 | 774,5,5093,0 |
| 798,194,0,0 | 801,194,0,0 | 798,197,0,0 | 798,194,0,0 |
| 1017,5,5092,0 | 1023,5,5092,0 | 1020,5,5092,0 | 1017,5,5093,0 |
| 1041,4069,0,0 | 1050,4060,0,0 | 1044,4066,0,0 | 1041,4070,0,0 |

Encoded matches improve from 28/34 to 30/34 and 31/34 respectively.
The absolute record-field discrepancy falls from 42 to 12 and 3.
Only the two shared-pad references and final range length differ in the
exact-starts recipe; all three reflect its one-byte extent difference.

## Experiment ledger

1288 trial records across 14 families, including duplicate outputs and
21 recorded compile/relocation failures. 66 strict original-length
comparisons. Sources, scripts and ledgers remain under tmp/vuc-agent97/.
One local-memory generator exception was corrected and the family rerun.
No source-independent padding, matcher changes, inline assembly, forced
registers or fabricated addresses were used. All results remain
experimental, not function or whole-binary acceptance.

Continue from the scalar-factory and exact-starts recipes. Recover the
original live vector source-type/name ownership with the original frame,
and reconcile the last byte of extent from the real later instruction
paths. Preserve the fully recovered scalar interval and first exception
range; do not optimize incidental text matches at their expense.
