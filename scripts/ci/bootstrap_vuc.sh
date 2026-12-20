#!/bin/sh
# Run inside an x86-64 Linux environment with 32-bit execution support.
set -eu
cd "$(dirname "$0")/../.."
root="$PWD/tmp/vuc-toolchain"
compiler="$root/compiler-root"
period="$root/period-link"
mkdir -p "$root"
if [ ! -f "$root/complete" ]; then
    python3 vuc/scripts/recover_debian_0pre3.py --out "$compiler" --headers --libc-headers
    python3 vuc/scripts/recover_period_link_inputs.py --out "$period"
    touch "$root/complete"
fi
# Never trust an Actions cache without checking the pinned input hashes.
python3 vuc/scripts/recover_debian_0pre3.py --out "$compiler" --headers --libc-headers --verify-only
python3 vuc/scripts/recover_period_link_inputs.py --out "$period" --verify-only
mkdir -p "$root/bin" "$root/include" "$root/lib"
cp "$compiler/usr/bin/g++-3.3" "$root/bin/"
cp "$compiler/usr/lib/gcc-lib/i486-linux/3.3.3/cc1plus" "$compiler/usr/lib/gcc-lib/i486-linux/3.3.3/specs" "$root/bin/"
cp "$period/usr/bin/as" "$root/bin/"
cp "$period/usr/lib/libbfd-2.14.90.0.7.so" "$period/usr/lib/libstdc++.so.5.0.5" "$root/lib/"
ln -sf libstdc++.so.5.0.5 "$root/lib/libstdc++.so.5"
cp -R "$compiler/usr/include/." "$root/include/"
chmod +x "$root/bin/g++-3.3" "$root/bin/cc1plus" "$root/bin/as"
cat > "$root/g++-period" <<'WRAPPER'
#!/bin/sh
set -eu
root=$(CDPATH= cd -- "$(dirname "$0")" && pwd -P)
export LD_LIBRARY_PATH="$root/lib"
exec "$root/bin/g++-3.3" -B"$root/bin/" -nostdinc -nostdinc++ \
  -isystem "$root/include/c++/3.3" \
  -isystem "$root/include/c++/3.3/i486-linux" \
  -isystem "$root/include/c++/3.3/backward" \
  -isystem "$(gcc-12 -print-file-name=include)" \
  -isystem "$root/include" -isystem /usr/include -Wa,--32 "$@"
WRAPPER
chmod +x "$root/g++-period"
"$root/g++-period" --version
