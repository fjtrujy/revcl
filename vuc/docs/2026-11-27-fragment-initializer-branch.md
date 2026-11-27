# November 27 — fragment initializer branch

The protected `TranslateFrag(ASTDecl*)` checkpoint at `0x0806d2c0`
improves from 2195/2659 to **2353/2659** original-offset instruction bytes.
Both historical GCC 3.3.3 snapshots independently authenticate the updated
tracked source `probes/TranslateFragmentFactoryOwnerNov27.cpp` with
98 relocations, 42 literal bytes and 128 shared jump-table bytes. Flags
remain `-O2 -frename-registers -ffunction-sections`. The strict matcher
and reference mappings are unchanged.

The constant fragment case now uses a positive, unlikely initializer
branch containing its allocation and return, followed by the null return.
The semantically equivalent inverted early return was the earlier source
hypothesis. This alters genuine control-flow and register-lifetime
ownership. Reversing the name and value reference acquisition separately
reached 2229/2659; that intermediate candidate was superseded by 2353/2659,
which retains the previous reference ordering. No inline assembly,
forced registers, artificial padding or relaxed verification was used.

Winning case: `/tmp/vuc-frag-symbol-entry-contract-nov27j/9.cpp`
(shape [0,3,0,0]); case 10 also matches 2353. Fresh tracked-source
objects `/tmp/vuc-frag-promoted-{jan25,dec06}-nov27j.o` verify independently.
The positive branch is evidence for an equivalent source contract, not
proof of original spelling or complete common-header ownership.

## Experiment ledger

Scratch harnesses `tmp/vuc_*_nov27j.py`; guest results in
`/tmp/vuc-*-nov27j/results.json`. Counts include failed compiles,
wrong extents/tables, repeated emissions and interrupted grids.

| Experiment | Recorded attempts | Best strict score |
| --- | ---: | --- |
| Declaration nested reference returns | 120 | 1164/1170 |
| Fragment with exact CallInfo owner | 48 | 2195/2659 |
| Lvalue factory contracts | 180 | 119/1351 |
| Hash copy insertion reference | 120 | 66/166 (below 80 floor) |
| Type default factory, old section mapping | 21 | Rejected mappings |
| Type default factory, mapped sections | 43 | 264/369 |
| Printer shared text helper | 36 | 338/382 (below 347 floor) |
| Statement checker list contract | 20 | Two unmatched switch entries; unaccepted |
| Fragment symbol-entry contract | 33 | 2353/2659 |
| Fragment result contracts (2229 base) | 9 | 2229/2659 |
| Fragment result contracts (2353 base) | 11 | 2353/2659 |
| **Total** | **641** | |

Recent archive cross-scoring covered 2434 objects, 1020 eligible
same-extent functions, 319 raw upper-bound passes, 284 strict checks,
and zero additional gains. The raw upper bound is only a filter, not
byte credit. The previous December exact suite completed successfully
(47/47, 33206/33206).

Net gain: 158 bytes. No new exact function; 261 source-exact functions
(52517 bytes), six runtime bodies (234 bytes), 267 total exact bodies
(52751 bytes), 25 protected partials (18558/49037), six unresolved.
Whole-ELF equality remains pending.
