# November 25: focused vector and stream recovery

Both configured historical GCC 3.3.3 snapshots independently reproduce:
- Type vector insertion: 489/525 bytes, nine authenticated relocations,
  up from 481. Copy construction via assignment preserves both exact
  iterator-copy specializations (79/79 and 86/86). The candidate uses
  the original four-word extent; field interpretations remain provisional.
- TryOpenFile: 682/754 bytes, 44 authenticated relocations, up from 650.
  Compiling in the context of the genuine Binder module owner before the
  stream function changes allocation and stream cleanup scheduling.
  The ordering is a successful source-context hypothesis, not a proven
  original translation-unit order.

Negative controls: top-level parameter constness did not resolve
script_error, Check(ASTDecl*), AsmOutput_Emit or Translate_Translate.
Correctly declared inline declaration-checking helpers and branch
expectations did not resolve the nine remaining stack-slot bytes.
Hash copy direct-link and append-helper hypotheses did not improve
the accepted 80/166 checkpoint. No new exact function was achieved
in this round. Do not repeat these controls without new evidence.

Inventory: 243 exact (31,823 bytes), 28 partials (14,690/21,082 bytes),
27 unresolved. Whole executable still not reproduced.
