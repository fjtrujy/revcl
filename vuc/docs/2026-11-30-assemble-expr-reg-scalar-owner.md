# November 30: AssembleExprReg scalar ownership

The selected original-extent partial at `0x08051cd0` improves from 177 to
271/1315 bytes on both GAS-configured GCC 3.3.3 snapshots, using
`-O2 -frename-registers`. The new recipe is
`config/assemble_expr_reg_scalar_owner_partial_nov30.json` and source
`probes/AssembleExprRegScalarOwnerNov30.cpp`. The November 29 recipe remains
available unchanged. All 61 emitted relocations and 101 literal bytes are
authenticated. There are 137 newly matching original offsets and 43 lost
matches (net +94). No exact-function promotion or matcher changes.

## Source findings

The successful candidate uses a value-based channel suffix formatter with a
local result pointer, common target-return block, and scalar register owner:
a const unsigned mask and separately bound const MLGameString reference,
followed by the unequal-mask broadcast branch and direct Register return.
The original-sized 0xa8 stack frame is retained and EBX now holds the
instruction list, as in the original, instead of the target register.

The 1273-byte and 1309-byte alternatives authenticate 827 and 836 mapped
instruction bytes respectively on both snapshots. The selected 1315-byte
candidate improves this diagnostic to 904 mapped bytes: 596 bytes in 185
non-transfer instructions plus 308 bytes in 73 control transfers with
verified corresponding destinations. Eleven proposed transfers were rejected.
Sequence matching only proposes the mapping; actual instruction encodings
and resolved destinations are checked independently. Shifted regions do not
count as original-offset matches; this is not proof of semantic equivalence.

## Remaining structural problems

The new source emits five Assemble call sites instead of four and merges the
original two Add call sites into one. The register-vector and memory-vector
paths need to share their genuine width test/assembly block, while preserving
the separate integer-add and zero-vector formatting paths. The original
unary dispatch and constant-kind broadcast joins remain useful control-flow
anchors. The current relocation count is candidate-specific, not evidence
that the original relocation/call-site layout has been recovered.

## Experiment ledger

4495 distinct generated source/flag trials across 17 families (including
compile failures, repeated emitted code, and wrong-length candidates).
Families cover branch weights, broadcast context, dispatch guards, near-extent
refinement, optimizer controls, real Type owners, scalar register ownership,
register contracts, return ownership/paths, shared paths, string contracts,
value paths/suffix, vector joins (including the selected candidate), and
weighted paths. The scalar-owner family supplied the protected improvement;
explicit vector-label joins did not improve it. Trial scripts, generated
seeds, result ledgers and independent region audits are preserved locally in
`tmp/vuc-agent75/` and `tmp/vuc-agent75/results/`. No inline assembly, forced
registers, binary patching or artificial padding was used.

Next: reconstruct the shared vector-width owner and separate Add paths,
then recheck the complete original branch topology before register scheduling.
The seven selected original-length experimental functions now match
2974/28336 bytes. Exact inventory remains 286/298 including runtime bodies;
whole linked ELF remains unreconstructed.

Both configured partial regression suites pass 15/15 with 11215/37674
matched bytes, zero unverified candidates and zero regressions. All 251
Python unit tests pass. No exact or region recipe was changed.
