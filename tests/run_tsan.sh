#!/bin/bash
# Thread-safety gate: v2 (mdc*) is documented thread-safe BY CONSTRUCTION, so prove it under
# ThreadSanitizer instead of asserting it. Any data race — ours or one carried in by a vendored
# dependency — fails this gate.
#
# History: vendoring astronomy-engine introduced exactly one real race (upstream's non-atomic
# `_CalcMoonCount`, incremented on every Moon calculation), removed by a recorded local patch.
# That engine is no longer part of the library — it is a test-only oracle under
# tests/third_party/astronomy/ — so the race it carried can no longer reach a shipping build at
# all. What this gate now proves is the stronger and simpler statement: OUR OWN ephemeris, which
# replaced it, is race-free. The ported series and frame layer hold no mutable state, cache
# nothing, and take no locks; this is where that claim is checked rather than asserted.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p tests/.build

# Every shipping source, all instrumented — there is no uninstrumented dependency left to hide a
# race behind.
SRCS="src/mcapi.cpp src/mcobject.cpp src/core.cpp src/mdc.cpp src/sun/sunpos.cpp src/moon/moonpos.cpp \
      src/math/utils.cpp src/math/transform.cpp \
      src/math/deltat.cpp src/math/nutation.cpp src/math/frames.cpp \
      src/moon/lunar_series.cpp src/sun/solar_series.cpp"

clang++ -std=c++17 -O1 -g -fsanitize=thread -I. \
    tests/thread_safety_check.cpp $SRCS -o tests/.build/tsan_check

OUT=$(tests/.build/tsan_check 2>&1 || true)
echo "$OUT" | grep -v '^$' | tail -20
RACES=$(echo "$OUT" | grep -c "WARNING: ThreadSanitizer" || true)
echo "ThreadSanitizer race reports: $RACES"
if [ "$RACES" -ne 0 ]; then
    echo "run_tsan: FAILED — v2's documented thread-safety contract is violated."
    exit 1
fi
echo "run_tsan: OK (v2 surface race-free across 4 concurrent threads)"
