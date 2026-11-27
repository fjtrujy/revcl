# REVCL

REVCL develops two independent historical PlayStation 2 VU compiler
reconstructions: **VCL 1.4 beta 7** (complete and byte-exact) and
**VUC 2004.1** (ongoing, 280 of 298 named function bodies byte-exact,
including 274 reconstructed and 6 runtime;
[full function inventory](vuc/docs/FUNCTION_BYTE_MATCH_STATUS.md)).

The VCL reconstruction reproduces
the SHA-256 of the original stripped Linux i386 executable when built with the
period-correct Red Hat Linux 9 compiler and libraries.

The same C++ source builds natively on modern **Linux x86_64 / ARM64** and
**macOS Intel / Apple Silicon**. Modern binaries are checked with standalone
input fixtures, including exact generated-output hashes.

## Releases

Download native binaries for all six Linux/macOS builds and the original-
compatible, byte-exact Linux i386 build from the
[latest GitHub release](https://github.com/fjtrujy/revcl/releases/latest).
Future releases are built, tested, packaged and published automatically on
annotated version tags. See [release instructions](docs/RELEASING.md) for
dry-run validation, checksums, licensing details, and the tag-push process.

## Provenance and third-party rights

REVCL is an independent reverse-engineering project. It is not affiliated with,
endorsed by, or sponsored by Sony Interactive Entertainment. Sony, PlayStation,
and related marks belong to their respective owners.

**This repository does not include Sony's original executable, user manual,
archived third-party tool distributions, or the original binary's disassembly.**
The checksum below is a reference value, not a copy of the software. The MIT
license in this repository does not grant rights in Sony's original software,
its documentation, or other third-party materials.

## Build and test

CMake 3.23+ and a native 64-bit C++ compiler are required. Python is not needed
for the default CMake build and tests. This builds both the executable `vcl`
and the partial VUC object-library target `vuc`; it does not link a VUC
executable. To build one product's source objects alone, use
`cmake --build --preset macos --target vcl` or `--target vuc` (substitute your
platform preset). See [VUC project notes](vuc/README.md) for the current
state and historically byte-exact function verification process.

### Linux (x86_64 or ARM64)

```sh
cmake --preset linux-gcc
cmake --build --preset linux-gcc --parallel "$(sh scripts/ci/cpu-count.sh)"
ctest --preset linux-gcc --parallel "$(sh scripts/ci/cpu-count.sh)" --output-on-failure
```

Use `linux-clang` instead of `linux-gcc` to compile with Clang.

### macOS (Apple Silicon or Intel)

```sh
cmake --preset macos
cmake --build --preset macos --parallel "$(sh scripts/ci/cpu-count.sh)"
ctest --preset macos --parallel "$(sh scripts/ci/cpu-count.sh)" --output-on-failure
```

To use the default native toolchain without a preset:

```sh
cmake -S . -B build
cmake --build build --parallel "$(sh scripts/ci/cpu-count.sh)"
ctest --test-dir build --parallel "$(sh scripts/ci/cpu-count.sh)" --output-on-failure
```

CTest verifies the CLI, project consistency and eleven complete-output fixture
hashes. All six native compiler/architecture combinations are also tested in
[GitHub Actions](.github/workflows/vcl-modern.yml).

## Reproduce the historical Linux x86 executable

The historical compiler and libraries are independently fetched, verified
against pinned hashes, and assembled into a Docker image. Neither the original
Sony executable nor its disassembly is used as a build input.

On a Linux development machine with Docker:

```sh
sudo apt-get install -y cmake rpm2cpio cpio curl ca-certificates
bash scripts/ci/bootstrap_rh9.sh
docker build --platform linux/386 -t revcl-rh9 tools/rh9
cmake --preset historical
cmake --build --preset historical --parallel "$(sh scripts/ci/cpu-count.sh)"
ctest --preset historical --output-on-failure
```

The stripped output must have this exact SHA-256:

```text
83bee75205b5b0f37dbefc2c2769eba2c353befa532472c49aedb2ebaf168274
```

The original linked and stripped ELF is 482,736 bytes. Reproducibility is
verified directly by `cmake/VerifySha.cmake`; the SHA value is stored in
`tools/rh9/vcl.sha256`. No post-link binary patching is performed. See
[historical reproducible build details](docs/VCL_REPRODUCIBLE_BUILD.md).
The [magic-number and build-configuration audit](docs/MAGIC_NUMBERS_AND_BUILD_AUDIT.md)
documents recovered numeric domains and why link input order stays explicit.
The [enum-typed fields and compiler-flag follow-up](docs/ENUM_TYPES_AND_COMPILER_FLAGS.md)
explains the five remaining per-file compiler options and recovered typed fields.

## Development

The 131 C++ translation units are in `src/`. `config/vcl-link-order.cmake`
preserves their original object ordering and `config/build.json` preserves the
historical compiler options. The frozen fixtures are in `tests/oracle/`.
Reverse-engineering research material and third-party downloads are maintained
separately rather than redistributed here.

The [naming progress report](docs/NAMING_PROGRESS.md) tracks unresolved or
provisional file, class, struct, function, field, parameter and variable names.
It includes a fixed baseline and a repeatable update/check command so naming
progress can be reviewed in each commit. See the
[naming audit](docs/NAMING_AUDIT.md) and its owner-qualified review queues
for evidence and ABI-safe rename rules. Naming-only changes must preserve
the historical SHA.

## Contributing and licensing

See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for upstream provenance,
what is excluded from this repository, and the limits of its MIT license.
[CONTRIBUTING.md](CONTRIBUTING.md) describes how to submit code and tests
without adding proprietary or unreviewed reference materials.

The separate [VUC 2004.1 reconstruction](vuc/README.md) lives in `vuc/`.
Its source fragments have independent historical compiler/ABI requirements
and do not yet form a complete, linkable executable. No original VUC binaries
or extracted vendor distributions are committed or released.
