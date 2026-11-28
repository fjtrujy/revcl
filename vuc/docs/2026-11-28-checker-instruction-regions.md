# Expression checker instruction-region evidence

The unresolved `Check(ASTExpr*)` candidate already present in
`probes/CheckASTExprCheckedValueNov26.cpp` has 465 matching complete
instruction bytes at identical function-relative offsets. This is newly
authenticated evidence from the existing source, not a new function-body
reconstruction or a protected partial. The function extent is 19297 bytes
against 19262 original.

The earlier region diagnostic falsely treated the first zero byte of the
operator-class array at 0x08075eec as a string reference, causing an ambiguous
empty-string mapping. The dedicated verifier distinguishes the two known
operator arrays and two switch tables from actual referenced strings.
It independently verifies the operator tables (112 bytes) and Type-name
table (28 bytes), authenticates 1154 instruction relocations, leaves the
two dispatch relocations unmodified and excludes their entire instructions.
No unverified dispatch reference is credited, and only identical complete
instructions at identical offsets are counted. The ordinary full-function
matcher is unchanged.

Reproduced from a fresh compilation with `-O2 -frename-registers` on
the archived Debian GCC 3.3.3/GAS 2.14.90.0.7 toolchain and both rebuilt
December 2003 and January 2004 GCC snapshots configured with GAS 2.15.
All three generated identical verification records:

```sh
python3 vuc/scripts/verify_checker_instruction_regions.py \
  --compiler "$HOME/revcl-toolchain/period/g++-period"
```

The reproducible record is `config/checker_instruction_region_verification.json`.
No instruction bytes from this diagnostic are added to the protected
function totals.

## Other unresolved trials

The previous round's 211 statement source trials and this round's 246
recorded trials did not yield an equal-extent candidate with authenticated
dispatch tables. These numbers include repeated emissions, failed builds
and interrupted grids. The exact-table statement candidate is still 6121
bytes against 6119; the better instruction-region candidate remains 6119
bytes with two incorrect table destinations.

The Float4 allocation-first binder owner with the implicit string
destructor produces 4250 bytes, a 222-byte exact prefix and 46 LSDA records
(the original count), versus 4305 bytes, a 284-byte prefix and 91 LSDA
records for the previous explicit empty-destructor candidate. Neither
candidate is a new partial. This separates exception metadata from
instruction matching and makes the implicit destructor hypothesis more
plausible. It does not prove that the original implementation is recovered.

The December 2003 configured compiler has been rebuilt persistently at
`$HOME/revcl-toolchain/dec06-configured/g++-dec06-gas215-configured`.
The January 2004 configured compiler is likewise available at
`$HOME/revcl-toolchain/jan25-configured/g++-jan25-gas215-configured`.
Round-specific trial scripts and JSON are retained in `tmp/vuc-agent45/`
and `tmp/vuc-agent46/`. The reconstruction inventory remains 283 exact,
nine partials and six unresolved functions.
