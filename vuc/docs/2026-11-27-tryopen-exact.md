# November 27 — TryOpenFile exact through the recovered binder owner

`TryOpenFile(const char*)` at original address `0x0804ca30` now matches
**754/754 instruction bytes**, including all 44 genuine relocations, on
both recovered GAS-configured GCC 3.3.3 snapshots (20040125 and 20031206).
The preceding protected checkpoint was 716/754; this closes the remaining
38 bytes. The original size, original ELF, relocations and acceptance
rules are unchanged.

## Source reconstruction and causal evidence

The actual stream code is unchanged: construct `std::ifstream input(path)`;
return true on `!input.fail()`, false otherwise. The new
`src/TryOpenFileRecoveredOwner.cpp` includes `BindASTDeclRecoveredOwner.cpp`
after `<fstream>`, so the real preceding binder functions are compiled
in the original order (function call, statement, expression, lvalue,
declaration). The target uses its existing protected flags
`-O2 -frename-registers -falign-jumps=8`. The separate accepted binder
manifest still uses its own flags, and is not changed. The new source is
historical match-only: it intentionally overlaps those definitions, is
not a second linked implementation, and does not establish exactness of
the provisional lvalue body or of every sibling under the stream flags.

The `-da` comparisons between the previous 716-byte-match owner and the
new exact owner show the mechanism directly. In the `.27.peephole2`
dump, the first divergent register choice in the cleanup renamer sequence
is BB17's `basic_ifstream` vtable address (+12), stored at `[ebp-312]`:

| Owner | Peephole load / store UIDs | Peephole register | Renamed register |
| --- | --- | --- | --- |
| Old lvalue/Type-vector context | 2599 / 2600 | EDX | EAX |
| Exact recovered binder context | 2600 / 2601 | EAX | EDX |

The earlier renamer blocks through BB9 choose the same output registers
in both dumps (some UIDs differ by one). BB17's two other vtable-address
chains retain EBX and ECX, but the changed scratch input feeds subsequent
renaming decisions in BB18, BB20, BB22, BB29, BB27 and BB23. This is
consistent with the persistent GCC 3.3.3 peephole scratch-register search
state identified in the declaration-binder closure: `recog.c` uses static
`search_ofs`, while the renamer's per-function ticks are reset. No forced
registers, dummy functions, compiler edits or byte substitution were used.
The exact source-unit context is a verified construction, not proof of
the original author’s exact source spelling or full TU boundary.

## Prior negative controls (not promoted)

The preceding exploratory rounds left the selected checker, integer
assembler, declaration translator and scope vector untouched. Raw scratch
records remain available in the guest `/tmp/vuc-*-agent7/results.json` and
`/tmp/vuc-*-agent8/results.json`, with corresponding harnesses in `tmp/`.
The counts below refer to recorded trial rows, not distinct valid bodies.

| Experiment | Recorded rows | Best relevant result |
| --- | ---: | --- |
| Integer tail/reference lifetimes | 57 | common-return 7467-byte extent, copy/Add/c_str/AddL counts 32/24/79/3 |
| Integer shared return ownership | 48 | same call inventory; no authenticated bytes |
| Statement type lifetimes | 53 | 6119-byte extent, two incorrect switch targets |
| Statement array predicate | 32 | same two incorrect switch targets |
| Statement bitfield predicate | 32 | same two incorrect switch targets |
| Declaration cleanup paths | 60 | 1164/1170, 37 rejected candidates |
| Scope vector with real hash copy/clear owner | 48 | 733/746, exact BeginScope 140/140 |

No instruction-byte credit is granted for extent or call-count similarity.
The integer assembler's original copy/Add/c_str/AddL counts are
32/22/77/3, and the common-return variant is still too short. Preserve the
protected configurations and avoid repeating these grids without new
causal evidence.

## Reproduction

Compile the new exact manifest with either recovered snapshot and its
recorded flags, then run `vuc/scripts/match_probe.py` with
`vuc/config/try_open_file_exact_nov27.json`. Fresh isolated objects in the
oracle are `/tmp/tryopen-agent9.o` and `/tmp/tryopen-agent9-dec06.o`;
RTL dumps and objects from the tracked source and prior probe are retained
in `/tmp/vuc-tryopen-rtl-agent9/`.

The source-reconstructed exact inventory advances to 263 functions
(55,997 bytes), plus six independently verified runtime bodies (234 bytes),
for 269/298 total exact bodies (90.27%, 56,231 instruction bytes). There are
23 authenticated partials and six unresolved functions. Whole-ELF equality
remains unavailable.

## Final regression validation

- Both configured exact suites: 49/49 exact, 36,686/36,686 bytes.
- Both configured partial suites: 19/19 authenticated, 13,952/43,365
  bytes and zero regression failures.
- Generated combined inventory: 15,490/45,557 authenticated partial bytes.
- All 227 VUC unit tests pass; native macOS VUC object build and
  candidate-manifest CTest pass (101 native, 5 GCC-only and 30 match-only units).
- The legacy manifest and selected sources are unchanged; inventory generation
  reuses its verified partial report. No push or merge was performed.
