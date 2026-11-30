# November 30: statement assembler condition return owners

The selected strict checkpoint is unchanged at 1448/1654 bytes at
0x08054720. The preferred structural diagnostic is now
`probes/AssembleStmtConditionOwnersNov30.cpp` with
`config/assemble_stmt_condition_owners_diagnostic_nov30.json` and
`-O2 -frename-registers`. Both configured GCC 3.3.3 snapshots and the
archived period frontend independently reproduce 1655 bytes, 444
non-padding instructions, 83 resolved relocations and 1566/1635 mapped
non-padding bytes. No mapped direct control transfer was rejected.
All 64 call sites by callee count are retained. The candidate contains
20 padding bytes, versus 19 in the original; both contain 1635
non-padding bytes. The strict matcher authenticates the references and
then rejects the one-byte extent difference. No shifted bytes are
credited to the accepted coverage.

## Recovery sequence

| Diagnostic | Extent | Mapped non-padding bytes |
| --- | ---: | ---: |
| Previous selected partial | 1654 | 1397 |
| Previous near-extent diagnostic | 1652 | 1454 |
| Cached runtime condition | 1655 | 1544 |
| Do condition return owner | 1655 | 1560 |
| Both condition return owners | 1655 | 1566 |

A read-only local ranking of previously emitted candidate functions
identified the cached runtime-condition variant (prior round strict-if
trial 5). It maps all control-transfer destinations, and its original
Do arm is much closer structurally. It still swaps destination/result
slots. A new genuine inline function accepting the Do_Data owner by
reference binds a temporary target to a const Register reference,
initializes a const Register result from Assemble, and returns it.
The caller binds the returned result to a const Register reference.
This restores the original -0x28 destination and -0x48 result slots
and avoids reading the condition pointer before the target copy.
The independently verified Do-only diagnostic is preserved in
`probes/AssembleStmtDoConditionOwnerNov30.cpp` and its diagnostic
manifest. Applying a similar return-owner function to the runtime If
arm restores its destination and result slots as well. The helpers
are a source hypothesis, not proof of the original class interfaces.
They are always inlined and introduce no additional emitted calls.

## Remaining differences

The original Do arm emits a separate `lea eax,[ebp-0x58]` for the
GenTmp return address at +0x38d; the preferred diagnostic uses the
already-live EBX address instead. The target copy and result occupy
correct slots, and the condition pointer is read after the copy,
but Assemble argument preparation still differs. The Do arm ends
three bytes earlier, then GCC emits an additional one-byte NOP at
+0x41f; the runtime If starts at +0x420 rather than +0x422. The
runtime arm is three bytes larger and the constant arm starts at
+0x573 rather than +0x572. The original 13-byte entry padding and
six-byte pre-Do alignment remain at their original offsets. The
runtime condition still loads earlier than in the original. Recover
real string/destination ownership and the order of the four argument
stores, not just the total byte count. The one-byte total difference
is not proof that deleting a single instruction would produce an
exact function. All comparisons are diagnostic; semantic equivalence
has not been runtime-tested.

No forced registers, inline assembly, dummy locals, artificial
padding, binary patching or matcher changes were used. The existing
strict source, exact recipes, coverage and checkpoint manifests remain
unchanged. All 252 unit tests pass; the full exact, partial and archive
suites were not rerun because no accepted recipe changed.

## Experiment ledger

1308 recorded generated source/flag trials across 15 families,
including rejected extents, compilation failures and repeated emitted
code; 242 strict comparisons completed. Local generators and results
are in `tmp/vuc-agent82/` and `tmp/vuc-agent82/results/`.

| Family | Trials | Strict comparisons |
| --- | ---: | ---: |
| arm-order | 71 | 4 |
| both-helpers | 82 | 29 |
| direct-initialization | 81 | 41 |
| do-field-owners | 81 | 8 |
| do-member-helper | 89 | 8 |
| do-slot-contract | 76 | 19 |
| implicit-register | 77 | 10 |
| inline-condition-consumer | 68 | 13 |
| near1560-helper | 102 | 0 |
| near1655-context | 56 | 0 |
| near1655-refine | 102 | 40 |
| near1655-type-contract | 90 | 0 |
| paired-constructor | 100 | 21 |
| runtime-owner-helper | 105 | 35 |
| shared-slot-beam | 128 | 14 |
| **Total** | **1308** | **242** |
