# VUC 2004.1

VUC compiles a C-like language into VCL for PlayStation 2 Vector Units. The
historical Linux i386 executable was matched in full on December 12, 2026
(commit `6f841c01`): **314,338/314,338 bytes**, SHA-256
`14c77997057f279ab25a3591c6a379d6e4744f2b1551271d43602948c037d8cf`.

## Build and test

Configure from the repository root using CMake 3.23+:

```sh
cmake -S . -B build
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

This creates `build/vcl` and `build/vuc`. To compile only VUC, add
`--target vuc` to the build command. Run `./build/vuc` for the banner; invoke
it with a relative source-file path to generate a `.vcl` file. VUC preserves
the original CLI, including its option parsing and exit codes.
Native CTest fixtures compare generated output hashes with the original
compiler. Native-specific portability changes are guarded by `REVCL_VUC_NATIVE_ABI`;
shared structural corrections are accepted only after the historical ELF
comparison passes.

## Historical reproduction

Use `sh scripts/ci/verify-vuc.sh` from the repository root, or configure
`cmake --preset historical-vuc` on an i386-capable Linux host with the
archived compiler wrapper and pinned linker/runtime root. See
[reproduction details](../docs/VUC_REPRODUCIBLE_BUILD.md). The optional
reference archive path is
`archive/upstream/vuc/downloads/X86linux_vuc2004_1.zip`; the original member
is `X86linux_vuc2004_1/vuc`. It is not required for SHA-only CI verification.

The canonical source order is `config/source_units.tsv`. Each of the 22
historical files now has its original basename in `src/`. The native build
adds `NativeCompatibility.cpp`; historical common flags and per-unit exceptions
are in `config/build.json`.

## Cleanup and reconstruction history

See the [post-reconstruction cleanup plan](../docs/VUC_CLEANUP_PLAN.md) for
semantic naming, enum domains, canonical headers and build simplification.
The [whole-ELF status](docs/FUNCTION_BYTE_MATCH_STATUS.md) supersedes the older
function-level checkpoint scores.

## Research archive

The complete pre-cleanup VUC research tree (including the old source names,
probes, manifests, tests and dated notes) is preserved at Git revision
`2c1ab178862848185989a5c66400f49ae7d4f855`. To inspect or reproduce those
experiments without changing the production checkout, run from the root:

```sh
git worktree add --detach ../revcl-vuc-research 2c1ab178862848185989a5c66400f49ae7d4f855
```

The [source inventory](../docs/vuc-cleanup-source-inventory.tsv) identifies
each archived path and the canonical replacement for production owners.
Historical reference ZIPs and toolchain caches are not tracked; provide those
separately if reproducing the old audits. The archived experiments retain their
original source bytes and paths, including pre-existing stale partial-manifest
checksums; they are not current production gates.

See [third-party notices](../THIRD_PARTY_NOTICES.md) for original VUC authorship
and licensing restrictions. Binary publication is disabled by default pending
redistribution clearance; byte equality alone does not grant those rights.
