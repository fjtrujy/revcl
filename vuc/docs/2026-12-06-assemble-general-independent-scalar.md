# General Assemble: independent scalar ownership and displaced Float4

The protected IR2Asm implementation remains at 3852/7990 original-position
bytes. These diagnostics are complementary source hypotheses, not accepted
reconstructions, and are excluded from strict partial acceptance.

## Reproducible diagnostic checkpoints

| Property | Independent ordered | Near extent | Original |
|---|---:|---:|---:|
| Function extent | 7958 | 7974 | 7990 |
| Stack frame | 588 | 588 | 588 |
| Ordered direct destinations | 252 | 252 | 252 |
| Placed general-memory setup | 80/80 | 80/80 | 80/80 |
| Checked scalar entry | 4643 | 4656 | 4672 |
| Checked receiver spill | -484 | -484 | -484 |
| Checked type spill | -488 | -488 | -488 |
| Result/target text spills | -492/-496 | -492/-496 | -492/-496 |
| Late scalar address read | 4754 | 4767 | 4783 |
| Late scalar width read | 4816 | 4829 | 4845 |
| Cleanup call | 6204 | 6220 | 6241 |
| Cleanup landing pad | 7940 | 7956 | 7972 |
| Float4 region start | 7163 | 7179 | 7195 |
| LSDA equal-offset bytes | 16/21 | 16/21 | 21/21 |
| Raw equal-offset bytes (not strict credit) | 798 | 809 | 7990 |

Apply either patch to an isolated copy of the protected source and compile
the full IR2Asm unit with the standard historical flags:

```sh
git apply vuc/docs/diagnostics/IR2Asm.independent-scalar-near-extent-dec06.patch
"$CXX" -O2 -frename-registers -fuse-cxa-atexit -ffunction-sections \
  -c vuc/probes/units/IR2Asm.cpp -o IR2Asm.o
python3 vuc/scripts/match_call_sequence_diagnostic.py --object IR2Asm.o \
  --config vuc/config/assemble_expr_general_independent_scalar_near_extent_diagnostic_dec06.json
```

For the 7958-byte hypothesis use the independent-scalar-ordered patch
and independent_scalar_ordered manifest. Both reproduce their relocated
body digests with period GCC and the January 25 configured compiler.
The December 06 configured compiler instead emits 7636-byte bodies with
a 556-byte frame. This remains a compiler-sensitive investigation.

## Source and allocation evidence

The independent scalar capture first yielded an original-length body with
252 ordered calls and 80 placed memory bytes, but a 604-byte frame. The
additional width spill occurs in the neighboring mtir path. A separately
constructed temporary target removes this spill and restores frame 588,
at the cost of two duplicate continuation calls (8006 bytes, 254 calls).
The direct scalar return removes the duplicate Add, and sharing the mtir
return removes the duplicate string copy (7958 bytes, 252 ordered calls).
The 7974-byte hypothesis changes the static likelihood of the final
constant-literal match. This likelihood is not established original source
or a verified build option.

The checked scalar audit tracks both independent comparisons, their common
rejecting edge, the preserved receiver and type slots, generated-name
literal and target/result temporary objects, and late address/width loads
through the actual five calls. It additionally verifies both text spills.
The original integer allocation owners and 16-byte post-copy interval,
17-byte recursive continuation and 23-byte shared float-emission setup
are retained. The whole 767-byte Float4 region contains 193 instructions
and 28 calls, with matching instruction boundaries and operands after
canonical call relocation and normalization of only two independently
verified external branch exits. This diagnostic mode does not relax the
existing original-position or displaced-instruction contracts.

The cleanup call remains 21 bytes early in the near-extent hypothesis.
Its Float4 body starts 16 bytes early and its exception table differs.
The first eight-byte gap is the shared result-channel store at +0x240 in
the original versus +0x238 in the diagnostic. The GCC final assembly
has no alignment directive at this fallthrough label. A jump-alignment
control produces a 7988-byte diagnostic, but fails seven of ten protected
unit checkpoints when applied to the protected source, and is not adopted.
The remaining work is to reconstruct the actual dispatch and return
ownership rather than add padding or accept branch-probability guesses.

## Regression checks

All 273 host unit tests pass. Each of the three historical compilers
passes all ten protected IR2Asm checkpoints and its existing structural
manifest (3852/7990, exact 21-byte LSDA, original integer/Float4 regions,
all 252 ordered destinations). The configured partial suite passes 10/10
with zero unverified results and zero regression failures. The new
diagnostics pass independently under period and Jan25, without modifying
the protected source or strict partial acceptance manifests.

## Completed search

This continuation evaluated 455 source/configuration variants and six
cross-compiler builds, yielding 102 distinct relocated bodies. Of these,
184 builds simultaneously retain frame 588, all ordered calls, the
original scalar spill ownership and all 80 placed setup bytes. The closest
extent among these is 7974. None improves the protected strict checkpoint;
the highest eligible experimental score is 2336. The final dispatch,
register-pattern, indexed-scalar, memory-guard and return composition
trials do not eliminate the remaining extent gap. The source and result
records are retained in the local research archive, separately from the
protected source.
