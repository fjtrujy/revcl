# November 30: ExportSymbols byte-exact closure

`ExportSymbols(ASTModule*)` at 0x08070340 now matches **4583/4583**
original bytes with all three historical compilers. The accepted historical
match-only owner is `src/VucCompilerExportSymbolsRecoveredOwner.cpp`, and
the strict manifest is `config/export_symbols_exact_nov30.json` with
`-O2 -frename-registers`. The preceding protected partial was 4400/4583.
Retain all earlier source probes and manifests as research history.

## Compilation-unit context and member store ordering

The standalone scope-cleanup checkpoint had the original extent, list
receivers, declaration lifetimes, 30 suffix constructors, and exact
109-byte LSDA, but 183 original-offset bytes differed. Broad register
allocation or scheduling controls on that standalone candidate did not
improve its protected score in the inspected trials.

Restore the genuine surrounding compiler pipeline from the existing
`VucCompilerRecoveredUnit.cpp`: the file globals and error reset,
`script_lex`, `script_error`, `ParseFile` preceding the writer, and `main`
following it. Replace the old provisional writer with the independently
verified scope-cleanup implementation. The complete source-unit context
with unchanged optimization flags recovers **4540/4583** bytes
(`unit-context-verified/0`). Only 43 differing bytes remain, clustered
in the two match-stack growth paths (+0x1f9..+0x229 and
+0x657..+0x66a). The normal and exceptional stream destructors and
parameter traversal now match exactly, with no forced registers.

The decisive final change restores the actual member-store order in the
inlined stack resize, as already used in other recovered AST owners:

```cpp
void Resize(int expanded) {
    int previous = length;
    ASTNode **old = entries;
    entries = new ASTNode *[expanded];
    if (old) __builtin_memcpy(entries, old, previous * sizeof(ASTNode *));
    capacity = expanded;
    length = previous;
}
```

This produces 4583/4583 in `unit-refine/5`, shape `[1,0,0,0,0]`.
The original instruction scheduling includes the variable-name member
address in ESI before the list push completes. The same resize change
in the standalone source had produced only 4397/4583; the full genuine
source context is essential for the improvement. The exact spelling of
the 2004 source remains a hypothesis, not a historical claim.
No register bindings, assembly, artificial padding, literal addresses,
installed-header edits, or changes to the strict comparison were needed.

## Relocations, data and unwind verification

All three original historical configurations (Jan25 and Dec06 configured
snapshots and the recovered period compiler) independently reproduce the
permanent source's 4583-byte function, including all nine alignment bytes,
257 text relocations and 422 authenticated literal bytes in the larger
translation unit. The original 28-byte Type name table at 0x08077b60
is independently byte-exact with seven authenticated pointer relocations.
The relocation manifest authenticates the now-defined `currFileName`
and `error` by original ELF section/name/address. The Type table is an
ordinary weak symbol in a candidate linkonce section, resolved through
its independently authenticated original data address; no section offset
or desired byte value is fabricated.

The candidate FDE's LSDA relocation references offset 0xe0 in its
`.gcc_except_table`. Decode that target's entry rather than the first
entry in the unit. It matches the original range at 0x0808a494 exactly:
109/109 bytes, 17 call sites, eight distinct nonzero landing pads, and
all actions. The normalized decoded FDE register-save rules and relative
advances also match the original. Raw linked `.eh_frame` bytes and the
entire original `.gcc_except_table` are not claimed exact.

| Item | SHA256 |
| --- | --- |
| Relocated function | `6bc231291d57c9001ce01e8b680148aeefb8781bfb7346fa12eba5d7c418ae08` |
| Target LSDA | `91bab4d5e8f2765de62cfce04f623a45a41eee4f11987b46dbcf118fa7f4610d` |
| Permanent source | `41896677b11a56e9541d6d702451d7796287d536e7b47d00c17428be4fe28243` |

## Integration boundary

The new source is an independent historical match-only owner, not a
replacement for every function in the compiler unit. Its neighboring
ParseFile compares at 1354/2059 in this experiment, while the established
archived exact owner remains 2059/2059. Preserve the existing ParseFile,
script, main, and initialization manifests unchanged until their shared
source and code-generation context can be reconciled. The portable native
object target is not linked with these overlapping research owners.
Only ExportSymbols is promoted to the exact suite. No whole linked ELF
match or executable behavior claim is made.

## Validation and experiment evidence

The scratch generators, historical object results, target-local LSDA
extraction and independent three-compiler evidence are in
`tmp/vuc-agent90/` and `tmp/vuc-agent90/results/`. The standalone schedule
and list owner families were bounded negative controls. Initial full-unit
mapping controls were rejected because the weak Type table is in a
linkonce input section; the valid direct named relocation and independently
verified table were subsequently used. The exact acceptance and data
matchers were not modified.

The inventory now has 284 source exact functions (89399 bytes), six
runtime bodies (234 bytes), and 290/298 total exact bodies. Eight selected
experiments remain: three strict original-length partials (1117/18274)
and five instruction-region experiments (8875/55568).

124 trial records across five bounded campaign families include 33 strict
original-length comparisons. Both configured exact suites pass 60/60
functions (59635/59635 bytes). Both configured partial suites pass 11/11
experiments (9358/27612 bytes, zero unverified candidates and zero
regressions). All 255 host unit tests pass; the native CMake build and
14/14 CTest tests pass. The archived period compiler independently
verifies the permanent selected owner; the complete legacy and archived
suites were not rerun.
