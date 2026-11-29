# Parser typed semantic-stack ownership

This is an experimental instruction-region checkpoint, not a protected
function match. Retain the declaration-owner checkpoint independently.

The original formal parameter list reduction reads the semantic stack
operand after growing the list. Passing `node<ASTVarDecl>($1)` to the
const-reference Add method instead materializes a pointer temporary before
the allocation. The typed semantic-value union allows the reference to
bind directly to the stack slot. The provisional grammar uses typed
members for the token, expression, declaration and list pointers, while
preserving all productions and the Bison 1.35 grammar tables.

| Checkpoint | Extent | Matching dispatch destinations | Authenticated instruction bytes |
| --- | ---: | ---: | ---: |
| Declaration owner | 14922 | 59/90 | 3738 |
| Typed list owner | 14810 | 50/90 | 3900 |

The additional 162 matching bytes do not imply that the previous matching
regions are a subset of the new ones. The new candidate is 112 bytes short
and has nine fewer exact dispatch destinations. In particular, destinations
41 and 42 move substantially, and later list reductions shift. Neither
candidate meets the protected function acceptance gate.

The archived period compiler and both rebuilt Jan25/Dec06 GAS-configured
compilers produced identical verification records, with 399 authenticated
non-dispatch instruction relocations, 28 authenticated literal relocations,
4247 exact numeric grammar bytes and 82 token-name pointers. The dispatch
relocation remains excluded from the diagnostic region count. Reproduce
with `vuc/scripts/verify_script_parser_regions.py --variant typed-list-owner
--compiler <historical-wrapper>`.

The 96 recorded trials in `tmp/vuc-agent51/results` cover Type and node
constructor ownership (29), list and semantic member ownership (33),
selective list-family references (19), and fully typed semantic values
(15). Some grids were stopped after their completed candidates were
recorded. None exceeded 3900 authenticated instruction bytes or improved
the original-length checkpoint's 59 matching dispatch destinations.

Next investigate the independent case 52 compound-assignment tail-sharing
discrepancy and the scheduling of case 76/77 list allocation and insertion
without losing the declaration-owner extent and dispatch layout. The
unknown ASTFuncDecl word remains unresolved; do not insert fake padding
or change the matcher to make this candidate pass.
