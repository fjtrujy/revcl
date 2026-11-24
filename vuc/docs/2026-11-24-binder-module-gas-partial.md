# Binder_Bind: authenticated original-length module binder

The previously wrong-sized Binder_Bind(ASTModule*) at 0x0804e980 now
reproduces 548/552 original-offset bytes with the corrected GAS compiler
and the existing BinderBindASTModuleFreshOct15s.cpp hypothesis. All 24
relocations, both globals and 21 literal bytes are authenticated,
including the genuine vector::reserve diagnostic in the emitted source
unit (original addresses 0x08072301 and 0x08072306).

The four differences at offsets 46, 66, 161 and 163 are register choices:
the reserve argument uses eax instead of edx, and the Find false
argument uses ecx instead of edx. Allocation, scope cleanup, exception
paths, calls and branch targets otherwise agree exactly.

60 constructor, main-name lifetime and scope controls were compiled by
evaluate_binder_module_gas_nov24.py. 48 were original-length and strictly
authenticated; best 548/552. Results in the oracle guest are
/tmp/vuc-binder-module-gas-nov24/results_authenticated.json. Reproducing
the evaluator now includes both original literals directly. The separate
GAS partial suite passes 3/3 functions, 3052/3087 bytes, with no
regressions. This is a partial checkpoint, not exact acceptance.
