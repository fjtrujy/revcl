# VUC post-reconstruction cleanup

Baseline: `ed7a7954`, the integrated VCL/VUC build with successful native,
historical and release CI. VUC is a complete, unstripped 314,338-byte ELF.
Historical acceptance is the original SHA-256
`14c77997057f279ab25a3591c6a379d6e4744f2b1551271d43602948c037d8cf`.
VCL's original stripped ELF SHA-256 remains
`83bee75205b5b0f37dbefc2c2769eba2c353befa532472c49aedb2ebaf168274`.
The cleanup is source maintainability work, not further byte-matching work.

## Lessons from VCL

Read `NAMING_AUDIT.md`, `NAMING_PROGRESS.md`,
`MAGIC_NUMBERS_AND_BUILD_AUDIT.md`, `ENUM_TYPES_AND_COMPILER_FLAGS.md`, and
`SCHEDULER_CSE_RECONSTRUCTION.md`. VCL resolved 16 address filenames,
4 numeric classes, 9 provisional class/struct names, 436 address functions,
614 offset fields, 879 parameter reviews and 2,291 local reviews, plus 85
address globals and 4 placeholders. The queues are reviewed candidates,
not proof that all underlying meanings are known. Its owner-qualified Clang
AST checks and evidence ledgers avoid unsafe global text substitution. It
introduced integer enum constants before enum-typed storage, verified signedness
and width, removed a custom linker script and reduced 20 per-file options to
five required exceptions. Every accepted change preserved the full stripped SHA.

## VUC-specific constraints

VUC is not stripped. Preserve local and global ELF symbols, typeinfo names,
source-file symbols, compiler-generated constructor names, object order,
strings, unwind data and metadata. The odd `zzzzMakeRTTIWork` and `ASTNode::apa`
spellings are actually in the matched original symbol table; do not rename them
merely because they look provisional. Prefer explanatory comments where a real
historical name is awkward. No function-name macros or artificial assembler
aliases to hide a renamed symbol. Do not remove padding or change a layout
without a demonstrated original contract and complete historical verification.
Keep C++98 historical compatibility and isolate any native-only ABI changes.

The 22 historical owners are selected by `vuc/config/source_units.tsv` and
`vuc/config/units/*.json`. Native builds add one compatibility translation unit.
There are 181 `.cpp` files under `vuc/src` (158 not selected as native owners),
848 tracked probe files and 889 tracked configuration files at the baseline.
Non-selected files are not automatically dead: scripts, historical manifests,
generated sources or documentation may reference them. Build a dependency and
provenance inventory before moving or deleting anything. Preserve old evidence
in Git and avoid invalidating checksums to make historical audits appear green.

The existing C naming scanner was run on the 22 active units, native compatibility
unit and five directly named project headers. Its two lexical candidates are
recorded in `vuc-cleanup-active-identifiers.tsv`. This is not a declaration
census; the scanner misses such names as `D0`, `K0`, `O0`, generic locals and
owner-specific layout fields. Generated parser/scanner tables must be treated
separately from hand-written source and grammar actions.

## Phases and acceptance criteria

1. **Production ownership inventory.** Freeze the 22 historical owners, their
   original staged filenames and link sequence. Map includes, grammar/scanner
   generation, native-only code, probe and manifest references. Identify what
   can be archived; no bulk deletion until the current build and historical
   evidence have been separated.
2. **Naming audit.** Extract native Clang AST declarations for active owners,
   including owner-qualified fields, local variables, parameters and provisional
   types. Establish a fixed baseline, resolution TSVs and a generated report
   similar to VCL's. Resolve with actual consumers, constructors, original
   symbols and disassembly; preserve ABI-facing names. Review simple indices
   as legitimate if clear in scope. Use `reserved` or `uninterpreted` only
   when use/absence of use is established. Start with string/arena/list and
   symbol table support before binder, semantic checks and code generation.
3. **Magic numbers.** Recover separate AST expression/statement/declaration,
   lvalue, unary/binary operator, IR expression/type/operator, type-flag,
   channel-mask, symbol-entry and parser-token domains. Evidence includes
   constructor discriminants, parser reductions, switch consumers and output
   mnemonics. The AST header's D0-D3, K0-K9 and L0/O0 placeholders are examples.
   Do not assume equal AST and IR tag values have equal meanings. Introduce
   named integer constants first, keeping exact types and values. Convert
   enum-typed storage only after layout, range, signedness and SHA checks.
   Keep generated parse tables and original string bytes intact.
