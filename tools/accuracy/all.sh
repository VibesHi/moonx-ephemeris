#!/bin/bash
# Build the sweeps, run all five groups, those that do not depend on each other at the same time, and
# compare every table with docs/accuracy.md, which records the groups that match. It takes about
# as long as the reference group alone. Each group's output goes to OUT/GROUP.log.
# Usage, from anywhere:  [PYTHON=python-with-pymupdf] tools/accuracy/all.sh DATA OUT
#   DATA  the input directory, filled by fetch.py    OUT  the build directory
set -uo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
DATA=$(cd "${1:?usage: all.sh DATA OUT}" && pwd) || exit 1
mkdir -p "${2:?usage: all.sh DATA OUT}"
OUT=$(cd "$2" && pwd) || exit 1
"$HERE/build.sh" "$DATA" "$OUT" > "$OUT/build.log" 2>&1 || { echo "all.sh: build failed; see $OUT/build.log"; exit 1; }

group() { # name
    local start=$SECONDS
    rm -f "$OUT/$1.ran"
    "$HERE/run.sh" "$DATA" "$OUT" "$1" > "$OUT/$1.log" 2>&1 && touch "$OUT/$1.ran"
    echo "$1 finished after $((SECONDS - start)) s"
}
# almanacs reads the reference group's outputs, and tests those of eclipses.
(group reference; group almanacs) &
(group eclipses; group tests) &
group houses &
wait
# One group after the other, because each comparison that matches writes tests/fingerprints.tsv.
status=0
for name in reference houses eclipses almanacs tests; do
    if [ -f "$OUT/$name.ran" ] && python3 -I -B "$HERE/tables.py" "$name" "$OUT/$name" \
        --compare "$HERE/../../docs/accuracy.md" >> "$OUT/$name.log" 2>&1; then
        echo "ok      $name"
    else
        echo "FAILED  $name, see $OUT/$name.log"
        status=1
    fi
done
[ "$status" -eq 0 ] && echo "all.sh: OK in $SECONDS s"
exit "$status"
