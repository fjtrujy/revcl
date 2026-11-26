# Unresolved-function frontier — November 26

The protected application inventory after this round has 253 exact source
functions, six exact runtime functions, 29 partials and ten unresolved
functions. The two newly authenticated partials are ExportSymbols (567/4583)
and Check(ASTLValExpr*) (203/5174); see their separate notes and manifests.
Both use the independently verified 28-byte type-name table. It is shared
data, not 56 unique bytes. No existing partial score was optimized.

## Unaccepted source reconstructions

The following sources are deliberately not in any acceptance manifest.
Their original-size comparisons did not pass. Candidate lengths are
diagnostic only; no matching instruction bytes are counted.

| Function | Original extent | Candidate extent | Source |
| --- | ---: | ---: | --- |
| AssembleAssign | 5110 | 5109 | AssembleAssignChannelOwnerNov26.cpp |
| AssembleExprReg | 1315 | 1314 | AssembleExprRegConstFallbackNov26.cpp |
| AddFloat4Members | 4538 | 4536 | AddFloat4MembersDirectCopyNov26.cpp |
| Translate(ASTStmt*) | 3749 | 3781 | TranslateASTStmtInlineCopyNov26.cpp |
| Check(ASTStmt*) | 6119 | 5895 | CheckASTStmtCallOwnerNov26.cpp |
| AssembleBinOpInt | 7588 | 7343 | AssembleBinOpIntFreshNov26.cpp |

The first two lengths use the existing historical flags
-O2 -frename-registers -falign-jumps=4; the other three use
-O2 -frename-registers. These are provisional source models, not
verified semantic equivalents.

### AssembleAssign

Recovered the array copy/load, indexed and non-indexed integer/vector
memory store, vector and scalar move, ordinary register assignment and
constant definition cases. The initial source generates the original
external-call counts for all twelve call targets, including 8 allocations,
11 AssembleExprReg invocations and 14 temporary-register creations.
Separate scalar and vector channel accessors reach 5107 bytes under
-O2 -frename-registers. Original frame is 0x198, versus 0x168 in the
initial 5013-byte candidate. Constructor-copy, register lifetime,
case-splitting, explicit name references and historical alignment
controls yielded no accepted extent. Preserve the original allocation
order and the source-level match guards; do not add padding to close the
one-byte length gap.

### AssembleExprReg

Recovered the constant fallback path from the original branch at
0x08052168: a constant with an unhandled type goes directly to the
general assembler, not through unrelated unary and register cases.
The near-extent source uses a diagnostic historical branch-likelihood
hypothesis, not evidence of original source spelling. Original frame
0xa8 still differs from the candidate. Register copy/accessor,
zero-literal ownership, suffix temporary and explicit return-value
controls failed to produce an authenticated extent. Next use authentic
shared channel/temporary ownership rather than repeating these grids.

### AddFloat4Members

All fifteen component and swizzle entries have been modeled. The
closest direct field-copy candidate is 4536 bytes, but constructs the
name before allocation, unlike the original. Allocation-before-name,
constructor parameter order, implicit Type construction, scalar/swizzle
helpers, reference ownership and historical alignment controls did not
produce an accepted candidate. The original starts with allocation, then
constructs the temporary Type and MLGameString. It also retains the
Type normalization test in subsequent entries. These facts are more
useful than simply reducing the extent gap.

### Translate(ASTStmt*) and Check(ASTStmt*)

The statement translator includes all ten AST cases and reproduces a
3781-byte extent for the retained byte-list copy owner (a separate control
reached 3733 bytes). Its first switch
destinations are close, but later destinations differ. Explicit line
references, return intermediates and alternate inlining did not pass
the strict jump-table gate. For the checker, the call-owner model
includes all original external call counts and the Type-assignment
merge and call validation diagnostics. The first four switch
destinations are exact or within one byte, but the assignment and
call diagnostic bodies are shorter than the originals. Continue with
the real Type streaming and value-copy lifetime, not jump-table
patching.

### AssembleBinOpInt

