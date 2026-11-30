# Canonize_FoldExpr — byte-exact closure (2026-11-30)

## Accepted source and verification

Original `_Z17Canonize_FoldExprPN2IR9Expr_DataE`, 0x080502c0, extent 410 bytes. The protected 227/410 checkpoint is promoted to exact after reproducing **410/410** with both Jan25 and Dec06 GCC 3.3.3 GAS-configured snapshots and the archived period compiler. All 20 instruction relocations and the 31-byte error-message literal agree. The earlier partial recipe and 420-byte structural probe remain available for research.

- Source: `vuc/src/CanonizeFoldRecoveredOwner.cpp`.
- Manifest: `vuc/config/canonize_fold_exact_nov30.json`.
- Flags: `-O2 -frename-registers -finline-functions -falign-jumps=1`.
- Three real predecessor conversion definitions (`ConvVal` float/int/unsigned) independently reproduce 51/60/60 bytes each, with two relocations per function, on both configured compilers.
- Five original LSDA call-site records and their entire 31-byte encoding match on all three historical compilers. The records are `(47,54,0,0)`, `(129,5,405,0)`, `(141,174,0,0)`, `(343,5,387,0)`, `(355,50,0,0)`.
- The new owner deliberately overlaps already accepted ConvVal/reducer definitions. It is historical-match-only in CMake pending consolidation into one original compilation/link unit. It is not a new whole-ELF link claim.

## Why the final source works

The prior 420-byte control recovered the complete 327-byte literal/binary/cleanup tail, shifted by ten bytes, but its explicit invalid cases introduced two redundant dispatch comparisons. Real preceding numeric conversion definitions recover EAX instead of EDI for error-message setup. Merely deleting the extra cases yields a 405-byte body: GCC chooses a register for the literal-name lifetime instead of the original stack spill. The global allocation dumps have identical pseudo-register conflict sets, but different allocation priorities (two cases: `58 132 59 62 112 73 ...`; four cases: `58 132 59 62 73 112 ...`). In particular, pseudo 112's memory cost drops from 1884 to 682 with the extra dispatch cases. This isolates branch-frequency-dependent register allocation, rather than a wrong IR memory layout, as the remaining issue.

The breakthrough is a real validity test for the two legal child kinds, with a branch prediction hint. It produces the original dispatch without redundant emitted comparisons when the failure path explicitly exits to the existing error handler:

```cpp
if (!__builtin_expect(child->kind == 5 || child->kind == 7, 0))
    goto illegal;
switch (child->kind) {
    // original case 5 and 7 operations
}
```

This is ordinary source-level control flow and a supported historical GCC hint, not a reconstruction of verified original source spelling. No inline assembly, hard-register assignment, invented padding, patched binary, altered compiler or relaxed acceptance. January's nested positive guard (validation-guard trial 8) reached 410/410 first, but December emitted 415 bytes: January's second CSE pass reduces 14 jump insns to 12, whereas December retains 14. The compound hint also has different effects on predicted frequencies. Early error exit (dual-guard trial 77) recovers the exact output in both. Independent equivalent forms also match both full-header builds: a conditional-expression guard with a direct error return (dual-fast-corrected trial 17) and individually annotated inequality conditions (split-guard trial 15). The simpler early exit is selected.

## Search and reproducibility

This third focused round ran approximately 13:42–14:00 CET before dual exact closure. It tested dispatch joins, genuine conversion and full recovered owner context, error-path merging, read-only predicate contracts, literal/parent constructor contracts, branch prediction and validation-guard spellings. The recorded trial ledger contains 3,844 rows across 13 families (including duplicate emitted code, compile failures, rejected extents, and a misdirected fast-screen run corrected before final validation). Nineteen rows completed a strict comparison; three separate source forms reproduced exact on both configurations. Search generators and logs are under `tmp/vuc-agent74/`; independent object artifacts are in `/tmp/vuc-nov30-fold3/` in the historical guest. Prior rounds' 4,736 and 7,350 rows are documented in the two earlier fold research notes.

The canonical source exact recipe is independent of the trial scripts. Reproduce through `match_candidates.py` with the configured exact manifest, or compile the source with the flags above and run `match_probe.py` using the exact function manifest. The archived period compiler was directly verified for this new function only; its full regression suite was not rerun.

| Trial family | Rows | Strict comparisons | Best observed score |
| --- | ---: | ---: | ---: |
| branch-likelihood | 601 | 0 | — |
| conv-context | 444 | 0 | — |
| dispatch-flow | 557 | 12 | 197 |
| dual-fast | 12 | 2 | 410 |
| dual-fast-corrected | 18 | 2 | 410 |
| dual-guard | 78 | 1 | 410 |
| invalid-paths | 505 | 0 | — |
| likelihood-if | 726 | 0 | — |
| literal-contract | 428 | 0 | — |
| owner-probe | 53 | 0 | — |
| predicate-contract | 397 | 0 | — |
| split-guard | 16 | 1 | 410 |
| validation-guard | 9 | 1 | 410 |
| **Total** | **3844** | **19** | **410** |

## Regression and coverage

Both full configured exact suites pass 56/56 (49,573/49,573 bytes). Both configured partial suites pass 15/15 (11,121/37,674 bytes), zero regressions. 251/251 Python tests and 14/14 CTest checks pass; native CMake build passes. New inventory: 280 source-exact functions (79,337 instruction bytes), six independently verified runtime bodies (234 bytes), 286/298 exact bodies (79,571 bytes), 12 experimental functions, seven strict partials (2,880/28,336 bytes), five size-independent regions (8,875/55,568 bytes), zero unresolved. No complete linked ELF yet.
