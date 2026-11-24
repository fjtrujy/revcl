# GetNextWord exact and list-reference follow-up

GetNextWord at 0x080511e0 is now 135/135 bytes with five authenticated
relocations to the three original global objects. The previous 133/135
candidate used nested signed comparisons. The original two-byte difference
disappears when whitespace dispatch is expressed as a switch with explicit
NUL handling alongside the default non-whitespace exit. The plain switch
without the NUL case is 138 bytes; the nested conditional remains 133/135.
The accepted code is in the real InlineAsmUnit.cpp owner. It uses ordinary
-O2 -frename-registers and both configured historical GCC snapshots.
The previously accepted 444-byte vector insertion and 31-byte startup
callback were independently recompiled under the legacy compiler and
remain exact. The old scanner's separate partial checkpoint is promoted
out of the configured partial suite; the legacy checkpoint is preserved.

The expression-list translator now matches 246/256 bytes (previously
231/256) by using a genuine reference to the input pointer. Both relocations
are authenticated. The statement-list translator now matches 116/119
(previously 60/119); the recovered Seq_Data constructor takes pointer
references, and disabling the compiler cross-jumping pass preserves the
original distinct stores. Its three relocations and actual Seq_Data
vtable identity authenticate. Three register bytes remain at offsets
59, 62 and 66. These two functions remain experimental; the selected
sources are TranslateExprListReferenceGasNov24.cpp and
TranslateStmtListReferenceGasNov24.cpp.

Reproducers: evaluate_get_next_word_explicit_delimiter_nov24.py,
evaluate_get_next_word_whitespace_switch_nov24.py,
evaluate_translate_expr_list_access_nov24.py,
evaluate_expr_list_owner_gas_nov24.py, and
evaluate_stmt_list_accessor_gas_nov24.py.
Other experiments tested the real call-metadata array Resize/Copy
implementation and corrected type-mask polarity; no exact-size candidate
was authenticated. See evaluate_call_info_resize_gas_nov24.py.

Guest result directories include /tmp/vuc-word-switch-layout-nov24,
 /tmp/vuc-expr-list-access-nov24, /tmp/vuc-expr-list-owner-gas-nov24,
 /tmp/vuc-stmt-list-accessor-gas-nov24, /tmp/vuc-stmt-list-flags-nov24,
 /tmp/vuc-stmt-list-crossjump-nov24, /tmp/vuc-stmt-list-branch-lifetime-nov24,
 /tmp/vuc-stmt-list-helper-final-nov24, and /tmp/vuc-call-info-resize-gas-nov24.
Prior fragment-list evaluator inputs are now stored as a stable source
snapshot rather than requiring Git inside the guest.

Both configured exact suites independently pass 8/8 (2213/2213 bytes).
The configured partial suite passes 7/7 (4965/5125), without regression.
The default 214 exact identities remain separate; combined exact coverage
is 222/298 and 21524 fully matched instruction bytes. The full executable
is not yet byte-exact or linked. Native CMake compilation and all 14
CTest tests passed. No assembly, byte patching, artificial padding,
register declarations or comparator changes are involved.
