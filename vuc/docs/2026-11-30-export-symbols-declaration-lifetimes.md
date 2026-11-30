# November 30: ExportSymbols declaration and list lifetime controls

Continue from the 4609-byte Type/list diagnostic (3474 mapped bytes).
The protected original-offset floor is still 567/4583, and no new strict
candidate was eligible in this round. The diagnostics below do not grant
coverage or replace previous independent recipes.

## Fixed-flag ownership experiments

The initial experiments kept `-O2 -frename-registers` fixed: actual list
accessors, const/non-const pointer and reference receivers, current
base/derived declaration ownership, RAII guard members, shared list and
match-stack template, cold growth guards, genuine string getters, Type
copy/formatter receivers, and inlined stream/list writer helpers. A
combined original compiler pipeline was also tested. No alignment
changes were introduced in this round.

The best independently reproducible correspondence is the 4641-byte
`probes/ExportSymbolsDeclRefOwnerNov30.cpp` diagnostic. It uses a real
pointer to the module's declaration list and a const reference to its
current entry:

```cpp
ASTNodeList<ASTDecl*> *declarationList=&module->declarations;
for(int i=0;i<declarationList->length;++i) {
    ASTDecl *const &d=declarationList->entries[i];
    // Existing declaration dispatch and export body.
}
```

This produces 3517 mapped non-padding bytes, 97 rejected transfer bytes,
258 resolved relocations, 131 authenticated literal bytes, and the exact
28-byte Type table (all seven string-pointer relocations). Both configured
snapshots and the archived period compiler reproduce these results. The
frame remains 0x61c. The combined real compiler unit reaches 3518 mapped
bytes in one snapshot, but remains unpromoted and unverified in the other
compilers. Keep the 4609-byte candidate too: it is 32 bytes closer to the
original extent than the reference-bound alternative.

## Variable-pointer lifetime breakthrough

The previous RTL dump shows no EBX use in most of the export loop while
the variable and function declaration addresses are spilled. Several
inlined writer-helper shapes with filename-taking ofstream construction
recover both EBX entry loads, but also omit the original inlined integer
stream insertion and merge channel formatting. They emit only 15 or 20
MLTempString constructors rather than the original 30. This is not a
valid full-function reconstruction. An explicit historical int stream
insertion helper or forced diagnostic header inlining recovers the int
call topology but not the missing suffix duplication in those shapes.
No installed compiler header was edited.

A genuine owner with implicit Type copy, filename-taking ofstream
construction, and inlined writer helper reproduces the original variable
pointer lifetime when compiled with `-O2 -frename-registers
-finline-limit=1000`. This is `ebx-inline/31`, preserved as
`probes/ExportSymbolsVariableLifetimeNov30.cpp`. Its complete extent is
4557 bytes, 26 bytes short of original, with the original 0x60c-byte frame.
All 258 relocations and 30 suffix constructor calls remain. In particular:

- 297/300 initial original-offset bytes match; the only differences at
  +0x39, +0x3a, +0x128 are relative branch displacements.
- Original dispatch range +0x160..+0x197 (55 bytes) matches the candidate
  +0x155..+0x18c exactly, including its original EBX declaration storage.
- The variable pointer is retained through the scope push and formatter
  input, rather than being spilled and reloaded as in the 4609-byte seed.
- The function declaration path still fails to retain its node in EBX,
  and the variable list address is still recomputed from the module.

Both configured snapshots and the archived compiler independently
reproduce 4557 extent, 3156 mapped bytes, 116 rejected transfer bytes,
297/300 prefix, 55/55 shifted dispatch, 258 relocations and the exact
28-byte Type table. The mapped score is lower than the other diagnostic
because the alternate stream and list contracts change allocation and
block correspondence elsewhere. This is a useful independent seed, not
an accepted partial. The smaller 4589-byte variant (`near4557-list/6`)
keeps the original frame and has 298/300 prefix bytes plus the same
55-byte shifted dispatch; it maps only 2632 bytes, so it remains local
single-snapshot research and is not promoted.

## Summary and next priority

| Seed | Extent | Mapped / 4574 | Rejected transfers | Frame |
| --- | ---: | ---: | ---: | ---: |
| Protected original-length | 4583 | 2552 | 161 | 0x60c |
| Prior Type/list owner | 4609 | 3474 | 99 | 0x61c |
| Declaration reference owner | 4641 | 3517 | 97 | 0x61c |
| Variable lifetime owner | 4557 | 3156 | 116 | 0x60c |

Prioritize the variable-lifetime source for reproducing the genuine
list receiver while keeping the original prefix, frame, and variable
register allocation. Use the declaration-reference source as the
independent higher-correspondence seed. The authentic original list
addresses are stored in slots -0x604 and -0x608; the original function
entry also keeps EBX alive after its stack insertion. Recovering those
contracts is more useful than further alignment tuning.

447 generated source/flag trials in 15 families, including compilation
failures, repeated emitted code and rejected extents. None completed an
original-length strict comparison. Local generators and result ledgers
are in `tmp/vuc-agent87/` and `tmp/vuc-agent87/results/`. One remote
inspection call was blocked; the retained experiments and subsequent
validation completed separately. All 254 unit tests passed. The full
regression suites were not rerun because no accepted recipe changed.
No matcher relaxation, forced registers, inline assembly, artificial
padding or binary changes were used. Inventory remains 289/298 exact
bodies, nine experimental, and no linked ELF score.
