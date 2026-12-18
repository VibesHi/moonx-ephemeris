#!/bin/bash
# Check for data races while four threads exercise selected mdc* calls.
# A clean run means ThreadSanitizer detected no races on the paths exercised.
set -euo pipefail
cd "$(dirname "$0")/.."
. "$(dirname "$0")/sources.sh"
mkdir -p tests/.build

# Instrument the driver and all shipping sources listed in tests/sources.sh.
SRCS="$MDC_SRCS"

clang++ -std=c++17 -O1 -g -fsanitize=thread -I. \
    tests/thread_safety_check.cpp $SRCS -o tests/.build/tsan_check

STATUS=0
OUT=$(tests/.build/tsan_check 2>&1) || STATUS=$?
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
