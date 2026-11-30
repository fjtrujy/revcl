# AssembleAssign — operand lifetime and compiler-unit experiments

Original `AssembleAssign(IR::Stmt_Data*, InstructionList&)` at `0x08054da0` has 5110 bytes. The Nov26 protected partial authenticated 254/5110 bytes with `-O2 -frename-registers -falign-jumps=4`. This round raises the original-offset floor to **921/5110** using `-O2 -frename-registers` alone. All three historical compilers independently produce the same relocated function bytes (SHA256 `6851ac8aab9acc756865fbd63d22f403576700005a5a0eb9eaf72a5029cfad4f`).

## Genuine compiler-unit ownership

The full context diagnostic in `probes/AssembleAssignCompilerContextNov30.cpp` combines recovered neighboring bodies in original order: BroadcastMove, AssembleExprReg, general Assemble, AssembleModule, AssembleFunCall, fragment Assemble, statement Assemble, and AssembleAssign. Shared declarations are reconciled by layout. These are experimental copies, not replacements for the independently accepted owners. The diagnostic emits 5188 bytes on each historical compiler; 3361/5090 original non-padding bytes map to corresponding instructions, excluding 88 bytes of rejected mapped control transfers. All 214 assignment relocations and 885 unit literal bytes authenticate. The original 408-byte frame and five call-site records with one exception pad are restored. The table retains 20/34 original-offset bytes. **No strict partial credit** is granted to the diagnostic: extent differs, and neighboring bodies are not jointly accepted. Its manifest retains the original target extent (5110), so the strict matcher rejects it.

## Selected original-length candidate

The smaller assignment-specific probe isolates the useful ownership changes found by the context exploration:

- Capture the actual string member addresses before allocating temporaries or formatting operands; read array width from the retained type.
- Bind the real memory address, operand and type fields by reference; explicitly retain formatted name values in original evaluation order.
- Split the Float and Float4 type copy allocations from the corresponding Reg_Data construction, rather than nesting both allocations in one expression.
- Retain the tested scalar destination type pointer and the scalar Register target/result references across the broadcast call.

These changes restore the original `0x198` stack frame (previously `0x178`) without artificial padding, register forcing, inline assembly, or alterations to the strict matcher. All 214 relocations and 216 candidate literal bytes authenticate. The selected candidate maps 3479/5090 non-padding original instruction bytes, excluding 106 bytes of rejected mapped transfers, versus 2170 mapped bytes in the previous checkpoint. Mapped bytes are a diagnostic based on corresponding instruction boundaries and validated transfer destinations, not identical-offset acceptance. Only 921 original-offset bytes count toward the protected partial.

The target-local LSDA at `0x08089c40` has 34 bytes, five call-site records, two protected constructor calls and one common cleanup pad. The new candidate matches 25/34 bytes and has the same record count and shared landing pad at function offset 5092 (`0x13e4`). Ranges still differ:

| Original start/length/pad/action | Candidate start/length/pad/action |
| --- | --- |
| 307/436/0/0 | 310/428/0/0 |
| 774/5/5092/0 | 769/5/5092/0 |
| 798/194/0/0 | 796/199/0/0 |
| 1017/5/5092/0 | 1026/5/5092/0 |
| 1041/4069/0/0 | 1056/4054/0/0 |

The target-local LSDA was extracted from the candidate's FDE relocation, rather than counting the entire exception section of a multi-function unit.

## Reproduction and follow-up

Selected source: `probes/AssembleAssignFieldLifetimeNov30.cpp`; selected manifest: `config/assemble_assign_field_lifetime_partial_nov30.json`. The older partial remains available for comparison. The full-unit diagnostic is deliberately separate from the selected suite. The 326 recorded trials across context, field lifetimes, allocation order, full context and focused refinements include failed compilations and wrong-length controls; 11 reached strict original-length verification. No neighboring exact owner is modified. The remaining work is to reconstruct the precise field-capture sequence, scalar/vector constructors and target/result stack-slot ownership in the actual unit, then eliminate instruction scheduling and call-site range differences. The current source remains provisional; no runtime equivalence or complete linked ELF is established.
