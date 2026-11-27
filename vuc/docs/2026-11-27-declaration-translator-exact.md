# Declaration translator: byte-exact scope cleanup

`Translate(ASTDecl*)` at 0x0806ce20 is now 1170/1170 bytes with all 61
relocations authenticated. It shares the existing match-only
`src/TranslateFragmentRecoveredOwner.cpp` with the exact fragment translator.
The declaration manifest is `config/translate_ast_decl_exact_nov27.json`.
Both use the common archived recipe:

```
-O2 -frename-registers -finline-functions
```

The previous standalone checkpoint differed at offsets 366, 369, 879,
886, 1154, 1157. Following the fragment result, the array-declaration
case now ends the scope guard lifetime before its no-initializer break:

```cpp
case 1: {
    ScopedNode scope(node);
    ASTArrayVarDecl *decl=static_cast<ASTArrayVarDecl *>(node);
    SymbolTableEntry *entry=decl->entry;
    entry->registerName=PrepareRegister(decl,InstructionList::GenTmp(entry->name.c_str()));
    if (__builtin_expect(decl->initializer != 0, 0)) return Translate(decl->initializer);
} break;
```

The lexical scope change fixes the register renaming chains without forced
registers, assembly, altered compiler or relaxed comparison. Trial 4 of
`tmp/vuc-agent25/decl.py` was the first exact standalone result. The same
change works in the existing combined fragment owner, avoiding a duplicate
tracked source. Both exact functions were independently checked in that
combined source with the archived GCC frontend (both assembler versions)
and the rebuilt Jan25/Dec06 GAS-configured snapshots. Shared literal and
jump-table verification covers 39 and 128 bytes respectively.

## Shared owner regression gate

`config/units/Translate.json` protects eight simultaneous exact bodies:
Type translation (352), constant translation (290), declaration (1170),
fragment (2659), cleanup (16), two fragment-list instantiations (240 each),
and uninitialized copy (67), totaling 5034 verified instruction bytes.
This is not a complete translator text-unit claim: the lvalue translator
is still external, and several other original neighbors do not yet match
in this owner. Cross-unit ABI, complete section ownership, unwind and
link metadata remain outstanding. Prior independent manifests are retained.

```
python3 vuc/scripts/match_unit.py \
  --compiler /tmp/vuc-period-link-smoke/g++-period \
  --unit vuc/config/units/Translate.json --out /tmp/translate-unit
```

The updated inventory is 270 source-exact bodies (64,385 bytes), six
runtime-exact bodies (234 bytes), 276 total exact bodies, 16 partials
(7,628/37,169 bytes) and six unresolved functions. Whole-ELF equivalence
remains unestablished. Next closest target: Type stream input (264/369).
