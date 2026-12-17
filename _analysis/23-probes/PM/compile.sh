#!/bin/bash
# Called from the project root. Compile copies once except the varied translation unit.
set -eu
. tests/sources.sh
P="$PWD/_analysis/23-probes/PM"
cd "$W"
mkdir -p opt small
for src in $MDC_CORE_SRCS; do
    case "$src" in *lunar_series.cpp) continue;; esac
    unit=$(basename "$src" .cpp)
    clang++ -std=c++17 -Isrc -O2 -c "$src" -o "opt/$unit.o"
    clang++ -std=c++17 -Isrc -Os -ffunction-sections -fdata-sections -c "$src" -o "small/$unit.o"
done
clang++ -std=c++17 -Isrc -O2 -c "$P/measure.cpp" -o measure.o
