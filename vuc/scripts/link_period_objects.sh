#!/bin/sh
# Diagnostic ordinary historical link. Input objects must be supplied in the
# recovered link order. Not a complete VUC build or a replacement for CMake.
# Uses an isolated Linux i386-capable environment; no host library installation.
set -eu
if [ "$#" -lt 3 ]; then
    echo "usage: $0 PERIOD_ROOT OUTPUT OBJECT [OBJECT ...]" >&2
    exit 2
fi
root=$(cd "$1" && pwd -P)
output=$2
shift 2
script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
python3 "$script_dir/recover_period_link_inputs.py" --out "$root" --verify-only >&2
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT HUP INT TERM
cp "$root/usr/bin/ld" "$work/ld"
chmod +x "$work/ld"
mkdir "$work/lib"
ln -s "$root/lib/ld-2.3.2.so" "$work/lib/ld-linux.so.2"
ln -s "$root/lib/libc-2.3.2.so" "$work/lib/libc.so.6"
ln -s "$root/lib/libm-2.3.2.so" "$work/lib/libm.so.6"
ln -s "$root/lib/libgcc_s.so.1" "$work/lib/libgcc_s.so.1"
ln -s "$root/usr/lib/libstdc++.so.5.0.5" "$work/lib/libstdc++.so.5"
gcc="$root/usr/lib/gcc-lib/i486-linux/3.3.3"
# Equivalent to the historical GCC specs and libc.so GROUP script. Use
# explicit period library paths rather than letting an absolute-path libc.so
# script find the guest's modern /lib. The original default ld script is used.
LD_LIBRARY_PATH="$root/usr/lib" "$work/ld" --eh-frame-hdr -m elf_i386 \
    -dynamic-linker /lib/ld-linux.so.2 -rpath-link "$work/lib" -o "$output" \
    "$root/usr/lib/crt1.o" "$root/usr/lib/crti.o" "$gcc/crtbegin.o" "$@" \
    "$work/lib/libstdc++.so.5" "$work/lib/libm.so.6" \
    "$work/lib/libgcc_s.so.1" "$gcc/libgcc.a" \
    --start-group "$work/lib/libc.so.6" "$root/usr/lib/libc_nonshared.a" --end-group \
    "$work/lib/libgcc_s.so.1" "$gcc/libgcc.a" "$gcc/crtend.o" "$root/usr/lib/crtn.o"
# Preserve .comment, .symtab, .strtab and CRT DWARF; VUC was not stripped.
