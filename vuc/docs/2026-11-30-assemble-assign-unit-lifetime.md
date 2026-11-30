# AssembleAssign — scalar return preparation and vector field ownership

The original 5110-byte AssembleAssign at 0x08054da0 remains experimental.
The selected strict checkpoint advances from 1202 to **1226/5110**,
with the original 0x198 frame and all 35 audited target/input/hidden-result
stack-slot addresses across 17 calls. Both fixed-kind type constructors
and the 28/34-byte exception table are preserved. No additional exact
exception-table byte was recovered in the selected original-length recipe.

The selected source is `probes/AssembleAssignUnitLifetimeNov30.cpp`,
manifest `config/assemble_assign_unit_lifetime_partial_nov30.json`,
flags `-O2 -frename-registers` (unit trial 9). It combines the recovered
neighboring assembler bodies in their original order, with the provisional
general Assemble body retained as context, not accepted as exact. The
Register constructor uses its value-width form. The strict improvement
comes from actual unit context rather than a standalone lifetime change.
Only AssembleAssign is scored by this manifest. The independently accepted
neighboring sources are unchanged. The relocated function SHA256 is
`d3e01fa515b9786ee3a95744412e717e620ec88db05dbf2c269e592dfeec673d`.
All 214 function relocations and 885 unit literal bytes authenticate.
Mapped non-padding coverage is 3558/5090 (106 rejected transfer bytes);
this is a separate diagnostic and not strict coverage.

## Scalar return preparation

The scalar protected MLGameString copy constructor call at +774 is exact.
The original next string constructor is at +798; the selected variant
places it at +801. Between these calls, the original retains the target
stack address in a callee-saved register, whereas the variant prepares
the separate result-slot address (an additional three-byte LEA) before
the string copy. The result address must be prepared after the copy
in the original sequence. The argument slots are already correct.
Simple helper return spelling changes, NRVO/reference forms, actual
name-overload and whole-branch helpers frequently compile identically.
A direct Assemble alternative reaches +798, but its protected scalar
constructor moves to +768. This does not resolve the local discrepancy.

## Vector field-reference diagnostic

The distinct `probes/AssembleAssignVectorFieldRefNov30.cpp` source
(type-contract trial 24) binds the actual right type field by reference
and uses the source Reg_Data receiver's name directly for the clone and
move. It also recovers the array's pointer/count layout and the fixed-kind
constant-expression copy constructor. The generated vector path retains
the source receiver instead of spilling the separate source-name pointer.
It still reloads the type field across allocation, unlike the original
which retains both the type and the source-name address in registers.
Thus the original register contract is not yet fully recovered.

The diagnostic is 5107 bytes, frame 0x188, with 35/35 audited slots,
214 authenticated text relocations and 216 literal bytes. Its third
exception range has the original length (194), scalar protected call
is exact, and vector call is only six bytes late. Its shared landing
pad is three bytes early. The relocated text SHA256 is
`ddec829892fb5ffb0d144b41560d46f8145e93b2abab3471292f0ec5ec6bd080`.
Mapped non-padding coverage is 3472/5090 (103 rejected transfer bytes).
The manifest retains original target extent 5110: no strict partial
credit is claimed for a wrong-length implementation.

| Original | Selected unit | Field-reference diagnostic |
| --- | --- | --- |
| 307,436,0,0 | 307,436,0,0 | 307,436,0,0 |
| 774,5,5092,0 | 774,5,5092,0 | 774,5,5089,0 |
| 798,194,0,0 | 801,200,0,0 | 801,194,0,0 |
| 1017,5,5092,0 | 1032,5,5092,0 | 1023,5,5089,0 |
| 1041,4069,0,0 | 1059,4051,0,0 | 1050,4057,0,0 |

The sum of absolute differences across the five record fields falls
from 60 to 36 for the diagnostic. Both tables match 28/34 encoded
original-offset bytes. Neither is exact.

## Trial ledger and next work

860 generated trial records across nine families, including redundant
compiler outputs, 290 strict original-length comparisons. The local
sources, ledgers and logs are under `tmp/vuc-agent94/`. A separate
original-frame 5110-byte variant (dispatch/2) places the vector call
only three bytes late but shifts the scalar call three bytes early and
reduces the strict score to 710. Another 5094-byte variant lands the
vector call exactly but regresses frame and extent. Neither is eligible
to replace the checkpoint. An original-frame unit variant reaches
1158/5110 with the vector call 13 bytes late, but regresses strict
coverage. Preserve the 1226-byte floor and the 1202-byte standalone
source. Use the field-reference diagnostic to recover the actual
live source-type/name contract, the original frame and three missing
bytes of extent, then reconcile the scalar return preparation.
No scorer changes, forced registers, inline assembly or artificial
padding were introduced. Whole-binary matching remains unavailable.
