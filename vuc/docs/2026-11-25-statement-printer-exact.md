# Statement printer: exact neighboring source context

Print(ASTStmt*, std::ostream&) at 0x0805b7e0 now matches all 2231
original instruction bytes, up from 2204/2231. Both GAS-configured
historical GCC snapshots independently authenticate 151 relocations,
59 literal bytes and all ten switch table destinations (40 bytes).

The successful compilation unit defines the real lvalue printer, then
the function-call printer, then the statement printer. The latter's
function-call case retains the genuine local ASTFunCall pointer.
Ordinary -O2 -frename-registers -ffunction-sections -finline-functions
suffices; no forced registers or comparator changes were needed.
The old configured partial recipe remains as historical evidence, but
is removed from the active partial suite. PrintASTStmtOwner.cpp is a
match-only owner because the neighboring definitions overlap existing
units; unified source-unit ownership remains to be established.

Other investigated contexts did not improve the protected expression
printer (1081/1089), arena cleanup (45/46) or hash copy constructor
(80/166). The experimental matrices are retained in the historical
guest under /tmp/vuc-printer-local-owner-nov25,
/tmp/vuc-printer-permutations-nov25, /tmp/vuc-arena-allocator-order-nov25,
/tmp/vuc-arena-lifecycle-order-nov25 and /tmp/vuc-hash-value-ref-nov25.

Combined inventory: 237/298 exact functions (28,298 instruction bytes),
23 partials (9,128/12,359 bytes), 38 unresolved symbols.
Whole-ELF equality is not established.
