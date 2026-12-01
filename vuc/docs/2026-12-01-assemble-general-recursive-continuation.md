# General expression assembler: shared recursive continuation

This follow-up starts from `AssembleExprGeneralNegationSpillExtentDec01.cpp` and the 8002-byte near-position experiment described in [integer-negation spill ownership](2026-12-01-assemble-general-negation-spill.md).

## Authenticated checkpoint

`AssembleExprGeneralSharedRecursiveExtentDec01.cpp` preserves the recovered allocation ownership and now reproduces the original shared recursive argument setup. It is an independent structural diagnostic, not a selected strict partial checkpoint.

| Property | Original | NegationSpillExtent | SharedRecursiveExtent |
| --- | ---: | ---: | ---: |
| Function extent | 7990 | 7990 | 7990 |
| Stack frame | 588 | 588 | 588 |
| Ordered direct calls | 252 | 252 | 252 |
| First integer type in EBX | yes | yes | yes |
| Sub spill | -0x1c4 | -0x1c4 | -0x1c4 |
| Second integer type spill | -0x1c8 | -0x1c8 | -0x1c8 |
| Post-copy interval, exact bytes | 16 | 16 | 16 |
| Shared argument setup, exact bytes | 17 | not shared | 17 |
| Post-allocation negation tail extent | 43 | 60 | 43 |
| Cleanup-pad offset | 7972 | 7972 | 7972 |
| LSDA equal-offset bytes | 21 | 17 | 17 |
| Protected constructor offset | 6241 | 6228 | 6244 |
| Following allocation offset | 6262 | 6249 | 6265 |
| Function equal-offset bytes | 7990 | 988 | 1043 |

The exact shared setup, at original offset 4102 and diagnostic offset 4105, is:

```asm
mov [esp+0x8], eax
mov ecx, [ebp+0xc]
mov edi, [ebp+0x8]
mov [esp+0x4], ecx
mov [esp], edi
```

The unary-plus path loads the outgoing instruction-list argument and the child expression before entering this sequence. The integer-negation path initializes the new binary expression, writes the instruction-list argument and jumps directly into the same sequence. The relative jump from negation into the continuation has the original encoding. The following self-recursive call is displaced by three bytes together with the continuation.

The recovered negation tail has the original 43-byte extent, but the Sub reload and child load use ECX/ESI rather than EBX/ECX. This is not a completely byte-identical negation region.

## Source and compiler findings

The important source change is in the scalar integer-cast `mtir` branch, between negation and unary-plus in the compiler's pre-crossjump instruction order:

* Bind the actual `GenTmp("tmp")` result to a named const MLGameString reference before building the temporary Register.
* Capture the component suffix text, value text and destination text separately before the actual `InstructionList::Add` call.
* Keep the independent memory-result conversions, checked scalar-memory owner, separate source recursive returns and recovered allocation slots.

A direct named temporary alone reproduced the original-length shared continuation with different target/sret registers (8/17 setup bytes). Explicit text ownership also recovered the original registers and store order, at the same extent and protected-call offsets.

A separate trace-only build of historical GCC's reload pass logged its existing spill-register selection decisions without changing them. Four comparison objects reproduced byte-for-byte with the untouched compiler. The trace indicated that outgoing recursive arguments depend on the round-robin reload-register state across intervening logical-not and scalar-cast regions; simple equivalent aliases at the recursive call alone generally did not change it. The audit compiler is a scratch research tool, not an acceptance compiler.

Earlier direct-return alternatives reproduced the 17-byte sequence and the spill slots together, but introduced three additional ordered calls. Explicit common recursive labels tended to share a 24-byte argument setup instead of the original 17-byte setup. The selected diagnostic avoids both problems. Its branch-likelihood hint remains a reconstruction hypothesis, not a recovered original annotation.

## Verification

Compile and check the new manifest using the unchanged configured Jan25, Dec06 and archived period wrappers. For example, with `COMPILER` set to the historical wrapper:

```sh
"$COMPILER" -O2 -frename-registers -falign-jumps=2 -I vuc/src \
  -c vuc/probes/AssembleExprGeneralSharedRecursiveExtentDec01.cpp -o /tmp/shared-recursive.o
python3 vuc/scripts/match_call_sequence_diagnostic.py \
  --object /tmp/shared-recursive.o \
  --config vuc/config/assemble_expr_general_shared_recursive_extent_diagnostic_dec01.json
```

All three wrappers reproduce relocated SHA-256 `fe7501729a191e5af9340e7d19d04e0557d50e768a1dcf459c084d2edc5c9e2e`, 440 authenticated relocations and 410 verified literal bytes. The original-function manifest remains at 7990 bytes.

The optional continuation contract verifies actual instruction boundaries, unique unary-plus branch, allocation field stores and relative negation jump, argument frame loads and outgoing stack stores, and the self-recursive call destination. It records both encodings and offset positions. Negative tests reject changed predecessors, incorrect argument stores and wrong destinations. The ordered-call and spill checks are not weakened.

The LSDA rows are still `[[76,6140,0,0],[6244,5,7972,0],[6265,1725,0,0]]` rather than the original `[[76,6137,0,0],[6241,5,7972,0],[6262,1728,0,0]]`. The outstanding task is to recover original instruction placement and the remaining register ownership without losing the shared setup. The strict selected `LikelyReturn` checkpoint remains 1918/7990; its extra string-copy call is still present. No diagnostic equal-offset bytes are promoted to strict credit.

## Higher-overlap alternative

`AssembleExprGeneralSharedRecursiveLikelyDec01.cpp` combines the shared-continuation source with the by-value Sub/BinOp operator constructor inputs, a const-reference Register channel parameter, and the fallback likelihood hypothesis from the stronger strict checkpoint. It independently produces 1079/7990 equal-offset bytes (rather than 1043), with the identical spill ownership, 17-byte shared setup, 43-byte tail, 252 ordered direct calls, extent, frame and LSDA rows. All three untouched historical wrappers authenticate the relocated digest `6fcf2950ccee4fe45640a3e94671e723108c0df234e0c5d1497f0e4f3dbd0fa6`, 440 relocations and 410 literal bytes. The separate `assemble_expr_general_shared_recursive_likely_diagnostic_dec01.json` contract excludes it from strict credit. This alternative retains the speculative likelihood annotation; the original annotation is not established by this match.

## Near-position alternative with the shared continuation

`AssembleExprGeneralSharedRecursiveNearDec01.cpp` exchanges the actual Float4 negation return for the common target return, and makes logical-not return the target directly. All three historical wrappers independently authenticate 1889 equal-offset bytes in the 8014-byte candidate, 441 relocations, 410 literal bytes and relocated SHA-256 `9f36004c6d961a45e27f456a851c890fab79696c0bde5d4b003eeb0c52531d8c`. The stack frame remains 588 bytes, all 252 direct calls match in order, and the original spill slots, 16-byte post-copy interval and exact 17-byte shared recursive setup remain intact. Protected constructor/allocation offsets are 6240/6261 (one byte early), cleanup is 7996 (24 late), and the shared recursive call is 4122 (three late). The LSDA rows are `[[76,6136,0,0],[6240,5,7996,0],[6261,1753,0,0]]`, 16/21 equal-offset bytes.

Call offsets 192 through 239 mostly realign after integer negation. The interval between calls 239 and 240 then expands by 23 bytes: at original address 0x08053ff9 the no-suffix float-negation path prepares two arguments and jumps to the shared emission tail at 0x08053b8b. In this alternative the corresponding path instead prepares all outgoing arguments and jumps to a different shared tail. The next local target is the shared Float4/scalar negation emission continuation, not artificial padding or a change to the strict comparison. The additional byte of excess extent is elsewhere in the final interval. This is diagnostic only; the original-length shared alternatives and strict checkpoint remain unchanged.

Follow-up: [shared floating-point negation emission](2026-12-01-assemble-general-float-continuation.md) verifies the exact 23-byte emission setup alongside the recursive continuation.
