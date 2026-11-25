# November 25: AST declaration checker byte-exact

The previously experimental Check(ASTDecl*) at 0x08069be0 is now
1183/1183 instruction bytes on both GAS-configured historical GCC 3.3.3
snapshots, using -O2 -frename-registers. All 50 relocations and all five
original jump-table destinations (20 bytes) pass the existing verifier.

The previous protected 1174/1183 candidate differed only in nine
stack-slot displacement bytes. The successful change extracts the
formal-parameter vector insertion loop into a static inline helper
taking the function declaration, rather than passing the preselected
list and vector owners separately. Both loops use the list's actual
Size() accessor. GCC naturally caches the first loop's count and
refreshes the second loop's bound across vector insertion calls.
The different inline ownership reproduces the original allocation
of the count and the final declaration case's scope-growth temporaries.

The 64-case focused experiment is retained in
/tmp/vuc-check-decl-formal-helper-nov25/results.json; case 45 is exact.
The unused count argument and local were subsequently removed and the
cleaned source independently verified on both compilers. The final
tracked source is vuc/src/CheckASTDeclRecoveredOwner.cpp, with
vuc/config/check_ast_decl_exact_nov25.json as its strict manifest.
No assembly, artificial padding, forced registers or matcher changes.

The provisional ABI views are retained as a historical match owner in
CMake, not yet a unified runnable application ABI. The old partial
manifest and source remain historical evidence but are not counted
in the current partial suite.

Combined inventory: 252 exact (37,279 instruction bytes), 24 partials
(18,858/26,164), 22 unresolved including six zero-sized symbols.
Whole executable remains unreconstructed.
