# November 26: zero-st_size runtime function recovery

The canonical VUC ELF contains six named .text STT_FUNC symbols whose
st_size is zero. None is an empty body or alias. The raw functions.tsv
remains unchanged; function_status.tsv records effective extents and a
separate elf_size field. The original binary is untouched.

| Function | Address | Extent | Original trailing alignment | Relocations | Independent origin |
| --- | --- | ---: | ---: | ---: | --- |
| _start | 0x08049a20 | 34 | 2 | 4 | glibc crt1.o |
| call_gmon_start | 0x08049a44 | 34 | 10 | 2 | glibc crti.o |
| __do_global_dtors_aux | 0x08049a70 | 62 | 2 | 5 | GCC crtbegin.o |
| frame_dummy | 0x08049ab0 | 52 | 12 | 4 | GCC crtbegin.o |
| __i686.get_pc_thunk.bx | 0x08072020 | 4 | 12 | 0 | GCC-generated LibcCsu.c PIC thunk |
| __do_global_ctors_aux | 0x08072030 | 48 | 0 | 2 | GCC crtend.o |

All 234 instruction bytes match; 38 inter-function alignment bytes are
excluded. Each extent is bounded by its final ret (hlt for _start) and
next original function/section boundary; the archived CRT objects have
the same zero size metadata. The original .rel.dyn GLOB_DAT entry for
__gmon_start__ supplies the profiling-hook GOT offset. Other relocations
resolve to independently named original symbols, including the CRT
constructor/destructor sentinel and weak Java class registration hook.

The candidate objects come from Debian's archived GCC 3.3.5-13 i386
package and glibc libc6-dev 2.3.2.ds1-22sarge6 i386 package. The latter is
pinned to SHA-256 b983208433d0f77a276d64283eb88bc54d8f8ec2eb0747f8bf1849bf36ce7e38.
The original package revision used to link VUC remains unproven;
the function-level equivalence of these replacement runtime objects is
verified, not equivalence of the entire startup/linker image.

The PIC thunk is generated without handwritten assembly when compiling
the independently exact LibcCsu.c with -xc -O2 -fPIC. Both genuine local
calls identify the same four-byte trailing body. Both January 25 and
December 6 GCC snapshots pass the runtime audit, with identical reports.

Reproduce inside the Linux i386-capable oracle:

```sh
sh vuc/scripts/bootstrap_runtime_objects.sh
python3 vuc/scripts/recover_runtime_functions.py \
  --compiler /tmp/vuc-gcc333-jan25-gas215-configured/g++-jan25-gas215-configured
python3 vuc/scripts/recover_runtime_functions.py \
  --compiler /tmp/vuc-gcc333-dec06-gas215-configured/g++-dec06-gas215-configured
```

No runtime binary is committed. The ordinary source matcher is unchanged
and still rejects zero-sized function candidates. A distinct RUNTIME_EXACT
category preserves the distinction between independently recovered toolchain
code and accepted source-manifest functions. Runtime recovery is not an
additional application source decompilation. The total is 259/298 exact
bodies, comprising 253 source matches and six runtime matches. After the runtime audit, 23 partials and 16 unresolved
application symbols remained.
The subsequent statement assembler checkpoint brings those counts to 24
and 15. Whole-ELF matching is not available.
