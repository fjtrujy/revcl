# Instruction arena cleanup and function-call binder

Two previously near-exact functions now reproduce all original instruction
bytes with both GAS-configured historical GCC 3.3.3 snapshots.

| Function | Address | Previous | Exact | Relocations | Literal bytes |
| --- | --- | ---: | ---: | ---: | ---: |
| Instruction arena cleanup (__tcf_1) | 0x08051980 | 45 | 46 | 3 | 0 |
| Bind(ASTFunCall*, SymbolTable&) | 0x0804aad0 | 300 | 304 | 23 | 65 |

The arena cleanup uses the genuine InstructionList methods, Instruction
allocator, ToString and static arena lifetime in their recovered order.
-O2 -frename-registers -fuse-cxa-atexit -finline-functions reproduces
the original pop ecx epilogue. The same full owner without the additional
inlining option produces pop eax. The source remains match-only because
its neighboring definitions overlap already accepted source owners;
the exact original single-link translation unit is not yet established.

For the function-call binder, the real ASTNodeList operator[](int) and
Size() const accessors reproduce the original index decrement and load
rather than the folded displacement in the earlier direct-field expression.
The shared header now exposes these accessors. Ordinary
-O2 -frename-registers is sufficient; no extra neighboring definitions
are required. The selected binder source is part of the portable object
inventory. The old partial manifests are retained as historical evidence.

The exact recipes authenticate all referenced data and relocations with
the existing comparator. No compiler changes or artificial register
selection are involved.

Combined inventory: 240/298 named functions, 29,737 fully exact
instruction bytes, 20 partial functions (7,702/10,920 bytes) and
38 unresolved symbols. Whole-ELF equivalence remains unverified.