4. **Canonical headers and ABI layout.** Inventory duplicate AST, IR, Type,
   ASTNodeList, MLGameString and symbol-table views. Verify sizes/offsets and
   constructor semantics, and consolidate one owner at a time. In particular,
   investigate pointer-width assumptions such as ValueUnit's 12-byte AST
   prefix and the existing native header adapters; do not assume the ten
   native fixtures cover every path. Avoid ODR mismatches and blanket packing.
   No historical ABI changes or large unverified header rewrite.
5. **Source organization and readability.** Replace reconstruction-specific
   owner file names (RecoveredUnit, FullUnit, etc.) with clear canonical source
   names once conflicting old fragments have been classified. Retain the
   original staged .cpp basename and object order, since the VUC symbol table
   records both. Format hand-written source in small batches; keep generated
   sources tied to their grammar and exact historical provenance. Move inactive
   research out of the production tree only with explicit reference tracking.
6. **Build simplification.** First batch completed below. Keep the historical
   linker/runtime inputs authenticated and the unstripped output. Investigate
   remaining exceptions without replacing original behavior with forced
   registers, assembly, patching or arbitrary optimizer workarounds. The
   existing linker uses the period default script; there is no custom linker
   script to remove. Avoid blindly replacing the known historical link command
   with a modern driver invocation.
7. **Native validation and documentation.** Expand independent original-output
   tests, especially constant expressions, arrays, vectors, calls, import/export,
   invalid source diagnostics, arena rollover and formatting. Run sanitizers as
   a separate check, not as evidence of byte identity. Maintain native C++ builds
   on six platform/compiler combinations, both historical SHA gates and release
   dry run. Update the roadmap and evidence ledgers with each accepted batch.

## First completed batch: historical build configuration

The prior production builder read a full set of flags from each of 22 research
unit configurations, including eight absolute `/work/vuc/src` includes and
redundant common flags. 48 individual removal trials and 30 common-flag
addition/removal trials recompiled one original-named unit, replaced its object
at its exact link position and compared the unstripped complete ELF. No
instruction-only or size-only acceptance. See `vuc-cleanup-flag-audit.tsv` for
all 78 outcomes (the two `-O3` trials initially used the old common options).

The old configuration's 16 `-fno-zero-initialized-in-bss` flags were individually
necessary in InlineAsm, ParseArguments and vuc_compiler only; adding it to
all six units missing it individually matched. Three of the twenty explicit
`-finline-functions` instances could be removed; adding it and
`-frename-registers` to the two O3 units individually matched. Removal of
`-frename-registers` in each of the 20 explicit uses changed the ELF. The eight
absolute include path removals were exact in the isolated Linux guest; the
complete combined Docker build confirms they are unnecessary in the actual
`/work` environment too. All full link commands kept the original object order.

The combined configuration with five common options and four exceptions
passed the historical Docker SHA and direct ELF check. A new CMake CTest
`vuc-historical-compiler-override-necessity` then recompiled exceptional
units using the simplified common options. Both `-O3` exceptions were now
redundant: their previous apparent necessity was coupled to implicit optimizer
options. This audit correctly failed until those options were removed. The
remaining common configuration is defined in `vuc/config/build.json`:

- `-O2 -frename-registers -finline-functions -fno-zero-initialized-in-bss -fuse-cxa-atexit`
- `StdAfx.cpp`: `-frandom-seed=7adcgagb` (historical compiler-generated symbol)
- `Value.cpp`: `-ffast-math` (historical floating-point code generation)

These are requirements for our current source, not proof of the original
build command. Research unit configs retain their previous flags as evidence;
the production builder now uses the common configuration with only explicit
exceptions. The new CTest compares whole unstripped ELF hashes and fails if
any exception is redundant; errors compiling or linking are not accepted as
proof of necessity. All audit output stays under ignored build directories.

## Second completed batch: production source ownership

The complete original research tree is preserved in ancestor
`2c1ab178862848185989a5c66400f49ae7d4f855`; see the archive worktree instructions
in `vuc/README.md`. All 2,440 paths were classified in
`vuc-cleanup-source-inventory.tsv`: 30 production files, 31 retained reference,
build/test and documentation files, and 2,379 snapshot-only paths. Both
production build drivers now select the 22 original basenames directly from
`vuc/config/source_units.tsv`. No historical research files were rewritten
to repair their prior checksums. Native CMake uses exactly 23 `.cpp` files.

## Third completed batch: shared instruction and list declarations

