# Probes for the 3.5.0 plan

Rigs and raw outputs behind [../25-release-3.5.0-plan.md](../25-release-3.5.0-plan.md). Every output file
was produced on this tree (v3.4.0, `ca74c0c`) on 2026-12-19 unless its name says another version. All C++
probes build from the repository root in `bash`; build products go to `tests/.build/` (ignored).

```bash
. tests/sources.sh        # $MDC_CORE_SRCS, $MDC_SRCS
mkdir -p tests/.build
```

| file | what it measures | build and run | output |
|---|---|---|---|
| `usno_phase_check.cpp` | USNO's day name and percent from the library's lit fraction at local noon | `clang++ -std=c++17 -O2 -I. _analysis/25-probes/usno_phase_check.cpp $MDC_CORE_SRCS -o tests/.build/usno_phase_check`; `cat <(usno_phase_check 20454 365 0) <(usno_phase_check 20850 120 -5) \| cmp - usno_phase_golden.txt` | `usno_phase_3.4.0.out` (identical to `usno_phase_golden.txt`, 485 of 485 days) |
| `usno_phase_golden.txt` | USNO's answers for those 485 days (`/api/rstt/oneday`, tz 0 for 2026, tz −5 for 2027-02-01..05-31), as cached by an earlier session; the planned generator replaces it | input | |
| `usno_day_counts.cpp` | civil days that carry each principal name around each principal phase, 1950–2050, UTC and three offsets | `clang++ … usno_day_counts.cpp $MDC_CORE_SRCS` | `usno_day_counts.out` |
| `tithi_vs_iae.cpp` | the library's apparent Moon − Sun longitude against three tithi end times printed in the Indian Astronomical Ephemeris 2022 | `clang++ … tithi_vs_iae.cpp $MDC_CORE_SRCS`; arguments in the file header | `tithi_vs_iae_3.4.0.out` |
| `usno_day_events.cpp`, `usno_day_extract.py` | civil twilight, Sun and Moon upper transit against the cached USNO one-day answers (`tests/.usno_cache`), and what a coarse scan step misses at −18° | `python3 -I _analysis/25-probes/usno_day_extract.py > tests/.build/usno_day.txt`; `clang++ … usno_day_events.cpp $MDC_CORE_SRCS`; `usno_day_events tests/.build/usno_day.txt` | `usno_day_events_3.4.0.out` (six sites), `usno_day_events_3.4.0_five_sites.out` (the five sites an earlier run used) |
| `voc_existing_calls.cpp` | Moon-minus-body longitude rate envelope, cost per void-of-course period built from existing calls, signs with no aspect | `clang++ … voc_existing_calls.cpp $MDC_SRCS` (4.5 min) | `voc_existing_calls_3.4.0.out` |
| `voc_chiron_envelope.cpp` | the same envelope for Chiron | `clang++ … voc_chiron_envelope.cpp $MDC_SRCS` | `voc_chiron_envelope_3.4.0.out` |
| `v330_v340_compare.cpp`, `short_excursions.cpp` | lunar-day number, far-north rise/set and the 1935 eclipse on the v3.3.0 and v3.4.0 sources | built twice, see the file headers (`git archive v3.3.0 src tests/sources.sh`) | `v330_v340_compare.out`; `short_excursions.out` |
| `kp_table_fit.py` | Krishnamurti's printed table (162 rows, whole arcminutes) against one-constant precession models | `python3 -I kp_table_fit.py` | in the plan, section 2.5 |
| `ayanamsa_anchor_checks.py` | Raman's rule and table, Fagan–Bradley's 1950.0 anchor against a precession model | `python3 -I ayanamsa_anchor_checks.py` | in the plan, section 2.5 |
| `asteroid_fit_study.py` | bytes the planets module's own packing needs for Ceres, Pallas, Juno and Vesta | `python3 -I asteroid_fit_study.py DIR` (DIR holds the four Horizons vector files; not kept, digests below) | `asteroid_fit_study.out`; inputs `asteroid_vectors.sha256`, `asteroid_vectors.targets` |
| `codex-research/` | the source research for ayanamsas, tithi, Lilith and the asteroids: `report.md`, its brief, and the pages, JPL responses and kernel headers it cites; `MANIFEST.sha256` pins every file | | |

## What is not here

- The 17 page scans the research cites (`sources/pages/` in `report.md`'s links) are third-party works and are
  not in the repository. They are kept in `MoonDataCalculator_Library-sources/25-page-scans/`, next to it;
  `MANIFEST.sha256` lists the SHA-256 of each image and of nine fragments of archive headers that were not
  kept (they only showed the archives' member names). The values the plan uses are transcribed in the
  commits that need them, with page locators.
- JPL's memorandum [IOM 392R-21-005](https://ssd.jpl.nasa.gov/ftp/eph/small_bodies/asteroids_de441/SB441_IOM392R-21-005_perturbers.pdf)
  on the asteroid kernels and three saved web pages (JPL's directory of those kernels and two pages of the
  Positional Astronomy Centre) are also third-party works. The report links to the three live pages, and
  `MANIFEST.sha256` lists the SHA-256 of all four.
- The four Horizons vector files behind `asteroid_fit_study.out` (36 MB of text) are not kept; the
  request that makes them is in `tools/planets/fetch_horizons_chiron.sh` with `COMMAND='1;'` .. `'4;'`
  and the span `JD 2415020.5 .. 2488069.5`.
