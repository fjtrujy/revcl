# November 27: call information boolean-list ownership

No new byte-exact function was accepted in this round. The selected
`TranslateCallInfo(ASTFunCall*)` checkpoint at 0x0806ab10 improves from
76/644 to **144/644** (six authenticated relocations). Both configured
GCC 3.3.3 snapshots reproduce the result with `-O2 -frename-registers`.
The selected source is `probes/TranslateCallInfoBooleanOwnerNov27.cpp`.
The previous source and its experiments remain available in Git.

## New evidence

The original branch at 0x0806abec tests the float4 flag (bit 2), then
at 0x0806abf0 tests the array flag (bit 8). The following load of mask
15 is committed only on the zero result of the array-flag test. Scalar
float (kind 3) receives mask 1. Other cases receive zero. Earlier
provisional source incorrectly selected mask 15 for float4 arrays;
the new source selects non-array float4 instead.

The original loads the argument-format byte at offset 13 of each
16-byte Type, retaining its address through the list growth operation.
The recovered source uses a boolean format list and genuine
`std::vector<Type>` indexing, preserving this reference across growth.
The original copy paths have no calls to an out-of-line list copy
constructor. The selected source inlines the list operations naturally
with the historical GCC inline attribute used by other reconstruction
probes. The new source is still a provisional ABI view, not a fully
reconstructed header or accepted complete function.

The first 78 instruction bytes largely match, except stack extent and
branch displacement. The original uses a 0x6c-byte local stack frame;
the current candidate's frame and allocation register choices differ.
The original format-growth path uses direct frame-relative accesses;
the candidate keeps a separate pointer to its list object. Recovering
that lifetime and producing the mask in a register before its stack
store are the next concrete targets. Do not equate original extent and
verified call inventory with full function equivalence.

## Negative controls and experiment ledger

Reports are in the oracle's `/tmp/vuc-*-nov27a/results.json`, with the
corresponding scratch harnesses under the checkout's `tmp/`. Counts
include repeated emitted bodies, rejected extents, failed compilations,
and stopped grids; they are not counts of distinct valid candidates.

| Experiment | Recorded attempts | Best eligible result |
| --- | ---: | --- |
| Declaration list storage contract | 100 | 1164/1170 |
| Declaration string contract | 100 | 1164/1170; 61 invalid declarations |
| Declaration corrected string contract | 100 | 1164/1170 |
| Declaration reference guard | 92 | 1164/1170 |
| Translator missing neighbors | 46 | 1164/1170 declaration; 2100/2659 fragment |
| Translator RTTI anchors | 26 | 1164/1170 declaration; 2100/2659 fragment |
| CallInfo reference owner | 188 | Rejected: unexpected out-of-line copy or extent |
| CallInfo inline owner | 47 | Rejected: old GCC attribute syntax |
| CallInfo corrected inline owner | 113 | Rejected: extent |
| CallInfo inline growth | 51 | Rejected: extent |
| CallInfo corrected mask | 196 | 123/644 |
| CallInfo direct growth | 120 | 123/644 |
| CallInfo boolean contract | 120 | 144/644 |
| CallInfo boolean direct growth | 52 | 144/644 |
| TryOpenFile diagnostic context | 7 | 716/754 |

The declaration translator remains six bytes short. No exact manifest
or matching rule was changed, and no existing protected floor was
reduced. Whole-ELF equality remains unverified.
