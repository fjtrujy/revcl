# November 30: statement assembler temporary ownership

`Assemble(IR::Stmt_Data*, InstructionList&)` at `0x08054720` improves from
123 to 165/1654 original-offset bytes on both GAS-configured GCC 3.3.3
snapshots. The original source `probes/AssembleStmtCopyBaseNov26.cpp` is
unchanged. The new recipe is
`config/assemble_stmt_copy_base_schedule_partial_nov30.json` with
`-O2 -frename-registers -fno-schedule-insns2`. All 84 emitted relocations
and 122 literal bytes are authenticated. Seventy newly matching offsets
and 28 lost offsets give a net gain of 42 bytes. The older 123-byte recipe
remains available. This compiler-control result is not a claim that the
original translation unit used that flag.

## Stronger structural seed

The separate `probes/AssembleStmtDirectTemporaryNov30.cpp` candidate,
with `config/assemble_stmt_direct_temporary_diagnostic_nov30.json` and
`-O2 -frename-registers`, emits 1580 bytes on both snapshots. The diagnostic
manifest retains the original size so the strict matcher rejects it.
It constructs `Register(InstructionList::GenTmp("tmp"),0)` directly as
an argument, binds assembly results by const reference, and uses the
known constant-expression kind in the derived constructor. The statement
pointer stays in EDI across the major cases, as in the original.

A read-only relocated instruction comparison, excluding recognized NOP
encodings and authenticating the mapped control-transfer destinations,
verifies 755 of the original 1635 non-padding bytes. The old 123-byte
recipe gives 308 mapped bytes, and the new 165-byte strict recipe gives
171 mapped bytes with the same diagnostic. The 1580-byte seed still has
79 rejected transfer bytes and 432 non-padding instructions versus 444
in the original. This metric is diagnostic only: shifted regions do not
count toward inventory credit, nor establish semantic equivalence.

## Remaining structural differences

* The original frame is 0xac bytes, versus 0x9c in the direct-temporary
  candidate and 0x8c in the previous strict recipe. The original retains
  the statement pointer and spills the inline-assembly text and variable
  references at -0x88/-0x8c; the direct-temporary candidate uses registers.
* The original shares the target Register slot at -0x28 and the returned
  Register slot at -0x48 across the relevant arms. Recover genuine
  temporary ownership rather than introducing artificial stack objects.
* The constant-if arm must keep the tested expression pointer, construct
  the destination Register, then allocate the copied constant expression.
  The direct-argument candidate evaluates the allocation before GenTmp.
  The original has no Unwind_Resume call in its body; the candidate does.
  Investigate real construction and exception lifetimes, not removal of
  cleanup behavior merely to obtain a byte match.
* Restore the shared AddL return path, original branch layout, and
  compiler-generated alignment once the source lifetimes are correct.

The full neighboring-unit experiments used the provisional general
Assemble body, recovered AssembleExprReg and real AssembleFunCall bodies
with shared IR declarations. None improved the protected score. Separate
archived frontend/iostream context, inline factories, case helpers,
constant-condition ownership, shared return and branch-likelihood trials
were also explored. The 1580-byte seed remains more useful structurally
than the 165-byte strict recipe. No inline assembly, forced registers,
manual padding, binary patching or matcher changes were used.

Both configured partial suites pass 14/14 (10986/36359 bytes within those
experiments), with zero regressions, and all 252 unit tests pass. No exact
or region recipe was changed. The full legacy and archived suites were
not rerun. Selected strict partials now match 2745/27021 bytes across six
functions; exact inventory remains 287/298 bodies. The complete ELF is
not yet reproduced.

## Experiment ledger

1183 recorded source/flag trials across eleven families, including rejected
extents, compile failures and duplicate emitted code; 103 strict comparisons
completed. Local generators, seeds and independent audits remain in
`tmp/vuc-agent78/` and `tmp/vuc-agent78/results/`.

| Family | Trials | Strict comparisons |
| --- | ---: | ---: |
| Archived context | 70 | 6 |
| Branch weights | 100 | 21 |
| Call context | 87 | 21 |
| Case helpers | 110 | 0 |
| Compiler controls | 114 | 27 |
| If owner | 172 | 0 |
| Inline factory | 123 | 8 |
| IR context | 43 | 11 |
| Mixed owners | 123 | 0 |
| Shared tail | 99 | 0 |
| Temporary owner | 142 | 9 |
| **Total** | **1183** | **103** |
