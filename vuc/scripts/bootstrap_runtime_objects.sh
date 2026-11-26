#!/bin/sh
# Restore the independently packaged runtime objects, without installing them.
set -eu
cache=${1:-"$HOME/.cache/vuc-toolchain"}
script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
# The GCC runtime objects are already part of the pinned compatibility package.
sh "$script_dir/bootstrap_compat_gcc.sh" "$cache/gcc335"
mkdir -p "$cache/glibc232/root"
file=libc6-dev_2.3.2.ds1-22sarge6_i386.deb
digest=b983208433d0f77a276d64283eb88bc54d8f8ec2eb0747f8bf1849bf36ce7e38
if [ ! -f "$cache/glibc232/$file" ]; then
    curl --fail --location --show-error --silent --retry 2 \
        "https://archive.debian.org/debian/pool/main/g/glibc/$file" \
        --output "$cache/glibc232/$file"
fi
printf '%s  %s\n' "$digest" "$cache/glibc232/$file" | sha256sum --check
dpkg-deb --extract "$cache/glibc232/$file" "$cache/glibc232/root"
