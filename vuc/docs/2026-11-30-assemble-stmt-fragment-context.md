# November 30: statement assembler original-length checkpoint

`Assemble(IR::Stmt_Data*, InstructionList&)` at 0x08054720 now
reproduces 1448/1654 original-offset bytes on both GAS-configured
GCC 3.3.3 snapshots, using `-O2 -frename-registers`. The previous
protected floor was 165/1654. The new recipe is
`config/assemble_stmt_fragment_context_partial_nov30.json`, with
`probes/AssembleStmtFragmentContextNov30.cpp`. All 83 relocations
and 173 literal bytes are authenticated (the latter includes the
preceding fragment assembler's string literals).

The 1657-byte shared-slot seed emits repeated stack-address reloads
before and after the runtime-if string copy. Historical RTL dumps in
`/tmp/vuc-nov30-asmstmt3/rtl/` identify reload-generated instructions
1279 and 1281; register renaming assigns both to ESI and scheduling
places one before GenLabel and the other immediately before the copy.
The redundancy is not a missing C++ operation or an assembler problem.

## Genuine compilation-unit context

The original ELF places the Fragment assembler immediately before the
statement assembler. Its independently reconstructed source is available
in `src/AssembleModule.cpp`. Adding that real predecessor to the shared-slot
seed raises the relocated structural audit to 1313/1635 non-padding bytes
at 1657 bytes, versus 1160 previously. It substantially improves early
register allocation. The diagnostic uses externally visible definitions
for matching; the original Fragment and Stmt symbols are local. It does
not replace the already accepted module/fragment exact recipes. The
fragment body in this combined partial object independently verifies
447/457 bytes on all three compiler variants; its existing separate
457-byte exact recipe remains protected.

In that context, naming the runtime-if destination and using a const
Register value result, and naming the Do destination with a const
Register reference result, yields the exact original extent. The first
899 bytes are consecutive exact bytes (through offset 0x382); the
constant-if arm is exact at its original offset 0x572. All original
call counts and both alignment regions are recovered. The extra LEA is
no longer an extent blocker, but there are still other allocation and
instruction-order differences in the two conditional arms.

A read-only structural audit independently maps 1397 non-padding bytes,
with 12 rejected control-transfer bytes. This is diagnostic only;
strict coverage is the 1448-byte original-offset result.

## Remaining differences

All 206 mismatching bytes are within 0x383..0x569 inclusive.

| Original region | Verified bytes | Missing bytes |
| --- | ---: | ---: |
| Dispatch through For (+0x0..+0x320) | 800/800 | 0 |
| Do (+0x320..+0x422) | 190/258 | 68 |
| Runtime If (+0x422..+0x572) | 198/336 | 138 |
| Constant If (+0x572..+0x676) | 260/260 | 0 |
 The
Do path's destination/result stack slots are interchanged compared to
the original (-0x48/-0x28 versus -0x28/-0x48). The runtime-if path
also has a different order of string destination, temporary and result
address calculations, plus remaining register-renaming differences.
A separate 1652-byte diagnostic reaches 1454 mapped non-padding bytes,
with eight rejected transfer bytes, independently reproduced on both
configured snapshots. Its permanent source is
`probes/AssembleStmtFragmentNearExtentNov30.cpp` and its manifest is
`config/assemble_stmt_fragment_near_extent_diagnostic_nov30.json`. It has
different control-transfer offsets and is not strict eligible.
Continue on actual constructor/reference lifetime, then refine genuine
compilation-unit context. No fake locals, forced registers, inline asm,
manual alignment or binary patching is permitted.

## Validation

The permanent source independently reproduces 1448/1654 on both
configured snapshots. Both full partial regression suites pass 14/14,
12269/36359 original-offset bytes, zero unverified candidates and zero
regressions. All 252 unit tests pass. The same single protected recipe also reproduces 1448/1654 on the archived period compiler. The complete exact and archived suites were not rerun because their recipes were not changed. The inventory
remains 287/298 exact bodies and six selected strict partials, now
4028/27021 original-offset bytes. Full linked ELF remains unavailable.

## Experiment ledger

1513 recorded generated source/flag trials across 13 families,
including rejected extents, compilation failures and repeated emitted
code; 120 strict comparisons completed. Local generators and results
are in `tmp/vuc-agent81/` and `tmp/vuc-agent81/results/`.

| Family | Trials | Strict comparisons |
| --- | ---: | ---: |
| aggregate-register | 155 | 0 |
| conditional-helper | 109 | 11 |
| destination-factory | 136 | 0 |
| do-ref-contract | 154 | 37 |
| fragment-context | 151 | 0 |
| fragment-refine | 132 | 30 |
| full-context | 45 | 0 |
| near1652-controls | 114 | 0 |
| real-unit | 46 | 15 |
| register-base | 136 | 0 |
| strict-branch-order | 58 | 10 |
| strict-if | 139 | 17 |
| target-owner | 138 | 0 |
| **Total** | **1513** | **120** |
