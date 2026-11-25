# November 25: broadcast move exact closure

BroadcastMove at 0x08051b30 now reproduces 416/416 instruction
bytes, 27 authenticated relocations and 139 verified literal bytes
under both GAS-configured historical GCC 3.3.3 snapshots with
-O2 -frename-registers.

The previous 412/416 checkpoint is superseded. Replacing the
else-if tests for register and memory type kind 4 with independent
if tests in the genuine provisional AssembleExprReg neighbor
eliminates the remaining four register-encoding differences
at offsets 68, 71, 95 and 105. The BroadcastMove body is unchanged.
This is an effective source-context hypothesis, not proof that
the entire neighboring function or original compilation unit
has been recovered. AssembleExprReg remains unresolved.
The overlapping ABI owner is match-only.

Negative controls: independent broadcast control-flow spellings,
register accessors, and explicit copy-return expressions did not
improve the 412/416 checkpoint. No matcher changes, machine-code
substitutions, forced registers or artificial padding were used.

Inventory: 249 exact (34,570 instruction bytes), 22 partials
(13,131/18,335 bytes), 27 unresolved including six zero-sized
symbols. Whole executable remains unavailable.
