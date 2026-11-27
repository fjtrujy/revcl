# Fragment translator: exact scope cleanup in the archival owner

`TranslateFrag(ASTDecl*)` at 0x0806d2c0 is now 2659/2659 bytes with
98 verified relocations, 39 literal bytes and 128 shared jump-table bytes.
The tracked source is `src/TranslateFragmentRecoveredOwner.cpp` and the
manifest is `config/translate_frag_exact_nov27.json`. The clean source
independently passes with both archived assembler configurations and both
rebuilt GAS-configured snapshots under the common historical flags:

```
-O2 -frename-registers -finline-functions
```

The previous owner matched 2655 bytes; the remaining two pairs of
instruction offsets (404, 407, 2602, 2605) encoded swapped registers in
normal and exception cleanup of the match stack. GCC's RTL showed the
normal decrement/store and the exceptional decrement/store as adjacent
eligible register-renaming chains. The successful source change is the
lexical lifetime of the case-2 scope guard:

```cpp
case 2: {
    ScopedNode scope(node);
    Translate(static_cast<ASTGroupDecl*>(node)->variables);
} break;
```

The scope ends before the switch break, instead of returning from inside
its lifetime. The final instruction sequence and all authenticated table
destinations match. No forced registers, assembly, compiler modifications,
or comparison changes were used. This is a match-only owner, not a
complete original translator unit: the lvalue translator remains external,
and the shared type/header ownership and unwind/link metadata need further
reconstruction. The earlier partial checkpoint is preserved.

## Experiments

The decisive variant was trial 12 of `tmp/vuc-agent24/case-cleanup.py`
(shape `[0,2,0,[0,1,2,3],0]`). Other recorded trials (262 in total,
including rejected and interrupted alternatives) investigated compiler
flags, ordinary stack API, natural template instantiation, declaration
return shapes, guard lifetime and genuine preceding-function ownership.
The standalone declaration translator remains 1164/1170. All experiment
processes were stopped before the verification run.

## Verification

```
python3 vuc/scripts/match_candidates.py \
  --compiler /tmp/vuc-period-link-smoke/g++-period \
  --manifest vuc/config/archived_exact_candidates.json \
  --out /tmp/fragment-archived-exact
```

The selected ledger now contains 269 source-exact functions (63,215 bytes),
six runtime-exact bodies (234 bytes), 275 total exact bodies, 17 partial
functions (8,792/38,339 bytes), and six unresolved functions. These counts
are not whole-ELF equivalence. Continue with Translate(ASTDecl*) and the
lvalue translator, then reconcile the true shared compilation unit.
