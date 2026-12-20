#!/bin/sh
# Native VCL sanitizer acceptance, including all original-output fixtures.
set -eu
cd "$(dirname "$0")/../.."
mode=${1:-leaks}
detect_leaks=0
case "$mode" in
  address) flags=-fsanitize=address ;;
  undefined) flags=-fsanitize=address,undefined ;;
  leaks) flags=-fsanitize=address,undefined; detect_leaks=1 ;;
  *) echo "usage: $0 [address|undefined|leaks]" >&2; exit 2 ;;
esac
build="tmp/cmake/vcl-sanitize-$mode"
cmake -S . -B "$build" -DCMAKE_CXX_COMPILER="${CXX:-clang++}" \
    -DCMAKE_CXX_FLAGS="$flags -fno-omit-frame-pointer -g"
cmake --build "$build" --target vcl --parallel "$(sh scripts/ci/cpu-count.sh)"
ASAN_OPTIONS=detect_leaks="$detect_leaks" UBSAN_OPTIONS=halt_on_error=1 \
    ctest --test-dir "$build" -E '^vuc-' --output-on-failure
