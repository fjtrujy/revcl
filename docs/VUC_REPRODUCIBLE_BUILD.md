# VUC 2004.1 reproducible build

## Reference

The complete original unstripped ELF32 i386 executable has 314,338 bytes.
Expected SHA-256:

```
14c77997057f279ab25a3591c6a379d6e4744f2b1551271d43602948c037d8cf
```

The full executable was first reproduced in `6f841c01` on December 12, 2026.
It was independently rebuilt using the archived Debian GCC wrapper and 17
pinned period linker inputs. Both SHA-256 and direct comparison passed.
The accepted ELF is built from 22 C++ translation units, with no binary
patching or copying of original executable data. VCL remains a separate
131-unit program with a different period GCC version.

## Root CMake modes

| Preset | Output | Toolchain |
| --- | --- | --- |
| `linux-gcc`, `linux-clang`, `macos` | `vcl`, `vuc` | Native 64-bit |
| `historical` | `vcl`, `vcl.stripped` | RH9 GCC 3.2.2 |
| `historical-vuc` | `vuc` | Archived Debian GCC 3.3.3 |

Native builds use the historical VUC unit source mapping without its old
compiler flags. `REVCL_VUC_NATIVE_ABI` selects host-sized layouts, arena
alignment, variadic formatting, and libc compatibility. The historical
build uses `vuc/scripts/build_byte_exact_vuc.py`, with the original source
filenames, common flags and per-unit exceptions in `vuc/config/build.json`,
period assembler and linker/runtime order. CMake
always checks the unstripped binary SHA-256 using `tools/vuc/vuc.sha256`.
The historical CTest suite also verifies that each remaining per-unit
compiler option is individually required. See [cleanup plan](VUC_CLEANUP_PLAN.md).

## Historical toolchain bootstrap

From the repository root, on an x86-64-capable Docker host:

```sh
sh scripts/ci/verify-vuc.sh
```

The Debian Bookworm container provides a modern i386-capable runtime and
GCC 12 builtin-header fallback. It obtains the archived 0pre3 frontend,
C++/libc headers and period link inputs from the pinned Knoppix archive.
Compiler files and installed package manifests use pinned SHA-256; individual
headers are checked against the authenticated package MD5 manifests. The
three binutils inputs have pinned archive-only provenance. A cached extraction
is reauthenticated before each use. No vendor VUC executable is downloaded
or used to build the program.

For an already prepared i386-capable Linux environment:

```sh
cmake --preset historical-vuc \
  -DREVCL_VUC_COMPILER=/path/to/g++-period \
  -DREVCL_VUC_PERIOD_ROOT=/path/to/period-link
cmake --build --preset historical-vuc
ctest --preset historical-vuc --output-on-failure
```

If the original ZIP is available locally at
`archive/upstream/vuc/downloads/X86linux_vuc2004_1.zip` before configuration,
CTest additionally runs `whole_elf_gate.py` and authenticates the reference
before comparing every byte. Otherwise it checks the pinned executable SHA.
The ZIP and extracted original executable must not be committed.

The ancient glibc loader is not compatible with every modern kernel.
Execution testing can use a modern i386 runtime and the authenticated
period `libstdc++.so.5`, as in the original-compiler fixture capture.

## Native regression tests

`vuc/tests/fixtures/output.sha256` records generated VCL file hashes from
the byte-exact original executable, run on Linux i386. The fixtures are
independently authored source files; no vendor source or binary is included.
CTest runs the native executable in separate working directories and compares
complete generated files, exit status, stdout and stderr. The native tests
need neither Python nor the vendor archive. These fixtures are regression
coverage, not a proof of all possible native behavior.

The old partial reconstruction manifests are preserved in the frozen
[research archive](../vuc/README.md#research-archive).
Some source checksums in those manifests were already stale at `6f841c01`
(for example `experimental_float4_assembler_accumulator_copy_regions.json`).
The isolated-function coverage audit is therefore not a current release gate;
the complete historical ELF SHA and native CTest suite are authoritative.

## Publication

Historical and native builds are tested in CI. VUC binary distribution is
subject to the original authors' separate terms, regardless of byte matching.
See [release policy](RELEASING.md) and [third-party notices](../THIRD_PARTY_NOTICES.md).

The expanded native suite also checks diagnostic status and output, module
export/import artifacts, and arena rollover against original-executable
fixtures. See `VUC_CLEANUP_PLAN.md` for the layout fixes and evidence.
