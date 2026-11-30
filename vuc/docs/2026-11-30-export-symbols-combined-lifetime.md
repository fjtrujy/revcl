# November 30: ExportSymbols original list receivers and combined declaration lifetime

The original function at 0x08070340 is 4583 bytes. The protected strict
checkpoint remains 567/4583. These two source probes are **diagnostics only**:
no coverage, production recipe, or linked ELF score is changed.

## Recovered list ownership

Starting from `ExportSymbolsVariableLifetimeNov30.cpp` (4557 bytes), use
inline `ASTNodeList<T>::Length()` and `At(int)` returning a genuine reference
into the list. Call both methods on the actual module member. A named list
pointer is unnecessary: removing the unused aliases from the first winning
trial preserves its output. The original loop keeps the module receiver for
length and the embedded list receiver for entries. The two addresses are
now retained in exactly the original stack slots -0x604 and -0x608. Both
separate writer-arm experiments and mixed pointer/reference forms that did
not use the two accessors failed to reproduce this combination.

`probes/ExportSymbolsListReceiverNov30.cpp` has extent 4573 (10 short),
original 0x60c frame, 3163 mapped non-padding bytes, 1175/1222 first bytes
and 877/922 variable-loop bytes at original offsets. The function declaration
pointer still spills in this seed.

## Combined declaration lifetime

Keep the same list methods and bind the actual declaration entry by const
reference, then construct the scope guard from the derived function pointer:

```cpp
for (int i = 0; i < module->declarations.Length(); ++i) {
    ASTDecl *const &d = module->declarations.At(i);
    if (d) switch (d->kind) {
    case -1: break;
    case 3: {
        ASTFunctionDecl *f = static_cast<ASTFunctionDecl *>(d);
        ScopedNode scope(f);
        // Existing export body.
        break;
    }
    }
}
```

`probes/ExportSymbolsCombinedLifetimeNov30.cpp` retains both list slots,
original frame, and the function node in EBX through match-stack insertion
and its subsequent signature loads. It restores the original second dispatch
extent and makes its normal-cleanup successor and function-entry label
coincide at +0x51f and +0x5db. Verified original-offset regions include
+0x12c..+0x1f7 (203/203), +0x4f6..+0x51f (41/41), +0x5db..+0x656
(123/123), and +0x66e..+0x6aa (60/60). The ranges are half-open and report
byte equality, not independent callable functions or accepted regions.

## Reproduction

All three original historical configurations (Jan25 and Dec06 configured
snapshots with GAS 2.15, and recovered period GCC 3.3.3/GAS 2.14.90.0.7)
produce identical relocated code per candidate with the existing
`-O2 -frename-registers -finline-limit=1000` flags. No alignment changes,
forced registers, assembly, fabricated addresses or scorer changes were used.
All 258 text relocations and 30 MLTempString constructors are retained. The
separate Type name table at 0x08077b60 is 28/28, including seven authenticated
string-pointer relocations, in both candidates on every compiler.

| Diagnostic | Extent | Mapped / 4574 | Rejected transfer bytes | Original-offset prefix / 1222 | Overlap at original offsets / 4583 |
| --- | ---: | ---: | ---: | ---: | ---: |
| Prior Type/list owner | 4609 | 3474 | 99 | — | — |
| Prior declaration reference owner | 4641 | 3517 | 97 | — | — |
| Prior variable lifetime owner | 4557 | 3156 | 116 | — | — |
| List receiver | 4573 | 3163 | 127 | 1175 | 1357 |
| Combined lifetime | 4621 | 4056 | 46 | 1158 | 3166 |

The unequal-length strict matcher rejects both new candidates, so the
original-length 567-byte protected floor is unchanged. The overlap count is
only a diagnostic, including possible matches at wrong instruction boundaries;
the mapped instruction count separately validates complete instruction
encodings and transfer targets. Neither is strict coverage. Source/manifest
pairs use `export_symbols_list_receiver_*_nov30.json` and
`export_symbols_combined_lifetime_*_nov30.json`. Local trial generators,
ledger, source and object hashes and three-compiler audit reports are in
`tmp/vuc-agent88/results/`. There were 122 generated trials in four families,
including repeated emitted code and rejected extents.

## Remaining obstacle

The best candidate is 38 bytes too long. Real stack capacity-before-length
ordering, separate Resize overload, parameter count and Type lifetimes,
ofstream construction and return forms were tried; no original-length
candidate resulted. The 4621 seed's first function-scope push and formatter
are now aligned at original offsets; residual register renaming, normal
stream cleanup, vector receiver scheduling, duplicated exception cleanup
and late block layout remain. The unwinding tail is the largest structural
extent discrepancy (extra inlined stream-buffer teardown and reordered scope
pop). Recover real scope/stream owner and cleanup control flow before
compiler alignment controls. Preserve the 4573 seed independently for its
stronger original-offset variable prefix. Full linked ELF and previously
exact-function/data/LSDA preservation were not remeasured, because no selected
production recipe was changed.

The host unit suite passed all 254 tests. The guest suite encountered a
missing Git executable in one test; this was verified on the host instead.
