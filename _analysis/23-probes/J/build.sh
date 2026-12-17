#!/bin/bash
# Build inside an isolated copy. The split gate deletes only its named old outputs.
set -euo pipefail
. tests/sources.sh
J=$PWD/_analysis/23-probes/J
ndk=$HOME/Library/Android/sdk/ndk/28.0.13004108/toolchains/llvm/prebuilt/darwin-x86_64/bin
export EM_CACHE=${T:?}/em_cache
for id in "$@"; do
(
    cd "$T/$id"
    clang++ -std=c++17 -Os -ffunction-sections -fdata-sections -Wl,-dead_strip -shared $MDC_CORE_SRCS -o core.dylib
    size -m core.dylib > sections
    clang++ -std=c++17 -O2 -Wall -Wextra -Werror -pedantic-errors -Isrc $MDC_CORE_SRCS "$J/../PN/bench.cpp" -o bench
    clang++ -std=c++17 -O2 -Wall -Wextra -Werror -pedantic-errors -Isrc $MDC_SRCS "$J/search.cpp" -o search
    bash tests/check_wasm_split.sh > split.log
    for target in aarch64-linux-android21 x86_64-linux-android21; do
        "$ndk/clang++" --target="$target" -std=c++17 -O2 -fno-exceptions -Wall -Wextra -Werror -I. -shared -Wl,--no-undefined $MDC_SRCS -o "libmdc.$target.so"
    done
    file libmdc.*.so
)
done
