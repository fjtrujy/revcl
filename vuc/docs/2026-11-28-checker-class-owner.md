# Recover expression-checker operator-class helper and stack-top access

New provisional C++ owner: `probes/CheckASTExprOperatorClassOwnerNov28.cpp`.
Compared with the previously tracked candidate, the stack top is obtained
through an inline accessor that decrements a local index, and the automatic
operator classification array belongs to an inline class lookup helper.

The first change improves the complete instruction-byte region score
from 465 to 469. The second restores the original relative layout of the
112-byte operator data region: names first, classes second. All 12 name
pointer relocations and both arrays remain exact; these 112 bytes were
already authenticated individually and are not additional byte credit.
The original binary has its names array at 0x08075eb4 and class array at
0x08075eec. The new candidate emits them at .rodata offsets 0 and 56.
The previous candidate emitted the opposite order.

All three historical compiler drivers produce identical verification records
with `-O2 -frename-registers`:

- Archived Debian GCC 3.3.3 with GAS 2.14.90.0.7.
- December 2003 configured GCC snapshot with GAS 2.15.
- January 2004 configured GCC snapshot with GAS 2.15.

Reproduction:

```sh
python3 vuc/scripts/verify_checker_tables.py --variant class-owner \
  --compiler "$HOME/revcl-toolchain/period/g++-period"
python3 vuc/scripts/verify_checker_instruction_regions.py --variant class-owner \
  --compiler "$HOME/revcl-toolchain/period/g++-period"
```

The existing diagnostic baseline still reproduces its identical record.
The new layout is explicitly selected; both cross-layout negative controls
and three corruptions of the class/pointer/null data are rejected. The ordinary
function matcher and inventory are unchanged. The new records are
`config/checker_class_owner_operator_data.json` and
`config/checker_class_owner_instruction_regions.json`.

The frame remains 0x458 instead of 0x448. Moving the classification
array into an inline helper changes its local destination from ebp-0xb8
to ebp-0x118, closer in ownership to the original ebp-0x108. The original
logical branch constructs two Type values in the same ebp-0xc8 region
and retains normalization tests; the model still places the corresponding
temporaries at different offsets and eliminates the tests. This is a more
specific source-lifetime lead, not an accepted reconstruction.

## Other trials

375 recorded trial rows (including duplicate emissions, unsuccessful
compilations and interrupted grids) cover integer immediate construction,
operand capture and shared comparison/product tails; statement guard,
stack-copy and additional case ordering; Float4 Type constructor overloads;
and expression checker Type/local-array ownership. None satisfied the
complete function-size and relocation/dispatch requirements. The integer
and Float4 candidates still lack a protected equal-extent match. The
statement checker retains its prior 6119-byte extent and 6121-byte
exact-table alternatives, neither satisfying both gates. Trial scripts
and results are retained under `tmp/vuc-agent47/`.

All 244 regression tests passed. No protected partial or exact function
was promoted. The inventory remains 283 exact, nine partial, six unresolved.
