# Module translation: authenticated original-length reconstruction

`Translate_Translate(ASTModule*)` at `0x0806dd90` is now a protected
experimental candidate, matching **649/673** original-offset instruction
bytes with 10 authenticated relocations and the original
`IR::OrdModule_Data` vtable reference. Both configured-GAS GCC 3.3.3
snapshots reproduced the score using `-O2 -frename-registers`.

The source recovers the 12-byte list layout, ordered import/variable/declaration
fragment-list translation, list growth and the ordinary derived-module
constructor. It lives in `probes/TranslateModuleDerivedOwnerNov25.cpp`;
its manifest is `config/translate_module_derived_research_nov25.json`.
The 24 residual differences are in the second append's register allocation
and store scheduling. Alternative append and constructor lifetimes did not
produce an exact candidate. No assembly or artificial padding was used.

The declaration checker (`0x08069be0`) also reached its original 1,183-byte
extent with four of five jump-table destinations correct. The last target
is one byte late; the strict verifier rejects it. It remains unresolved,
not an authenticated partial score. Further parameter-loop and diagnostic
owner experiments have not yet produced an accepted exact function.

Configured-GAS partial checkpoint run: 5/5 authenticated candidates,
3,956/4,421 bytes, zero regressions. Combined inventory: 240 exact, 21
experimental, 37 unresolved; 8,351/11,593 authenticated partial bytes.
Whole-ELF byte-exact acceptance remains unavailable.
