# General expression assembler: integer-negation spill ownership

Follow-up to [independent calls](2026-12-01-assemble-general-independent-calls.md). The source forms and branch likelihoods remain reconstruction hypotheses. The selected strict comparator, compiler recipe (`-O2 -frename-registers -falign-jumps=2`), and authenticated literal/reference maps are unchanged. No assembly insertion, forced registers, or padding is used.

## Independently reproduced checkpoints

| Source suffix | Extent | Equal original-offset bytes | Frame | Direct calls | Ordered call edits | LSDA equal bytes | Cleanup pad offset |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Original | 7990 | 7990 | 588 | 252 | 0 | 21 | 7972 |
| NamedMemoryTemporary | 7990 | 1883 | 588 | 253 | 1 | 16 | 7972 |
| LikelyReturn | 7990 | 1918 | 588 | 253 | 1 | 16 | 7972 |
| NamedMemoryLSDA | 7974 | 616 (diagnostic) | 588 | 252 | 0 | 18 | 7956 |
| NegationSpillOwner | 7984 | 412 (diagnostic) | 588 | 252 | 0 | 16 | 7966 |
| NegationSpillExtent | 7990 | 988 (diagnostic) | 588 | 252 | 0 | 17 | 7972 |

`LikelyReturn` changes the likelihood of the non-function-call fallback test. It gains 35 strict bytes with the original extent and cleanup pad, but retains the excess string copy. `NegationSpillOwner` restores all original ordered direct calls and the actual integer-negation allocation storage, using separately scoped emission arguments, a rare first unary dispatch guard, genuine typed constructors and direct recursive return. It is not the selected strict partial: its length differs and the branch likelihood and source ownership still require confirmation.

All three new candidates reproduce their authenticated relocated bytes on the Jan25 and Dec06 configured wrappers and archived period wrapper:

| Suffix | SHA-256 | Relocations | Verified literal bytes |
| --- | --- | ---: | ---: |
| LikelyReturn | `0dfdc71375ed9cc592994a72ee3e55413819cdb9af3d7c14e89d5d9e79621152` | 441 | 410 |
| NegationSpillOwner | `560e0e5c86d08fd085bfda3d2adb4149092ab4507effc93301a83643faa3ee09` | 440 | 410 |
| NegationSpillExtent | `b1ad71f1dad31628c93c7ce6b71843181abdbc6fa5e7bb95b7623fd2b741d200` | 440 | 410 |

## Allocation evidence

The original first `Int` allocation is retained in EBX and stored as the `Sub` type. `Sub` itself is spilled at `[ebp-0x1c4]`. The second `Int` is spilled at `[ebp-0x1c8]`, and reloaded into EDX after the protected `MLGameString` copy. The following three instructions (16 bytes, not including either call) now match exactly in `NegationSpillOwner` and `NegationSpillExtent`:

```asm
mov edx, [ebp-0x1c8]
mov [esi+0xc], edx
mov dword ptr [esp], 0x14
```

All seven original direct call destinations in this allocation sequence and all 252 ordered direct calls in the function are reproduced. The seven call offsets (relative to `0x08052200`) are:

| Call | Original | NegationSpillOwner | NegationSpillExtent |
| --- | ---: | ---: | ---: | ---: |
| Allocate first Int | 6095 | 6071 | 6077 |
| Allocate Sub | 6122 | 6098 | 6104 |
| Construct vi00 string | 6165 | 6146 | 6152 |
| Allocate second Int | 6177 | 6158 | 6164 |
| Allocate Reg | 6208 | 6189 | 6195 |
| Protected name copy | 6241 | 6222 | 6228 |
| Allocate BinOp | 6262 | 6243 | 6249 |

The protected call-to-next-call interval is now exactly 21 bytes. The diagnostic remains six bytes shorter overall, and its protected copy is 19 bytes early. Its LSDA rows are `[[76,6118,0,0],[6222,5,7966,0],[6243,1741,0,0]]`, versus original `[[76,6137,0,0],[6241,5,7972,0],[6262,1728,0,0]]`. The original exception-range locations are not yet restored in this variant.

`NegationSpillExtent` additionally captures the checked scalar-memory type and live address field as separate outputs of `MatchScalarMemory`, rather than retaining a single unchecked receiver across calls. Together with the direct unary-plus return, this restores the original 7990-byte extent, cleanup pad at 7972, 252 ordered direct calls, all three audited integer allocation owners, and the complete 16-byte post-copy interval. Its LSDA rows are `[[76,6124,0,0],[6228,5,7972,0],[6249,1741,0,0]]`. The protected copy and next allocation remain 13 bytes early; the first two allocation calls remain 18 bytes early. The original loads the vi00 name into ESI before the first allocation, whereas the diagnostic loads it into EDX after allocating Sub. The five-byte difference in the Sub-to-name call interval explains the change from an 18-byte displacement to a 13-byte displacement. The original recursive continuation also shares argument preparation more closely than the direct recursive return. This is a separate structural diagnostic, not a replacement for the higher-scoring 1918-byte strict checkpoint.

## Why the spill was missing

The original and direct-value emission variants use 82 addressed local locations through `[ebp-0x198]`. Manual shared emission arguments introduced five extra reusable spill slots. Independent outgoing argument preparation removes these slots. A rare integer-negation branch hypothesis initially moved the second integer type to the stack but kept an extra spill for the first type, resulting in `[ebp-0x1cc]` instead of `[ebp-0x1c8]`.

A scratch trace-only build of the historical January 25 GCC `global.c` logged the global allocator's local-register eviction decisions, immediately before its existing eviction loop. It did not alter allocation decisions. Four complete objects emitted by that compiler were byte-for-byte identical to the untouched configured wrapper's objects. RTL dumps and traces identified the second `Int` pseudo as the first EBX eviction cause, followed by the unindexed integer-cast memory receiver in variants where the second `Int` was already spilled. The latter is live across GenTmp and the register-name copy before reading its address field. GCC compares weighted reference frequency/live-length density and can evict locally allocated pseudos in other blocks. Consequently constructor-only experiments could not isolate the cause. The scratch compiler is not used for acceptance, and the original compiler installations are unmodified.

Predicting both unary dispatch guards rare merged two required calls elsewhere. Predicting only the first guard rare preserved all 252 ordered calls while restoring the first integer in EBX and the exact second-type slot. The subsequent direct recursive return and typed constructor contract also recover the original EDX reload. These are compiler-behavior findings, not proof that the original source used the same explicit likelihood hint.

## Reproduction

```sh
"$HOME/revcl-toolchain/jan25-configured/g++-jan25-gas215-configured" \
  -O2 -frename-registers -falign-jumps=2 \
  -c vuc/probes/AssembleExprGeneralNegationSpillOwnerDec01.cpp \
  -o /tmp/assemble-general-spill.o
python3 vuc/scripts/match_call_sequence_diagnostic.py \
  --object /tmp/assemble-general-spill.o \
  --config vuc/config/assemble_expr_general_negation_spill_owner_diagnostic_dec01.json
```

The same command with `NegationSpillExtent` and `assemble_expr_general_negation_spill_extent_diagnostic_dec01.json` verifies the original-length checkpoint.

The optional `negation_spills` contract identifies the unique seven-call sequence, validates instruction boundaries against complete disassembly, checks the first Int register and the two independent spill stores, and compares the entire original post-copy interval. Its checks are diagnostic only. The strict acceptance path is unchanged. Remaining work: restore relative instruction placement, the original recursive argument continuation and protected exception table while preserving independent memory returns and the recovered allocation ownership.
