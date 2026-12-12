#!/bin/sh
# Native-only diagnostic build. Leak detection is deliberately excluded from
# the address check because the legacy compiler retains arena allocations.
set -eu
cd "$(dirname "$0")/../.."
mode=${1:-address}
case "$mode" in
  address) flags=-fsanitize=address ;;
  undefined) flags=-fsanitize=address,undefined ;;
  *) echo "usage: $0 [address|undefined]" >&2; exit 2 ;;
esac
build="tmp/cmake/vuc-sanitize-$mode"
cmake -S . -B "$build" -DCMAKE_CXX_COMPILER="${CXX:-clang++}" \
    -DCMAKE_CXX_FLAGS="$flags -fno-omit-frame-pointer -g"
cmake --build "$build" --target vuc --parallel "$(sh scripts/ci/cpu-count.sh)"
ASAN_OPTIONS=detect_leaks=0 UBSAN_OPTIONS=halt_on_error=1 \
    ctest --test-dir "$build" -R '^vuc-' --output-on-failure
