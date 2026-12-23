#!/bin/bash
# Run the checks GitHub requires on a pull request, and the suite as x86-64 code on an Apple processor,
# several at a time. Each prints one line when it is done; its output goes to tests/.build/checks/.
# Run it once before a push. While you work, tests/run_tests.sh is enough.
# Usage:  tests/run_all.sh [CHECK...]      every check, or only those named
#   tests x86 sanitizers node android exports wasm-split tidy threads cmake
# A check whose tools are not installed is listed as "not run". GitHub runs it in the pull request.
set -uo pipefail
cd "$(dirname "$0")/.."
. tests/sources.sh
LOGS=tests/.build/checks
CHECKS=${*:-tests x86 sanitizers node android exports wasm-split tidy threads cmake}
mkdir -p "$LOGS"
renice -n 10 $$ > /dev/null 2>&1 # leave the computer usable
# The checks share the processors. JOBS is what each of them may use.
PROCESSORS=$JOBS
export JOBS=$((PROCESSORS > 8 ? PROCESSORS / 4 : 2))

cmake_build() {
    local cmake
    cmake=$(command -v cmake || ls -d "$HOME"/Library/Android/sdk/cmake/*/bin/cmake 2> /dev/null | sort -V | tail -1)
    [ -n "$cmake" ] || { echo "needs cmake"; return 3; }
    # Each step only after the one before: `set -e` has no effect in a function called with ||.
    "$cmake" -S . -B tests/.build/cmake_all -DCMAKE_BUILD_TYPE=Release &&
        "$cmake" --build tests/.build/cmake_all --parallel "$JOBS" &&
        ./tests/.build/cmake_all/mcApi-demo > /dev/null
}
wasm_split() {
    command -v em++ > /dev/null || { echo "needs Emscripten (em++)"; return 3; }
    tests/check_wasm_split.sh
}
run() { # check, command...
    local check=$1 start=$SECONDS status=0
    shift
    "$@" > "$LOGS/$check.log" 2>&1 || status=$?
    case $status in
    0) printf 'ok       %-10s %4d s\n' "$check" $((SECONDS - start)) ;;
    3) printf 'not run  %-10s %s\n' "$check" "$(tail -1 "$LOGS/$check.log")" ;;
    *) printf 'FAILED   %-10s %4d s  %s\n' "$check" $((SECONDS - start)) "$LOGS/$check.log" ;;
    esac
    echo "$status" > "$LOGS/$check.status"
}

for check in $CHECKS; do
    rm -f "$LOGS/$check.status"
    case $check in
    tests) run tests tests/run_tests.sh & ;;
    x86 | sanitizers | node | android) run "$check" tests/run_variant.sh "$check" & ;;
    exports) run exports tests/check_exports.sh & ;;
    wasm-split) run wasm-split wasm_split & ;;
    tidy) run tidy tests/run_tidy.sh & ;;
    threads) run threads env JOBS="$PROCESSORS" tests/run_tsan.sh & ;; # the slowest check
    cmake) run cmake cmake_build & ;;
    *) echo "run_all: unknown check $check" ;; # no status file, so it counts as failed below
    esac
done
wait

# A check passed only if it wrote its status, so one that was killed counts as failed.
failed= skipped=
for check in $CHECKS; do
    case $(cat "$LOGS/$check.status" 2> /dev/null) in
    0) ;;
    3) skipped="$skipped $check" ;;
    *) failed="$failed $check" ;;
    esac
done
[ -z "$skipped" ] || echo "run_all: not run here:$skipped"
[ -z "$failed" ] || { echo "run_all: FAILED:$failed"; exit 1; }
echo "run_all: OK in $SECONDS s"
