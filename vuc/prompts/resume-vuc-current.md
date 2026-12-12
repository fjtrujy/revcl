# VUC — reconstruction complete

VUC reached full executable byte identity at `6f841c01`. The current
work is maintaining both native executables and their historical SHA gates
under the root CMake project. See [the README](../README.md) and
[reproduction guide](../../docs/VUC_REPRODUCIBLE_BUILD.md). The following
research prompt is preserved as a historical snapshot, not an active task.

---

# Resume VUC — current reconstruction workflow

Continue in the existing REVCL checkout, on branch `vuc`. On the Mac the
workspace is `/Users/fjtrujy/Projects/revcl`. Verify the branch and Git
status before editing. Do not create another worktree, clean pre-existing
untracked files, or merge into main. The user permits pushing `vuc` after
a new or improved verified protected partial or exact function; do not
push diagnostic-only experiments.

Read the current [README](../README.md), [function byte-match inventory](../docs/FUNCTION_BYTE_MATCH_STATUS.md),
[function status TSV](../config/function_status.tsv) and the most recent
dated research notes. These are authoritative; older handoffs are
historical snapshots.

The November 30 inventory has 283 exact source functions (84,816 instruction
bytes), six independently verified runtime bodies (234 bytes), and 9
experimental functions of 298 named text symbols. Total exact bodies:
289 (85,050 bytes). Four strict partials match 1,684/22,857 bytes; five
size-independent instruction-region experiments match 8,875/55,568 bytes.
Zero functions remain unclassified. The original size restriction is removed
only for the region-experimental category, not strict partials or exact
acceptance. Reproduce both historical compilers with
`vuc/scripts/verify_experimental_regions.py --compiler <wrapper> --check --out <dir>`.
See `vuc/docs/2026-11-29-size-independent-experiments.md` and
`vuc/config/region_experimental_candidates.json`. All 9 experimental
functions remain unfinished; historical notes below predate this policy.

November 30 exact closure: `Check(ASTStmt*)` is 6119/6119 on both configured
GCC snapshots. `Type::IsAssignable` purity plus explicit conditional
assignments in `Type::Merge` resolved the last fourteen bytes. See
`docs/2026-11-30-statement-checker-exact.md` and the local 320-trial ledger
in `tmp/vuc-agent70/`. Reuse these genuine Type contracts in future checker
experiments without weakening verification.

November 30 inline binder closure: `BindInlineAsm` at 0x08050d30 is now
450/450 on both configured snapshots and the archived compiler. A genuine
1024-byte scanner buffer wrapper with character-pointer conversion and
whole-object clearing resolved the remaining twenty instruction bytes. Both
original initialized buffers (2048 bytes total) match from that same object.
See `docs/2026-11-30-inline-binder-exact.md` and `tmp/vuc-agent71/`.
November 30 fold closure: `Canonize_FoldExpr` at 0x080502c0 is 410/410
on both GAS-configured snapshots. A genuine unlikely child-kind validation
guard with an early error exit recovers the original dispatch and allocation;
all three real ConvVal predecessors and all five LSDA records also match.
See `docs/2026-11-30-canonize-fold-exact.md` and `tmp/vuc-agent74/`.
November 30 assembler closure: `AssembleExprReg` at 0x08051cd0 is 1315/1315 on both configured GCC snapshots. The real general Assemble predecessor, shared copy tail and genuine branch-likelihood contracts recover all instructions and alignment. See docs/2026-11-30-assemble-expr-reg-exact.md and tmp/vuc-agent77/. Statement assembler closure: Assemble(IR::Stmt_Data*, InstructionList&) now reproduces 1654/1654 on all three historical compiler variants. Exact runtime If scope/early return and genuine Do expression pointer reference return owner recover argument scheduling and both stack slots. Retain prior partial/diagnostic recipes as research history. See docs/2026-11-30-assemble-stmt-exact.md and tmp/vuc-agent84/. CheckActualParamList is now exact (2510/2510 on all three compiler variants): genuine CheckEqual return-value lifetime, implicit Type copy and formatter return contract. See docs/2026-11-30-check-actual-param-list-exact.md and tmp/vuc-agent85/. Next nearest strict partial is ExportSymbols at 567/4583. The Type/list ownership follow-up preserves a 4609-byte diagnostic (3474 mapped non-padding bytes, 258 relocations, 28/28 Type table) on all three historical compilers. Restore the original invalid-extension error flag; focus on the list receiver, scoped declaration and file-buffer address lifetime. See docs/2026-11-30-export-symbols-type-list-owner.md and tmp/vuc-agent86/. The next round also preserves 4641-byte declaration-reference (3517 mapped) and 4557-byte variable-lifetime (3156 mapped, original frame, 297/300 prefix and 55-byte shifted dispatch) diagnostics on all three compilers. Focus on the actual list receiver and function-node lifetime in the 4557 seed. See docs/2026-11-30-export-symbols-declaration-lifetimes.md and tmp/vuc-agent87/.

