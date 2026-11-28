# Parser declaration and list ownership

New provisional grammar/source pair:
`probes/ScriptGrammarDeclarationOwnerNov28.y` and
`probes/ScriptParserDeclarationOwnerNov28.h`.

| Evidence | Early reduction owner | Declaration owner |
| --- | ---: | ---: |
| Function extent (original 14922) | 14858 | 14922 |
| Correct dispatch destinations | 51/90 | 59/90 |
| Authenticated complete matching instruction bytes | 2493 | 3738 |
| Non-dispatch instruction relocations | 399 | 399 |
| Numeric grammar bytes | 4247/4247 | 4247/4247 |
| Token name pointer relocations | 82 | 82 |

This is a 1245-byte instruction-region improvement, not a protected
whole-function partial. No extra grammar-data credit is claimed.

## Recovered source contracts

- The for-loop constructor initializes the source line to zero and
  copies the initial declaration's line after member initialization,
  when the declaration is present. Rule 63 has its original 75-byte span.
- Initial formal/actual parameter-list actions publish the new list as
  the reduction result before calling Add. This reproduces the observed
  lifetime/ownership of the result in the original code.
- Variable-declaration constructors take line, type, name, and (where
  present) initializer, rather than evaluating the string first. The
  simple variable declaration rules 68 and 69 recover their original
  spans of 194 and 109 bytes.
- The function-header constructor takes list, line, and name. The
  no-parameter rule recovers its 275-byte span.
- The final constant-declaration action sets the type's constant flag
  through the semantic stack, then uses the type from that stack again
  as a constructor argument. The outer declaration constructor receives
  line, type, name, and the nested assignment. The original creates the
  outer name temporary before allocating the nested assignment. The
  new source reproduces the 990-byte rule 88 block and total function
  extent without padding or artificial instruction sequences.

The first remaining sequential displacement remains rule 52's
multiplication-assignment block (-10 bytes). Subsequent increment/
decrement reductions and list growth have differing spans. The selected
candidate has 31 incorrect switch destinations. Its stack frame is
0x6bc versus original 0x6ac; the parser value stack pointer spill is
at ebp-0x554 instead of ebp-0x53c. ASTFuncDecl's additional original
word remains unidentified; no artificial field was added.

## Reproduction and tests

The explicit `--variant declaration-owner` diagnostic verifier retains
all existing relocation/data checks, and excludes the unverified
dispatch instruction. All three historical compiler drivers reproduce
identical records with -O2 -frename-registers. See
`config/script_parser_declaration_owner_regions.json`.

```sh
python3 vuc/scripts/verify_script_parser_regions.py --variant declaration-owner \
    --compiler "$HOME/revcl-toolchain/dec06-configured/g++-dec06-gas215-configured"
```

All 246 tests pass on the Mac. The oracle guest run has an environmental
error because git is not installed there (the committed-manifest test
requires git) and one skipped test. Both parser-specific tests pass in
the guest. No matcher acceptance changes.

150 compiled trial records are preserved in `tmp/vuc-agent50/results/`
(list actions 42, typed semantic storage 19, declarations 52, shared
Resize 14, outer constant declaration 23). These include equivalent
emissions and incomplete grids. All trial jobs were stopped. The
selected source is const trial 6. The typed union controls and shared
Resize controls did not improve the selected evidence.

Official inventory unchanged: 283 exact, nine partial, six unresolved.
