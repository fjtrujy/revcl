# November 30: ExportSymbols Type/list ownership investigation

The selected strict checkpoint at 0x08070340 remains **567/4583** bytes.
This round does not promote a strict partial or change exact inventory.
The original-offset matcher continues to require the original function
extent, authenticated relocations and independently verified Type table.

## Structural findings

The original function has a 0x60c-byte local stack frame and nine bytes
of known alignment padding. The protected candidate has 2552 mapped
non-padding bytes and 161 rejected transfer bytes in a read-only
relocated instruction audit. This audit aligns complete encodings and
accepts a mapped relative control transfer only when its destination
also maps, or the external target matches. It is not strict coverage.
The repeated formatter blocks can admit multiple alignments, so mapped
correspondence remains diagnostic evidence rather than a proof of
whole-function equivalence.

The original invalid-extension branch at 0x080713a5 stores true in the
original global `error` at 0x0808bccc before printing the diagnostic.
The protected source omitted that store. Restore it in new candidates;
there are now 258 resolved code relocations instead of 257.

The exact parameter checker supplies a genuine Type formatter structure:
explicit array-bit boolean, channel-suffix helper, and returning the
result of the stream insertion chain. Using that formatter and the
error update gives a 4593-byte candidate with the original 0x60c frame
and 2669 mapped non-padding bytes. The original copies all four Type
words and shifts the array bit into a byte register before testing it.
The export writer still has different register allocation from the
parameter checker, so using the exact formatter alone is insufficient.

A stronger alternative adds a genuine Type copy constructor that uses
memberwise assignment, a const declaration-list reference, and the
scope stack's real length/capacity update ordering. The original
compiler's field layout is retained; source spelling is provisional.

## Preserved diagnostic

`probes/ExportSymbolsTypeListOwnerNov30.cpp` with
`config/export_symbols_type_list_owner_diagnostic_nov30.json` and
`-O2 -frename-registers` reproduces the following on the January and
December configured snapshots and the archived period compiler:

| Metric | Protected | New diagnostic |
| --- | ---: | ---: |
| Function extent | 4583 | 4609 |
| Mapped non-padding bytes (of 4574) | 2552 | 3474 |
| Rejected transfer bytes | 161 | 99 |
| Resolved code relocations | 257 | 258 |
| Authenticated literal bytes | 131 | 131 |
| Named Type table | 28/28 | 28/28 |
| Strict bytes | 567 | Not eligible |

The table is independently authenticated using
`config/export_symbols_type_list_owner_type_names_nov30.json`, with all
seven original pointer relocations verified. The strict matcher rejects
the new source on extent only after checking the relevant literal and
relocation contracts. The protected recipe and its own data manifest
remain unchanged. The new diagnostic uses a 0x61c frame; its 26 excess
bytes and extra 16-byte frame allocation must be resolved through real
source ownership, not manual padding or binary edits.

The primary winning shape was `type-contract/9` (4609 bytes, 3469 mapped).
`near4609-scope/6` improves it by five mapped bytes with the same extent.
`near4609-scope/30` gives 3490 mapped bytes but is 4625 bytes long.
`stream-lifetime/2` gives 3387 mapped bytes, 4497 extent and the original
frame, but adds a further relocation. Those alternatives have only
single-snapshot diagnostics; they are retained locally and not promoted.

## Next steps

The original loops keep the address of each actual ASTNodeList in a
stack slot and the current declaration in EBX across the scoped-node
push and stream writes. Current source spills the declaration and
reloads the module pointer. The original output stream constructor
keeps the file-buffer address live across basic_ios::init; the current
candidate recalculates it with a six-byte LEA. Prioritize genuine list
receiver, scoped declaration lifetime and file-stream ownership. The
actual preceding ParseFile unit was tested, including corrected
32-byte-aligned literal range authentication, without a strict gain.
No accepted compiler-unit recipe was modified.

## Experiment ledger and validation

463 recorded generated source/flag trials in 13 families (including
rejected extents, compilation failures and repeated emitted bodies);
four strict comparisons completed. The separate audit ranking mapped
15 distinct emitted bodies. The initial combined-unit literal remapper
was corrected after rejecting padded literal ranges; its early rows
are diagnostic failures, not successful comparisons. Local scripts and
results are in `tmp/vuc-agent86/` and `tmp/vuc-agent86/results/`.

All 254 unit tests passed. No accepted recipe changed, so the complete
exact/partial regression suites were not rerun. No forced registers,
inline assembly, artificial padding, binary modifications or matcher
relaxation were used. Inventory remains 289/298 exact bodies and nine
experimental functions, with whole-linked-ELF score unavailable.