The active-source Clang audit uses the optional C tool `tools/vuc-ast-audit.c`
with libclang 14. Its initial fixed baseline records 376 record definitions,
823 field declarations (28 generic candidates), 576 parameter and 328 variable
review candidates, and 22 generic enumerators. See `VUC_NAMING_PROGRESS.md`.
The counts include separate per-unit definitions and unnamed declarations;
short conventional identifiers are review candidates, not errors.

`Instruction.h` now owns the canonical `Instruction` and `InstructionList`
declarations used by seven translation units. The compiler's actual
InstructionList contains both the vector and source-line hash table; formerly
several users declared only the vector or methods. `ListFile.h` replaces its
two partial views. Binder uses the existing identical `MLHashTable.h` instead
of its own copy. The arena owner fields now read `currentChunk`, and the
instruction comment field is `sourceLine`. `InstructionKind` enumerators
identify the four existing instruction discriminants without widening storage.
Both historical ELF comparison and the 24 native macOS tests passed.

## Fourth completed batch: semantic kinds and native-width layout

The parser AST now uses meaningful names for expression, declaration,
statement, lvalue and operator discriminants. Grammar actions and generated
parser actions were updated together without changing their original line
counts. IRKinds.h records the six independently identified IR kind domains.
The optional C tool `tools/vuc-ast-edits.c` produced 555 unique owner-qualified
source-token proposals. Each original token at its reported byte offset was
checked before applying changes. Numeric field storage remains unchanged.
The naming census is regenerated against the fixed production baseline.

New native fixtures exposed crashes in a bound inline-assembly variable and
in a global constant initializer. The original executable succeeded in both.
InlineAsm and Translate had i386-specific field offsets masquerading as
structural declarations; both now use pointer-width-correct structural views.
Value and Printer also replace related raw layout prefixes with actual fields.
The two formerly crashing cases match the original output hashes exactly.

There are now nineteen ordinary VUC output fixtures, four diagnostic cases
and a module export/import scenario with three authenticated output hashes.
The original executable supplied every expected hash and diagnostic status.
Tests include a 600-statement arena stress case, inline assembly, constants,
loops, casts, source comments and module symbols. All 35 native macOS CTests
and all three historical VUC CTests passed, including full unstripped ELF
comparison and independent compiler-override necessity checks.

## Fifth completed batch: shared strings and type flag storage

MLGameString.cpp now uses the shared string and hash-specialization declarations.
The header declares the actual `MLTempString *Set` return type and default
constructor. ASTNodeList.h no longer defines empty AST classes as if they were
complete definitions. TypeFlags.h names the array and component-bit encoding
from grammar actions, binder component registration and semantic/translation
consumers. `Instruction::kind` is now enum-typed, with a compile-time width
check against its former int representation. Both the shared-header trial and
combined type-flag trial passed native 35/35 and historical VUC 3/3 tests.

## Sixth completed batch: readability and sanitizer diagnostics

Six handwritten source units/headers were formatted using clang-format 14
and the C++03 configuration in `vuc/src/.clang-format`. Generated parser and
scanner source and historical string assertion-line metadata were not
reformatted. The formatted version passed 35 native and 3 historical tests.
Obsolete match-only comments were replaced with current source descriptions.
The VUC naming snapshot check is now part of the CI naming job, and refactor
branches trigger the native and historical workflows.

The Linux x86_64 Clang 14 sanitizer run at e28e8339 produced these independent
results:

- AddressSanitizer: all 22 VUC tests passed, with leak detection disabled.
- AddressSanitizer plus UndefinedBehaviorSanitizer (halt on first report):
  1/22 passed. Reported downcasts include `ASTDeclStmt` versus actual
  `ASTVarDeclStmt` in Binder, `ASTNamedLVal` versus actual `ASTLValIDExpr` in
  Semant, and `ASTFunDecl` versus actual `ASTFunctionDecl` in Translate.
  These are real inconsistent reconstructed type views; matching layout and
  output do not establish C++ dynamic-type correctness. No vptr checks were
  disabled to make UBSan green. The count of failed tests is not a count of
  independent defects, and the halted run does not establish that these are
  the only UB issues.

Use `CXX=clang++-14 sh scripts/ci/sanitize-vuc.sh address` or `undefined`
for the two native diagnostic modes on a Linux host. The second mode remains
an investigation tool, not a passing acceptance gate. Leak detection is not
claimed to pass. Work on canonical AST/IR types should remove the actual
incompatible declarations rather than suppress sanitizer checks.

## Remaining structural work

All roadmap phases have now been exercised, but the cleanup is not finished.
In particular, consolidate the complete AST and IR type definitions, their
list and type constructors, and matching stack declarations where evidence
and whole-ELF tests allow. Resolve remaining naming review candidates by
ownership, not their spelling. Preserve historical symbol names and code
generation; the two necessary compiler exceptions remain. The full UBSan
run must eventually pass. Continue expanding the original-output oracle
coverage when new paths are recovered.