The latest unresolved-frontier round independently verified 284 consecutive
bytes of AddFloat4Members, including all ten prefix relocations, on both
configured snapshots. Its 4305-byte candidate differs from the original
4538-byte extent; this diagnostic prefix earns no inventory credit. See
2026-11-28-unresolved-prefix-verification.md for the first divergence and
482-trial ledger.
The subsequent statement-checker round verified 3121 complete instruction
bytes at original offsets on both snapshots (longest range 668 bytes),
with the nonmatching switch dispatch excluded. Two jump destinations
remain one byte early, so this is diagnostic only. See
2026-11-28-statement-checker-region-verification.md (331 trials).
The period compiler recovery/control round reproduced the same checker
result with archived Debian GCC 3.3.3/GAS 2.14.90.0.7, but no new accepted
function (688 records). The oracle guest restart cleared the configured
snapshots from /tmp; the recovered period driver now lives persistently
at `$HOME/revcl-toolchain/period/g++-period` inside the guest. See
2026-11-28-period-toolchain-unresolved-controls.md.
The next round (833 records) verified a 204-byte Float4 cleanup block
and all 17 statement-checker LSDA landing offsets in their respective
baseline candidates. A different checker case order matches all ten
switch offsets at 6121 bytes but scores worse in actual instructions;
none passes both the original extent and table gates. See
2026-11-28-unresolved-exception-layout.md. No inventory change.
The latest round (570 trials) verifies 112/112 bytes of operator arrays
associated with Check(ASTExpr*) on the archived period compiler, including
12 name pointer relocations. Use `scripts/verify_checker_tables.py` and
`config/checker_operator_data_verification.json`; see
2026-11-28-checker-operator-data.md. This is data-only evidence, not a
function-body partial. Six unresolved functions remain.
A subsequent instruction-region verifier distinguishes the known operator
arrays from strings and authenticates 465 complete matching bytes of the
existing Check(ASTExpr*) candidate (1154 relocations; both dispatch
instructions excluded). Both Dec06 and Jan25 configured snapshots have been rebuilt in
persistent guest HOME and reproduce the identical region record. See 2026-11-28-checker-instruction-regions.md.
No new protected function; all six remain unresolved.
The next checker source probe, CheckASTExprOperatorClassOwnerNov28.cpp,
recovers names-first operator table order and improves the independently
verified complete instruction regions from 465 to 469 bytes. All three
historical compilers reproduce the same results. Use the explicit
`--variant class-owner` diagnostic option; see
2026-11-28-checker-class-owner.md. Both dispatch tables remain unresolved.
The original class helper frame destination is -0x108 vs -0x118 in the
new owner; investigate actual shared Type temporary lifetimes.
Parser-focused reconstruction recovered a substantially better source
owner: ScriptGrammarEarlyReductionOwnerNov28.y and
ScriptParserEarlyReductionNodesNov28.h. 51/90 correct dispatch destinations
(previously 2), 2493 complete instruction bytes authenticated (previous
904), extent 14858 vs 14922. All three historical compilers reproduce the
new record; see 2026-11-28-parser-early-reduction-owner.md and
verify_script_parser_regions.py. First remaining sequential discrepancy
is rule 52 multiplication assignment (-10-byte block), then increment/
decrement and declarations. No protected partial yet.
Parser declaration owner (ScriptGrammarDeclarationOwnerNov28.y /
ScriptParserDeclarationOwnerNov28.h) improves independently authenticated
regions to 3738 bytes, dispatch destinations to 59/90, and restores the
14922-byte original extent. All three compilers reproduce the same record.
Use verify_script_parser_regions.py --variant declaration-owner; see
2026-11-28-parser-declaration-owner.md. Rule 52 still begins the sequential
displacement (-10 bytes); rule 88 now has the original 990-byte span.
No protected partial promotion yet.
Translate(ASTLValExpr*, unsigned, int, const Type*) is exact (1351/1351)
on both snapshots, with 72 relocations and 20 shared literal bytes. The
reference-taking result constructors and by-value inline factories match
when the lvalue translator is placed between the expression and module
translators. See 2026-11-27-lvalue-translator-exact.md.
Bind(ASTLValExpr*, SymbolTable&) is exact (911/911) on both configured
snapshots using the invalid case -1 sharing the switch default exit.
See 2026-11-27-lvalue-binder-exact.md.
Canonize_Reduce is now exact (955/955); see 2026-11-27-expression-reducer-exact.md.
BindInlineAsm now matches 430/450 on both configured snapshots. The
shared scanner context, explicit mnemonic-loop test, and direct
AsmVariable temporary passed to push_back recover all but the lookup
argument scheduling. See 2026-11-27-inline-scanner-430.md.
Canonize_FoldExpr improves to 226/410 using the compound operand checks
with register renaming disabled on both configured snapshots (224/410
on the archived period compiler). See 2026-11-28-fold-register-rename-control.md;
the scanner remains 430/450.
Bind(ASTDecl*, SymbolTable&) is now exact (2726/2726) with 142 relocations,
119 shared literal bytes and 88 shared jump-table bytes. The recovered
owner contains Bind(ASTFunCall*), Bind(ASTStmt*), Bind(ASTExpr*) and
provisional Bind(ASTLValExpr*) before the declaration binder, in original
address order. See 2026-11-27-declaration-binder-exact.md.
TranslateCallInfo(ASTFunCall*) is now exact (644/644, six relocations)
on both snapshots in the shared translator owner. The direct-return nested
RegisterMask helper and default list constructor order length, capacity,
entries close the previous 144/644 checkpoint. See
2026-11-27-callinfo-shared-translator.md.
Translate(ASTExpr*) is now exact (2501/2501, 104 relocations, 2 literal
bytes and 44 switch-table bytes) on both GCC snapshots. The actual inline
TranslateUnary helper returns each operator directly, restoring the normal
UnOp_Data member initializer list. See 2026-11-27-expression-translator-exact.md.
Translate_Translate(ASTModule*) is now exact (673/673, 10 relocations)
on both snapshots in the combined expression and exact statement owner.
The preceding Translate(ASTExpr*) checkpoint improved to 2471/2501, with all remaining
30 differing bytes contiguous at +0x35c..0x379. See
2026-11-27-module-translator-exact.md.
Translate(ASTStmt*) is now exact (3749/3749, 168 relocations, 17 literal
bytes and 44 switch-table bytes) on both GCC snapshots. The actual source-line
reference factories and compound return sequence factory recover the missing
stack slot and allocation scheduling. See 2026-11-27-statement-translator-exact.md.
The preceding Translate(ASTExpr*) checkpoint matched 2465/2501 (formerly 2335). The exact
statement owner's list copy contract and unary operand ownership recover
130 bytes; 36 remain only at +0x35b..0x398. See
2026-11-27-expression-translator-shared-list.md.
Type vector insertion is now exact (525/525, 9 relocations) on both GCC
snapshots in the real semantic checker context. Cross-scoring neighboring
functions from archived trial objects also recovered 278 statement translator
bytes; see 2026-11-27-statement-translator-module-owner.md.
TranslateCallInfo(ASTFunCall*) improved from 76/644 to 144/644 on both
configured snapshots, with six authenticated relocations. The original
float4 mask 15 is for non-array types; use the new boolean-format
list and std::vector<Type> owner. See 2026-11-27-callinfo-boolean-owner.md.
A subsequent 735-record near-exact control round found no new accepted
bytes; see 2026-11-27-near-exact-owner-controls.md. ParseFile first differs
at +0x50f in cleanup; avoid replaying the tested enum, typed guard,
inline-policy and shared translator ownership grids.
script_error(const char*) is exact (161/161, 15 relocations, 284 literal
bytes) with the full compiler pipeline owner on both configured snapshots.
See 2026-11-26-script-error-full-compiler-owner.md.
TranslateFrag(ASTDecl*) now has a protected 2655/2659 checkpoint with
archived Debian GCC automatic inlining and genuine neighboring translator
ownership, matching both rebuilt GAS-configured snapshots. Parameter-name
iteration, function-name reference and result lifetime reduce the difference
to four cleanup-register encoding bytes (+0x194, +0x197, +0xa2a, +0xa2d).
All 98 relocations, 39 literal bytes and 128 shared jump-table bytes verify.
The old 2545/2659 probe remains available. Translate(ASTDecl*) retains
1164/1170 in this context; the lvalue translator is still incomplete.
See 2026-11-27-fragment-translator-archive-context.md.
AsmOutput_Emit is exact (2168/2168), with 128 relocations and 412 literal bytes,
on both GAS-configured snapshots. Retaining the neighboring printer's strstr
result pointers recovers the last eight bytes. The printer itself retains
its independently protected 347/382 checkpoint. Bind(ASTLValExpr*, SymbolTable&)
now matches 461/911 on both legacy snapshots. See
2026-11-26-asmoutput-emit-exact.md.
TryOpenFile(const char*) is now exact (754/754, 44 relocations) on both
configured snapshots, immediately following the real recovered declaration
binder owner. See 2026-11-27-tryopen-exact.md.
The entire executable is not yet linked or verified. Recompute metrics
from the current manifests rather than assuming this dated count.

