# Original January 2004 Debian compiler recovery

The February 9, 2004 Knoppix 3.3 English ISO preserves the installed Debian
packages that were missing from the package archives. Source:
https://archive.org/details/knoppix-v-3.3-2004-02-09-en

The archive lists a 733800448-byte ISO with MD5
`b3612e0c00a433937948dbd257caf9fa`. HTTP range extraction found its cloop
filesystem at byte 1566720, with 65536-byte uncompressed blocks. The installed
`var/lib/dpkg/status` identifies gcc-3.3, g++-3.3, cpp-3.3 and
libstdc++5-3.3-dev as `1:3.3.3-0pre3`. The extracted i386 C++ frontend reports:

```
GNU C++ version 3.3.3 20040125 (prerelease) (Debian) (i486-linux)
        compiled by GNU C version 3.3.3 20040125 (prerelease) (Debian).
```

The extracted frontend and driver match the installed g++-3.3 MD5 manifest.
Their SHA-256 digests are:

- cc1plus: `8b043cac489ce79af10b684a9d6eeb0e27e9b673b09976ceb2de15661a7dfdb5`
- g++-3.3: `f02049d55a1c56dc26fa58338921037c2dd7a64fdcf1f19871fddc88bd599f7e`

All 186 C++ headers listed in the installed development-package MD5 manifest
were extracted and individually checked. Of these, 171 match our Debian
3.3.5 compatibility header files; the remaining 15 differ or are absent in
that tree. The recovered c++config.h specifies `__GLIBCPP__ 20040125` and
`_GLIBCPP_VERSION "3.3.3"`.

This is strong archival provenance and checksum consistency, not a signed
original Debian .deb verification. No compiler binaries or headers are
committed. The December 6 build remains unrecovered as a binary.

## Reproduction

`vuc/scripts/recover_debian_0pre3.py --out tmp/debian-0pre3 --headers`
extracts files without mounting the image. Use `--url` for a mirror of the
same ISO if necessary. The script pins SHA-256 digests for binaries and
package records, validates cloop geometry and HTTP range responses, and
verifies each extracted header against the pinned installed MD5 manifest.
Run downloaded executables only in the isolated Linux oracle guest.

For the controlled experiment, copy the verified cc1plus into a new guest
scratch directory and mark it executable. Clone the existing GAS-configured
January wrapper, adding `-B<scratch-directory>/` before its original GCC
`-B` directory so the driver selects the archived frontend. Keep GAS 2.15
and the current compatibility system headers. For the original-header
variant, replace the three C++ include paths with the extracted
`usr/include/c++/3.3`, its `i486-linux` and `backward` subdirectories.
The original driver was extracted but the experiments retain the existing
xgcc driver to isolate frontend/header changes.

## Initial results

With the original Debian frontend and our prior compatibility headers:

- All 41 GAS-configured exact candidates pass (24953/24953 instruction bytes).
- All 26 GAS-configured partial candidates reproduce precisely their existing
  scores (23336/54937 instruction bytes), no regressions or improvements.
- Translate(ASTDecl*) retains 1164/1170 and the same six mismatching offsets.
- script_error retains 155/161 with `-fno-merge-constants` (necessary for
  the legacy literal-section recipe).
- Scope vector insertion retains 733/746, with identical mismatch offsets.
- The unmodified legacy regression recipe is not compatible with the
  configured archived frontend's merged literal sections: 18 of 38 probes
  fail authentication. This is not a regression in the protected manifests.
  Do not replace the legacy wrapper or loosen its comparator.

With the original headers, all 26 configured partial candidates again
reproduce 23336/54937, with zero unverified results and zero regressions.
The two legacy near-exact probes independently retain 155/161 and 733/746
respectively. The original C library headers,
complete system environment, and link recipe are not yet authenticated.

## Source experiments in this session

Before finding the archived compiler, the following source-shape grids were
completed without improving the protected checkpoints. They are genuine
source controls, not acceptance candidates; rejected extents, relocation
or table mismatches are not byte credit.

| Experiment | Cases | Best protected bytes |
|---|---:|---:|
| Diagnostic inlining policy | 54 | 155/161 |
| Declaration templated stack | 40 | 1164/1170 |
| Declaration scope lifetime | 75 | 1164/1170 |
| Scope vector exception contract | 56 | 733/746 |
| Module statement/list owner | 24 | 649/673 |
| Import binder/stream owner | 24 | 716/754 |
| Expression constructor factories | 35 | 2335/2501 |
| Declaration binder templated owner | 40 | 2544/2726 |
| Lvalue binder case owners | 72 | 461/911 |

Do not repeat these unchanged grids. The archived frontend result provides
stronger evidence that the remaining differences are source/context or
other environment differences, rather than solely the Debian GCC version.
The protected exact manifests, partial floors and total inventory remain
unchanged until a new strict comparison demonstrates an improvement.
