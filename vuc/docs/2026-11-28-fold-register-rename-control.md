# November 28: fold register-renaming control

The existing compound-check source now reproduces 226/410 bytes on both
GAS-configured GCC 3.3.3 snapshots with `-O2 -fno-rename-registers
-finline-functions -falign-jumps=1`. The previous 219/410 recipe remains
available unchanged. All 20 function relocations and 31 read-only literal
bytes authenticate. The archived period compiler independently produces
224/410 with the new recipe (221/410 with the earlier recipe).
This is a compiler-option partial checkpoint, not a reconstruction of the
original translation-unit flags or an exact function.

The shared-child source hypothesis independently reproduces the literal-name
spill to -0x2c(%ebp) and the original binary-arm entry position. Its
412-byte body preserves the later concatenation sequence but assigns EDI
to the folded right operand and EBX to the binary node, the reverse of
the original. Reversing the source case order emits 409 bytes with a
shared return store, still not eligible for strict scoring. These controls
identify a source lifetime discrepancy rather than evidence of equality.
The original binary arm retains the folded right operand in EBX and the
binary node in EDI across the IsFoldable call.

The scanner remains 430/450. Additional array/reference ownership,
symbol-table member overloads, reset ownership, cursor-returning helpers,
and ordinary register-qualified locals did not recover its 20 remaining
lookup-argument instruction bytes.

The 1,604 recorded trial rows (including failed compiles, duplicate
emissions and interrupted grids) and the 409/412-byte diagnostic sources
and disassemblies are preserved in `tmp/vuc-agent53/results/`.
No explicit hardware-register binding, assembly, padding, compiler
modification or comparator relaxation was used.

Exact bodies remain 283/298; selected protected partials increase to
3,291/29,196 bytes. The entire linked ELF is not yet reconstructed.