Prioritize the remaining unresolved application functions for new authenticated
partials before repeating near-exact register-only controls.
When the user requests byte-exact functions, prioritize closure of near-exact partials; otherwise prioritize the unresolved queue.
The general expression assembler now has a protected 660/7990 checkpoint
(436 relocations, 410 literal bytes) on both configured GCC snapshots; see
2026-11-26-assemble-general-partial.md. Do not optimize it until the unresolved
queue is empty.
ExportSymbols now has a protected 567/4583 partial, including its exact
type-name pointer table. Check(ASTLValExpr*) now has a protected 203/5174
partial with 308 relocations, 204 literal bytes, and the same checked
28-byte table. See the November 26 unresolved-frontier notes. Six additional
unresolved source models are retained without manifest acceptance, including
AssembleBinOpInt; use their recorded negative controls rather than repeating
the same source-shape grids.
Use targeted source and genuine neighboring translation-unit ownership.
All six zero-st_size runtime functions are verified exact using pinned archived
CRT objects and the GCC-generated PIC thunk. See
`vuc/docs/2026-11-26-runtime-recovery.md`. Keep them separate from the source
manifest suites; retain raw ELF metadata and never count alignment padding.
The four remaining strict partials and five regional experiments are the priority. The statement assembler is now exact; see
`vuc/docs/2026-11-30-assemble-stmt-exact.md`.

