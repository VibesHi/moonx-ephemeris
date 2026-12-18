#!/bin/bash
# Print the linked sizes in docs/performance.md#linked-size for the current sources: for each row
# (core; core + astro; all three modules) the three Mach-O sections and their sum, and the .wasm
# bytes. The method is the one docs/performance.md describes. Needs clang++ and `size` on macOS,
# and em++ on PATH with a writable emscripten cache (set EM_CACHE as for tests/check_wasm_split.sh).
# Outputs go to tests/.build/sizes. Fails, listing the rows, unless the page has every figure; when
# it does, records the measured sources for tests/fingerprints.py.
set -euo pipefail
cd "$(dirname "$0")/.."
. "$(dirname "$0")/sources.sh"
OUT=tests/.build/sizes
mkdir -p "$OUT"

# The page's native sizes are Mach-O sections from Apple clang; no other toolchain reproduces them.
if ! clang++ --version 2>/dev/null | grep -q '^Apple clang' || ! command -v em++ > /dev/null; then
    echo "measure_sizes: docs/performance.md's sizes are measured with Apple clang on macOS and with"
    echo "Emscripten's em++; this machine lacks one of them. Leave the sizes entry failing and say so"
    echo "in the change: a maintainer with that toolchain reruns it."
    exit 1
fi

exports() { # the functions the given public headers declare, as an emscripten export list
    local list
    list=$(cat "$@" | grep -oE 'MDC_API int mdc[A-Za-z]+' | awk '{print "\"_" $3 "\""}' | paste -sd, -)
    echo "[$list,\"_malloc\",\"_free\"]"
}

native() { # name, sources...
    local name=$1
    shift
    clang++ -std=c++17 -Os -ffunction-sections -fdata-sections -Wl,-dead_strip -shared "$@" \
        -o "$OUT/$name.dylib"
    size -m "$OUT/$name.dylib" | awk -v n="$name" '
        /^Segment __TEXT/ {seg = "TEXT"} /^Segment __DATA_CONST/ {seg = "DATA_CONST"} /^Segment __DATA:/ {seg = "DATA"}
        /Section __text:/ && seg == "TEXT" {t = $3}
        /Section __const:/ && seg == "TEXT" {tc = $3}
        /Section __const:/ && seg == "DATA_CONST" {dc = $3}
        END {printf "%-12s __text %d  __TEXT,__const %d  __DATA_CONST,__const %d  native subtotal %d\n", n, t, tc, dc, t + tc + dc}'
}

wasm() { # name, export list, sources...
    local name=$1 ex=$2
    shift 2
    rm -f "$OUT/$name.js" "$OUT/$name.wasm"
    em++ -std=c++17 -Oz -fno-exceptions -fno-rtti -I. "$@" -o "$OUT/$name.js" \
        -s MODULARIZE=1 -s WASM=1 -s EXPORT_NAME=Mdc -s 'ENVIRONMENT=web,node' \
        -s 'EXPORTED_RUNTIME_METHODS=["getValue","setValue"]' -s "EXPORTED_FUNCTIONS=$ex"
    printf '%-12s WebAssembly %d\n' "$name" "$(wc -c < "$OUT/$name.wasm" | tr -d ' ')"
}

python3 -I tests/fingerprints.py snapshot sizes > "$OUT/sources.tsv"
{
# shellcheck disable=SC2086 # the source lists are whitespace-separated paths (no spaces in paths)
native core $MDC_CORE_SRCS
# shellcheck disable=SC2086
native core+astro $MDC_CORE_SRCS $MDC_ASTRO_SRCS
# shellcheck disable=SC2086
native all $MDC_SRCS
# shellcheck disable=SC2086
wasm core "$(exports src/mdc.h)" $MDC_CORE_SRCS
# shellcheck disable=SC2086
wasm core+astro "$(exports src/mdc.h src/mdc_astro.h)" $MDC_CORE_SRCS $MDC_ASTRO_SRCS
# shellcheck disable=SC2086
wasm all "$(exports src/mdc.h src/mdc_astro.h src/mdc_planets.h)" $MDC_SRCS
} | tee "$OUT/sizes.txt"

# The table rows in docs/performance.md's form. When the page has all three, record the sources
# measured (tests/fingerprints.py); otherwise list the rows to update and fail.
python3 -I - "$OUT" <<'PY'
import re, subprocess, sys
from pathlib import Path
out = Path(sys.argv[1])
values = {}
for line in (out / "sizes.txt").read_text().splitlines():
    name, rest = line.split(None, 1)
    values.setdefault(name, []).extend(int(n) for n in re.findall(r"\b\d+\b", rest))
labels = {"core": "Core", "core+astro": "Core + astro", "all": "Core + astro + planets"}
rows = [f"| {labels[n]} | " + " | ".join(f"{v:,}" for v in values[n]) + " |" for n in labels]
# The page names the toolchain the sizes came from; it must be this one.
version = lambda *cmd: subprocess.run(cmd, capture_output=True, text=True).stdout.splitlines()[0]
clang = re.search(r"Apple clang version (\S+)", version("clang++", "--version")).group(1)
emscripten = version("em++", "--version").split()[-1]
rows.append(f"Bytes with Apple clang {clang} and Emscripten {emscripten}.")
page = Path("docs/performance.md").read_text(encoding="utf-8")
missing = [row for row in rows if row not in page]
for row in missing:
    print("docs/performance.md lacks: " + row)
if missing:
    sys.exit(1)
(out / "expect.tsv").write_text("".join(f"docs/performance.md\t{row}\n" for row in rows), encoding="utf-8")
sys.exit(subprocess.run([sys.executable, "-I", "tests/fingerprints.py", "record", "sizes",
                         "--built", str(out / "sources.tsv"), "--expect", str(out / "expect.tsv")]).returncode)
PY
