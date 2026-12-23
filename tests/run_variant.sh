#!/bin/bash
# Build the whole suite another way and run it. tests/run_all.sh runs every variant this machine can
# build, and the CI jobs of .github/workflows/tests.yml call the same script.
# Usage:  tests/run_variant.sh VARIANT
#   x86         x86-64 code, as on GitHub's machines, run on an Apple processor through Rosetta.
#               Those machines have no fused multiply-add here, so results can differ in the last digits.
#   sanitizers  with AddressSanitizer and UndefinedBehaviorSanitizer
#   node        WebAssembly under Node.js, with musl's math library (needs Emscripten and node)
#   android     link only: the library for arm64 and x86-64 and the suite for arm64, API 21 (needs the
#               NDK: ANDROID_NDK_LATEST_HOME, or Android Studio's newest one on macOS)
# Exit status 3: a tool this variant needs is not installed.
set -euo pipefail
cd "$(dirname "$0")/.."
. tests/sources.sh
VARIANT=${1:?usage: tests/run_variant.sh x86|sanitizers|node|android}
OUT=tests/.build/variant_$VARIANT
ASTRONOMY=tests/third_party/astronomy/astronomy.c
CATCH=tests/third_party/catch2/catch_amalgamated.cpp

missing() {
    echo "run_variant: $VARIANT needs $1"
    exit 3
}
# Objects of the library, the tests and the vendored code, from: C compiler, C++ compiler, flags for both.
suite_objects() {
    local cc=$1 cxx=$2
    shift 2
    # shellcheck disable=SC2086 # the lists are whitespace-separated paths
    printf '%s\n' $MDC_SRCS $MDC_TESTS "$CATCH" | mdc_compile "$OUT" "$cxx" -std=c++17 -I. "$@"
    "$cc" -std=c99 -w "$@" -c "$ASTRONOMY" -o "$OUT/astronomy.c.o"
}

case $VARIANT in x86 | sanitizers | node | android) ;; *)
    echo "run_variant: unknown variant $VARIANT" >&2
    exit 2
    ;;
esac
# Old outputs go first, so that a failed build cannot run an older program.
mkdir -p "$OUT"
rm -f "$OUT"/*.o "$OUT"/*.so "$OUT"/part*.txt "$OUT"/suite "$OUT"/suite.*

case $VARIANT in
x86)
    [ "$(uname)" = Darwin ] || missing "macOS with Rosetta"
    suite_objects clang clang++ -arch x86_64 -O2 -DMDC_ORACLE_STRICT=1
    clang++ -arch x86_64 "$OUT"/*.o -o "$OUT/suite"
    mdc_run_suite "$OUT" "$OUT/suite"
    ;;
sanitizers)
    # The vendored C code is instrumented too, so that problems in it are reported.
    FLAGS=(-O1 -g -fsanitize=address,undefined -fno-sanitize-recover=undefined)
    suite_objects clang clang++ "${FLAGS[@]}"
    clang++ "${FLAGS[@]}" "$OUT"/*.o -o "$OUT/suite"
    mdc_run_suite "$OUT" "$OUT/suite"
    ;;
node)
    command -v em++ > /dev/null || missing "Emscripten (em++)"
    command -v node > /dev/null || missing "node"
    # Emscripten's default exception mode: -fwasm-exceptions needs compiler-rt rebuilt in a writable
    # cache on some SDKs, and this variant tests the math library, not exceptions.
    suite_objects emcc em++ -O2
    em++ -O2 "$OUT"/*.o -sALLOW_MEMORY_GROWTH=1 -sSTACK_SIZE=4MB -o "$OUT/suite.js"
    # Some sweeps assert more when a computed value meets a condition, so the count of assertions can
    # differ from the native suite's.
    mdc_run_suite "$OUT" node "$OUT/suite.js"
    ;;
android)
    NDK=${ANDROID_NDK_LATEST_HOME:-$(ls -d "$HOME"/Library/Android/sdk/ndk/* 2> /dev/null | sort -V | tail -1)}
    [ -n "$NDK" ] || missing "the Android NDK (set ANDROID_NDK_LATEST_HOME)"
    BIN=$(echo "$NDK"/toolchains/llvm/prebuilt/*/bin)
    echo "run_variant: NDK $NDK"
    # --target instead of the NDK's wrappers, which exist for some API levels only.
    for target in aarch64-linux-android21 x86_64-linux-android21; do
        # shellcheck disable=SC2086
        printf '%s\n' $MDC_SRCS | mdc_compile "$OUT" "$BIN/clang++" --target=$target -std=c++17 -O2 -fno-exceptions -I.
        "$BIN/clang++" --target=$target -shared "$OUT"/*.o -o "$OUT/libmdc.$target.so"
        rm -f "$OUT"/*.o
    done
    suite_objects "$BIN/clang" "$BIN/clang++" --target=aarch64-linux-android21 -O2
    # -llog: Catch2's debug-console path calls __android_log_write.
    "$BIN/clang++" --target=aarch64-linux-android21 "$OUT"/*.o -llog -o "$OUT/suite"
    # Not run here, so Android's math library is not exercised.
    file "$OUT/suite"
    ;;
esac
echo "run_variant: $VARIANT OK"