Use genuine historical C++03 source, real class layouts and template/source
unit ownership. No inline ASM, binary patching, artificial padding,
forced registers or relaxed comparator checks. Reproduce every original
instruction byte and authenticate relocations and referenced data.

The Linux Lima guest `revcl-oracle` has two GCC 3.3.3 snapshots configured
against GAS 2.15:
- `/tmp/vuc-gcc333-jan25-gas215-configured/g++-jan25-gas215-configured`
- `/tmp/vuc-gcc333-dec06-gas215-configured/g++-dec06-gas215-configured`

Original Debian January 25 GCC 3.3.3-0pre3 is now recovered, including its
cc1plus, driver and 186 verified C++ headers. See
`vuc/docs/2026-11-26-debian-0pre3-recovery.md` and the range extractor
`vuc/scripts/recover_debian_0pre3.py`. Guest controls are
`/tmp/vuc-debian-0pre3/g++-0pre3` and
`/tmp/vuc-debian-0pre3/g++-original-headers`. The original frontend with
compatibility headers reproduces all 41 configured exact and 26 partial
checkpoints; no new exact function. Do not silently substitute the archived
frontend for legacy unmerged literal recipes. The December build is still
only a reconstructed upstream snapshot.

Retain the older `/tmp/vuc-binutils215/g++-jan25-as215` wrapper for the
legacy regression suite. Use the README's combined reproduction procedure.
Do not compile a combined list under one compiler recipe or double-count
historical partials promoted by the configured compiler.

Prioritize unresolved entries in the generated report, not the closest existing partials.
Avoid replaying exhausted equivalent expressions; try authentic source
unit context and new function families, and preserve verified partial gains.

After every verified improvement:
1. Update the appropriate exact or partial manifest and protected checkpoint.
2. Run its regression suite and the Python/native tests.
3. Regenerate `config/function_status.tsv` and
   `docs/FUNCTION_BYTE_MATCH_STATUS.md` using both compiler-specific reports.
4. Update the current README status and dated research notes; preserve
   historical notes as dated evidence.
5. Commit locally, with exact and partial statistics distinguished from
   whole-ELF equality.

Near-exact stream cleanup follow-up: see `vuc/docs/2026-11-25-near-exact-stream-cleanup-controls.md` for stopped negative-control experiments; do not repeat the same helper and header-order grids. No score changes.

Type stream and BindInlineAsm follow-up: see `vuc/docs/2026-11-25-type-stream-scanner-controls.md`. No score changes; avoid repeating the constructor and scanner spelling grids.

Type vector Binder context: see `vuc/docs/2026-11-25-type-vector-binder-context.md`. Both GCC snapshots reproduce 516/525 and exact 79/86-byte iterator-copy siblings.

Historical Type vector final register controls: see `vuc/docs/2026-11-25-type-vector-final-register-controls.md`. Superseded by the exact checker-owner result. Original import caller before explicit instantiation can eliminate the original exception path; do not accept shorter candidates. Switch to a different existing partial before further register-only sweeps.

yyFlexLexer::yylex is now byte-exact (1698/1698) on both GAS-configured GCC snapshots, with 55 relocations, 115 literal bytes and all 65 switch destinations (260 bytes). The genuine yy_try_NUL_trans definition before yylex and -ffunction-sections recover the final five register bytes; the neighbor remains 161/161 exact. See `vuc/docs/2026-11-26-yylex-lexeme-ownership.md`. Move to another incomplete function.

