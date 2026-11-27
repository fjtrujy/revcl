# November 27 — call metadata translation exact

`TranslateCallInfo(ASTFunCall*)` at `0x0806ab10` now reproduces all
**644/644** original instruction bytes (previously 144/644). Both configured
GCC 3.3.3 snapshots authenticate six relocations, with no literal or switch
reference bytes in this body, at `-O2 -frename-registers -ffunction-sections`.
The selected match-only source is `src/TranslateCallInfoRecoveredOwner.cpp`.
The neighboring reconstructed functions remain independently selected.

## Recovered contracts

The shared translator layout replaces the provisional signature view with
`SymbolTableEntry` containing the actual `std::vector<Type>` at +0x24.
The callee entry is at +0x20, and the argument count is accessed through
`ASTNodeList::Size()`. Call metadata holds the format as `ASTNodeList<bool>`
and the masks as `ASTNodeList<unsigned>`. Reusing the recovered list
Resize/Add/copy implementation and passing a direct-return mask helper's
result to `flags.Add` produces 516/644 bytes. Changing the helper from
`if ((flags&4) && !(flags&256))` to the equivalent nested condition
`if (flags&4) { if (!(flags&256)) return 15; }` produces 640/644. Only
four bytes at offsets 16, 23, 33 and 40 remain, corresponding to the two
list constructors' length/capacity store order. Initializing length,
capacity and entries in that order closes all four bytes. The original
compiler frame, allocation/copy paths and return-object construction
are now reproduced. This is evidence for the source contract, not proof
of exact original source spelling or full class ABI.

No forced registers, inline assembly, artificial padding, compiler
changes or verifier relaxation were used. The section-aware comparison
continues to authenticate all original references.

## Experiment ledger

Scratch harnesses `tmp/vuc_*_nov27i.py`; reports in the guest under
`/tmp/vuc-*-nov27i/results.json`. Counts include rejected compiles,
wrong extents/tables, repeated bodies, and interrupted grids.

| Experiment | Recorded attempts | Best strict score |
| --- | ---: | --- |
| Declaration scope container contract | 120 | 1164/1170 |
| Declaration stack Pop result contract | 160 | 1164/1170 |
| ListFile with real assembly owner | 49 | 1104/1206 (below 1114 floor) |
| Fold exact expression class ownership | 22 | 191/410 |
| Fold literal factory contract | 25 | 191/410 |
| Fold type reference factory | 91 | 191/410 |
| Fold typed operand lifetime | 14 | 191/410 |
| CallInfo shared translator | 48 | 516/644 |
| CallInfo mask lifetime | 22 | 640/644 |
| CallInfo list constructor order | 1 | 644/644 |
| **Total** | **552** | |

Winning cases: `/tmp/vuc-callinfo-shared-translator-nov27i/6.cpp`
(shape [0,0,3,0]), `/tmp/vuc-callinfo-mask-lifetime-nov27i/3.cpp`
(shape [0,1,0]), and `/tmp/vuc-callinfo-constructor-order-nov27i/0.cpp`
(shape [[length,capacity,entries],0]). Fresh tracked-source objects
`/tmp/vuc-callinfo-exact-promoted-{jan25,dec06}-nov27i.o` authenticate
644/644 independently. The intermediate 516 and 640 scores are not
additional selected partials. The source of GCC 3.3.3 confirms the
register-renamer tick counters reset per function; the declaration gap
still needs genuine intra-function RTL lifetime/CFG evidence.

Net gain: 500 previously unmatched instruction bytes. Inventory: 261
source-exact functions (52,517 bytes), six runtime bodies (234 bytes),
267 total exact bodies (52,751 bytes), 25 authenticated partials
(18,400/49,037 bytes), six unresolved. Whole-ELF equality remains pending.
