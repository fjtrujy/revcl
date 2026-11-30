# November 30: ExportSymbols original extent and exception cleanup

`ExportSymbols(ASTModule*)` at 0x08070340 now matches **4400/4583**
strict original-offset bytes (96.01%, 183 remaining). This replaces the
567-byte protected partial; the 4621- and 4573-byte diagnostics remain
historical source hypotheses. No whole-ELF score is available.

## Structural reconstruction

The 4621-byte combined lifetime candidate had the original stack frame and
embedded list receivers, but its two declaration bodies unwound through
separate scope-pop landing pads. The original constructor-failure cleanup
also calls `std::basic_streambuf<char, std::char_traits<char> >::~basic_streambuf()`
(base destructor, D2) at +0x10e0, whereas the candidate inlined that operation.
The ordinary and fully constructed stream cleanup paths are inlined in the
original. These are distinct lifetime contracts, not alignment differences.

First, a lexical block around the scoped function declaration ends its
lifetime before the switch break. The matching guard cleanup can then be
shared with the variable arm. The intermediate extent is 4579, with
4196 overlapping original-offset bytes, 4046 mapped non-padding bytes,
30 suffix constructors, 256 relocations, 15/17 original call-site ranges
and 95/109 original LSDA bytes. The function-only block gives the same
machine code as a nested block in both arms. It remains a wrong-size
research seed, not a strict partial.

Second, restore independent formatter ownership so the compiler need not
increase its global inlining budget to inline the entire writer. Mark the
real ChannelSuffix helper always-inline and explicitly forward the signed
integer insertion using the historical C++ library's actual behavior:

```cpp
static inline __attribute__((always_inline)) std::ostream &WriteInt(
    std::ostream &out, int n)
{
    std::ios_base::fmtflags fmt = out.flags() & std::ios_base::basefield;
    if ((fmt & std::ios_base::oct) || (fmt & std::ios_base::hex))
        return out << static_cast<unsigned long>(static_cast<unsigned int>(n));
    return out << static_cast<long>(n);
}
```

This is the behavior of `operator<<(int)` in the historical libstdc++ 3.3
`ostream` header (including the unsigned conversion in octal/hex modes).
No installed header was modified. The source-level forwarding and suffix
helper recover all 30 genuine suffix constructors while the normal
`-O2 -frename-registers` inliner retains the original out-of-line D2 call in
constructor failure. No extra alignment, register bindings, assembly,
artificial padding, scorer changes or synthesized machine bytes were used.
The source spelling is a reconstruction hypothesis, not proof of history.

## Verification

Accepted partial source: `probes/ExportSymbolsScopeCleanupNov30.cpp`.
Manifest: `config/export_symbols_scope_cleanup_partial_nov30.json`.
The Type table at 0x08077b60 is 28/28, with all seven authenticated pointer
relocations. All 257 function relocations and 131 literal bytes are
validated with the unchanged strict matcher. All three compilers
(Jan25/Dec06 configured GCC snapshots and recovered period GCC 3.3.3)
produce identical relocated code, SHA256
`d9b1e33bbc0c9edbff78f545d304bcd6c2624b0a9badc449da4a2b04ccc18de6`.
The relocated original-offset match is 4400/4583; the separately mapped
instruction diagnostic gives 4108/4574 non-padding bytes, 37 rejected
transfer bytes. The original and candidate each have 1046 non-padding
instructions. Neither diagnostic metric substitutes for strict coverage.

The original ExportSymbols FDE augmentation points to 0x0808a494.
All 17 call-site start/length/landing/action records reproduce exactly,
including a single shared formatting-exception landing pad at +0x119d.
The entire 109-byte candidate LSDA equals the original 109-byte range
at that address, SHA256
`91bab4d5e8f2765de62cfce04f623a45a41eee4f11987b46dbcf118fa7f4610d`.
This is target-local data/unwind verification, not raw linked `.eh_frame`
or whole-file identity. Source SHA256:
`dc08ce6a457510447b98444d6e1fdab5513e38399e5fba593d4b905e10c867f0`.

| Checkpoint | Extent | Mapped / 4574 | Strict bytes | LSDA call sites / distinct nonzero pads |
| --- | ---: | ---: | ---: | ---: |
| Previous selected partial | 4583 | 2552 | 567 | not remeasured |
| Combined lifetime | 4621 | 4056 | ineligible | 17 / 9 |
| Scoped cleanup | 4579 | 4046 | ineligible | 17 / 8 |
| Selective inline + scope | 4583 | 4108 | 4400 | 17 / 8 |

## Remaining differences

The first mismatches are at +0x1f9 in the match-stack growth stores.
Changing the actual Resize store order to capacity-before-length is a
useful structural control, but it produces 4397/4583 rather than 4400.
Further residual clusters are register renaming and scheduling around the
normal stream destructor (+0x51f), function parameter count/vector
receiver (+0x8b9), and exceptional destructor stores (+0x10e5 onwards).
The original extent, exception topology, and all 109 LSDA bytes are now
recovered, so later rounds can focus on the remaining register ownership
without repeating a broad alignment search. Preserve the 4400 checkpoint
unless a new original-size and fully authenticated candidate improves it.

## Local diagnostics

The bounded experiment generators, original LSDA decoder, raw trial
ledgers, three-compiler verification, and exact/partial suite reports are
in `tmp/vuc-agent89/` and `tmp/vuc-agent89/results/`. Original archive SHA256
`dacfbeaf4efcde68d45b186c5ed55316fe1a21d1f0aa4350c78580934daf6680`.

348 generated trials were recorded across nine bounded families, including
compile failures, repeated emitted code and rejected extents; 31 completed
strict original-length comparisons. The later structural refinements did
not exceed 4400 bytes. Both configured exact suites pass 59/59 functions
(55052/55052 bytes). Both configured partial suites pass 12/12 experiments
(13758/32195 bytes, zero unverified candidates and zero regressions).
The period compiler independently verifies the selected permanent source.
All 255 host unit tests pass, including the new recipe/data protection test.
The full legacy and archived exact suites and native runtime CTest were not
rerun; no accepted exact recipe or production runtime source was changed.
