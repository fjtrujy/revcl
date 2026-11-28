# Parser early reduction ownership and instruction matching

The new provisional parser owner is
`probes/ScriptGrammarEarlyReductionOwnerNov28.y` with
`probes/ScriptParserEarlyReductionNodesNov28.h`. The grammar retains all
89 productions, 181 states, source rule lines, and the original Bison 1.35
shift/reduce conflict.

Compared with the tracked original-extent reduction owner:

| Evidence | Previous | New |
| --- | ---: | ---: |
| Function extent (original 14922) | 14922 | 14858 |
| Matching dispatch destinations | 2/90 | 51/90 |
| Matching complete instruction bytes | 904 | 2493 |
| Authenticated non-dispatch instruction relocations | 399 | 399 |
| Numeric grammar bytes | 4247/4247 | 4247/4247 |
| Token name pointer relocations | 82 | 82 |

The instruction-region score increases by 1589 bytes. These are identical
complete instructions at identical function-relative offsets after
independent relocation authentication. The numeric grammar data was already
known; this is not additional data-byte credit.

## Source changes

1. The ASTNodeList copy constructor captures the source storage before
   capturing its element count. This fixes the first 16-byte displacement
   in module construction.
2. The unsigned-type reduction assigns its new Type pointer to the
   reduction result before setting the unsigned flag. This restores the
   original separate result store rather than the shared return path.
3. The literal expression constructor takes Type, line, and name in that
   order, and all calls use the corresponding argument order. This restores
   the original spans of the floating, boolean, and integer literal rules.
4. The identifier expression constructor takes line before name, with all
   actions updated. This restores identifier/member construction spans and
   the following statement reductions.

Entries 0 through 52 now have their original offsets except entries 11
and 42. This
includes the main expression/statement construction sequence. The first
remaining sequential displacement is rule 52's multiplication-assignment
body, which is 10 bytes shorter and shares its tail at a different point.
Later increment/decrement and declaration/list reductions and the final
error/cleanup paths still differ. The frame and register choices also
remain different; matching block extents are not equivalent to matching
the instructions in those blocks. The ASTFuncDecl extra original word is
still unexplained.

## Independent verification

`scripts/verify_script_parser_regions.py` regenerates the selected grammar
with Bison 1.35, authenticates the generated tables, compiles the tracked
C++ source, checks the actual ELF numeric arrays and every relocated token
name pointer, then resolves the parser's instruction relocations against
the canonical original symbols and exact referenced literal contents.
The one dispatch instruction is excluded in full. All 90 dispatch
relocations are checked for a valid function-local code destination, and
the function-relative offset differences are reported separately. This
does not authenticate the remaining dispatch table or establish full
function semantic equivalence.

The early-owner record is identical across the archived Debian GCC 3.3.3
and both configured Dec06 and Jan25 historical GCC snapshots. The previous
owner record was also reproduced on both configured snapshots.

```sh
python3 vuc/scripts/verify_script_parser_regions.py --variant early-owner \
  --compiler "$HOME/revcl-toolchain/dec06-configured/g++-dec06-gas215-configured"
```

Records: `config/script_parser_early_owner_regions.json` and
`config/script_parser_reduction_owner_regions.json`. Three negative
controls (corrupted numeric table, name pointer, out-of-range dispatch
destination) were rejected. All 246 unit tests passed.

194 recorded trials across early reductions, constant constructor
arguments, identifier/member arguments, binary constructor order and
assignment ownership are retained with their scripts in
`tmp/vuc-agent49/`. These include identical emissions, failed builds and
interrupted grids. The new source is the highest-scoring verified
dispatch-layout candidate, not an accepted partial. No matcher changes,
forced registers, hand-written assembly, or artificial padding were
introduced. All trial jobs were stopped.

The original-size and complete-dispatch gates remain mandatory.
No protected inventory change: 283 exact, nine partial, six unresolved.
