#!/bin/bash
# From the repository root, pass the p23 path. Raw data and builds stay under W2.
set -euo pipefail
p=_analysis/23-probes/W2
root=${1:?pass p23 folder}
d="$root/W2"
slice="$root/../de441/de441_rec125225_182977.bin"
mkdir -p "$d"
for group in info na jpl belt im; do
    python3 -B "$p/fetch.py" "$d" "$group"
done
for app in roots events reset sky; do
    bash "$p/build.sh" "$root" "$app"
done
python3 -B "$p/lists.py" "$d" NASA IMCCE
"$d/roots" "$slice" > "$d/roots.txt"
"$d/events" "$d" roots NASA > "$d/dg.stats" 2> "$d/dg.log"
"$d/events" "$d" IMCCE > "$d/i.stats"
"$d/reset" "$d" > "$d/b.stats"
"$d/sky" "$slice" "$d" > "$d/h.stats"
"$d/sky" "$slice" daily > "$d/r.stats"
python3 -B "$p/check.py" "$d"
python3 -B "$p/tables.py" "$d" details > "$d/details.md"
python3 -B "$p/tables.py" "$d" manifest > "$d/manifest.md"
