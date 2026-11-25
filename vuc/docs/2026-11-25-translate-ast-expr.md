# November 25: AST expression translation

The previously unresolved Translate(ASTExpr*, unsigned int, int)
at 0x0806bf00 is now an authenticated partial: 2335/2501
original-offset instruction bytes, 104 relocations, two literal bytes
and 44 jump-table bytes. Both configured historical GCC 3.3.3
snapshots reproduce the score with -O2 -frename-registers.
The source is match-only, not an accepted runnable implementation.

The recovered outer switch handles invalid/null, binary, unary,
literal, lvalue and function-call expressions. Each real expression
pushes the current AST node onto the historical match stack and
pops it at scope exit. Binary and unary expressions wrap constant
results; function calls resolve the symbol through call->callee->entry,
prefix its name, translate the arguments and construct the call info.

The first complete candidate was 2373 bytes. The explicit out-of-class
inline copy constructor declaration with always_inline restored the
missing byte-list copy body. Reordering genuine unary cases so that
the typed negation is emitted first and caching the unary operation
before copying the operand type recovered all eleven original table
destinations. The latter candidate was 2485 bytes. Correcting the
callee traversal restored the original 2501-byte extent; caching
the copied list capacity before allocation improved the score.
The two original switch tables are contiguous at 0x08075fac and
0x08075fc4, so one authenticated 11-entry range covers both.
The strict matcher was not altered.

The selected candidate is case 3 of the call-owner experiment
(/tmp/vuc-translate-ast-expr-call-owner-nov25/3.cpp and 3.json).
Final objects: /tmp/vuc-translate-expr-final-{jan25,dec06}.o.
The first unary sweep had failed builds due to a historical
constructor attribute syntax error; the corrected out-of-class
declaration resolved this. The statement assembler cached-dispatch
controls still did not produce an authenticated original extent.
Local reports retain the experimental evidence; incomplete sweeps
were stopped. The selected probe contains provisional overlapping
AST/IR ABI views and must not be linked into the portable library.

Inventory: 251 exact (36,096 instruction bytes), 23 authenticated
partials (16,859/23,518), 24 unresolved including six zero-size
symbols. Whole executable remains unreconstructed.
