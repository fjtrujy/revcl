# November 25: assembly output and instruction-printer closure

Both GCC 3.3.3 configured snapshots reproduce the following improved
partial checkpoints with -O2 -frename-registers:

- AsmOutput_Emit: 2160/2168, 128 relocations, 412 literal bytes.
  Reordering the constant-tabulation and instruction-printer definitions
  fixes one of the final exception cleanup bytes. Remaining offsets:
  1895, 1900, 1902, 1906, 1907, 1908, 2124, 2152.
- AsmOutput_PrintInstruction: 347/382, 26 relocations, 412 literal
  bytes. Corrected the macro newline condition (the original tests
  the third boolean, corresponding to .macro, not .endm). Real inline
  AlignConstant restores the original constant-formatting tail.
  Remaining differences concentrate on normal indentation emission
  (offsets 216--241) and a few register encodings.

These are separate compilation-unit hypotheses, not a single fully
accepted AsmOutput owner. No new exact function is claimed. The old
partial files are retained. The original exact candidates are unchanged.

Negative controls: genuine fragment-list instantiations before/after
Translate_Translate did not improve 649/673. Typed scoped declaration
pointers and shared diagnostic-list ownership have not improved
Check(ASTDecl*) from 1174/1183 in the inspected results. Historical
scheduling switches and explicit ListFile lifetime forms did not yet
close Emit's remaining differences.

Inventory: 242 exact, 29 partials (14,843/21,339 bytes), 27 unresolved.
Whole executable remains unavailable.
