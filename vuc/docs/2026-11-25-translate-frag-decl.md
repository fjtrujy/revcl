# November 25: declaration fragment translation

TranslateFrag(ASTDecl*) at 0x0806d2c0 is promoted from unresolved
to an authenticated partial of 2096/2659 original-offset bytes.
Both GAS-configured historical GCC 3.3.3 snapshots reproduce the
score using -O2 -frename-registers: 98 relocations, 11 literal
bytes and 20 verified jump-table bytes (all five entries).

The provisional C++03 source reconstructs the constant-fragment
case, empty scoped case, group declaration translation and function
fragment construction. It recovers the return label, return register,
parameter register generation and const-name prefixing, temporary
parameter list append and final function name/body construction.
The AST and IR views remain match-only rather than a verified
runnable implementation.

The initial complete candidate was 2501 bytes. The decisive list
change is raw byte storage for both growth and copy, consistent
with the original absence of element default-constructor calls.
The constant-fragment null-initializer branch layout is also
recovered. Together these changes gave 2627 bytes and all five
original switch destinations. Using the genuine list append
operator and indexed accessors then restored the full 2659-byte
extent and 2096 matching instruction bytes. The selected source
is case 9 of /tmp/vuc-frag-decl-list-append-nov25, with its strict
manifest. No matcher changes or executable byte substitutions.

The remaining 563 mismatches include stack slot assignment,
temporary owners and parameter loop scheduling. Further work
should recover the actual common ASTNodeList implementation and
translation unit rather than repeatedly vary equivalent loops.
Final objects: /tmp/vuc-frag-decl-final-{jan25,dec06}.o.
Incomplete experimental sweeps were stopped. The working source
is vuc/probes/TranslateFragDeclAuthenticatedNov25.cpp.

Inventory: 251 exact (36,096 instruction bytes), 24 authenticated
partials (18,955/26,177), 23 unresolved including six zero-sized
symbols. Whole executable remains unreconstructed.
