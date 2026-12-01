# General expression assembler: independent memory ownership

The starting point is `AssembleExprGeneralCapturedOwnershipDec01.cpp` (1008/7990 strict bytes, 588-byte frame, 253 direct calls). The experiments retain the existing compiler recipe and the authenticated literal/reference maps. No manual instruction bytes, forced register assignments, artificial padding, or changed alignment flags are used.

## Retained results

| Source suffix | Extent | Strict bytes | Frame | Direct calls | Ordered call edits | LSDA equal bytes | Cleanup pad offset |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Original | 7990 | 7990 | 588 | 252 | 0 | 21 | 7972 |
| CapturedOwnership | 7990 | 1008 | 588 | 253 | 1 | 16 | 7972 |
| SharedEmission | 7990 | 1873 | 588 | 253 | 1 | 16 | 7972 |
| IndependentMemory | 7982 | ineligible | 588 | 252 | 0 | 16 | 7964 |

`AssembleExprGeneralSharedEmissionDec01.cpp` is the stronger strict checkpoint, gaining 865 bytes. Its authenticated relocated function SHA-256 is `3cbd7a08dca11fce2c08fd65f91bac9d84948bcd4e97e57764f4b4066847b194` (441 relocations, 410 verified literal bytes). The remaining extra copy is at +0x251.

`AssembleExprGeneralIndependentMemoryDec01.cpp` is a separate structural diagnostic. Its authenticated relocated function SHA-256 is `19dd4ae07b0da759878f4ee6a4cf9540e317af40c92e563b0bf41b4f105a76d2` (440 relocations, 410 verified literal bytes). It has 387 equal bytes at original offsets, but receives **no strict partial credit** because its extent differs from the original by eight bytes. The entire ordered sequence of direct call destinations is equal, not merely the call count. Both candidates reproduce on the January 25 and December 6 configured historical wrappers and the archived period wrapper.

## Ownership evidence

The original shared four-operand emission tail (decompiler label `LAB_08052e88`) serves indexed integer loads and constant boolean expressions. The shared three-operand tail (`LAB_0805330e`) serves unindexed integer loads and `mtir`. Preserving the actual evaluated format arguments and common continuations yields the strict improvement without changing the optimization recipe.

With separate top-level memory checks, direct construction of the unindexed `Register` eliminates the intermediate `MLGameString` copy but GCC merges genuine formatter/conversion paths. RTL dumps show that the distinct conversion calls exist at `25.postreload` and merge during `26.flow2` when their hard-register instruction suffixes coincide. Changing compiler optimization flags to suppress that pass is not the proposed solution.

The independently scoped indexed and unindexed paths under a common memory-kind dispatch, together with direct construction of the unindexed result, preserve all three original formatter-to-string conversions. Original conversion call offsets are +0x233 (unindexed), +0x6d8 (indexed), +0x9ba (scalar register); the diagnostic emits +0x243, +0x6ee, +0x9cc. The corresponding temporary stack slots remain -0x198, -0x164 and -0x130. This recovers the independent call paths without forcing registers, though their argument scheduling and exact bytes still differ.

## Exception ranges

Original rows: `[[76,6137,0,0],[6241,5,7972,0],[6262,1728,0,0]]`.
SharedEmission: `[[76,6150,0,0],[6251,5,7972,0],[6266,1724,0,0]]`.
IndependentMemory: `[[76,6142,0,0],[6243,5,7964,0],[6258,1724,0,0]]`.

Thus the diagnostic brings the protected call within two bytes of the original, but neither result establishes exact exception-table bytes or exception behavior. The remaining allocation-region discrepancy includes the original late load of the unary operand child from the receiver, versus capturing that pointer earlier. Reference/value ownership and real constructor/factory forms are being explored separately from the memory conversion work.
