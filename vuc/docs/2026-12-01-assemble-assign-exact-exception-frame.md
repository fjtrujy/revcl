# AssembleAssign — exact exception table and original frame

The original-frame 1226/5110 unit-context checkpoint and both previous
scalar-factory and exact-range-start diagnostics remain intact. The new
selected source is `probes/AssembleAssignExactExceptionFrameDec01.cpp`,
with `config/assemble_assign_exact_exception_frame_partial_dec01.json`.
It reproduces **2377/5110 strict original-offset bytes**, the original
0x198 stack frame, all 35 audited stack-slot arguments, and all 34 bytes
of the original function-local exception table.

## Genuine source ownership

The indexed array load explicitly constructs ConstExpr_Data from its
type and expression fields, with the constructor taking both pointer
fields by const reference. The indexed vector memory store uses the
same constructor but captures the checked expression field by const
reference and the type pointer by value. The indexed integer store
retains its fixed-kind copy constructor. These are real operand lifetime
contracts, not added padding or register constraints.

The one-byte excess of the exact-range-start diagnostic disappears
through the two-field constructor in the array load. The mixed indexed
vector operand ownership restores the original frame without changing
any exception range. The exact scalar interval [586,873) (287 bytes)
and first exception range [307,743) (436 instruction bytes) are retained.
The intervals overlap and must not be added as independent coverage.

## Verification

All three historical compiler configurations (January 25, December 6,
archived period frontend) reproduce relocated text SHA256
`de0b8afd21891447ef8e14affa4138bfa1ee04300638d3de9169292c4fa0ca57`.
There are 214 authenticated relocations and 216 authenticated literal
bytes. The standalone source has fewer unit literals than the previous
885-byte unit-context probe; this is not loss of function verification.
The original-length strict matcher counts 2377/5110 instruction bytes.
Mapped non-padding diagnostic: 3769/5090, with 112 rejected transfer
bytes; this is not strict credit.

The original and candidate LSDA bytes at function-relative offsets
decode identically:

| Start | Length | Landing pad | Action |
| ---: | ---: | ---: | ---: |
| 307 | 436 | 0 | 0 |
| 774 | 5 | 5092 | 0 |
| 798 | 194 | 0 | 0 |
| 1017 | 5 | 5092 | 0 |
| 1041 | 4069 | 0 | 0 |

Original 34-byte encoding:
`ffff011eb302b4030000860605e427009e06c2010000f90705e427009108e51f0000`.
The object LSDA was extracted via its function-specific FDE relocation
and compared directly with the original authenticated ELF bytes. No
exception-table or text modifications were performed after compilation.

## Trial ledger and remaining work

640 trial records across eight families (including duplicate outputs),
151 strict original-length comparisons and seven recorded compile or
relocation failures. The best original-frame exact-LSDA variant is
offset-mix/63. The exact-table variants with smaller frames were not
selected; nor were the alternatives with exact offsets but wrong
function extents. Scratch generators and results are in
`tmp/vuc-agent98/`. No inline assembly, artificial padding, forced
registers or relaxed scoring was used.

The selected source remains experimental: 2733 instruction bytes still
differ, and a complete linked ELF has not been reconstructed. Future
work should retain the exact 34-byte exception table, original frame,
extent, scalar interval and all audited slots, and reconstruct the
remaining memory-store and generic-array instruction scheduling.