## Seventh completed batch: canonical AST and IR ownership

The structural work after `88a48ca9` is split into independently verified
commits. The historical unstripped ELF SHA-256 remains unchanged; every
accepted source batch passed 35 native macOS CTests and the three historical
VUC tests (SHA, complete ELF comparison and override necessity).

- `2a046299`: shared AST base node and diagnostic stack.
- `cdadcacb`: actual `FragImport_Data`, `FragConstant_Data` and
  `FragFunction_Data` declarations replace incompatible fragment views.
- `c39191da`: one `Type.h`, preserving the original binding constructor,
  explicit parser initialization, semantic scratch initialization and signed
  Value dispatch. No additional compiler flags are needed.
- `1821fe4c`: one `ASTNodeList` layout with explicit parser copy/append and
  translator copy/add operations. The two observed historical allocation
  and inlining contracts are retained; they are not per-TU class definitions.
- `c7ae9833`: canonical `AST.h` and `SymbolTableEntry.h`. The parser's
  function-declaration semantic value is `ASTDecl *`, matching the original
  `TranslateFragList<ASTDecl *>` symbol. Keep original enum storage and an
  explicit unsigned comparison in Semant. These choices recover the exact
  parser and semantic objects without alternative layout views.
- `546f9faa`: shared original IR module base and ordinary module class.
- `6e6bbe57`: shared binary operator hierarchy, kind-checked derived casts,
  and guarded scalar assignment downcast. Original virtual function
  definition and declaration order preserve linker RTTI ownership. Some
  intermediate objects differ in redundant linkonce sections; the final ELF
  is identical, which is the acceptance criterion.

The Linux x86_64 Clang 14 combined AddressSanitizer/UndefinedBehaviorSanitizer
suite now passes **22/22 VUC CTests** at `6e6bbe57`, with
`ASAN_OPTIONS=detect_leaks=0` and `UBSAN_OPTIONS=halt_on_error=1`. Vptr checks
remain enabled. This supersedes the earlier failing sanitizer diagnostic
checkpoint. It does not establish that all possible programs are free of UB,
and leak detection is still not claimed to pass.

The fixed-baseline declaration census now records 189 record definitions
(previously 376), 419 other fields (795), 2 generic fields (28), 461 parameter
review candidates (576), 322 variable review candidates (328), and 6 generic
enumerator candidates (22). See the current naming report for details.

Remaining structural research: the IR type, expression, statement and
register definitions still have partial per-unit views. An isolated IRTypes
prototype is exact for Canonize2, Translate and IR2AsmBinExpr at final link
level, but changes IR2Asm code generation (notably Float_Data constructor
store ordering and register scheduling). Eight constructor/signedness trials
failed the combined original ELF gate; none were accepted. Preserve the
verified production implementation while recovering that contract. The local
experiment tree is `tmp/vuc-cleanup-audit/ast-consolidation`, with the
`ir-types17`, `irtypes-link.tsv`, `type18-link.tsv` and variant results.
Continue semantic naming and additional original-output fixtures, especially
uncovered IR paths. Passing the current sanitizer suite is a milestone, not
proof that the remaining declaration consolidation is complete.

## Eighth completed batch: canonical IR and supporting declarations

The seventh-batch IR prototype investigation is now resolved. The following
independently verified changes retain the original complete historical ELF:

- `fbc1330b`: shared IR statements, statement base, and call metadata.
- `41ac40d9`: shared IR register declarations and removal of the unused Ref view.
- `2c395b09`: shared IR expressions and unary operators, preserving the original
  reference-taking binary expression constructor and declaration order.
- `d9708f21`: shared IR type hierarchy. The best isolated constructor trial
  differed in only 24 instruction bytes referencing swapped floating-point
  vtables; restoring the original Float4-before-Float declaration order and
  reference-taking scalar constructor recovered complete ELF identity.
- `db356954`: shared lexer and symbol table definitions, named operator
  dispatch, and removal of empty namespace scaffolding.
- `61af5663`: shared hash-table template and genuine string-interning partial
  specialization, preserving the original nonthrowing cleanup and symbols.
- `80899b5f`: six additional original-output fixtures and one diagnostic case.
- `c3cc52b1`: the remaining partial InstructionList declaration in Translate
  replaced by the canonical Instruction.h definition.

