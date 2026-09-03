# Benchmark harness

Produces the table in [docs/performance.md](../../docs/performance.md). Not part of
`run_tests.sh`: it measures, it does not assert, so a slow machine or a noisy one must not fail the
suite.

```bash
# -O2, the level the library is built at
. tests/sources.sh
clang++ -std=c++17 -O2 -I. tests/bench/bench.cpp $MDC_SRCS -o tests/.build/bench
tests/.build/bench

# -Os, the level size-constrained consumers build at
clang++ -std=c++17 -Os -I. tests/bench/bench.cpp $MDC_SRCS -o tests/.build/bench_os
tests/.build/bench_os
```

Run from the repo root, and **with bash** — `$MDC_SRCS` must word-split, which zsh will not do.

## Why it is in the repo

The previous harness lived in a scratch directory. Its numbers were quoted into six documents and
the directory was then deleted, so for a day the library documented performance figures nobody
could reproduce. Anything whose output lands in `docs/` belongs in version control.

## Method, and the trap it exists to avoid

- **Best of 7 repetitions × 20 000 calls.** The minimum is the statistic least polluted by
  scheduler noise on a shared machine; a mean would report the machine's other load.
- **The argument varies every call**, so the measurement includes realistic branch behaviour
  instead of a hot loop on one cached input.
- **An untimed warmup precedes the timed repetitions.** This is not a formality. Without it the
  first entry point measured absorbs every cold-cache and first-touch cost for the whole run, and
  the first version of this harness reported `mdcLmst` as 2.5× **faster** than the `mdcGmst` it
  calls — which is impossible, and was the only reason the flaw got noticed. If a future change to
  this file makes a wrapper look faster than the thing it wraps, suspect the harness first.
- **The sink folds in only finite values.** Several scans legitimately return NaN (polar night, no
  rise inside the horizon); a NaN sink still defeats the optimiser but makes a correct run look
  broken.

Absolute numbers are machine-specific and do not transfer to mobile or WASM. The ratios roughly do.
