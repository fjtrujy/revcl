# Import binder reconstruction

Previously unresolved Bind(MLGameString&, SymbolTable&) at 0x0804cd30,
2691 bytes. Reconstructed source BindImportFreshNov26.cpp uses genuine
ifstream lifetime, relative and local .vum lookup, variable and function
symbol construction, Type stream extraction, vector parameter copies, and
return type assignment. The original uses a nontrivial Type copy and a
separate parameter-vector copy constructor for function entries.
The first compiled source has the full original extent. Both configured
GCC 3.3.3 snapshots authenticate 2337/2691 original-offset instruction bytes,
93 relocations and 51 literal bytes. No whole-executable equality is claimed.
