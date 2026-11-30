# November 30: statement assembler Do slot at original extent

The selected strict recipe remains 1448/1654 bytes at 0x08054720.
An independent original-length alternative is now preserved in
`probes/AssembleStmtDoSlotExtentNov30.cpp` and
`config/assemble_stmt_do_slot_extent_diagnostic_nov30.json`.
All three historical compiler variants reproduce 1654 bytes, 1448 strict
bytes, 83 resolved relocations and 173 authenticated literal bytes with
`-O2 -frename-registers`. The relocated instruction audit maps 1406/1635
non-padding bytes (previous selected recipe 1397), with 12 rejected
transfer bytes. The target slot is -0x28 and the result slot is -0x48 in
the Do arm, as in the original. The strict score is a tie: offset +0x3b3
is newly matching, +0x3bd is lost, and 205 mismatches are shared. It does
not replace the protected checkpoint or increase inventory coverage.

## Independent structural ranking

A read-only comparison of prior and new emitted objects locates the
Do and If arms through their actual dispatch JE destinations and checks
the Do channel-initialization store. Among 87 distinct candidate bodies
with the original Do target slot in this search, two previous
conditional-helper trials (24 and 65 in `tmp/vuc-agent81/results/`) retain
the exact first 800 bytes, 258-byte Do extent and 1448 strict bytes.
Trial 24 is the new preserved alternative. An inline helper takes the
actual `Ref<Expr_Data>` by const reference, binds a temporary target by
const Register reference, initializes a named Register result and
returns it. All calls still use the real destination/result objects.
This is a plausible source ownership contract, not evidence of the
original source spelling. Region ranking is diagnostic only and does
not modify the strict matcher.

The stronger 1655-byte condition-owner diagnostic from the preceding
round remains the preferred structural seed (1566 mapped non-padding
bytes and zero rejected direct transfers on all three compilers). It
has correct target/result slots in both conditional arms, but its Do
arm is three bytes shorter and its runtime If arm three bytes longer
than the original, with one extra compiler-generated alignment NOP.
Do not treat the one-byte extent difference as a single missing or
excess semantic instruction. The original-length alternative retains
the Do extent and correct slots, while leaving its 68 differing bytes
and the runtime If's 138 differing bytes. The address reload and
four argument stores are still not in the original order.

New focused sweeps of genuine typed overload/template condition helpers,
cv-qualified returns, field accessors, target factories, fragment
compilation-unit ownership, branch prediction and compiler controls,
receiver parameter order and actual string accessor/copy contracts did
not exceed the protected strict score. Preserve both independent seeds;
next investigate the remaining call-argument ordering and the genuine
fragment/statement compilation-unit context, rather than manual alignment.

No forced registers, inline assembly, dummy locals, binary patching or
matcher changes were used. All 252 unit tests pass; both diagnostic
source variants retain their distinct status. The complete exact/partial
and archived suites were not rerun because no accepted recipe changed.
The exact inventory remains 287/298 bodies; no linked ELF score exists.

## Experiment ledger

809 recorded generated source/flag trials across 10 families,
including rejected extents, compilation failures and repeated emitted
code; 222 strict comparisons completed. Local generators and results
are in `tmp/vuc-agent83/` and `tmp/vuc-agent83/results/`.

| Family | Trials | Strict comparisons |
| --- | ---: | ---: |
| field-receivers | 73 | 26 |
| fragment-ownership | 95 | 0 |
| owner-branch-weights | 93 | 0 |
| owner-context | 60 | 31 |
| return-qualifiers | 67 | 29 |
| strict-do-receiver | 90 | 45 |
| strict-slot-runtime | 88 | 31 |
| string-contract | 84 | 22 |
| target-factory-owner | 86 | 38 |
| typed-helper | 73 | 0 |
| **Total** | **809** | **222** |
