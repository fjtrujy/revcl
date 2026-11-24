# Function-call printer: source-unit context and exact accessor

A scan of retained objects found the original non-relocation instruction
sequence in the expression-printer experiment i0-a2-p1-s2. The mixed
legacy .rodata section contained the unfinished sibling's switch table,
so it was not accepted on that evidence. Recompiling the same source
with the properly GAS-configured historical GCC separates the string
literals. The strict verifier authenticates the complete referenced
string section (14 bytes, including the expression printer's strings),
all seven relocations and all 98 instruction bytes at 0x0805b770.
The RTTI-confirmed ASTFunCall inheritance variant i1-a2-p1-s2 also
reproduces the result. The real GetArguments accessor and the neighboring
expression printer are retained in PrintASTFunCall.cpp. Only the
function-call printer is accepted; its expression neighbor is not.
The existing Printer.cpp owner remains for legacy exact UglyPrint
reproduction. This remains a compilable object inventory, not a linkable
complete executable.

Flags: -O2 -frename-registers -finline-functions.
Both configured historical GCC snapshots pass 9/9 exact identities
(2311/2311 bytes). The total across the disjoint suites is 223 functions,
21622 bytes. Native compilation and 14/14 CTest tests passed.
