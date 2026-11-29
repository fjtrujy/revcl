# Expression checker shared Type Merge

The arithmetic branch now uses the member Type::Merge recovered in the
near-exact statement checker, rather than a separate value-returning
constructor helper. The local merged Type is assigned to the operand type.

Both configured historical GCC builds independently reproduce 2673/19262
complete matching instruction bytes (+184 over 2489), with 1144 authenticated
instruction relocations. Candidate extent is 18520 (742 short of original).
The prior 2201-byte original-near-extent candidate remains available.
The original operator tables and verification rules are unchanged; this is
a provisional regional result, not exact or semantic acceptance.

Selected regional coverage: 8814/55568.