Each accepted source change passed the three historical VUC tests (SHA,
complete ELF comparison and compiler-override necessity). Failed constructor
and template variants remain outside the production tree. No compiler flag
relaxation or artificial padding was used. A transient QEMU failure in a
historical build was resolved by rerunning the same build.

The native suite now has 41 CTests, including 28 VUC CTests. Twenty-five VUC
successful fixture outputs, five diagnostic cases, and three module
export/import files are checked against the original executable. The combined
Linux x86_64 Clang 14 AddressSanitizer/UndefinedBehaviorSanitizer run passed
all 28 VUC tests with leak detection disabled and vptr checks enabled.

A separate leak-enabled run at `61af5663` (before the six additional successful
fixtures) passed only 1/22 tests. Allocation reports identify symbol entries,
ASTNodeList buffers and IR nodes; the 600-statement arena fixture reported
320,584 bytes in 12,100 allocations. This remains a real native lifetime
management issue, not a passing leak test. Investigate ownership and release
of these allocations independently, preserving the historical executable.

The refreshed declaration census records zero generic field candidates and
no duplicate named AST/IR record definitions. Counts remain review queues,
not an exhaustive proof of C++ ODR correctness. Genuine template
specializations and repeated header-path spellings remain distinguishable
from incompatible per-unit views. Remaining parameter and local-variable
names warrant semantic review, not blind renaming. See the naming report
for the updated counts and continue expanding original-output coverage.


## Ninth completed batch: native ownership and semantic discriminants

The native lifetime investigation identified distinct owners: compilation-scope
AST and IR objects, parser scratch types and lists, binder symbol entries,
list buffers, and process-lifetime interned strings and arena chunks. Avoid
recursive graph deletion: AST compound assignments share child pointers and
IR canonicalization retains or replaces intermediate nodes. Their links are
non-owning. `CompilationStorage` registers the actual constructed type at each
allocation site, releases ordinary heap objects and destroys arena objects in
reverse order on every `ParseFile` exit, including parse/bind/semantic failures.
The AST and instruction arena chunks themselves retain their original static
owners and are released at process teardown. This is a single-compilation CLI,
not a claim of reentrant or concurrent compiler support.

- `84af3ba0`: native ownership, proper construction/destruction of live list
  elements (including non-default-constructible `Register`), exception-safe
  buffer resizing, self-assignment/append, diagnostic stack buffer release,
  and intern-table cleanup. The ownership macros expand to the original new
  expressions for the historical build; the generated parser and grammar
  preserve identical action and source-line contracts. The new native unit
  test checks aliased growth, copy constructors, self-assignment/append, failed
  copies, repeated storage scopes and exception unwinding. Native macOS
  42/42, Linux GCC12 VUC 29/29, combined ASan/UBSan/LSan VUC 29/29 passed.
  The Linux sanitizer CI job runs `scripts/ci/sanitize-vuc.sh leaks` without
  suppressions. The prior 21/22 leak-enabled failures are resolved in the
  covered suite; this is not an exhaustive proof for every input program.
- `a406a40e`: AST type IDs, named AST dispatch cases, binary operator classes,
  component-bit shifts and masks. Preserve integer storage and original
  constructor overload selection.
- `c5e9aeb6`: explicit original invalid AST discriminants (-1), eliminating
  out-of-enum switch labels. No changes to the original valid values.
- `bc398c7c`: enum-typed IR fragment, binary operator and unary operator
  discriminants with compile-time width checks and original constructor
  signatures. All-six family trial failed the historical SHA. Isolated
  expression, statement and type enum trials differed in one function each
  (19, 1087 and 5 aligned instruction bytes respectively). Nine further
  constructor-signature/body trials produced the same residuals. Retain the
  verified integer fields in these three families instead of adding artificial
  range values, compiler switches or scheduling workarounds.
- `6d0af155`: original-output fixtures for fixed array copies, scalar/vector/
  integer memory access, memory casts and constant formal arguments; additional
  diagnostics for partial parser and binder failures. All eight outcomes were
  captured independently from the original executable, not from the new build.
  The native suite contains 48 CTests, including 35 VUC CTests, 31 successful
  generated-output fixture hashes and seven diagnostic cases. The final Linux
  x86_64 Clang 14 combined ASan/UBSan/LSan suite passed all 35 VUC CTests,
  including the newly covered memory and partial-error paths.

All accepted source batches retain the original 314,338-byte VUC ELF SHA.
The enum experiment logs are in `tmp/vuc-cleanup-audit/native-ownership/`.
A transient QEMU failure in the combined subset rebuild was resolved by retrying
without concurrent historical compilation. Next: semantic local/parameter
naming and remaining enum ownership contracts, with expanded original-output
coverage and all native sanitizer gates preserved.

