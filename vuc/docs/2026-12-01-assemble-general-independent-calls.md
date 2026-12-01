# General expression assembler: independent calls and original extent

Follow-up to [independent memory ownership](2026-12-01-assemble-general-independent-memory.md). Keep the existing compiler recipe and authenticated reference maps. These are source reconstruction hypotheses, not exact or production implementations. No padding, forced registers, manual instruction bytes, or alignment changes are used.

## Independently reproduced checkpoints

All four new sources reproduce their authenticated relocated bytes with the January 25 and December 6 historical configured wrappers and the archived period wrapper. The call comparison uses the entire ordered sequence of direct call destinations, not just the count.

| Source suffix | Extent | Equal original-offset bytes | Frame | Direct calls | Ordered call edits | LSDA equal bytes | Cleanup pad offset |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Original | 7990 | 7990 | 588 | 252 | 0 | 21 | 7972 |
| SharedEmission | 7990 | 1873 | 588 | 253 | 1 | 16 | 7972 |
| NamedMemoryTemporary | 7990 | 1883 | 588 | 253 | 1 | 16 | 7972 |
| IndependentCallSequence | 7990 | 699 | 588 | 252 | 0 | 16 | 7972 |
| IndependentEmissionLayout | 7986 | 1527 (diagnostic) | 588 | 252 | 0 | 15 | 7968 |
| CheckedConstantReceiver | 7976 | 389 (diagnostic) | 588 | 252 | 0 | 17 | 7958 |
| NamedMemoryLSDA | 7974 | 616 (diagnostic) | 588 | 252 | 0 | 18 | 7956 |

Only `AssembleExprGeneralNamedMemoryTemporaryDec01.cpp` replaces the selected strict partial checkpoint. The four diagnostics remain excluded from the selected suite; they are stronger in particular structural properties but not in strict byte count. The three shorter variants receive no strict partial credit. NamedMemoryTemporary gains ten bytes from naming the indexed base-register source string and preserving the channel argument as a const reference in the `MLGameString` Register constructor. Its remaining extra copy is unchanged.

Authenticated relocated function SHA-256 digests:

| Suffix | SHA-256 | Relocations | Verified literal bytes |
| --- | --- | ---: | ---: |
| NamedMemoryTemporary | `994cc18feedb7a442566d765b321992cb6a98df7c91fe2fbb5cb03831bdbcbd0` | 441 | 410 |
| IndependentCallSequence | `96b7dabbefb82ecee286af472eaf66b9d3496fa7b96df039e1a4db2644b30af6` | 440 | 410 |
| IndependentEmissionLayout | `d03067b13daa42df8e6a2daf0fcd220d90748e36e9fd86a023e1e3e69d6f92e7` | 440 | 410 |
| CheckedConstantReceiver | `2ccf450183864d3fd88ea720b5ce2ebc5810169015f0378ad404a92424611dde` | 440 | 410 |
| NamedMemoryLSDA | `8ab373ce36abdcade1bc9c1ac87c4493b3d8d054cd8e2d25f1957797770c9a32` | 440 | 410 |

## Evidence and remaining work

Direct construction of the independently scoped memory results eliminates the extra intermediate `MLGameString` copy. Preparing the three-operand integer-load and `mtir` emission arguments independently and letting GCC merge the actual call preserves all 252 ordered calls while restoring the exact original extent. The explicit shared four-operand continuation remains in this diagnostic. Direct emission in both groups brings many late call offsets into agreement but changes the total extent to 7986. Specifically, the original vector-negation branch prepares its final value argument (`mov [esp+0x14],ebx`) before jumping into the shared `sub` emission continuation, whereas this variant shares that outgoing argument store. The following call positions are four bytes earlier. That is a genuine ownership and tail-merging difference, not a missing padding byte sequence.

The checked-constant diagnostic captures the indexed integer-cast constant receiver before cloning, as indicated by the original checked receiver surviving allocation. It places the protected copy constructor at the original offset of 6241. It does not restore the post-construction lifetime or cleanup-pad location. In the original integer negation the first `Int` node survives in EBX; the `Sub` and second `Int` survive in independent spill slots. The protected register name copy is followed by a reload of the second `Int` pointer before the next allocation. That reload and related ownership remain to be recovered.

