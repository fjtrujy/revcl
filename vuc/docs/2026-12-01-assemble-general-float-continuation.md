# General expression assembler: shared floating-point negation emission

This follow-up continues from [the recursive continuation reconstruction](2026-12-01-assemble-general-recursive-continuation.md), particularly the original-length SharedRecursiveLikely and the 8014-byte SharedRecursiveNear.

## Authenticated first checkpoint

`AssembleExprGeneralSharedFloatEmissionDec01.cpp` uses an inline subtraction-emission helper for both actual `vf00` paths. It recovers the original 23-byte shared Float4/scalar argument setup while retaining the earlier exact 17-byte recursive continuation, both integer type allocations, the Sub spill, the 16-byte post-copy interval, all 252 ordered direct calls and the original 588-byte frame.

| Property | Original | SharedRecursiveLikely | SharedFloatEmission |
| --- | ---: | ---: | ---: |
| Extent | 7990 | 7990 | 7996 |
| Equal-offset instruction bytes | 7990 | 1079 | 794 |
| Ordered direct calls | 252 | 252 | 252 |
| Recursive setup bytes | 17 | 17 | 17 |
| Float emission setup at corresponding call | 23 | different target | 23 |
| Protected constructor offset | 6241 | 6244 | 6244 |
| Following allocation | 6262 | 6265 | 6265 |
| Cleanup pad | 7972 | 7972 | 7978 |
| LSDA matching bytes | 21 | 17 | 16 |
| Float4 final c_str to next suffix constructor interval | 78 | 74 | 75 |

The shared setup is at original offset 6539 (+0x198b), or address 0x08053b8b. In the first diagnostic it is at offset 6543. Both actual suffix paths enter the same argument setup before the scalar emission call:

```asm
mov [esp+0x8], eax
mov edx, 0x08072bc6
mov eax, [ebp+0x14]
mov [esp+0xc], ecx
mov [esp+0x4], edx
mov [esp], eax
```

The Float4 prefix supplies the `vf00` literal, value text and destination text, then jumps into the shared setup. The scalar predecessor loads the corresponding zero-register text, value and destination from its own frame slots. The empty and nonempty suffix paths converge separately before their respective prefixes. The scalar prefix itself now matches the original instruction encoding. The Float4 prefix has different register selection and store order, and its channel mask is captured earlier; the 7996-byte diagnostic is not a full reconstruction.

The optional verifier checks the actual instruction boundaries, call anchors, suffix guard and return edges, exact shared setup, frame/literal argument provenance and outgoing stack stores from both predecessors. It does not merely search for a byte substring, change the strict comparator or award strict partial credit. Mutation tests reject incorrect literals, stores, shared target, suffix return and shared setup.

The unchanged Jan25, Dec06 and period historical wrappers reproduce relocated SHA-256 `a8d73eaab142a1756ec10141713b1f8f8a0b58d1749d8d19a880256e9928da3b`, 440 verified relocations and 410 literal bytes. The LSDA rows remain `[[76,6140,0,0],[6244,5,7978,0],[6265,1731,0,0]]`. The selected strict partial checkpoint is still 1918/7990.

Example verification using the historical compiler wrapper:

```sh
"$COMPILER" -O2 -frename-registers -falign-jumps=2 -I vuc/src \
  -c vuc/probes/AssembleExprGeneralSharedFloatEmissionDec01.cpp -o /tmp/shared-float.o
python3 vuc/scripts/match_call_sequence_diagnostic.py \
  --object /tmp/shared-float.o \
  --config vuc/config/assemble_expr_general_shared_float_emission_diagnostic_dec01.json
```

The helper and channel value capture are reconstruction hypotheses, not an authenticated original source API. The remaining target is original placement, mask lifetime and complete exception metadata while preserving both shared continuations.

## Compilation-unit context checkpoint

`AssembleExprGeneralSharedFloatUnitNearDec01.cpp` places the recovered expression body and float helper alongside the genuine neighbouring assembler implementations. The experiment uses external `AssembleFunCall` linkage, the captured register constructor signatures and constant-expression constructor body ownership. It does not replace the independently accepted neighbouring functions.

