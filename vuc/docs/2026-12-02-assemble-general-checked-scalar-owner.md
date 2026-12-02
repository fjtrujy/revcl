# General Assemble: checked scalar receiver and memory allocation ownership

Protected source checkpoint: `1ee6e530`. The placed-memory diagnostic
and its optional argument-flow verifier were preserved by `9f0fc498`.
The protected source is not changed by the experiments below.

## Three independently reproducible source hypotheses

Apply **one** of the following patches to an isolated checkout of
`vuc/probes/units/IR2Asm.cpp`, never to the accepted unit in place:

- [Aggregate capture](diagnostics/IR2Asm.checked-scalar-aggregate-dec02.patch)
- [Shifted general setup](diagnostics/IR2Asm.checked-scalar-shifted-dec02.patch)
- [Shortened separate captures](diagnostics/IR2Asm.checked-scalar-shortened-dec02.patch)

Compile the full patched unit with the historical compiler and
`-O2 -frename-registers -fuse-cxa-atexit -ffunction-sections`. These
patches are diagnostics, not acceptance-manifest entries. The reference
constructor, branch hints and return-continuation choices within them
remain hypotheses. The original translation-unit configuration and
complete linked binary have not been established.

| Property | Original | Protected | Aggregate | Shifted (period/Jan25) | Shortened |
|---|---:|---:|---:|---:|---:|
| Extent | 7990 | 7990 | 7990 | 8011 | 7956 |
| Frame | 588 | 588 | 604 | 588 | 588 |
| Direct calls | 252 | 252 | 252 | 252 | 250 |
| Ordered call destinations | Exact | Exact | Exact | Different | Different |
| Original-position general setup | 80/80 | 2/80 | 80/80 | 3/80 | 60/80 |
| Checked scalar node/type spill slots | -0x1e4 / -0x1e8 | Different | -0xd8 / -0xd4 | -0x1e4 / -0x1e8 | -0x1e4 / -0x1e8 |
| LSDA | Exact | Exact | Different | Different | Different |
| Strict matching bytes | 7990 | 3852 | 1601 | Not eligible | Not eligible |

The aggregate, shifted and shortened source files correspond to
`scalar-match-object-dec02d/placed-ptr-member-early-node.cpp`,
`general-frequency-dec02d/pair-old-1-0-old-old.cpp` and
`address-lifetime-dec02d/pair-after-field-old-value.cpp` respectively.
The period and Jan25 configured compilers reproduce the same relocated
body for each. Dec06 independently reproduces the aggregate and
shortened bodies, but the shifted hypothesis becomes 7668 bytes with
a 572-byte frame.

| Candidate | Relocated SHA256 |
|---|---|
| Aggregate (all three) | `6366c52ee00981b7ff951682cacb6231693f18ae630b2c3daafa90c2d26b4807` |
| Shifted (period/Jan25) | `0412e647204b9dde2a60e740ba7219184b36778eacbbc6ca58e078b66aaefb1a` |
| Shifted (Dec06) | `2ca1e5984a731a8c10bb12fd294ef9b3b2254a8984006cd616dc0e03d5cb0750` |
| Shortened (all three) | `273655fce836994409ed82f6e24f8128dce8f17aacfa7df75b5132e2af87a45f` |

Relocation comparisons authenticate the existing original literal
ranges, permitting only reordering of the same complete, uniquely
identified NUL-terminated strings. No new literal address is inferred.

## The checked scalar lifetime can coexist with the general setup

The previously placed diagnostic at `9f0fc498` used an incorrect
late reread of the memory node's type. The aggregate hypothesis instead
keeps both checked values:

```cpp
struct ScalarMemoryMatch {
    Mem_Data *memory;
    Float_Data *type;
    bool Match(Expr_Data *e) {
        memory = static_cast<Mem_Data *>(e);
        if (e->kind != 1) return false;
        Type_Data *t = memory->type;
        type = static_cast<Float_Data *>(t);
        return t->kind == 4;
    }
};
```

