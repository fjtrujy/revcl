#!/bin/sh
# Build a separate Dec06 GCC candidate with the actual GAS 2.15 feature probes.
# No compiler backend edits and no changes to the established oracle wrapper.
# The first argument is an existing bootstrap_dec06_gcc.sh source installation
# (including its documented modern-host compatibility fixes).
set -eu
if [ "$#" -ne 4 ]; then
    echo "usage: $0 DEC06_ROOT GAS_WRAPPER CXX_HEADERS NEW_BUILD_DIR" >&2
    exit 2
fi
root=$(cd "$1" && pwd -P)
gas=$(cd "$(dirname "$2")" && pwd -P)/$(basename "$2")
headers=$(cd "$3" && pwd -P)
mkdir -p "$4"
build=$(cd "$4" && pwd -P)
src="$root/gcc-82bacd9e1bfbbb138c1401ec85d4a7dd597836d5"
test -x "$src/configure"
test -x "$gas"
test -x "$root/old-bison/usr/bin/bison"
test "$build" != "$root/build"
printf '%s  %s\n' 519d85092d67b6814b21de47adbff98469e22152440c39423574c6736323efb4 "$root/gcc-dec06.tar.gz" | sha256sum -c
"$gas" --version | head -n 1 | grep -F '2.15'
jobs=$(getconf _NPROCESSORS_ONLN)
cd "$build"
# Do not reuse an unrelated configured build directory.
if [ -f Makefile ]; then
    test -f configure.log
    grep -Fq -- "--with-as=$gas" config.status
else
    "$src/configure" --target=i686-linux-gnu --disable-bootstrap --disable-multilib \
        --disable-nls --enable-languages=c,c++ --disable-libstdcxx --disable-libmudflap \
        --with-gnu-as --with-as="$gas" > configure.log 2>&1
fi
make -j"$jobs" all-libiberty > libiberty.log 2>&1
cd gcc
grep -q '^#define HAVE_GAS_MAX_SKIP_P2ALIGN 1' auto-host.h
grep -q '^#define HAVE_GAS_SHF_MERGE 1' auto-host.h
BISON_PKGDATADIR="$root/old-bison/usr/share/bison" \
    make -j"$jobs" xgcc cc1 cc1plus BISON="$root/old-bison/usr/bin/bison" \
    BOOT_CFLAGS='-O0 -fgnu89-inline' CFLAGS='-O0 -fgnu89-inline' > ../compiler.log 2>&1
make -j"$jobs" stmp-int-hdrs CFLAGS='-O0 -fgnu89-inline' > ../headers.log 2>&1
cat > "$build/g++-dec06-gas215-configured" <<EOF
#!/bin/sh
exec "$build/gcc/xgcc" -B"$(dirname "$gas")/" -B"$build/gcc/" \
    -x c++ -nostdinc++ -isystem "$headers" \
    -isystem "$headers/i486-linux" -isystem "$headers/backward" \
    -isystem /usr/include/i386-linux-gnu -isystem /usr/include \
    -Wa,--32 "\$@"
EOF
chmod +x "$build/g++-dec06-gas215-configured"
"$build/g++-dec06-gas215-configured" --version | head -n 1
echo 'GAS-configured candidate; original Debian 0pre3 compiler identity remains unverified.'
