#!/bin/bash
# Run clang-tidy over the engine with the committed .clang-tidy config.
# Exits nonzero if ANY finding is reported (acceptance: clean under the committed config).
set -euo pipefail
cd "$(dirname "$0")/.."

TIDY=$(command -v clang-tidy || ls "$HOME"/Library/Android/sdk/ndk/*/toolchains/llvm/prebuilt/*/bin/clang-tidy 2>/dev/null | head -1)
[ -n "$TIDY" ] || { echo "clang-tidy not found"; exit 2; }

EXTRA=()
if [ "$(uname)" = "Darwin" ]; then
    SDK=$(xcrun --show-sdk-path 2>/dev/null || echo /Library/Developer/CommandLineTools/SDKs/MacOSX.sdk)
    EXTRA=(-isysroot "$SDK")
fi

# Our sources only: everything under tests/third_party/ is vendored and not ours to fix. That is
# now where the astronomy-engine lives (a TEST-ONLY ORACLE since the ephemeris was ported into
# src/), alongside Catch2. No shipping TU includes either any more — the exclusion below is
# therefore belt-and-braces rather than load-bearing, and it stays because tests/ is inside the
# committed HeaderFilterRegex '(src|tests)/': under that regex astronomy.h alone contributes 90+
# findings, one a bugprone-reserved-identifier ERROR on its include guard (bugprone-* is in
# WarningsAsErrors), so any future TU that reaches for it must not be able to break this gate.
#
# clang-tidy 19 has no --exclude-header-filter (LLVM 20+) and llvm::Regex has no negative lookahead,
# and a directory-local .clang-tidy does not help either (verified: header diagnostics follow the
# TU's config, not the header's own directory). So match the headers we own BY BASENAME, derived
# from the tree itself. Two reasons it must be basenames rather than directories: clang-tidy reports
# a header by the path the includer spelled (e.g. "src/sun/../math/utils.h", which a 'src/math/'
# pattern misses), and deriving the list from the tree means a new source directory is linted
# automatically instead of silently dropping out.
VENDORED_HEADERS='tests/third_party'
OWN=$(find src tests -name '*.h' -not -path "$VENDORED_HEADERS/*" -exec basename {} \; \
      | sort -u | sed 's/\./\\./g' | paste -sd'|' -)
[ -n "$OWN" ] || { echo "run_tidy: no headers found to lint"; exit 2; }
HEADER_FILTER="/($OWN)\$"

# Guard both directions: no vendored header may match, and every header we own must.
#
# The self-check is by BASENAME, so it fires exactly when it should: it fails the moment a header we
# own is named astronomy.h (or catch_amalgamated.h), which is the only way a basename filter can
# start pulling vendored code into the lint. Listing the vendored headers explicitly, rather than
# testing one hard-coded path, keeps the check honest if another dependency is ever vendored.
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

# Every shipping TU, including the ported ephemeris (math/deltat, math/nutation, math/frames,
# moon/lunar_series, sun/solar_series) — it is this library's own code now, held to the same bar as
# the rest, not third-party code exempt from the gate.
OUT=$("$TIDY" --quiet \
    --header-filter="$HEADER_FILTER" \
    src/mcapi.cpp src/mcobject.cpp src/core.cpp src/mdc.cpp src/sun/sunpos.cpp src/moon/moonpos.cpp \
    src/math/utils.cpp src/math/transform.cpp \
    src/math/deltat.cpp src/math/nutation.cpp src/math/frames.cpp \
    src/moon/lunar_series.cpp src/sun/solar_series.cpp \
    -- -std=c++17 -I. "${EXTRA[@]}" 2>/dev/null || true)

echo "$OUT"
COUNT=$(echo "$OUT" | grep -cE 'warning:|error:' || true)
echo "clang-tidy findings: $COUNT"
[ "$COUNT" -eq 0 ]
