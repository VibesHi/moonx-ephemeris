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

# Our sources only: vendored src/astronomy/* is third-party and not ours to fix. Its header must be
# skipped too — our TUs include it, and under the committed HeaderFilterRegex '(src|tests)/' it
# contributes 90+ findings, one of them a bugprone-reserved-identifier ERROR on its include guard
# (bugprone-* is in WarningsAsErrors). clang-tidy 19 has no --exclude-header-filter (LLVM 20+) and
# llvm::Regex has no negative lookahead, and a directory-local .clang-tidy does not help either
# (verified: header diagnostics follow the TU's config, not the header's own directory).
#
# So match the headers we own BY BASENAME, derived from the tree itself. Two reasons it must be
# basenames rather than directories: clang-tidy reports a header by the path the includer spelled
# (e.g. "src/moon/../astronomy/astronomy.h", which a 'src/moon/' pattern matches by accident, and
# "src/sun/../math/utils.h", which a 'src/math/' pattern misses), and deriving the list from the
# tree means a new source directory is linted automatically instead of silently dropping out.
VENDORED_HEADERS='src/astronomy'
OWN=$(find src tests -name '*.h' -not -path "$VENDORED_HEADERS/*" -exec basename {} \; \
      | sort -u | sed 's/\./\\./g' | paste -sd'|' -)
[ -n "$OWN" ] || { echo "run_tidy: no headers found to lint"; exit 2; }
HEADER_FILTER="/($OWN)\$"

# Guard both directions: the vendored header must NOT match, and every header we own must.
if echo "src/astronomy/astronomy.h" | grep -qE "$HEADER_FILTER"; then
    echo "run_tidy: vendored header would be linted — HEADER_FILTER is wrong"; exit 2
fi
UNCOVERED=$(find src tests -name '*.h' -not -path "$VENDORED_HEADERS/*" | grep -vE "$HEADER_FILTER" || true)
if [ -n "$UNCOVERED" ]; then
    echo "run_tidy: these headers are NOT covered by HEADER_FILTER:"
    echo "$UNCOVERED" | sed 's/^/  /'
    exit 2
fi

OUT=$("$TIDY" --quiet \
    --header-filter="$HEADER_FILTER" \
    src/mcapi.cpp src/mcobject.cpp src/core.cpp src/mdc.cpp src/sun/sunpos.cpp src/moon/moonpos.cpp \
    src/math/utils.cpp src/math/transform.cpp \
    -- -std=c++17 -I. "${EXTRA[@]}" 2>/dev/null || true)

echo "$OUT"
COUNT=$(echo "$OUT" | grep -cE 'warning:|error:' || true)
echo "clang-tidy findings: $COUNT"
[ "$COUNT" -eq 0 ]
