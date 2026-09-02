#!/bin/bash
# A4 gate: with -fvisibility=hidden, a shared build of the engine must export ONLY the mc* API.
# (Internals live in namespace mdc and must not leak into consumers' symbol tables.)
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p tests/.build

OUT=tests/.build/libmdc_check.so

# Vendored astronomy-engine, compiled AS C with the SAME hidden-visibility flags. Without
# -fvisibility=hidden here its 119 Astronomy_* symbols land in the shared object's export table.
ASTRO_OBJ=tests/.build/astronomy_pic.o
clang -std=c99 -O1 -fPIC -fvisibility=hidden -w -c src/astronomy/astronomy.c -o "$ASTRO_OBJ"

clang++ -std=c++17 -O1 -shared -fPIC -fvisibility=hidden -fvisibility-inlines-hidden -I. \
    src/mcapi.cpp src/mcobject.cpp src/core.cpp src/mdc.cpp src/sun/sunpos.cpp src/moon/moonpos.cpp \
    src/math/utils.cpp src/math/transform.cpp "$ASTRO_OBJ" -o "$OUT"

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
echo "check_exports: OK (only mc*/mdc* exported)"

# v2 header must be valid C (design V1)
CC=$(command -v clang || command -v cc)
echo 'int main(void){return 0;}' > tests/.build/chdr.c
"$CC" -x c -std=c11 -fsyntax-only -include src/mdc.h tests/.build/chdr.c
echo "check_exports: mdc.h compiles as C11"
