# Size-independent experimental checkpoints

The user requested dropping the equal-original-size restriction for experimental
classification. All six previously unresolved functions have reproducible
instruction-region evidence, so they are now EXPERIMENTAL, not EXACT.

The new independent verifier compiles the chosen source with the historical
compiler, identifies the original named symbol and authenticates instruction
relocations and literal contents. It counts only complete instructions that
match at identical original offsets; unresolved switch dispatch instructions
are excluded entirely. Specialized parser and checker verifiers continue to
authenticate their known data tables separately. Candidate and original
extents are reported separately; no padding or byte masking is credited.
A larger or smaller candidate is eligible. Region equality does not prove
semantic equivalence or recover shifted instructions.

Both configured historical GCC 3.3.3 snapshots reproduce identical records.
The region manifest pins source and dependency SHA-256, canonical original
SHA-256, compiler flags, candidate extent, matching intervals, excluded
relocations and score. Prior independent strict partials remain protected;
the original-size and all referenced-data gates of match_probe.py are unchanged.
Exact identities supersede either experimental classification.

| Function | Original size | Candidate size | Matching region bytes |
| --- | ---: | ---: | ---: |
| `AddFloat4Members(SymbolTable&)` | 4538 | 4305 | 292 |
| `Check(ASTStmt*)` | 6119 | 6119 | 3126 |
| `AssembleBinOpInt(IR::Register const&, IR::Expr_Data*, InstructionList&)` | 7588 | 7585 | 194 |
| `AssembleBinOpFloat4(IR::Register const&, IR::Expr_Data*, InstructionList&)` | 9258 | 9002 | 210 |
| `script_parse()` | 14922 | 14810 | 3900 |
| `Check(ASTExpr*)` | 19262 | 19297 | 469 |

Total: 283 exact (277 source, six runtime), 15 experimental (nine strict
partials, six region experiments), zero unclassified. Region evidence is
8,191/61,687 bytes in the six region experiments, independently of
3,532/29,196 strict partial bytes. Neither is a whole-ELF match score.

Reproduce and check the pinned records:

```sh
for t in jan25 dec06; do
    python3 vuc/scripts/verify_experimental_regions.py \
        --compiler "$HOME/revcl-toolchain/$t-configured/g++-$t-gas215-configured" \
        --check --out "/tmp/vuc-regions-$t"
done
python3 vuc/scripts/coverage.py --write
```

For a new experiment, omit --check to record the candidate. Verify both
compiler outputs before replacing its selected checkpoint. Keep the prior
strict partial even when a different-size candidate has more matching
regions. Do not promote a region experiment to exact until the existing
whole-function and referenced-data gates pass.
