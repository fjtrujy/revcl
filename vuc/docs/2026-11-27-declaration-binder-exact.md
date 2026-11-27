# November 27 — declaration binder exact through shared owner

`Bind(ASTDecl*, SymbolTable&)` at `0x0804bf80` now reproduces all
**2726/2726** original instruction bytes (previously 2700/2726).
The selected match-only source is `src/BindASTDeclRecoveredOwner.cpp`;
`config/bind_ast_decl_exact_nov27.json` uses
`-O2 -frename-registers -ffunction-sections`. Both configured historical
GCC 3.3.3 snapshots authenticate 142 relocations, 119 shared literal bytes
and 88 shared jump-table bytes. The latter covers all 22 entries in the
statement, expression and declaration switch tables, not just the five
entries of the declaration switch. No comparator changes, forced registers,
inline assembly, artificial padding or compiler modifications were used.

## Why the compilation unit matters

The 2700-byte checkpoint had just 26 mismatches at offsets
0x935–0x94d and 0x94f (decimal 2357–2381 and 2383). The standalone
candidate's vector address and empty-string argument both use EAX, so
scheduling the string address is delayed until the vector-address spill.
The original loads the empty string into ECX, enabling overlap with the
vector initialization. The function bodies before the declaration binder
in original address order are:

| Address | Function | Shared-owner result |
| --- | --- | --- |
| 0x0804aad0 | Bind(ASTFunCall*, SymbolTable&) | 304/304 |
| 0x0804ac00 | Bind(ASTStmt*, SymbolTable&) | 3119/3119 |
| 0x0804b830 | Bind(ASTExpr*, SymbolTable&) | 959/959 |
| 0x0804bbf0 | Bind(ASTLValExpr*, SymbolTable&) | 915-byte emission; original 911; provisional |
| 0x0804bf80 | Bind(ASTDecl*, SymbolTable&) | 2726/2726 |

Reusing the recovered real bodies in this order closed the last 26 bytes
without changing the declaration binder's algorithm. A smaller unit with
only the statement binder retained its exact 3119-byte body but lowered
the declaration score to 2642. The complete shared unit is necessary for
this observed reconstruction; it is not proof of the original source
spelling or of the complete original compilation unit. The lvalue body
is not promoted, and its independent 461/911 checkpoint remains in use.
The three previously accepted binder manifests remain independently selected.

RTL evidence: the standalone and combined declaration renamer dumps both
have 101 earlier renames and identical last-use ticks immediately before
basic block 152. However, the standalone peephole creates the literal chain
in EDX and zero-argument chain in ECX, while the combined version creates
both in EAX. The renamer then selects ECX for the literal, EDX for the zero
argument and register-name address, and EAX for the vector address, allowing
the correct scheduling. GCC 3.3.3 `recog.c:peep2_find_free_register` uses a
static rotating `search_ofs`, whereas `regrename.c:regrename_optimize` resets
its tick array per function. This explains how real preceding function
emission can change scratch-register choices even when source for the target
function is unchanged. Do not modify the compiler or invent dummy functions
to alter that state.

## Experiment ledger

194 recorded trial rows across source/optimization families, including
rejected, repeated and interrupted trials (not unique successful builds):

| Experiment | Recorded rows | Best strict score |
| --- | ---: | --- |
| Return-entry constructor overloads | 48 | 2700 |
| Default string and allocator contract | 38 | 2700 |
| Nested register-name wrapper | 27 | 2700 |
| Optimization pass controls | 26 | 2700 |
| Historical CPU scheduling controls | 22 | 2700 |
| Statement/declaration owner context | 18 | 2642 (rescored subset) |
| Return binding helper ownership | 12 | 2700 |
| Inline policy | 2 | 2700 |
| Full binder owner in original order | 1 | 2726 |

Guest scratch reports `/tmp/vuc-bind-decl-*-agent4/results.json` and source
harnesses `tmp/vuc_bind_decl_*agent4.py`. Winning trial:
`/tmp/vuc-bind-decl-full-owner-fixed-agent4/0.cpp` (shape [15,0,0]).
Fresh promoted-source objects `/tmp/vuc-binder-exact-agent4-{jan25,dec06}.o`
independently reproduce 2726/2726. RTL dumps are in
`/tmp/vuc-binder-{rtl,combined-rtl}-agent4/`.

Net gain in this iteration: 26 matching bytes, one exact function.
Total: 262 source-exact functions (55,243 instruction bytes), six runtime
bodies (234 bytes), 268 exact bodies (55,477 bytes), 24 partials and six
unresolved. Whole-executable equality remains pending.

## Final regression validation

- January and December configured exact suites: 48/48 each, 35932/35932 bytes.
- Both configured partial suites: 20/20 each, 14668/44119 bytes, zero regressions.
- Both fresh shared objects reproduce the three already exact sibling binders.
- All 227 VUC unit tests and the native macOS VUC object build/manifest test pass.
- Generated inventory: 16206/46311 authenticated partial bytes.
- No legacy manifest/source changes; the legacy partial report was reused for
  inventory generation. All changes remain local and unpushed.
