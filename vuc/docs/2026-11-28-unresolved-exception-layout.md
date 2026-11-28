# Unresolved statement and Float4 exception-layout evidence

No new protected partial or exact function was accepted in this round.
The archived GCC 3.3.3 (Jan25 Debian) and GAS 2.14.90.0.7 period driver
were used; the configured snapshots have not yet been rebuilt since the
oracle restart. All results below are diagnostic, not inventory credit.

## Check(ASTStmt*)

The 6119-byte baseline reproduces all 17 LSDA call-site records' landing-pad
offsets, and 13 complete records. Four call-site starts differ by one byte.
This supports the recovered scoped-node cleanup structure independently of
instruction matching, but does not prove complete semantic equivalence.
The baseline retains 3121 matching complete instruction bytes, excluding
the unresolved dispatch instruction.

Case order `-1,0,1,2,3,4,6,7,5,8` with return-form controls yields 6119 bytes
and nine matching switch destinations. Its 3105 matching instruction bytes
are worse than the baseline, so it is not an improved checkpoint.

Case order `-1,0,1,2,8,4,6,7,5,3` yields all ten correct relative dispatch
destinations but a 6121-byte body. It has only 2538 matching complete
instruction bytes (361 relocations processed, dispatch excluded by the
existing diagnostic). The seven-pointer Type name table still matches.
This is not a two-byte-near-exact function: its cleanup branches and stack
slots differ throughout. Loop alignment 3 or 4 yields 6117 bytes with all
ten destinations still correct. None of the tested legal compiler options
or scoped cleanup forms establishes both the extent and table gates.

## AddFloat4Members

The existing direct-copy source produces 4536 bytes versus 4538 original.
The relocation-aware instruction-region diagnostic verifies 205 bytes:
[0,1) and a new contiguous cleanup block [4000,4204), including every
instruction boundary. All 138 candidate relocations were resolved using
original referenced symbols and literal contents. The earlier 284-byte
prefix comes from a different allocation-first candidate; these results
must not be added together as if they were from one object.

The direct-copy candidate and original each have 46 LSDA records. Their
landing-pad offsets match in 26 records (including zero offsets), but no
complete record matches. The cleanup block first diverges at +0x106c:
the original has a four-byte alignment instruction followed by a near jump;
the candidate emits a short jump. Subsequent alignment choices partially
compensate. The main construction path still differs substantially.
The allocation-first, empty-string-destructor hypothesis with -fno-gcse
produces 91 LSDA records, a worse exception contract. None of the tested
Type subobject, constructor, ownership, normalization, or period alignment
variants yielded the original 4538-byte extent. In particular, the original
13 middle-entry normalization comparisons remain absent.

## Ledger and next steps

833 recorded trials/rescoring rows (includes duplicate emissions, failed
compiles and interrupted grids). Harnesses, exact case-order sources and
JSON evidence are preserved locally under `tmp/vuc-agent43/`, especially
`results/exception-records.txt`, `results/float4-cleanup.json`, and
`results/statement-regions.txt`. The standalone diagnostic EH script uses
actual FDE augmentation and LSDA records, not guessed exception ranges.
No handwritten assembly, artificial padding, forced registers, or matcher
changes were introduced. All round-specific jobs were stopped.

Do not repeat broad equivalent constructor, order, and alignment sweeps.
For Float4, compare the actual temporary lifetime and normalization flow
against the original LSDA ranges, preserving the verified cleanup block.
For the checker, favor the higher-scoring 6119-byte baseline and resolve the
specific absolute-store register differences; the all-ten-offset source
is a useful control, not a better instruction match. Consider a different
unresolved target if these discrepancies cannot be explained at source level.
Inventory remains 283 exact (277 source + six runtime), nine partial and
six unresolved functions.
