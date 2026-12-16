# 22 · Constellations: one IAU method for the 13-sign zodiac and for the real constellation

Plan and downloads (§8) approved on 2026-12-16. Built the same day. Sections 1–8 are the plan as
reviewed. Section 9 records what the measurements settled and what changed from the plan.

## 1. The request

Build, test and document one IAU boundary lookup for both the 13-sign zodiac and the constellation
behind a body.

## 2. Why the date and latitude matter

**Precession.** The IAU boundaries are fixed to the stars. Their tropical longitudes, measured from
the equinox of date, move by the general precession, 50.3″ a year, about 1.4° a century. A fixed
table of tropical longitudes is valid only for its epoch. A change of epoch shifts all the starts
by about the same amount.

**Latitude.** The ecliptic passes through 13 unequal signs, with Ophiuchus between Scorpius and
Sagittarius. The zodiac uses the point on the ecliptic at the body's longitude, ignoring latitude
by convention. The constellation actually behind a body also depends on its latitude. The Moon
reaches about 5° from the ecliptic, and some planets further, into constellations off the zodiac.

## 3. The authority

- **The boundaries are the IAU's**: adopted in 1928 and published by E. Delporte,
  *Délimitation scientifique des constellations* (Cambridge, 1930), as arcs of constant right
  ascension and declination in the equinox of **B1875.0**.
- **Roman (1987)**, "Identification of a Constellation from a Position", PASP 99, 695; CDS catalogue
  **VI/42**. Delporte's boundaries as 357 rows (RA range and southern declination in B1875, then the
  constellation), sorted so that a position is found by searching declination bands; a reference
  program (FORTRAN and C) with a precession step to 1875; and eight worked examples in its ReadMe
  (equinox 1950.0, for instance RA 5.12 h, Dec +9.12° is in Orion). One row was corrected by
  N. G. Roman in 1999. ReadMe read on 2026-12-16 from the CDS mirror at
  `https://vizier.cfa.harvard.edu/ftp/cats/6/42/ReadMe` (the main CDS site was down).
- **Davenhall and Leggett (1989)**, CDS catalogue **VI/49**: the boundary vertices for B1875
  (`bound_18.dat`, the original) and J2000 (`bound_20.dat`, interpolated, with a 2024 fix to
  Cepheus and Ursa Minor). In J2000 the boundaries are no longer arcs of constant RA or Dec, so
  VI/49 serves as an independent digitization to **cross-check** Roman's table, not as the lookup.
  (From the search summary of its ReadMe; to be read in full when the mirror answers.)

The method is therefore fixed by the authority: turn the body's position into equatorial
coordinates of B1875.0, then find the band. The only choice is how to precess (§4 R4).

## 4. Measurements before building

- **R1. The ecliptic's constellations, every year −2000…+3000.** Where the true ecliptic of date
  crosses each boundary; whether it ever passes through a constellation outside the 13 (a corner of
  Cetus or Orion, say); how fast each start moves. Calculate the start longitudes for each year
  and check the preliminary J2000 crossing values against the IAU boundaries.
