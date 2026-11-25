# November 25: Value constant parser exact closure

Value::Set(ASTConstValExpr const*) at 0x0806e7d0 now matches
455/455 bytes, 15 authenticated relocations and 11 verified
literal bytes with both historical GAS-configured GCC snapshots
using -O2 -frename-registers.

The legacy original-length partial matched 67/455 bytes.
An embedded Type aggregate copy and sequential Boolean string
checks, followed by a 64-byte scratch buffer and direct cursor
advance by the parsed component length plus one, produced
413/455. Moving the cursor update after the numeric conversion
produced 447/455. Compiling alongside the actual Value arithmetic
methods produced 452/455. Including both type-conversion methods
before the arithmetic bodies removed the final register differences.
The selected source context is a matching hypothesis, not proof
of the original method order or a finalized shared Type ABI.

The independently accepted neighboring implementations remain
protected by their own manifests. The new source is match-only.
The old legacy partial is retained as historical evidence, excluded
from combined partial coverage. No artificial register binding,
binary substitution, or matcher modification was used.

ListFile::Generate remains at 1114/1206. Completed prior experiments:
recovered writer ownership (160 candidates), headers (36), result
scope (45); additional genuine read/append helper variants (32)
and public declaration order/layout (48) did not improve it.
Do not replace the protected checkpoint with the 1104/1206
combined writer unit.

For Value::Set, embedded Type variants alone did not recover
the required extent. The 108 cursor advance variants and 48
statement-order variants led to the near-exact checkpoints.
Constructor/dispatch context, numeric helper and glibc prototype
tests did not close the eight residual bytes. The arithmetic
and conversion context was decisive.

Inventory: 251 exact (36,096 instruction bytes), 20 partials
(12,182/16,809 bytes), 27 unresolved including six zero-sized
symbols. The full executable remains unreconstructed.
