#!/bin/bash
# Thread-safety gate: v2 (mdc*) is documented thread-safe BY CONSTRUCTION, so prove it under
# ThreadSanitizer instead of asserting it. Any data race — ours or one carried in by a vendored
# dependency — fails this gate.
#
# History: vendoring astronomy-engine introduced exactly one real race (upstream's non-atomic
# `_CalcMoonCount`, incremented on every Moon calculation). It is removed by the recorded patch in
# src/astronomy/patches/; this gate is what keeps it removed across upgrades.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p tests/.build

SRCS="src/mcapi.cpp src/mcobject.cpp src/core.cpp src/mdc.cpp src/sun/sunpos.cpp src/moon/moonpos.cpp \
      src/math/utils.cpp src/math/transform.cpp"

# The vendored TU must be instrumented too — an uninstrumented dependency hides its own races.
clang -std=c99 -O1 -g -w -fsanitize=thread -c src/astronomy/astronomy.c -o tests/.build/astronomy_tsan.o
clang++ -std=c++17 -O1 -g -fsanitize=thread -I. \
    tests/thread_safety_check.cpp $SRCS tests/.build/astronomy_tsan.o -o tests/.build/tsan_check

OUT=$(tests/.build/tsan_check 2>&1 || true)
echo "$OUT" | grep -v '^$' | tail -20
RACES=$(echo "$OUT" | grep -c "WARNING: ThreadSanitizer" || true)
echo "ThreadSanitizer race reports: $RACES"
if [ "$RACES" -ne 0 ]; then
    echo "run_tsan: FAILED — v2's documented thread-safety contract is violated."
    exit 1
fi
echo "run_tsan: OK (v2 surface race-free across 4 concurrent threads)"
