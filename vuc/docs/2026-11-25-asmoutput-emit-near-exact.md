# November 25: focused assembly output closure

AsmOutput_Emit improved from 2124/2168 to 2159/2168
original-offset instruction bytes, under both configured historical
GCC snapshots with -O2 -frename-registers. The candidate has 128
authenticated relocations and 412 verified literal bytes.

The actual prologue, epilogue, alignment, instruction-printing and
constant-tabulation neighbors change register allocation and
eliminate 35 differences without modifying Emit's normal logic.
The remaining offsets are 1895, 1900, 1902, 1906, 1907, 1908,
2124, 2146, 2152. The first group concerns virtual-base cleanup
and the last group concerns zero stores to stream-buffer fields.
The other functions in this owner are not newly accepted.

Negative controls: script_error's fuller compilation-unit context
still leaves the same six register bytes. Check(ASTDecl*) with
the actual Semant_Check and Check list template ownership has not
improved its nine stack-slot bytes. The old partial source remains
available for reproducibility; the stronger checkpoint replaces it.

Inventory: 242 exact, 29 authenticated partials (14,829/21,339
bytes), 27 unresolved. No whole-executable score.
