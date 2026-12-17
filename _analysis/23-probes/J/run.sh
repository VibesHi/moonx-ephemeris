#!/bin/bash
# From the repository root. Shared inputs are read only. Use a fresh replay directory.
set -euo pipefail
export P="${TMPDIR:?set TMPDIR to the absolute path of the directory containing p23}/p23"
export T="$P/J/replay" S="$P/sofa/build" H="$P/sofa/x/sofa/20231011/c/src"
export D="$P/../de441/de441_rec125225_182977.bin"
export PS_OUT="$T/solar" PM_OUT="$T/lunar" VECLIB_MAXIMUM_THREADS=1
B=$PWD/_analysis/23-probes
J=$B/J
mkdir "$T"
test "$(shasum -a 256 "$D" | cut -d' ' -f1)" = e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b
test "$(shasum -a 256 "$P/sofa_dl/sofa_c-20231011.zip" | cut -d' ' -f1)" = 375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538
bash "$J/train.sh"
clang++ -O3 -std=c++17 -I"$H" "$J/daily.cpp" "$B/R/refchain.cpp" "$S/libsofa_c.a" -o "$T/daily"
"$T/daily" "$D" > "$T/ref"
clang++ -O3 -std=c++17 -I"$H" -Isrc "$J/roots.cpp" src/math/deltat.cpp "$S/libsofa_c.a" -o "$T/roots"
(cd "$T" && ./roots "$D" > roots.log)
cp -R "$P/../em_cache" "$T/em_cache"
for id in today candidate small; do
    mkdir -p "$T/$id/tests"
    cp tests/{sources,check_wasm_split}.sh "$T/$id/tests/"
    if [ "$id" = today ]; then cp -R src "$T/$id/"; else cp -R "$J/src" "$T/$id/"; fi
    if [ "$id" = small ]; then python3 -B "$J/generate.py" "$T/$id/src" 144 176 77 "$T/rot"; fi
    bash "$J/measure.sh" "$id"
done
. tests/sources.sh
(
    cd "$T/candidate"
    clang++ -std=c++17 -Wall -Wextra -Werror -O2 -Isrc -I"$H" $MDC_CORE_SRCS "$J/extra.cpp" "$S/libsofa_c.a" -o extra
    ./extra
)
bash "$J/build.sh" today candidate small
bash "$J/time.sh"
# Supplementary comparisons with the previous PS executable and R's cached Chiron response.
python3 -B "$J/audit.py" "$P/PS/C720.dylib"
bash "$J/chiron.sh"
mkdir "$T/gates"
cp -R "$J/src" tests "$T/gates/"
if ! bash "$T/gates/tests/run_tests.sh" -r compact > "$T/catch-final.log" 2>&1; then
    tail -4 "$T/catch-final.log"
    grep -q 'test cases:' "$T/catch-final.log" || exit 1
fi
python3 -B "$J/report.py" > "$T/J-combined.md"
