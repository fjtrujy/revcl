# November 30: statement assembler constant clone and result scope

The selected strict checkpoint remains 165/1654 at `0x08054720`, with
84 verified relocations and 122 literal bytes. The stronger experimental
source is `probes/AssembleStmtConstantCloneNov30.cpp` with
`config/assemble_stmt_constant_clone_diagnostic_nov30.json`.
Both historical GAS-configured GCC snapshots independently reproduce
1580 bytes with `-O2 -frename-registers`, 83 authenticated relocations,
and 795 mapped non-padding bytes. This is +40 over the previous 755-byte
structural result; no shifted bytes count toward strict coverage.

## Independent source hypotheses

| Candidate | Extent | Mapped non-padding bytes | Rejected transfer bytes |
| --- | ---: | ---: | ---: |
| Previous direct temporary | 1580 | 755 | 79 |
| Scoped condition-name | 1592 | 772 | 74 |
| Constant clone factory | 1580 | 795 | 48 |
| No-crossjump control | 1608 | 765 | 89 |

The original has 1635 non-padding bytes, 444 non-padding instructions,
and 1654 total bytes. The diagnostic candidates are not runtime-validated
and their manifests deliberately retain the original extent. The read-only
mapping checks relocated instruction encodings and control-transfer
destinations; it is not proof of semantic equivalence.

The scoped condition-name variant is preserved in
`probes/AssembleStmtScopedConditionNov30.cpp` and its diagnostic manifest.
Binding the assembled for-condition's name within a narrower scope gives
434 non-padding instructions (previous 432). GCC 3.3 materializes a
separate string subobject slot; the original instead uses the returned
Register's name directly. The higher score does not establish that the
original used this source spelling.

The clone factory takes the tested constant expression and constructs a
new node through its two genuine reference-bound pointer fields. It keeps
exception support enabled and eliminates the extra `_Unwind_Resume` call
naturally. It reproduces all 64 original call sites by callee count,
including four AddL, five MLGameString copy constructors, five GenTmp,
ten recursive statement calls, and three general expression Assemble
calls. The previous direct temporary and scoped condition variants
produce one extra unwind call. The clone variant has 431 non-padding
instructions. This is the preferred structural seed, not a strict match.

The 1608-byte no-crossjumping control is closer in extent but duplicates
AddL (six instead of four) and is less faithful structurally. A 1628-byte
inline-helper trial obtains the 0xac stack frame but introduces an extra
string copy constructor and retains the unwind call. Neither is promoted.

## Remaining work

The target still has a 0x9c frame rather than the original 0xac. The
constant clone factory keeps the expression pointer live but evaluates
allocation before GenTmp. The original creates the target register
first and allocates the clone afterward. Named-target variants recover
that order without the extra unwind call, but their instruction layout
regresses so far. The original constant arm uses the -0x38 GenTmp slot,
-0x28 target and -0x48 result. Work on genuine receiver/result ownership
and temporary reuse around that order, then restore the common epilogue
and original alignment. Do not insert manual stack objects or padding.

Other tested families include actual enum tags, inline condition helpers,
reference accessors, real format evaluation order, source return scopes,
const return types, interned-string destructor/purity contracts, genuine
neighboring assembler compilation-unit context, and historical compiler
controls. None has improved the protected strict checkpoint. No exact
recipe, matcher, or accepted byte coverage was changed. No forced
registers, inline assembly, artificial padding, or binary patching.

## Experiment ledger

2128 recorded generated source/flag trials across 21 families,
including rejected extents, compilation failures and repeated emitted
code; 79 strict comparisons completed. The local generators, seeds and
result ledgers are in `tmp/vuc-agent79/` and `tmp/vuc-agent79/results/`.

| Family | Trials | Strict comparisons |
| --- | ---: | ---: |
| clone-context | 25 | 0 |
| clone-order | 96 | 0 |
| clone-receiver | 110 | 0 |
| clone-strict | 98 | 0 |
| clone-wrapper | 95 | 0 |
| condition-helpers | 109 | 0 |
| constant-owner | 134 | 0 |
| destructor-contract | 72 | 0 |
| dispatch-exits | 122 | 0 |
| dispatch-frequency | 137 | 30 |
| dispatch-owner | 74 | 0 |
| format-owners | 86 | 0 |
| name-reference | 105 | 0 |
| register-contract | 71 | 0 |
| return-contract | 123 | 0 |
| scoped-controls | 107 | 0 |
| scoped-results | 100 | 0 |
| slot-owners | 110 | 0 |
| strict-ownership | 115 | 49 |
| tag-contract | 140 | 0 |
| value-contract | 99 | 0 |
| **Total** | **2128** | **79** |

## Validation

Both configured partial regression suites reproduce 14/14 experiments
(10986/36359 original-offset bytes), with no unverified candidates and
no regressions. All 252 unit tests pass. Both diagnostic sources were
independently rebuilt and audited at their permanent repository paths.
The complete exact and archived suites were not rerun because their
recipes were unchanged. Exact inventory remains 287/298 bodies.
