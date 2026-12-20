#!/usr/bin/env bash
# Reconstruct the exact Red Hat Linux 9 GCC 3.2.2-5 Docker build context.
# Run on Linux with curl, sha256sum, rpm2cpio and cpio installed.
# RPM payloads and the extracted rootfs stay untracked.
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$root"

manifest="tools/rh9/rpms.sha256"
# Historical RPMs are pinned by SHA-256; try mirrors in order until one
# serves every package byte-identically. rpmfind.net has been intermittently
# unreachable since late 2026; the ICM mirror carries the same RH9 archive.
mirror_urls=(
    "https://rpmfind.net/linux/redhat-archive/9/en/os/i386/RedHat/RPMS"
    "https://ftp.icm.edu.pl/pub/Linux/distributions/redhat/linux/9/en/os/i386/RedHat/RPMS"
)
mirror_update_urls=(
    "https://rpmfind.net/linux/redhat-archive/updates/9/en/os/i686"
    "https://ftp.icm.edu.pl/pub/Linux/distributions/redhat/linux/updates/9/en/os/i686"
)
test -s "$manifest"
mkdir -p tools/rh9/rpms

# Remember the last mirror that served a package so a dead primary host is
# skipped for the whole job instead of being retried per file.
base_mirror=0
update_mirror=0

while read -r expected path; do
    [[ "$expected" =~ ^[0-9a-f]{64}$ ]] || {
        echo "Invalid RPM SHA-256 entry: $expected" >&2
        exit 1
    }
    [[ "$path" =~ ^tools/rh9/rpms/[A-Za-z0-9.+_-]+\.(i386|i686)\.rpm$ ]] || {
        echo "Invalid RPM path: $path" >&2
        exit 1
    }
    if [[ -f "$path" ]] && echo "$expected  $path" | sha256sum --check --status; then
        echo "Verified existing $path"
        continue
    fi
    rm -f "$path" "$path.part"
    glibc_update=0
    if [[ "$path" == "tools/rh9/rpms/glibc-2.3.2-27.9.7.i686.rpm" ]]; then
        glibc_update=1
    fi
    if (( glibc_update )); then
        mirrors=("${mirror_update_urls[@]}")
        start=$update_mirror
    else
        mirrors=("${mirror_urls[@]}")
        start=$base_mirror
    fi
    fetched=0
    for ((i = start; i < ${#mirrors[@]}; i++)); do
        echo "Fetching $path from ${mirrors[i]}"
        # Historical mirrors occasionally reset TLS connections or go dark
        # entirely. Retry transport errors and transient HTTP responses with
        # bounded attempts; a mirror that fails here is skipped for the
        # remaining packages so one dead host cannot stall the whole job.
        if curl --fail --location --silent --show-error \
            --retry 5 --retry-all-errors --retry-delay 2 \
            --connect-timeout 20 --max-time 180 --retry-max-time 600 \
            --output "$path.part" "${mirrors[i]}/${path##*/}" && \
            echo "$expected  $path.part" | sha256sum --check --status; then
            fetched=1
            if (( glibc_update )); then
                update_mirror=$i
            else
                base_mirror=$i
            fi
            break
        fi
        echo "Mirror unavailable for $path: ${mirrors[i]}" >&2
    done
    if (( ! fetched )); then
        echo "All configured mirrors failed for $path" >&2
        exit 1
    fi
    mv "$path.part" "$path"
done < "$manifest"

sha256sum --check "$manifest"
rm -rf tools/rh9/rootfs
mkdir -p tools/rh9/rootfs

# The manifest's package order determines which RPM owns overlapping
# historical files. In particular, the RH9 i686 glibc security update MUST
# be last: its libc.so.6 exports give the original linker's imported STT_FUNC
# st_size words and restore exact native ELF SHA-256 without postprocessing.
# Extract each only after verifying its full RPM SHA-256.
while read -r _ path; do
    echo "Extracting $path"
    rpm2cpio "$path" | (cd tools/rh9/rootfs && cpio --extract --make-directories \
        --unconditional --quiet)
done < "$manifest"

mkdir -p tools/rh9/rootfs/tmp tools/rh9/rootfs/var/tmp
chmod 1777 tools/rh9/rootfs/tmp tools/rh9/rootfs/var/tmp
test -x tools/rh9/rootfs/usr/bin/g++
test -x tools/rh9/rootfs/bin/sh
echo "Historical Red Hat Linux 9 toolchain rootfs is ready"