- **R2. Roman's eight worked examples**, reproduced exactly.
- **R3. Roman against Davenhall and Leggett**: every arc in VI/42 present in VI/49's B1875 file.
- **R4. The precession chain to B1875.** The boundaries live in the old FK4 system. Candidates:
  (a) the precession in Roman's program, which reproduces the published method; (b) J2000 to FK4
  B1950 by the standard FK5-to-FK4 transformation (SOFA's `iauFk524`), then Newcomb's precession to
  B1875; (c) IAU 2006 precession straight back to 1875, ignoring the FK4/FK5 difference. They should
  differ by about an arcsecond, which matters only for a body within that distance of a boundary
  (for the Sun, about 24 s of its crossing time). Choose by measured agreement with R2 and R3.

## 5. Proposed API

One method, three small functions, in the astro module (`mdc_astro.h`), since the zodiac is astrology
and the core must not grow. Names are proposals.

| function | answers |
|---|---|
| `mdcConstellation(t, lonRad, latRad, &index)` | the IAU constellation (0–87, a documented table of the IAU abbreviations) of a position given as true ecliptic longitude and latitude of date, the frame every position function in this library returns |
| `mdcZodiacConstellation(t, lonRad, &sign13, &degInSign)` | the 13-sign band: the constellation of the ecliptic point at that longitude, latitude ignored by definition; Aries = 0 … Ophiuchus = 8 … Pisces = 12, and degrees into the sign |
| `mdcZodiacConstellationStarts(t, starts13)` | the 13 start longitudes at time `t`, for drawing a chart wheel |

Open points the measurements settle: what `mdcZodiacConstellation` returns where the ecliptic crosses
a non-zodiac constellation (if R1 finds any); whether a "next constellation change" search, like
`mdcNextZodiacIngress`, is wanted now or later.

## 6. Tests (in the repository, run in CI)

- Roman's eight worked examples (golden from the ReadMe).
- Every row of the boundary table: a point just inside each band's southern edge returns that
  constellation, directly in B1875.
- The B1875 table against VI/49's vertices (R3) and the J2000 starts against VI/49's J2000 file.
- Defining properties: the 13 bands are contiguous and cover 360°; wraparound at 0°; continuity in
  time.
- Speed and size targets: under 1 µs a call, a few KB of data (357 rows).

## 7. Documentation

- [api.md](../docs/api.md): the three functions. [conventions.md](../docs/conventions.md): the two
  definitions (the band by longitude; the real constellation) stated as conventions, with the IAU
  boundaries as the authority. [accuracy.md](../docs/accuracy.md): R1–R4 results.
  [sources.md](../docs/sources.md): a row for constellations.

## 8. Data to download

From CDS through its Harvard mirror (`vizier.cfa.harvard.edu`), into a temporary folder first:

| file | catalogue | size | use |
|---|---|---|---|
| `data.dat` | VI/42 (Roman) | 357 lines of 29 characters, about 10.7 KB | the boundary table the library embeds |
| `program.c` | VI/42 (Roman) | 156 lines, under 12 KB | the reference method, for R2 and R4; not compiled in |
| `ReadMe`, `bound_18.dat`, `bound_20.dat` | VI/49 (Davenhall and Leggett) | ReadMe 5 912 B; the two data files' sizes will be stated before downloading (the mirror timed out on 2026-12-16) | the R3 cross-check |

The terms for embedding Roman's table (CDS's, and the catalogue's own) are to be read and recorded
in `LICENSE` before anything ships.

## 9. Results (2026-12-16)

**Downloads.** All from the Harvard mirror; sizes and SHA-256s in
[tools/constellations/README.md](../tools/constellations/README.md). VI/42: `ReadMe`, `data.dat`
(10 710 B, 357 rows), `program.c` (5 455 B). VI/49: `ReadMe`, `bound_18.dat` (40 690 B, 1 565 rows),
`bound_20.dat.gz` (121 254 B; 12 948 rows; the uncompressed name returned 404). Also read, not used:
VI/49's `constell.txt`, and `constbnd.dat` and `constbnd.txt` (added in 2007, prepared by
Bill J. Gray, with each boundary's neighbour). The `bound_20.dat` now served is **sorted by right
ascension**, not by constellation polygon as its 1989 description says, so its points cannot be
joined in file order.

**What changed from the plan, and why.**
1. **Exact boundary values.** Roman prints 0.0001 h and 0.0001°. Every one of his 237 right ascensions
   lies within 0.12 s of a whole second of time, and every one of his 200 declinations within 0.002′ of
   a whole arcminute; each such value is also one of VI/49's 1875 vertices. Delporte's boundaries are
   therefore whole seconds and arcminutes, and the library stores those. Roman's rounding would have
   moved a boundary by up to about 2″.
2. **Precession: IAU 2006 straight to B1875.0** (R4 candidate c). R2 and R3 could not choose: no
   example lies near a boundary, and R3 involves no precession. VI/49's year-2000 boundaries did choose
   (below). Candidate (b), FK5 to FK4 and then Newcomb, was not built: it needs SOFA's `iauFk524`, not
   downloaded, for a residual already within 0.64″.
3. **Closed-form sign starts.** A scan along the ecliptic took about 170 µs a call. R1 found that each
   sign is entered across one boundary over the whole domain, so each start is an exact intersection
   of the ecliptic with one meridian or parallel of 1875 (`constellations.cpp`, `kZodiacStartEdges`),
   checked against the scan by the tests.
4. **Signs and offsets in radians** (`offsetRad`), the library's unit, rather than the plan's
   "degInSign".

**R1. The ecliptic's constellations** (probe `r1_r4_ecliptic.cpp`). Every year −2000…+3000 the mean
ecliptic of date crosses exactly 13 boundaries, never into a constellation outside the 13. A 0.001°
scan at six epochs finds the same 13. Each sign is entered across the same boundary all along: right
ascension 1h40m (Aries), 3h17m (Taurus), 5h53m (Gemini), 7h53m (Cancer), 9h15m (Leo), 11h31m (Virgo),
14h15m (Libra), 16h16m (Ophiuchus), 17h36m (Sagittarius), 20h00m (Capricornus), 21h52m (Aquarius);
declination −20° (Scorpius) and −4° (Pisces). Widths 6.017° (Scorpius, +3000) to 44.107° (Virgo, −2000).
So `mdcZodiacConstellation` never meets a non-zodiac constellation, the open point of §5. The J2000
mean starts: Aries 28.6868°, Taurus 53.4171, Gemini 90.1399, Cancer 117.9879, Leo 138.0383, Virgo
173.8506, Libra 217.8100, Scorpius 241.0472, Ophiuchus 247.6376, Sagittarius 266.2375, Capricornus
299.6560, Aquarius 327.4875, Pisces 351.6500. The preliminary J2000 crossings (§4 R1) agree with
these to 0.001°.

**R2.** Roman's eight examples, through the library's chain from B1950.0: 8 of 8 (test).

**R3.** With the exact values, along all 1 563 boundary segments of VI/49's `bound_18.dat` the search
gives the constellation on exactly one side, 0.01″ off the line. The generator runs this check every
time. (With Roman's rounded values and `constbnd.dat`'s neighbours, all 1 562 segments also gave the
listed neighbour on the other side, 3e−3° off the line; scratch probe, not kept.)

**R4. Precession** (probes `r4_vi49.cpp`, `j2000_vs_vi49.cpp`, `r1_r4_ecliptic.cpp`):

| chain to 1875 | against VI/49's year-2000 boundaries, 1 533 original vertices |
|---|---|
| IAU 2006 (chosen) | RMS 0.340″, worst 0.514″; VI/49 minus ours: +0.292″ in RA·cos Dec, +0.009″ in Dec |
| Roman's Herget/Newcomb | RMS 1.200″, worst 1.614″ |

The two chains, crossing by crossing along the ecliptic: 0.07″ apart at 1875, 0.64″ at 1950, 1.12″ at
2000, 2.05″ at 2100, 9.3″ at 3000, 24″ at year 0, 82″ at −2000. The steady +0.29″ is most likely the
FK4 system of the 1875 coordinates (its equinox and E-terms), which the library does not model.

**The J2000 starts against VI/49.** Where VI/49's year-2000 boundaries cross the J2000 mean ecliptic.
The points on each boundary are selected by carrying them back to 1875 with our precession (within
20″ of the boundary). The crossing is interpolated between VI/49's own points either side of the
ecliptic. For the two parallels, whose year-2000 image is a small circle, the chord's own error on
that pair (3.96″ for Scorpius, −0.65″ for Pisces, from our image of the same curve) is removed. Ours
is 0.23″ to 0.64″ short of every one of the 13. These are the test's goldens, at 0.7″.

**R5. A fixed table of 13 sign starts, not this library.** A 13-sign mode that uses one does not call
this library: it looks the tropical longitude up in a fixed table of 13 starts (§2). This
measures that table: the same positions (this library's Sun, Moon and
Mercury…Pluto, daily at 12:00 UT 1900–2030) put through the fixed table and through
`mdcZodiacConstellation`, counting where the two give different signs. The difference is entirely
the fixed table. The library's own boundaries agree with the independent VI/49 boundaries within
0.64″ (R4). Probe `r5_apps.cpp`.

| decade | circle in a different sign | days with ≥ 1 of the 10 bodies in a different sign |
|---|---|---|
| 1900s | 5.33 % | 40.3 % |
| 1950s | 2.79 % | 25.1 % |
| 1980s | 1.29 % | 14.8 % |
| 2010s | 0.54 % | 4.0 % |
| 2030 | 1.03 % | 6.3 % |
| 1900–2030 | | 22.2 % |

The fixed table fits no year: at its best, in the 2010s, 0.54 % of the circle is still in a different
sign, its mixed epochs (§2). The brief's 3.1 % (1950) and 1.6 % (1980) are not reproduced. For the fixed
table the circle measure is 2.79 % and 1.29 %. For an exact J2000 table it would be about 2.5 % and
1.0 % (13 starts each moved by the precession since 2000: an estimate, not run).

**Speed and size.** `-O2`: 494 ns (`mdcConstellation`), 599 ns (`mdcZodiacConstellation`), 598 ns
(`mdcZodiacConstellationStarts`), within the 1 µs target; about half of each is the full IAU 2000B
nutation. Data 6.8 KB (the bands 5.7 KB), code 1.1 KB; WASM of all three modules +7 838 B
([performance.md](../docs/performance.md)).

**Gates, 2026-12-16.** `tests/run_tests.sh`: 165 cases, 168 209 assertions, 0 failures (six new).
The same suite under emscripten/node: 165 cases, 0 failures. `check_exports.sh` OK, and
`check_wasm_split.sh` OK (core byte-identical, 40 622 B). NDK: both ABIs link `-shared` and the
Android test binary links.

**Open.**
- **The CDS licence of VI/42 and VI/49 is not confirmed.** CDS's general terms (`cds.unistra.fr/legals/`,
  read 2026-12-16) say each dataset carries its own licence (an open licence, ODbL or CC BY), stated
  on the dataset's page. That page, and VizieR's licence page, returned 404 during a CDS cybersecurity
  incident. `LICENSE` carries the acknowledgement VizieR asks for. Confirm the dataset licence before
  release.
