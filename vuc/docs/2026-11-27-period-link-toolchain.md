# Period linker and library recovery — November 27

Follow-up to `2026-11-27-vcl-style-whole-elf-reconstruction.md`. The
February 2004 Knoppix archive supplies the installed Debian GCC 3.3.3
0pre3, binutils 2.14.90.0.7-5 and glibc 2.3.2.ds1-11 toolchain inputs.
`config/period_link_inputs.json` pins 17 SHA-256 digests and five package
manifest SHA-256 digests. Fourteen files also match their installed
package MD5 entries. The image has `binutils.list` but no installed
`binutils.md5sums`, so as, ld and libbfd have archive-only provenance;
we do not claim independent package authentication for these three.

Recovered inputs include crt1/crti/crtn, crtbegin/crtend, libgcc.a,
collect2, libc.so (the original GROUP script), libc_nonshared.a,
libc-2.3.2.so, libm-2.3.2.so, ld-2.3.2.so, libgcc_s.so.1,
libstdc++.so.5.0.5, as, ld and libbfd-2.14.90.0.7.so. No recovered
third-party executable or library is committed.

## Stronger independent runtime evidence

All eight original runtime bodies (398 bytes) now have matching genuine
period library/CRT sources. The five CRT functions match with the existing
relocation-aware runtime verifier. The recovered libc_nonshared.a contains
`elf-init.oS`, which provides `__libc_csu_init` (84/84, six relocations),
`__libc_csu_fini` (80/80, six relocations) and the original four-byte PIC
thunk. Its thunk is emitted in a genuine `.gnu.linkonce.t` section.
The two CSU bodies were previously independently reconstructed from C;
these new results establish the actual archival link owner instead. Do not
include LibcCsu.c in the final application object list when linking the
real libc_nonshared.a. No change to already credited function counts.

The 81 original versioned dynamic symbols match name, version, symbol type
and size in the four recovered shared libraries. This includes all original
copy-relocated objects. This is stronger evidence than SONAME equivalence;
it does not by itself establish the ordering of final linked symbols.
The plain non-TLS i386 libraries passed; no i686/TLS substitution is needed
for this particular check.

## Ordinary unstripped fixture link

Both archived binutils programs report 2.14.90.0.7 20031029 Debian GNU/Linux.
The original archived driver specs request `--eh-frame-hdr -m elf_i386`,
`/lib/ld-linux.so.2`, crt1/crti/crtbegin before application objects and
crtend/crtn after libraries. `scripts/link_period_objects.sh` follows that
order with the historical ld default script and explicitly named period
libraries, including the original libc GROUP contents. This avoids host
library lookup through libc.so's absolute paths. No custom linker script,
strip, synthetic sections or patched output.

Using the archived g++ driver/frontend, actual 0pre3 C++ and libc headers,
with the existing recovered GCC builtin-header directory as fallback,
compiled `probes/PeriodLinkSmoke.cpp` with `-O2 -frename-registers` and
the period assembler. The tracked fixture linked twice with identical
SHA-256 `11272dc39cf44553b7ab044a73ce1f55cc0415899ece1897b87d6181cfd64c8a`.
This is a test fixture hash, **not VUC's SHA**. Its dynamic dependency order
is exactly the original: libstdc++.so.5, libm.so.6, libgcc_s.so.1, libc.so.6.

All six original CRT DWARF section sizes are reproduced by ordinary linking:

| Section | Original and fixture bytes | Same-offset fixture bytes |
| --- | ---: | ---: |
| .debug_aranges | 120 | 108 |
| .debug_pubnames | 37 | 37 |
| .debug_info | 2696 | 2685 |
| .debug_abbrev | 312 | 312 |
| .debug_line | 611 | 599 |
| .debug_str | 1729 | 1729 |

Three sections are entirely byte-identical; the other differences need
rechecking after the real VUC layout is available. The fixture generated
all three unwind/exception sections, but these describe the fixture, not
VUC. It has only one application object, so `.comment`, symbol tables and
layout differ from VUC. Attempting to execute the fixture with the old
loader on the current Linux guest fails in rtld.c:1192 with a sysinfo DSO
assertion. This is a runtime compatibility blocker, not a link failure;
no claim of successful execution or full application build.

## Reproduction

Recover the inputs in a scratch directory (or verify an existing copy):

```sh
python3 vuc/scripts/recover_period_link_inputs.py --out tmp/knoppix-vuc-link
python3 vuc/scripts/recover_period_link_inputs.py --out tmp/knoppix-vuc-link --verify-only
```

In the existing i386-capable Linux oracle, configure the already recovered
archived g++ driver to use the recovered as executable with its adjacent
libbfd in LD_LIBRARY_PATH. Preserve the existing archived header flags.
The actual validation wrapper is `/tmp/vuc-period-link-smoke/g++-period`.
Its command uses `-B` for the period as directory, archived driver/frontend
and the GCC builtin headers, `-specs` for the archived specs, and the same
C++/libc include paths as the earlier `g++-full-driver`. The first smoke
compile lacked the builtin-header path and failed on stddef.h; restoring
that existing path fixed it. It still uses host fallback C include paths;
full hermetic compiler packaging remains to be done.

```sh
/tmp/vuc-period-link-smoke/g++-period -O2 -frename-registers -c \
  vuc/probes/PeriodLinkSmoke.cpp -o /tmp/vuc-period-link-smoke/tracked.o
sh vuc/scripts/link_period_objects.sh "$PWD/tmp/knoppix-vuc-link" \
  /tmp/vuc-period-link-smoke/replay /tmp/vuc-period-link-smoke/tracked.o
python3 vuc/scripts/audit_period_link.py --root "$PWD/tmp/knoppix-vuc-link" \
  --fixture /tmp/vuc-period-link-smoke/replay
```

Both existing single-object unit gates pass with this actual archived
compiler/assembler: Binder 19/19 and vuc_compiler 4/4. The stronger
individual function manifests and GAS 2.15 regression recipes stay
unchanged until a full historical replay is performed. No new application
function was promoted. Next: consolidate real units and common definitions,
package the complete compiler environment, create the historical CMake
source order and replace the independent fixture with an actual linked
VUC candidate. Final SHA verification remains separate.
