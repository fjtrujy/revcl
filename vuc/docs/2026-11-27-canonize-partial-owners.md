# Canonize expression reducer and fold checkpoints

The two provisional C++03 source owners are match-only probes, not accepted
exact bodies. Both configured GCC 3.3.3 / GAS 2.15 snapshots (January 25 and
December 6) reproduce the following original-length comparisons:

| Function | Old | New | Relocations | Authenticated literal bytes |
| --- | ---: | ---: | ---: | ---: |
| Canonize_Reduce(IR::Expr_Data*) | 658/955 | 693/955 | 50 | 221 |
| Canonize_FoldExpr(IR::Expr_Data*) | 191/410 | 197/410 | 20 | 31 |

The reducer uses the shared canonicalization owner with actual predicate,
conversion, environment, rotation and reduction definitions. The additional
literal spans are the verified strings from those neighboring definitions;
no bytes are guessed or ignored by the comparator. The fold probe reuses the
child expression across the two nested dispatch paths. The original November
25 probe files and manifests remain available for comparison. The archived
Debian compiler also produces 199/410 for the fold recipe; the protected
floor is the 197/410 independently reproduced on both configured snapshots.

The historical compiler still differs in register allocation, control-flow
layout, and exception cleanup. In the reducer, predicting the genuine argument
loop condition as likely changes GCC's prologue profitability decision and
recovers the original push-based register save and 0x4c-byte stack frame.
That structural candidate is 948 bytes, seven bytes short of the original;
it is not an authenticated byte-match checkpoint. No assembly, forced
register variables, byte patches, or changes to the comparison policy were used.

Both configured partial checkpoint suites pass 19/19 with zero regressions.
Project inventory: 274 source-exact functions, six exact runtime bodies,
12 partials (4,149/32,413 original-offset bytes), six unresolved symbols.
No new fully exact function was accepted in this investigation.
