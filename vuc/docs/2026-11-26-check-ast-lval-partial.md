# Check(ASTLValExpr*): first authenticated partial

The unresolved checker at 0x080687a0 has its original 5174-byte extent,
203 matching original-offset instruction bytes, 308 resolved relocations,
204 verified literal bytes and a strictly checked 28-byte type-name pointer
table (shared with ExportSymbols; do not count it twice as unique data).
Both configured GCC snapshots independently reproduce the result.

The source implements the named-variable, indexed-array and member
dispatches, diagnostic stack ownership, Type construction and streaming,
and recursive checks. The successful candidate clears the array flag in
the base type before storing it into the AST node. The original allocation
and copy order supports this formulation. The configured recipe is
-O2 -frename-registers -falign-jumps=1, also used for historical controls.

The result is a provisional implementation and an authenticated initial
partial, not a semantic equivalence claim. The remaining unresolved
functions take precedence over increasing the score.
