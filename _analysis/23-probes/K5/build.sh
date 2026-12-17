#!/bin/bash
# bash _analysis/23-probes/K5/build.sh gates bench
set -euo pipefail
: "${S:?Set S to the scratch directory containing K/K5}"
O=$S/K/K5
. tests/sources.sh
export EM_CACHE=$O/em_cache
NDKBIN=$HOME/Library/Android/sdk/ndk/28.0.13004108/toolchains/llvm/prebuilt/darwin-x86_64/bin
for task in "$@"; do
case $task in
gates)
    test -d "$EM_CACHE" || cp -R "$S/../em_cache" "$EM_CACHE"
    bash tests/run_tests.sh > "$O/native.log" 2>&1
    bash tests/check_exports.sh > "$O/exports.log" 2>&1
    bash tests/check_wasm_split.sh > "$O/split.log" 2>&1
    emcc -std=c99 -O2 -w -c tests/third_party/astronomy/astronomy.c -o "$O/astronomy_wasm.o"
    em++ -std=c++17 -O2 -I. $MDC_SRCS $MDC_TESTS tests/third_party/catch2/catch_amalgamated.cpp \
        "$O/astronomy_wasm.o" -sALLOW_MEMORY_GROWTH=1 -sSTACK_SIZE=4MB -o "$O/mc_tests_wasm.js"
    node "$O/mc_tests_wasm.js" > "$O/web.log" 2>&1
    mkdir -p "$O/ndk"
    for target in aarch64-linux-android21 x86_64-linux-android21; do
        for f in $MDC_SRCS; do
            "$NDKBIN/clang++" --target=$target -std=c++17 -O2 -fno-exceptions -I. \
                -Wall -Wextra -Werror -pedantic-errors -c "$f" -o "$O/ndk/${f##*/}.$target.o"
        done
        "$NDKBIN/clang++" --target=$target -shared "$O/ndk"/*."$target".o -Wl,--no-undefined -o "$O/libmdc.$target.so"
        file "$O/libmdc.$target.so"
    done
    "$NDKBIN/clang" --target=aarch64-linux-android21 -std=c99 -O2 -w \
        -c tests/third_party/astronomy/astronomy.c -o "$O/astronomy_ndk.o"
    "$NDKBIN/clang++" --target=aarch64-linux-android21 -std=c++17 -O2 -I. $MDC_SRCS $MDC_TESTS \
        tests/third_party/catch2/catch_amalgamated.cpp "$O/astronomy_ndk.o" -llog -o "$O/mc_tests_android"
    file "$O/mc_tests_android" ;;
size)
    clang++ --version
    em++ --version
    for name in core astro full; do
        case $name in
        core) files=$MDC_CORE_SRCS ;;
        astro) files="$MDC_CORE_SRCS $MDC_ASTRO_SRCS" ;;
        full) files=$MDC_SRCS ;;
        esac
        clang++ -std=c++17 -Os -ffunction-sections -fdata-sections -Wl,-dead_strip -shared $files -o "$O/$name.dylib"
        size -m "$O/$name.dylib" > "$O/$name.size"
    done
    exports=$(grep -hoE 'MDC_API int mdc[A-Za-z]+' src/mdc.h src/mdc_astro.h | awk '{print "\"_" $3 "\""}' | paste -sd, -)
    em++ -std=c++17 -Oz -fno-exceptions -fno-rtti -I. $MDC_CORE_SRCS $MDC_ASTRO_SRCS \
        -o "$O/astro.js" -s MODULARIZE=1 -s WASM=1 -s EXPORT_NAME=Mdc -s 'ENVIRONMENT=web,node' \
        -s 'EXPORTED_RUNTIME_METHODS=["getValue","setValue"]' -s "EXPORTED_FUNCTIONS=[$exports,\"_malloc\",\"_free\"]"
    wc -c "$O/astro.wasm" ;;
bench)
    for opt in O2 Os; do
        clang++ -std=c++17 -$opt -I. tests/bench/bench.cpp $MDC_SRCS -o "$O/bench-$opt"
        "$O/bench-$opt" > "$O/$opt.txt"
    done ;;
esac
done
