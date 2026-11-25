# November 25: Binder module byte-exact closure

`Binder_Bind(ASTModule*)` (0x0804e980) is now 552/552 byte-exact,
with 24 authenticated relocations and 69 verified read-only bytes.
Both configured historical GCC 3.3.3 snapshots reproduce the
function using `-O2 -frename-registers`.

The four remaining instruction differences were register choices
at offsets 46, 66, 161, and 163. Reuniting the module binder with
the genuine preceding AddFloat4Members implementation eliminates
all four. The latter remains provisional; no acceptance is claimed
for it. The new source owner is match-only and is not linked into
the native object library. No matcher constraints changed.

Negative controls: adding ParseFile to the script_error source
unit left its six differing register-encoding bytes unchanged.
The declaration checker's cached parameter count and scoped
ownership variants have not yet demonstrated an exact result.

The priority is now closure of selected near-exact partials,
rather than breadth of partial coverage. Next candidates are
script_error, Check(ASTDecl*), scope vector insertion and
Translate_Translate(ASTModule*).

Combined inventory: 242 exact (31,566 bytes), 29 partials
(14,794/21,339 bytes), 27 unresolved (six zero-sized).
Whole executable remains unavailable.
