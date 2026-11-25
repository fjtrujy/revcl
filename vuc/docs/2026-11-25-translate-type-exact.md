# November 25: Type translation byte-exact closure

Translate(Type const&, unsigned int, int) at 0x0806a9b0 now
reproduces 352/352 instruction bytes and 12 authenticated
relocations using both configured historical GCC 3.3.3
snapshots with -O2 -frename-registers.

The prior 64/352 legacy partial had two incorrect branches:
zero-component arrays share the UInt construction path, and
the vector classification tests flag 0x4, not 0x400. Restoring
the shared unsigned return, the explicit scalar width load,
and the array branch raised the match to 321/352. Passing the
array length by const reference in Array_Data's constructor
restored the allocation/store scheduling and raised it to
339/352. Compiling after the genuine expression-list translation
eliminated the last 13 register-encoding differences.

The expression-list neighbor in this alternative unit matches
239/256, not its independently accepted 256/256. Its previous
exact source and manifest remain untouched. The new owner
is match-only, not evidence of a complete original translation
unit or finalized class ABI.

Negative controls: the direct goto-to-unsigned dispatch
compiled to 356 bytes; branch hints, alternative case orders,
and scalar helper/accessor variants did not close the final
13 bytes. The historical legacy partial is retained as evidence
but excluded from the combined partial inventory.

Inventory: 246 exact (33,436 bytes), 25 partials
(13,554/19,469 bytes), 27 unresolved including six zero-sized
symbols. No matcher changes, assembly, or artificial padding
were used. Whole executable remains unavailable.
