# Contributing

Rules for any change to what the library computes, measures or says: code, generated data, tests
and documentation. Coding agents follow the same rules ([AGENTS.md](AGENTS.md)).

## Change checklist

Work through it for every change that adds or changes a function, a result, a figure or a statement
about the library. Skip only the steps that do not apply.

1. **Source.**
   - Take each definition, formula and data set from a published authority: JPL, IERS and the IAU
     (including SOFA), USNO, NAOJ, IMCCE, the Indian Astronomical Ephemeris, or the original
     publication of a definition. Read the publication or the authority's actual output while
     working; never cite from memory.
   - Where authorities differ, choose by measured agreement and record why in
     [docs/sources.md](docs/sources.md).
   - Where no authority defines a result, write the definition down and call it the library's own.
   - Another program's output is never evidence ([Accuracy claims](#accuracy-claims), rule 4).
2. **Contract.** Before coding, write down the definition, units, frame, time scale, supported date
   range, edge cases and failure codes. They go in [docs/conventions.md](docs/conventions.md) and in
   the function's header comment. Changing a statement already in conventions.md is a breaking change.
   - Version (`MDC_VERSION_*` in [src/mdc.h](src/mdc.h)), compared with the latest `v*` tag: a
     breaking change, including a removed or changed function, raises the major version; a new
     function raises the minor version; any other change to what the library computes raises the
     patch. Raise it once per release, in the first change that needs it, and reset the lower
     parts to 0. `tests/check_exports.sh` fails when functions were added or removed since the tag
     and the version was not raised to match.