Previously unresolved CheckActualParamList now has a protected 896/2510 checkpoint on both GCC snapshots, 167 relocations and 144 literal bytes. The new reference-lifetime hypothesis binds the return of `Check` to a const reference, preserving the existing Type copy-constructor model; see `vuc/docs/2026-11-28-parameter-checker-type-reference.md`. The recovered by-value Type stream formatter is also useful for Check(ASTExpr*) and Check(ASTStmt*) diagnostics.

Previously unresolved Translate(ASTExpr*,unsigned,int) now matches 2335/2501 on both historical GCC snapshots (104 relocations, 2 literal bytes, all 11 switch destinations). See `vuc/docs/2026-11-25-translate-ast-expr.md`. Use the recovered unary dispatch, legacy list-copy and callee traversal context for further closure.

Previously unresolved TranslateFrag(ASTDecl*) now matches 2096/2659 on both historical GCC snapshots (98 relocations, 11 literal bytes, all five switch destinations). See `vuc/docs/2026-11-25-translate-frag-decl.md`. Reuse the raw-storage ASTNodeList and append/accessor ownership for the remaining translation bodies.

Translate(ASTDecl*) now matches 1164/1170 on both historical GCC snapshots (61 relocations, two literal bytes, all five switch destinations). See `vuc/docs/2026-11-25-translate-ast-decl-near-exact.md`. Reuse the by-value Type accessor, register-name pointer and inline generated-register helper; the remaining six bytes are register encodings at offsets 366, 369, 879, 886, 1154 and 1157. See `vuc/docs/2026-11-25-translate-ast-decl-register-frontier.md` for the 598 negative declaration controls and 48 fragment controls. Neighboring translation bodies, case order, branch likelihoods and register-accessor helpers did not improve the checkpoint; investigate distinct RTL liveness or switch to a different target.

Diagnostic/host-width follow-up: see `vuc/docs/2026-11-25-diagnostic-host-width-controls.md`. Another 107 diagnostic flag combinations and 143 declaration stack-contract cases produced no gains. A separate ELF32-host build of January GCC 3.3.3 with GAS 2.15 reproduced all 24 active partial checkpoints, with no new exact functions. Do not repeat host-width or these flag/stack-contract controls without new evidence. Move to a structurally different source family.

Bind(ASTStmt*, SymbolTable&) now has a protected 3095/3119 checkpoint on both configured GCC snapshots, with 180 relocations, 29 literal bytes and 44 jump-table bytes. GNU Bison 1.35 regenerates all 4247 numeric parser table bytes and 82 symbol names from the recovered grammar; script_parse remains unresolved until semantic actions and its function body are recovered. See vuc/docs/2026-11-26-bind-stmt-and-parser-grammar.md.

Earlier, Bind(ASTDecl*, SymbolTable&) had a protected 2508/2726 checkpoint with 142 relocations, 42 literal bytes and all five jump destinations on both GCC snapshots. An explicit Type copy for the return register symbol reproduces the original extent. Continue with the unresolved functions rather than near-exact controls.

Bind(MLGameString&, SymbolTable&) is now protected at 2337/2691 (93 relocations, 51 literal bytes). See vuc/docs/2026-11-26-import-binder.md. Prioritize still unresolved functions.

Unresolved frontier follow-up: CheckASTStmtMergeOwnerNov26.cpp has original
6119-byte extent but five unequal jump destinations; AssembleBinOpFloat4SemanticOwnerNov26.cpp
has 9255-byte extent with -falign-jumps=8 against 9258. See the final section
of vuc/docs/2026-11-26-unresolved-frontier.md for semantic corrections and
exhausted ownership controls. Neither is an authenticated partial.

Script parser semantic frontier: all 89 productions now have provisional
C++03 semantic actions in ScriptGrammarSemanticNov26.y and its companion
ScriptParserSemanticNodesNov26.h. Both configured compilers generate 14685
bytes against 14922. All existing numeric grammar data remain verified.
Run vuc/scripts/probe_script_parser_semantics.py with each configured
compiler. Investigate real ASTFuncDecl layout, list ownership, exception
cleanup and reduction dispatch, not arbitrary extent padding. See
vuc/docs/2026-11-26-script-parser-semantic-frontier.md. No instruction credit
has been added.

AssembleExprReg is now byte-exact (1315/1315, 61 relocations, 500 unit literal bytes). Preserve the earlier partial/diagnostic recipes as research history; the combined recovered owner is match-only, and the general Assemble neighbor retains its own partial recipe. See vuc/docs/2026-11-30-assemble-expr-reg-exact.md.

