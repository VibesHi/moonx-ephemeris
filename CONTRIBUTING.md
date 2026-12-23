# Contributing

Rules for any change to what the library computes, measures or says: code, generated data, tests
and documentation. Coding agents follow the same rules ([AGENTS.md](AGENTS.md)).

## Judge the request first

A request for a new function or a changed result can be wrong: a loose definition, a formula nobody
publishes, or something an existing call already gives. Before writing code, find out:

- **The definition.** Which published source defines the result, and does the request state it as the
  source does? Read the source.
- **What exists.** Does a call in [docs/api.md](docs/api.md) already give it, alone or with a line of the
  caller's own code?
- **The shape.** What is the smallest function that answers it, in the form of its neighbours?
- **The effect.** What does it add in size, and which existing results would move, by how much? Measure
  with a prototype outside the repository.

Put the answers in an issue, or to the maintainer directly, and wait for a yes before building. The
approved proposal becomes a note in `_analysis/`, committed with the first branch that carries it out.
If a later measurement shows that a detail should differ, say so in the pull request. If it changes what
the caller gets, ask again first.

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
   the function's header comment.
   - A function that searches for an event also follows [the rules for searches](#a-new-search-for-an-event).
   - Version (`MDC_VERSION_*` in [src/mdc.h](src/mdc.h)), compared with the latest `v*` tag, by
     the rule in [Versions](#versions). Raise it once per release, in the first change that needs
     it, and reset the lower parts to 0.
   - Add each change a user of the library can notice to [CHANGELOG.md](CHANGELOG.md), under the
     current version, with its measured size.
3. **Code and data.**
   - Every public function has a header comment (`src/mdc.h`, `src/mdc_astro.h`,
     `src/mdc_planets.h`) that says what it returns and when it fails.
   - Generated data comes only from a generator under `tools/` or `tests/gen_*`. Pin the checksums
     of fixed input files; for live services, record the response digests in the output's header.
     Never edit a generated file by hand; rerun its generator. After changing a generator or a
     module it imports, rerun it and commit the new output with it, or state that it came out
     byte-identical. [tests/fingerprints.py](tests/README.md#generated-files-and-their-sources)
     fails the test run until you do, when a generated file was edited after it was generated,
     and when a golden, a file marked as generated, a generator or a fetch script has no entry
     there. Give each new generator an entry; the generator, or its README recipe, records it.
     State in a generated file's first lines which generator wrote it and that it must not be
     edited. Every input is public, and each recipe downloads it or reads a file in the
     repository, so anyone can rerun what the check names. A few inputs were typed from printed
     pages, such as the [ayanamsa tables](tools/ayanamsa/README.md) and Dalton's
     [table of houses](tools/accuracy/README.md). They are kept in the repository, and the README
     beside each names the pages to check it against. Three outputs can differ for someone else. The size table needs the toolchain it
     names (Apple clang on macOS and Emscripten). `chiron_data.cpp` and `asteroid_data.cpp` come
     from JPL Horizons, which answers with its current orbit solution
     ([tools/planets](tools/planets/README.md#chiron)). Leave those failing and say so in the pull
     request; a maintainer reruns them.
   - Add each new library source to its module's list in [tests/sources.sh](tests/sources.sh), and
     each new test file to `MDC_TESTS` there and to the table in [tests/README.md](tests/README.md)
     (the test run fails on an unlisted `*_tests.cpp` or one missing from that table). Shell scripts
     and CI jobs use these lists. `tools/sunmoon/generate.py` and the
     [tools/planets](tools/planets/README.md#regenerate) recipe name the files they compile, so
     update them when you rename or split one; their fingerprints cover the whole folders, so a
     new file is a source either way. [CMakeLists.txt](CMakeLists.txt), which CI builds, assigns
     each source to a module by its folder; the test run fails when the lists in sources.sh
     disagree with the folders.
   - Shell scripts must run in macOS's bash 3.2 and in Ubuntu's: `grep` rather than `rg`, no options that
     only GNU tools have. `set -e` has no effect inside `if ( … )` or before `||`, so a script that runs
     other checks starts each as its own command and looks at its exit status.
4. **Tests.**
   - Reference values (goldens) come from the authority, written by a script with pinned inputs,
     over the widest range the authority covers. Limits are measured values rounded up; later they
     may only tighten.
   - A bug fix comes with a test that fails before the fix and passes after it.
   - The characterization snapshot changes only for an intended output change: run
     `tests/regen_characterization.sh` and review the diff value by value. Add each new public
     function to it ([characterization_common.h](tests/characterization_common.h) and
     [gen_characterization.cpp](tests/gen_characterization.cpp)), compare every new field in
     [characterization_tests.cpp](tests/characterization_tests.cpp), and add the function to the
     concurrent calls in [thread_safety_check.cpp](tests/thread_safety_check.cpp).
   - Some generated files are computed with the library's own sources, so the suite cannot see
     when they are stale; `tests/fingerprints.py` fails the test run instead, names each one and
     the recipe that regenerates it. After changing the core sources or `src/planets/`, that is
     the event tools for `de441_stations.h` and `de441_ingress.h`
     ([tools/planets](tools/planets/README.md#regenerate)); after changing `src/math/`,
     `src/moon/` or `src/sun/`, the four fitted includes
     ([tools/sunmoon](tools/sunmoon/README.md#regenerate-and-compare)), whose README table must
     then match the driver's printout. Commit what moved and report by how much.
   - Compare the results of two different functions with a tolerance, not for equal numbers, unless the
     contract promises the same number. Apple processors use fused multiply-add and GitHub's x86
     machines do not, so the last digits differ. Take the tolerance of a new snapshot field from the
     spread between the builds of `tests/run_all.sh`, and note the reason beside it when the quantity
     is flat, like the time of a perigee.
   - Before you call new code tested, break it on purpose, one mistake at a time (a wrong sign, `<` for
     `<=`, a skipped step), and see that a test fails each time. Name in the pull request any part that
     no test can reach.
   - While you work, run [tests/run_tests.sh](tests/run_tests.sh). Run
     [tests/run_all.sh](tests/run_all.sh) once before a push: it runs what GitHub requires on a
     pull request ([.github/workflows/tests.yml](.github/workflows/tests.yml)), and the suite as x86-64
     code on an Apple processor, in a minute or two. Each check can also be run alone
     ([test guide](tests/README.md#coverage-and-other-checks)).
   - After a change to library sources, work in this order, so that nothing slow runs twice:
     `tests/run_all.sh tidy` and the new tests alone, then the snapshot, then `tests/run_all.sh`, in which
     only `tests` may fail and only for records that are out of date. Then regenerate those records
     (goldens, sizes, step 5's tables) and finish with `tests/run_tests.sh`.
5. **Measure.**
   - Accuracy: compare with the authority over the widest range it covers. Where the comparison is
     narrower, say why; where it is a sample, extend it. Report N, RMS and worst, the era and the
     method. [tools/accuracy](tools/accuracy/README.md) re-runs the full-interval sweeps behind
     [docs/accuracy.md](docs/accuracy.md) and prints its tables; run the groups a change affects
     and update every figure that moved. The test run fails until each group whose sources changed
     has been rerun and `tables.py --compare` has found all its rows in the page.
     `tools/accuracy/all.sh` does both for every group with one command.
   - Cost: give a new function a case in [tests/bench/bench.cpp](tests/bench/bench.cpp). Measure
     size and speed before and after, with the method in [docs/performance.md](docs/performance.md).
     Almost any change to library sources moves the linked sizes: run `tests/measure_sizes.sh`
     before and after, and update the table when a figure moves. The test run fails until it has
     found every size in the table. Timings are not checked: re-measure them, with the method in
     performance.md, whenever a change can move them. To time only new cases, give the benchmark part of
     their name, and time a few published cases with them as a control.
6. **Document.** Each fact has one home, listed below. A page that repeats a figure must match its
   home; update both in the same change. `tests/check_docs.py`, run by `tests/run_tests.sh`, fails
   when a link, an anchor or a repository path named in a public page is broken, when a
   public function is missing from `docs/api.md`, `docs/sources.md`, `docs/performance.md`, the
   benchmark, the snapshot or the thread-safety check, when a page names an `mdc...` function that
   does not exist, when a measured figure or RMS / worst pair repeated in another page is not in
   `docs/accuracy.md` or `docs/performance.md`, and when a golden, test file or page is not
   indexed. It cannot tell whether the words are still true, or whether a repeated pair belongs
   to the quantity it is quoted for: read the pages your change affects.
7. **Wording.** Treat every file outside the working record as public. Write for outside readers.
   - Say what the library does and how close it comes to its reference, with the purpose first.
   - Omit project history, internal notes and task or audit IDs. CHANGELOG.md says what changed in
     each release and by how much, not how the work went.
   - Do not link to the working record from public files. Only `CONTRIBUTING.md` and `AGENTS.md`
     may name its directory, to tell contributors where to put records, and
     `tests/check_public_links.sh`, which fails the test run when another public file does.
   - Describe fitted models as fits ("fitted to JPL DE441"), not as "corrected".
   - Never commit another party's document: a paper, book page, memo, saved web page, image or
     archive. Keep it outside the repository, and commit its link, its SHA-256 and the values read
     from it. This holds for the working record too.
   - Never commit private names, machine paths, keys or links to private chats.
     [tests/check_publishable.py](tests/README.md#coverage-and-other-checks) fails the test run on
     these, in the files and in every commit not pushed yet. Material the project may publish gets
     an entry there with the reason. A script cannot judge everything, so review the commits by
     [the list in AGENTS.md](AGENTS.md#before-a-push-or-a-merge-to-master) once before a push or merge.
8. **Record.** Put decisions, probes and raw measurements in `_analysis/`, the project's published
   working record.
9. **Review.** Before calling a change done, go through [What each kind of change
   touches](#what-each-kind-of-change-touches) row by row. In the pull request, or in an agent's
   report, list each file the matching rows name: updated, or why it needed no change. A reviewer
   checks the change against the same table.

## A new search for an event

These are the rules for every new function that finds the next or the most recent event. Older functions
keep the contracts they have.

- **Direction.** A next search looks strictly after its input, a most recent search strictly before it.
- **One event, one time.** Every start and both directions return the same `double` for an event. Solve
  between points that do not depend on the caller's time, such as a fixed grid in TT or a station.
- **Continuing.** The next call starts at the exact returned time. The `when + 60` of older searches loses
  an event when two lie less than a minute apart.
- **Steps of ΔT.** The model steps back at eight dates, so a stretch of TT repeats. The event is reported
  once, at the earlier engine time (`FirstTimeAt` in [src/core.h](src/core.h)).
- **The ends.** Say what the caller gets when no event is left within the supported times or the body's
  data: in the core status 0 with NaN and −1, in the planets module status 5. Say whether an event past the
  last supported input can be returned.
- **Targets.** Equal targets, and targets that come out at one time, are one event with the lowest index.
- **Precision.** Say how closely the time is solved, and what happens where the quantity is flat or
  turns back just at the target.

Its tests cover: the published reference in both directions; walks forward and backward over the whole
range that give the same list; starts at an event, one `double` beside it and between two; targets a
minute, a second and nothing apart; a turning point just short of a target, at it and just past it;
each step of ΔT; the first and last dates and the ends of the data; and every argument error.

## What each kind of change touches

"Checked" marks what the test run or CI fails on when it is missing. Everything else is checked
only by the author and the reviewer.

| Change | Files to update |
|---|---|
| New public function | Header comment in `src/mdc*.h`. CHANGELOG.md under Added. [docs/api.md](docs/api.md) (checked). Contract in [docs/conventions.md](docs/conventions.md). [docs/sources.md](docs/sources.md): whose method and data compute it, what it was checked against and the headline agreement, linked to accuracy.md (presence checked). The measurement in [docs/accuracy.md](docs/accuracy.md) from [tools/accuracy](tools/accuracy/README.md) or a new sweep there. Goldens and tests. Snapshot and thread-safety check (checked). Benchmark case and [docs/performance.md](docs/performance.md) row (checked), sizes from `tests/measure_sizes.sh`. [README.md](README.md) module table when it adds a kind of result. Minor version (checked). |
| Change to what an existing function computes | Snapshot, regenerated and reviewed (checked: the test run fails until then). Goldens computed from library sources and the fitted includes (step 4; checked). Affected tools/accuracy groups, then every figure that moved in accuracy.md (table rows and quoted results that a sweep prints are checked, the rest of the text is not) and its repeats in sources.md and README.md (repeats checked). Sizes (checked) and timings in performance.md. The topic page if the method changed. conventions.md if a definition changed. CHANGELOG.md under Changed, with the measured size (checked: an entry is required once the snapshot differs from the latest tag's). Minor version, or major if a unit, frame, time scale, range or return code changed ([Versions](#versions)). |
| New data source, generator or golden | Generator under `tools/` or `tests/gen_*` with pinned inputs, any fetch script (`fetch_*`), and its README. Their entry in [tests/fingerprints.py](tests/fingerprints.py) (checked). [tests/README.md](tests/README.md) for a golden (checked). [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md): credit and the source's reuse terms (that each download site is named there is checked). [docs/references.md](docs/references.md): citation. sources.md: where the result's data comes from. |
| New option on an existing function | Its header comment and [docs/api.md](docs/api.md). [docs/conventions.md](docs/conventions.md). sources.md and accuracy.md for the option's method and measurement. A snapshot scenario and tests that use it. A benchmark case and performance.md row when its cost differs. README.md "Not included" if it was listed there. CHANGELOG.md under Added. Minor version. |
| Removed or renamed function | Header, api.md, sources.md, performance.md and every page naming it (an unknown name is checked), the benchmark, the snapshot and thread-safety check (they stop compiling), tests, accuracy.md rows and the sweep that printed them, README.md's example (checked: it is compiled), THIRD_PARTY_NOTICES.md if it names the file. A deprecation in a minor release first, then the change in a major one (checked), under Removed in CHANGELOG.md. |
| New source file, split or rename | [tests/sources.sh](tests/sources.sh) (checked against the folders and the test files), [CMakeLists.txt](CMakeLists.txt) (CI builds it), the files named by `tools/sunmoon/generate.py` and the tools/planets recipe, THIRD_PARTY_NOTICES.md where it names the file (checked), README.md for build steps. |
| New module (`src/<name>/` and `src/mdc_<name>.h`) | Everything in the row above, the header lists in `tests/check_docs.py`, `tests/check_exports.sh`, `tests/check_wasm_split.sh` and `tests/measure_sizes.sh` (checked: a new public header fails until then), the source list in `tests/fingerprints.py`, CMakeLists.txt, [docs/architecture.md](docs/architecture.md), README.md's module table and performance.md's size table. |
| Third-party code in `tests/third_party/` | Its README there: the SHA-256 of every vendored source file (checked), version, source link and any local patch. [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md). |
| A new, renamed or removed gate or CI job | The required checks in GitHub's ruleset for `master`, which go by job name. [.github/workflows/tests.yml](.github/workflows/tests.yml), [tests/run_all.sh](tests/run_all.sh), step 4, the commands in [tests/README.md](tests/README.md), and the gate lists in README.md and docs/architecture.md. |
| Documentation only | The statement's home (below), its repeats (figures checked), [docs/README.md](docs/README.md) for a new page (checked). |

## Branches and pull requests

`master` always holds a working version, and releases are tagged on it. Nobody pushes to it directly:
every change arrives through a pull request, the maintainers' changes included. There is no separate
development branch.

1. **Branch** from the current `master`, or from a fork if you have no write access. Keep one topic per
   branch. Name it `type/short-description`, in lower case with hyphens, such as
   `fix/moonrise-near-the-pole`:

   | Type | For |
   |---|---|
   | `feat/` | A new function, option or data set |
   | `fix/` | A wrong result, a failure or a wrong statement |
   | `docs/` | Documentation only |
   | `chore/` | Tests, CI, tools and clean-up that change no result |

2. **Commit** in steps that each pass the tests. The first line says what the commit does, such as
   "Add mdcDayPhase, the phase name of a day". The text below it says why, with the measured size of any
   change in results.
3. **Review before you push**, by [the list in AGENTS.md](AGENTS.md#before-a-push-or-a-merge-to-master).
   A pushed branch is public at once, and the commits of a pull request stay visible after its branch
   is deleted.
   Push by commit and name, `git push origin COMMIT:refs/heads/BRANCH`. A Git client pushes the branch
   that is checked out, which may already be the next one.
4. **Open a pull request** to `master` and fill in [the template](.github/pull_request_template.md): what
   changes and why, the sources, the measured effect and the list from the checklist's Review step. Open
   it as a draft while it is unfinished.
5. **Merge** when the required checks pass, with a merge commit, and delete the branch. Squashing or
   rebasing on GitHub would give the commits new IDs, and the working record in `_analysis/` names
   commits by ID. If `master` has moved and the two conflict, merge `master` into the branch.

**Several features in one release.** Give each its own branch and pull request. All of them edit the
changelog and the recorded fingerprints, so start each branch from the tip of the one before instead
of waiting for its merge, and merge them in that order. The first one raises the version and opens the
changelog section, and the others add to it. The release is tagged after the last merge.

## Versions

The version tells a program that uses the library whether it can upgrade without changes. Better
computed values are expected in any release: [CHANGELOG.md](CHANGELOG.md) lists each change with
its size, and a major version is kept for changes that can break a program.

- **Major**: a change that can break a program written against the previous release.
  - A public function removed or renamed, or its signature changed.
  - A different unit, frame or time scale for an argument or result (ecliptic of date to J2000,
    TT to UTC), or a different angle range ([0, 2π) to (−π, π]).
  - A return code with a new meaning.
  - An input in the supported range that worked and now fails, or a narrower supported range.

  Deprecate first: mark the function or behaviour in its header comment and in the changelog in a
  minor release, and change it in the next major one. Batch breaking changes into one major release.
- **Minor**: a new function or option (a house system, an ayanamsa). A change to computed values
  within the same definition: a new model, a refit, a correction such as light time, nutation or
  the true obliquity. An edge case that now returns a result where it failed before.
- **Patch**: a fix that makes the library do what its documentation says, a documentation
  correction, or an internal change that moves no value.

`tests/check_exports.sh` compares with the latest `v*` tag. It fails when a function was removed or
its signature changed without a new major version, when one was added without a new minor version,
when library code changed (comments aside) with the version unchanged, and when the
characterization snapshot differs from the tag's while the changelog lists nothing for the current
version. `tests/check_docs.py` fails when CHANGELOG.md has no section for the current version.
Whether any other change is major, minor or patch is for the author and the reviewer to decide by
the list above.

## Releases

1. Raise `MDC_VERSION_*` in `src/mdc.h` ([Versions](#versions)) in the first change after a release
   that needs it, with a new section for that version at the top of CHANGELOG.md. Each later change
   adds its entry there.
2. The version lines count as code for `tests/fingerprints.py`, and they move the linked sizes, so
   rerun what it names, starting with `tests/measure_sizes.sh`.
3. Run `tests/run_tests.sh` on macOS too, because CI runs only on Linux.
4. With every gate passing and [the review before a push](AGENTS.md#before-a-push-or-a-merge-to-master)
   done, merge the pull request. Then tag its merge commit on `master` as `vMAJOR.MINOR.PATCH`,
   matching the macros. The version's changelog section is the release notes.

## Where each kind of statement goes

| Statement | Home |
|---|---|
| What changed in each release, and by how much | [CHANGELOG.md](CHANGELOG.md) |
| What a function does, its arguments and return codes | [docs/api.md](docs/api.md); the header comment summarises it. Keep both in step (not checked) |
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
| Third-party code, data credits and licences | [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md). LICENSE holds only the MIT text, so that GitHub and other tools recognize it |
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