3. **Code and data.**
   - Every public function has a header comment (`src/mdc.h`, `src/mdc_astro.h`,
     `src/mdc_planets.h`) that says what it returns and when it fails.
   - Generated data comes only from a generator under `tools/` or `tests/gen_*`. Pin the checksums
     of fixed input files; for live services, record the response digests in the output's header.
     Never edit a generated file by hand; rerun its generator. After changing a generator or a
     module it imports, rerun it and commit the new output with it, or state that it came out
     byte-identical. [tests/fingerprints.py](tests/README.md#generated-files-and-their-sources)
     fails the test run until you do, and when a golden or generator has no entry there: add one
     for each new generator, and have it record its sources when it runs.
   - Add each new library source to its module's list in [tests/sources.sh](tests/sources.sh), and
     each new test file to `MDC_TESTS` there and to the table in [tests/README.md](tests/README.md)
     (the test run fails on an unlisted `*_tests.cpp`). Shell scripts and CI jobs use these lists.
     `tools/sunmoon/generate.py` and the [tools/planets](tools/planets/README.md#regenerate) recipe
     name their sources, so update them when you rename or split one.
     [CMakeLists.txt](CMakeLists.txt), which CI builds, assigns each source to a module by its
     folder; the test run fails when the lists in sources.sh disagree with the folders.
4. **Tests.**
   - Reference values (goldens) come from the authority, written by a script with pinned inputs,
     over the widest range the authority covers. Limits are measured values rounded up; later they
     may only tighten.
   - The characterization snapshot changes only for an intended output change: run
     `tests/regen_characterization.sh` and review the diff value by value. Add each new public
     function to it ([characterization_common.h](tests/characterization_common.h) and
     [gen_characterization.cpp](tests/gen_characterization.cpp)) and to the concurrent calls in
     [thread_safety_check.cpp](tests/thread_safety_check.cpp).
   - Some generated files are computed with the library's own sources, so the suite cannot see
     when they are stale; `tests/fingerprints.py` fails the test run instead and names them. After
     changing the core sources, `src/planets/apparent.cpp` or `src/planets/stations.cpp`, rerun the
     event tools for `de441_stations.h` and `de441_ingress.h`
     ([tools/planets](tools/planets/README.md#regenerate)). After changing `src/math/`, `src/moon/`
     or `src/sun/`, rerun the four fitted includes
     ([tools/sunmoon](tools/sunmoon/README.md#regenerate-and-compare)) and replace the spot-check
     table there with the driver's printout. Commit what moved and report by how much.
   - Run the gates: `tests/run_tests.sh`, `tests/check_exports.sh`, `tests/check_wasm_split.sh` and
     the [Android NDK build](tests/README.md#android-ndk), which CI also runs
     ([.github/workflows/tests.yml](.github/workflows/tests.yml)). For changes to shared code add
     `tests/run_tidy.sh`, `tests/run_tsan.sh`, the
     [sanitizer run](tests/README.md#coverage-and-other-checks) and the
     [suite under Node.js](tests/README.md#emscripten), which CI also runs.
5. **Measure.**
   - Accuracy: compare with the authority over the widest range it covers. Where the comparison is
     narrower, say why; where it is a sample, extend it. Report N, RMS and worst, the era and the
     method. [tools/accuracy](tools/accuracy/README.md) re-runs the full-interval sweeps behind
     [docs/accuracy.md](docs/accuracy.md) and prints its tables; run the groups a change affects
     and update every figure that moved. The test run fails until each group whose sources changed
     has been rerun and `tables.py --compare` has found all its rows in the page.
   - Cost: give a new function a case in [tests/bench/bench.cpp](tests/bench/bench.cpp). Measure
     size and speed before and after, with the method in [docs/performance.md](docs/performance.md).
     Almost any change to library sources moves the linked sizes: run `tests/measure_sizes.sh`
     before and after, and update the table when a figure moves. The test run fails until it has
     found every size in the table. Timings are not checked: re-measure them, with the method in
     performance.md, whenever a change can move them.
6. **Document.** Each fact has one home, listed below. A page that repeats a figure must match its
   home; update both in the same change. `tests/check_docs.py`, run by `tests/run_tests.sh`, fails
   when a link or anchor breaks, when a public function is missing from `docs/api.md`,
   `docs/sources.md`, `docs/performance.md`, the benchmark, the snapshot or the thread-safety
   check, when a measured figure repeated in another page is no longer in `docs/accuracy.md` or
   `docs/performance.md`, and when a golden or page is not indexed. It cannot tell whether the
   words are still true: read the pages your change affects.
7. **Wording.** Treat every file outside the working record as public. Write for outside readers.
   - Say what the library does and how close it comes to its reference, with the purpose first.
   - Omit project history, internal notes and task or audit IDs.
   - Do not link to the working record from public files. Only `CONTRIBUTING.md` and `AGENTS.md`
     may name its directory, to tell contributors where to put records, and
     `tests/check_public_links.sh`, which fails the test run when another public file does.
   - Describe fitted models as fits ("fitted to JPL DE441"), not as "corrected".
8. **Record.** Put decisions, probes and raw measurements in `_analysis/`, the project's published
   working record.
9. **Review.** Before calling a change done, go through [What each kind of change
   touches](#what-each-kind-of-change-touches) row by row. In the pull request, or in an agent's
   report, list each file the matching rows name: updated, or why it needed no change. A reviewer
   checks the change against the same table.

## What each kind of change touches

"Checked" marks what the test run or CI fails on when it is missing. Everything else is checked
only by the author and the reviewer.

| Change | Files to update |
|---|---|
| New public function | Header comment in `src/mdc*.h`. [docs/api.md](docs/api.md) (checked). Contract in [docs/conventions.md](docs/conventions.md). [docs/sources.md](docs/sources.md): whose method and data compute it, what it was checked against and the headline agreement, linked to accuracy.md (presence checked). The measurement in [docs/accuracy.md](docs/accuracy.md) from [tools/accuracy](tools/accuracy/README.md) or a new sweep there. Goldens and tests. Snapshot and thread-safety check (checked). Benchmark case and [docs/performance.md](docs/performance.md) row (checked), sizes from `tests/measure_sizes.sh`. [README.md](README.md) module table when it adds a kind of result. Minor version (checked). |
| Change to what an existing function computes | Snapshot, regenerated and reviewed (checked: the test run fails until then). Goldens computed from library sources and the fitted includes (step 4; checked). Affected tools/accuracy groups, then every figure that moved in accuracy.md (checked) and its repeats in sources.md and README.md (repeats checked). Sizes (checked) and timings in performance.md. The topic page if the method changed. conventions.md if a definition changed, which makes it a breaking change (major version); otherwise the patch version. |
| New data source, generator or golden | Generator under `tools/` or `tests/gen_*` with pinned inputs, and its README. Its entry in [tests/fingerprints.py](tests/fingerprints.py) (checked). [tests/README.md](tests/README.md) for a golden (checked). [LICENSE](LICENSE): credit and the source's reuse terms. [docs/references.md](docs/references.md): citation. sources.md: where the result's data comes from. |
| New source file, module or build step | [tests/sources.sh](tests/sources.sh) (checked against the folders and the test files), [CMakeLists.txt](CMakeLists.txt) (CI builds it), the source lists in `tools/sunmoon/generate.py` and the tools/planets recipe, [docs/architecture.md](docs/architecture.md) for modules, README.md for build steps. |
| Third-party code in `tests/third_party/` | Its README there: version, source link and SHA-256 (checked), and any local patch. [LICENSE](LICENSE). |
| A new gate or CI job | [.github/workflows/tests.yml](.github/workflows/tests.yml), the gate list in step 4 and the commands in [tests/README.md](tests/README.md). |
| Documentation only | The statement's home (below), its repeats (figures checked), [docs/README.md](docs/README.md) for a new page (checked). |

## Where each kind of statement goes

| Statement | Home |
|---|---|
| What a function does, its arguments and return codes | Its header comment and [docs/api.md](docs/api.md) |
| Definition, units, frames, time scale, supported range, edge cases | [docs/conventions.md](docs/conventions.md) |
| A measured figure, with era, N, RMS / worst and method | [docs/accuracy.md](docs/accuracy.md) |
| Where a result's data and formulas come from, and its headline agreement | [docs/sources.md](docs/sources.md) |
| A citation | [docs/references.md](docs/references.md) |
| Size and speed | [docs/performance.md](docs/performance.md) |
| Modules and what each links | [docs/architecture.md](docs/architecture.md) |
| How a topic works (Sun, Moon, phases, rise and set, lunar days, time) | Its topic page in [docs/](docs/README.md) |
| What is and is not included, and how to build | [README.md](README.md) |
| Goldens, their scripts and how to regenerate them | [tests/README.md](tests/README.md) |
| How to rebuild generated data | The generator's README under `tools/` |
| Third-party code, data credits and licences | [LICENSE](LICENSE) |
| A new page | [docs/README.md](docs/README.md), the page index |

conventions.md cites accuracy.md rather than copying its figures. README.md and sources.md repeat a
few headline figures, which must match accuracy.md.

## Accuracy claims

1. **Measure, or cite a source you read while writing.** Nothing, a figure or a statement about a
   source, rests on memory.
2. **State the era and the comparison method.** A figure without them is not a claim. Event times
   against USNO are either RAW (our instant minus the published, minute-rounded instant) or ROUNDED
   (ours rounded to the minute first, which is what "minute-exact" counts). The two differ by
   design. This applies to every event-time comparison, rise and set included.
3. **Test a proposed cause across the full range of years the reference service covers.**
   Different causes can produce similar trends over a short span. Include years outside the
   golden sample whenever the service provides them. USNO coverage varies by service.
   The main USNO phase sample covers 1997 and 2020–2030. A separate test compares phase times
   in 2055, 2070, 2085 and 2100. Other suites cover different spans. See the
   [test guide](tests/README.md#usno-almanacs-and-sidereal-time) for each suite's coverage.
4. **Only a published authority, or a measurement made here, is evidence.** Another program's
   output is not: not a fork of this engine, another library or an app. Other software may bound
   our own transforms and approximations against the same model (the test suite compiles
   astronomy-engine for that, and uses Swiss Ephemeris for the house math). It never supports a
   claim of agreement with an authority or with the real sky.
