# AST expression and lvalue binding — 2026-11-24

## Bind(ASTExpr*, SymbolTable&) — exact

Original symbol `_Z4BindP7ASTExprR11SymbolTable` at `0x0804b830`, 959 bytes.
The accepted C++03 owner `vuc/src/BindASTExpr.cpp` reproduces all 959 bytes,
58 authenticated relocations, the original six-entry (24-byte) switch
table at `0x080723a0`, and the reference to the original 12-byte
`matchStack` BSS object at `0x0808abe4`. Both historical January 25 and
December 6 compiler snapshots produce the exact result.

The original ASTExpr discriminator at offset 8 has values -1 through 4.
Binary and unary cases recurse into their children; a constant expression
enters and leaves the diagnostic context; lvalues and function calls delegate
to their specific Bind overloads. Each nonempty case owns a scoped node
guard, which pushes to the shared diagnostic stack and pops on normal and
exceptional exit. The original stack has a length, capacity and node pointer
array; growth doubles the capacity (initially 16), copies the existing
entries and restores the length. No old-storage release occurs in this
function. These are provisional source-level layouts, not authenticated
complete original headers.

| Experiment | Compilations | Result |
| --- | ---: | --- |
| Initial stack/guard variants | 72 | 991-byte baseline; 962-byte postincrement version |
| Separate Resize and Add methods | 60 | 957 bytes; all six table destinations recovered |
| Scoped normal and exceptional cleanup | 52 | **959/959**, both historical snapshots |
| Independent branch-probability controls | 42 | No improvement on accepted source |

The final source-level change places the function-call case's return outside
the lifetime of the scoped node guard, instead of returning or breaking from
inside its scope. GCC then duplicates the final normal cleanup and shares
the appropriate exception landing paths. This preserves all original node
push/pop and recursion semantics. No instruction bytes, artificial padding,
or forced registers were inserted.

Reproduce:

```sh
/tmp/vuc-binutils215/g++-jan25-as215 -O2 -frename-registers \
    -c vuc/src/BindASTExpr.cpp -o /tmp/vuc-bind-ast-expr.o
python3 vuc/scripts/match_probe.py --object /tmp/vuc-bind-ast-expr.o \
    --config vuc/config/bind_ast_expr_exact_nov24.json
```

## Bind(ASTLValExpr*, SymbolTable&) — experimental

Original symbol `_Z4BindP11ASTLValExprR11SymbolTable` at `0x0804bbf0`,
911 bytes. The lvalue discriminator at offset 28 identifies an identifier,
array subscript or vector member. The entry at offset 32 is the bound symbol
table entry. Identifier lookup uses the supplied symbol table and reports
an undefined symbol with the current diagnostic node's line number.
The array path binds its base and index; the member path uses the original
`float4MemSymbols` scope for its member. Both recursive paths store the
resolved symbol pointer.

The selected provisional source `vuc/probes/BindASTLValPartialNov24.cpp`
authenticates **449/911** original-offset bytes with all 61 code
relocations and 28 literal bytes. The original matchStack, error flag,
float4MemSymbols and currFileName objects are verified against their
ELF sections. The unresolved register-saving prologue and block alignment
still displace significant parts of the recursive branches.

| Experiment | Compilations | Best authenticated score |
| --- | ---: | ---: |
| Stack growth and lifetime | 72 | 184/911 |
| Nested discriminator dispatch | 66 | 263/911 |
| Outer null guard and jump alignment | 64 | 449/911 |
| Transfer of exact expression Resize method | 48 | 449/911 |
| Branch frequency controls | 48 | 449/911 |

Reproduce:

```sh
/tmp/vuc-binutils215/g++-jan25-as215 -O2 -frename-registers -falign-jumps=1 \
    -c vuc/probes/BindASTLValPartialNov24.cpp -o /tmp/vuc-bind-ast-lval.o
python3 vuc/scripts/match_probe.py --object /tmp/vuc-bind-ast-lval.o \
    --config vuc/config/bind_ast_lval_partial_nov24.json
```

The nine evaluate_bind_{expr,lval}*_nov24.py scripts preserve the
524 compilation controls in this investigation. Reuse the authentic shared
Resize/Add/Pop semantics when investigating other binder or printer owners.
The lvalue owner remains experimental; it is not part of the exact manifest.

## Regression validation

- Historical exact-candidate suite: 214/214 functions and 19,311/19,311 bytes.
- Partial checkpoints: 34/35 authenticated original-length candidates,
  7,913/12,606 matching bytes, no regression failures. Only the new lvalue
  checkpoint was added to the authenticated floors.
- Python unit tests: 211 passed. Native CMake/CTest: 14/14 passed.
- No whole-executable score is available; VUC remains an object library.
