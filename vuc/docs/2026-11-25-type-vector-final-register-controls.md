# November 25: Type vector final register controls

The protected Type vector insertion remains 516/525, with both iterator
copy siblings exact at 79/79 and 86/86. No acceptance changes.

The original nine remaining instruction bytes are at offsets 376, 385,
387, 477, 480, 488, 491, 494, 497. The first three select the newly
allocated storage pointer; the remaining six select temporaries used
during catch cleanup. GCC's unmodified RTL dumps from -da expose
register-renaming decisions in the corresponding candidate paths
(see /tmp/vuc-type-vector-rtl-nov25/0.cpp.28.rnreg). In particular,
basic block 18 renames SI to AX and block 19 renames AX to SI and
DX to BX. These are diagnostic observations, not instructions to bind
registers or modify the compiler. No original compiler RTL is available.

The original Bind(MLGameString&, SymbolTable&) is the actual caller of
the vector insertion specialization, at 0x0804d29d. Its import format
uses a dollar-prefixed variable name with type and register-name tokens;
otherwise it reads a function name, return type, parameter count and
individual Type values into a vector, then copies that vector into the
symbol-table entry. The new provisional import-owner probe models these
operations. It is not an accepted reconstruction of Bind. Placing it
before the explicit template instantiations often produces a 440-byte
insertion body, omitting the original exception landing path. Placing
it after them can retain the 525-byte body but does not improve 516/525.

Inspected experiment reports in the historical oracle:

| Report directory (under /tmp/vuc-) | Processed cases | Best |
| --- | ---: | ---: |
| type-vector-template-order-nov25 | 54 | 516/525 |
| type-vector-binder-scheduler-nov25 | 26 | 516/525 |
| type-vector-import-owner-nov25 | 25 | 516/525 |
| type-vector-header-lifecycle-nov25 | 18 | 516/525 |

The last two sweeps were stopped before completion. Cases are not
necessarily distinct emitted bodies. All experiments retain the strict
extent and relocation checks. The previous source, manifest and scores
remain unchanged. Do not repeat template ordering, header ordering or
scheduler grids without additional evidence.

Next: investigate a different existing partial (TryOpenFile, currently
682/754, or Canonize_FoldExpr, 191/410) instead of repeatedly varying
the same nine register encodings. Retain the new import parser as
provisional source-context evidence for future work.

Inventory: 251 exact (36,096 bytes), 20 authenticated partials
(12,209/16,809), 27 unresolved including six zero-sized symbols.
Whole executable remains unreconstructed.
