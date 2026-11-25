# November 25: assembly output authenticated partial

Original symbol `_Z14AsmOutput_EmitR15InstructionList`, 0x08049e70:
2124/2168 original-offset instruction bytes, 128 relocations, 369
literal-section bytes. Both historical configured GCC 3.3.3
snapshots reproduce the score with `-O2 -frename-registers`.

Recovered source listing, existing output write-protection check,
output stream creation and failure diagnostic, export-mode handling,
constant tabulation, instruction and source-line emission, and
prologue/epilogue literals. A genuine inline IsWriteProtected helper
restores the original ifstream destruction and exception cleanup
rather than a nested stream scope with a return inside the caller.
The remaining 44 differing bytes involve loop register allocation,
stream destruction and exception landing pads.

The source is an independently authenticated partial, not a claim of
complete semantic equivalence. AddFloat4Members remains unresolved
at 4536/4538 compiled extent; size alone is not a match score.

Combined inventory: 241 exact, 30 authenticated partials, 27
unresolved (six zero-sized). Partial bytes: 15,342/21,891.
Whole executable not reproduced.
