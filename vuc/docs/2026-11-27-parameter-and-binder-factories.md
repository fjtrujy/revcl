# VUC parameter and declaration binder factories — 2026-11-27

Starting protected scores: declaration binder 2544/2726; fragment translator
2532/2659. New protected scores: 2700/2726 and 2545/2659, respectively.
Net improvement: 169 original-offset instruction bytes. No exact function
promoted in this session.

## Recovered source contracts

- `BindASTDeclAccessNov26.cpp`: the shared inline `FindOrCreate` helper first
  improved the binder to 2598 bytes. Returning directly on duplicate lookup
  improved it to 2695. Keeping `entry->name` through a const reference before
  `GenTmp` recovered five more bytes. The two compiler snapshots independently
  reproduced 2700 bytes, 142 relocations, 42 literal bytes, and 20 jump-table
  bytes. The remaining 26 mismatches are localized around offsets 0x935–0x94f
  in the symbol-entry constructor: vector initialization, the saved vector
  address, and empty register-name argument scheduling. Do not patch opcodes
  or introduce artificial register bindings to remove them.
- `TranslateFragmentFactoryOwnerNov27.cpp`: a genuine inline parameter-list
  factory returning the list, with a guarded do/while traversal, recovered
  13 additional bytes. Both snapshots reproduced 2545 bytes, 98 relocations,
  42 literal bytes and 128 jump-table bytes.

## Experiment ledger

424 recorded trial rows across the following source-shape families (including
rejected and repeated candidates; not a count of distinct successful builds):

| Family | Rows | Best observed bytes |
| --- | ---: | ---: |
| Binder constructor elision | 3 | 2700 |
| Binder entry constructor | 12 | 2695 |
| Binder lookup factory | 23 | 2695 |
| Binder lookup scope | 10 | 2695 |
| Binder name reference | 15 | 2700 |
| Binder register direct return | 17 | 2700 |
| Binder register factory | 12 | 2598 |
| Binder return direct return | 17 | 2695 |
| Binder return symbol | 3 | 2598 |
| Binder vector allocator | 5 | 2700 |
| Declaration generic removal | 60 | 1164 |
| Fragment factory loop scope | 37 | 2545 |
| Fragment guarded parameter factory | 45 | 2545 |
| Hash copy payload lifetime | 108 | 66 |
| ParseFile exception contract | 57 | 1947 |

Negative scratch sweeps were stopped after recording their results. The hash
copy candidate did not reach its existing 80-byte floor and was discarded.
The declaration translator remains six bytes short; the scope vector insertion
remains thirteen bytes short. Continue investigating actual source lifetimes and
constructor contracts rather than comparator changes. The executable is not yet
fully linked or byte-exact.

## Final validation

Fresh full configured partial suites on both January and December historical
compiler snapshots: 21/21 authenticated partial experiments each, 17368/46845
bytes, zero unverified candidates and zero regressions. All 227 VUC Python
unit tests passed. The combined legacy/configured partial inventory is
18906/49037; exact coverage remains 267/298 function bodies.