Expression-checker frontier: CheckASTExprFreshNov26.cpp now reconstructs
the five expression categories and compiles to 19027/19262 bytes on both
historical compilers. The independent probe_check_expr_semantics.py
verifies 112 exact operator-table data bytes (including 12 name
relocations); this is NOT instruction credit. See
vuc/docs/2026-11-26-check-expr-semantic-frontier.md. All eight unresolved
functions have provisional bodies. Prioritize the true diagnostic-tail
and Type return-lifetime differences, not repeated extent-only sweeps.

Statement checker result ownership follow-up: CheckASTStmtResultOwnerNov26.cpp
compiles to 6103/6119 on both snapshots; 8/10 switch destinations agree,
the other two are each one byte early. The block/return capacity stores
and final scope-exit/exception cleanup are the remaining layout clues.
See the final section of 2026-11-26-check-expr-semantic-frontier.md.

AssembleAssign now has a protected 254/5110 checkpoint (214 relocations, 216 literal bytes) on both configured GCC snapshots. See vuc/docs/2026-11-26-assemble-assign-partial.md. Prioritize the seven remaining unresolved symbols.

The integer binary assembler now has a 7587/7588-byte provisional
candidate, `AssembleBinOpIntMnemonicValueNov26.cpp`, on both configured
GCC snapshots with `-O2 -frename-registers -falign-jumps=4`. This is not
an authenticated partial. See
`vuc/docs/2026-11-26-integer-mnemonic-frontier.md` for negative controls;
focus on real shared emission results and pattern lifetimes rather than
repeating those grids.

Historical Translate(ASTStmt*) 3275/3749 checkpoint with 168 relocations, 17 referenced literal bytes and all 44 jump-table bytes. Superseded by the exact source-line and return factory reconstruction. The shared ASTNodeList/module translator context recovered another 278 bytes, independently verified with both historical compilers. See vuc/docs/2026-11-27-statement-translator-module-owner.md. Prioritize the six remaining unresolved symbols.

Check(ASTStmt*) now also has an original-length 6119-byte candidate with
eight of ten switch destinations agreeing on both configured GCC snapshots:
CheckASTStmtDispatchOwnerNov26.cpp. Two targets remain one byte early;
do not add it to the partial manifest. See the dispatch frontier note.

Expression checker checked-value frontier: CheckASTExprCheckedValueNov26.cpp
returns the checked Type and shares the invalid-expression exit. Both
configured GCC snapshots emit 19297/19262 bytes, reproduce all 12 endl
and 156 C-string diagnostic calls, and verify the previously counted
112 operator-table bytes. Two of eleven switch destinations now agree.
No new partial is authenticated. See
vuc/docs/2026-11-26-expression-checker-checked-value.md for the new
negative-control families; do not repeat them without fresh evidence.

Ownership-control follow-up: see
`vuc/docs/2026-11-26-unresolved-ownership-controls.md` for 154 completed
negative trials on the member initializer, statement checker and float4
assembler. The six unresolved symbols remain the priority. No new byte
credit; avoid repeating the same constructor and case-ownership controls.

Predicate/growth/host-width follow-up:
`vuc/docs/2026-11-26-unresolved-predicate-growth-controls.md` records 278
completed negative trials, including real branch-probability, CSE,
copy-elision and independent 32-bit-host/compiler controls. The 6119-byte
statement checker still has two one-byte-early dispatch entries. The
assignment Type address/store ordering and diagnostic-tail register
allocation are the next evidence-driven areas. The parser's unidentified
40-byte ASTFuncDecl allocation must not be solved with padding. No new
byte credit; six unresolved symbols remain.

Parser reduction ownership follow-up: `script_parse` now emits exactly
14922 bytes on both historical snapshots, with 16 original delete calls
and 78 AST allocation calls. The new `ScriptGrammarReductionOwnerNov26.y`
and `ScriptParserReductionNodesNov26.h` are reproducible via
`probe_script_parser_semantics.py --reduction-owner`. Only 2/90 switch
destinations agree, so no protected partial or new byte credit. The next
semantic targets are the rule 88 argument evaluation order and early
reduction block lengths, plus the unidentified ASTFuncDecl word. See
`vuc/docs/2026-11-26-parser-reduction-owner.md` for 166 recorded attempts
(154 successful compiles); do not repeat the same grids.

Exact closure update: Bind(ASTStmt*, SymbolTable&) is now 3119/3119,
180 relocations, 29 literal bytes and 44 switch-table bytes. The exact
source uses the recovered nonconst reference-returning operator[] and
Size() const for diagnostic stack access. The same technique gives
Bind(ASTDecl*, SymbolTable&) 2544/2726 (36 additional verified bytes),
subsequently improved to 2700/2726 by the shared FindOrCreate helper,
direct duplicate-path return, and retained const name reference. The full
neighboring binder owner then closed all remaining 26 bytes.
See `vuc/docs/2026-11-27-parameter-and-binder-factories.md` for both latest checkpoints.
See `vuc/docs/2026-11-26-statement-binder-exact.md`. The previous six
unresolved functions remain; pursue exact partial closure when requested.

