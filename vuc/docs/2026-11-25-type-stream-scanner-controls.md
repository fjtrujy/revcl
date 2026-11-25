# November 25: Type extraction and inline assembly scanner controls

No acceptance scores changed in this pass. The existing exact and partial
manifests remain unchanged.

The original Type extraction operator at 0x0804f2a0 is a weak symbol in
the Binder translation unit. The 369-byte protected partial remains
264/369. The first mismatch is the temporary initialization and assignment:
the original loads the second and third words from the stack after storing
the first word, whereas the current compiler propagates their zero values
directly into the destination. The original also delays the buffer address
load into ESI, uses EDI/ECX for the type-name lookup arguments and enters
the loop at offset 0x80 after a two-byte alignment instruction. The tail
of the parser is already substantially recovered.

Nested payload initialization, default constructor arguments, copy
assignment interfaces, original Binder ownership and alias/scheduling
controls did not improve the checkpoint. The weak inline table lives in
a linkonce data section in candidate objects, not ordinary .data.
Future weak-inline candidates must authenticate the seven original
type-name table entries independently, not merely map the table address.
The original-length non-inline partial remains protected.

The shared single-load line reader from the exact GenInlineAsm was also
tested with BindInlineAsm. The original mnemonic scan keeps its position
in a local counter until the mnemonic has ended, then updates the global
counter. The new experiments use that real lifetime; nevertheless the
closest inspected candidates have 446 or 452 bytes instead of 450.
They are not eligible for original-length acceptance. Keep the previous
44/450 checkpoint.

Inspected local experiment reports (counts are processed cases, not
distinct instruction sequences):

| Oracle /tmp/vuc-...-nov25/results.json | Cases | Best authenticated score |
| --- | ---: | --- |
| type-stream-nested-init | 81 | 264/369 |
| type-stream-real-ctor | 63 | 264/369 |
| type-stream-binder-owner | 15 | 264/369 (non-inline) |
| type-stream-ctor-alias | 27 | 264/369 |
| bind-inline-asm-live-scanner | 69 | no original-length candidate |
| bind-inline-asm-mnemonic-scope | 31 | no original-length candidate |

Eight separate alias and scheduler control builds also did not improve
the Type reader. Several grids were stopped before completion. Do not
repeat them as exhaustive searches or report length-only candidates as
accepted partials. The matcher and accepted sources remain unchanged.

Next target: the existing TryOpenFile or Type vector insertion partial;
investigate actual cleanup/copy semantics, not repeated constructor
spelling grids. Inventory remains 251 exact (36,096 bytes), 20 partials
(12,182/16,809), 27 unresolved including six zero-sized symbols.