## Tenth completed batch: semantic IR and frontend naming

The interrupted copy-constructor grid was recovered without changing the
verified checkout. The 13 compilable copy variants, 31 further operand-capture
variants, and six enum declaration ownership variants (namespace-adjacent or
nested in the owning class) did not preserve the complete historical ELF.
Three older GCC-specific enum mode trials failed compilation and were not
accepted. The remaining typed-storage residuals stay at 5 bytes in
`AssembleAssign`, 19 in `AssembleBinOpInt`, and 1,087 in `Translate(ASTStmt*)`.
The differences stem from constructor instruction scheduling and shared tail
formation; there is no evidence that the original fields must be enums.
Preserve the verified integer storage rather than introducing artificial enum
ranges, forced scheduling, or compiler changes.

- `028d36fc`: descriptive IR constructor arguments in fourteen shared headers,
  plus 219 source-located assembly operand/parameter declarations. A temporary
  C/libclang declaration-reference audit emitted 719 checked token edits.
  The remaining integer logical/bitwise operator comparisons use named values.
- `a42c9e4a`: semantic frontend/canonicalizer declaration naming. Of 110
  proposed declaration renames, the two original static-local `tn` arrays
  are retained: their spellings occur in `_ZZrsRSiR4TypeE2tn` and
  `_ZZlsRSo4TypeE2tn`. Renaming them changed the unstripped ELF symbol table,
  not the intended compiler behavior. All other accepted renames retain the
  complete ELF. No automatic rename is applied by the production build.
- `6928a1b5`: all six IR base constructors now accept their corresponding
  discriminant enum type. The original integer field layouts for expression,
  statement and type nodes remain unchanged. This supplies type-checked
  construction independently of the unresolved storage experiments.
- `d61cea90`: rename the original AST Type array-length and shifted component
  selection fields to `arrayLength` and `componentBits`; rename IR floating
  component selection to `selectedComponents` and vector channel mask to
  `channels`. Retain the original layouts, constructor parameter types and
  generated parser action line count. Name supporting list/hash parameters.
- `07a552d1`: named assembly `ChannelMask` bits (none, X, Y, Z, W, all),
  distinct from the AST's shifted component bits. Preserve all numeric values.
- `c9a94230`: format the 28 edited handwritten source/header files using the
  existing clang-format 14 style. Verified identical non-comment lexical
  tokens before and after the formatting pass; no generated source formatting.

- `6c02fc1a`: finish the 13 remaining named handwritten parameter candidates
  and 25 nontrivial local names, using 130 declaration-resolved token edits.
  Retain conventional loop indices and original emitted static names.

All seven source commits passed the complete 314,338-byte historical VUC SHA,
whole-ELF check, compiler-override audit and 48 native CTests. The research
trials remain in `tmp/vuc-cleanup-audit/native-ownership/`; no failed enum
storage trial is part of production. The final Linux Clang 14 ASan/UBSan/LSan run passed all 35 VUC CTests,
and the historical VCL gate passed both tests. The refreshed inventory has
181 parameter candidates (160 unnamed handwritten declarations, 21 generated
parser/scanner or lexer declarations, zero named handwritten candidates) and
47 variable candidates, predominantly conventional indices and original
static names. Next: review remaining genuine semantic ambiguities and
additional native robustness/fixture coverage rather than blindly renaming
original symbols or generated internals.


## Eleventh completed batch: native boundary and malformed-input robustness

`0f3649b8` fixes reproducible native execution failures without changing the
historical source paths, flags or linked ELF. The Linux ASan/UBSan baseline
recorded stack/global buffer overflows for identifiers of 240, 260, 1020 and
1100 characters, long inline-assembly lines and multi-line replacements,
long module tokens, and output filename extension growth. It also exposed
nonterminating comment-listing/module/assembly paths, an out-of-bounds write
on unterminated assembly, integer division by zero during index reduction,
and null IR statement accesses for empty loops and conditional branches.
The original executable is not used as a correctness oracle for inputs that
trigger these failures. Native-only behavior is explicit under
`REVCL_VUC_NATIVE_ABI`:

- Size formatted instructions and alignment strings dynamically. Intern
  native temporary strings with the existing process-lifetime string owner
  so later formatting cannot overwrite live arguments on ring-buffer wrap.
  Treat imported register/name data as literal text rather than a format.
- Read complete source-listing lines using `std::getline`, retaining a trailing
  sentinel for the existing exclusive line-count convention. This also keeps
  the last source line when no terminating newline is present.
