# November 25: actual parameter checker

The previously unresolved CheckActualParamList at 0x08061a20 now
has an authenticated 698/2510 original-offset byte checkpoint.
Both GAS-configured GCC 3.3.3 snapshots reproduce the same score
with -O2 -frename-registers, 167 relocations and 144 verified literal
bytes. The original Type layout and source-level semantics remain
provisional; no runnable semantic checker is claimed.

Recovered behavior includes separate too-many and too-few diagnostics,
checking the minimum of actual and formal counts, comparing flags,
reporting filename and top match-stack node line, and streaming
actual and formal types. The inline by-value Type stream formatter
masks the array and channel bits, prints the const qualifier and base
type, prints the array component count when present, and uses
MLTempString to construct the channel suffix. The name table is
an external reference to the original 0x08077b60 data symbol
(_ZZlsRSo4TypeE2tn). The candidate does not define the table.

The initial candidate was 2399 bytes. Explicit assignment-expression
ownership, returning the stream reference separately from insertion,
a signed array count, a by-value minimum and the list Last accessor
restore the 2510-byte extent. Case 1 first authenticated 591 bytes;
case 18 then authenticated 698. The literal mapping explicitly
includes the one-byte empty string rather than treating it as
unowned padding. No matcher changes were made. Both final objects
are /tmp/vuc-check-actual-final-{jan25,dec06}.o in the historical oracle.

The primary remaining discrepancy is the original Check call before
formal vector element selection, with the copy into the local Type
deferred to the loop latch. The candidate selects the formal element
before Check and publishes the copied Type early. This changes
instruction offsets throughout the diagnostic path. The original
stack frame and large count-error branch destinations match, but
the candidate is not yet close to byte-exact.

The AddFloat4Members argument-order controls (96) did not produce
the original extent. The parameter-owner, assignment and late-owner
sweeps were stopped after inspection, retaining the strongest
authenticated candidate. Reports are in /tmp/vuc-check-actual-param-
{owner,assign,late-owner}-nov25/results.json; the strict selected
assignment configuration is case 18.auth.json.

The reconstructed type formatter can also inform the still-unresolved
large Check(ASTExpr*) and Check(ASTStmt*) diagnostic bodies.

Inventory: 251 exact (36,096 instruction bytes), 22 authenticated
partials (14,524/21,017 bytes), 25 unresolved including six zero-size
symbols. Whole executable remains unreconstructed.
