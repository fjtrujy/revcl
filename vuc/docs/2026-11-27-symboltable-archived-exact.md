# SymbolTable: exact historical function bodies and emitted code order

The scope-vector insertion helper at 0x0806a550 now matches 746/746
instruction bytes with all 15 relocations, improving the protected
733/746 compatibility checkpoint. The archived Debian GCC 3.3.3-0pre3
frontend with `-O2 -frename-registers -finline-functions` reproduces the
helper with the actual neighboring SymbolTable methods. The isolated
BeginScope owner with the same flags still scores 733/746.

The initial complete SymbolTableUnit.cpp build already matched all ten
bodies. However its explicit FindCopy instantiation emitted the hash
helper before the two vector helpers. In SymbolTableRecoveredUnit.cpp,
move the actual template definition before SymbolTable::Find and remove
the explicit instantiation. Natural compiler instantiation emits the
weak functions in their original order, without noinline attributes,
assembly or linker changes. The older compatibility owner is retained.

| Original address | Body | Exact bytes |
| --- | --- | ---: |
| 0806a2e0 | static initialization | 66 |
| 0806a330 | SymbolTable::Enter | 185 |
| 0806a3f0 | SymbolTable::Find | 115 |
| 0806a470 | SymbolTable::BeginScope | 140 |
| 0806a500 | SymbolTable::EndScope | 27 |
| 0806a520 | __tcf_0 | 16 |
| 0806a530 | global initialization wrapper | 31 |
| 0806a550 | vector<Scope>::_M_insert_aux | 746 |
| 0806a840 | uninitialized_copy_aux | 149 |
| 0806a8e0 | MLHashTable::FindCopy | 114 |
| | Function bodies | 1589 |
| | Padding within .text | 43 |
| | Total emitted executable-section bytes | 1632 |

The gate in config/units/SymbolTable.json requires the original order
of the four nonempty executable sections: ordinary .text (623 bytes),
vector insertion (746), uninitialized copy (149), and FindCopy (114).
It checks every named body and all intra-section padding using the
existing strict relocation-aware function verifier. Final linker
alignment between sections, COMDAT selection, unwind metadata, shared
class ownership and complete ELF identity are not established by this
checkpoint. The new source is match-only and excluded from native linking.

## Reproduction

```
python3 vuc/scripts/match_unit.py \
  --compiler /tmp/vuc-period-link-smoke/g++-period \
  --unit vuc/config/units/SymbolTable.json --out /tmp/symboltable-unit
python3 vuc/scripts/match_candidates.py \
  --compiler /tmp/vuc-period-link-smoke/g++-period \
  --manifest vuc/config/archived_exact_candidates.json \
  --out /tmp/symboltable-archived-exact
```

Repeat with `/tmp/vuc-debian-0pre3/g++-original-headers`. The optional
CMake archived compiler test includes SymbolTable. The historical flags
are shared with AsmOutput, ListFile and ParseFile. The protected old
function manifests and partial checkpoint are unchanged.

The named-symbol ledger now contains 267 source-exact, six runtime-exact,
19 authenticated partial and six unresolved functions. Next focus on
Binder's actual hash copy constructor and authentic shared template/class
ownership, rather than tuning the already exact SymbolTable bodies.
