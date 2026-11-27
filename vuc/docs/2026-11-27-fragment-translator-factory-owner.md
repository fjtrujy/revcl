# November 27 — fragment translator factory and register owner

`TranslateFrag(ASTDecl*)` at `0x0806d2c0` now matches **2195/2659**
original instruction bytes (previously 2100/2659). Both configured GCC
3.3.3 snapshots reproduce the original extent with 98 authenticated
relocations, 42 literal bytes and all 128 shared jump-table bytes. The
selected match-only source is `probes/TranslateFragmentFactoryOwnerNov27.cpp`.
The manifest now uses `-O2 -frename-registers -ffunction-sections`; the
section-aware matcher authenticates the same original shared table and
references as before. No comparison rules or original mappings changed.

## Recovered source contracts

The shared translator unit incorporates the recovered statement factories
and unary operator helper. The fragment constructor receives its translated
function body as `Stmt_Data *const &` rather than by value. This recovers
82 instruction bytes (2182/2659). A separate inline `FragmentRegister`
helper receives the generated name and Type by value and returns the
parameter-prefixed name or the unchanged name directly. This recovers
another 13 bytes (2195/2659). The selected candidate is still partial;
neighboring function bodies and class layouts remain provisional and do
not replace the independently accepted exact manifests.

A separate combined module, declaration, statement and expression trial
also reproduces all three already accepted translator bodies; it does
not improve the declaration translator. This is diagnostic evidence,
not additional exact-function acceptance.

## Experiment ledger

Scratch harnesses `tmp/vuc_*_nov27h.py`, guest reports
`/tmp/vuc-*-nov27h/results.json`. Counts include rejected compiles,
wrong extents/tables, repeated emissions, and interrupted grids.

| Experiment | Recorded attempts | Best strict score |
| --- | ---: | --- |
| Declaration with three exact neighbors | 48 | 1164/1170; 2501/2501 expr; 3749/3749 stmt; 673/673 module |
| Direct-return declaration case handlers | 150 | 1164/1170 |
| Declaration name-return contract | 150 | 1164/1170 |
| Fragment with recovered neighboring factories | 56 | 2182/2659 |
| Fragment register/constant/function factories | 21 | 2195/2659 |
| Shared parameter and return register helper | 22 | 2195/2659 |
| Hash copy value-reference ownership | 180 | 69/166 (below 80 floor) |
| Printer common output tail | 39 | 347/382 |
| **Total** | **666** | |

Winning original trial sources: `/tmp/vuc-frag-three-exact-owners-nov27h/5.cpp`
(shape [0,0,2,0]) and `/tmp/vuc-frag-register-factory-nov27h/11.cpp`
(shape [1,0,0,0]). Fresh tracked-source objects
`/tmp/vuc-frag-promoted-{jan25,dec06}-nov27h.o` independently reproduce
2195/2659. The original source spelling and compilation-unit boundaries
remain unproven. No inline assembly, forced registers or artificial
padding used in the accepted checkpoint.

Net gain: 95 original-offset instruction bytes. No new exact function.
260 exact source functions (51,873 bytes), six runtime bodies (234 bytes),
266 total exact bodies (52,107 bytes), 26 authenticated partials
(18,544/49,681 bytes), six unresolved. Whole-ELF equality remains pending.
