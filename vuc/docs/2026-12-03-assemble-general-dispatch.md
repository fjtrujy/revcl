# General Assemble: dispatch and checked scalar capture diagnostics

The accepted IR2Asm source is unchanged from the 3852/7990-byte
checkpoint. This note preserves two non-acceptance diagnostics recovered
from the interrupted December 2 research. Neither is a replacement for
the protected unit.

## Reproduction

Apply exactly one patch in an isolated checkout of the protected source:

- `diagnostics/IR2Asm.joined-late-dispatch-dec02.patch`
- `diagnostics/IR2Asm.rechecked-type-dispatch-dec02.patch`

Build the complete patched unit with the historical compiler and
`-O2 -frename-registers -fuse-cxa-atexit -ffunction-sections`.
Use the corresponding existing call-sequence verifier configuration:

```sh
python3 vuc/scripts/match_call_sequence_diagnostic.py --object IR2Asm.o \
  --config vuc/config/assemble_expr_general_joined_late_dispatch_diagnostic_dec02.json
# Or, for the rechecked-type patch:
python3 vuc/scripts/match_call_sequence_diagnostic.py --object IR2Asm.o \
  --config vuc/config/assemble_expr_general_rechecked_type_dispatch_diagnostic_dec02.json
```

| Property | Original | Shifted | Joined late | Rechecked type |
|---|---:|---:|---:|---:|
| Extent | 7990 | 8011 | 7910 | 7974 |
| Frame | 588 | 588 | 588 | 588 |
| Ordered direct calls | 252 | Different | 252 | 252 |
| General setup at [0xdb,0x12b) | 80/80 | 3/80 | 80/80 | 80/80 |
| Scalar node/type spills | -0x1e4/-0x1e8 | Original | -0x1cc/-0x1d0 | -0x1d0/-0x1c4 |
| LSDA equal bytes | 21 | Not exact | 15 | 16 |
| Raw equal-offset instruction bytes | 7990 | Not eligible | 796 | 772 |

Both new diagnostics authenticate 440 relocations and 885 original
literal bytes and pass the existing indexed/unindexed memory argument
audit. The unindexed name, target, result and mask are exactly placed;
the indexed argument sequence begins eight bytes early. All first 12
direct-call offsets match. The first call displacement occurs after
the formatted result, where the original aligns the shared return
block to +0x240 rather than +0x238. Neither diagnostic preserves the
protected negation bodies or original LSDA.

The period and Jan25 configured compilers reproduce the same relocated
body in both cases:

- Joined late: `e46a996ed64be99358494ffee270e56bd2f83e94319bc940a8591fa618f25ea6`
- Rechecked type: `605b06b47ae36705c69692243784c235c3ff87398c97b13387d6194cdeaf7dff`

Dec06 does not: it yields 7588/556/248 and 7636/556/248
(extent/frame/direct calls), respectively. These compiler-sensitive
results cannot establish the original compilation-unit configuration.

The joined form uses the same checked receiver/type for the indexed
and unindexed scalar cases. A scratch argument-flow audit confirms the
late address and width reads, but the original separately checks both
patterns. The rechecked form repeats the scalar node check and shares
the previously captured type within the unary branch. This is a
source hypothesis, not proof of the original independent type capture.

## Independent MIPS source evidence

The PS2/Linux VUC general Assemble at 0x00411ab8 contains independent
indexed scalar checks at 0x00412684..0x004126e4 and fallback checks
at 0x0041299c..0x004129bc. The latter saves the checked receiver and
type across the temporary construction; address is loaded at
0x00412a0c, and width at 0x00412a28. This independently supports the
original i386 checked lifetime, not a joined scalar pattern.

The MIPS indexed scalar path calls GenTmp at 0x00412700 and allocates
the copied constant at 0x00412730. The i386 path allocates before
GenTmp. A nested source call with temporary and copied constant as
arguments can account for the differing historical compiler argument
evaluation orders; a separately sequenced allocation cannot.

Similarly, the MIPS general indexed return calls target c_str at
0x004136b4 and BCStr at 0x004136f8; the unindexed return calls them
at 0x004139a8 and 0x004139e8. The i386 original evaluates the
component suffix before the target name. Nested formatter arguments
are therefore a stronger cross-architecture source hypothesis than
explicitly sequencing the component string before the name.

## December 3 continuation search

Two complementary diagnostics were recovered from the shifted and
rechecked-type experiments. Neither changes the accepted source.

| Property | Original-size ordered | Shortened ordered-count |
|---|---:|---:|
| Extent | 7990 | 7974 |
| Frame | 588 | 588 |
| Direct calls | 252 | 252 |
| Ordered destinations | Exact | Different |
| Placed general setup | 80/80 | 60/80 |
| Original scalar spills | Not established | Exact |
| LSDA | 17/21 | Different |
| Strict instruction bytes | 1625 | Not eligible |

Apply `diagnostics/IR2Asm.ordered-size-dec03.patch` to the protected
source in an isolated checkout. The period and Jan25 builds both pass
`match_call_sequence_diagnostic.py` with
`vuc/config/assemble_expr_general_ordered_size_dispatch_diagnostic_dec03.json`.
The relocated SHA256 is
`7cfc7721f1ed5f2f6147fa9cd39572411d0a9cc02c75a407cad83b86fe853348`.
The cleanup landing pad is at the original 7972 offset, but the cleanup
call is 19 bytes early (6222 vs 6241). Both general memory argument
sequences pass; the indexed sequence remains eight bytes early. The
shared scalar-guard audit refuses the new candidate; independent checked
capture and exact negation regions are not established. Dec06 instead
produces 7604 bytes, frame 556, 246 calls.

The `diagnostics/IR2Asm.shortened-ordered-count-dec03.patch` variant
keeps the original scalar receiver/type spill slots (-484/-488), scalar
entry (+4672), late address read (+4783), and width read (+4845).
Its period and Jan25 relocated SHA256 is
`a61f6589b86e5c18735a1c7923126fb6eb06002c23f7425e3b241351c9bc3735`.
It lacks the indexed conversion call originally at +0x6d8 and inserts
an additional string copy at candidate +0x1102. The call-count match
therefore does not establish ordered calls. Dec06 instead produces
8006 bytes with the same frame and scalar spill slots.

The trace-only Jan25 compiler produces full objects identical to the
untouched compiler for the shifted, joined, rechecked and shortened
variants. In the shortened case the global mask pseudo748 wins EBX at
rank 36 (4 references, frequency 524, live length 18); the original
requires the address-field pointer in EBX and the mask in EDI. The
shifted address pseudo738 wins at rank 51 (2 references, frequency 1568,
live length 24), but its hotter guard moves the dispatch block. In the
joined variant the address pseudo725 wins at rank 64 (2 references,
frequency 504, live length 24) after sharing the scalar capture. This
explains the conflicting constraints without changing the allocator.
Pseudo numbers are specific to their individual builds.

The original shared result-channel store has two incoming jumps and
aligns to +0x240; the rechecked form has the same two incoming jumps but
starts at +0x238. No padding or forced register assignment has been
added. Nested MIPS argument construction, independent scalar output
contracts, actual Ref members, earlier captures, and separated return
continuations were tested; source hypotheses remain unproven.

All 270 host unit tests passed. Each of the three historical compilers
passed all ten protected IR2Asm checkpoints and the structural diagnostic
(3852/7990, exact 21-byte LSDA, original integer/Float4 regions, all 252
ordered destinations). The configured partial suite passed 10/10 with
zero unverified results and zero regression failures. The new patches
are deliberately not in that acceptance suite.
