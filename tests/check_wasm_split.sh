#!/bin/bash
# MODULES gate (since 3.2.0, _analysis/16 section 11): a WASM build that exports only the core
# (mdc.h) must be BYTE-IDENTICAL whether it is given the core sources alone or every module's
# sources. That proves the other modules cost a core-only client nothing — the linker drops them
# entirely — independently of the emsdk version (an absolute byte count would move with every
# emscripten release; the identity does not). The full build's size is printed for docs/performance.md.
#
# Flags: -Oz -fno-exceptions -fno-rtti, MODULARIZE. Needs em++ on PATH and
# a writable emscripten cache (set EM_CACHE to a copy if the install's cache is read-only).
set -euo pipefail
cd "$(dirname "$0")/.."
. "$(dirname "$0")/sources.sh"
OUT=tests/.build/wasm_split
mkdir -p "$OUT"

exports() { # the functions the given public headers declare, as an emscripten export list
    local list
    list=$(cat "$@" | grep -oE 'MDC_API int mdc[A-Za-z]+' | awk '{print "\"_" $3 "\""}' | paste -sd, -)
    echo "[$list,\"_malloc\",\"_free\"]"
}

build() { # name, export list, sources...
    local name=$1 ex=$2
    shift 2
    # Old outputs go first, and a failed em++ fails the gate: `set -e` does not reach inside the
    # $(...) this runs in, so without both a failed build would be measured on a previous run's files.
    rm -f "$OUT/$name.js" "$OUT/$name.wasm"
    em++ -std=c++17 -Oz -fno-exceptions -fno-rtti -I. "$@" -o "$OUT/$name.js" \
        -s MODULARIZE=1 -s WASM=1 -s EXPORT_NAME=Mdc -s 'ENVIRONMENT=web,node' \
        -s 'EXPORTED_RUNTIME_METHODS=["getValue","setValue"]' -s "EXPORTED_FUNCTIONS=$ex" || return 1
    wc -c < "$OUT/$name.wasm" | tr -d ' '
}

CORE_EXPORTS=$(exports src/mdc.h)
# shellcheck disable=SC2086 # the source lists are whitespace-separated paths (no spaces in paths)
CORE_ALONE=$(build core_alone "$CORE_EXPORTS" $MDC_CORE_SRCS)
# shellcheck disable=SC2086
CORE_OF_ALL=$(build core_of_all "$CORE_EXPORTS" $MDC_SRCS)
# shellcheck disable=SC2086
FULL=$(build full "$(exports src/mdc.h src/mdc_astro.h src/mdc_planets.h)" $MDC_SRCS)

echo "core exports, core sources:  $CORE_ALONE B"
echo "core exports, all sources:   $CORE_OF_ALL B"
echo "core + astro + planets:      $FULL B (+$((FULL - CORE_ALONE)) B)"
if ! cmp -s "$OUT/core_alone.wasm" "$OUT/core_of_all.wasm"; then
    echo "check_wasm_split: FAILED — linking the other modules' sources changed the core-only build."
    exit 1
fi
echo "check_wasm_split: OK (the core-only build is byte-identical with every module's sources linked)"
