# TryOpenFile lvalue binder context

The authenticated original-length `TryOpenFile(const char*)`
at 0x0804ca30 improves from 682/754 to **716/754** bytes, with all
44 relocation sites checked by both configured historical GCC snapshots
under -O2 -frename-registers -falign-jumps=8.

The newly reconstructed lvalue binder from BindASTLValAccessNov26 is
included with the genuine Binder module and Type vector owner. The
neighboring bodies retain independent acceptance status; the selected
probe TryOpenFileLValBinderOwnerNov26.cpp authenticates only the
TryOpenFile function. This is a source-context hypothesis, not proof
of the original compilation-unit boundary. The original ifstream
construction and success-first fail() predicate are unchanged.

The remaining 38 differences are at offsets:
196, 225, 272, 280, 282, 284, 285, 296, 297, 302, 303, 316,
327, 330, 332, 338, 344, 345, 360, 388, 393, 417, 423, 458,
486, 499, 510, 522, 532, 586, 598, 668, 674, 677, 679, 685,
715, 745. The constructor and file-open sequence are already exact;
the remaining differences concern stream and exception cleanup
scheduling and register selection.

## Negative controls

Completed cases are counted, including rejected wrong-size or invalid
source variants. Scratch drivers under tmp/ and raw reports in the
corresponding /tmp/vuc-...-nov26q guest directories.

| Driver | Cases | Best protected score |
| --- | ---: | --- |
| vuc_printer_genuine_align_owner_nov26q.py | 56 | Printer 347/382 |
| vuc_printer_branch_owner_nov26q.py | 9 | Printer 347/382 |
| vuc_scope_vector_real_owner_nov26q.py | 25 | Scope vector 733/746 |
| vuc_translate_decl_type_list_owners_nov26q.py | 18 | Translate declaration 1164/1170; 12 invalid nondefault constructor variants |
| vuc_type_vector_binder_new_owners_nov26q.py | 19 | Type vector 516/525 |
| vuc_tryopen_binder_new_owners_nov26q.py | 11 | TryOpenFile 716/754 |
| vuc_tryopen_lval_owner_nov26q.py | 18 | TryOpenFile 716/754 |
| vuc_tryopen_lval_ordered_nov26q.py | 5 | TryOpenFile 716/754 |

The combined binder-body trial includes one result that could not be
scored during an atomicity race while the selected config was being
updated; the successful candidate was independently recompiled from
the tracked probe on both compilers. No comparator changes, artificial
padding, forced registers or inline assembly.

No new fully exact function in this round. Combined inventory remains
255 exact source functions (44,264 bytes), six exact runtime bodies
(234 bytes), 31 authenticated partials (25,029/57,290 bytes), six
unresolved. Whole executable remains unlinked.

The full January configured partial suite passed with no regressions,
and all 225 unit tests passed. The two configured snapshots separately
verified the new tracked source. The accepted exact suites were unchanged.
