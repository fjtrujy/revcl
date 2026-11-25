# Canonize_Rotate: exact addition-tree rotation

The original VUC 2004.1 symbol _Z15Canonize_RotatePN2IR9Expr_DataE at
0x0804fa50 has 1,277 instruction bytes. It was previously unresolved.

The source recovers recursive processing of function-call arguments, memory
addresses, unary expressions and binary expressions. Four ordered binary
rotation cases lift the right-hand constant of an inner signed or unsigned
addition, preserving the observed ordering and copying the constant wrapper.
The reconstructed type and operator layouts follow the original vtable
identities and field offsets. Source names and original file boundaries
remain provisional.

Nested new expressions initially emitted additional allocation cleanup
paths. Splitting all seven allocations into genuine C++ locals in the
observed order removed those paths. Reference-taking constructors and the
recovered dispatch order yielded 1,246/1,277 bytes, with all differences
confined to the function-call argument loop. Using the list's Size() and
operator[] accessors in the ordinary indexed loop resolved all 31 bytes.
The final source is vuc/src/CanonizeRotate.cpp, retained as a historical
match-only owner until overlapping IR declarations can be consolidated.

Both independently recovered configured-GAS GCC 3.3.3 snapshots
(2004-01-25 and 2003-12-06) compile the original-length function under
-O2 -frename-registers. The strict matcher authenticates all 54 relocations,
including the six original vtable identities, and matches 1,277/1,277 bytes.
No inline assembly or byte editing is used.

Current inventory: 241 exact functions, 25 authenticated partials,
32 unresolved symbols (26 nonzero-sized). Exact instruction bytes: 31,014.
This is function-level evidence, not a complete linked ELF.
