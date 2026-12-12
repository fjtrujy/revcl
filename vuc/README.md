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
compiler. Native portability fixes are guarded by `REVCL_VUC_NATIVE_ABI`;
the historical compiler does not see those changes.

## Historical reproduction

Use `sh scripts/ci/verify-vuc.sh` from the repository root, or configure
`cmake --preset historical-vuc` on an i386-capable Linux host with the
archived compiler wrapper and pinned linker/runtime root. See
[reproduction details](../docs/VUC_REPRODUCIBLE_BUILD.md). The optional
reference archive path is
`archive/upstream/vuc/downloads/X86linux_vuc2004_1.zip`; the original member
is `X86linux_vuc2004_1/vuc`. It is not required for SHA-only CI verification.

The canonical source order is `config/source_units.tsv`; unit configurations
in `config/units/` select the consolidated owners and retain earlier research
flags. Production historical flags live in `config/build.json`.
The root build uses these same owners (plus a native-only compatibility unit).
Experimental fragments and function manifests remain available for research,
but they are not the current build or acceptance gate.

## Cleanup and reconstruction history

See the [post-reconstruction cleanup plan](../docs/VUC_CLEANUP_PLAN.md) for
semantic naming, enum domains, canonical headers and build simplification.

The [function-match inventory](docs/FUNCTION_BYTE_MATCH_STATUS.md) preserves
the previous isolated-function checkpoint ledger for reproducibility. Whole-ELF
equality supersedes those partial scores: all 298 named text symbols, runtime,
exception data, padding, linker metadata and all other original bytes match.
For historical research, see the dated [notes](docs/), [probes](probes/),
[matching scripts](scripts/) and [research tests](tests/). Earlier notes and
prompts describe their own dated state, not the current completion status.
The previous detailed progress log remains available in the
[pre-integration README](https://github.com/fjtrujy/revcl/blob/6f841c010f9e9c0c05606aa72d3b8f65e7b9af0a/vuc/README.md).

See [third-party notices](../THIRD_PARTY_NOTICES.md) for original VUC authorship
and licensing restrictions. Binary publication is disabled by default pending
redistribution clearance; byte equality alone does not grant those rights.
