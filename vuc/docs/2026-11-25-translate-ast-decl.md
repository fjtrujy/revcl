# November 25: declaration statement translation

Translate(ASTDecl*) at 0x0806ce20 moves from unresolved to an authenticated
partial of 1077/1170 original-offset bytes. Both GAS-configured historical
GCC 3.3.3 snapshots independently reproduce the same 93 remaining
differences, 61 relocations, two literal bytes and all five original
jump-table destinations (20 bytes), with -O2 -frename-registers.

The original code computes the register-name address before testing the
copied Type and places the null-initializer cleanup before the non-null
Translate(ASTStmt*) call. The new C++03 candidate takes a genuine reference
to the register name before copying Type, and uses the null-likely branch
shape already recovered in TranslateFrag(ASTDecl*).

64 controls were compiled using the existing original-length comparison.
The selected candidate is case 24 from
/tmp/vuc-translate-decl-null-prediction-nov25 (January compiler); cases
26, 28 and 30 also matched 1077/1170. The independently rebuilt objects
are /tmp/vuc-decl-null-final-{jan25,dec06}.o. The checked-in source and
manifest are TranslateASTDeclAuthenticatedNov25.cpp and
translate_ast_decl_partial_nov25.json. No matcher changes.

Remaining work: restore the first case's Type copy and string temporary
stack slots and the exact null-return cleanup layout. Most of the other
differences are register scheduling and the scoped stack cleanup. The
provisional AST/Type views are for matching, not a verified runtime ABI.

Current combined inventory: 251 exact (36,096 instruction bytes),
25 partials (20,032/27,347), 22 unresolved including six zero-sized symbols.
No complete executable has been reconstructed.
