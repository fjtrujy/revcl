# Hash-table copy list ownership

The copy constructor at `0x0804f420` improves from 80/166 to 163/166
original-offset bytes with all four relocations authenticated. This is a
partial checkpoint, not a new exact function. The candidate is
`vuc/probes/HashCopyListOwnerNov27.cpp`, using ordinary C++03 list copying,
node construction, and destination-link publication. Its source is still
provisional and not a link-ready replacement for the shared class header.

The separately guarded bucket copy and inner list-copy helper recover the
original loop and object lifetime. Saving the source value before publishing
the destination link produces 163/166; the otherwise equivalent direct
assignment version produces 162/166. The remaining bytes at offsets 94, 99,
and 111 encode a swap of the source-reference and value scratch registers.
The original loads the reference into EDI and the value into ECX; the
candidate uses ECX and EDI respectively. The tail pointer is EAX in both.
The candidate RTL before renaming contains the reference in EDX, the saved
value in EAX, and the tail in ECX. Overlapping live ranges prevent the
renamer from choosing the original pair. Further progress should change
real ownership/lifetimes rather than force registers or edit machine code.

The 163-byte result independently reproduces on the archived GCC frontend
with both historical assembler configurations, and on both rebuilt
GAS-configured GCC snapshots. The older compatibility recipe emits a
different extent (178 bytes), so its 80-byte checkpoint remains intact.

The search covered over 1,000 recorded compilation/shape trials (including
repeated and rejected variants, and interrupted grids): list helper shape,
node ownership, field access, constructor arguments, publication order,
key/hash/value contracts, authentic preceding functions, full Binder owner,
compiler options, and register-allocation diagnostics. None produced an
exact match. No comparison rules were weakened.

Both configured partial regression suites pass 20/20, with 14,183/43,531
bytes across their experiments and no regressions. The combined inventory
now selects 11,500/41,164 bytes across 19 partial functions. Exact counts
remain 267 source bodies plus six runtime bodies (273/298). Whole-ELF
matching is still unavailable.
