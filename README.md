# REVCL

REVCL reconstructs two historical PlayStation 2 Vector Unit tools from C++:
**VCL 1.4 beta 7** (VU assembly compiler) and **VUC 2004.1** (C-like
language compiler producing VCL). Both complete historical executables have
been independently rebuilt and verified byte-for-byte.

| Tool | Historical compiler | ELF size | Match |
| --- | --- | ---: | --- |
| VCL 1.4 beta 7 | Red Hat Linux 9 GCC 3.2.2 | 482,736 bytes (stripped) | 100% |
| VUC 2004.1 | Archived Debian GCC 3.3.3 | 314,338 bytes (unstripped) | 100% |

The root CMake project builds native `vcl` and `vuc` executables for modern
64-bit Linux and macOS. Historical reproduction uses separate toolchains
because the original compiler versions and ELF layouts differ.

## Releases

See the [latest GitHub release](https://github.com/fjtrujy/revcl/releases/latest).
Version tags trigger six native platform/compiler builds and both historical
SHA-256 gates. VUC binary publication is subject to its separate redistribution
terms; it is disabled by default until the maintainers document clearance.
See [release instructions](docs/RELEASING.md) for details.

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

CMake 3.23+ and a native 64-bit C++ compiler are required. No Python is
needed for the default build or native CTests. A single configuration builds
both executables from the root `CMakeLists.txt`. Use `--target vcl` or
`--target vuc` to build only one. VUC consumes the 22 consolidated source units
from its historical source-order manifest; its old probe/fragment files are
not linked into the executable.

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

CTest verifies both CLIs, VCL's eleven complete-output fixture hashes, and
thirty-nine VUC generated-output fixture hashes, seven diagnostic cases, a
native ownership test, five native Value test groups, and module export/import
output hashes captured from the original compiler. Fifty-eight native-only
VUC boundary tests and a deterministic 378-input mutation corpus cover long
inputs, malformed modules, scanner termination, empty control flow, arithmetic
errors, expression depth and file I/O. Three additional VCL ownership tests
cover preprocessing, output/label files and partial decoding.
[GitHub Actions](.github/workflows/vcl-modern.yml) runs both programs through
the six native compiler/architecture combinations. Separate Linux sanitizer
jobs run VUC and VCL with AddressSanitizer, UndefinedBehaviorSanitizer and
LeakSanitizer enabled (`sh scripts/ci/sanitize-vuc.sh leaks` and
`sh scripts/ci/sanitize-vcl.sh leaks`).

## Reproduce the historical Linux i386 executables

### VCL 1.4 beta 7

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

### VUC 2004.1

On an x86-64-capable Docker host (native or emulated):

```sh
sh scripts/ci/verify-vuc.sh
```

This bootstraps the authenticated archived GCC 3.3.3 and historical Debian
assembler/linker inputs, runs `cmake --preset historical-vuc`, builds and tests
the unstripped `tmp/cmake/historical-vuc/vuc`. The SHA-256 must equal:

```text
14c77997057f279ab25a3591c6a379d6e4744f2b1551271d43602948c037d8cf
```

If the original ZIP is separately available at the path specified in
[vuc/README.md](vuc/README.md), CTest also compares every byte directly.
The original executable is not a build input. No post-link patching is used.
See [VUC reproducible build details](docs/VUC_REPRODUCIBLE_BUILD.md).

## Development

The 131 VCL C++ translation units are in `src/`. `config/vcl-link-order.cmake`
preserves their original object ordering and `config/build.json` preserves the
historical compiler options. The frozen VCL fixtures are in `tests/oracle/`. VUC uses the 22 units selected by
`vuc/config/source_units.tsv` directly from `vuc/src/`; its fixture
hashes are in `vuc/tests/fixtures/`.
The VUC reconstruction experiments are preserved in a frozen Git revision
(see [research archive](vuc/README.md#research-archive)); only the production
source and current verification tools are in the working tree. Third-party
downloads remain local.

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

The [VUC 2004.1 reconstruction](vuc/README.md) has its own historical ABI
and licensing constraints. Neither vendor distribution is committed.
