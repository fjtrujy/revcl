# November 30: AssembleExprReg shared vector path

The selected strict checkpoint at `0x08051cd0` increases from 271 to
342/1315 original-offset bytes (+71; 104 gained and 33 lost). Both
GAS-configured GCC 3.3.3 snapshots reproduce it with
`-O2 -frename-registers`. The selected recipe is
`config/assemble_expr_reg_shared_unit_partial_nov30.json`, using
`probes/AssembleExprRegSharedUnitNov30.cpp`.
The 271-byte scalar-owner recipe remains unchanged and available.
The target has 62 authenticated relocations and the complete combined
unit has 538 authenticated literal bytes (including neighboring bodies).
No change to the matcher or exact-acceptance criteria.

## Shared vector control flow

The original has separate tests of the register and memory vector widths,
then shares the conditional branch following those tests. An early
zero-width fallback and a reference-bound `Assemble` result in each
vector path, with independent outer expression-kind branches, allow the
historical compiler to reconstruct that join. The scalar-register
mismatch also enters the memory scalar assembly path at offset 0x7e.
The earlier recipe emitted five Assemble sites and one Add site; the new
selected and diagnostic candidates reproduce the original four Assemble,
two Add and one BroadcastMove sites. The `-da` RTL dump of the earlier
candidate shows the merging occurs specifically in `flow2` after reload:
7/4/6 Assemble/Add/BroadcastMove references before flow2 become 5/1/1.
This explains why semantically identical source forms with different
object lifetimes can change the emitted control flow.

## Independently reproduced alternatives

| Source hypothesis | Extent | Strict bytes | Mapped diagnostic bytes |
| --- | ---: | ---: | ---: |
| Previous scalar owner | 1315 | 271 | 904 |
| Early vector fallback / reference result | 1315 | 274 | 973 |
| Standalone shared-vector diagnostic | 1314 | Not eligible | 1070 |
| Integer switch and separate return | 1315 | 300 | 929 |
| Alternate constant owner | 1315 | 303 | 906 |
| BroadcastMove context | 1315 | 318 | — |
| Combined Assemble/BroadcastMove owner | 1315 | 342 | 1053 |

The 1314-byte standalone diagnostic is preserved in
`probes/AssembleExprRegSharedVectorNov30.cpp` and
`config/assemble_expr_reg_shared_vector_diagnostic_nov30.json` (the
manifest records the original size, so the strict matcher deliberately
rejects it). Both compilers produce 367 instructions, as in the original.
The mapped 1070 bytes comprise 727 equal non-transfer bytes (227
instructions) plus 343 bytes in 80 equivalent control transfers, with six
proposed transfers rejected. The selected candidate has 713 equal
non-transfer bytes (221 instructions) and 340 bytes in 80 equivalent
transfers, also with six rejected transfers. Mapping is proposed by
instruction sequence alignment and checked against relocated encodings
and corresponding destination addresses; this is a shifted-region
research metric, not original-offset coverage or semantic proof.
The 1314-byte recipe is the stronger layout seed, while the combined
1315-byte recipe is the stronger strict checkpoint.

The selected combined unit includes the real provisional general
Assemble body and recovered BroadcastMove body, rather than unrelated
allocation perturbations. In this context BroadcastMove reproduces only
386/416 and general Assemble emits 8010 bytes (original 7990). The
318-byte alternative with BroadcastMove alone emits 406/416 for that
neighbor. Neither neighboring body is promoted or used to replace its
own existing exact/partial recipe. The combined owner is match-only.

## Remaining differences

In the standalone diagnostic, the vector-width branch at +0x12d joins
+0xb5, corresponding to the original +0x130 -> +0xb5. The register
copy completes at +0x12d in both, but the original has three bytes of
alignment before the width block and six bytes before the unary block
at +0x140. The diagnostic width branch is short rather than near, so
those differences shift the unary region twelve bytes earlier. The
integer Add return also duplicates a copy constructor that the original
shares. Restore the shared copy tail and genuine compiler alignment;
then refine the remaining argument-store order and register scheduling.
Explicit label joins, complete inline vector helpers, broad alignment
switches and most branch-likelihood variants were inferior to the
independent-dispatch/early-fallback source model.

## Experiment ledger

3181 recorded generated source/flag trials across 13 families, including
compile failures, repeated emitted code and rejected extents; 233 strict
comparisons completed. Full local generators, seeds, result ledgers and
mapped-region audit reports are under `tmp/vuc-agent76/` and
`tmp/vuc-agent76/results/`. No inline assembly, forced registers, binary
patching or artificial padding was used. Reproduction of the selected
checkpoint uses the existing configured partial suite. The standalone
diagnostic can be built with the same compiler/flags, inspected with
`nm -S` and `objdump -dr -Mintel`, and audited using the local research
script. The archived full historical suite was not rerun.

| Family | Trials | Strict comparisons | Best observed strict bytes |
| --- | ---: | ---: | ---: |
| IR contracts | 225 | 81 | 274 |
| Dispatch order | 285 | 3 | 274 |
| Independent cases | 316 | 10 | 274 |
| Inline vector helper | 275 | 5 | 77 |
| Near call ownership | 292 | 0 | — |
| Near constant dispatch | 357 | 15 | 303 |
| Near return ownership | 361 | 0 | — |
| Near suffix owner | 169 | 21 | 300 |
| Near translation unit | 53 | 21 | 342 |
| Near weights | 262 | 0 | — |
| Owner lifetimes | 284 | 39 | 274 |
| Targeted alignment | 211 | 0 | — |
| Translation unit | 91 | 38 | 275 |
| **Total** | **3181** | **233** | **342** |

Selected strict partials now match 3045/28336 bytes across seven
functions. Exact inventory remains 286/298 including runtime bodies;
whole linked ELF remains unreconstructed. The prior 271-byte recipe and
all independently accepted neighbor recipes remain unchanged.

Both configured partial regression suites pass 15/15 with 11286/37674
matched bytes, zero unverified candidates and zero regressions. All 251
Python unit tests pass. No exact or region recipe was changed.
