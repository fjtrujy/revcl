# Parameter checker: returned Type reference lifetime

`CheckActualParamList` (0x08061a20) now matches 895 of 2510 original-offset instruction bytes, versus 758 previously. Both configured historical GCC snapshots independently reproduce this result with 167 authenticated relocations and 144 verified literal bytes. This is a partial checkpoint, not an exact closure.

The candidate is `vuc/probes/CheckActualParamListTypeReferenceNov28.cpp`, selected with `vuc/config/check_actual_param_list_type_reference_partial_nov28.json` and `-O2 -frename-registers`. Relative to the prior candidate it changes only the lifetime of the return from `Check(args[i])`: it binds `const Type &actual` rather than initializing a local `Type` copy. The user-defined Type copy-constructor hypothesis and by-value stream formatter remain intact. This is a source-lifetime hypothesis, not proof of original C++ spelling.

Related controls in `tmp/vuc-agent55/` explored assignment, comparison, argument selection and loop bound ownership, and the actual parameter checker as a predecessor to the statement checker. The latter remains unresolved: even the equal-dispatch-offset variant has a different extent. Scanner reset forms, real lookup and vector contracts, helper argument ordering, and historical compiler flags did not improve the 430/450 scanner checkpoint. Fold control flow and shared pointer lifetime trials did not produce an exact closure.

The protected inventory contains 283 exact bodies (277 reconstructed and six independently verified runtime bodies) and nine partial bodies totaling 3488/29196 bytes. The entire VUC executable is still unavailable as a verified reconstructed ELF. No matcher rules were changed.
