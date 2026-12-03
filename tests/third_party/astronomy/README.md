# Vendored: Astronomy Engine v2.1.19 (C/C++ edition) — TEST-ONLY ORACLE

> **This code is never compiled into the library.** It is a test fixture, in the same category as
> Catch2 next door: built only by `tests/run_tests.sh` and `tests/coverage.sh`, linked only into the
> test binary, and absent from every shipping build path. `tests/check_exports.sh` fails if a single
> `Astronomy_*` symbol appears in the built library, and `grep -rn Astronomy_ src/` must find
> nothing. It moved here from `src/astronomy/` on 2026-09-03.

## Why it is still here

This library's ephemeris **used to be** this engine. The ~800 lines of it that were actually
reachable have been transcribed into `src/math/`, `src/moon/` and `src/sun/`
(see [_analysis/09-port-vs-vendor.md](../../../_analysis/09-port-vs-vendor.md)), and the 13 063-line
vendored translation unit no longer ships. Two things keep it in the tree anyway, and both are
mechanical rather than sentimental:

1. **It verifies the port.** [tests/oracle_tests.cpp](../../oracle_tests.cpp) links this engine and
   compares it against our own code over 80 000 samples spanning years −2000…+3000, at matched
   Terrestrial Time. Since 3.2.0 the library adds corrections fitted to JPL DE441 to the Moon and
   the Sun, which this engine does not have, so the test checks the transcribed series underneath
   them: the Moon's chain with those corrections set to zero, ΔT, and the Sun's light time and
   frames (run on the library's own Earth) come out **bit-identical**; the Earth series agrees within
   the 1-metre gate (6.1e−05 m measured), the residual being this engine's own auto-vectorized
   `VsopCoords` (the test's header comment explains why bit-identity to the engine *binary* is not a
   property any transcription can have — a verbatim copy of that function in another TU already
   disagrees with it). The corrections themselves are checked against JPL, not against this engine. A transcription that is only *believed* correct is worth much less than one a gate rechecks
   on every run, and the cost of keeping it is one cached `.o` in the test build.
2. **It re-checks against upstream on demand.** When a newer upstream tag lands, replacing these two
   files and re-running the suite says immediately whether upstream changed any number we depend on
   — without touching the shipped library at all. That is now a read-only comparison rather than an
   upgrade.

Deleting it would not shrink the shipped library by a byte; it would only remove the evidence.

## Provenance

- Source: https://github.com/cosinekitty/astronomy, tag `v2.1.19` (released 2023-12-14), the two
  files of its C/C++ edition — `astronomy.c` + `astronomy.h` — vendored here under those same
  names on 2026-09-02. No other file from upstream is carried.
- Checksums (verified in-tree with `shasum -a 256` on 2026-09-02). `astronomy.h` is byte-for-byte
  upstream; `astronomy.c` carries exactly one recorded local patch (see the next bullet), so both
  its pristine and its in-tree checksum are given:

  ```
  388920479d819713963ffd0f8ab0677944f66c6c94239ceddddd3b0d5d064432  astronomy.c  UPSTREAM v2.1.19 (13058 lines, 481221 bytes)
  4a34ea5c4b8b5c03b9b86431b543b2070e46d7428457925a1a377b06d2b1cf4f  astronomy.c  IN-TREE (patched, +4 lines)
  83a31011957c2b87e22f0828820f370f1a495aa4d51357bb57d714cde839dc00  astronomy.h  UPSTREAM = IN-TREE ( 1431 lines,  63933 bytes)
  ```

- **Local patches** — `patches/0001-remove-nonatomic-global-counter.patch`, the only one, applied
  2026-09-02. Upstream's `CalcMoon` ends with `++_CalcMoonCount;`, an increment of a non-atomic
  global described in the source as an "undocumented global for performance tuning". Nothing here
  reads it, but the write is a genuine data race under concurrent use — confirmed by
  ThreadSanitizer, which reported it on every concurrent Moon call. It was removed because this
  repo's v2 surface promises thread-safety *by construction*
  ([mdc.h](../../../src/mdc.h), [docs/api.md](../../../docs/api.md)) and, at the time, this
  engine was inside the library. Verified: computed outputs are **bit-identical** before and after
  the patch (same 545-phase comparison, identical checksum).

  **The patch is KEPT, even though that original reason has expired.** The engine no longer ships,
  so its race can no longer reach a consumer, and `tests/run_tsan.sh` no longer compiles this file
  at all. It stays for three reasons, in order of weight:

  1. **Reverting it would change a verified fixture for no gain.** The oracle's job is to be the
     fixed point the port is measured against. Every residual quoted in
     [tests/oracle_tests.cpp](../../oracle_tests.cpp) was measured against *this* file; unpatching it
     would invalidate those numbers' provenance in exchange for nothing.
  2. **The race is still real in code we still compile and run.** This TU is linked into the test
     binary. The oracle sweep is single-threaded today, so the race cannot fire — but "cannot fire
     today" is a property of the caller, not of the code, and parallelizing that 80 000-sample sweep
     is an obvious future optimization that would silently reintroduce it.
  3. It is four lines, recorded as a patch file, and re-applying it after an upgrade is cheap.

  Re-apply this patch after any upstream upgrade, and update the in-tree checksum above.

- License: MIT, from the header comment of both files, quoted verbatim:

  ```
  Astronomy Engine for C/C++.
  https://github.com/cosinekitty/astronomy

  MIT License

  Copyright (c) 2019-2023 Don Cross <cosinekitty@gmail.com>

  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files (the "Software"), to deal
  in the Software without restriction, including without limitation the rights
  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
  copies of the Software, and to permit persons to whom the Software is
  furnished to do so, subject to the following conditions:

  The above copyright notice and this permission notice shall be included in all
  copies or substantial portions of the Software.

  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
  SOFTWARE.
  ```

  That notice stays in the sources; the repo's own [LICENSE](../../../LICENSE) points here.

- **Do not edit these files** beyond the recorded patches above. An oracle that has been quietly
  adjusted is not an oracle. A patch is admissible only when it would otherwise break a *normative*
  contract of this repo; it must land as a file under `patches/`, be described here, and update the
  in-tree checksum above.
- Build integration (**as of 2026-09-03**, when the engine became test-only; it was
  2026-09-02/audit row G43 while it shipped). `astronomy.c` is compiled **as C** — upstream's own
  tested configuration, and `astronomy.h` carries an `extern "C"` guard so C++ translation units
  include it directly. It is built by exactly two scripts, both of which need the oracle:
  - [tests/run_tests.sh](../../run_tests.sh) and [tests/coverage.sh](../../coverage.sh) build and
    cache a shared `tests/.build/astronomy.o` at `-O2` and link it into the test binary, for
    [tests/oracle_tests.cpp](../../oracle_tests.cpp). Coverage deliberately reports our files only.

  And it is deliberately absent from every other path:
  - [CMakeLists.txt](../../../CMakeLists.txt) is `project(mcApi CXX)` and globs `src/*.cpp` only.
    The C language and the `src/*.c` glob existed solely for this file and were removed with it.
  - [tests/check_exports.sh](../../check_exports.sh) builds the shared object from shipping sources
    alone and then **fails if any `Astronomy_*` symbol appears in it at all** — reading the whole
    symbol table, not just the exports, so a statically-linked-but-hidden engine cannot slip past.
    (While it shipped, this script had to compile the engine with `-fvisibility=hidden`; without
    that flag its 119 `Astronomy_*` symbols leaked into the export table — measured, with a negative
    control. That whole problem is now structural rather than flag-dependent.)
  - [tests/run_tsan.sh](../../run_tsan.sh) no longer compiles it. It used to instrument it
    deliberately, because an uninstrumented dependency hides its own races; now every source in the
    binary is ours and all of it is instrumented.
  - [tests/run_tidy.sh](../../run_tidy.sh) still excludes everything under `tests/third_party/` from
    linting — belt-and-braces now that no shipping TU includes it, and kept because `tests/` is
    inside the committed `HeaderFilterRegex`.
- Compilation, measured here on 2026-09-02 (Apple clang 17.0.0 / clang-1700.6.3.2,
  `arm64-apple-darwin25.3.0`):
  - Warning-free as `clang -std=c99 -O2 -Wall`. At `-Wall -Wextra` — the level
    `tests/run_tests.sh` uses — it emits exactly two warnings, both upstream and both benign:
    `-Wunused-parameter` at `astronomy.c:1465` and `-Wmissing-field-initializers` at
    `astronomy.c:11230`. Compiling it as C++17 gives the same two. Vendored code should be
    excluded from the project's warning gate rather than patched (see the "do not edit" rule).
- Object-code size, for the record (this repo reports size deltas on every dependency):
  - `clang -std=c99 -O2 -c astronomy.c` → **195,768 bytes** (191 KiB) object;
    `size(1)`: `__TEXT` 151,371 + `__DATA` 3,776 + other 5,280 = 160,427 bytes of image.
  - Same flags plus `-g`: 569,104 bytes (debug info; not shipped).
  - Compiled as C++17 instead (`clang++ -std=c++17 -O2 -x c++`): 197,384 bytes — +1,616 bytes,
    i.e. the C-vs-C++ choice is not a size question.
  - **None of this reaches a consumer any more.** The shipped delta is now exactly zero: this TU is
    in the test binary and nowhere else.
- Why the pin is a tag and not `master`: `v2.1.19` (2023-12-14) is the newest **release**, but the
  repository is still active and has commits past that tag (master pushed 2025-01-27). Pinning the
  release tag is deliberate: it is reproducible, and it is what the checksums above certify.
  Do not "refresh from master" — cut to a newer tag instead, via the procedure below.
- To upgrade: replace **both** files with the same-named files from a newer upstream tag, re-apply
  the patch above, update this note (tag, release date, checksums, line/byte counts, and the quoted
  notice if upstream's changed), then re-run `tests/run_tests.sh` and the other gates.

  **Read the result differently than you used to.** An upgrade no longer changes what this library
  computes — it changes what the library is *compared against*. So if
  `oracle_port_reproduces_the_reference_engine` starts failing after an upgrade, the finding is
  "upstream changed a number we transcribed", not "our code broke", and the decision is whether to
  follow that change into `src/`. Deciding to follow it is an ephemeris change and belongs to a
  phase that expects outputs to move, with the characterization golden regenerated and reviewed.
  Until then this repo's numbers stay where they are.

## History: why this was vendored in the first place

The engine was brought in on 2026-09-02 to replace this repo's truncated in-house series, which
were measured wrong by margins the product could not absorb — see
[_analysis/02-fix-plan.md](../../../_analysis/02-fix-plan.md) §1 and
[_analysis/07-calculation-audit.md](../../../_analysis/07-calculation-audit.md):

- **G6** — Moon ecliptic λ series truncated (14 of ~60 terms, no E factor): mean −15″, RMS 74″,
  extremes ±270″ vs JPL DE441.
- **G9** — Sun λ truncated (2-term centre) and missing aberration: +29.8″ bias, 12.8″ annual term,
  RMS 33″.
- **G43** — the build/gate integration that vendoring required.
- **G46** — the vendoring pin itself: vendor the release tag and record tag/date/URL/license plus
  the upgrade policy here.

Those defects are fixed, and the fix is now this repo's own code. What remains here is the
evidence that the transcription of it was faithful.
