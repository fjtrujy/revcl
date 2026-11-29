# Experimental parser list and checked expression ownership

Both January 25 and December 6 GAS-configured GCC snapshots independently
verify the following new region checkpoints. The selected original-offset
complete-instruction metric is unchanged.

| Function / variant | Previous | New | Candidate extent |
| --- | ---: | ---: | ---: |
| script_parse, statement list result | 3900 | 3967 | 14874/14922 |
| script_parse, statement and formal parameter list results (selected) | 3967 | 5259 | 14922/14922 |
| Check(ASTExpr*), explicit array flag (alternate) | 469 | 630 | 19409/19262 |
| Check(ASTExpr*), checked merge result (selected) | 469 | 778 | 19313/19262 |

For the parser, set the typed semantic result before appending the next
statement, rather than appending through the input stack value first. This
retains 50/90 dispatch destinations, 399 authenticated instruction relocations,
4247 numeric grammar bytes and 82 token-name pointers. The checked merge uses
the existing Type returned by CheckEqual as the left operand of MergeType,
rather than the original left local. The alternate explicit array flag
uses a boolean extracted before the base-mask operation. Both checker
variants retain 1154 authenticated instruction relocations, 112 operator
data bytes and 28 Type name table bytes; dispatch instructions are excluded.

The previous source-bound manifests remain available, and only the strongest
selected records change. Region experimental total increases by 376 bytes
to 8567/61687. Nine strict partials and 283 exact functions are unchanged.
No whole-ELF match is claimed. Reproduce using
`verify_experimental_regions.py --compiler <wrapper> --check --out <dir>`.

The follow-up formal-list action assigns the semantic result before appending
the new parameter, as with the statement list. Both historical compilers
reproduce 5259 matching instruction bytes and the original 14922-byte extent,
with 51/90 dispatch destinations matching. This adds 1292 bytes to the first
checkpoint, for a selected region total of 9859/61687 (+1668 over the session
baseline). The remaining dispatch destinations still prevent strict acceptance.