NamedMemoryLSDA preserves the named unindexed input register returned by an inline factory, the live unary child reference and the separately assigned binary-node fields. It restores the first LSDA row exactly and the protected constructor start/length, but not the landing-pad offset or the post-copy allocation offset. This is complementary evidence, not a byte-exact negation region or a strict improvement. The remaining six-byte post-copy discrepancy is the missing spill reload of the second integer type.

Exception-table rows:

- Original: `[[76,6137,0,0],[6241,5,7972,0],[6262,1728,0,0]]`.
- NamedMemoryTemporary: `[[76,6150,0,0],[6251,5,7972,0],[6266,1724,0,0]]`.
- IndependentCallSequence: `[[76,6154,0,0],[6255,5,7972,0],[6270,1720,0,0]]`.
- IndependentEmissionLayout: `[[76,6150,0,0],[6251,5,7968,0],[6266,1720,0,0]]`.
- CheckedConstantReceiver: `[[76,6140,0,0],[6241,5,7958,0],[6256,1720,0,0]]`.
- NamedMemoryLSDA: `[[76,6137,0,0],[6241,5,7956,0],[6256,1718,0,0]]`.

The matching call sequence and extent do not establish full instruction equality or exception behavior. Further reconstruction should preserve the recovered independent memory-return ownership while recovering original argument scheduling, local spill ownership and shared continuation boundaries.

## Independent conversion sites

The three direct calls to the `MLGameString` constructor from `MLTempString` at `0x080717c0` survive as distinct machine-code sites in each all-call diagnostic. Offsets below are relative to the general assembler symbol, not source-line locations.

| Conversion | Original | IndependentCallSequence | IndependentEmissionLayout | NamedMemoryLSDA |
| --- | ---: | ---: | ---: | ---: |
| Unindexed memory | `+0x233` | `+0x243` | `+0x243` | `+0x237` |
| Indexed memory | `+0x6d8` | `+0x6ee` | `+0x6ee` | `+0x6e8` |
| Scalar register | `+0x9ba` | `+0x9cc` | `+0x9cc` | `+0x9c6` |

Their independent existence and complete ordered call sequence are verified; their instruction offsets and local register allocation are not yet identical. The unindexed factory lifetime in NamedMemoryLSDA also restores the original first LSDA row. The next local target is the integer-negation protected copy continuation: the original loads the second integer type from `[ebp-0x1c8]`, whereas the current diagnostic retains it in EBX and stores it directly. The resulting following allocation is at `+0x1870` rather than `+0x1876`. Recover the genuine ownership that creates the independent spill, not an artificial six-byte adjustment.

## Reproducing the structural diagnostics

The separate `match_call_sequence_diagnostic.py` verifier authenticates the original symbol, referenced objects, literal ranges and compiler relocations, then checks the complete disassembled direct-call destination sequence, stack frame, extent, relocated digest and candidate LSDA rows against the retained diagnostic contract. It never grants strict partial credit or changes the strict comparator. For example, from the repository root using the historical compiler:

```sh
"$HOME/revcl-toolchain/jan25-configured/g++-jan25-gas215-configured" \
  -O2 -frename-registers -falign-jumps=2 \
  -c vuc/probes/AssembleExprGeneralIndependentCallSequenceDec01.cpp \
  -o /tmp/assemble-general-independent.o
python3 vuc/scripts/match_call_sequence_diagnostic.py \
  --object /tmp/assemble-general-independent.o \
  --config vuc/config/assemble_expr_general_independent_call_sequence_diagnostic_dec01.json
```

The retained four diagnostic contracts pass this audit on all three historical wrappers (twelve checks). Equal direct-call offsets are 13, 45, 3 and 12, respectively; the destination sequence is identical in all four. This remains a linear machine-code audit, not a proof of runtime semantics.

Follow-up: [integer-negation spill ownership](2026-12-01-assemble-general-negation-spill.md) restores the original first Int register, both spill slots and complete post-copy interval in a separate all-call diagnostic.
