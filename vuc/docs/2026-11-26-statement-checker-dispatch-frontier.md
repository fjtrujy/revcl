# Statement checker dispatch ownership

The inline case-helper approach used successfully in the statement translator
was also applied to Check(ASTStmt*) at 0x08062470.
The retained provisional model, CheckASTStmtDispatchOwnerNov26.cpp, moves
the block, return and break cases into their own inline functions, preserving
the existing ScopedNode lifetime. Both configured GCC 3.3.3 snapshots
produce the original 6119-byte extent with -O2 -frename-registers.
The earlier result-owner candidate emitted 6103 bytes.

Relative to the original ten jump targets, the differences are
[0,0,0,0,0,0,-1,0,-1,0]. Eight entries match; the other two remain one
byte early. The function therefore does not qualify as an authenticated
partial, and no instruction bytes are credited. The outstanding capacity
store register selection in the block/declaration cases and the neighboring
call/return scheduling remain genuine source ownership questions.

Additional recorded trials included typed scopes (24), checker dispatch
helpers (37), stack factories (20), call-type factories (21), and
historical pass controls (15). None resolved all switch targets.
Integer nested-result (31), compare-mnemonic (39), shared-emission (5),
historical pass (72), and temporary-register factory (16) trials yielded
no new authenticated partial. Float4 symbol-entry factories (20) also
failed. Some searches were stopped after their initial trials; these
are recorded observations, not exhaustive proofs.

The accepted statement translator checkpoint is independent of these
unresolved controls. Do not relax the jump-table or relocation matcher.