- Use dynamic strings for inline-assembly operand binding, substitution and
  whitespace normalization. Skip register component suffixes rather than
  stalling at a dot. Preserve the scanner's original assembly storage bound:
  65,535 payload bytes are accepted; a larger or unterminated block is a
  parse error. Read scanner input in chunks to avoid quadratic per-byte
  copying, and diagnose unterminated nested comments while accepting a final
  line comment without a newline. `script_scanner.l` remains the reconstructed
  rule inventory; native action handling is in the accepted scanner source.
- Read module fields with checked stream extraction and dynamic strings;
  reject malformed or truncated records, negative formal counts, invalid
  type fields and missing array brackets without continuing on failed streams.
- Reject division by zero and signed integer arithmetic overflow in the
  live constant-index reducer; retain unsigned wrap semantics and guard
  symbolic alias traversal against cycles. Empty translated statement bodies
  are no-ops in the native canonicalizer and assembler.
- Check output name extension capacity, distinguish directory dots from file
  extensions, reject identical explicit input/output names, report missing
  source and output/module write failures. Keep the historical CLI argument
  convention and the write-protected output warning behavior.

Thirty-three generated native-only CMake tests exercise the boundaries and
error paths. Four additional regular fixtures (`asm_multiple`, `asm_spaces`,
`comments_nested` with `-comments`, and `constant_index`) have generated-output
hashes independently captured from the original i386 compiler. macOS native
85/85 CTests; Linux Clang 14 ASan/UBSan/LSan 72/72 VUC CTests; historical VUC
3/3 and VCL 2/2 passed. The original 314,338-byte VUC SHA and 482,736-byte
VCL SHA remain unchanged. The native source census has zero generic fields;
new native-only declarations are included in the refreshed inventory.

Limitations: this is targeted boundary coverage, not exhaustive fuzzing or
formal proof. The intentionally historical paths retain their original bounds
and behavior; do not treat the historical executable as a hardened compiler.
The legacy `Value.cpp` routines have separate fixed-size formatting/parsing
and arithmetic contracts, and no discovered call sites from the live native
compiler. Those routines require an independent harness before claiming
coverage. Native compilation still assumes inputs fit available resources;
no blanket resource limits or changes to VUC language semantics were added.
Next: audit remaining live and legacy value conversions with a dedicated
native harness, then expand malformed-token and control-flow testing.


## Twelfth completed batch: Value API and native numeric bounds

The complete original `Value.cpp` object is retained, including its legacy
formatting and arithmetic ABI. No calls to Value methods were found in the
other 21 historical compilation units' generated assembly or the native CLI
sources. The old class is now declared in a self-contained `Value.h` for direct
native testing; it is not substituted into the live expression evaluator.

- `3b4f9746`: the standalone sanitizer probe reproduced a negative-size memcpy
  from repeated last-comma vector parsing, a 188-byte formatted Float4 result
  written to a 64-byte buffer, signed addition overflow, integer division by
  zero and out-of-range float-to-int conversion. It also exposed skipped
  Float4 parsing for the actual component-mask encoding, stale operand results
  on incompatible types, and comparison results with the wrong type tags.
  The native implementation initializes error values, validates complete scalar
  and four-lane input, bounds integer operations and casts, checks finite
  floating results, formats dynamically and returns correct result types.
  Native conversion copies its input operands before writing outputs and rejects
  aliased output references. Unsupported operations yield a zeroed ASTTypeError
  value. Vector relational, logical and inequality reductions retain the original
  all-lanes contract; no reinterpretation of vector inequality as any-lane was
  made. Native Value integers use signed 32-bit storage, independently of the
  live unsigned literal magnitude domain. Four CTest groups directly exercise
  parsing, arithmetic, comparison, casts/formatting and error propagation.
- `a4fd7b69`: common checked native numeric helpers in `NativeNumeric.h` and
  `NativeCompatibility.cpp`, with a fifth test group for signed/unsigned range,
  explicit hexadecimal prefixes, decimal leading zeroes, suffixes, underflow,
  non-finite floats and failed conversions. These helpers serve Value, the live
  translator, array-length parser and constant-index evaluator. Native literal
  tokens retain their original text for output, reject magnitudes beyond 32 bits
  and reject non-finite/out-of-range floating-point values; float underflow is
  still permitted. Array lengths fit the historical signed count representation;
  zero retains the original unsized-array behavior. The native indexed-register
  node carries the known fixed array length and rejects indices outside it after
  constant reduction. Fixed array assignments reject a source shorter than the
  destination, because the emitted copy macro uses the destination count. Copies
  of a prefix of a longer array retain the original output. Dynamic memory
  accesses without known bounds are not checked at runtime.