- **Not released**: no version number assigned; the docs say "not yet released".
- ~~Whether a "next constellation change" search is wanted (§5)~~: built, §10.

## 10. The next-change searches (2026-12-16)

**Scope.** The next-change searches cover the Sun and the Moon only.

**What.** `mdcNextSunZodiacConstellation`, `mdcNextMoonZodiacConstellation(from, &when, &signEntered)`:
the instant the longitude (the Sun's apparent, the Moon's true-of-date, as the other searches) equals the
next sign's start at that instant. The library's longitude search (`astro/crossings.h`, already used
by the sidereal searches for their moving ayanamsa) solves longitude − start(t) = 0, with the start's
precession and nutation inside the solve. A body within 1e−12 rad of a start counts as entered,
the library's existing rule.

**Why the search updates the starts.** A 1900–2100 probe combined `mdcZodiacConstellationStarts`
with a longitude crossing. Freezing the starts at the beginning of each search put the Moon's change
up to 1.5 s off. Using the starts on 1 January for the whole year put the Sun's change up to
21.1 min off, enough to move a sign date across midnight.

**Measured.** Residual at the answer over 20 000 searches each, whole domain: Sun RMS 2.2e−12 rad,
worst 1.5e−11 rad (under 0.1 ms); Moon RMS 4.6e−11 rad, worst 1.5e−9 rad (about 0.6 ms). Against a scan
of `mdcZodiacConstellation` in six eras: every change found, in order, nothing extra. Speed `-O2` 4.60 µs
(Sun), 4.87 µs (Moon). The Sun's 2026 entries: Ophiuchus 2026-11-30 05:37 UTC, Sagittarius 2026-12-18
13:04 UTC (the commonly quoted "about 29/30 November to 17/18 December").

**Gates, again.** 168 cases, 246 969 assertions, 0 failures; emscripten 168 cases, 0 failures; exports,
WASM split (core byte-identical; all three modules 2 186 562 B) and the NDK link all pass.
