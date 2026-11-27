# November 27 — module translator exact and unary constructor frontier

## Accepted results

- `Translate_Translate(ASTModule*)` at `0x0806dd90`: **673/673**,
  previously 649/673. All ten relocations and the original vtable
  reference are authenticated. Both configured historical GCC snapshots
  reproduce the exact body at `-O2 -frename-registers`. Selected source:
  `src/TranslateModuleRecoveredOwner.cpp`. The combined statement and
  expression translator unit contains the unchanged module body. Its
  original second-append register allocation and store order are now
  reproduced. The neighboring statement body also scores 3749/3749 in
  the January shared-table diagnostic; the expression remains partial.
  The module manifest alone selects this overlapping match-only owner.
- `Translate(ASTExpr*, unsigned int, int)` at `0x0806bf00`: **2471/2501**,
  previously 2465/2501. Both snapshots reproduce the gain with all 104
  relocations and the existing 11-entry jump table authenticated. Selected
  source: `probes/TranslateASTExprUnaryKindNov27.cpp`. The hypothesis uses
  default base construction for the unary expression, initializes its
  operands and sets its kind in the derived constructor. This recovers
  the entire remaining constant-result wrapper register sequence. The
  only 30 differing bytes are contiguous at offsets 860–889 inclusive
  (+0x35c..+0x379), in the unary object initialization. The original
  schedules the kind store first; this candidate schedules the derived
  vtable store first and the kind store later. Neither exact source spelling
  nor original class layout beyond the observed ABI is established.

Total gain: 30 previously unmatched instruction bytes. No inline assembly,
forced registers, padding or acceptance changes used. Inventory: 259
source-exact functions (49,372 bytes), six runtime bodies (234 bytes),
265 total exact bodies (49,606 bytes), 27 authenticated partials
(20,920/52,182 bytes), six unresolved. Whole-ELF equality remains pending.

## Experiment ledger

Scratch harnesses `tmp/vuc_*_nov27f.py`, guest reports under
`/tmp/vuc-*-nov27f/results.json`. Counts include rejected builds, repeat
emissions and interrupted grids, not necessarily distinct compiled bodies.

| Experiment | Recorded attempts | Best strict score |
| --- | ---: | --- |
| Unary factory argument order | 180 | 2465/2501 |
| Unary base/member ownership | 100 | 2465/2501 |
| Unary derived kind ownership | 105 | 2471/2501 |
| Module append slot reservation | 120 | 649/673 |
| Shared exact statement and expression owner | 1 | 673/673 module |
| Declaration in combined module owner | 12 | 1164/1170 decl; 2471/2501 expr; 673/673 module; 3749/3749 stmt |
| **Total** | **518** | |

Winning original trial sources: `/tmp/vuc-expr-exact-statement-neighbor-nov27f/0.cpp`
(shape [0,0,0,0]) and `/tmp/vuc-expr-unary-kind-owner-nov27f/5.cpp`
(shape [0,3,0]). Both were independently recompiled from the new tracked
sources with both configured snapshots; objects are
`/tmp/vuc-module-promoted-{jan25,dec06}-nov27f.o` and
`/tmp/vuc-expr-promoted-{jan25,dec06}-nov27f.o`. The additional combined
unit declaration experiments were stopped without a protected gain.

Future work: exploit the now-localized unary initialization differences
or reconstruct a different source owner. Do not repeat the exhausted
append slot, list-copy or local argument-order grids. The strict matcher
and original reference mappings are unchanged.
