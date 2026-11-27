# Function-call assembler: exact body with historical list contract

`AssembleFunCall` at `0x080541b0` now reproduces all 919 instruction
bytes, with 28 verified relocations and 11 literal bytes. The tracked
match-only source is `src/AssembleFunCallRecoveredOwner.cpp`, and the
manifest is `config/assemble_fun_call_exact_nov27.json`.

The previous protected checkpoint was 644/919. Reusing the actual
`ASTNodeList` Resize/Add contract from the translator owner (including
its overload taking old storage and length, raw array allocation,
capacity update and post-increment append) and the bool format list
increased the match to 791/919. Capturing the parameter mask before
calling GenTmp increased it to 854/919. The original code loads that
mask before the call; this is a genuine evaluation-order difference.

Finally, including `<iostream>` restored the global initialization
compilation context and closed the remaining 65 mismatches with the
archived Debian frontend. The observed change is compiler code generation
context, not an instruction edit. The historical iostream initialization
is consistent with the unit's independently recovered static-init body;
the exact mechanism of the frontend's register allocation difference
has not been fully established. Flags remain `-O2 -frename-registers
-finline-functions`.

## Independent verification

| Compiler recipe | Verified body |
| --- | ---: |
| Archived Debian GCC with period assembler | 919/919 |
| Archived Debian frontend with GAS 2.15 | 919/919 |
| Rebuilt Jan25 frontend with period headers | 854/919 |
| Rebuilt Dec06 frontend with period headers | 854/919 |

All recipes verify the 28 relocations and 11 literal bytes. This is
an archived-frontend exact closure; the rebuilt snapshots do not
reproduce the final register scheduling. The existing partial checkpoint
is retained. No comparator changes, forced registers, or machine-code
patches were used. The shared source unit and complete ELF link are
still outstanding; do not link the overlapping match-only owner into
the native object library.

Scratch trials are in `tmp/vuc-agent27/` and the oracle's
`/tmp/vuc-agent27-call-{owner,mask,tail}/` directories. The winning
trial is call-tail 3. Other trials reached 199/410 for Fold and
693/955 for Reduce, but are not promoted in this checkpoint.

Inventory: 272 source-exact bodies (65,673 bytes), six runtime-exact
bodies (234 bytes), 278/298 exact in total, 14 protected partials
(6,720/35,881 bytes), and six unresolved functions.