The original oracle independently confirmed that hexadecimal lengths and indices
were incorrectly converted as decimal zero, and accepted fixed-array indices
at the length and copies beyond a shorter source. Those native behavior changes
are intentional and tested separately from original-output fixtures. The 11 new
native-only CLI boundary cases cover both hexadecimal conversions, decimal
leading zeroes, direct and reduced out-of-bounds indices, negative indices,
short-source and valid-prefix copies, and length/integer/float range overflow.
Four new regular oracle fixtures (`array_copy_prefix`, `float_suffix`,
`integer_hex`, `zero_exp`) preserve original output hashes for valid behavior.

Final verification: macOS native 105/105; Linux Clang 14 combined
ASan/UBSan/LSan 92/92 VUC CTests; historical VUC 3/3 and VCL 2/2. All original
ELF bytes and historical compiler options are unchanged. The census remains at
zero generic fields. Both original binary reproductions remain accepted.
The native-only checks are not a proof of exhaustive malformed-input safety.
Next: bounded malformed-token/control-flow testing, particularly parser stack
and deep expression limits, module format validation, and native VCL coverage.
The three unresolved historical IR enum-storage experiments remain optional
research, not a blocker for the verified binaries.

## Thirteenth completed batch: bounded corpus and VCL native ownership

`80d57400` adds a deterministic C99 corpus generator (378 programs) and a
bounded CMake runner. The baseline mutation sweep reproduced ASan stack
overflow on left-associated addition chains of 1,024, 4,096 and 12,000
operators. Native VUC now validates the parsed AST before recursive passes
with a conservative depth limit of 256 (independent of the original parser's
200-entry stack). Iterative IR statement-sequence traversal preserves source
order and accepts a flat block of 12,000 statements without machine-stack
recursion. Module metadata requires complete type names, ordered valid
component suffixes, bounded array lengths, valid identifiers, unique records,
and valid variable, parameter and return types. Fourteen dedicated boundary
cases and the corpus test supplement the previous suite. Mutations need not
compile successfully, but they must terminate with a documented compiler
status, no sanitizer diagnostics and the corresponding output contract.

The same commit adds `REVCL_VCL_NATIVE_ABI` to native VCL builds. It corrects
array new/delete mismatches in Program and uses the actual wrangleCand callback
argument type for all eleven optimizer selectors, rather than calling through
an incompatible int-pointer signature. Historical paths and symbols remain
unchanged. The VCL ASan/UBSan baseline was 4/13, and both fixes raised it to
13/13. With leak detection enabled the initial baseline was 2/13.

`2318ba15` addresses the remaining observed native VCL leaks:

- Release the two 10 MB output buffers on successful completion, free the
  malloc-owned input after Parser copies it, use matching free operations
  in the preprocessor, and release Processor's unique-name allocation.
- Clear dynamically allocated mList nodes when their owning list is cleared;
  transfer and explicit detach continue to transfer ownership without deletion.
- Release unplaced instructions in rowless scheduling tables, retain displaced
  dynamic work tables while clone references may be live, then release the
  unique owned tables with the stream. Remove discarded instructions from
  their owning list/row before deletion or recycling.
- Use genuine native expression/unknown-symbol destructors rather than the
  historical fixed-offset destructor shims. Initialize decoded line ownership
  and release untransferred instructions on parse failures. Successful ownership
  transfers clear the source pointers.
- Add native VCL ownership tests for real GCC preprocessing, output and label
  files, and failure after partial decoding. Add an independent VCL sanitizer
  script and Linux CI job without disabling any of the sanitizer checks.

Final verification: macOS native 123/123; Linux Clang 14 combined
ASan/UBSan/LSan 123/123 (VUC 107 and VCL 16, including the 378-input corpus);
historical VUC 3/3 and VCL 2/2. Both historical ELF hashes are unchanged.
The native VCL tests exercise the existing eleven oracle fixtures and the new
ownership paths. These results do not prove general memory safety: the larger
archived MASP-dependent program, broad VCL malformed-input testing, deep loops
and more complex scheduling/ownership paths remain to be investigated. Global
reachable caches are not evidence of exhaustive lifetime cleanup; error exits
and resource exhaustion beyond the tested paths may still require work.
No sanitizer suppression or historical compiler flag changes were introduced.
Next: build a bounded VCL mutation corpus and extend tests to loop scheduling,
raw streams, register pressure and expression arithmetic. Audit actual
buffer bounds and allocator/lifetime contracts uncovered by those cases.
