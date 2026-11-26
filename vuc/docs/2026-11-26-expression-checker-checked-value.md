# Expression checker checked-value frontier

The protected inventory remains 259 exact functions (253 reconstructed
source functions and six runtime functions), 33 authenticated partials
and six unresolved functions. The new probe is not an authenticated
partial and receives no instruction-byte credit.

## Retained source

`vuc/probes/CheckASTExprCheckedValueNov26.cpp` uses the by-value return
of CheckEqual observed in the original binary-expression path
(the copy into the local Type immediately before operator-class
dispatch). It also allows unrecognized binary and unary operators
to leave their scope and reach the common invalid-expression return.
Both configured GCC snapshots produce 19297 bytes versus the original
19262, with identical jump destination deltas:

    [0, 0, -99, -16, 10, 66, -99, -116, -130, -80, -65]

The earlier 19027-byte probe had 11 endl and 155 C-string insertion
calls; the new probe has 12 and 156, respectively, as does the original.
The shared default exit and first binary case now have exact offsets.
The other nine switch destinations do not. This is a source and
control-flow hypothesis, not a proven runtime-equivalent reconstruction.

The independent operator-table verifier still authenticates 112 bytes
(including 12 name relocations) on both GCC snapshots. These are the
same operator data already counted in the semantic-frontier note,
not newly recovered bytes.

## Diagnostic controls

The prior inlined-pattern and constructor-order workers finished
without an accepted extent. Additional families in this round:

- Expression checker: returned Type and diagnostic ownership (23
  trials, 12 failed to compile because a case-local variable crossed
  labels); shared invalid exits and copy/merge scopes (15 successful
  compilations), followed by seven merge/result/callee ownership controls.
  The 19249-byte logical-operand-copy variant contradicts the original
  fresh bool metadata write; none passed authentication. The checked-value probe retains the best semantically
  supported layout from those families.
- Statement checker: diagnostic owner (46), list owner (47), explicit
  scope context (16), and historical register/optimizer flags (18).
  None improved the two one-byte-early switch destinations in the
  original-length dispatch-owner candidate.
- Float4 members: temporary lifetime (49) and Type factory result (50)
  controls did not yield an authenticated extent. Several sweeps were
  stopped after exhausting the promising shapes.
- Integer assembler: grouped guards (29) and actual matched-node
  pointer helper (48) controls did not produce the original extent.

The original logical binary branch explicitly writes a fresh bool
Type (2,0,0,0) to both expression and operand metadata. Do not retain
a candidate which copies the checked left operand merely because it
has a closer extent. The next useful evidence is the original
unary-result metadata ownership and function-call field reload,
plus actual source-level lifetime distinctions in the other functions.
