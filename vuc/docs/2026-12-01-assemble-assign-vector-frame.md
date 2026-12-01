# AssembleAssign — local unit linkage and vector frame diagnostic

The protected strict floor remains **1226/5110**, selected by
`config/assemble_assign_unit_lifetime_partial_nov30.json` before this round.
The requested standalone 1202-byte source and the 5107-byte vector field
reference diagnostic remain unchanged. No new exact function is claimed.

## Original compiler-unit linkage

The original ELF symbol table records AssembleFunCall, Assemble(Fragment),
Assemble(Stmt), and AssembleAssign as STB_LOCAL, STT_FUNC. The selected
unit source now declares and defines these four functions as static.
The January 25 GCC 3.3 configured object reproduces their local binding
and original respective extents 919, 457, 1654, and 5110. No claim is
made here about acceptance of the neighboring bodies from this probe.
All three historical configurations reproduce the same selected
relocated AssembleAssign SHA256 as before:
`d3e01fa515b9786ee3a95744412e717e620ec88db05dbf2c269e592dfeec673d`.
The original-length 1226-byte match, 885 authenticated unit literal bytes,
214 function relocations, 0x198 frame and all 35 audited slots are retained.

## Original-frame vector field alternative

The previous scratch combination/17 trial restored the 5110-byte extent,
0x198 frame and +5092 landing pad while retaining a vector protected
call only six bytes late. It had 768 strict bytes. This round narrowed
the indexed vector store's RHS binding to the actual captured pointer
rather than the field reference, yielding 777/5110 (mem-binding/36).

The alternative is preserved as
`probes/AssembleAssignVectorFrameDec01.cpp` with
`config/assemble_assign_vector_frame_diagnostic_dec01.json`.
It is intentionally outside the selected partial manifest and does not
replace the 1226-byte checkpoint. It retains the scalar and vector
fixed-kind constructors, 35/35 audited slots, 214 authenticated
relocations and 216 literal bytes. Its independently reproduced
relocated text SHA256 is
`4d4f488d371b4f65eca42d456d96198c9de10def3b1398a879f3cd12dd141867`.
Mapped non-padding coverage is 3124/5090 (128 rejected transfer bytes).
This is a distinct diagnostic, not strict coverage.

| Original | Selected unit | Frame diagnostic |
| --- | --- | --- |
| 307,436,0,0 | 307,436,0,0 | 310,424,0,0 |
| 774,5,5092,0 | 774,5,5092,0 | 774,5,5092,0 |
| 798,194,0,0 | 801,200,0,0 | 801,194,0,0 |
| 1017,5,5092,0 | 1032,5,5092,0 | 1023,5,5092,0 |
| 1041,4069,0,0 | 1059,4051,0,0 | 1050,4060,0,0 |

The sum of absolute differences in the corresponding record fields is
42 for the new diagnostic, versus 60 for the selected unit, but both
still match 28/34 encoded LSDA bytes. The third range has the original
length and the landing pad is exact. The first range regresses and the
strict text match is substantially lower. The field-reference
diagnostic from the previous round (5107 bytes, frame 0x188) remains
useful for preserving the exact first range.

## Trial ledger and blockers

880 trial records in 12 generated families; 206 authenticated strict
original-length comparisons. Counts include duplicate source/compiler
outputs and 50 recorded compile/relocation failures. The scratch
generators and logs are under `tmp/vuc-agent96/`. An aggregate-generator
exception was fixed and restarted; pattern-object variants initially
emitted unsupported external matcher calls and were retested with
inline pattern methods. These failures are not credited as matches.

The scalar return-slot discrepancy is not fixed: all viable selected
and six-byte vector alternatives still place the next string copy
at +801 rather than +798 when the protected scalar copy is at +774.
The GCC RTL dump confirms the selected implementation prepares the
result slot before the target string copy, keeps its address live
in EBX across calls, and re-materializes the target-slot address.
The original retains the target address across the calls and prepares
the separate result address later. Constructor replacement, implicit
zero-channel conversion, aggregate Register factory, real Ref field,
matcher object, nested IR factory, mask type, generic tail and local
linkage trials did not recover the complete scalar pair. The vector
field-reference form removes the separate source-name spill but still
reloads the source type instead of retaining both original live values.

A separate 5111-byte variant (mem-binding/53) reached record discrepancy
28 while retaining the exact first range and +6 vector displacement.
It has the smaller 0x188 frame and a +1 landing pad, so no strict credit
is claimed. No matcher changes, forced registers, inline assembly,
fabricated addresses or artificial padding were used. Whole-linked ELF
matching remains unavailable.

Next: retain both 1226 and 777 recipes. Work from the frame diagnostic's
exact vector third-range length, restore the first range (+307/+436),
and recover scalar target/result address scheduling. Do not select a
higher raw score at the cost of the original exception topology.
