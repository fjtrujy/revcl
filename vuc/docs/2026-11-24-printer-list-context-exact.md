# Lvalue printer and list translation — exact source-unit contexts

Three previously authenticated near-exact functions now reproduce their
entire original instruction sequences with both GAS-configured GCC 3.3.3
source snapshots (20040125 and 20031206).

| Function | Original address | Previous | Exact | Relocations | Literal bytes |
| --- | --- | ---: | ---: | ---: | ---: |
| Print(ASTLValExpr*, std::ostream&) | 0x0805c4f0 | 759 | 765 | 46 | 13 |
| Translate(ASTNodeList<ASTExpr*>&) | 0x0806ae20 | 246 | 256 | 2 | 0 |
| Translate(ASTNodeList<ASTStmt*>&) | 0x0806ada0 | 116 | 119 | 3 | 0 |

The lvalue printer reproduces the original register choices when compiled
after the genuine expression printer. The selected reduced context
contains only these two definitions, with `-O2 -frename-registers
-ffunction-sections`. All referenced literals authenticate, including
the two strings contributed by the expression printer. The expression
printer itself is not accepted by this recipe. Keep the lvalue owner
match-only to avoid overlapping native object definitions.

The expression-list translator is exact after the provisional original
type translator, with the real list Resize storing capacity before
length. The statement-list translator is exact after the provisional
call-metadata translator; the original separate stores survive ordinary
`-O2 -frename-registers` without disabling cross-jumping. These contexts
are retained in separate native object units. The type and call-metadata
predecessors remain provisional and are not counted as exact. The
separate older probes and their historical verification recipes remain
available as evidence.

The experimental matrix varied real function ordering, the genuine
list Resize store order, and compiler inlining/section controls. Combining
both translator predecessors did not reproduce both list functions
simultaneously; retaining the two reduced contexts avoids claiming an
authenticated unified translation unit. The script diagnostic, arena
cleanup and other AST printers remain independent targets.

The strict selected manifests are
`print_ast_lval_gas_configured_exact_nov24.json`,
`translate_expr_list_gas_configured_exact_nov24.json`, and
`translate_stmt_list_gas_configured_exact_nov24.json`. No compiler,
comparator or canonical-reference modifications were needed.

Combined inventory: 234/298 exact functions (24,766 instruction bytes),
26 authenticated partials (12,476/15,891 bytes), 38 unresolved symbols.
The previous legacy 214-function suite also passed its complete rerun
(19,311/19,311 bytes) before this batch. Whole-executable equivalence
remains unverified.
