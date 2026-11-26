# Script parser semantic frontier (2026-11-26)

The nine unresolved application functions remain unresolved. No instruction
bytes are credited by this experiment.

## Semantic parser

The Bison 1.35 grammar in `probes/ScriptGrammarSemanticNov26.y` now contains
provisional actions for all 89 productions. Its companion
`probes/ScriptParserSemanticNodesNov26.h` models AST construction, type
initialization, array/list storage, operators, assignments, loops, declarations
and function parameters. The constructor layouts and reduction actions were
recovered from the original script_parse disassembly and decompiler output.
The probe is deliberately isolated from accepted source translation units.

Both configured GCC 3.3.3 snapshots with GAS 2.15, using -O2
-frename-registers, produce a 14685-byte function (original 14922).
The 237-byte extent difference is not a count of unmatched instructions.
The regenerated grammar still has 181 states, all 4247 numeric table bytes
and all 82 symbol names verified; these data were already credited in the
syntax-only grammar checkpoint. Bison reports the existing shift/reduce
conflict. The instruction switch destinations are not yet equal.

Reproduce in the Lima guest:

```sh
for c in jan25 dec06; do
    python3 vuc/scripts/probe_script_parser_semantics.py \
        --compiler /tmp/vuc-gcc333-$c-gas215-configured/g++-$c-gas215-configured
done
```

The preliminary call inventory matches 78 AST allocations, 18 array
allocations, six ordinary allocations, 22 C-string constructors, 23 string
copies, one default string constructor, and the lexer, error, formatting and
legacy libc conversion calls. The candidate has 15 delete calls rather than
16. ASTFuncDecl has an additional original word whose purpose is not yet
established; the original allocation is 40 bytes, the candidate 36. No
artificial padding is introduced to force this size. Raw list ownership,
exception cleanup, type/member layout and reduction ordering still need
investigation. No execution-equivalence claim is made for this isolated
probe.

## Negative controls

272 optimizer-pass and alignment controls did not produce equal extent for
the four small assembler/member candidates. All 72 allocation-first
float4-member normalization/lifetime controls remained at 4250 bytes.
All 36 statement source-location aggregate controls retained unequal switch
destinations; the best unchanged 3749-byte layout has seven differing
destinations. Additional float4 shared-tail, parser constructor and CPU
tuning experiments produced no authenticated candidate during the session.
Do not infer byte credit from extent or near-identical call inventories.
