# November 25: constant reduction template closure

Both Canonize_TryReduceExpr<unsigned> (0x0804ffb0) and
Canonize_TryReduceExpr<int> (0x08050120) now reproduce 359/359
bytes and 13 authenticated relocations each, independently under
both configured historical GCC 3.3.3 snapshots using
-O2 -frename-registers.

The legacy partials matched 116/359 each. The successful source
keeps the typed integer success local and returns accepted & 1,
which expresses its single-bit Boolean result without the extra
nonzero conversion generated for the earlier implicit conversion.
The literal-resolution branch returns true inside the positive
isdigit condition, otherwise breaks to the shared false return
outside the switch. Together these ordinary source changes recover
the original return register and block/loop alignment exactly.

Negative controls: ordinary bool, int and unsigned success locals,
alternative lookup-loop spellings, and the prior implicit Boolean
conversion did not close the original 359-byte body. The two
instantiations now share one match-only source owner. Its IR layout
remains provisional and overlaps other owners; the old partials
remain historical evidence but are excluded from combined coverage.

Inventory: 248 exact (34,154 bytes), 23 partials
(13,322/18,751 bytes), 27 unresolved including six zero-sized.
No assembly, artificial padding, or matcher modifications.
The whole executable remains unavailable.
