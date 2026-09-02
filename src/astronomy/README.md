# Vendored: Astronomy Engine v2.1.19 (C/C++ edition)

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
  global described in the source as an "undocumented global for performance tuning". Nothing in
  the library reads it, but the write is a genuine data race under concurrent use — confirmed by
  ThreadSanitizer, which reported it on every concurrent Moon call — and this repo's v2 surface
  promises thread-safety *by construction* ([mdc.h](../mdc.h), [docs/api-v2.md](../../docs/api-v2.md)).
  A normative contract outranks the vendoring-hygiene rule below, so the increment is removed.
  Verified: computed outputs are **bit-identical** before and after the patch (same 545-phase
  comparison, identical checksum), and `tests/run_tsan.sh` — the gate that now guards this —
  goes from 4 race reports to 0. Re-apply this patch after any upstream upgrade; the gate fails
  loudly if you forget.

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

  That notice stays in the sources; the repo's own [LICENSE](../../LICENSE) points here.

- **Do not edit these files** beyond the recorded patches above. Everything this repo needs on top
  of the engine goes in a wrapper under `src/` (`sun/sunpos.cpp`, `moon/moonpos.cpp`), never in an
  unrecorded local edit. A patch is admissible only when a *normative* contract of this library
  would otherwise be violated; it must land as a file under `patches/`, be described here, and
  update the in-tree checksum above.
- Build integration (**landed** 2026-09-02, audit row G43): `astronomy.c` is compiled **as C**
  (upstream's own tested configuration — `astronomy.h` already carries an `extern "C"` guard, so
  C++ translation units include it directly). [CMakeLists.txt](../../CMakeLists.txt) declares
  `project(mcApi C CXX)` and globs `src/*.c` alongside `src/*.cpp`;
  [tests/run_tests.sh](../../tests/run_tests.sh) and [tests/coverage.sh](../../tests/coverage.sh)
  build and cache a shared `tests/.build/astronomy.o`;
  [tests/check_exports.sh](../../tests/check_exports.sh) compiles it with `-fvisibility=hidden`
  (without that flag its 119 `Astronomy_*` symbols leak into the shared object's export table —
  measured, with a negative control); [tests/run_tidy.sh](../../tests/run_tidy.sh) excludes both
  the vendored TU and its header from linting; and [tests/run_tsan.sh](../../tests/run_tsan.sh)
  instruments it deliberately, because an uninstrumented dependency would hide its own races.
  Coverage deliberately reports our files only.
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
  - This is the whole engine in one TU; the linker drops what the wrappers never call, so the
    shipped delta is bounded above by these numbers, not equal to them.
- Why the pin is a tag and not `master`: `v2.1.19` (2023-12-14) is the newest **release**, but the
  repository is still active and has commits past that tag (master pushed 2025-01-27). Pinning the
  release tag is deliberate: it is reproducible, and it is what the checksums above certify.
  Do not "refresh from master" — cut to a newer tag instead, via the procedure below.
- To upgrade: replace **both** files with the same-named files from a newer upstream tag, update
  this note (tag, release date, checksums, line/byte counts, measured object size, and the quoted
  notice if upstream's changed), then re-run `tests/run_tests.sh` and the other three gates —
  `tests/coverage.sh`, `tests/run_tidy.sh`, `tests/check_exports.sh` (the exports gate must still
  show only `mc*`/`mdc*` symbols, i.e. no `Astronomy_*` leaking out of the built library).
- Why vendored at all: the engine replaces this repo's truncated in-house series, which were
  measured wrong by margins the product cannot absorb — see
  [_analysis/02-fix-plan.md](../../_analysis/02-fix-plan.md) §1 and
  [_analysis/07-calculation-audit.md](../../_analysis/07-calculation-audit.md):
  - **G6** — Moon ecliptic λ series truncated (14 of ~60 terms, no E factor): mean −15″, RMS 74″,
    extremes ±270″ vs JPL DE441 → replaced by `Astronomy_EclipticGeoMoon`.
  - **G9** — Sun λ truncated (2-term centre) and missing aberration: +29.8″ bias, 12.8″ annual
    term, RMS 33″ → replaced by `Astronomy_SunPosition`.
  - **G43** — the build/gate integration this vendoring requires (see the build note above);
    that row is also where this provenance file was specified.
  - **G46** — the vendoring pin itself: vendor the release tag and record tag/date/URL/license
    plus the upgrade policy here.
