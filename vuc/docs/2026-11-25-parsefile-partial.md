# November 25: file compilation pipeline authenticated

Original symbol `_Z9ParseFilev`, 0x0806fb30:
1947/2059 original-offset instruction bytes, 145 relocations,
279 literal-section bytes. Both configured GCC 3.3.3 snapshots
reproduce the score using `-O2 -frename-registers`.

Recovered the input stream's original construction and exception
cleanup, lexer initialization, parse and binding and semantic
error paths, translation, canonical reduction, optional export and
output extension change, instruction-list initialization, assembly
and output. The instruction list contains a vector and the genuine
513-bucket integer hash table. The lexer ABI remains provisional,
with its 120-byte object extent based on the original stack layout.

The first compilation matched 1924/2059. Assigning currFileName
before result restored 23 instruction bytes in the entry sequence.
The remaining 112 bytes are principally register scheduling and
stream/exception cleanup. The original length, references and
diagnostic literals are authenticated, but semantic equivalence
has not been independently established.

Other controls on AddFloat4Members tested Type copy construction,
assignment, builtin copying and per-member object ownership.
No additional authenticated result was obtained in the inspected
results before this checkpoint.

Combined inventory: 241 exact, 29 authenticated partials, 28
unresolved (six zero-sized). Partial bytes: 13,218/19,723.
Whole executable not reproduced.
