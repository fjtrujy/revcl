#!/bin/sh
# Native-only sanitizer build. The leaks mode requires a host supporting
# LeakSanitizer and runs the full address/undefined/leak acceptance gate.
set -eu
cd "$(dirname "$0")/../.."
mode=${1:-address}
detect_leaks=0
case "$mode" in
  address) flags=-fsanitize=address ;;
  undefined) flags=-fsanitize=address,undefined ;;
  leaks) flags=-fsanitize=address,undefined; detect_leaks=1 ;;
  *) echo "usage: $0 [address|undefined|leaks]" >&2; exit 2 ;;
esac
build="tmp/cmake/vuc-sanitize-$mode"
cmake -S . -B "$build" -DCMAKE_CXX_COMPILER="${CXX:-clang++}" \
    -DCMAKE_CXX_FLAGS="$flags -fno-omit-frame-pointer -g"
cmake --build "$build" --target vuc vuc-ownership-test vuc-value-test vuc-corpus-generator --parallel "$(sh scripts/ci/cpu-count.sh)"
ASAN_OPTIONS=detect_leaks="$detect_leaks" UBSAN_OPTIONS=halt_on_error=1 \
    ctest --test-dir "$build" -R '^vuc-' --output-on-failure
