# ParseFile: exact archival compiler body in original unit context

`ParseFile()` (0x0806fb30) is now 2059/2059 bytes, with 145
verified relocations and 422 shared literal bytes. The earlier 1947/2059
compatibility checkpoint remains intact. The genuine archived Debian
GCC 3.3.3-0pre3 compiler, `-O2 -frename-registers -finline-functions`,
reproduces the body in the original application-function order, with the
provisional ExportSymbols body following ParseFile. The standalone
recovered owner with automatic inlining reached only 2007/2059; the full
unit resolves the remaining cleanup register/scheduling differences.

The new source `src/VucCompilerRecoveredUnit.cpp` also restores the
ordinary ErrorReset static initializer and the bool return declaration
for AsmOutput_Emit. These preserve the exact ParseFile result and original
relative offsets. The following coexist in a single object:

| Original address | Function | Exact bytes |
| --- | --- | ---: |
| 0806f9f0 | static initialization | 88 |
| 0806fa50 | script_lex | 39 |
| 0806fa80 | script_error | 161 |
| 0806fb30 | ParseFile | 2059 |
| 08071530 | main | 63 |
| 08071570 | __tcf_0 | 16 |
| 08071580 | _GLOBAL__I_currFileName | 31 |
| | Total | 2457 |

The seven bodies and their original relative offsets are checked by
`config/units/vuc_compiler_archived.json`. ExportSymbols still emits a
4577-byte body instead of the original 4583 bytes; it is not exact or
newly scored. The integer hash-table clear helper is still external in
this candidate. This is not a full text-unit or ELF match; shared type
ownership and data/unwind/link metadata remain unresolved.

## Reproduction

Run in the oracle from the repository root with the archived compiler
wrapper documented in `2026-11-27-period-link-toolchain.md`:

```sh
python3 vuc/scripts/match_candidates.py \
  --compiler /tmp/vuc-period-link-smoke/g++-period \
  --manifest vuc/config/archived_exact_candidates.json \
  --out /tmp/parsefile-archived-exact
python3 vuc/scripts/match_unit.py \
  --compiler /tmp/vuc-period-link-smoke/g++-period \
  --unit vuc/config/units/vuc_compiler_archived.json \
  --out /tmp/parsefile-archived-unit
```

Repeat with `/tmp/vuc-debian-0pre3/g++-original-headers` for GAS 2.15.
The older rebuilt-compiler and partial manifests are preserved, and
optional CMake archival tests now check both recovered units. The new
source remains match-only. No inline assembly, machine-byte patches,
or relaxed original per-function comparison is used.

## Further work

Automatic-inlining controls were also applied to the tracked Binder
and remaining partial owners. Binder's original shared literal manifest
is invalid under the changed emission order, so its new builds cannot
be credited before authenticating the changed literal ownership and
jump tables. Continue with ExportSymbols, genuine shared header and
template ownership, and archived compiler unit verification. The ledger
now contains 265 source-exact plus six runtime-exact symbols, with
21 partials and six unresolved.
