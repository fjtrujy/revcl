# AsmOutput: archival compiler exact function and contiguous text unit

The archived Debian GCC 3.3.3-0pre3 frontend (20040125), with
`-O2 -frename-registers -finline-functions`, emits the entire original
AsmOutput code extent from `src/AsmOutputRecoveredUnit.cpp`. A normal
out-of-line `AlignConstant` definition replaces the explicit inline
variant; automatic inlining retains both the standalone function and its
inlined use. Defining `constantsTabStop` in its actual unit also restores
the correct global initialization wrapper. No assembler insertion,
binary patching, or relaxed per-function comparison is involved.

| Original address | Function | Exact bytes |
| --- | --- | ---: |
| 08049af0 | static initialization | 66 |
| 08049b40 | AsmOutput_WritePrologue | 30 |
| 08049b60 | AsmOutput_WriteEpilogue | 30 |
| 08049b80 | AlignString | 145 |
| 08049c20 | AlignConstant | 69 |
| 08049c70 | AsmOutput_PrintInstruction | 382 |
| 08049df0 | AsmOutput_TabConstants | 127 |
| 08049e70 | AsmOutput_Emit | 2168 |
| 0804a6f0 | __tcf_0 | 16 |
| 0804a700 | _GLOBAL__I_constantsTabStop | 31 |
| | Function bodies | 3064 |
| | Inter-function padding | 55 |
| | Contiguous text extent | 3119 |

The new exact printer improves the authenticated 347/382 checkpoint to
382/382, with 26 relocations and 412 verified shared literal bytes. All
10 bodies match in the same object, at their original relative offsets,
and all 55 inter-function bytes match. Both original archived compiler
wrappers, with period GAS 2.14.90.0.7 and GAS 2.15 respectively, passed.
The independently rebuilt Jan25/Dec06 frontends produced only 338/382
with the new source; the archived frontend is therefore a separate exact
suite. The existing compatibility partial checkpoint remains intact.

## Reproduction

Use the verified archived frontend and historical headers described in
`2026-11-27-period-link-toolchain.md` and the archival recovery scripts.
In the current oracle the compiler wrappers are
`/tmp/vuc-period-link-smoke/g++-period` and
`/tmp/vuc-debian-0pre3/g++-original-headers`. From the repository root:

```sh
python3 vuc/scripts/match_candidates.py \
  --compiler /tmp/vuc-period-link-smoke/g++-period \
  --manifest vuc/config/archived_exact_candidates.json \
  --out /tmp/asmoutput-archived-exact
python3 vuc/scripts/match_unit.py \
  --compiler /tmp/vuc-period-link-smoke/g++-period \
  --unit vuc/config/units/AsmOutput.json \
  --out /tmp/asmoutput-unit
```

The latter checks function relocations and literals with the existing
matcher, requires every body exact, checks the complete `.text` function
inventory and relative offsets, then checks the intervening bytes.
This does not establish unwind, data, BSS, section metadata, final linker
layout or whole-executable identity. The recovered source remains
match-only until the cross-unit declarations and ABI are reconciled.

## Search and next targets

The iteration recorded 731 trial entries across lifetime/contract changes,
hash publication, optimization/CPU/scheduling variations, and automatic
inlining (including negative results and failed builds). The declaration
translation and scope vector remain at 1164/1170 and 733/746 respectively.
The useful new direction is real out-of-line definitions plus automatic
inlining in full source units, not more artificial inline helpers. The
ASTNode unit also reproduced its five function bodies in original order
with `-finline-functions`, a promising independent layout observation.
The next step is to apply the authentic compiler and emission policy to
Binder, translator, and compiler units, while retaining the existing
compatibility gates and separately tracking metadata.

The function ledger now counts 264 source-exact and six runtime-exact
symbols, 22 partial and six unresolved. No linked VUC SHA match yet.
