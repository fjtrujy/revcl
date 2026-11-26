# Statement translator factory ownership

The previously unresolved Translate(ASTStmt*) at 0x0806af20 is now
protected by an original-length partial in TranslateASTStmtFactoryOwnerNov26.cpp.
Inline construction factories receive the original ASTNode by const reference
and preserve source-line ownership across allocation. Jump construction
receives the line itself by const reference. This combination resolves all
eleven switch destinations; direct new expressions had displaced seven
destinations even when the total function extent was correct.

Both configured historical GCC 3.3.3 snapshots (January 25 and December 6,
GAS 2.15) emit 3749 bytes with -O2 -frename-registers. The unchanged
comparator verifies 2997 instruction bytes, 168 relocations, 17 referenced
literal bytes and all 44 jump-table bytes. The remaining 752 instruction
bytes differ. This is not a claim of full execution equivalence.

The inventory becomes 259 exact, 33 partial, six unresolved, with
30202/62577 instruction bytes verified in partial functions.

## Negative controls

The prior integer captured-arithmetic and shared translator TU grids
completed 45 and 24 trials without an accepted match. This session's
integer nested result, mnemonic ownership, shared emission and historical
pass controls did not yield an equal-length candidate. Twelve parser
typed-union and list-resize controls preserved the grammar data but
did not produce the original parser extent. Twenty-four typed statement
scope controls did not align all destinations. The useful change was
factoring the actual IR construction into inline source-owned factories,
rather than varying the same field-reference expression in place.
