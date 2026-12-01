# General expression assembler: fallback and memory ownership

After `AssembleAssign` reached exact acceptance, the same recovered IR2Asm
translation-unit definitions were used to investigate `Assemble(IR::Register
const&, IR::Expr_Data*, InstructionList&)` at `0x08052200` (7990 bytes).

The selected `AssembleExprGeneralFallbackDec01.cpp` makes the non-call
fallback an early return and keeps the actual function-call receiver in the
successful path. It improves the previous 660-byte checkpoint to **720/7990**
with the unchanged historical `-O2 -frename-registers -falign-jumps=2`
recipe. All three historical compiler variants reproduce the same relocated
body SHA-256:

```
42c601a233fad226f99d96098a4ab0b44f56b94746eedb64b1897be73bc7fb1b
```

The original and candidate extents are 7990, with 436 authenticated named
relocations, 410 original literal bytes and the original 588-byte frame.
The candidate retains the original landing pad at offset 7972 and matches
17 of the original 21 LSDA bytes. The exact original LSDA call-site ranges
are `[76,6137,0,0]`, `[6241,5,7972,0]`, `[6262,1728,0,0]`; the selected
candidate instead has `[76,6111,0,0]`, `[6215,5,7972,0]`,
`[6230,1760,0,0]`. This remains a partial checkpoint, not a fully recovered
exception contract. The previous checkpoint is retained as a research probe.

## Separate memory-ownership diagnostic

`AssembleExprGeneralMemoryOwnershipDec01.cpp` retains the actual memory type,
address and constant operand fields by reference; it uses independently
checked memory paths, typed channel queries, and direct string-to-register
construction on selected return paths. The original memory receiver is
live across temporary generation and recursive assembly calls. Both this
source and its relocation manifest are retained, but **not selected** for
strict scoring. The genuine extent is 8100, frame 588, with 442 resolved
relocations and 410 authenticated literal bytes. All three compilers
reproduce SHA-256:

```
77846b7d2f39e6b0f2f650f361032c934b0e136cab6e42c5ac1184a2cacc3acb
```

An exploratory ordered instruction mapping (same non-branch instruction
bytes, external calls to the same targets, internal branches to matched
instruction starts; alignment NOPs omitted) found 5283 corresponding
bytes and rejected 223 ambiguous or differing mapped branch/call bytes.
This heuristic is not an original-offset score and grants no exact or
partial credit. The candidate contains 254 direct calls versus the
original 252, with two excess string-copy calls. Its protected constructor
is at 6346 rather than 6241 and its landing pad is at 8082 rather than
7972. The remaining priority is to recover direct result construction,
independent floating-literal emission and the integer-negation protected
allocation sequence, before promoting any stronger score.

A separate original-length unary-memory variant reached 761 strict bytes,
but changed the original stack frame to 572. It was not selected. No
instruction padding, forced registers, or altered strict comparator were
introduced. The existing assignment owner remains unchanged.

The follow-up recorded 684 source trial records, 314 distinct relocated
code digests and 71 original-length comparisons (12 failed trials). The
last literal-owner experiment reached 5314 mapped bytes at extent 8100,
without improving the strict checkpoint. The retained diagnostic uses the
same historical `-O2 -frename-registers -falign-jumps=2` recipe. Both final
configured partial suites pass 10/10, 9164/22502 bytes, zero regressions;
the host suite passes 263/263. The exact and native suites passed before
these probe-only changes.
