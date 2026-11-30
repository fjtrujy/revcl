# Canonize_FoldExpr: focused pointer ownership and control-flow search (2026-11-30)

## Accepted checkpoint

`Canonize_FoldExpr(IR::Expr_Data*)`, at `0x080502c0`, has a 410-byte original extent. The selected candidate improves from 226 to 227/410 original-offset bytes (55.37%), gaining byte offset 294 (`0x126`) without losing any previously matching offsets. It is not exact. The same candidate independently reproduces 227/410 with the Jan25 and Dec06 GAS-configured snapshots, authenticating 20 relocations and the 31-byte error-message literal. The archived period compiler instead yields 225/410; it is not the selected checkpoint.

Source: `vuc/probes/CanonizeFoldPointerOwnerNov30.cpp`. Manifest: `vuc/config/canonize_fold_pointer_owner_partial_nov30.json`. Flags unchanged: `-O2 -fno-rename-registers -finline-functions -falign-jumps=1`. Trial 135 in `pointer-owner` wraps the five genuine IR pointer members in same-size C++ `Ref<T>` handles, providing ordinary construction, conversion, access and assignment. This is a match-only layout hypothesis, not proof of the original header or ownership semantics. No inline assembly, hard-register assignment, artificial padding, compiler modifications or relaxed matcher acceptance.

## Strong diagnostic lead

`local-owner/139.cpp` (parameters `[0,1,1,0,3,0,2]`) uses an ordinary local `LiteralCopy` wrapper, early left-name reference and `-O2 -frename-registers -finline-functions -falign-jumps=1 -fno-cse-skip-blocks`. Both full-header compiler builds emit 429 bytes. It places the binary pointer in EDI and folded right operand in EBX and closely reproduces the binary folding instructions. However, the literal arm starts at `+0x58` instead of `+0x53` and the binary arm at `+0xaf` instead of `+0xaa`. The redundant dispatch compare costs five bytes. The separately generated exception-cleanup sequence adds another 14 bytes compared with the original shared cleanup tail. Error-string setup and literal constructor argument registers also differ. This is a useful diagnostic, **not** an accepted byte score. The normalized instruction-sequence ranking ignores branch/call targets and must not be used as a matching-byte measure.

Constructor-refinement trial 74 ranks higher in that diagnostic but introduces base-vtable relocation writes through a nontrivial destructor, absent in the original; reject it. Do not select candidates on normalized ranking alone.

## Next focused approach

1. Start from the 429-byte structural control and the previous 412-byte shared-child control, not an unrestricted flag grid.
2. Recover the exact two-way child dispatch and retain the original literal name spill (`[ebp-0x2c]`) and binary EDI/right EBX lifetime simultaneously.
3. Study the historical compiler RTL for the two allocation cleanup landing pads. Recover the genuine source lifetime that shares the `operator delete` / `_Unwind_Resume` tail, without introducing base-vtable stores.
4. Reconcile real IR class declarations with exact neighboring reducer/translation owners before broader unit reconstruction. Keep original-length, relocation and literal gates unchanged.

## Regression verification

Both configured partial suites retain all 16 original-length authenticated experiments (11,348/38,084 bytes in those suites); zero regressions. All 250 Python unit tests pass. No exact function was changed or promoted; the complete exact and archived suites were not rerun. The selected inventory remains 285/298 exact bodies including runtime, 13 experimental functions and zero unresolved. The eight selected original-length partials total 3,107/28,746 bytes. No whole-ELF score is available.

## Search ledger

Focused session approximately 12:26–12:56 CET (30 minutes). Recorded trial rows include compilation errors, extent mismatches, repeated emitted code and relocation rejections. Some fast screens used minimal stream declarations; improvements were rebuilt with the actual header before acceptance. The strict-valid column counts successfully compared trials, not distinct code sequences.

| Family | Trial rows | Strict-valid | Best strict score |
| --- | ---: | ---: | ---: |
| compiler-controls | 81 | 43 | 226 |
| compiler-fast | 581 | 111 | 227 |
| ctor-refine | 305 | 38 | 226 |
| enum-dispatch | 871 | 17 | 226 |
| factory-scope | 101 | 8 | 226 |
| flow-beam | 701 | 89 | 226 |
| local-owner | 651 | 6 | 211 |
| name-owner | 121 | 15 | 226 |
| period-recheck | 46 | 3 | 225 |
| pointer-owner | 136 | 34 | 227 |
| predicate-owner | 101 | 0 | — |
| shared-locals | 588 | 0 | — |
| structural-refine | 364 | 37 | 203 |
| unit-context | 18 | 0 | — |
| unit-context-fixed | 71 | 7 | 226 |
| **Total** | **4736** | **408** | **227** |

Trial generators are preserved in `tmp/vuc-agent72/fold_*.py`; complete trial ledgers and representative sources/disassembly in `tmp/vuc-agent72/results/`. Raw objects and additional diagnostic artifacts remain in the historical guest under `/tmp/vuc-nov30-fold/`.
