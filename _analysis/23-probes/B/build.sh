#!/bin/bash
# bash _analysis/23-probes/B/build.sh B_SCRATCH SOFA_ZIP
set -eu
out=$1
src=$out/sofa/20231011/c/src
mkdir -p "$out"
. tests/sources.sh
clang++ -std=c++17 -O2 -Isrc -shared -fPIC $MDC_SRCS "$(dirname "$0")/bridge.cpp" -o "$out/mdc.so"

# Unmodified official SOFA C 2023-10-11, for the independent clock diagnostic only.
echo "375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538  $2" | shasum -a 256 -c -
unzip -nq "$2" 'sofa/20231011/c/src/*' -d "$out"
files=()
for f in "$src"/*.c; do
    case "$f" in */t_sofa_c.c) continue ;; esac
    files+=("$f")
done
clang -std=c99 -O2 -w -shared -fPIC -I"$src" "${files[@]}" -lm -o "$out/sofa.so"
clang -std=c99 -O2 -w -I"$src" "$src/t_sofa_c.c" "$out/sofa.so" -lm -o "$out/t_sofa_c"
"$out/t_sofa_c"
