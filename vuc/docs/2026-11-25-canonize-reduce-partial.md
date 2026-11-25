# November 25: expression reduction authenticated

Original symbol `_Z15Canonize_ReducePN2IR9Expr_DataE` at 0x0804f690:
658/955 instruction bytes, 50 relocations, 133 literal-section bytes.
Both independently configured January 25 and December 6 GCC 3.3.3
snapshots reproduce the same score and difference offsets with
`-O2 -frename-registers -falign-jumps=2`.

The source retains real ASTNodeList accessors, reference-taking unary
operator constructor, and copy construction of ConstExpr_Data. Removing
the branch-probability hint on the constant-expression case and selecting
the historical two-byte jump alignment yielded the original extent.

The first same-length attempt was rejected by the exploratory string
mapper because its 32-byte alignment introduced an internal zero-filled
gap. Direct inspection of the original read-only section verified the
entire 118-byte span at 0x080723e0 (including the existing alignment gap)
and the 15-byte span at 0x0807247f. The unchanged strict matcher now
authenticates both complete sections, without modifying machine code or
bypassing reference validation.

Remaining differences include entry/register allocation, indirect-register
conversion and binary/unary expression control flow. This is a provisional
source reconstruction, not a proof of complete semantic equivalence.

Other probes: Translate(ASTDecl*) reached 1169/1170 bytes in extent;
ParseArguments reached 779/777 in the closest prior control and 761/777
with aligned buffers and inline copy; Assemble(IR::Stmt_Data*) has a
provisional eight-case implementation with 1587/1654-byte extent in the
initial build. These length comparisons are not authenticated byte scores.
No complete ELF is reproduced.

Combined inventory: 241 exact, 26 authenticated partials and 31 unresolved
(including six zero-size symbols). Partial instruction bytes: 10,945/15,536.
