# November 25: lvalue translation authenticated partial

Original symbol `_Z9TranslateP11ASTLValExprjiPK4Type`, 0x0806c8d0:
119/1351 original-offset instruction bytes, 70 relocations, 3 literal bytes.
Both configured historical GCC 3.3.3 snapshots reproduce the same
score with `-O2 -frename-registers -falign-jumps=16`.

Reconstructed the three lvalue cases, including member selection,
named constants/registers, indexed registers, and explicit address
construction for memory expressions. Reused the real MatchStack
growth and scope cleanup pattern from the declaration checker,
and the separate new-expression construction from Canonize_Rotate.
Verified eight IR vtable references, the matchStack global and all
external call destinations, along with the original "%s" format.

The initial reverse-order switch reproduced the original extent
but matched only 49 bytes. Moving the nullable guard outside the
dispatch raised this to 65. The explicit zero/one/two conditional
dispatch under that guard reached 119. The candidate retains the
original 0x7c stack frame, but branch ordering, stack temporary
ownership, and register allocation still differ significantly.
This early partial is not a claim of complete semantic equivalence.

Other negative controls: Assemble(IR::Stmt_Data*) remains one byte
away in extent; constructor and temporary ownership variants and
historical CPU scheduling did not yet produce a valid original-size
candidate. Translate(ASTDecl*) still has a one-byte extent discrepancy
and must reproduce the original five-entry switch table. Newly
reconstructed AssembleExprReg is four bytes away in extent (1319/1315);
the two inlined zero-vector suffix paths and broadcast dispatch are
implemented provisionally.

Combined inventory: 241 exact, 28 authenticated partials, 29 unresolved
(including six zero-sized symbols). Partial bytes: 11,271/17,664.
Whole executable not reproduced.
