# VCL-style whole-executable reconstruction for VUC

## Final acceptance and division of responsibilities

VCL's proven CMake historical build uses 131 ordered C++ units, RH9 GCC
3.2.2-5, the historical assembler/linker and i686 glibc, common flags
`-O2 -frename-registers -fmerge-all-constants`, five per-unit exceptions,
and the default linker script. The build links normally, strips with the
historical toolchain and checks the resulting SHA-256. See
`../../docs/VCL_REPRODUCIBLE_BUILD.md` and `../../config/vcl-link-order.cmake`.
The linking order, not compilation scheduling, determines the layout.

VUC must follow the same source -> compiler -> object -> ordinary link ->
SHA approach, but the original VUC is **unstripped**. Do not copy VCL's strip
step, toolchain or flags without evidence. The target is 314338 bytes with
SHA-256 `14c77997057f279ab25a3591c6a379d6e4744f2b1551271d43602948c037d8cf`.

`scripts/elf_components.py --summary` accounts for every original file byte
without conflating function matches and generated structures. The reference
counts (not candidate scores) are:

| Component | File bytes |
| --- | ---: |
| Other named text (includes emitted templates) | 159865 |
| Generated initialization/cleanup text (66 named bodies) | 3212 |
| Runtime text (six unsized CRT bodies plus two CSU functions) | 398 |
| Text outside named extents (alignment and unclassified bytes) | 1965 |
| Initialized/read-only data | 87072 |
| Unwind/exception tables | 12136 |
| Constructor/destructor registration tables | 100 |
| Other linker/dynamic/runtime sections | 6908 |
| Symbol/debug/comment metadata | 40645 |
| Headers and non-section file bytes | 2037 |
| Total | 314338 |

BSS is 19780 virtual bytes, excluded from the file payload total. The named
text grouping is deliberately conservative; it does not assert that every
other named body is hand-written application code. `.eh_frame` (6904 bytes),
`.eh_frame_hdr` (1508) and `.gcc_except_table` (3724) must be emitted by the
historical compiler/linker from actual exception and object-lifetime
semantics. The same applies to jump tables, RTTI, virtual tables, alignment,
static constructors and template instantiations. No handwritten assembly,
raw binary payloads, copied original sections, artificial padding or
post-link patching. Reference maps are diagnostic inputs only.

## Historical runtime discovery

The existing independently verified runtime code is not yet a complete
historical runtime-object match. The later Debian glibc package used in the
runtime-function audit contains GNU AS 2.15, GCC 3.3.5 and `/build/buildd/`
DWARF provenance; the original VUC contains GNU AS 2.14.90.0.7, GCC 3.3.3
20031206 and `/home/drow/deb-cvs/nptl/` provenance. The original's four DWARF
compile units are glibc startup units, not VUC application debug builds.

The already authenticated February 9, 2004 Knoppix archive has installed
libc6-dev 2.3.2.ds1-11, binutils 2.14.90.0.7-5, and GCC/libstdc++
1:3.3.3-0pre3. Extended the existing archive extractor to retrieve the three
libc6-dev CRT objects using its pinned package MD5 manifest:

```sh
python3 vuc/scripts/recover_debian_0pre3.py --out tmp/knoppix-vuc-runtime --runtime-objects
```

All three were successfully extracted and matched the installed manifest.
Their SHA-256 values are:

| Object | SHA-256 |
| --- | --- |
| crt1.o | 11d1b6e5bceda0e66ee5eab1161ecf96c4da582a19106f6d284e73a43ce697ae |
| crti.o | 2b9de95b2703ed88828ebcf7102e42dc512f0851eb9e94575b25df145d132d43 |
| crtn.o | 7b009ce6e37c2a5fe9ea23d9ada0af03a3cecd214ae72aa9f933e293254a8b8a |

`readelf -wi` confirms the original glibc build path and assembler/compiler
producer strings. `.comment` in each contains the December 6 GCC tag.
This supports the period runtime hypothesis but does not yet authenticate
all relocations or the final linked debug section layout. Keep the existing
runtime-function gate unchanged. No recovered binaries are committed.

## Build milestones, in order

1. Recover and pin actual period link inputs: remaining GCC CRT objects,
   binutils (including default linker script), libstdc++/libgcc/glibc
   linker-facing files and import sizes. Reproduce the original CRT/debug
   provenance, dynamic dependency order and compiler comment multiplicity.
   Current GAS 2.15 configured probes remain useful diagnostics, not the
   final toolchain contract.
2. Consolidate each original application unit in `config/source_units.tsv`
   into a single coherent C++03 definition set. The 22 STT_FILE records
   establish the source-unit filename sequence and local ownership, not
   every global symbol assignment. Retain all protected exact/partial
   function gates while using `match_unit.py` to validate coexistence.
   Resolve ODR conflicts and eliminate overlapping match-only sources from
   the final link. Preserve original source basenames for the symbol table.
3. Create a separate historical VUC toolchain preset and ordered CMake
   source list, with one common compiler recipe and evidence-backed minimal
   per-unit exceptions. Build native VUC independently; do not break VCL's
   existing historical target. Do not link isolated probes as if they were
   independent original application objects.
4. Produce a complete normally linked unstripped ELF, then compare its
   actual sections, addresses, dynamic imports and relocations via
   `original_link_layout.py --compare-candidate`. Compare `.text`, data,
   exception tables and metadata separately to locate the first causal
   difference, not as interchangeable coverage credits. Use the reference
   inventory and strict per-function/data gates to guide source corrections.
5. Require the exact full SHA with CMake, independently of any original
   archive, and full byte comparison when the reference is available:

   ```sh
   cmake -DREVCL_BINARY=/path/to/rebuilt/vuc -P cmake/VerifyVucSha.cmake
   python3 vuc/scripts/whole_elf_gate.py --candidate /path/to/rebuilt/vuc
   ```

   No historical executable CMake target or CI acceptance is enabled yet:
   it must build a genuine linkable VUC before it can claim a passing SHA.
   Once exact, make the historical build reproducible in Docker and CI and
   audit every source-specific compiler exception as VCL does.

Current exact function count remains unchanged. This inventory measures
original components, not linked candidate byte coverage.
