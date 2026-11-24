# AST printer recovery (2026-11-24)

The recovered AST binding stack and scope handling provide a source-level
foundation for three additional original printer functions. These candidates
remain experimental: none is accepted into the exact function manifest.

| Function | Address | Original bytes | Matching bytes | Code relocations | Literal section bytes | Jump table bytes |
|---|---|---:|---:|---:|---:|---:|
| Print(ASTExpr*, ostream&) | 0x0805c0a0 | 1089 | 1081 | 70 | 16 | 24 |
| Print(ASTDecl*, ostream&) | 0x0805c7f0 | 844 | 833 | 53 | 8 | 20 |
| Print(ASTLValExpr*, ostream&) | 0x0805c4f0 | 765 | 759 | 46 | 6 | 0 |

The expression printer initially matched 1031 bytes. Defining the genuine
ASTFunCall printer before it and enabling historical GCC function inlining
improves the score to 1081 with both January 25 and December 6 snapshots.
The remaining offsets are 967, 973, 985, 993, 1000, 1003, 1014 and 1020,
in the inlined function-call arm. The selected source is
PrintASTExprPartialNov24.cpp, compiled with -O2 -frename-registers
-finline-functions.

The declaration printer reproduces the five-entry dispatch table and the
function-name, parameter-list and body printing paths. Its remaining offsets
are 559, 565, 646, 655, 658, 713, 719, 796, 808, 828 and 831.
The lvalue printer reaches the original size with an explicit invalid-kind
case and a return outside the identifier scope guard. The six remaining
offsets (239, 245, 257, 260, 264, 267) are in the member-printing path.
Both use -O2 -frename-registers.

## Strict mixed read-only data authentication

Historical GCC can emit string literals, natural alignment bytes and
relocated switch destinations in one .rodata section. The verifier now
accepts an explicitly offset switch table in a literal-mapped section only
after authenticating every R_386_32 table entry against the original
function's destinations. The complement must have complete disjoint
literal mappings; overlaps, gaps, incorrect destinations and incorrect
literal bytes are rejected. The ordinary table-only and literal-only
contracts remain intact. The alignment bytes in these manifests are
checked against the original zero alignment bytes preceding the statement
printer table; none is inserted into source or ignored during comparison.
The partial regression baseline also preserves authenticated table sizes.

## Reproduction

The eight evaluate_print_*_nov24.py scripts in vuc/probes record
source ownership, case ordering, lifetime, resize and scope-cleanup
controls against the historical compiler. All 505 matrix compilations
completed; none improved the selected byte floors beyond the results above. Their scratch results are under
/tmp/vuc-print-*-nov24 in the Linux oracle. The selected manifests are
print_ast_expr_partial_nov24.json, print_ast_decl_partial_nov24.json and
print_ast_lval_partial_nov24.json. Run match_partial_checkpoints.py with
the historical wrapper to reproduce the authenticated byte floors.

Together these three functions contribute 2673 of 2698 original instruction
bytes. The remaining 25 bytes are not counted as matched, and the exact
function count is unchanged. This is not whole-executable equivalence.

## Regression results

- Historical exact gate: 214/214 functions, 19311/19311 instruction bytes.
- Partial gate: 37/38 authenticated candidates, 10586/15304 instruction
  bytes in those candidates, no regression failures.
- Python unit tests: 213 passed.
- Native macOS CMake build and CTest: 14/14 passed.
