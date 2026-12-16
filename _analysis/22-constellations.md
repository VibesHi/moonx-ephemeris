# 22 · Constellations: one IAU method for the 13-sign zodiac and for the real constellation

Plan for the owner's review, 2026-12-16. Nothing is built yet, and no boundary data has been
downloaded (§8 lists the files and needs the owner's OK).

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
