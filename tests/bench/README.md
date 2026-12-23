# Benchmark harness

The harness measures time per native call. It runs separately from `tests/run_tests.sh`
because timings vary with machine load.

Run these commands from the repository root in **Bash** so `$MDC_SRCS` expands to separate
file names.

```bash
. tests/sources.sh
mkdir -p tests/.build

clang++ -std=c++17 -O2 -I. tests/bench/bench.cpp $MDC_SRCS -o tests/.build/bench
tests/.build/bench
tests/.build/bench Apsis   # only the cases whose name contains this

clang++ -std=c++17 -Os -I. tests/bench/bench.cpp $MDC_SRCS -o tests/.build/bench_os
tests/.build/bench_os
```

## Reading the results

See [Native calls](../../docs/performance.md#native-calls) for the timing method and results.
The harness warms up each case before starting the timer to reduce the effect of cold caches
and first access to memory. If a wrapper ever times faster than the function it calls, suspect
the harness before the library.

The `sink` line shows a running sum of results. The harness skips NaN values so an absent
event, such as a sunrise during polar night, leaves the sum unchanged.

Measure both call times and their ratios on your target with your compiler and inputs,
especially for mobile or WebAssembly.