All three historical wrappers reproduce SHA-256 `117dd528f0d77089a78c6ac5af649f90c548abb33bbde53599b8a28189f773c6`, 440 verified relocations and 885 authenticated literal bytes across the compilation unit. The function is 7992 bytes, with 1434 equal-offset bytes, all 252 direct calls and the original frame and spill ownership. Both shared setups are now at their original offsets: recursive 4102 and floating-point 6539 (`0x08053b8b`), with calls at 4119 and 6562 respectively. The protected constructor and subsequent allocation are one byte early (6240 and 6261), the cleanup pad is two bytes late (7974), and the LSDA rows are `[[76,6136,0,0],[6240,5,7974,0],[6261,1731,0,0]]`. Sixteen of the 21 LSDA bytes match.

This remains a diagnostic: neither the neighbouring bodies nor this expression body earn additional strict byte credit from the combined compilation unit. The selected strict floor remains 1918/7990.

## Original-extent complement

`AssembleExprGeneralSharedFloatUnitExtentDec01.cpp` independently retains both byte-exact shared instruction sequences, all 252 ordered direct calls, the original 588-byte frame and integer spill/reload contract, and restores the 7990-byte extent and original cleanup pad at 7972. The source variation names the unary operator receiver and tests the integer-negation branch as unlikely within the existing unlikely unary guard. All three historical wrappers reproduce SHA-256 `55952d5d4e3cf9d5eaa4c3c25ce1144fb4bd2fce5199ff3f7af049f82bc202f0` (951 equal-offset bytes, 440 relocations, 885 authenticated literal bytes).

The shared recursive and float setups now start at 4099 and 6537 rather than 4102 and 6539, respectively. The protected constructor/allocation starts are 6238/6259. Its LSDA is `[[76,6134,0,0],[6238,5,7972,0],[6259,1731,0,0]]`, with 17/21 matching bytes. This original-extent variant and the 7992-byte original-placement unit variant are complementary diagnostics; neither changes the selected strict floor.

## Complete predecessor audit

The optional float continuation contract now verifies all four original emission predecessors and both empty/nonempty suffix outcomes. Scalar generated-zero falls through to the shared 23-byte argument setup; scalar `vf00` and Float4 `vf00` jump directly into that setup; Float4 generated-zero prepares its complete six-argument vector and jumps to the same `Add` call. For each predecessor the verifier checks the suffix result rejoin, actual branch targets and argument provenance from the expected frame slots and authenticated literals. All three retained diagnostics pass the expanded checks under all three historical compiler wrappers. The original-placement unit reproduces the scalar `vf00` jump at 6899 and both shared call addresses, but its Float4 generated-zero jump is five bytes late and its Float4 `vf00` jump two bytes late. Its predecessor instruction encodings still differ. The new mutation cases reject wrong scalar/Float4 edges and incorrect outgoing operand ownership.

## Remaining layout delta

The original-placement unit matches 38 of the original 252 call offsets, against 14 for the first shared-float experiment and 23 for the exact-extent unit variant. The Float4 generated-zero path's complete argument-preparation instructions match the original encoding, but the path is displaced by five bytes: call 223 is at its original 7233, call 224 is at 7266 instead of 7261. The early full channel load in the alternative `vf00` branch causes this shift; the shortened mask handling later compensates three bytes, leaving two extra bytes in the function and cleanup location. Scalar `vf00` has the correct shared jump address but different mask/value register ownership (ESI/EBX instead of original EDI/ESI). Late-mask variants restore the original 7990-byte extent but frequently merge first into scalar `vf00`'s value-store instruction, instead of jumping directly into the original shared argument setup. This is a genuine control-flow difference, not accepted by the continuation audit. The next source target is the distinct mask and string-value lifetimes across the typed negation paths, followed by the remaining one-byte protected-constructor placement.

Follow-up: [typed negation mask lifetimes](2026-12-01-assemble-general-mask-lifetimes.md) recovers both exact vf00 prefixes and complete displaced integer and Float4 regions.
