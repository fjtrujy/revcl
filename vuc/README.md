# VUC 2004.1 byte-matching reconstruction

This directory isolates the historical VUC reconstruction from VCL's source
and compiler ABI, while both projects share the top-level CMake build.

## Historical whole-executable build strategy

Follow the [VCL-style whole-ELF reconstruction plan](docs/2026-11-27-vcl-style-whole-elf-reconstruction.md): independently track functions, compiler-generated unwind and initialization structures, data, runtime and linker metadata. VUC must retain its original unstripped ELF layout. `python3 vuc/scripts/elf_components.py --summary` reports disjoint reference byte categories, not a reconstruction score.

The [period linker/runtime recovery](docs/2026-11-27-period-link-toolchain.md) pins 17 historical link inputs, verifies all 398 runtime instruction bytes and 81 versioned dynamic symbols, and reproduces the six CRT DWARF section extents in an independent unstripped link fixture. No full VUC executable is linked yet.

## Current reconstruction status

The authoritative [per-function byte-match inventory](docs/FUNCTION_BYTE_MATCH_STATUS.md)
and [machine-readable function ledger](config/function_status.tsv) include
all **298** original named text symbols:

| State | Functions | Verified instruction bytes |
| --- | ---: | ---: |
| Exact (legacy GCC configuration) | 214 | 19,311 |
| Exact (GAS-configured GCC) | 61 | 64,745 |
| Exact (archived Debian GCC 0pre3) | 10 | 10,453 |
| **Source-reconstructed exact** | **285 (95.64%)** | **94,509** |
| Independently verified runtime | 6 | 234 |
| **Total exact bodies** | **291 (97.65%)** | **94,743** |
| Authenticated partial | 2 | 4,055 / 13,164 |
| Experimental instruction regions | 5 | 8,875 / 55,568 |
| Unresolved | 0 | — |

The latest exact closure is [`AssembleAssign`](docs/2026-12-01-assemble-assign-exact.md), 5110/5110 on all three historical compiler variants, including its original local linkage, 34-byte LSDA, frame and audited call slots. The preceding exact closure is [`ExportSymbols`](docs/2026-11-30-export-symbols-exact.md), 4583/4583 on all three historical compiler variants, including its 109-byte LSDA and 28-byte Type table. The preceding exact closure is [`CheckActualParamList`](docs/2026-11-30-check-actual-param-list-exact.md), 2510/2510 on all three historical compiler variants. The preceding closure is [the statement assembler](docs/2026-11-30-assemble-stmt-exact.md), 1654/1654 on all three historical compiler variants. The preceding closure is [`AssembleExprReg`](docs/2026-11-30-assemble-expr-reg-exact.md), 1315/1315 on both GAS-configured snapshots and the archived compiler, including all nine alignment bytes. The preceding closure is [`Canonize_FoldExpr`](docs/2026-11-30-canonize-fold-exact.md), 410/410 with both GAS-configured snapshots and the archived compiler, including its five LSDA records. The preceding closure is [the inline assembly binder](docs/2026-11-30-inline-binder-exact.md), 450/450 bytes with both GAS-configured snapshots and the archived compiler. An earlier exact closure is [the statement checker](docs/2026-11-30-statement-checker-exact.md), 6119/6119 bytes on both GAS-configured snapshots. An earlier exact closure is the [lvalue translator](docs/2026-11-27-lvalue-translator-exact.md), 1351/1351 bytes on both GAS-configured snapshots. `CheckActualParamList` previously reproduced 896/2510 ([Type ownership checkpoints](docs/2026-11-29-type-ownership-checkpoints.md)). An earlier exact closure is the [lvalue binder](docs/2026-11-27-lvalue-binder-exact.md), 911/911 bytes on both GAS-configured snapshots. The previous exact closure is the [expression reducer](docs/2026-11-27-expression-reducer-exact.md), 955/955 bytes on both GAS-configured snapshots. The prior exact closure is [argument parsing](docs/2026-11-27-parsearguments-exact.md): the archived Debian frontend reproduces all 911 bytes of the original ParseArguments.cpp text unit and all 768 initialized buffer bytes. The rebuilt snapshots produce a different function extent. The archived suite requires period libc headers for the original inline `atoi` implementation in the Type reader. The statement assembler previously had a 165/1654 checkpoint and a 1580-byte direct-temporary diagnostic; see [statement assembler ownership](docs/2026-11-30-assemble-stmt-direct-temporary.md). The [constant clone follow-up](docs/2026-11-30-assemble-stmt-constant-clone.md) preserves a separate diagnostic with 795 mapped non-padding bytes and the original call-site counts; strict coverage is unchanged. The [shared-slot follow-up](docs/2026-11-30-assemble-stmt-shared-slots.md) reproduces the original frame and alignment, with 1160 mapped non-padding bytes in a 1657-byte diagnostic. The [fragment-context follow-up](docs/2026-11-30-assemble-stmt-fragment-context.md) restores the original extent and verifies 1448/1654 bytes on both snapshots. The [condition return-owner follow-up](docs/2026-11-30-assemble-stmt-condition-owners.md) restores both conditional arms' original destination/result slots in a 1655-byte diagnostic, with 1566 mapped non-padding bytes and no rejected mapped transfers on all three historical compilers. The [Do-slot extent follow-up](docs/2026-11-30-assemble-stmt-do-slot-extent.md) preserves an original-length alternative with the correct Do destination/result slots and the same 1448-byte strict score. These older statement diagnostics are retained as research history after exact closure. Earlier independent partial checkpoints remain protected.

The [independent scalar and displaced Float4 diagnostics](docs/2026-12-06-assemble-general-independent-scalar.md) preserve the original frame, ordered calls and scalar spill lifetimes with a 7974-byte structural-only candidate; the accepted byte count is unchanged.

The [MIPS component-helper, function-call field ownership and channel-mask follow-up](docs/2026-12-02-ir2asm-memory-contracts.md) raises the protected general assembler to 3852/7990 with the original frame, exception table and exact neighbors intact. The [IR2Asm coexistence checkpoint](docs/2026-12-02-ir2asm-coexistence.md) raises the general assembler to 3841/7990 and reproduces seven other exact functions together with their original local linkage in one object.

