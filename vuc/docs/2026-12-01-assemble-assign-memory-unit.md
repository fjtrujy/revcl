# AssembleAssign — memory operand ownership and compiler-unit scheduling

The 2377/5110 original-frame and exact-exception-table baseline remains
intact. The selected checkpoint now advances to **2442/5110** in
`probes/AssembleAssignMemoryUnitDec01.cpp`, with manifest
`config/assemble_assign_memory_unit_partial_dec01.json`.

A simpler standalone alternative,
`probes/AssembleAssignMemoryFieldDec01.cpp`, with
`config/assemble_assign_memory_field_diagnostic_dec01.json`, reproduces
2418/5110. It changes only the indexed vector store's RHS binding from
a captured pointer value to a reference to the original pointer field:

```cpp
Expr_Data *const &right=s->right;
```

This improves the strict byte match by 41 bytes in the original-offset
interval [2080,2990). Reintroducing the genuine neighboring assembler
unit improves the initial [0,307) interval by a further 24 bytes.
The four originally local assembler functions retain local linkage.
The neighboring definitions are independent provisional copies; this
experiment does not accept or replace their separately matched bodies.

## Mandatory structural checks

Both sources reproduce the 5110-byte extent, 0x198 stack frame, original
34-byte function-local LSDA, and 35/35 audited stack-slot arguments.
The entire [307,873) interval remains byte-exact (566 consecutive bytes,
including both previously reported overlapping scalar and first-range
intervals). Both protected constructor calls and all five exception
ranges are exact. No exception-table patching, forced registers, inline
assembly, fabricated addresses, artificial padding, or scoring
relaxation was used.

All three historical compilers independently reproduce the relocated
function hashes:

- Selected unit: `98525770b44e56dac855655ccddaa575b990284c26814c00a1cff03d693d6124`
- Standalone: `c4f9361b1ca6cdcb34833c6be41ffd5af168298d3414c74528b08d4edd33b061`

Both authenticate 214 function relocations. The full unit authenticates
885 literal bytes; the standalone source authenticates 216.
Mapped instruction diagnostic: 3781/5090 non-padding bytes for the unit,
3769/5090 for the standalone, with 112 rejected transfer bytes each.
These mapped counts do not constitute strict matching credit.

## Remaining scheduling differences

The original and candidate GenTmp calls occur in the same order.
Their function-relative displacement, in bytes, is:

```
baseline: 0 -46 -22 -5 -39 -20 -18 -17 -13 5 3 0 0 0
selected: 0 -46 -22 -5 -39 -18 -18 -17 -13 5 3 0 0 0
```

The final [4440,5092) region retains 650/652 matching bytes and the
cleanup pad is exact. The major residual remains in the middle memory
store paths, especially the evaluation of channel masks and temporary
register name/result lifetimes before GenTmp and AssembleExprReg.
The original computes the two masks before the temporary allocation in
the vector memory cases, whereas several candidate forms compute a mask
after GenTmp or cache the type pointer rather than its field reference.

Across eight experimental families, 684 trial records (including
duplicate outputs) yielded 318 strict original-length comparisons.
The source-only tests covered channel evaluation order, actual pointer
field lifetimes, temporary register factories, formatting views,
real shared helpers and genuine unit context. No compile/relocation
failures were recorded in these ledgers. A 2419-byte alternative lost
six bytes from the protected scalar/first-range union and was rejected.
The 2420-byte standalone formatting alternatives are useful research
variants, but the simpler 2418-byte field change was preferred for the
standalone diagnostic. Scratch generators and results remain under
`tmp/vuc-agent99/`.

The selected implementation is experimental. 2668 instruction bytes
still differ. Preserve the original frame, extent, complete exception
table, all audited slots and the 566-byte exact interval in future
improvements. Whole-linked ELF reconstruction is still unavailable.
