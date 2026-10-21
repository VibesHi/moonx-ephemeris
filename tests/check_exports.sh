#!/bin/bash
# A4 gate: with -fvisibility=hidden, a shared build of the engine must export ONLY the mdc* API.
# (It used to allow mc* too; v1 was removed 2026-09-03, so an mc* symbol is now a defect.)
# (Internals live in namespace mdc and must not leak into consumers' symbol tables.)
set -euo pipefail
cd "$(dirname "$0")/.."
. "$(dirname "$0")/sources.sh"
mkdir -p tests/.build

OUT=tests/.build/libmdc_check.so

# EVERY shipping source, and nothing else. The vendored astronomy-engine used to be compiled in
# here (as C, with -fvisibility=hidden, because without that flag its 119 Astronomy_* symbols
# landed in the export table); it is now a test-only oracle under tests/third_party/astronomy/ and
# is deliberately absent, so this gate also proves the shipped object carries no Astronomy_* at all.
SRCS="$MDC_SRCS"

clang++ -std=c++17 -O1 -shared -fPIC -fvisibility=hidden -fvisibility-inlines-hidden -I. \
    $SRCS -o "$OUT"

# Defined, external symbols; strip the platform underscore prefix; ignore linker-injected cruft.
SYMS=$(nm -gU "$OUT" 2>/dev/null || nm -g --defined-only "$OUT")
BAD=$(echo "$SYMS" | awk '{print $NF}' | sed 's/^_//' \
      | grep -vE '^(mdc[A-Z][A-Za-z]*|__.*|OBJC_.*|\.objc.*)$' || true)

echo "exported API symbols:"
echo "$SYMS" | awk '{print "  " $NF}' | sed 's/^  _/  /' | grep -E '^  mdc' || true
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

# v2 header must be valid C (design V1) — every module's public header.
CC=$(command -v clang || command -v cc)
echo 'int main(void){return 0;}' > tests/.build/chdr.c
"$CC" -x c -std=c11 -fsyntax-only -include src/mdc.h tests/.build/chdr.c
echo "check_exports: mdc.h compiles as C11"
"$CC" -x c -std=c11 -fsyntax-only -include src/mdc_astro.h tests/.build/chdr.c
echo "check_exports: mdc_astro.h compiles as C11"
"$CC" -x c -std=c11 -fsyntax-only -include src/mdc_planets.h tests/.build/chdr.c
echo "check_exports: mdc_planets.h compiles as C11"

# MODULES (since 3.2.0, _analysis/16 section 11): the core must build and link ALONE and export
# exactly the functions mdc.h declares — no other module may leak into it, and it may not depend on
# one. The declared list is read from the header itself, so adding a core function cannot be missed.
# An undefined symbol must fail these links. Apple's linker refuses one in a shared library by
# default; ELF linkers (CI runs on Linux) accept it unless told otherwise.
NO_UNDEFINED=""
if [ "$(uname)" != "Darwin" ]; then NO_UNDEFINED="-Wl,-z,defs"; fi
CORE_OUT=tests/.build/libmdc_core_check.so
clang++ -std=c++17 -O1 -shared -fPIC -fvisibility=hidden -fvisibility-inlines-hidden -I. \
    $NO_UNDEFINED $MDC_CORE_SRCS -o "$CORE_OUT"
DECLARED=$(grep -oE 'MDC_API int (mdc[A-Za-z]+)' src/mdc.h | awk '{print $3}' | sort)
EXPORTED=$( (nm -gU "$CORE_OUT" 2>/dev/null || nm -g --defined-only "$CORE_OUT") | awk '{print $NF}' | sed 's/^_//' \
            | grep -E '^mdc[A-Z]' | sort)
if [ "$DECLARED" != "$EXPORTED" ]; then
    echo "check_exports: FAILED — the core-only build does not export exactly mdc.h's functions:"
    diff <(echo "$DECLARED") <(echo "$EXPORTED") || true
    exit 1
fi
echo "check_exports: OK (core builds alone and exports exactly mdc.h's $(echo "$DECLARED" | wc -l | tr -d ' ') functions)"

# And each other module links with the core alone: neither depends on the other.
for module in ASTRO PLANETS; do
    eval "MODULE_SRCS=\$MDC_${module}_SRCS"
    clang++ -std=c++17 -O1 -shared -fPIC -fvisibility=hidden -fvisibility-inlines-hidden -I. \
        $NO_UNDEFINED $MDC_CORE_SRCS $MODULE_SRCS -o "tests/.build/libmdc_${module}_check.so"
done
echo "check_exports: OK (astro and planets each link with the core alone)"
