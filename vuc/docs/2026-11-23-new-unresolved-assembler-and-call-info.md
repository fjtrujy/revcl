# VUC 2004.1 — first reconstruction of two previously unresolved functions

Date: 2026-11-23. Branch: `vuc`.

The original Linux i386 VUC 2004.1 executable remains the sole byte-level
reference. Both functions were **UNRESOLVED** in the canonical
`vuc/config/function_status.tsv` and had no accepted candidate source
before this investigation. They remain unresolved in that inventory: a
candidate that matches some bytes is not a byte-exact implementation.

The historical compiler tests use recovered GCC 3.3.3 snapshots dated
2004-01-25 and 2003-12-06 with GNU as 2.15, on the pre-existing
`revcl-oracle` Linux guest. Neither compiler snapshot is independently
authenticated as the exact Debian compiler originally used by Sony.
The original ZIP/ELF is read from the locally preserved archive and
never rewritten or included in Git.

## 1. Assemble(IR::Fragment_Data*, InstructionList&) — 0x08054550

Original size: **457 instruction bytes**. The original machine code shows
three fragment cases keyed on a kind field at +4:

- Include: emit `.include "%s.i"` for the name field at +8.
- Assignment: emit `%s .assign %s` using the two adjacent string fields.
- Macro: if its statement body exists, build a `MLTempString` macro line,
  append each name in a growable `ASTNodeList<MLGameString>`, emit it,
  recurse into `Assemble(IR::Stmt_Data*, InstructionList&)`, append the
  closing label and `.endm`.

The source in `vuc/probes/AssembleFragmentReconstructionNov23.cpp`
models those operations as ordinary C++03. The strict checker
`evaluate_assemble_fragment_20261123.py` maps all original call and
literal relocations to independently authenticated original ELF addresses,
then rejects wrong-sized code or any unknown/changed literal bytes.

The best source-control-flow trial is the genuine `if-120` (or
`else-120`) dispatch from
`evaluate_assemble_fragment_dispatch_20261123.py`:

| Original body | Candidate size | Matching instruction bytes | Original relocations | Authenticated literals |
| ---: | ---: | ---: | ---: | ---: |
| 457 | **457** | **64/457** | **25** | **51 bytes** |

Both recovered GCC snapshots independently yield that result under
`-O2`. Original referenced string literals include
`.include "%s.i"`, `%s .assign %s`, `.macro `, `%s%s`,
a single space and `.endm`, with addresses recovered from original
`.rodata`. The standalone three-case switch reaches 45/457 under
`-O2 -frename-registers`, with the same relocation/literal guarantees.

Additional bounded experiments:

- All six real case orders under switch, independent ifs and else-if
  conditions were tested. The 64-byte result above is the best accepted
  original-length score.
- Real field-reference lifetimes for the macro name, argument list,
  statement and ending label were tested in 32 combinations across two
  dispatch families. They either retained low scores or changed length.
- `-fno-reorder-blocks`, `-fno-guess-branch-probability`,
  `-fno-crossjumping`, and a combined control did not yield an improved
  original-sized candidate.
- Joining the already byte-exact `AssembleModule` as an authentic
  predecessor/successor did not improve the fragment body. Under
  `-O2 -frename-registers`, that accepted sibling remains **89/89**.

The first instruction mismatch is at **+5**: historical GCC currently
reserves a 0x38-byte frame versus the original's 0x48. The original also
spills pointers to the macro parameter list, statement and label into
distinct locals before its inner loop. Recovering real local ownership and
source-level dependencies, rather than adding stack padding, is the
next discriminator.

## 2. TranslateCallInfo(ASTFunCall*) — 0x0806ab10

Original size: **644 instruction bytes**. This function was also
previously unresolved. Its original disassembly shows an AST call's
signature and argument list producing two dynamically expanded arrays:
one byte array for parameter format information and one 32-bit array
for per-parameter flags. They grow from 16 to doubled capacity,
use `operator new[]` and `memcpy`, then deep-copy their values to
the returned `IR::FunCallInfo` object. The original body contains
**six** mapped external relocations, all for those two runtime calls.

The investigation reconstructs the original field offsets and two
growable-array operations using `Type`, `ASTFunCall`,
`FunctionSignature`, and `IR::FunCallInfo` C++03 layouts.
It includes a first template-based source and a more faithful direct
growth/copy implementation:

- `TranslateCallInfoReconstructionNov23.cpp`
- `TranslateCallInfoDirectNov23.cpp`
- `TranslateCallInfoNestedNov23.cpp` (best independently reproducible
  original-sized candidate)

The improved source uses ordinary per-field local initialization
instead of aggregate zeroing and nested tests for the original
two-bit mask predicate. Under historical GCC 3.3.3, both compiler
snapshots produce:

| Original body | Candidate size | Matching instruction bytes | Verified relocations |
| ---: | ---: | ---: | ---: |
| 644 | **644** | **76/644** | **6** |

The matched body is compiled with
`-O2 -frename-registers -falign-jumps=4` and compared by
`evaluate_translate_call_info_20261123.py`. No literal data is
present or claimed.

The result is **not byte-exact** and the score is modest: authentic
return-object construction, local-array stack ownership, and register
lifetimes are still incomplete. Other bounded tests recorded genuine
array constructor/inlining, explicit versus aggregate initialization,
120 historical jump/label/loop alignment variants, and several
normal C++03 Type-mask predicate trees. No additional original-sized
candidate improved the 76-byte score.

A real `TranslateFrag(MLGameString const&)` neighbor was also tested
before and after the best candidate. The target remains **76/644**;
the sibling is **87/87** only with a different alignment configuration
that makes the target **641**, not 644, bytes. Thus no combined
single-translation-unit owner with both originals exact is yet proven.

## Admission policy and repeatability

Neither new function is in the accepted exact manifest, the selected
experimental manifest, or the generated function-status inventory. The
verified numeric score is recorded **only in this experimental report**.
It is not a whole-binary byte-match percentage. The complete VUC ELF
remains unlinked and its overall byte identity remains unavailable.

Reproduce the strongest individually authenticated candidate checks:

```sh
limactl shell revcl-oracle -- python3 \
  /Users/fjtrujy/Projects/revcl/vuc/probes/evaluate_assemble_fragment_dispatch_20261123.py
limactl shell revcl-oracle -- python3 \
  /Users/fjtrujy/Projects/revcl/vuc/probes/evaluate_translate_call_info_20261123.py \
  /Users/fjtrujy/Projects/revcl/vuc/probes/TranslateCallInfoNestedNov23.cpp \
  /tmp/vuc-translate-call-info-canonical-20261123
```

The strict historical exact acceptance gate is run separately and must
continue to report **211/211** accepted exact functions and
**17,081/17,081** matching original instruction bytes. No accepted
source or vendor binary was edited in this batch.

The generated C++/object files, compiler-output ledgers and diagnostic
manifests are under `/tmp/vuc-assemble-fragment-*-20261123/` and
`/tmp/vuc-translate-call-info-*-20261123/` in the guest.
They are not committed or claimed as original binaries.
