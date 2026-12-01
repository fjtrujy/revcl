# General expression assembler: typed negation mask lifetimes

This investigation continues from the [dual-continuation diagnostics](2026-12-01-assemble-general-float-continuation.md). The independently verified original-placement and original-extent checkpoints remain unchanged.

## Typed negation milestone

`AssembleExprGeneralSharedFloatMaskLifetimeDec01.cpp` uses the ordinary direct Float4 `vf00` emission, retaining the deferred channel read and scalar value-capture helper. The scalar generated-zero condition is classified as likely. This is a source reconstruction hypothesis, not proof of the original annotation. The altered register allocation restores the exact scalar and Float4 `vf00` operand prefixes (ESI and EBX respectively), and all four emission edges reach their original corresponding continuation. The two exact 17- and 23-byte shared instruction sequences are retained.

The complete integer negation region and Float4 emission region now match after adjusting only the direct-call relocation displacements. All other instructions, including relative branch encodings, match at corresponding offsets:

| Region | Original start | Candidate start | Size | Calls | Exact non-call bytes |
| --- | ---: | ---: | ---: | ---: | ---: |
| Integer negation | 6083 | 6086 | 227 | 7 | 192 |
| Float4 negation (recursive call through final suffix branch) | 7195 | 7199 | 767 | 28 | 627 |

The normalized instruction-region verifier authenticates every instruction boundary and direct call target, and permits external branches only to the independently verified shared continuations. It rejects modified immediate, register, memory or relative branch instructions. This is separate structural evidence; it does not change the strict comparator or award original-offset credit.

The Float4 channel test is the original memory byte-test, with the full mask loaded after both string extraction calls. The entire suffix construction keeps the original single mask snapshot and per-component tests. The final Float4 c_str-to-suffix-constructor interval is the original 78 bytes. The scalar `vf00` prefix has recovered the original ESI value store, but the scalar mask itself is still captured earlier than in the original.

| Property | Original | UnitNear | MaskLifetime |
| --- | ---: | ---: | ---: |
| Extent | 7990 | 7992 | 7994 |
| Equal-offset bytes | 7990 | 1434 | 795 |
| Frame | 588 | 588 | 588 |
| Ordered calls | 252 | 252 | 252 |
| Recursive setup | 4102 | 4102 | 4105 |
| Float setup | 6539 | 6539 | 6543 |
| Protected constructor | 6241 | 6240 | 6244 |
| Cleanup pad | 7972 | 7974 | 7976 |
| LSDA matching bytes | 21 | 16 | 16 |

All three historical wrappers reproduce relocated SHA-256 `89c8d123e79cb6c2d3dff3078711f92555ed1467024b8f1362f93142a0011fed`, 440 verified relocations and 885 authenticated literal bytes. The LSDA rows are `[[76,6140,0,0],[6244,5,7976,0],[6265,1729,0,0]]`. The 3-byte displacement before the now-exact integer region induces one compiler alignment byte after it, so correcting the earlier placement is a promising route to both the original extent and exception table. The selected strict floor remains 1918/7990.

Example verification using the historical compiler wrapper:

```sh
"$COMPILER" -O2 -frename-registers -falign-jumps=2 -I vuc/src \
  -c vuc/probes/AssembleExprGeneralSharedFloatMaskLifetimeDec01.cpp -o /tmp/mask-lifetime.o
python3 vuc/scripts/match_call_sequence_diagnostic.py \
  --object /tmp/mask-lifetime.o \
  --config vuc/config/assemble_expr_general_shared_float_mask_lifetime_diagnostic_dec01.json
```

For scratch experiments, removing the later unrelated owner functions and unused stream/vector declarations while retaining BroadcastMove and AssembleExprReg in their existing source order reproduces the relocated function SHA of the two prior unit checkpoints and the deferred-mask variant. This reduces compile cost. Every retained checkpoint is rebuilt in the full unit with all three wrappers.

