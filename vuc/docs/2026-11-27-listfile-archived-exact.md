# ListFile: exact archival compiler code sections

The existing genuine `src/ListFileRecoveredOwner.cpp` source now yields
`ListFile::Generate(const char*)` 1206/1206 at 0x0805a610, with 58
verified relocations and 262 shared literal bytes. The earlier 1114/1206
compatibility checkpoint remains intact. No production source changes
were needed. Automatic inlining with the actual archived Debian GCC
3.3.3-0pre3 frontend resolves all remaining differences:

```
-O2 -frename-registers -finline-functions
```

This confirms the recipe used in AsmOutput and ParseFile. The original
order of ordinary ListFile methods, the static initializer and the
compiler-emitted STL weak helpers coexist in one object.

| Address | Function | Exact bytes |
| --- | --- | ---: |
| 0805a5c0 | static initialization | 66 |
| 0805a610 | ListFile::Generate | 1206 |
| 0805aad0 | ListFile::PrintLine | 133 |
| 0805ab60 | ListFile::Print | 88 |
| 0805abc0 | ListFile::WriteToFile | 1071 |
| 0805aff0 | ListFile::GetNumLines | 18 |
| 0805b010 | __tcf_0 | 16 |
| 0805b020 | global initialization wrapper | 31 |
| 0805b040 | vector<string>::_M_insert_aux | 668 |
| 0805b2e0 | uninitialized_copy_aux | 161 |
| | Function bodies | 3458 |
| | Padding within .text | 58 |
| | Total emitted executable-section bytes | 3516 |

The new `config/units/ListFile.json` groups eight ordinary bodies in
`.text` (2687 bytes) and the two genuine `.gnu.linkonce.t` sections
(668 and 161 bytes). The gate checks the complete nonempty executable
section inventory/order, the exact body positions inside each section,
and every gap inside each section. It does NOT claim final inter-section
padding, COMDAT selection, unwind or complete object/ELF equivalence.
The shared literal mapping covers the original 256-byte zero buffer and
two strings (six bytes); it is used for every member, replacing the
old standalone PrintLine literal section assumption.

Both archived compiler wrappers (period GAS 2.14.90.0.7 and GAS 2.15)
independently reproduced all ten functions. The old compatibility
manifests and existing source ownership are retained. The new archive
suite grants only the previously partial Generate identity new credit.

## Reproduction

```
python3 vuc/scripts/match_unit.py \
  --compiler /tmp/vuc-period-link-smoke/g++-period \
  --unit vuc/config/units/ListFile.json --out /tmp/listfile-archived-unit
python3 vuc/scripts/match_candidates.py \
  --compiler /tmp/vuc-period-link-smoke/g++-period \
  --manifest vuc/config/archived_exact_candidates.json \
  --out /tmp/listfile-archived-exact
```

Repeat with `/tmp/vuc-debian-0pre3/g++-original-headers`. The optional
archived CMake test also checks the ListFile unit. The function inventory
is now 266 source-exact, six runtime-exact, 20 partial, six unresolved.
There is no complete linked VUC SHA match yet.

Other trials in this iteration explored automatic inlining in the
original translator unit and the actual type-formatting and stream
ownership of ExportSymbols. They have not produced a new protected
checkpoint. The six remaining Translate(ASTDecl*) bytes are still a
register-selection frontier. Preserve the exact compiler unit while
reconstructing ExportSymbols; do not score a matching extent alone.
