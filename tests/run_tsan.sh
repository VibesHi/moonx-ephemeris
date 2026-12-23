#!/bin/bash
# Check for data races while four threads exercise selected mdc* calls.
# A clean run means ThreadSanitizer detected no races on the paths exercised.
set -euo pipefail
cd "$(dirname "$0")/.."
. "$(dirname "$0")/sources.sh"
mkdir -p tests/.build

# Instrument the driver and all shipping sources listed in tests/sources.sh.
OBJECTS=tests/.build/tsan
mkdir -p "$OBJECTS"
rm -f "$OBJECTS"/*.o tests/.build/tsan_check
printf '%s\n' tests/thread_safety_check.cpp $MDC_SRCS |
    mdc_compile "$OBJECTS" clang++ -std=c++17 -O1 -g -fsanitize=thread -I.
clang++ -fsanitize=thread "$OBJECTS"/*.o -o tests/.build/tsan_check

# One process for every four processors shares the calls. Each runs all four threads.
PARTS=$((JOBS < 8 ? 1 : JOBS / 4))
STATUS=0
PIDS=()
for ((i = 0; i < PARTS; i++)); do
    tests/.build/tsan_check "$i" "$PARTS" > "$OBJECTS/part$i.txt" 2>&1 &
    PIDS+=($!)
done
for ((i = 0; i < PARTS; i++)); do wait "${PIDS[$i]}" || STATUS=$?; done
OUT=$(for ((i = 0; i < PARTS; i++)); do cat "$OBJECTS/part$i.txt"; done)
printf '%s\n' "$OUT" | sed '/^$/d' | tail -20
REPORTS=$(printf '%s\n' "$OUT" | awk '/(WARNING|FATAL): ThreadSanitizer/ {n++} END {print n+0}')
echo "ThreadSanitizer reports: $REPORTS"
if [ "$STATUS" -ne 0 ]; then
    echo "run_tsan: FAILED — tsan_check exited with status $STATUS."
    exit "$STATUS"
fi
if [ "$REPORTS" -ne 0 ]; then
    echo "run_tsan: FAILED — ThreadSanitizer reported a warning or fatal error."
    exit 1
fi
echo "run_tsan: OK (no races detected on the paths exercised)"
