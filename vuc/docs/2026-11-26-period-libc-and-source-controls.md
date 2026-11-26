# Period libc and additional exact-closure controls

## Historical header and driver control

The February 9, 2004 Knoppix image used for the January Debian compiler
recovery also contains libc6-dev 2.3.2.ds1-11. Its installed MD5 manifest
(`var/lib/dpkg/info/libc6-dev.md5sums`) has SHA-256
`dfeb87b7acda1dfb792266e18105bbb876afa315a3cf880ae772f61968670d56`.
All 368 listed files under `usr/include/` were extracted and individually
checksum-verified against that manifest. The tracked extraction command
now supports both sets of headers:

```sh
python3 vuc/scripts/recover_debian_0pre3.py --out tmp/debian-0pre3 --headers --libc-headers
```

This is archive checksum provenance, not signed package authentication.
The archived frontend and C++ headers were retained, with the recovered C
headers placed before the compatibility system includes. GAS 2.15 remains
unchanged. This is not a complete historical sysroot: the upstream GCC
intrinsic headers and modern fallback include paths remain available.
The original archived g++ driver and specs were also tested independently
with this header set on Translate(ASTDecl*).

The 26 configured partial experiments with the period C headers all
reproduce their previous scores: 23336/54937 original-offset bytes, zero
unverified results and zero regression failures. The individual legacy
script_error probe remains 155/161. Translate(ASTDecl*) remains 1164/1170,
including under the original driver and specs, with exactly the same six
mismatching offsets. This provides no new byte credit.

## Source and optimization experiments

610 recorded attempts, including rejected sizes, compilations or relocation
contracts. Three grids were stopped before completion; these are attempted
counts, not claimed exhaustive searches. No protected floor improved.

| Experiment | Recorded attempts | Best matching bytes |
|---|---:|---:|
| Hash copy bucket accessor | 80 | 71/166 (floor 80) |
| Hash copy list helper | 64 | 66/166 |
| Hash copy explicitly inline list helper | 64 | 66/166 |
| Type stream input inherited owner | 72 | 264/369 |
| Declaration translation guard ownership | 45 | 1164/1170 |
| ListFile vector ownership | 60 | 1114/1206 |
| Module append value contract | 42 | 649/673 |
| Fold accessor ownership (incomplete) | 44 | 191/410 |
| Actual archived FlexLexer diagnostic owner (incomplete) | 18 | 155/161 |
| Documented historical optimizer controls (incomplete) | 121 | No improvement across six functions |

The optimizer-control scores remain 1164/1170 for declaration translation,
155/161 for script_error, 516/525 for type vector insertion, 733/746 for
scope vector insertion, 649/673 for module translation and 264/369 for
Type stream input. The FlexLexer.h extracted from the period image has
SHA-256 `451e8b4ffb0ce2ec71d034c59d3fa0903917ab1c26b8cd9984922c3e9720c69b`;
this header was not independently verified against a flex package manifest.

Scratch harnesses use the suffix nov26s and their results are retained in
the oracle guest. Revisit only with new source-level evidence. The exact
and partial manifests and all acceptance rules are unchanged. Further
work should prioritize distinct source reconstruction hypotheses rather
than repeating identical compiler/header or ownership grids.

227 VUC unit tests pass, including two new offline header extraction
checks. Whole-binary identity remains unverified.
