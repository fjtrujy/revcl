# November 25: forced value conversion byte-exact closure

`Value::TypeConvertForce(TypeID, Value const&, Value const&, Value&, Value&)`
at 0x0806f8b0 is now 257/257 byte-exact under both GAS-configured
historical GCC 3.3.3 snapshots using -O2 -frename-registers -falign-jumps=1.
There are no relocations or read-only literals in the body.

The shared failure exit from the desired-integer dispatch and both
operand switches raised the score from 193/257 to 251/257. Declaring
the by-value desired TypeID parameter const then reproduced the
three remaining argument-load instructions (six byte differences).
The reconstructed predecessor Value::TypeConvert also remains exact
at 220/220 in this same owner, independently under both snapshots.

The new source is match-only because it overlaps the independently
accepted ValueTypeConvert source. The legacy partial remains historical
evidence and is excluded from the combined partial inventory.
No assembly, artificial padding or matcher changes were needed.

Negative controls: authentic diagnostic-stack growth and typed scope
ownership did not improve Check(ASTDecl*) beyond 1174/1183.
Ordinary instruction indentation variants did not improve the
committed assembly-output printer or emitter checkpoints.
Actual Value copy forms, neighboring arithmetic and comparison
methods, shared inline conversions and scheduling flags did not
resolve the final six bytes; the const parameter did.

Inventory: 243 exact (31,823 instruction bytes), 28 partials
(14,650/21,082 bytes), 27 unresolved including six zero-sized symbols.
The whole executable is not yet reproduced.
