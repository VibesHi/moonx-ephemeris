#!/bin/bash
set -euo pipefail
J=$PWD/_analysis/23-probes/J
cd "${T:?}"
for n in 1 2 3; do
    case "$n" in
      1) ids=(today candidate small);;
      2) ids=(small today candidate);;
      3) ids=(candidate small today);;
    esac
    for id in "${ids[@]}"; do
        "./$id/bench" > "$id/bench.$n"
        "./$id/search" > "$id/search.$n"
    done
    node "$J/web.cjs" "${ids[@]/#/$T/}" > "web.$n"
done
