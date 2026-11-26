# Statement binder exact closure and declaration binder improvement

The shared diagnostic list interface recovered in the exact function-call
binder was applied to the two statement binding diagnostics. The original
compiler generates a decrement followed by an indexed load when the
source uses `matchStack[matchStack.Size()-1]`, with the nonconst
reference-returning `operator[](int)` and `Size() const`. The preceding
3095/3119-byte source accessed raw fields, which folded the decrement
into an addressing displacement and changed the nearby scheduling.

| Function | Original | Previous | Current | Relocations | Literals | Jump table |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Bind(ASTStmt*, SymbolTable&) | 3119 | 3095 | 3119 | 180 | 29 | 44 |
| Bind(ASTDecl*, SymbolTable&) | 2726 | 2508 | 2544 | 142 | 42 | 20 |

Both configured historical GCC 3.3.3 snapshots reproduce these results
with `-O2 -frename-registers`. The exact statement binder is now
`src/BindASTStmt.cpp` and the stronger declaration candidate is
`probes/BindASTDeclAccessNov26.cpp`. The earlier probes and the historical
statement partial manifest remain as evidence; the active statement
identity has moved from the configured partial suite into the exact
suite. No comparison relaxation, forced registers or assembly were used.

The declaration improvement removes 36 differences in three diagnostic
blocks. The remaining 182 differing bytes include stack growth/call
scheduling and type/register-name temporary lifetimes. Those are not
accepted as exact. The same source-level accessor in Check(ASTStmt*)
does not alone resolve its two one-byte-early jump destinations.

The exact statement binder can be compiled as an independent portable
CMake object. This is not a proof of complete AST ABI compatibility or
whole-executable linkage.

The independent `GetLast()` implementation with a local index and explicit
pre-decrement also reaches 3119/3119 on the January compiler. The selected
accessor version follows the already recovered call binder interface.

Completed source trials in the guest (scratch drivers under `tmp/`, raw
results in corresponding hyphenated directories under `/tmp`):

| Driver | Successful compiles | Best result |
| --- | ---: | --- |
| `vuc_bind_stmt_last_access_nov26n.py` | 12 | 3119/3119 |
| `vuc_bind_stmt_shared_list_nov26n.py` | 1 | 3119/3119 |
| `vuc_bind_decl_access_nov26n.py` | 30 | 2544/2726 |
| `vuc_bind_decl_name_owner_nov26n.py` | 5 | 2544/2726 |
| `vuc_stmt_checked_list_access_nov26n.py` | 23 | No authenticated partial |

Only completed trials are counted; some grids were stopped after their
initial results. The accepted sources were separately rebuilt with both
compiler snapshots. All 225 unit tests and the native VUC object build
pass. The combined inventory contains 254 exact source functions and six
runtime bodies, 32 protected partials (27143/59458 bytes), and six
unresolved symbols. Whole-executable acceptance is still unavailable.
Both full configured exact suites pass all 40 functions (22785/22785
instruction bytes); the updated configured partial checkpoint suite
passes with no regression. The generated inventory was rendered from
actual partial verification reports, not from manually edited totals.
