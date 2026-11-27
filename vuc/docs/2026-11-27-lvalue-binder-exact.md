# Lvalue binder exact closure — November 27, 2026

`Bind(ASTLValExpr*, SymbolTable&)` at `0x0804bbf0` is now **911/911**
bytes on the January 25 and December 6 historical GCC 3.3.3 snapshots
configured with GAS 2.15. Both authenticate 61 relocation sites and 28
literal bytes. The previous selected checkpoint was 461/911.

The original dispatcher is recovered by using a switch with explicit
invalid value `-1` sharing the default exit (`case -1: default: break;`),
with the identifier, array and member cases in their normal source order.
This preserves the existing recursive binder and scoped diagnostic-stack
ownership. The compiler now chooses the original push/pop prologue,
0x5c-byte frame, branch order and alignment, including the exception
cleanup landing blocks. No branch-frequency hint is needed.

Historical flags: `-O2 -frename-registers`. The original exact-size
candidate was found in the `tmp/vuc-agent35/lval-switch-return.py` trial
18. It was independently rebuilt from the formatted tracked source
`src/BindASTLValRecoveredOwner.cpp` by the strict candidate suite. No
instruction patching, manual alignment padding, forced registers or
matcher changes were used.

Earlier controls recovered an instruction-equivalent 900-byte body with
some alignment gaps missing, and a 907-byte body with different gaps.
Non-power-of-two alignment controls did not resolve them. GCC 3.3.3's
`compute_alignments()` and `expensive_function_p()` depend on estimated
block frequencies; explicit invalid/default sharing recovers the original
branch structure rather than manually choosing padding. FoldExpr
constructor, shared-owner and inline-accessor experiments did not improve
its authenticated 197/410 checkpoint.

The exact lvalue source remains a separate match-only owner until the
complete Binder translation unit can be reconciled without regressions.
The legacy selected partial recipe and its floor remain protected for
that distinct compiler configuration; combined coverage counts the exact
identity only once. Local scratch trial sources and result logs are under
`tmp/vuc-agent35/`.

Current inventory: 276 source-exact functions (71,007 bytes), six
runtime-exact functions (234 bytes), 282/298 exact bodies total, ten
selected partials (3,016/30,547 bytes), and six unresolved functions.
No whole-ELF match is claimed.
