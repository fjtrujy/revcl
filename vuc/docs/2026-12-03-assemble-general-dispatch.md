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
