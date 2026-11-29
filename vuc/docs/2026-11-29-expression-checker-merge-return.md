# Expression checker Merge reference return

The shared Type::Merge member now returns Type& and the arithmetic operand
type is assigned from that reference. Both configured historical GCC builds
reproduce 2695/19262 matching complete instruction bytes (+22), with 1144
authenticated instruction relocations and unchanged candidate extent 18520.
Earlier variants remain tracked. The verification rules and original
operator tables are unchanged. This is regional evidence, not acceptance
of the full function or its semantics.

Selected regional coverage: 8836/55568.
