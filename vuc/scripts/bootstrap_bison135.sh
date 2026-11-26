#!/bin/sh
# Restore the independently archived Bison 1.35 grammar generator.
set -eu
cache=${1:-"$HOME/.cache/vuc-toolchain/bison135"}
mkdir -p "$cache/root"
file=bison_1.35-3_i386.deb
digest=a144025db0f2e05b713fcecaba98996a2b0da1158c18b2af9996338c5cb58dc7
if [ ! -f "$cache/$file" ]; then
    curl --fail --location --show-error --silent --retry 2 \
        "https://archive.debian.org/debian/pool/main/b/bison/$file" \
        --output "$cache/$file"
fi
printf '%s  %s\n' "$digest" "$cache/$file" | sha256sum --check
dpkg-deb --extract "$cache/$file" "$cache/root"