The [checked register checkpoint](docs/2026-12-01-assemble-general-exact-exception.md#checked-register-receiver-ownership) increases the protected count to 3811/7990 with the ordinary flags, retaining the exact exception and typed negation regions. The [scalar first-bit checkpoint](docs/2026-12-01-assemble-general-exact-exception.md#scalar-first-bit-ownership) increases the protected count to 3715/7990 using the common flags, without changing either exact negation region or the original LSDA. The [common-flag checkpoint](docs/2026-12-01-assemble-general-exact-exception.md#common-compiler-flags) reproduces the same 3704/7990 relocated bytes and exact exception table using the ordinary `-O2 -frename-registers` recipe, without a loop-alignment override. The [exact return checkpoint](docs/2026-12-01-assemble-general-exact-exception.md#exact-return-checkpoint) raises the protected strict count to 3704/7990, retaining the complete original exception table, both typed negation regions and all 252 ordered direct calls. The [exact exception-table follow-up](docs/2026-12-01-assemble-general-exact-exception.md) raises the protected strict count to 2955/7990, restoring the complete 21-byte exception table, exact recursive continuation position and both original-position integer and Float4 negation regions. The selected compilation flag hypothesis is not yet independently established for the entire IR2Asm unit. The [near-placed recursive return follow-up](docs/2026-12-01-assemble-general-recursive-placement.md) raises the protected strict count to 2022/7990, restoring the original function extent, placed Float4 region and logical-not shared-copy edge, with the recursive setup one byte late and protected constructor one byte early. The [register-owned channel formatter](docs/2026-12-01-assemble-general-mask-lifetimes.md#register-owned-channel-formatter) raises the protected strict count to 2004/7990, restoring the late scalar mask read and 54 of 57 floating-point call offsets. The [placed typed negation checkpoint](docs/2026-12-01-assemble-general-mask-lifetimes.md#original-length-checkpoint) raises the protected strict count to 1970/7990, including the complete 767-byte Float4 region at its original offset, while preserving all 252 calls and both exact shared setup sequences. The [typed negation mask-lifetime follow-up](docs/2026-12-01-assemble-general-mask-lifetimes.md) verifies the complete displaced 227-byte integer and 767-byte Float4 instruction regions, with all four original emission predecessors and both shared setups intact. The [shared floating-point emission follow-up](docs/2026-12-01-assemble-general-float-continuation.md) recovers the exact 23-byte shared Float4/scalar outgoing argument setup, retaining the exact recursive continuation, original spill ownership and all 252 ordered calls in a 7996-byte diagnostic, and a 7992-byte compilation-unit follow-up places both exact shared setups at their original offsets; a complementary 7990-byte unit variation restores the original extent and cleanup pad. The [shared recursive continuation follow-up](docs/2026-12-01-assemble-general-recursive-continuation.md) independently recovers the exact 17-byte shared outgoing argument setup, the 43-byte negation tail extent, original spill ownership, all 252 ordered direct calls and original 7990-byte extent, with the protected constructor three bytes late. The [integer-negation spill follow-up](docs/2026-12-01-assemble-general-negation-spill.md) raises the protected checkpoint to 1918/7990 and separately recovers the first integer type in EBX, the Sub and second integer slots, and the complete original post-copy interval with all 252 ordered direct calls, the original extent, frame and cleanup-pad location. The [independent call-sequence follow-up](docs/2026-12-01-assemble-general-independent-calls.md) raises the protected checkpoint to 1883/7990 and separately restores all 252 ordered direct calls, the original extent, frame and cleanup-pad location. The [independent memory ownership follow-up](docs/2026-12-01-assemble-general-independent-memory.md) raises the protected checkpoint to 1873/7990 bytes and separately reproduces all 252 ordered direct calls with distinct memory-result conversions in a 7982-byte diagnostic. The [captured ownership follow-up](docs/2026-12-01-assemble-general-captured-ownership.md) raises the protected general expression assembler checkpoint to 1008/7990, retains the original frame and cleanup-pad location, and reduces the ordered call mismatch to one excess copy. The earlier [general expression assembler follow-up](docs/2026-12-01-assemble-general-operand-followup.md) raises its original-length checkpoint from 660 to 720 bytes with the original 588-byte frame and retains a separate memory-ownership diagnostic without strict credit.

The [expression checker operator data checkpoint](docs/2026-11-28-checker-operator-data.md) independently verifies 112/112 compiler-emitted data bytes with 12 authenticated pointer relocations. The function now has a size-independent experimental instruction-region checkpoint; the separate data bytes are not counted in the instruction inventory.

The [assignment operand lifetime follow-up](docs/2026-11-30-assemble-assign-field-lifetimes.md) raises `AssembleAssign` to 921/5110 strict bytes, restores the original stack frame and shared exception pad, and preserves a separate genuine compilation-unit diagnostic.

The [assignment return-slot follow-up](docs/2026-11-30-assemble-assign-return-slots.md) raises the protected floor to 1171/5110, reproduces all 35 audited call-slot arguments and 28/34 LSDA bytes, and retains an original-frame 1113-byte alternative.

The [assignment vector lifetime follow-up](docs/2026-11-30-assemble-assign-vector-lifetime.md) merges the original frame and improved strict floor (1202/5110), retaining 35/35 audited slots and reducing vector protected-call displacement to 15 bytes.

The [assignment scalar/vector ownership follow-up](docs/2026-11-30-assemble-assign-unit-lifetime.md) raises the protected floor to 1226/5110 in genuine neighboring-unit context and preserves a 5107-byte diagnostic with a six-byte vector call displacement.

The [assignment exact exception-frame follow-up](docs/2026-12-01-assemble-assign-exact-exception-frame.md) raises the protected strict floor to 2377/5110, reproduces the original 0x198 frame and all 34 LSDA bytes, and retains the exact scalar instruction interval and all 35 audited slots. The earlier original-frame 1226-byte unit recipe remains intact.

The [assignment memory operand follow-up](docs/2026-12-01-assemble-assign-memory-unit.md) raises the protected strict floor to 2442/5110 in genuine neighboring-unit context, with the original 0x198 frame, 34/34 exception bytes, 35/35 audited slots, and the complete 566-byte exact scalar/first-range union preserved. The 2377-byte baseline and a simpler 2418-byte standalone diagnostic remain intact.

The [operand-pattern follow-up](docs/2026-12-01-assemble-assign-operand-pattern.md) raises the protected floor to 2458/5110 and enforces the frame, LSDA, audited call slots and 566-byte exact interval in the partial verifier. A separate 2722-byte scheduling diagnostic remains unselected because six protected displacement bytes differ.


The six runtime symbols have original ELF st_size zero but verified nonzero
code extents. The status TSV preserves raw metadata in its elf_size column;
functions.tsv remains the unchanged raw ELF inventory. See
[runtime recovery](docs/2026-11-26-runtime-recovery.md). These are named
function statistics, not whole-executable byte matching. VUC still has
**no complete linked ELF** and must not be merged into `main` before the
historical executable is independently reproduced byte-for-byte.

All eight non-exact functions are experimental. The three authenticated
partials retain their original-size, relocation, literal and jump-table
gates. The five [region experiments](docs/2026-11-29-size-independent-experiments.md)
allow a different candidate extent and count only complete instructions at
the original offsets, excluding instructions with unresolved dispatch
references. They do not contribute to strict partial or exact totals.
The original extent and final ELF SHA requirements are unchanged.

The older compiler recipes remain in `config/exact_candidates.json`
and `config/partial_byte_checkpoints.json`. The independently recovered
GCC snapshots with correct GAS 2.15 feature detection use
`config/gas_configured_exact_candidates.json` and
`config/gas_configured_partial_checkpoints.json`. The authentic Debian
frontend uses `config/archived_exact_candidates.json`. Project-wide reports
combine these suites by original symbol identity, exclude promoted
partials, and select the strongest protected partial checkpoint.

Experimental original compilation-unit coexistence gates are described in
[the November 27 unit reconstruction notes](docs/2026-11-27-compilation-unit-coexistence.md).
They verify multiple functions in a single object without claiming complete
object or whole-executable identity. The AsmOutput gate additionally verifies
all relative text offsets and inter-function padding.

Latest recoveries and negative controls are documented in the
[stream-open lvalue binder context](docs/2026-11-26-tryopen-lvalue-owner.md),
[assembly-output emission exact and lvalue binder improvement](docs/2026-11-26-asmoutput-emit-exact.md),
[exact statement binder and declaration binder improvement](docs/2026-11-26-statement-binder-exact.md),
[expression register partial](docs/2026-11-26-assemble-expr-reg-partial.md),
[general expression assembler partial](docs/2026-11-26-assemble-general-partial.md),
[lvalue checker partial](docs/2026-11-26-check-ast-lval-partial.md),
[statement binder and Bison grammar recovery](docs/2026-11-26-bind-stmt-and-parser-grammar.md),
[Flex scanner lexeme ownership frontier](docs/2026-11-26-yylex-lexeme-ownership.md),
[AST declaration register-renaming frontier](docs/2026-11-25-translate-ast-decl-register-frontier.md),
[AST declaration translation near-exact](docs/2026-11-25-translate-ast-decl-near-exact.md),
[AST declaration checker exact](docs/2026-11-25-check-ast-decl-exact.md),
[AST declaration translation partial](docs/2026-11-25-translate-ast-decl.md),
[Declaration fragment translation partial](docs/2026-11-25-translate-frag-decl.md),
[AST expression translation partial](docs/2026-11-25-translate-ast-expr.md),
[Actual parameter checker partial](docs/2026-11-25-check-actual-param-list.md),
[Full Flex scanner partial](docs/2026-11-25-yylex-recovered-actions.md),
[Type vector final register controls](docs/2026-11-25-type-vector-final-register-controls.md),
[Type vector Binder context](docs/2026-11-25-type-vector-binder-context.md),
[Type stream and scanner controls](docs/2026-11-25-type-stream-scanner-controls.md),
[Value constant parser exact](docs/2026-11-25-value-constval-exact.md),
[ListFile writer exact](docs/2026-11-25-listfile-writer-exact.md),
[stream cleanup negative controls](docs/2026-11-25-near-exact-stream-cleanup-controls.md),
[fold-expression nested dispatch](docs/2026-11-25-fold-nested-dispatch.md),
[broadcast move exact](docs/2026-11-25-broadcast-move-exact.md),
[broadcast move near-exact](docs/2026-11-25-broadcast-move-closure.md),
[constant reduction specializations exact](docs/2026-11-25-canonize-try-reduce-exact.md),
[type translation exact](docs/2026-11-25-translate-type-exact.md),
[Flex buffer growth exact](docs/2026-11-25-flex-next-buffer-exact.md),
[inline assembly generation exact](docs/2026-11-25-gen-inline-asm-exact.md),
[focused vector and stream recovery](docs/2026-11-25-vector-stream-closure.md),
[forced value conversion exact](docs/2026-11-25-value-force-exact.md),
[assembly output and printer closure](docs/2026-11-25-asmoutput-printer-closure.md),
[assembly output near-exact](docs/2026-11-25-asmoutput-emit-near-exact.md),
[Binder module exact](docs/2026-11-25-binder-module-exact.md),
[assembly output partial](docs/2026-11-25-asmoutput-emit-partial.md),
[file compilation pipeline partial](docs/2026-11-25-parsefile-partial.md),
[lvalue translation partial](docs/2026-11-25-translate-lval-partial.md),
[argument parsing partial](docs/2026-11-25-parsearguments-partial.md),
[expression reduction partial](docs/2026-11-25-canonize-reduce-partial.md),
[rotation milestone](docs/2026-11-25-canonize-rotate-exact.md),
[unresolved frontier](docs/2026-11-25-unresolved-frontier.md),
[arena cleanup and call binder milestone](docs/2026-11-25-arena-cleanup-call-binder-exact.md),
[expression printer milestone](docs/2026-11-25-expression-printer-exact.md),
[statement printer milestone](docs/2026-11-25-statement-printer-exact.md),
[declaration printer milestone](docs/2026-11-25-declaration-printer-exact.md),
[ListFile context recovery](docs/2026-11-25-listfile-context-recovery.md),
[fragment assembly milestone](docs/2026-11-24-fragment-assembly-owner-exact.md),
[lvalue printer and list translator milestone](docs/2026-11-24-printer-list-context-exact.md),
[November 24 research notes](docs/2026-11-24-gas-configured-partial-replay.md),
[logical conjunction milestone](docs/2026-11-24-value-logical-and-gas-exact.md)
and [tracking synchronization](docs/2026-11-24-combined-tracking.md).
The sections below include chronological research history; historical
counts and candidate scores are snapshots, not the current inventory.

## Shared CMake build (VCL + VUC)

Use the repository root rather than a second independent VUC build system:

```sh
cmake --preset macos             # or linux-gcc / linux-clang
cmake --build --preset macos --parallel "$(sh scripts/ci/cpu-count.sh)"
ctest --preset macos --output-on-failure
cmake --build --preset macos --target vuc  # just VUC source objects
```

The native default builds two **separate CMake targets**: `vcl`, the complete
executable, and `vuc`, an **object library containing 102 compilable source
units**. VUC is not linked into VCL and is **not yet a runnable compiler**.
Five other VUC C++ units require GCC 3.3's internal libstdc++ definitions
and 41 additional source-owner units are retained as historical
**match-only** sources in `vuc/CMakeLists.txt` (their overlapping definitions
must not be linked into the native object target).
No source is discarded, renamed, or silently rewritten to satisfy modern
libstdc++. For the variadic string units, native-only
`REVCL_VUC_NATIVE_ABI` selects an ABI-correct `va_list` representation;
historical GCC candidate compilation retains the original source path.
The native build checks object-level compilation, **not** exact
historical code generation or whole-executable equivalence.

`ctest` additionally checks that all 279 accepted function-manifest entries across three suites
still reference tracked VUC sources; this test runs without the original
VUC executable, historical GCC, or Python. Existing VCL tests are unchanged.

For the historical **VCL** GCC 3.2.2 reproduction, `cmake --preset historical`
builds only VCL (VUC uses a different historical compiler). To disable VUC
in a modern build use `-DREVCL_BUILD_VUC=OFF` at configuration time.

The independent VUC function-level exact gate can optionally be registered
with CMake when both a historical GCC wrapper and the original, separately
obtained ZIP are available on the same machine (typically the existing Linux
VM):

```sh
cmake -S . -B tmp/cmake/vuc-check \
  -DREVCL_VUC_MATCH_COMPILER=/tmp/vuc-binutils215/g++-jan25-as215
cmake --build tmp/cmake/vuc-check --target vuc-exact-candidates
# or: ctest --test-dir tmp/cmake/vuc-check -R '^vuc-exact-candidates$' --output-on-failure
```

This optional CMake target runs the legacy exact suite only; run the
configured suite separately as described below. It reuses the strict
`vuc/scripts/match_candidates.py` with its
per-function flags. Its results are **function-scoped**, never a claim that
VUC is fully reconstructed or that the native objects match the original.
It is deliberately **opt-in**: CMake does not download or redistribute the
vendor ZIP or compiler, and it does not require Python for ordinary builds.

## Target and baseline

The canonical input is the **separately downloaded, unmodified x86 ZIP**, not
an extracted or rebuilt binary. Vendor archives are not committed in this
rewritten public-source history:

`archive/upstream/vuc/downloads/X86linux_vuc2004_1.zip`
(member `X86linux_vuc2004_1/vuc`). Download the original ZIP separately:

```sh
mkdir -p archive/upstream/vuc/downloads
curl -fL https://ps2-linux.tensioncore.com/download/vuc/X86linux_vuc2004_1.zip \
  -o archive/upstream/vuc/downloads/X86linux_vuc2004_1.zip
printf '%s  %s\n' \
  dacfbeaf4efcde68d45b186c5ed55316fe1a21d1f0aa4350c78580934daf6680 \
  archive/upstream/vuc/downloads/X86linux_vuc2004_1.zip | shasum -a 256 -c -
```

The ZIP hash is `dacfbeaf4efcde68d45b186c5ed55316fe1a21d1f0aa4350c78580934daf6680`.
The following SHA-256 instead identifies the original executable inside it:

SHA-256: `14c77997057f279ab25a3591c6a379d6e4744f2b1551271d43602948c037d8cf`

- 314,338-byte ELF32 i386, dynamically linked and **not stripped**.
- 35 sections, including `.symtab`, `.strtab`, and limited DWARF.
- 716 static symbol entries (including data and non-function symbols).
- 298 named `.text` function symbols; these include weak aliases and runtime
  functions, and are **not** yet a deduplicated user-function inventory.
- 165,440 bytes in `.text` (including runtime startup/finalization code).
- Dependencies: `libstdc++.so.5`, `libgcc_s.so.1`, `libm.so.6`, `libc.so.6`.
- Two distinct GCC 3.3.3 Debian prerelease build dates occur in `.comment`:
  20031206 (4 tags) and 20040125 (24 tags). Whether these identify separately
  compiled VUC objects, bundled libraries, or startup code has **not** been established.
- All 298 named `.text` function symbols have distinct addresses; this is
  not yet a complete inventory of all functions in the executable.

Unlike the original VCL executable, VUC uses STL/iostream and retains symbols.
Do not assume the VCL GCC 3.2.2 flags, toolchain or matching behavior apply.

## First-stage commands

Requires Python 3.9+; `asm` additionally requires `objdump`.

```sh
python3 vuc/scripts/decomp.py inventory
python3 vuc/scripts/decomp.py inventory --write  # regenerate target.json/functions.tsv
python3 vuc/scripts/decomp.py status
python3 vuc/scripts/decomp.py info _Z23AsmOutput_WritePrologueRSt14basic_ofstreamIcSt11char_traitsIcEE
python3 vuc/scripts/decomp.py asm 0x08049b40
python3 -m unittest discover -s vuc/tests -v
```

The inventory reads and verifies the original bytes **inside the archive**.
`asm` uses a temporary extracted executable; it does not change the archive.
Regenerating the inventory must be deterministic.
The inventory also writes `vuc/config/sections.tsv`. See
`vuc/docs/toolchain-investigation.md` for the compiler evidence and open probes.

**No whole-binary matching percentage exists yet.** `status` intentionally reports
`UNAVAILABLE`, rather than misrepresenting a structural inventory as matched
bytes. An isolated relocation-aware **single-function** experiment is available
through `vuc/scripts/match_probe.py`; it is not the general `diff`/`score`
pipeline. A date-matched GCC 3.3.3 compiler-only toolchain now exists, but
the original Debian binaries and the complete scorer remain pending.

The existing x86_64 Lima VM can execute a separately extracted, SHA-pinned
GCC 3.3.5 compatibility toolchain (`vuc/scripts/bootstrap_compat_gcc.sh`).
This compiler is not an exact VUC toolchain. Its initial `-O2` hypothesis for
`AsmOutput_WritePrologue` matches 22/30 code bytes and 92/92 mapped literal
bytes; details, commands, and constraints are documented in
`vuc/docs/toolchain-investigation.md`.

A closer, date-matched **GCC 3.3.3 (20040125 prerelease)** compiler-only
toolchain is now reproducible from the original GCC branch revision via
`vuc/scripts/bootstrap_jan25_gcc.sh`. It successfully compiles six ELF32-i386
probes. The exact Debian `0pre3` binaries, downstream patches and historical
libstdc++ headers are not yet authenticated. See
`vuc/docs/toolchain-recovery-2026-10-10.md` for source hashes, VM commands,
build workarounds and compiler-flag experiments. Use
`vuc/scripts/compare_variants.py` for function-scoped optimization testing.

The historical GNU **binutils 2.15** assembler is now reproducibly extracted
from a SHA-256-pinned Debian i386 package via
`vuc/scripts/bootstrap_binutils215.sh`. This resolves the original x86
alignment padding for `MLHashFun<char const*>::Hash()`. It is an
evidence-backed compatible assembler, **not** authenticated as the VUC
linker's original binutils release. See
`vuc/docs/historical-assembler-milestone.md` for the findings.

For multiple candidate functions, `vuc/scripts/audit.py --jobs /path/to/jobs.json`
accepts a JSON list of `{ "config": "/path/to/manifest.json",
"object": "/path/to/compiled.o" }` entries. Every candidate is validated
against the original function symbol, size, and address before comparison.
The audit reports checked bytes and exact candidate functions, **not** a
whole-program matching percentage. Multi-function object files are supported
as long as the requested function and its relocations can be resolved.

The **legacy exact-only gate** is `vuc/config/exact_candidates.json`
(the default for `match_candidates.py`). The second exact gate is
`vuc/config/gas_configured_exact_candidates.json`, run with a configured
compiler wrapper as documented below. It compiles the accepted source
fragments in `vuc/src/` and returns a nonzero exit status on **any** non-exact
function. Per-function compiler flags are recorded explicitly in the JSON
manifests; they are tested hypotheses, not authenticated original TU flags.
Run the strict gate using:

```sh
limactl shell revcl-oracle -- python3 \
  /path/to/revcl/vuc/scripts/match_candidates.py \
  --compiler /tmp/vuc-binutils215/g++-jan25-as215 \
  --out /tmp/vuc-binutils215/exact-suite
```

The legacy gate checks **214 exact function-symbol records** covering
19,311 instruction bytes. The configured gate checks another **55** records
covering 49,163 bytes. The legacy selected manifest also retains historical
partial candidates; passing it as an exact suite is expected to fail until
those particular recipes are exact. Unaccepted reconstruction candidates
remain in `vuc/probes/`. Final completion requires equality of the entire
VUC binary, not just the selected functions. See the
[acceptance contract](docs/exact-match-contract.md).

### Reproduce the current combined inventory

Run the suites separately in the historical Linux guest, from the repository
root (the original vendor ZIP must be available). The legacy compiler recipe
is intentionally kept separate from the correctly GAS-configured build.

```sh
legacy=/tmp/vuc-binutils215/g++-jan25-as215
gas=/tmp/vuc-gcc333-jan25-gas215-configured/g++-jan25-gas215-configured
dec=/tmp/vuc-gcc333-dec06-gas215-configured/g++-dec06-gas215-configured

python3 vuc/scripts/match_candidates.py --compiler "$legacy" --out /tmp/vuc-legacy-exact
python3 vuc/scripts/match_candidates.py --compiler "$gas" \
  --manifest vuc/config/gas_configured_exact_candidates.json --out /tmp/vuc-gas-exact
python3 vuc/scripts/match_candidates.py --compiler "$dec" \
  --manifest vuc/config/gas_configured_exact_candidates.json --out /tmp/vuc-dec-exact

python3 vuc/scripts/match_partial_checkpoints.py --compiler "$legacy" --out /tmp/vuc-legacy-partial
python3 vuc/scripts/match_partial_checkpoints.py --compiler "$gas" \
  --manifest vuc/config/gas_configured_partial_candidates.json \
  --baseline vuc/config/gas_configured_partial_checkpoints.json --out /tmp/vuc-gas-partial

python3 vuc/scripts/verify_experimental_regions.py --compiler "$gas" --check --out /tmp/vuc-gas-regions
python3 vuc/scripts/verify_experimental_regions.py --compiler "$dec" --check --out /tmp/vuc-dec-regions

python3 vuc/scripts/coverage.py --write
python3 vuc/scripts/render_byte_status.py \
  --partial-report /tmp/vuc-legacy-partial/partial_checkpoint_report.json \
  --gas-partial-report /tmp/vuc-gas-partial/partial_checkpoint_report.json \
  --out vuc/docs/FUNCTION_BYTE_MATCH_STATUS.md
python3 vuc/scripts/smallest_first.py --top 30
python3 vuc/scripts/nonexact_work_queue.py --top 20
```

On macOS, run the historical commands through `limactl shell revcl-oracle`.
Copy the two partial report JSON files back to the host before rendering
there, to preserve the host demangler's stable formatting.

The configured compilers can be rebuilt using
`vuc/scripts/bootstrap_jan25_gcc_gas215.sh` and
`vuc/scripts/bootstrap_dec06_gcc_gas215.sh`. See the
[GAS configuration investigation](docs/2026-11-24-gas-configured-compiler-and-statement-printer.md).
These are compatible historical source snapshots, not authenticated original
Debian compiler binaries.

After a genuine improvement, review the appropriate compiler-specific report
and explicitly refresh its baseline if applicable. A wrong-sized function
is a structural experiment, not a byte score. Preserve historical recipes
when promoting a function with the other compiler. Regenerate both tracking
files after every accepted exact or partial improvement; run the tests and
commit the reports together with the source and manifest changes.

### Historical reconstruction notes

Two previously 300/315-byte experimental `ReduceBinOp<int/unsigned>`
templates now match their entire original **315/315** bodies under
both historical GCC snapshots, after recovering the original compiler
block layout through an ordinary unlikely-division C++03 branch hint.
See `vuc/docs/2026-10-23-reducebinop-original-branch-hint-exact.md`.

The most recent exact milestone reconstructs the genuine Printer.cpp
source-unit context, producing both `Printer_UglyPrint()` at **40/40**
and its generated iostream initialization wrapper at **31/31**.
See `vuc/docs/2026-10-13-printer-source-unit-exact-batch.md` for
the historical compiler and original ELF relocation/literal evidence.
The next AST.cpp milestone reproduces its **145/145** static
initialization helper and **31/31** `matchStack` startup wrapper in
one original-shaped C++ unit, while retaining the already exact 16-byte
iostream cleanup callback. See
`vuc/docs/2026-10-13-ast-matchstack-static-init.md`.
The following application-code milestone also resolves
`Canonize2_Reduce()` **85/85** by compiling the three genuine, already
byte-exact `ConvVal` overloads before it. See
`vuc/docs/2026-10-13-canonize2-conversion-context.md`.
The `Value.cpp` source-unit reconstruction similarly recovers the
31/31-byte `Value` global initialization wrapper alongside genuine
arithmetic and comparison members; see
`vuc/docs/2026-10-13-value-startup-context-batch.md`.
The `vuc_compiler.cpp` context also recovers the 31/31-byte
`currFileName` global startup wrapper with genuine scanner,
diagnostic and `main` methods; see
`vuc/docs/2026-10-13-currfile-diagnostic-unit-batch.md`.
The reconstructed SymbolTable source unit now also reproduces the
31/31-byte original `SymbolTable::Enter` global startup wrapper while
preserving exact `Find` and `BeginScope` functions. The `Enter` body
itself remains partial; see
`vuc/docs/2026-10-13-symboltable-enter-source-unit.md`.
The reconstructed ListFile source-unit context likewise yields the
original `ListFile::Generate` global startup wrapper at 31/31 bytes,
with independently verified neighboring ListFile methods. The long
`Generate` method itself remains partial; see
`vuc/docs/2026-10-13-listfile-generate-source-unit.md`.
The original semantic-analysis startup wrapper now matches 31/31 bytes
in a real `CheckActualParamList`, `Check(ASTFunCall*)`, and
`Semant_Check` source-unit context. The full argument validator remains
provisional; see `vuc/docs/2026-10-13-semant-startup-source-unit.md`.
The original `Translate(Type const&, unsigned int, int)`-keyed startup
wrapper is also 31/31 from an IR type-dispatch source-level hypothesis.
See `vuc/docs/2026-10-13-semant-translate-startup-batch.md` for both
newly accepted startup functions and their incomplete application bodies.
Near-exact `Printer` function-call printing, `Instruction` arena cleanup,
lexer buffer loading, and hash-node insertion now have bounded,
source-level negative controls; see
`vuc/docs/2026-10-13-printer-instruction-lexer-controls.md`.
The failed original-era AST `matchStack` container alternatives and the
unfixed `currFileName` wrapper after a real entry-point neighbor are
retained as reproducible controls in
`vuc/docs/2026-10-13-startup-source-context-controls.md`.
The October 13 rebase on VCL `main` at `1825ea7` incorporated the new
`link_oParts` GCC register-lifetime and native linker-layout evidence.
Five more original VUC startup records are now independently 31/31:
InlineAsm, IR2Asm BroadcastMove, IR2AsmBinExpr, script parser debugging,
and the Flex scanner. Their large application bodies remain provisional.
See `vuc/docs/2026-10-13-main-rebase-five-startup-functions.md` for
historical compiler controls, relocations, and linked-ELF limitations.
The next milestone reconstructs a full **151/151-byte**
`Type::IsAssignable(Type const&, bool) const` application method using
normal nested C++ compatibility checks and GCC 3.3.3 four-byte jump
alignment. See `vuc/docs/2026-10-13-type-isassignable-exact-batch.md`.
The same application-code batch reconstructs lexer buffer loading
**39/39** by recovering the actual five-field assignment order, and
`MLGameStringTable::Get()` **106/106** by retaining real source-unit
predecessors and resolving its destructor callback through a genuine
named `.text.__tcf_0` relocation. See
`vuc/docs/2026-10-13-lexer-load-and-string-table-exact.md`.
Two genuine `InstructionList` variadic application methods also match:
`Add(char const*, ...)` **146/146** and `AddB(char const*, ...)`
**146/146**, each with seven authenticated ELF32 relocations. Their
adjacent `AddLineComment(int)` is preserved as a **147/162** partial
with all relocations and literal bytes verified. See
`vuc/docs/2026-10-13-instruction-variadic-exact-batch.md`.
The authentic AsmOutput compilation-unit predecessor order now makes
`AsmOutput_TabConstants(InstructionList&)` **127/127**, with seven
original relocations and **127 verified source-unit string-literal
bytes** including the genuine `AlignConstant` method. `AlignConstant`
also remains **69/69** in the same source object, and `AlignString` is
tracked as **143/145** with eight relocations, rather than being promoted.
Standalone TabConstants code was 118/127. These remain per-function claims,
not a complete exact AsmOutput.cpp or linked ELF. The real-context
controls also record a 131/139 Flex buffer allocator, a 155/161 parser
diagnostic, and a 61/77 accumulator check as experimental functions.
See `vuc/docs/2026-10-13-asmoutput-tabconstants-exact-and-bounded-controls.md`.
The latest rebase incorporates `main` at `cd35047` (VCL `Operand::Emit`
reconstruction), including its GCC 3.2.2 lexical switch-case order and
integer-predicate evidence. Bounded VUC GCC 3.3.3 controls did not
reproduce those techniques unchanged. See
`vuc/docs/2026-10-13-operand-main-rebase-and-asm-source-unit.md`.

An independent **named-data acceptance gate** now checks
**244/244 original named initialized-data, RTTI, vtable and ABI objects,
71,536/71,536 bytes**,
including the 64 KiB `asmBuffer`, two 1 KiB text buffers, three
256-byte file/path buffers, and both original
`InstructionList` static counters (initialized to 1) and the
relocated `currFileName` pointer to an authenticated NUL literal.
The additional 81 original `.rodata` RTTI class-name objects and
**81 original ABI type-information objects** are generated by
historical GCC 3.3 from ordinary C++ `typeid` declarations and
**72 authenticated single-inheritance relationships**.
Nine typeinfo objects are root classes.
It uses ordinary GCC 3.3 C++ global declarations and strict
ELF object/section-relocation validation. **390 data relocations**
are resolved. These are **not function bytes**, and individual
object matches do **not** establish original section layout or
complete ELF identity. The class inheritance links are supported by
the original typeinfo objects; virtual methods, vtable layouts and
instance fields remain unverified.
See `vuc/docs/2026-10-12-exact-initialized-buffers.md`,
`vuc/docs/2026-10-12-rtti-inheritance-objects.md`, and
`vuc/docs/2026-10-12-flexlexer-vtable.md`, and
`vuc/docs/2026-10-12-inherited-vtables.md`, and
`vuc/docs/2026-10-12-runtime-and-streambuf-abi.md`, then run:

```sh
limactl shell revcl-oracle -- python3 \
  /path/to/revcl/vuc/scripts/match_data_candidates.py \
  --compiler /tmp/vuc-binutils215/g++-jan25-as215 \
  --out /tmp/vuc-binutils215/data-typeinfo-171-oct12
```
The additional **uninitialized source-layout gate** verifies 12/12
canonical ELF `.bss` symbol declarations (18,437 bytes of allocated
storage) against historically compiled C++ source. Unlike initialized
data, `.bss` is `SHT_NOBITS` and has **zero file-backed bytes**:
these declarations must never inflate byte-exact data or function
coverage. Original linked allocation addresses and whole-ELF
identity remain unverified. See
`vuc/docs/2026-10-12-bss-source-declarations.md` and run:

```sh
limactl shell revcl-oracle -- python3 \
  /path/to/revcl/vuc/scripts/match_bss_candidates.py \
  --compiler /tmp/vuc-binutils215/g++-jan25-as215 \
  --out /tmp/vuc-binutils215/bss-oct12-confirm
```
The original `StdAfx.cpp` startup wrapper is now byte-exact. The
matcher recognizes GCC 3.3's source-file-keyed random suffix without
relaxing the original symbol or relocation checks. See
`vuc/docs/2026-10-11-stdafx-source-unit.md`.
The two original `Value` bitwise operators now each reproduce their
complete 143-byte functions; see
`vuc/docs/2026-10-11-value-bitwise-batch.md`.
The reconstructed `Check(ASTFunCall*)` uses the historical implicit
`Type` copy constructor to reproduce all 118 instruction bytes.
See `vuc/docs/2026-10-11-ast-function-check-batch.md`.

The original ELF also supplies 22 `.cpp` translation-unit records and 79
locally scoped text-function records. Regenerate these with
`python3 vuc/scripts/source_units.py --write`. Global functions are not
assigned to source units merely from symbol-table ordering.
Regenerate the exhaustive **298-symbol** reconstruction queue using
`python3 vuc/scripts/coverage.py --write` (see the current status above). The complete original
`MLGameString` class member-function cluster is byte-exact (9/9 functions,
273/273 instruction bytes). The next string-data/hash-table milestone is
documented in `vuc/docs/string-data-hash-milestone.md`.
The latest batch adds exact `MLHashTable::FindCopy()`,
`MLTempStringData::Get()`, `SymbolTable::EndScope()`,
`yyFlexLexer::LexerOutput()` and `Value::Set(ASTExpr const*)`.
See `vuc/docs/2026-10-10-findcopy-tempdata-batch.md` for the C++
reconstruction and strict named-object relocation evidence.
The next stage also reconstructs `Semant_Check()` and three
`Check(ASTNodeList<T>&)` template specializations byte-exact.
See `vuc/docs/2026-10-10-semant-lists-batch.md`.
The following batch recovers virtual FlexLexer destructor entries,
`script_lex()`, `Translate(ASTNodeList<ASTVarDecl*>&)`, five
`Bind(ASTNodeList<T>&)` specializations, and one more hash-table cleanup.
See `vuc/docs/2026-10-10-lexer-bind-batch.md`.
The independent `IsFoldable(IR::Operator_Data*)` branch-chain
reconstruction also matches all 41 original instruction bytes.
The original `IsFoldable` startup translation unit is now reconstructed
coherently with both 513-bucket hash environments: its 193-byte static
initializer and 31-byte global initialization wrapper are fully exact.
See `vuc/docs/2026-10-10-predicate-environment-unit.md`.
The separate original `currFileName` translation unit's 88-byte
static initializer is also exact, while its 31-byte global wrapper
remains explicitly experimental at 29/31. See
`vuc/docs/2026-10-10-curr-file-and-whole-elf-gate.md`.
The original `InstructionList::GenTmp()` and both historical
`AsmVariable` STL uninitialized-copy helpers now match exactly using
ordinary C++ source; see `vuc/docs/2026-10-10-asmvariable-gentmp-batch.md`.
Reconstructing real translation-unit template instantiations also recovers
`std::vector<Instruction*>::_M_insert_aux` (265/265 bytes) and
`std::vector<AsmVariable>::_M_insert_aux` (444/444), with the related
scope vector insertion at a strict 733/746 original-length partial.
See `vuc/docs/2026-10-15-true-translation-unit-stl-vector-recovery.md`.
The genuine `ScopeVectorLifecycle.cpp` also generates an original-length
`std::vector<Scope>::reserve` at **183/241** code bytes, with all five
original relocation sites and 54 authenticated literal bytes. It remains
experimental; see `vuc/docs/2026-10-15-real-hash-node-enter-eh-and-object-inventory.md`.
The authentic `Printer.cpp` also authenticates all nine real emitted literal
bytes for the selected `Print(ASTFunCall*)` experimental **96/98** candidate;
the only remaining differences are two instruction register-selection bytes.
The original 369-byte `Type` input-stream operator also has a strict
**264/369** experimental source candidate, including all 10 relocations,
48 authenticated literal bytes, and the original seven-name table pointer.
See `vuc/docs/2026-10-15-type-stream-input-constructor-lifetime.md`.
The genuine original `AsmOutput.cpp` translation-unit candidate
reproduces **334/382** original-offset bytes, all 25 relocations and all
154 authentic combined-unit literal bytes; the natural C++03
`if/else if` source and original function order are both required.
`Bind(ASTFunCall*)` has a separate near-exact
**300/304 diagnostic** with all 23 relocations, but it is NOT selected
because compiler `.rodata` padding is not yet source-unit authenticated.
See `vuc/docs/2026-10-15-asm-output-print-instruction-partial-oct15r.md`
and `vuc/docs/2026-10-15-bind-ast-fun-call-source-context-oct15r.md`.
The real original Type vector instantiation order yields a newly selected
**481/525** original-length `_M_insert_aux` partial with all nine
relocations, while preserving the existing exact **79/79** and **86/86**
Type iterator-copy functions in the same genuine compiler object.
See `vuc/docs/2026-10-15-type-vector-template-order-and-negative-controls.md`.
The matching suite also includes byte-exact `GenLabel()` and
`yyFlexLexer::yy_delete_buffer()`; their original relocations and
named data objects are checked in the same strict manifest.
The independent final executable gate is
`python3 vuc/scripts/whole_elf_gate.py --candidate /path/to/rebuilt-vuc`.
It accepts only complete byte equality with the authenticated ZIP
member (including code, data, ELF metadata and padding). No reconstructed
linked ELF has passed that gate yet; acceptance of individual
function records does not imply whole-executable equality.
Twenty per-translation-unit iostream destructor callbacks and
`_GLOBAL__I_constantsTabStop` are also individually byte-exact.
All 14 matching 66-byte iostream initializer helpers have now been
reconstructed, including the `constantsTabStop` helper. These
35 accepted startup/teardown function records are not 35 separate
reconstructed application algorithms. See
`vuc/docs/2026-10-10-iostream-startup-batch.md`.
The latest application-code batch adds 13 exact functions in the
hash-table, IR predicate, instruction-list, AST printer, numeric
conversion and FlexLexer subsystems. See
`vuc/docs/2026-10-10-application-code-batch.md`.
The additional `AlignConstant()` and
`yyFlexLexer::yy_switch_to_buffer()` functions are also exact.
`MLGameStringTable::Get()` now verifies named original static BSS
relocations, but remains non-exact at 94/106 bytes.
The current checkpoint adds the exact `yyFlexLexer::yyrestart()`
and two GCC 3.3 `std::__uninitialized_copy_aux` instantiations
for `Type`. See `vuc/docs/2026-10-10-restart-stl-copy-batch.md`.
The next batch exactly reconstructs scoped symbol lookup, both
`ListFile` printing methods, both global hash environment teardown
callbacks, and `AssembleModule()`. See
`vuc/docs/2026-10-10-symbol-list-environment-batch.md`.
The byte-exact 117-byte `GetOpType(IR::Expr_Data*)` function and a
separate recovered December 2003 GCC compiler are documented in
`vuc/docs/2026-10-10-get-op-type-and-dec06-toolchain.md`.
The following exact batch adds `InstructionList::Print()`,
`InstructionList::AddL()`, `Check<ASTExpr*>()`, `main()`,
the AST arena cleanup callback and `TranslateFrag()`. See
`vuc/docs/2026-10-10-entry-ir-constructors-batch.md`.
The lexer initialization/flush methods are now also exact, and the
relocation matcher correctly distinguishes defined STT_FUNC bases
from section-relative offsets. See
`vuc/docs/2026-10-10-lexer-buffer-batch.md`.
Both historical `yyFlexLexer` constructor ABI variants (C1/C2) are
now exactly reconstructed, **138/138 bytes each**, from the original
field-initialization sequence and named vtable relocation. See
`vuc/docs/2026-10-12-flex-constructors.md`.
The recovered `inputFileName` translation-unit context makes its
31-byte initializer wrapper byte-exact **together with** the already
accepted 133-byte `ListFile::PrintLine()` and 256-byte global.
See `vuc/docs/2026-10-12-inputfilename-original-unit.md`.

**DWARF limitation:** the canonical executable contains four compilation
units, all belonging to glibc startup (`start.S`, `init.c`, `crti.S`,
`crtn.S`); there are **no retained VUC application DWARF C++ units**.
The ELF symbol table is a separate and more useful source of VUC function
names. Run `python3 vuc/scripts/dwarf_inventory.py --write` to regenerate
the original ZIP-backed DWARF provenance, and see
`vuc/docs/dwarf-evidence-and-get.md`. `MLGameStringTable::Get()` is
under experimental source reconstruction, not accepted as byte-exact.

## Historical milestones

- **V0 — Inventory and isolation:** initial canonical manifest and entrypoint
  completed; still characterize all executable/data symbols and DWARF units.
- **V1 — Toolchain recovery:** reproduce compiler, assembler, linker, STL ABI,
  section layout and original flag set. Use probe sources for disambiguation.
  Never assume that the presence of a GCC version string proves the full flags.
- **V2 — Matching harness:** port the VCL relocation-aware linker/object
  comparison carefully, preserving VCL's existing working setup. Deduplicate
  aliases, distinguish runtime code, model translation units and initialize a
  component-wise score (code/data/unwind/linker/debug/symbols).
- **V3 — Reconstruction:** build plausible period C++ source in `vuc/src/`,
  map original translation units and class layouts using symbols and debug
  information, and match small functions first.
- **V4 — Iterative rounds:** use evidence-gated analyst/author/matcher/reviewer
  iterations, exact-function preservation, detailed attempts and commits.
- **V5 — Full fidelity:** complete source and binary-section matching; validate
  behavior with VUC fixtures, original VCL/MASP, and PCSX2 where relevant.

## Isolation and license

For the next exact source-reconstruction batch, use the read-only
original-address work queue:

```sh
python3 vuc/scripts/nonexact_work_queue.py --top 15
```

It lists small non-exact application functions and larger symbol-order
unaccepted ranges, reporting gaps separately without claiming a binary score
or guessing global source-unit ownership. See
`vuc/docs/2026-10-11-nonexact-code-queue.md`.

The FlexLexer buffer-state reload remains non-exact after testing 15
ordinary C++ load/store orders with the original ELF comparator. See
`vuc/docs/2026-10-11-lexer-load-order-investigation.md` for reproducible
register-lifetime evidence; none of those candidates is accepted.
The separate original `AsmOutput_TabConstants()` constant-width scan
has a source/relocation/literal-complete 118/127-byte hypothesis,
but is also not accepted; see
`vuc/docs/2026-10-11-asm-output-tab-constants-investigation.md`.
The next source-level probes for `InstructionList::AddLineComment()` and
the 513-bucket hash-scope STL copy helper are also non-exact. Their
original-size comparisons, relocation evidence, and bounded compiler
experiments are preserved in
`vuc/docs/2026-10-12-line-comment-and-scope-copy-batch.md`.
The additional 30-byte prologue stream insertion, `GetNextWord`,
formatted-instruction insertion, default string-constructor source unit,
and `Value` addition probes also remain non-exact. See
`vuc/docs/2026-10-12-stream-and-constructor-probes.md` for bounded
compiler comparisons and original-symbol evidence.
An additional genuine `Instruction`-method/lifecycle combined-unit
control preserves four exact neighbors but leaves `__tcf_1` at 45/46;
see `vuc/docs/2026-10-13-instruction-unit-follow-up.md`.
After rebasing onto the latest VCL `main`, the transferable GCC source-
reconstruction techniques were reviewed with explicit GCC 3.3 caveats.
The VUC compiler's `-da` RTL dumps and a verified register-renaming
diagnostic are documented in
`vuc/docs/2026-10-13-vcl-main-technique-review.md`; none of the VCL-
specific compiler or source-unit exceptions is assumed to apply to VUC.
Further bounded historical-source controls for the real AsmOutput unit,
AST function-call printer, RTTI-backed sequence translation, and glibc
startup are recorded in
`vuc/docs/2026-10-13-source-provenance-bounded-batch.md`.
These are reproducible negative experiments and source-provenance findings,
not newly accepted byte-exact functions.
After the VCL `main` rebase at `bbe5056`, the restored real `Value::operator-`
source-unit predecessor makes `Value::operator*` **222/222 byte-exact**
under historical GCC 3.3.3, while preserving the **221/221** subtraction.
See `vuc/docs/2026-10-13-operand-main-rebase-and-value-arithmetic-exact.md`
for the genuine C++ source, relocation verification and negative controls.
The next milestone reconstructs the original 220-byte
`Value::TypeConvert()` **220/220 exact**, using genuine 32-byte C++
Value assignments and a shared failure return after nested switches.
Its isolated historical source and bounded negative source-unit controls
are documented in `vuc/docs/2026-10-13-typeconvert-exact-and-source-context.md`.
The following partial source-context batch reconstructs
`Value::ToString()` at **159/221** bytes with all eight relocations
and 82 initialized literal bytes authenticated, and improves
`Value::operator/()` to **178/235** bytes with its real TypeConvert
relocation. Both remain experimental, not accepted as exact; see
`vuc/docs/2026-10-13-value-tostring-and-division-partials.md`.
The next source-level control batch reconstructs the 257-byte original
`Value::TypeConvertForce()` as a **193/257** experimental partial with
its genuine preceding TypeConvert definition. Two separate GCC 3.3.3
build-date controls and typed arena records still leave `AlignString`
at **143/145** and the `Instruction` destructor at **45/46**.
See `vuc/docs/2026-10-13-forced-conversion-and-near-exact-controls.md`.
The recovered Flex NUL transition `yyFlexLexer::yy_try_NUL_trans(int)`
is now **161/161 byte-exact** with all eight original table relocations.
The key evidence is the original signed `short yy_base[]` table, which
restores the three missing sign-extension bytes without code forcing.
See `vuc/docs/2026-10-13-flex-nul-transition-byte-exact.md`.
The neighboring `yyFlexLexer::yy_get_previous_state()` is also
**205/205 byte-exact** with all nine original table relocations.
Caching the input character in a genuine local variable before the
NUL initialization recovers seven GCC-scheduled bytes; the same signed
scanner tables independently explain both functions. See
`vuc/docs/2026-10-13-flex-previous-state-byte-exact.md`.
Two additional genuine Flex buffer methods are now exact:
`yyFlexLexer::yyinput()` **170/170** through the original
`yyrestart`/EOF switch fallthrough, and `yyFlexLexer::yyunput()`
**167/167** with its authenticated original 32-byte fatal-error
literal. See `vuc/docs/2026-10-13-flex-input-unput-byte-exact.md`.
After rebasing all 101 VUC commits onto VCL `main` at `a0b6acf`,
the previously unresolved Flex `yy_get_next_buffer()` now has a
genuine **430/550** original-length experimental C++ reconstruction,
with `realloc` relocation and three authenticated original error
strings. It is not yet exact; original source-unit padding/layout
provenance remains unresolved. See
`vuc/docs/2026-10-13-rebase-main-flex-next-buffer-partial.md`.
Additional genuine compiler/source controls for this 430/550 partial,
plus two unresolved SymbolScope uninitialized-copy templates, found no
new exact bytes. Negative evidence and reproduction commands are retained
in `vuc/docs/2026-10-13-flex-followup-compiler-negative-controls.md`.
The next rebase onto VCL `main` at `ea1221c` provides genuine deferred
implementation-owner evidence. Applying the source-context lesson to
VUC recovers `AlignString()` **145/145 byte-exact**, including all eight
original PLT/BSS relocations, from a minimal ordinary C++03 file;
the earlier AsmOutput source-unit probe had only 143/145. See
`vuc/docs/2026-10-13-visitcache-main-rebase-alignstring-exact.md`.
The subsequent rebase onto VCL `main` at `8d609de` preserves all 195
accepted functions. The new deferred `dumpPathKey` compiler-state
evidence motivated bounded genuine Instruction arena method-order,
Flex buffer alignment and AST statement-list optimizer controls; none
improved their existing byte scores. See
`vuc/docs/2026-10-13-dumppathkey-rebase-negative-controls.md`.
The follow-up RTL pass study reproduces the one-byte Instruction
arena destructor mismatch (45/46) in both original GCC 3.3.3 snapshots:
the generated dead stack-discard target is EBX rather than original
ECX. Real printer source-order and deferred-ownership controls retain
96/98, while 180 Seq_Data constructor/loop variants cannot reproduce
the original 119-byte translator. See
`vuc/docs/2026-10-13-rtl-printer-ir-negative-batch.md`.
The next Value addition alignment investigation distinguishes the original
unpadded vector case from the scalar case aligned at +0xd0; 80 genuine
GCC alignment combinations retain the best 172/219 original-length match.
The C++ word-scanner experiments reproduce byte-sized delimiter comparisons
but still lack the original pointer/position register allocation. See
`vuc/docs/2026-10-14-value-plus-word-scanner-controls.md`.
After rebasing on VCL `main` at `1aadee5`, the reusable compiler,
source-layout, historical-provenance, and exact-match lessons from all
19 VCL matching-evidence reports and the recent 13 commits are indexed
in `vuc/docs/2026-10-14-vcl-main-byte-matching-playbook.md`. VCL
GCC 3.2.2 compiler quirks and authorized speculative source-unit
partitions remain hypotheses, not assumptions about VUC GCC 3.3.3.
The following structural-control batch tested genuine Value return/case
topologies, division x87 lifetimes, Flex buffer ownership, printer inline
getters, and MLTempString real predecessor methods with the historical VUC
compiler. None improved the existing partial scores; the reproducible
negative controls and exact byte offsets are recorded in
`vuc/docs/2026-10-14-structural-control-and-real-prefix-negative-batch.md`.
The separate `vuc-unresolved-oct14` branch explores the previously
unresolved 240-byte `TranslateFragList` specializations and 513-bucket
MLHashTable/STL copying. See
`vuc/docs/2026-10-14-unresolved-fragment-scope-batch.md` for authentic
template-source hypotheses, historical compiler measurements and remaining
source-unit/register-allocation mismatches; none is accepted as exact.
The next unresolved-only batch recovered the original 193-byte
`AssembleBinOp` dispatcher ABI, four specialist/default branches and all
four call relocations. A GCC 3.3.3-only compiler-frequency hypothesis
matches **162/193** bytes; it is deliberately kept in `vuc/probes/` rather
than accepted source because original authoring is not authenticated.
See `vuc/docs/2026-10-14-assemble-binop-unresolved-partial.md` for the
complete compiler matrix and an independent statement-list negative sweep.
The subsequent unresolved-only batch identified the original AST expression
list's 0x3c00 translation argument and fragment canonicalization's 513-bucket
hash-node constructor/exception lifetime. Two original-length diagnostic
matches, **90/256** and **78/224**, remain in `vuc/probes/`, not the exact
candidate set. See `vuc/docs/2026-10-14-exprlist-canonize-fragment-partials.md`.
The renamed `vuc` branch then recovered a new **263/263-byte exact**
`MLGameStringTable::Add(const char*, bool)` at `0x08071880`, including
all ten original relocation sites. The decisive genuine C++03 source
is a named `const char* const&` alias of the string-data pointer before
hash-node allocation; see
`vuc/docs/2026-10-14-mlgamestringtable-add-byte-exact.md`.
The subsequent small-function control batch tests the 30-byte output
prologue, MLTempString default C2, operator accumulator classification,
and 513-bucket copy construction with historical GCC 3.3.3. No new exact
function was recovered; reproducible source/branch/stack-lifetime
negative evidence is preserved in
`vuc/docs/2026-10-14-small-function-lifetime-negative-batch.md`.
After rebasing `vuc` onto VCL `origin/main` at `60d0b9a`, the newest
VCL guard-arm and branch-likelihood evidence unlocked the previously
147/162 partial `InstructionList::AddLineComment(int)` at **162/162**
with historical GCC 3.3.3 (`-falign-jumps=8`). All 7 relocation sites
and 22 original literal bytes match. The separately compiled accepted
source unit preserves existing InstructionList literal-section matches.
See `vuc/docs/2026-10-14-line-comment-exact-after-vcl-rebase.md`.
After rebasing once more onto VCL `origin/main` at `1693559`, joint
historical-GCC branch-likelihood controls improve the experimental
`IsAccumulatorable(IR::Operator_Data*)` from **61/77** to **74/77**
original bytes. The three residual bytes are the final conditional
branch orientation and the following unconditional displacement;
this is **not byte-exact** and is excluded from the exact manifest.
All 197 already exact VUC functions remain accepted. See
`vuc/docs/2026-10-14-vcl-setlocks-accumulator-74-byte-partial.md`.
The next historical-compiler batch recovered the independent
GCC 3.3.3 2003-12-06 prerelease again and rechecked the five most
promising nonexact functions under genuine inline-predicate,
constructor-prefix and weak-binding controls. **No new exact match**:
the 74/77 accumulator prefix, 45/46 arena cleanup, 96/98 AST printer,
95/101 temporary-string C2 and 111/117 temporary-string Set remain
unaltered. The reproducible negative evidence is retained in
`vuc/docs/2026-10-14-historical-snapshots-accumulator-compiler-controls.md`.
The next unresolved-function batch retained an original-length **60/119**
partial for `Translate(ASTNodeList<ASTStmt*>&)` with all three real
relocations checked. It is tracked as EXPERIMENTAL, not byte-exact;
the ledger becomes **197 EXACT / 15 EXPERIMENTAL / 86 UNRESOLVED**.
The same batch corrected `Canonize_Reduce(IR::Fragment_Data*)`'s
provisional statement-field offset from +0x14 to the original +0x18;
its independently verified partial remains 78/224. See
`vuc/docs/2026-10-14-stmtlist-partial-and-fragment-abi.md`.
The subsequent partial-first batch authenticated four already studied,
original-sized sources against the original ELF and formally tracks their
nonexact results: `Value::operator+()` **172/219**, `AssembleBinOp`
**162/193**, AST expression-list `Translate` **90/256**, and fragment
`Canonize_Reduce` **78/224**; all 18 associated relocation sites are
authenticated. The ledger is **197 EXACT / 19 EXPERIMENTAL /
82 UNRESOLVED**. No new exact function was accepted. A separate
`VFormatString` literal audit verified five original source strings
and rejected candidates with unmapped literal alignment gaps. See
`vuc/docs/2026-10-14-four-tracked-partials-and-vformat-literal-gate.md`.
The following AST expression-list source/ABI batch improved the selected
experimental `Translate(ASTNodeList<ASTExpr*>&)` candidate from
**90/256** to **112/256**, with both genuine ELF relocations checked.
This is a 22-byte improvement, **not byte-exact**, and does not change
the accepted manifest or the **197 EXACT / 19 EXPERIMENTAL /
82 UNRESOLVED** ledger. See
`vuc/docs/2026-10-14-expr-list-112-byte-partial.md`.
The next batch recovered **byte-exact `__libc_csu_init` (84/84)** from
ordinary C glibc startup source, compiled **together with already exact
`__libc_csu_fini` (80/80)** in the original unit. Both historical GCC
3.3.3 snapshots match both functions under `-xc -O2 -fPIC` with all
ten original PIC relocation sites authenticated. The ledger is now
**198 EXACT / 19 EXPERIMENTAL / 81 UNRESOLVED**, with **14,501**
accepted exact instruction bytes. An independent `__builtin_memcpy`
probe also recovered GCC's `cld; rep movsl` copy idiom in ASTExpr
translation but no original-length improvement over 112/256. See
`vuc/docs/2026-10-14-libc-csu-init-byte-exact.md`.
The next partial-focused batch independently rechecked and registered
two original-sized `TranslateFragList` template instantiations,
`ASTVarDecl*` and `ASTDecl*`, **41/240** bytes and **2/2** authenticated
relocations each. They are EXPERIMENTAL, not newly exact. Ledger:
**198 EXACT / 21 EXPERIMENTAL / 79 UNRESOLVED**. See
`vuc/docs/2026-10-14-fragment-list-two-partials.md`.
The next AST list-source transfer batch improved both selected fragment-list
specializations from **41/240** to **110/240** exact original-offset
instruction bytes each, with **2/2** authenticated call relocations
per function. The 138-byte total improvement is experimental,
**not** two newly byte-exact functions; the source still uses a
scalar copy rather than the original `rep movsl`. The ledger remains
**198 EXACT / 21 EXPERIMENTAL / 79 UNRESOLVED**. See
`vuc/docs/2026-10-14-fragment-list-110-byte-partials.md`.
The subsequent historical C++ STL-copy batch authenticated a **75-byte
consecutive exact prefix** (and 84 matching original-offset bytes) of
the unresolved 120-byte `__uninitialized_copy_aux<Scope*, Scope*>`
at `0x0804f220`, with **6/6 original relocations**. Its emitted
function is still **119 bytes**, so it remains diagnostic-only,
excluded from exact and selected manifests. Another 1,120 genuine
compiler recipes across scope-copy cleanup, iterator-copy, hash
constructor and fragment-list copy guards produced no original-length
improvement. Ledger remains **198 EXACT / 21 EXPERIMENTAL /
79 UNRESOLVED**. See
`vuc/docs/2026-10-14-scope-copy-75-byte-exact-prefix.md`.
After rebasing onto VCL `origin/main` at `62fdece`, a bounded GCC 3.3.3
source-lifetime and branch-probability investigation established an
original-length **72/306** partial for the previously unresolved
`TranslateFragList<MLGameString>` at `0x0806e5b0`. Both historical GCC
snapshots verify all **6/6** authentic relocations; the candidate retains
ordinary exception cleanup and compiler-generated `rep movsl` array copying.
It is **EXPERIMENTAL**, not byte-exact, and stays in `vuc/probes/` rather
than the accepted source or exact manifest. Separate historical controls
leave the shorter Scope-copy 75-byte prefix unresolved. The ledger is now
**198 EXACT / 22 EXPERIMENTAL / 78 UNRESOLVED** of 298 named functions,
with all **14,501** previously exact instruction bytes unchanged. See
`vuc/docs/2026-10-14-string-fraglist-relocation-partial-and-compiler-controls.md`.

Do not modify the root VCL `src/`, `config/`, `scripts/`, or progress history
for VUC-only experiments. Do not stage the untracked extracted upstream trees
or unrelated local files. Never change historical archives.

The latest VCL `main` rebase at `b95fc41` motivated a historically supported
exception-specification test in VUC's 513-bucket scope-copy template. A
genuine C++03 `MLHashTable::clear() throw()` declaration recovers the previously
119-byte, 75-byte-prefix `std::__uninitialized_copy_aux<Scope*, Scope*>`
as **120/120 byte-exact**, with all **6/6** original exception and constructor
relocations independently verified under both historical GCC 3.3.3 snapshots.
The declaration is isolated in `vuc/src/ScopeCopyTable.h` to preserve existing
exact headers; original common-header ownership is not established.
An additional bounded 192-build string-fragment loop sweep did not improve its
selected 72/306 experimental match. The ledger is now **199 EXACT /
22 EXPERIMENTAL / 77 UNRESOLVED** of 298 named symbols and **14,621**
accepted instruction bytes. See
`vuc/docs/2026-10-14-scope-uninitialized-copy-byte-exact.md`.

A follow-up source/RTL-boundary study checked **404** historical GCC
configurations without altering the accepted manifest. The unresolved
149-byte STL normal-iterator scope copy retains six authenticated call
relocations in a 136-byte natural instantiation; the original adds **9-byte
and 4-byte compiler-generated alignment gaps** before its return and
exception-handling regions. Neither a 256-build historical alignment matrix
nor 112 `_Construct`/`_Destroy` source-lifetime recipes emits the original
149-byte body. A separate 36-build test shows that annotating the
`MLGameString` copy constructor as non-throwing removes original exception
cleanup relocations in the 166-byte hash-table copy constructor. See
`vuc/docs/2026-10-14-iterator-eh-alignment-and-hashcopy-negative-batch.md`.

After incorporating `origin/main` updates `1eff5c3` and `42dca3b`, the
VUC string-fragment list at `0x0806e5b0` gained a stronger authenticated
original-length **75/306** experimental reconstruction (previously 72/306),
with **6/6 relocations** and its initial contiguous exact prefix improving
from **2 to 10 bytes**. Its ordinary C++03 local list index now advances
after fragment construction and immediately before appending; it is still
excluded from the exact manifest. Another 72 growth/copy-hint recipes and
70 historical hash-constructor index-alias controls did not improve their
respective valid original-sized candidates. The accepted inventory remains
**199 EXACT / 22 EXPERIMENTAL / 77 UNRESOLVED** and **14,621** exact code
bytes. See `vuc/docs/2026-10-14-string-fraglist-late-index-75-byte-partial.md`.

VUC's historical user guide restricts redistribution of modified compiler
versions. Treat reconstructed source distribution as unresolved until reviewed;
the root repository's MIT license does not automatically settle those rights.

The subsequent VUC reconstruction batch recovered the formerly unresolved
`MLHashTable<MLGameString, SymbolTableEntry*, ..., 513>` original 166-byte
copy constructor as a **genuine 80/166-byte original-length experimental
partial**, with **all four original relocation sites** independently
verified under both 2004-era GCC 3.3.3 snapshots. Its provisional explicit
`Node` constructor and saved next pointer are isolated in `vuc/probes/`,
not in accepted headers or the exact manifest. The original stack-owned
bucket index remains unmatched. Inventory: **200 EXACT / 24 EXPERIMENTAL /
74 UNRESOLVED**, with the same **14,930** accepted original instruction
bytes. See
`vuc/docs/2026-10-14-hash-copy-constructor-80-byte-partial.md`.

The latest batch, rebased on VCL `main` at `01d48ed`, recovered the originally
unresolved **`Value::operator||` at `0x0806f490` as 309/309 byte-exact**,
including its original `TypeConvert` relocation. Original ELF x87 branches
establish the important vector semantics: OR within each two-input float pair,
**AND across the four pairs**. Both historical GCC 3.3.3 snapshots emit all
309 original bytes from `vuc/src/ValueLogicalOr.cpp` under the selected
compiler controls. The same batch recovered an original-length, relocation-
authenticated **188/325 experimental `Value::operator&&`** partial; it remains
in `vuc/probes/`, not the exact manifest. Coverage advances to **200 EXACT /
23 EXPERIMENTAL / 75 UNRESOLVED** of 298, and **14,930** verified original
instruction bytes. Reproducible evidence and negative controls are in
`vuc/docs/2026-10-14-value-logical-or-byte-exact-and-partial.md`.

The next `vuc` investigation checked **475** additional ordinary GCC 3.3.3
source/compiler recipes without changing the accepted inventory or the
selected 75/306 `TranslateFragList<MLGameString>` partial. Among them,
an inlined `ASTNodeList::Add` `++length` form scores 85 overlapping bytes
but emits **311** rather than the original 306 bytes; combined source
lifetimes do not recover the required 306-byte form. The near-exact
`Print(ASTFunCall*)` remains **96/98** after 192 historical two-snapshot
register/source-owner trials, and the best printer object's altered build
scope regresses two already exact neighbors. Reproduction and acceptance
details: `vuc/docs/2026-10-14-add-ownership-and-printer-register-batch.md`.

The independent logical-AND De Morgan/float-lane batch tested **1,796**
ordinary C++03 source/compiler configurations. It improves the selected
**`Value::operator&&` experimental source from 190/325 to 192/325**
original-offset matching bytes, with authentic original length and its
`TypeConvert` relocation, independently verified under both historical
GCC snapshots. No new exact function was accepted. The separately
committed `be393e2` hash-table copy partial is preserved without changes;
the current 298-symbol inventory is **200 EXACT / 24 EXPERIMENTAL /
74 UNRESOLVED**. Evidence and reproduction:
`vuc/docs/2026-10-14-value-and-demorgan-192-byte-partial.md`.

The next `vuc` batch examined **515** further historical GCC 3.3.3
source/flag recipes across logical AND, Value division, and the hash-table
copy constructor. A larger authentic jump-alignment control improves the
original-length **`Value::operator&&` experimental partial from 188/325 to
190/325 matching original instruction bytes**, preserving its 115-byte exact
prefix and `TypeConvert` relocation under both historical GCC snapshots.
No additional whole byte-exact function was found; the accepted ledger stays
**200 EXACT / 23 EXPERIMENTAL / 75 UNRESOLVED**, with 14,930 exact function
bytes. Wrong-length variants and regressions were not promoted. Evidence:
`vuc/docs/2026-10-14-value-and-190-byte-partial-and-negative-controls.md`.

The October 15 VUC batch improved the **contiguous byte-exact entry prefix**
for the experimental `MLTempString` default **C2** constructor
(`0x08071c20`) from **22 to 37 bytes** by compiling its genuine
formatted-constructor predecessor in the historical source unit. Its total
strict match remains **95/101** bytes and all **9** relocations are verified
under both GCC 3.3.3 snapshots; this is **not** a new exact function.
A separate 671-source/compiler-recipe investigation retained the selected
`Value::ToString` **159/221** original-length partial and all its authentic
literal/call relocations. Accepted totals remain 200 exact functions, 24
experimental, and 74 unresolved. Reproduction and negative evidence:
`vuc/docs/2026-10-15-mltemp-c2-original-owner-37-byte-prefix.md`.

The October 15 historical-GCC vector arithmetic batch improves the selected
**`Value::operator+` experimental original-length partial from 172/219 to
203/219 identical original instruction bytes**, with **169 contiguous exact
entry bytes** and the authentic `TypeConvert` relocation independently
validated with both historical GCC 3.3.3 prerelease snapshots. The genuine
C++03 source updates four independent vector lanes in lexical order 3,1,2,0.
The accepted exact `Value` arithmetic sources remain untouched. Broad
source-level investigations of forced type conversion and the hash copy
constructor did not beat their existing selected partials. The exact
manifest remains 200 functions / 14,930 bytes; the original 298-symbol
ledger stays 200 EXACT / 24 EXPERIMENTAL / 74 UNRESOLVED. Complete evidence,
negative controls and reproduction steps:
`vuc/docs/2026-10-15-value-addition-203-byte-partial.md`.

The October 15 continuation reconstructed the previously unresolved original
**`Value::Set(ASTConstValExpr const*)`** as a new genuine-length,
relocation-authenticated **EXPERIMENTAL 67/455-byte partial** at `0x0806e7d0`.
The original AST layout (fields at +12..+24, string at +28), glibc internal
integer/float conversion calls, vector parsing and both Boolean literal
addresses are now represented in reproducible C++03 source. Both recovered
GCC 3.3.3 snapshots compile the saved candidate into **455 bytes**, with
**13 verified relocations and 11 verified original literal bytes**. This
does **not** establish behavioral equivalence or exact machine code. The
original 298-function ledger becomes **200 EXACT / 25 EXPERIMENTAL /
73 UNRESOLVED**, leaving the exact 14,930 byte total unchanged. The
2,760-variant compiler/source investigation also delimits additional
negative Value+ and Value/ strategies. See
`vuc/docs/2026-10-15-value-constval-455-byte-partial.md`.

The subsequent constant-parser reference audit verifies **13 distinct calls
plus two Boolean literal-address references in the original ELF**. The
selected original-length experimental reconstruction resolves 13 candidate
references because the compiler merges away two Boolean-fallback calls.
A separate *wrong-length* 459-byte diagnostic reconstructs all 15 original
reference sites and overlaps 213 original instruction offsets, with a
55-byte exact entry prefix; it is **not selected** as a strict partial.
The independent original-reference tests and follow-up evidence are in
`vuc/tests/test_value_constval_reference_sites.py` and
`vuc/docs/2026-10-15-vuc-set-15-reference-callgraph-audit.md`.

The October 15 accumulator control-flow reconstruction promoted the historical
77-byte `IsAccumulatorable(IR::Operator_Data*)` source from an experimental
**74/77** partial to a genuine **77/77 byte-exact function** with zero
relocations, independently reproduced by both recovered GCC 3.3.3 snapshots.
The key is a real C++03 negative guard and next-case label that recovers the
original final `jne`/`jmp` ordering, with no assembly or filler. The complete
ledger advances to **201 EXACT / 24 EXPERIMENTAL / 73 UNRESOLVED**, and strict
accepted code coverage is **15,007/15,007** bytes. The previously accepted
source and all initialized-data / BSS exact matches are unchanged. See
`vuc/docs/2026-10-15-accumulator-77-byte-exact-negative-goto.md`.

The October 15 follow-up established the first strict original-length
**`GetNextWord(char const*)` experimental source** at `0x080511e0`, moving
that symbol from UNRESOLVED to EXPERIMENTAL. The genuine C++03 byte-sized
whitespace/word-delimiter reconstruction compiles to the original **135
bytes**, matches **23/135** original-offset instruction bytes, and resolves
**5 actual relocation sites** targeting the original scanner globals
`currentPosition`, `wordPosition`, and `word`. Both recovered historical
GCC 3.3.3 snapshots reproduce the result. It is **not byte-exact** and
must remain under `vuc/probes/`, outside the exact manifest. The ledger
advances to **201 EXACT / 25 EXPERIMENTAL / 72 UNRESOLVED** out of 298,
while **15,007** fully exact function instruction bytes remain unchanged.
The same batch verified the original ELF's `__tcf_1` cleanup epilogue,
`Value::operator+` ascending x87 lanes and actual scalar branch alignment,
and STL iterator copy hidden return ABI, without forcing compiler registers
or fabricating padding. Nine genuine source/flag probes tested **2,784**
configurations; their negative and positive evidence is reproducible in
`vuc/docs/2026-10-15-getnextword-23-byte-partial-and-cfg-audit.md`.

The next October 15 source-level batch improved the selected experimental
`GetNextWord(char const*)` again from **23/135** to **50/135** original-offset
matching instruction bytes while preserving the original **135-byte** size,
all **5** authentic scanner-global relocation sites and period GCC 3.3.3
Jan25/Dec06 reproducibility. This uses natural signed-byte nested delimiter
comparisons and historical loop/label alignment, not patched instructions,
manual registers or alignment filler. The remaining register assignment
and code-layout differences prevent byte-exact acceptance; the candidate
stays in `vuc/probes/GetNextWordNestedRangePartialOct15f.cpp` and the
experimental manifest. The exact manifest is unchanged:
**201 EXACT / 25 EXPERIMENTAL / 72 UNRESOLVED** original functions,
**15,007 exact machine-code instruction bytes**. See
`vuc/docs/2026-10-15-getnextword-50-byte-partial-range-tree.md`
for source experiments, evidence and historical reproduction.

The following October 15 source-unit investigation promoted
`yyFlexLexer::yy_create_buffer(std::istream*, int)` at `0x080617b0`
from a **131/139** original-length experimental partial to **139/139
byte-exact** source. Inserting the genuine preceding `yyrestart()`
implementation into the same historical GCC 3.3.3 compilation unit
recovers all eight residual register-allocation bytes without manually
selecting registers. The reconstructed unit also independently reproduces
the original **93/93** `yyrestart()` body. Both historical snapshots
reproduce all **5** original relocation sites and **44** verified literal
bytes for `yy_create_buffer`. The exact ledger advances to **202 EXACT /
24 EXPERIMENTAL / 72 UNRESOLVED** of 298 original named functions, with
**15,146** exact instruction bytes. The whole linked ELF is still not
byte-identical. See `vuc/docs/2026-10-15-flex-create-original-prefix-exact.md`.

The [ExportSymbols Type/list ownership follow-up](docs/2026-11-30-export-symbols-type-list-owner.md) corrects the missing invalid-extension error update and verifies a 4609-byte diagnostic with 3474 mapped non-padding bytes on all three historical compilers. Its 28-byte Type table remains exact; the selected 567/4583 strict checkpoint is unchanged.

The [ExportSymbols declaration-lifetime follow-up](docs/2026-11-30-export-symbols-declaration-lifetimes.md) preserves two independently reproduced diagnostics: 4641 bytes with 3517 mapped bytes, and 4557 bytes with the original frame, retained variable pointer, 297/300 prefix bytes and 55-byte shifted dispatch match. The strict checkpoint remains 567/4583.

The [ExportSymbols combined lifetime follow-up](docs/2026-11-30-export-symbols-combined-lifetime.md) recovers both original embedded-list addresses and the function declaration's EBX lifetime. The 4621-byte diagnostic maps 4056/4574 non-padding bytes on all three historical compilers; the independent 4573-byte receiver diagnostic preserves 1175/1222 initial original-offset bytes. Neither changes the strict 567/4583 checkpoint.

The [ExportSymbols scope-cleanup follow-up](docs/2026-11-30-export-symbols-scope-cleanup.md) replaces the 567-byte protected partial with **4400/4583** strict bytes, using the original 4583-byte extent and default historical `-O2 -frename-registers` flags. All three compiler configurations reproduce all 109 original LSDA bytes and the 28-byte Type table. Only 183 function bytes remain; the whole executable is still not byte-exact.

The [ExportSymbols exact closure](docs/2026-11-30-export-symbols-exact.md) preserves the 4400-byte partial as research history and reproduces all 4583 function bytes, 109 LSDA bytes and 28 Type table bytes on all three historical compilers. The genuine compilation-unit context and original MatchStack resize store ordering close the remaining 183 bytes.
