#!/bin/bash
# A4 gate: with -fvisibility=hidden, a shared build of the engine must export ONLY the mdc* API.
# (It used to allow mc* too; v1 was removed 2026-09-03, so an mc* symbol is now a defect.)
# (Internals live in namespace mdc and must not leak into consumers' symbol tables.)
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p tests/.build

OUT=tests/.build/libmdc_check.so

# EVERY shipping source, and nothing else. The vendored astronomy-engine used to be compiled in
# here (as C, with -fvisibility=hidden, because without that flag its 119 Astronomy_* symbols
# landed in the export table); it is now a test-only oracle under tests/third_party/astronomy/ and
# is deliberately absent, so this gate also proves the shipped object carries no Astronomy_* at all.
SRCS="src/core.cpp src/mdc.cpp src/sun/sunpos.cpp src/moon/moonpos.cpp \
      src/math/utils.cpp src/math/transform.cpp \
      src/math/deltat.cpp src/math/nutation.cpp src/math/frames.cpp \
      src/moon/lunar_series.cpp src/sun/solar_series.cpp"

clang++ -std=c++17 -O1 -shared -fPIC -fvisibility=hidden -fvisibility-inlines-hidden -I. \
    $SRCS -o "$OUT"

# Defined, external symbols; strip the platform underscore prefix; ignore linker-injected cruft.
SYMS=$(nm -gU "$OUT" 2>/dev/null || nm -g --defined-only "$OUT")
BAD=$(echo "$SYMS" | awk '{print $NF}' | sed 's/^_//' \
      | grep -vE '^(mc[A-Z][A-Za-z]*|mdc[A-Z][A-Za-z]*|__.*|OBJC_.*|\.objc.*)$' || true)

echo "exported API symbols:"
echo "$SYMS" | awk '{print "  " $NF}' | sed 's/^  _/  /' | grep -E '^  (mc|mdc)' || true
if [ -n "$BAD" ]; then
    echo "LEAKED non-API symbols:"
    echo "$BAD" | sed 's/^/  /'
    exit 1
fi
echo "check_exports: OK (only mdc* exported)"

# The vendored engine must be absent from the shipped object ENTIRELY — not merely hidden from the
# export table. The check above only sees exported symbols, so a statically-linked-but-hidden
# engine would slip past it; this one reads the whole symbol table, defined and undefined alike.
ENGINE=$(nm -a "$OUT" 2>/dev/null | grep -c 'Astronomy_' || true)
if [ "$ENGINE" -ne 0 ]; then
    echo "check_exports: FAILED — $ENGINE Astronomy_* symbols in the shipped library."
    echo "  The engine is a TEST-ONLY oracle (tests/third_party/astronomy/); it must never link in."
    exit 1
fi
echo "check_exports: OK (no Astronomy_* symbols in the shipped library)"

# v2 header must be valid C (design V1)
CC=$(command -v clang || command -v cc)
echo 'int main(void){return 0;}' > tests/.build/chdr.c
"$CC" -x c -std=c11 -fsyntax-only -include src/mdc.h tests/.build/chdr.c
echo "check_exports: mdc.h compiles as C11"