Period libc follow-up: the archived libc6-dev 2.3.2.ds1-11 package's 368
C headers are checksum-verified; recover_debian_0pre3.py now supports
--libc-headers. All 26 GAS-configured partials reproduced with these
headers, no regressions. Original g++ driver/specs also retain 1164/1170
on declaration translation. See
vuc/docs/2026-11-26-period-libc-and-source-controls.md for 610 recorded
negative attempts. No new exact functions or partial byte credit. Avoid
repeating the unchanged ownership and compiler control grids.

Declaration translator peephole-context follow-up: see `vuc/docs/2026-11-27-declaration-translator-peephole-context.md`. Full real predecessor context changes the allocation pair but lowers the score to 1133; omission of the provisional lvalue body retains 1164/1170. The remaining three pairs appear coupled through the block-55 diagnostic-stack cleanup renaming choice and the shared GCSE/PRE pseudo 357. Do not replay the same predecessor, stack alias or equivalent Pop spelling grids without new evidence.

Unresolved shared-owner follow-up: see
`vuc/docs/2026-11-27-unresolved-shared-owner-followup.md` for 208 recorded
trials with no new authenticated byte credit. The statement checker
block-case capacity store in BB245 changes ECX to EAX rather than EDX,
shortening the original absolute store by one byte. Real predecessor
and case-order controls retain the two incorrect switch targets.
Float4 member normalization loses conditional control during early CSE,
not post-reload. Integer assembler has redundant copy and emission calls;
recover the real comparison/equality shared tails. Do not replay the
same ownership grids without new evidence.

TryOpenFile closure: the full recovered binder owner immediately before the
unchanged ifstream predicate closes all 38 residual bytes. See
`vuc/docs/2026-11-27-tryopen-exact.md` for the BB17 peephole scratch-register
and renamer evidence plus the earlier negative-control ledger. Both exact
suites pass 49/49 and both configured partial suites pass 19/19. Apply this
real predecessor-context approach to other stream owners, especially
ParseFile, rather than replaying cosmetic source grids.

Compilation-unit-first follow-up: `vuc/probes/units/Binder.cpp` now preserves
13 exact functions in one compiled object and improves import binding from
2337 to 2405/2691 (93 relocations, 323 literal bytes). Both configured snapshots
pass the new 19-member `vuc/config/units/Binder.json` coexistence gate; the
4-member compiler-unit gate also passes. See
`vuc/docs/2026-11-27-compilation-unit-coexistence.md` and use
`vuc/scripts/match_unit.py` to guard shared-owner progress. These are
experimental owners, not link-ready replacements. Prioritize reconciling real
class definitions, generated templates, startup/shutdown and code order
under one recipe per original translation unit. Keep all independent exact
and stronger partial manifests until coexistence is established. Final
acceptance is original whole-ELF SHA-256 and byte equality, with no assembly
or copied machine code. Exact count unchanged; partial inventory is now
15558/45557 bytes.

Historical link priority: read `vuc/docs/2026-11-27-vcl-style-whole-elf-reconstruction.md`. VUC must remain unstripped. The period glibc CRT objects have been extracted from the authenticated Knoppix archive into `tmp/knoppix-vuc-runtime` and their DWARF provenance matches the original. Recover the remaining period link inputs, reconcile authentic units, and use the default linker script first. Track unwind/exception tables and other compiler/linker-generated metadata separately from named functions. Final SHA-only gate: `cmake -DREVCL_BINARY=/path/to/rebuilt/vuc -P cmake/VerifyVucSha.cmake`.

Period linker milestone: `vuc/config/period_link_inputs.json` pins 17 actual archived link inputs. `recover_period_link_inputs.py`, `link_period_objects.sh`, and `audit_period_link.py` reproduce an independent ordinary unstripped link, all eight genuine CRT/CSU bodies (398 bytes), all 81 original versioned dynamic-symbol sizes/types, and original CRT DWARF section extents. See `vuc/docs/2026-11-27-period-link-toolchain.md`. The original archived compiler and GNU AS 2.14.90.0.7 pass both existing coexistence gates; the old loader fails a modern guest sysinfo DSO assertion. Do not count the fixture as VUC or link LibcCsu.c along with actual libc_nonshared.a. Next consolidate application units and package a hermetic ordered historical CMake build.

