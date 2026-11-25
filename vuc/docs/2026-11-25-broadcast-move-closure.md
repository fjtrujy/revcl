# November 25: broadcast move near-exact closure

Both configured historical GCC 3.3.3 snapshots reproduce
BroadcastMove at 0x08051b30 with 412/416 matching bytes, 27
authenticated relocations, 139 verified literal bytes, using
-O2 -frename-registers.

The preceding partial incorrectly made XYZ and W emissions
mutually exclusive. Independent conditions restore 384/416.
The real inline channel suffix helper with an early empty return
restores 406/416. Sharing that formatter with the provisional
AssembleExprReg neighbor, placed before BroadcastMove, restores
412/416. The remaining offsets are 68, 71, 95, 105: argument
and format-address register choices in W emission. The neighbor
is not accepted as exact. No machine-code manipulation was used.

Negative controls: separate W helpers, parameter constness,
historical scheduling controls and additional AssembleBinOp
context did not improve the 412-byte checkpoint.
Canonize_FoldExpr's corrected live references and base constructors
still produce longer function bodies (423, 428, 439 bytes in the
initial owner sweep); its prior authenticated partial is retained.
Do not promote length-mismatched candidates.

Inventory: 248 exact (34,154 instruction bytes), 23 partials
(13,543/18,751 bytes), 27 unresolved. No new exact function
in this round, and whole-executable reproduction remains unavailable.
