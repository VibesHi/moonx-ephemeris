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

OUT=$("$TIDY" --quiet \
    src/mcapi.cpp src/mcobject.cpp src/core.cpp src/mdc.cpp src/sun/sunpos.cpp src/moon/moonpos.cpp \
    src/math/utils.cpp src/math/transform.cpp \
    -- -std=c++17 -I. "${EXTRA[@]}" 2>/dev/null || true)

echo "$OUT"
COUNT=$(echo "$OUT" | grep -cE 'warning:|error:' || true)
echo "clang-tidy findings: $COUNT"
[ "$COUNT" -eq 0 ]
