# General expression assembler: recursive continuation placement

This follow-up continues from the [register-owned channel formatter](2026-12-01-assemble-general-mask-lifetimes.md). The strict comparison and acceptance rules are unchanged.

## RegisterReturn checkpoint

`AssembleExprGeneralSharedFloatRegisterReturnDec01.cpp` uses an independent function-call predicate with an explicit alternative target return, and treats the actual constant-expression predicates as unlikely. The likelihood classification remains a source reconstruction hypothesis. This restores the original logical-not final outgoing name-pointer store and jump into the common return copy setup at offset 70.

The new original-length implementation has 2022/7990 strict equal-offset bytes, all 252 ordered direct calls, the original 588-byte frame, 440 verified relocations and 885 authenticated literal bytes. The entire 767-byte Float4 region at 7195..7962 is exact at identical original offsets, and both shared setup sequences and both exact vf00 predecessor prefixes are preserved. The scalar late mask read remains present with 54/57 floating-point direct call offsets.

| Property | Original | RegisterOwner | RegisterReturn |
| --- | ---: | ---: | ---: |
| Function extent | 7990 | 7990 | 7990 |
| Recursive setup | 4102 | 4108 | 4103 |
| Protected constructor | 6241 | 6240 | 6240 |
| Float setup | 6539 | 6539 | 6539 |
| Cleanup pad | 7972 | 7972 | 7972 |
| LSDA equal bytes | 21 | 17 | 17 |

Every logical-not and integer-negation call from original offset 5841 through 6262 is now uniformly one byte early. The 222-byte integer body excluding its final jump matches after direct-call relocation normalization; the jump still reaches the independently verified shared setup, but its relative displacement differs. All three historical wrappers reproduce relocated SHA-256 `51794d12b9b75abe08f411de0358be7789837d28d9dc28ace6b5c79dcbeb6e03`.

The first shared return cleanup in the previous checkpoint had compiler-generated loop alignment before its subl instruction. GCC's historical compute_alignments heuristic applies loop alignment to a fall-through block if the incoming branch frequency exceeds twice the fall-through frequency. The altered actual dispatch and return condition removes that alignment, but changes other placement decisions. No explicit padding or inline assembly is used.

## UniformDisplacement complementary checkpoint

`AssembleExprGeneralSharedFloatUniformDisplacementDec01.cpp` independently reconstructs the complete 227-byte integer region, including its final relative jump, after direct-call relocation normalization. Both the integer region and its shared recursive setup are uniformly one byte early (6082 and 4101 respectively); the protected constructor remains at 6240. The entire 767-byte Float4 region is still exact at its original offset, the original extent is 7990, and all 252 direct calls and both emission predecessor prefixes are preserved. This alternative has 1981 strict equal-offset bytes and 52/57 original floating-point call offsets, so it is a complementary diagnostic rather than the selected partial. In particular its scalar mask scheduling is not as close as RegisterReturn. The three historical wrappers independently reproduce relocated SHA-256 `1a8e4dab9518da9322afc006db34af8eba380a0ac535239a9456ed73354c86a8`.
