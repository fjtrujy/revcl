# Statement checker byte-exact closure (2026-11-30)

`Check(ASTStmt*)` at `0x08062470` is now **6119/6119 byte-exact**, using the
original `-O2 -frename-registers` recipe on both GAS-configured historical
GCC 3.3.3 snapshots (Jan25 and Dec06). The focused campaign began at 11:23 CET;
the exact result was found at approximately 11:36 CET, before the requested
30-minute search limit. All exploratory sweeps were stopped after success.

## Why the last 14 bytes differed

The prior 6105/6119 checkpoint already matched every control-flow destination,
all literals and the Type name table. The remaining bytes were at decimal
function-relative offsets 938, 939, 941, 943–949, 1005, 1006, 1012, 1013.

1. Declaring the independently reconstructed read-only
   `Type::IsAssignable(const Type &, bool) const` with `__attribute__((pure))`
   changes the historical compiler's argument setup, recovering ten bytes.
   The intermediate source and data manifests are retained under
   `CheckASTStmtPureAssignableNov30.cpp` and
   `check_ast_stmt_pure_assignable_*_nov30.json` (6115/6119 on both compilers).
   This is a valid source contract inferred from the already exact
   `TypeAssignable.cpp`, not proof of the original header spelling.
2. Replacing the local merged-flags accumulator with explicit `if/else`
   assignments to `flags` changes the historical compiler's address
   propagation. The final two stores use the original `[edi+4]` and `[edi+12]`
   addressing instead of direct frame-relative encodings. This recovers the
   remaining four bytes. The arithmetic and independent field assignments
   are unchanged. Trial 12 of `stmt_merge_flags.py`, shape `(2,0,0)`, first
   reproduced the complete original function.

The accepted source is `vuc/src/CheckASTStmtRecoveredOwner.cpp`. It remains a
historical match-only owner until the shared semantic checker translation unit
is reconstructed. The unchanged exact gate authenticates all 360 instruction
relocations, 158 literal bytes, the 40-byte dispatch table (10 entries), and
the 28-byte Type name pointer table through its separate data manifest. Both
compilers also reproduce all 17 LSDA call-site records, including the serialized
header and call-site bytes. No inline assembly, compiler modification, forced
hardware registers, artificial padding, or relaxation of the matcher was used.

## Search ledger

| Family | Recorded trials | Strict-valid | Best strict score |
| --- | ---: | ---: | ---: |
| Initial Merge factory and purity controls | 81 | 14 | 6115 |
| Initial assignment ownership and neighbor context | 41 | 16 | 6105 |
| Pure-baseline result factories and copy contracts | 78 | 12 | 6115 |
| Pure-baseline assignment ownership and context | 69 | 36 | 6115 |
| Merge member order and Boolean evaluation | 38 | 38 | 6115 |
| Explicit flags-assignment forms | 13 | 10 | 6119 |
| **Total** | **320** | **126** | **6119** |

These counts include interrupted grids and unsuccessful compiles or strict
rejections. The first context sweep contained a mechanical replacement typo
in its optional neighboring `IsAssignable` definition; the pure-baseline
follow-up corrected it. A changed literal layout or displaced dispatch entry
was rejected rather than scored as a protected partial. The baseline RTL dumps,
trial scripts, complete ledgers and independent reports remain in
`tmp/vuc-agent70/` and `/tmp/vuc-nov30-stmt/` in the historical guest.

## Integration

`check_ast_stmt_exact_nov30.json` and its source-bound Type name data manifest
are added to the configured exact gate. The promoted identity is removed from
the active partial suite to avoid double counting. The previous partial and
region recipes remain available for reproducing historical evidence.
The inventory now contains 278 source-exact functions (78477 bytes), six
runtime-exact bodies (234 bytes), and 14 experimental functions. Nine selected
strict partials match 3536/29196 bytes and five regional experiments match
8875/55568 bytes. The whole linked executable remains unreconstructed.

The purity and explicit assignment contracts should inform `Check(ASTExpr*)`
and `CheckActualParamList`; test them independently rather than replacing
existing checkpoints without evidence. The nearest remaining strict partial is
`BindInlineAsm` at 430/450.
