# Hash-table copy constructor: byte-exact closure

`MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>`
copy constructor at `0x0804f420` is now **166/166 bytes**, with all four
original relocations authenticated and no differing offsets. The clean
match-only source is `src/HashCopyRecoveredOwner.cpp`, and its manifest is
`config/hash_copy_exact_nov27.json`.

The preceding `HashCopyListOwnerNov27.cpp` checkpoint matched 163/166. The
remaining bytes represented a source-reference/value register swap. The
winning genuine node constructor initializes the key/hash, assigns the
value, publishes the node through the destination link, then clears its
next pointer. Historical GCC schedules these operations exactly as in the
original. The separately guarded bucket-copy/list-copy helper is unchanged.
The original class spelling and complete shared-header ownership are not
proved; this owner must not be linked alongside the provisional definitions.

The clean tracked candidate was independently compiled using the archived
Debian frontend with original period GAS and GAS 2.15, plus the Jan25 and
Dec06 rebuilt GAS-configured snapshots. All four emitted exactly 166 bytes
with four verified relocations. The recipe is the common archived unit
recipe `-O2 -frename-registers -finline-functions`. No compiler changes,
forced registers, assembly, comparator changes, or binary modifications.

Experiments: 300 recorded alternative Append/Value-reference ownership
trials did not exceed 146/166. The real constructor publication-order
search found the exact result in its ninth recorded trial, shape
`[0,3,0,0]` (`value=v; *slot=this; next=0;`). Guest scratch reports are
`/tmp/vuc-agent23-hash-append/results.json` and
`/tmp/vuc-agent23-hash-lifetime/results.json`. The source and manifest
above reproduce the result independently of scratch files. The older
80-byte and 163-byte partial checkpoints remain protected for their
respective recipes; the combined ledger counts the exact body once.

Inventory: 268 source-exact functions (60,556 bytes), six runtime bodies
(234 bytes), 274/298 total exact bodies, 18 partials (11,447/40,998 bytes),
six unresolved. Whole-ELF equality remains open. Next closest target is
`TranslateFrag(ASTDecl*)` at 2655/2659.

Both archival exact suites passed 5/5 (4,559/4,559 bytes). All 235
unit tests, the CMake manifest check, and the native macOS VUC object
build and CTest passed.