Use the actual archived Debian GCC 3.3.3-0pre3 frontend with
`-O2 -frename-registers -finline-functions` for full source units.
AsmOutput now passes all ten bodies and all 55 padding bytes in a contiguous
3119-byte text extent. See `vuc/docs/2026-11-27-asmoutput-full-unit-exact.md`.
The new archived exact suite is separate from rebuilt compatibility suites.

ParseFile is now 2059/2059 using the archival compiler, automatic inlining,
and the full original-order vuc_compiler application owner including the
provisional ExportSymbols. See vuc/docs/2026-11-27-parsefile-archived-exact.md.

ListFile::Generate is now 1206/1206 with archived GCC automatic inlining
in the existing ListFileRecoveredOwner.cpp. All ten bodies coexist,
including the two authentic weak STL helpers. See
vuc/docs/2026-11-27-listfile-archived-exact.md.

SymbolTable scope vector insertion is now 746/746 with the archived GCC
common recipe and natural FindCopy template instantiation. The ten original
SymbolTable bodies coexist with matching emitted code section order. See
vuc/docs/2026-11-27-symboltable-archived-exact.md.

Hash-copy follow-up: `HashCopyListOwnerNov27.cpp` reconstructs genuine
linked-list ownership and node publication, raising 0x0804f420 from 80
to 163/166 bytes with all four relocations. The two configured snapshots
pass 20/20 partial checkpoints (14183/43531 bytes); the older legacy
checkpoint remains protected. See
`vuc/docs/2026-11-27-hash-copy-list-owner.md`. Remaining offsets 94, 99,
111 reflect a single source-pointer/value register swap. Do not repeat
the same constructor/argument-order grids without new lifetime evidence.

Hash-copy closure: `vuc/src/HashCopyRecoveredOwner.cpp` now matches all 166
bytes at 0x0804f420 with four authenticated relocations on both archived
assembler configurations and both rebuilt GAS-configured snapshots.
Assigning the value before publishing the new node resolves the final
three register-encoding mismatches. See `vuc/docs/2026-11-27-hash-copy-exact.md`.
Retain the earlier independent partial checkpoints. Next closest function
is TranslateFrag(ASTDecl*) at 2655/2659.

Fragment closure: `vuc/src/TranslateFragmentRecoveredOwner.cpp` is now
2659/2659 with 98 relocations, 39 literal bytes, and 128 shared jump-table
bytes on all four historical configurations. Case 2 ends the scope before
its break rather than returning inside it. See
`vuc/docs/2026-11-27-fragment-translator-exact.md`. The previous checkpoint
remains protected; the lvalue translator and shared ABI remain provisional.
Next closest target: Translate(ASTDecl*) at 1164/1170.

Declaration closure: the same TranslateFragmentRecoveredOwner.cpp owner now
produces 1170/1170 for Translate(ASTDecl*) alongside 2659/2659 for
TranslateFrag(ASTDecl*) on all four historical configurations. Case 1
ends the guard scope before the no-initializer break. Eight bodies coexist
in config/units/Translate.json. See docs/2026-11-27-declaration-translator-exact.md.
Next closest target: Type stream input at 264/369.

Type stream input closure: TypeStreamInputRecoveredOwner.cpp produces
369/369 plus the 28-byte local type-name pointer table. Genuine SetKind
returning Type& and std::atoi from the period libc headers recover the
construction and array-parser schedule. The old host-libc archive wrapper
now fails this new gate (external atoi); use g++-period or g++-period-libc
with pinned historical headers. See docs/2026-11-27-type-stream-input-exact.md.

Function-call assembly closure: AssembleFunCallRecoveredOwner.cpp matches
919/919 with 28 relocations and 11 literal bytes on both archived frontend
recipes. Reuse the recovered ASTNodeList Resize/Add contract, capture the
parameter mask before GenTmp, and retain the genuine iostream context.
Rebuilt Jan25/Dec06 frontends score 854/919. See
docs/2026-11-27-function-call-assembler-exact.md.

Import binder closure: BinderRecoveredOwner.cpp matches 2691/2691 with
94 relocations, 323 shared literal bytes. Separate the missing-module
diagnostic into two stream expressions and declare the 1024-byte
register-name buffer in its true variable-import scope after Type parsing.
All four historical compiler recipes preserve all 19 Binder coexistence
floors. See docs/2026-11-27-import-binder-exact.md.

ParseArguments closure: ParseArgumentsRecoveredOwner.cpp matches 777/777
with 50 relocations and 413 literal bytes on both archived frontend
recipes. Remove the branch hint, compare argc > options + 3, and reload
argv[options+1] for the implicit output. Full 911-byte text layout
(including 21 alignment bytes), and all three 256-byte data buffers
are verified. Rebuilt snapshots still emit a different extent. See
docs/2026-11-27-parsearguments-exact.md.
