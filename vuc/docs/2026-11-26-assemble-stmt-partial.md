# November 26: first authenticated statement assembler partial

Assemble(IR::Stmt_Data*, InstructionList&) at 0x08054720 was unresolved.
The first 19 processed candidates in the new constructor/lifetime sweep
recover a full 1654-byte extent by using the real base copy constructor
in ConstExpr_Data rather than constructing the expression base from
a hardcoded kind. The candidate is preserved in
probes/AssembleStmtCopyBaseNov26.cpp. Both configured GAS 2.15 historical
GCC snapshots reproduce 119/1654 instruction bytes at their original
offsets, with 84 resolved relocations and 122 authenticated literal bytes.
The low score is an initial checkpoint, not a claim of equivalent
runtime behavior. The original allocates a 0xac-byte stack frame;
the candidate still differs in local and register ownership across its
dispatch and return paths. Keep the original scope, loop, conditional,
inline assembler and function-call semantics under investigation.
No assembly, patching, artificial padding or matcher changes.

The remaining 15 application functions should be prioritized for
original-length partials. Combined inventory: 253 exact source-manifest
functions, six independently exact runtime bodies, 24 partials
(17,447/26,120), and 15 unresolved symbols.

Validation: 19/19 configured partials on both snapshots without regression;
222 Python tests and 14 CTest checks pass.
