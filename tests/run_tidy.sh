#!/bin/bash
# Run clang-tidy over the engine with the committed .clang-tidy config.
# Exits nonzero if ANY finding is reported (acceptance: clean under the committed config).
set -euo pipefail
cd "$(dirname "$0")/.."
. "$(dirname "$0")/sources.sh"

TIDY=$(command -v clang-tidy || ls "$HOME"/Library/Android/sdk/ndk/*/toolchains/llvm/prebuilt/*/bin/clang-tidy 2>/dev/null | head -1)
[ -n "$TIDY" ] || { echo "clang-tidy not found"; exit 2; }

EXTRA=()
if [ "$(uname)" = "Darwin" ]; then
    SDK=$(xcrun --show-sdk-path 2>/dev/null || echo /Library/Developer/CommandLineTools/SDKs/MacOSX.sdk)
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
OUT=$("$TIDY" --quiet \
    --header-filter="$HEADER_FILTER" \
    $MDC_SRCS \
    -- -std=c++17 -I. "${EXTRA[@]}" 2>&1) || STATUS=$?

echo "$OUT"
COUNT=$(echo "$OUT" | grep -cE 'warning:|error:' || true)
echo "clang-tidy findings: $COUNT, exit status: $STATUS"
[ "$COUNT" -eq 0 ] && [ "$STATUS" -eq 0 ]
