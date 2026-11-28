# Expression checker operator data verification

A new independent data checkpoint for the unresolved `Check(ASTExpr*)`
(`_Z5CheckP7ASTExpr`, 0x08063c60) verifies both anonymous operator tables
emitted by `probes/CheckASTExprCheckedValueNov26.cpp`:

| Original address | Array | Verified bytes | Relocations |
| --- | --- | ---: | ---: |
| 0x08075eb4 | Operator names | 56/56 | 12 |
| 0x08075eec | Operator classes | 56/56 | 0 |
| | Total | 112/112 | 12 |

The original and candidate each refer to the class array once and the name
array four times. Each non-null name pointer is resolved through its actual
ELF relocation and exact referenced literal. Both null entries are checked.
The archived Debian GCC 3.3.3 period driver reproduced these tables in a fresh
compilation with `-O2 -frename-registers`. Three negative controls (changed
class, invalid name pointer, changed null entry) were independently rejected.

Reproduce inside the historical compiler guest, from the checkout root:

```sh
python3 vuc/scripts/verify_checker_tables.py \
  --compiler "$HOME/revcl-toolchain/period/g++-period"
```

The record is `config/checker_operator_data_verification.json`. The separate
verifier authenticates the arrays, not either jump table or the function
body. The compiled body is 19297 bytes versus the original 19262. No
instruction-byte credit or function status change is justified. The attempted
instruction-region diagnostic also encountered an ambiguous empty-string
reference and was not accepted.

## Unresolved-function trials

570 recorded trials investigated the integer assembler's shared Add/result
copy tails, captured operands, nested constructor arguments and register ABI;
statement case ordering, scoped owners, Pop return contracts and compiler
controls; and Float4 member aggregate/lifetime construction. No new candidate
passed the strict original-extent and dispatch/relocation gates. The integer
assembler remains at 7587 versus 7588 bytes in its closest candidate; the
statement checker still has either a displaced dispatch entry or a 6121-byte
extent with all ten destinations correct. Float4's closest extent remains
4536 versus 4538; its previously verified prefix and cleanup evidence remain
independent. The trials and results are retained locally under
`tmp/vuc-agent44/`. No protected function checkpoints were changed. No dual
configured-snapshot claim is made for this new data verification.