## Original-length checkpoint

`AssembleExprGeneralSharedFloatPlacedDec01.cpp` restores the original 7990-byte extent and cleanup pad at 7972. Its complete 767-byte Float4 negation region at offsets 7195..7962 now matches at identical original offsets, including direct-call and branch displacements. Both shared setup sequences, all four floating-point predecessor edges, both `vf00` prefixes, all 252 ordered direct calls and the integer allocation ownership are preserved. The integer body excluding its final five-byte jump is 222 bytes, exact after direct-call relocation normalization. The final jump reaches the verified shared recursive setup at 4108 instead of 4102; the earlier `SharedFloatMaskLifetime` diagnostic remains the independent complete 227-byte region checkpoint.

The protected constructor is now one byte early (6240 vs 6241), as is its following allocation (6261 vs 6262). The LSDA rows are `[[76,6136,0,0],[6240,5,7972,0],[6261,1729,0,0]]`, with 17/21 identical bytes. The two remaining typed-negation placement differences are the recursive setup (+6) and protected constructor (-1), not an excess function extent. The source hypothesis uses a distinct logical-not return, an unlikely binary dispatch, an unlikely integer-negation predicate, direct `mtir` text operands and a live unindexed memory-type reference. The likelihood hints remain hypotheses, not proof of the original source.

The three historical wrappers independently reproduce SHA-256 `9498d7c2556e4d3f2b123506c76cf93da2fe1c2e38506ed445d9a02761bfee1a`, 440 verified relocations and 885 authenticated literal bytes. The strict original-length checkpoint rises from 1918 to 1970/7990; no region-only bytes are added to that score. The separate `shared_float_placed_diagnostic` manifest enforces the placed Float4 region and relocated 222-byte integer body without relaxing the earlier full-region contract.

## Register-owned channel formatter

`AssembleExprGeneralSharedFloatRegisterOwnerDec01.cpp` expresses the scalar operands through `Register::Text()`, `Register::Mask()` and `Register::ChannelText()`. This genuine receiver-lifetime hypothesis restores the late scalar `vf00` mask snapshot after both `c_str` calls: the destination string pointer is saved, the target register is reloaded from `[ebp+0xc]`, and EDI receives its channel field from `[receiver+4]`. The receiver is EAX rather than original ESI, but the mask is now in the original EDI and the exact `vf00` prefix still loads the value into ESI. The generated-zero branch retains the same call sequence. Fifty-four of the 57 floating-point call offsets now match; remaining calls 202, 204 and 212 have displacements +6, -6 and -5. The first suffix-bit selection/scheduling still differs, and the two earlier placement differences and 17/21 LSDA match remain unchanged. The full 767-byte Float4 region is exact at its original offset, not merely normalized.

All three historical wrappers independently reproduce SHA-256 `8ad1aa32f496c6a92fb266f973020f95ce41131839b6f35da83f01a83f1f841d` and 2004/7990 equal-offset bytes with 440 relocations and 885 authenticated literal bytes. The selected strict floor advances from 1970 to 2004. The other typed negation probes remain preserved for their complementary diagnostic contracts.

## Final suffix-guard alternative

`AssembleExprGeneralSharedFloatRegisterSuffixDec01.cpp` separately reconstructs the earlier `mfir` channel suffix with a default-empty result and a nonempty-mask guard, retaining the register-owned scalar formatter. All three historical wrappers independently reproduce SHA-256 `8d958c7c2a1f4b466a0c5ecf9c81fe90aa70b41e4c22d58450ba31324f6e4f68`, 2009/7990 equal-offset bytes, 440 relocations, 885 authenticated literal bytes and the placed typed-negation contracts. The selected protected floor remains 2004, which passed both complete configured partial suites; this last alternative is retained separately rather than promoting it without another full regression run. The protected constructor remains one byte early, the recursive shared setup remains six bytes late, and LSDA remains 17/21.
