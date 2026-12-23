#!/bin/bash
# Run clang-tidy over the engine with the committed .clang-tidy config.
# Exits nonzero if ANY finding is reported (acceptance: clean under the committed config).
set -euo pipefail
cd "$(dirname "$0")/.."
. "$(dirname "$0")/sources.sh"

TIDY=$(command -v clang-tidy || ls "$HOME"/Library/Android/sdk/ndk/*/toolchains/llvm/prebuilt/*/bin/clang-tidy 2>/dev/null | head -1)
[ -n "$TIDY" ] || { echo "needs clang-tidy"; exit 3; }

EXTRA=()
if [ "$(uname)" = "Darwin" ]; then
    # A newer SDK's libc++ can use compiler builtins an older clang-tidy lacks (clang-tidy 18 cannot
    # parse the macOS 26 SDK), which fails every file. Use SDKROOT if set; otherwise the first SDK in
    # which clang-tidy parses the standard headers the library includes: Xcode's, then the Command
    # Line Tools SDKs, newest first.
    if [ -n "${SDKROOT:-}" ]; then
        CANDIDATES=("$SDKROOT")
    else
        CANDIDATES=($(xcrun --show-sdk-path 2>/dev/null || true)
                    $(ls -d /Library/Developer/CommandLineTools/SDKs/MacOSX[0-9]*.sdk 2>/dev/null | sort -V -r))
    fi
    PROBE_DIR=$(mktemp -d "${TMPDIR:-/tmp}/run_tidy.XXXXXX") || exit 2
    printf '#include <array>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n' \
        > "$PROBE_DIR/probe.cpp"
    SDK=
    for c in ${CANDIDATES[@]+"${CANDIDATES[@]}"}; do
        # One harmless check: clang-tidy refuses to run with none. A compile error makes it exit nonzero.
        if "$TIDY" --quiet --checks='-*,readability-braces-around-statements' "$PROBE_DIR/probe.cpp" \
            -- -std=c++17 -isysroot "$c" > /dev/null 2>&1; then
            SDK=$c
            break
        fi
    done
    rm -f "$PROBE_DIR/probe.cpp"
    rmdir "$PROBE_DIR"
    [ -n "$SDK" ] || { echo "run_tidy: $TIDY cannot parse the standard headers with any macOS SDK" \
        "(tried: ${CANDIDATES[*]:-none}); set SDKROOT to a compatible SDK"; exit 2; }
    echo "run_tidy: macOS SDK $SDK"
    EXTRA=(-isysroot "$SDK")
fi

# The header filter in .clang-tidy also matches vendored code under tests/third_party/.
# Limit header diagnostics to project .h files under src/ and tests/ so findings in
# third-party dependencies don't fail this check.
#
# Match by basename. clang-tidy before LLVM 20 has no --exclude-header-filter and its regex has
# no negative lookahead, so the filter must list what to include. Basenames, not directories,
# because clang-tidy can report paths such as "src/sun/../math/utils.h", which a "src/math/"
# pattern misses. Scanning the tree picks up new directories automatically.
VENDORED_HEADERS='tests/third_party'
OWN=$(find src tests -name '*.h' -not -path "$VENDORED_HEADERS/*" -exec basename {} \; \
      | sort -u | sed 's/\./\\./g' | paste -sd'|' -)
[ -n "$OWN" ] || { echo "run_tidy: no headers found to lint"; exit 2; }
HEADER_FILTER="/($OWN)\$"

# Check that the filter matches every project .h file and no vendored .h or .hpp file.
# A project header named astronomy.h would make the filter match the vendored astronomy.h too.
VENDORED_FOUND=$(find "$VENDORED_HEADERS" -name '*.h' -o -name '*.hpp' 2>/dev/null || true)
[ -n "$VENDORED_FOUND" ] || { echo "run_tidy: no vendored headers under $VENDORED_HEADERS — has the tree moved?"; exit 2; }
LINTED_VENDORED=$(echo "$VENDORED_FOUND" | grep -E "$HEADER_FILTER" || true)
if [ -n "$LINTED_VENDORED" ]; then
    echo "run_tidy: these VENDORED headers would be linted — HEADER_FILTER is wrong:"
    echo "$LINTED_VENDORED" | sed 's/^/  /'
    exit 2
fi
UNCOVERED=$(find src tests -name '*.h' -not -path "$VENDORED_HEADERS/*" | grep -vE "$HEADER_FILTER" || true)
if [ -n "$UNCOVERED" ]; then
    echo "run_tidy: these headers are NOT covered by HEADER_FILTER:"
    echo "$UNCOVERED" | sed 's/^/  /'
    exit 2
fi

# Lint every shipping translation unit across all library modules (MDC_SRCS in sources.sh).
# Keep clang-tidy's stderr and exit status: a crash or compile failure with no findings must fail.
STATUS=0
OUT=$(printf '%s\n' $MDC_SRCS | xargs -P "$JOBS" -I{} "$TIDY" --quiet --header-filter="$HEADER_FILTER" {} \
    -- -std=c++17 -I. ${EXTRA[@]+"${EXTRA[@]}"} 2>&1) || STATUS=$?

echo "$OUT"
COUNT=$(echo "$OUT" | grep -cE 'warning:|error:' || true)
echo "clang-tidy findings: $COUNT, exit status: $STATUS"
[ "$COUNT" -eq 0 ] && [ "$STATUS" -eq 0 ]
