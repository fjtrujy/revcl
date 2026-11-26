# Expression register lowering partial (2026-11-26)

The previously unresolved `AssembleExprReg` at 0x08051cd0 now has a
protected, original-length C++03 reconstruction in
`probes/AssembleExprRegSuffixReferenceNov26.cpp`.

The channel suffix emitter captures the destination mask by const reference
rather than by value; the constant and register dispatch use ordinary
conditions without the earlier branch-likelihood hypotheses. GCC 3.3.3
with GAS 2.15 emits the original 1315-byte extent using -O2
-frename-registers. Both January 25 and December 6 snapshots reproduce
134/1315 instruction bytes, 59 relocations and 101 referenced literal
bytes. The empty-string reference is mapped to the original empty literal
at 0x08072286, not treated as anonymous alignment padding. The matcher
and acceptance requirements are unchanged.

The result is provisional, not a claim of complete semantic equivalence:
register allocation, branch ordering, shared instruction emission, and
temporary lifetimes remain different. A second build with -falign-jumps=4
matched 126 bytes; the stronger default-alignment build is retained.

The new inventory is 259 exact (including six runtime bodies), 31 partial,
eight unresolved. No whole-executable equality is claimed.