A provisional source model now covers the eighteen recovered dispatch paths,
including immediate and general arithmetic, integer-to-vector multiply and
divide, equality, relational and logical operators, and bitwise operators.
The model reproduces 16 allocations, 37 temporary-name creations,
22 AssembleExprReg calls, nine Assemble calls, 14 label creations and
13 MLTempString constructions. The diagnostic literal is recovered verbatim
from 0x08072ac0. The retained sequential allocation version is 7343 bytes;
the original is 7588. A named-register/nested-allocation control reached
7597 bytes, but it changes the original allocation order and is not an
accepted source. The original frame is 0x228; the candidate frame and
shared Add/AddB/AddL tails still differ. Treat the model as a starting
point, not a semantic-equivalence or instruction-byte claim.

### Next work

Continue unresolved source families. The large general assembler,
integer/float4 binary operators, expression checker and parser semantic
actions have not been authenticated. The parser grammar data has its
own verified checkpoint, not an accepted script_parse body.

## Follow-up after general assembler authentication

Commit 647dedbf established the general expression assembler partial
(660/7990 bytes, 436 relocations, 410 literal bytes) in both GCC snapshots.
The inventory is now 259 exact including runtime, 30 partial, nine
unresolved. The following additional probes remain **unaccepted**.

| Function | Original extent | Diagnostic extent | Probe |
| --- | ---: | ---: | --- |
| Translate(ASTStmt*) | 3749 | 3749 | TranslateASTStmtLineFirstNov26.cpp |
| AssembleBinOpFloat4 | 9258 | 9301 | AssembleBinOpFloat4OwnerNov26.cpp |
| AssembleBinOpInt | 7588 | 7449 | AssembleBinOpIntZeroChannelNov26.cpp |

The statement translator uses line-first Jump_Data construction. Its
eleven relative switch destinations differ by
[0, 0, 0, -2, -1, -1, -1, 0, -1, -2, -4] bytes from the ELF.
Equal extent does not suffice: the jump-table gate still rejects it.
In the Do case the original calculates the line member address before
allocation, whereas the candidate uses a displaced load after the
string copy. Further genuine ownership work is necessary.

The float4 probe models the accumulator, ordinary scalar/vector
arithmetic, reciprocal/division and relational paths; error is a bool.
It uses separate operand arguments and source-level temporary ownership.
The integer probe corrects channel selection for multiply, divide,
equality and logical operands to zero; arithmetic keeps the destination
channels. These are diagnostic reconstructions, not accepted semantic
equivalents. The float4 probe uses -O2 -frename-registers
-falign-jumps=1; the other two use -O2 -frename-registers.

Additional accessor, explicit base-copy, type lifetime, constructor
ordering, shared translation unit and historical flag controls did not
authenticate another function. The closest register/assignment extents
remain 1314/1315 and 5109/5110. No byte score has been credited for any
of these probes. Continue with actual source semantics and switch
destinations rather than altering the matching gate.

## Statement merge and float4 semantic ownership

The inventory remains unchanged: 259 exact, 30 authenticated partials,
nine unresolved. Two more source-level diagnostic probes are retained:

* CheckASTStmtMergeOwnerNov26.cpp: 6119 bytes with -O2 -frename-registers,
  equal to the original extent. Assignment-type merging is unconditional
  even after an IsAssignable diagnostic. The shared Type formatter and
  explicit result construction reproduce the first five switch destinations.
  The ten destination differences (candidate minus original) are
  [0,0,0,0,0,11,10,16,15,16]. This fails the protected jump-table check.
* AssembleBinOpFloat4SemanticOwnerNov26.cpp: 9238 bytes with
  -O2 -frename-registers, or 9255 with -falign-jumps=8, against 9258.
  The direct string constructor for acc/q avoids spurious MLGameString
  copies; the accumulator uses the BinOp_Data copy constructor. Comparison
  operands retain the original left/right order. Remaining differences
  include string copy counts (27 versus 28), Add (12 versus 11), AddB
  (3 versus 2), AddL (5 versus 3), and c_str (43 versus 40).
  These are useful shared-tail and lifetime clues, not a byte match.

Completed negative controls: 288 register dispatch, 216 suffix-value,
324 assignment pattern ownership, 72 statement member ownership, and
96 float4 type-properties variants. The register and assignment probes
still have extents 1314/1315 and 5109/5110; statement translation still
fails the same switch destinations. The allocation-before-name member
constructor controls still do not reproduce the original normalization
branches. Do not replay these grids without new structural evidence.
The scratch scripts and results are named nov27; the retained probes
are dated November 26. None changes an acceptance manifest.
