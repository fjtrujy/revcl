# GAS-configured SymbolTable source-unit recovery

The separately configured January 25 GCC 3.3.3 candidate now verifies two
additional original functions from the existing `vuc/src/SymbolTableUnit.cpp`
with ordinary `-O2 -frename-registers`:

| Original address | Function | Exact bytes | Relocations |
| --- | --- | ---: | ---: |
| 0x0806a840 | std::__uninitialized_copy_aux<ScopeIterator, ScopeIterator> | 149/149 | 6 |
| 0x0806a330 | SymbolTable::Enter | 185/185 | 5 |

The iterator helper is emitted naturally by the real vector owner. The
isolated iterator instantiation also matches. SymbolTable::Enter's older
experimental source uses a distinct provisional node type and casts it to
the scope's real nested node; this produces 181/185 bytes, reversing the
two pointer stores at offsets 156 and 159. The existing typed node source
preserves the original store order and is exact. Neither recovery requires
a source edit, artificial dependencies or compiler backend modification.

Verification (inside the oracle guest):

```sh
compiler=/tmp/vuc-gcc333-jan25-gas215-configured/g++-jan25-gas215-configured
python3 vuc/scripts/match_candidates.py --compiler "$compiler" \
    --manifest vuc/config/gas_configured_exact_candidates.json \
    --out /tmp/vuc-gas-exact-resumed-nov24
```

Result: 2/2 exact, 334/334 code bytes, 11 original relocations. The default
exact suite remains 214 functions and 19,311 bytes; the two suites cover
disjoint identities, totaling 216 exact functions and 19,645 exact bytes.
The original default inventory is not silently migrated to the alternative
compiler. Its SymbolTable::Enter experiment remains wrong-sized under the
old compiler and is not counted as a partial byte gain.

## Full alternative compiler audit

`audit_gas_configured_suite_nov24.py` compiled the selected 252-function
inventory both with the existing recipe and with constant merging disabled.
504 per-function results were saved in
`/tmp/vuc-gas-suite-audit-nov24/results.json` in the guest.

- Existing recipes unchanged: 193/214 exact functions.
- With `-fno-merge-constants`: 212/214 exact functions. The remaining
  two are the C runtime init/fini functions, not compiled because the
  alternative bootstrap had built cc1plus but not cc1.
- Existing strict partial checkpoints do not improve except the previously
  unauthenticated SymbolTable::Enter experiment (181/185 isolated, now
  185/185 in its actual owner).
- The original manifests are not rewritten just because constant merging
  changes their literal section names.

`evaluate_gas_recovery_nov24.py` ran 63 controls for scope iterator copy,
TranslateConst, GetNextWord and Bind(ASTFunCall*). No further authenticated
improvement beyond the iterator helper: GetNextWord reached 38/135 in
one control, while the 300/304 binder retained its four index-addressing
differences across several optimization pass controls. All experiment
results are in `/tmp/vuc-gas-recovery-nov24/results.json`.

The original compiler identity, whole linked ELF and translation-unit
ownership beyond verified functions remain open.
