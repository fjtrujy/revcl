# AssembleAssign — vector and memory operand lifetimes

The selected original-offset checkpoint at 0x08054da0 advances from
1171/5110 to **1202/5110** and now retains the original 0x198 stack frame.
It improves the original-frame 1113-byte alternative by 89 bytes.
Both earlier recipes remain available as independent research checkpoints.

The winning source is `probes/AssembleAssignVectorLifetimeNov30.cpp`,
with `config/assemble_assign_vector_lifetime_partial_nov30.json` and
`-O2 -frename-registers` (memory trial 10). All three historical compiler
configurations independently reproduce the relocated function SHA256
`f792022dd2450e9640f5b07bc416d45809eece6d99d011d7f13e77b0f8221124`.
The original extent, 214 authenticated text relocations, 216 literal bytes,
35 audited call-slot arguments across 17 calls, both fixed-kind constructors,
five exception records and the shared landing pad at +5092 are retained.

## Source changes

The source-name reference spans both vector branches. The destination
reference is narrowed to the nonzero-width clone branch. For the zero-width
move, the destination name is evaluated directly from the actual Reg_Data.
This reduces unnecessary vector type and name spills.

The indexed memory cast binds the cast operand after assembling the offset.
The actual memory type field is bound before the base-expression field in
both constant-address paths. The two sq paths use the memory receiver for
the target channel read, while retaining the type-field reference for the
assembly mask and suffix. These changes restore the original 0x198 frame
while retaining the shorter vector region. They are hypotheses about real
field and temporary lifetimes, not claims about historical source spelling.

## Exception table

All offsets below are decimal and function-relative. Rows are start,
length, landing pad and action.

| Original | Previous original-frame | New selected |
| --- | --- | --- |
| 307,436,0,0 | 307,436,0,0 | 307,436,0,0 |
| 774,5,5092,0 | 774,5,5092,0 | 774,5,5092,0 |
| 798,194,0,0 | 801,212,0,0 | 801,200,0,0 |
| 1017,5,5092,0 | 1044,5,5092,0 | 1032,5,5092,0 |
| 1041,4069,0,0 | 1071,4039,0,0 | 1059,4051,0,0 |

The first two records remain exact. The sum of absolute differences across
the corresponding record fields drops from 108 to 60. The vector protected
call is 15 bytes late rather than 27; the third range starts 3 bytes late
and is 6 bytes too long. Six of 34 encoded LSDA bytes still differ.
The separate mapped non-padding diagnostic improves from 3228/5090 to
3546/5090 (106 rejected transfer bytes); this is not strict coverage.

## Experiment ledger

952 generated trial records across nine families, including duplicate
compiler outputs and wrong extents; 161 strict original-length comparisons.
The local trial sources, logs and ledgers are in `tmp/vuc-agent93/`.
The real neighboring statement/fragment or full unit trial reproduced
1137/5110 with the original frame but retained the 27-byte displacement.
A 5111-byte original-frame diagnostic (merge/99) moved the vector call
to +1024, only 7 bytes late, but also displaced the scalar call by -6 bytes
and the cleanup pad by +1. It is not strict coverage. The 1255/5110
vector-branch diagnostic (trial 56) has the original frame and 35 slots,
but reorders the vector path, moving its protected call by +363 bytes
and reducing the LSDA match to 25/34. It is deliberately not selected:
the current priority is recovering the original exception ranges and
body topology rather than maximizing incidental matching bytes.

No matcher changes, fabricated addresses, forced registers, inline
assembly, or artificial padding were used. The complete linked ELF remains
unavailable.

## Next work

Start from the 1202-byte original-frame checkpoint. The scalar protected
call is exact; its subsequent return preparation still displaces the
third exception record by three bytes. The vector branch still spills a
source-name reference and needs the original live type/name receiver
contract across its allocation and Reg_Data construction. Recover these
local structures and the 15-byte vector displacement before pursuing
global scheduling refinements.
