# November 27 — guarded fragment parameter iteration

`TranslateFrag(ASTDecl*)` at `0x0806d2c0` improves from 2526/2659
to **2532/2659** original instruction bytes (127 remaining).
The guarded `do/while` parameter loop preserves the original loop
semantics, including an empty parameter list and reevaluation of its size.
It changes the compiler's control-flow and register scheduling without
assembly, padding, or a relaxed matcher.

Both configured GCC 3.3.3 snapshots independently authenticate the
winning candidate with 98 relocations, 42 literal bytes, and all 128
shared jump-table bytes. The archived Debian compiler also reproduced
the improvement. Winning trial: shape `[0,2,0,0]`,
`/tmp/vuc-frag-parameter-source-contract-nov27-agent2/7.cpp`.
The tracked source is `probes/TranslateFragmentFactoryOwnerNov27.cpp`.

## Experiment ledger

Scratch harnesses are in `tmp/vuc_*_nov27_agent2.py`, with results in
guest `/tmp/vuc-*-nov27-agent2/results.json`. Counts include failed
compiles, rejected extents, duplicate emissions and interrupted grids.

| Experiment | Recorded attempts | Best strict score |
| --- | ---: | --- |
| Declaration scope lifetime | 64 | 1164/1170 |
| Declaration fragment context | 36 | 1133/1170 |
| Near-exact optimization pass pairs | 136 | Declaration 1164/1170; vector insertion 733/746 |
| Fragment parameter source contract | 36 | 2532/2659 |
| Fragment shared scope list | 17 | No authenticated candidate |
| Stream optimization pass pairs | 13 | Printer 347/382; TryOpenFile 716/754; ListFile 1114/1206 |
| Fragment exact call-info context | 4 | 2532/2659 |
| **Total** | **306** | |

The six-byte declaration and thirteen-byte vector insertion gaps remain.
The fragment still needs parameter-list setup scheduling, register
allocation, prefix construction and exception-cleanup reconstruction.
The additional scope/context/flag variants did not improve the protected
scores and should not be repeated without a new code-generation hypothesis.

Net gain: six bytes. No new exact function. Inventory: 261 source-exact
functions, six exact runtime bodies, 25 partials (18737/49037), and six
unresolved symbols. All 227 unit tests pass after synchronizing the
generated-status inventory with the new checkpoint. Both configured
historical partial suites passed 21/21, with zero unverified candidates
and zero regression failures. The inventory was regenerated from the
authenticated report. Whole-ELF equality remains pending.