The generated scalar path checks the node kind and type kind, spills
both captured pointers, constructs its temporary, reads the address
from the saved node, calls AssembleExprReg, gets the result and target
strings, then reads the width from the saved type. The experimental
argument-flow interpreter checks actual outgoing arguments, invalidates
caller-clobbered registers at every call and refuses unsupported
instructions. It validates this sequence in the original and all nine
independent builds of the three hypotheses, including Dec06's
different shifted body. This establishes local ownership, not the
whole function or full semantic equivalence.

The aggregate forces an eight-byte local object rather than the
original compiler-generated spills, shifts subsequent spill slots
and expands the frame by sixteen bytes. Its LSDA cleanup call
is eight bytes early; the cleanup landing pad remains correctly placed.
The original integer and Float4 negation regions are not preserved.

The shortened hypothesis has the original scalar spill slots and
the original frame. Its general setup has the original GenTmp and
copy call offsets but retains the mask in EBX and the memory node
in EDI, rather than the original EDI mask and EBX field pointer.
The recursive assembly call is one byte late. Relative to the
original direct-call sequence it loses a formatted conversion
(+0x6d8), an mfir target copy (+0xef1) and an mtir emission (+0x110e),
and duplicates a scalar-negation target copy. These are compiler
tail-merging/reordering effects, not missing source operations.

The shifted hypothesis actually has the complete original 80-byte
general setup at [0x7e,0xce), 93 bytes earlier than [0xdb,0x12b).
76 raw bytes match; after normalizing only the three authenticated
direct-call displacements, all 80 match. This gives no original-offset
credit. Its original scalar spill slots and actual argument-flow
validation demonstrate that the two ownership constraints can
coexist in a 588-byte frame. Restoring the original block order is
still required, and the result is compiler-sensitive.

## Global allocator evidence

In the checked direct reconstruction the scalar receiver pseudo370
has four references, frequency332 and live length20. GCC's global
allocation sort priority (floor(log2(refs)) * freq / live length)
is 33.2, exceeding the general address-field pseudo736's priority
21 (two references, frequency504, live length24). The scalar receiver
therefore evicts local EBX allocations first. In the placed
late-reread form, the receiver lives longer and loses the allocation
competition. The original checked receiver must be retained, rather
than replaced with that late reread.

The aggregate removes the scalar receiver from the register
competition through its local capture object. The general
address-field pseudo743 wins EBX at density21, as in the
trace-only compiler. The shifted source increases the address-field
frequency to1568 (pseudo738, density65.3333), allowing EBX eviction
without aggregate storage; block reordering is the consequence.
In the shortened hypothesis pseudo739 is the mask owner and evicts
EBX at density29.3333. The trace compiler and untouched Jan25
configured compiler emitted identical complete object files for
all three hypotheses. Pseudo numbers are specific to each build.
No modified compiler is used to score or accept a reconstruction.

The next high-value task is to recover the original independent
guard, dispatch/return ordering and checked pointer captures together,
while preserving the original exception regions and protected
negation regions. Do not equate local structural recovery with
strict whole-function progress.

## Final search and protected validation

The completed search contains 926 candidate compilations plus nine
independent validation builds, all successful. The 935 scored objects
produce 195 distinct relocated general-function bodies. Of these, 271
have the original extent (43 distinct bodies); every original-size
object passed relocation/literal authentication and was compared at
the original offsets. The maximum remains 3852/7990, with 18 objects
reproducing the protected body digest. No variant is promoted.

The tests include separate output references, independent and shared
scalar/dispatch captures, capture objects and unpacking, pointer-return
matchers, original and alternative guard/return shapes, address
lifetimes, branch-frequency comparisons and emission ownership.
All 270 host tests pass. Each of the three historical compilers passes
the ten protected IR2Asm unit checkpoints and the structural diagnostic.
The configured partial suite passes 10/10 with no unverified results
or regression failures (12296/22502 within those partial experiments).
The broader legacy manifest was also exercised with the period
compiler, but contains unverified candidates; it is not the configured
partial suite and is not claimed to pass.
