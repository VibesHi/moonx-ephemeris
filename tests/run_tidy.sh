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

# Our sources only: vendored src/astronomy/astronomy.c is third-party and not ours to fix, so it is
# deliberately absent from this list. Its header must be skipped too — once our TUs include
# astronomy.h, the committed HeaderFilterRegex '(src|tests)/' pulls 49 findings out of it (one an
# error: bugprone-reserved-identifier on its include guard) — so override the header filter to name
# our own headers only. clang-tidy 19 has no --exclude-header-filter (LLVM 20+) and llvm::Regex has
# no negative lookahead, hence the enumeration; a directory-local .clang-tidy does not help either
# (verified: header diagnostics follow the TU's config, not the header's directory).
HEADER_FILTER='(src/[A-Za-z_]+\.h|src/(math|moon|sun)/|tests/)'

# Self-check, so that enumeration can never silently shrink the gate: every header we own must be
# matched by the filter. Adding a new source subdirectory fails loudly here instead of quietly
# dropping out of linting.
UNCOVERED=$(find src -name '*.h' -not -path 'src/astronomy/*' | grep -vE "$HEADER_FILTER" || true)
if [ -n "$UNCOVERED" ]; then
    echo "run_tidy: these headers are NOT covered by HEADER_FILTER (widen it):"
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
