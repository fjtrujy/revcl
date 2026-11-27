# November 27 — fragment register-name reference lifetime

`TranslateFrag(ASTDecl*)` at `0x0806d2c0` improves from 2353/2659
original instruction bytes to **2526/2659** (133 bytes remaining).
Both configured GCC 3.3.3 snapshots reproduce the selected tracked
`probes/TranslateFragmentFactoryOwnerNov27.cpp` with 98 authenticated
relocations, 42 literal bytes, and all 128 shared jump-table bytes.
The compiler flags and strict matcher are unchanged.

The original return-value register conversion computes the register-name
address before copying the four words of Type (see +0x4f9 onwards in
the previous disassembly). The parameter loop uses the same reference
lifetime. Capturing `MLGameString &name=r->registerName` before
`Type type=r->type`, then using `name` in the conditional conversion,
recovers 92 bytes for the parameter case alone (2445/2659). Applying
that same contract to both cases reaches 2526/2659. The original source
spelling is still unproven; the semantics are unchanged and no register
binding, inline assembly, artificial padding or relaxed verification
is used.

Winning original trials are `/tmp/vuc-frag-return-name-reference-nov27k/5.cpp`
(shape [0,1,0,0]) and `/tmp/vuc-frag-both-name-references-nov27k/0.cpp`
(shape [1,1,0,0]). Both snapshots reproduce the final tracked source in
`/tmp/vuc-frag-promoted-{jan25,dec06}-nov27k.o`.

## Experiment ledger

Scratch harnesses `tmp/vuc_*_nov27k.py`; guest results in
`/tmp/vuc-*-nov27k/results.json`. Counts include failed compiles,
wrong extents/tables, repeated emissions and interrupted grids.

| Experiment | Recorded attempts | Best strict score |
| --- | ---: | --- |
| Declaration independent branch owner | 160 | 1164/1170 |
| Fragment register name reference | 39 | 2445/2659 |
| Both register name references | 13 | 2526/2659 |
| Parameter-list lifetime | 22 | 2526/2659 |
| List shared contract | 13 | 2526/2659 |
| Register helper contract | 5 | 2526/2659 |
| Common prefix owner | 3 | Rejected extent |
| Parameter-list factory | 8 | 2526/2659 |
| Type accessor contract | 5 | 2526/2659 |
| **Total** | **268** | |

Remaining mismatches are primarily register allocation, scheduling of
parameter-list setup at +0x598..0x5b7 and initial argument-loop accesses,
plus exception cleanup and prefix string construction. The two genuine
reference-lifetime improvements are stronger evidence than repeated
lexical variants. The declaration is unchanged at 1164/1170. The previous
December partial suite completed successfully (21/21).

Net gain: 173 bytes. No new exact body. Inventory remains 261 source-exact
functions (52517 bytes), six runtime bodies (234 bytes), 267 total exact
bodies (52751 bytes), 25 protected partials (18731/49037), six unresolved.
Whole-ELF equality remains pending.
