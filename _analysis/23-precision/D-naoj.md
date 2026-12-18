# D · Sun–planet events and Moon phases against NAOJ

Across the complete **1900–2100** interval, the library falls within 30 seconds of the
minute printed by the National Astronomical Observatory of Japan (NAOJ) for **9,555 of
9,945 lunar phases (96.08%)** and **3,924 of 5,000 planetary events (78.48%)** from
Mercury through Neptune. Both clocks are on Terrestrial Time (TT). The largest
disagreement is **+634.21 s** for Venus at superior conjunction on 2016-06-06.

[Results by era](#tt-results-by-era) · [By event](#by-event) ·
[By body and event](#by-body-and-event-in-each-era) · [Outliers explained](#outliers-explained) ·
[ΔT and UT](#δt-and-ut) ·
[Pluto](#pluto) · [Stations](#stations) · [Reproduction](#reproduction-and-provenance)

## What this means

- For lunar phases the 17.60 s RMS in 1900…2100 is close to the 17.32 s expected from
  rounding alone if seconds are uniformly distributed within a minute. The table cannot
  establish second-level phase accuracy. Even on the wider grid the largest phase
  difference is 43.23 s.
- A single planetary percentage hides large differences. In 1900…2100, 90.52% of Mercury
  inferior conjunctions fall inside the window, against 43.20% of Venus superior
  conjunctions and 44.21% of Mars conjunctions. Slow changes in relative longitude
  magnify small angular differences.
- Venus in 2016 and Neptune in 1920 were behind the Sun’s disc, yet the largest
  shifts from [changing light deflection](#outliers-explained) were just 0.645 s
  and 0.162 s respectively, leaving gaps of over eight minutes.
  None of the 541 discrepancies over a minute changed by a full second, and the
  ancient comparisons alone cannot tell us which ephemeris is closer.
- The difference between the two ΔT conventions would move our UT times earlier by
  6.36 s on average in 2026 and 101.60 s in 2100. Treat that separately from a change
  in the computed sky position.

## Coverage and definitions

NAOJ’s [Celestial Phenomena Long Term Edition](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_fy_en.cgi?year=2026)
and [Phases of the Moon Long Term Edition](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_py_en.cgi?year=2026)
both offer **−2999…2999**. The requested grid has **296 distinct years**. It combines all
201 years of 1900…2100 with the 100 multiples of 50 from −2000 through 2950, counting
1900, 1950, 2000, 2050 and 2100 once. Outside the continuous interval, every era in
this report is sampled every 50 years. The grid stops near the library’s lower limit
and at the last requested multiple of 50. The results are event-weighted over the
stated years. They do not measure intervening years. The −2000 calls pass the public
domain check, though that year precedes the ΔT polynomial’s nominal start of −1999.

The [NAOJ planetary glossary](https://eco.mtk.nao.ac.jp/koyomi/faq/phenomena.html.en)
defines conjunction when “the geocentric longitude of the planet becomes identical to
that of the Sun”. It gives “90° and 270°, respectively” for eastern and western
quadrature and says the difference “reaches 180°” at opposition.
The [Japanese glossary](https://eco.mtk.nao.ac.jp/koyomi/faq/phenomena.html) specifies
apparent geocentric ecliptic longitude (地心視黄経). The
[Moon glossary](https://eco.mtk.nao.ac.jp/koyomi/faq/moon.html.en#mphase)
uses “longitude of the Moon - longitude of the Sun” and “0°, 90°, 180°, 270°, respectively”.
Every compared row was checked for the Sun as reference and the stated Δλ.

| Body | NAOJ event and short name in the tables | Δλ = body − Sun |
|:---|:---|:---|
| Mercury, Venus | Inferior conjunction (Inf), planet nearer than Sun | 0° |
| Mercury, Venus | Superior conjunction (Sup), planet beyond Sun | 0° |
| Mars, Jupiter, Saturn, Uranus, Neptune | Conjunction (Conj), eastern quadrature (East), opposition (Opp), western quadrature (West) | 0°, 90°, 180°, 270° |
| Moon | New Moon (New), first quarter (First), full Moon (Full), last quarter (Last) | 0°, 90°, 180°, 270° |

The long-term form omits Pluto. NAOJ’s [standard edition](#pluto) supplies 37 additional
events, kept apart from the long-term statistics. Mercury and Venus do not reach
quadrature or opposition. Greatest elongations use a different condition and are
outside this test.

NAOJ defines a station by a zero time derivative of the “right ascension of the planet”.
The library uses the rate of ecliptic longitude. All 4,794 NAOJ station entries are
[listed separately](#stations) and excluded from every residual and ΔT statistic.

### Reading the forms and clocks

Both forms accept URL query parameters. The combined yearly form returns the phase
rows too. After subtracting nine hours from the default Japan times in 2026,
all 50 phase times from the separate Moon page and all 26 relevant planetary
times from the default yearly page agree exactly with the combined Universal
Time (UT) results.

| Parameter | Meaning and setting |
|:---|:---|
| `year` | Signed astronomical year. NAOJ says “Year before 1 A.D. is the year 0.” Year 0 is 1 BC and −2000 is 2001 BC. Both years returned those signed labels. |
| `jg` | 0 Julian, 1 Gregorian, 2 default (used). Julian through 1582-10-04, Gregorian from 1582-10-15. Dates go to integer day numbers on that calendar. The nine TT entries printed as 24:00 count as the next midnight. |
| `lst`, `lsti` | Offset in hours from UT. Default +9 (Japan), no daylight saving. `lst=0` for UT, `lst=99` reads `lsti`. The [JCST](https://eco.mtk.nao.ac.jp/koyomi/faq/time.html.en) notice concerns figures. The result heading identifies the table’s zone. |
| `coord` | 1 ecliptic (used), 0 equatorial. No `body` filter. `cal` and `figure` stay off. |
| `phenom` | Repeat for 0 Conj, 1 East, 2 Opp, 3 West, 4 Inf, 5 Sup, 6 stationary, 10 New, 11 First, 12 Full, 13 Last. |
| `dtm`, `dt` | 0 Predicted (default selector), 1 Observed, 2 S2004, 3 S2016, 4 S2020, 99 custom `dt` in seconds. Use the actual model and seconds in the result header for each year. |

The form offers UT plus an offset. With [zero offset and zero ΔT](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_fy_en.cgi?year=2026&lst=0&coord=1&dtm=99&dt=0&phenom=0&phenom=1&phenom=2&phenom=3&phenom=4&phenom=5&phenom=6&phenom=10&phenom=11&phenom=12&phenom=13)
it prints `LST:UT+0h ΔT = 0.0s (Input)`. Since ΔT = TT − UT, these clock readings
give the TT minutes directly. All 296 TT headers passed this check. The second pass
used [the default selector in UT](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_fy_en.cgi?year=2026&lst=0&coord=1&dtm=0&phenom=0&phenom=1&phenom=2&phenom=3&phenom=4&phenom=5&phenom=6&phenom=10&phenom=11&phenom=12&phenom=13).
Here UT has NAOJ’s meaning. No UTC leap-second conversion enters the comparison.

## How the instants were found

1. Search each whole year independently of NAOJ with two days of padding at both ends.
   Use [the public API](../../src/mdc_planets.h) in engine seconds. For each planet
   bracket sign changes of `remainder(λplanet − λSun − angle, 2π)` daily using
   `mdcPlanetEcliptic` and `mdcSunEcliptic`. Reject wrap jumps. Bisect to a bracket
   under 0.0001 s and check the final angular residual. For Mercury and Venus classify
   the two conjunctions by geocentric distance and check the sign of the relative
   motion. Use [`mdcPhasesInRange`](../../src/mdc.h) unchanged for phases.
2. Keep the unrounded output. Relative to 2000-01-01 noon, `UT_s = t − 64` and
   `TT_s = UT_s + mdc::DeltaTSeconds(UT_s / 86400)`. This reverses the library’s
   [time conversion](../../src/math/deltat.cpp) for reporting. No ΔT is added to
   the API input. The planets use the library’s apparent place and full 2000B
   nutation, the Sun its own truncated nutation. These are the shipped conventions.
3. Require a unique same-body, same-event match within one day, consume it once and
   check the reverse inventory. **22,014 of 22,014** TT events matched with no
   leftovers in the years requested. For all 7,365 planetary pairs, a separate
   Newton solve starting from the NAOJ minute reproduced the grid root within 0.001 s.
4. Residual in seconds = **our TT − printed NAOJ TT**. A positive value means later.
   Treat HH:MM as the centre HH:MM:00 of a nearest-minute bin. The phase means near
   zero support this assumption. Count `|residual| ≤ 30 s` before formatting.
   Mean is signed, RMS includes bias and rounding, and worst is the signed residual
   with greatest magnitude. Dates and times in worst-case columns are NAOJ’s printed
   values. No fitted offset, removal of outliers or subtraction of rounding noise.

## TT results by era

| Years and group | N | Mean (s) | RMS (s) | Worst (s) | NAOJ TT at worst | Within ±30 s |
|:---|---:|---:|---:|---:|:---|---:|
| 1900…2100 · Planets | 5,000 | +2.90 | 30.19 | +634.21 | 2016-06-06 21:40 Venus Sup | 78.48% |
| 1900…2100 · Moon | 9,945 | +0.35 | 17.60 | +40.53 | 2060-04-30 10:12 New | 96.08% |
| All 296 years · Planets | 7,365 | +1.46 | 40.75 | +634.21 | 2016-06-06 21:40 Venus Sup | 70.89% |
| All 296 years · Moon | 14,649 | +0.18 | 17.69 | -43.23 | -1350-02-16 15:50 First | 95.39% |
| −2000…−1050 · Planets | 498 | +10.54 | 83.72 | +382.33 | -1200-04-12 17:00 Mars West | 36.55% |
| −2000…−1050 · Moon | 992 | -1.38 | 18.46 | -43.23 | -1350-02-16 15:50 First | 91.13% |
| −1000…−50 · Planets | 501 | -16.23 | 71.73 | -452.29 | -400-05-02 01:14 Mars Conj | 37.13% |
| −1000…−50 · Moon | 990 | +0.32 | 17.98 | -37.82 | -1000-09-18 11:42 Full | 93.33% |
| 0…950 · Planets | 499 | +6.29 | 40.40 | -217.12 | 550-05-25 08:12 Venus Sup | 57.72% |
| 0…950 · Moon | 990 | -1.38 | 18.01 | -41.10 | 550-02-17 09:03 Full | 94.75% |
| 1000…1850 · Planets | 447 | -4.80 | 31.41 | -242.93 | 1050-03-18 12:21 Mars Conj | 73.15% |
| 1000…1850 · Moon | 891 | +0.63 | 17.43 | +37.44 | 1100-05-25 06:24 Full | 95.40% |
| 1900…1949 · Planets | 1,243 | +2.18 | 30.86 | +488.55 | 1920-08-03 23:24 Neptune Conj | 79.97% |
| 1900…1949 · Moon | 2,474 | +0.83 | 17.39 | +39.10 | 1908-02-02 08:36 New | 96.28% |
| 1950…1999 · Planets | 1,244 | +2.59 | 26.98 | +299.28 | 1998-05-12 19:43 Mars Conj | 79.74% |
| 1950…1999 · Moon | 2,474 | -0.50 | 17.55 | -39.22 | 1962-10-13 12:34 Full | 96.48% |
| 2000…2049 · Planets | 1,245 | +3.74 | 33.24 | +634.21 | 2016-06-06 21:40 Venus Sup | 77.83% |
| 2000…2049 · Moon | 2,474 | +0.61 | 17.92 | +38.26 | 2013-12-03 00:23 New | 95.84% |
| 2050…2100 · Planets | 1,268 | +3.10 | 29.34 | +302.75 | 2070-11-10 18:24 Mars Conj | 76.42% |
| 2050…2100 · Moon | 2,523 | +0.45 | 17.53 | +40.53 | 2060-04-30 10:12 New | 95.72% |
| 2150…2950 · Planets | 420 | -4.44 | 28.86 | +134.79 | 2850-05-18 19:12 Mars Conj | 74.76% |
| 2150…2950 · Moon | 841 | +1.30 | 17.40 | -35.12 | 2950-10-02 23:25 New | 95.48% |

### By event

Conjunction here covers Mars through Neptune. Inf and Sup cover the two inner planets.

| Event | N | Mean (s) | RMS (s) | Worst (s) | NAOJ TT at worst | Within ±30 s |
|:---|---:|---:|---:|---:|:---|---:|
| 1900…2100 · Inferior Conjunction | 759 | +2.59 | 18.96 | +48.76 | 1962-10-06 15:49 Mercury Inf | 90.25% |
| 1900…2100 · Superior Conjunction | 759 | -7.84 | 42.53 | +634.21 | 2016-06-06 21:40 Venus Sup | 70.22% |
| 1900…2100 · Conjunction | 871 | +8.08 | 40.48 | +488.55 | 1920-08-03 23:24 Neptune Conj | 71.76% |
| 1900…2100 · Eastern Quadrature | 870 | +3.80 | 25.17 | +111.05 | 1952-08-16 09:29 Mars East | 76.78% |
| 1900…2100 · Opposition | 870 | +3.69 | 21.24 | +59.04 | 2026-10-04 12:30 Saturn Opp | 84.25% |
| 1900…2100 · Western Quadrature | 871 | +5.67 | 24.88 | +117.80 | 1909-05-13 15:09 Mars West | 78.07% |
| 1900…2100 · New Moon | 2,487 | +0.18 | 17.80 | +40.53 | 2060-04-30 10:12 New | 95.66% |
| 1900…2100 · First Quarter | 2,486 | +0.81 | 17.61 | +36.44 | 1965-11-01 08:26 First | 95.82% |
| 1900…2100 · Full Moon | 2,486 | +0.32 | 17.41 | -39.22 | 1962-10-13 12:34 Full | 96.30% |
| 1900…2100 · Last Quarter | 2,486 | +0.07 | 17.56 | +36.79 | 2055-05-18 11:31 Last | 96.54% |
| All 296 years · Inferior Conjunction | 1,117 | +1.31 | 21.84 | -98.97 | -400-06-11 00:21 Mercury Inf | 85.32% |
| All 296 years · Superior Conjunction | 1,122 | -5.27 | 57.51 | +634.21 | 2016-06-06 21:40 Venus Sup | 61.94% |
| All 296 years · Conjunction | 1,284 | +4.20 | 53.26 | +488.55 | 1920-08-03 23:24 Neptune Conj | 63.79% |
| All 296 years · Eastern Quadrature | 1,277 | +1.39 | 36.23 | +324.37 | -1200-12-11 09:38 Mars East | 68.05% |
| All 296 years · Opposition | 1,282 | +2.50 | 27.96 | +129.89 | -1150-01-01 10:17 Uranus Opp | 75.98% |
| All 296 years · Western Quadrature | 1,283 | +3.77 | 36.03 | +382.33 | -1200-04-12 17:00 Mars West | 71.01% |
| All 296 years · New Moon | 3,662 | +0.03 | 17.86 | +40.53 | 2060-04-30 10:12 New | 94.92% |
| All 296 years · First Quarter | 3,663 | +0.69 | 17.76 | -43.23 | -1350-02-16 15:50 First | 95.06% |
| All 296 years · Full Moon | 3,663 | -0.10 | 17.60 | -41.10 | 550-02-17 09:03 Full | 95.55% |
| All 296 years · Last Quarter | 3,661 | +0.12 | 17.54 | +42.45 | -1750-05-13 04:51 Last | 96.04% |

<details>
<summary>Planetary event types pooled across bodies in each era</summary>

| Event | N | Mean (s) | RMS (s) | Worst (s) | NAOJ TT at worst | Within ±30 s |
|:---|---:|---:|---:|---:|:---|---:|
| −2000…−1050 · Inferior Conjunction | 76 | +10.10 | 32.84 | +87.71 | -1200-08-14 10:50 Venus Inf | 64.47% |
| −2000…−1050 · Superior Conjunction | 74 | -22.51 | 122.61 | +377.64 | -2000-06-23 00:41 Venus Sup | 21.62% |
| −2000…−1050 · Conjunction | 88 | +12.08 | 103.93 | -346.16 | -1850-06-01 03:07 Mars Conj | 30.68% |
| −2000…−1050 · Eastern Quadrature | 88 | +20.03 | 77.09 | +324.37 | -1200-12-11 09:38 Mars East | 35.23% |
| −2000…−1050 · Opposition | 87 | +14.91 | 55.57 | +129.89 | -1150-01-01 10:17 Uranus Opp | 32.18% |
| −2000…−1050 · Western Quadrature | 85 | +23.84 | 80.76 | +382.33 | -1200-04-12 17:00 Mars West | 36.47% |
| −1000…−50 · Inferior Conjunction | 77 | -14.37 | 32.35 | -98.97 | -400-06-11 00:21 Mercury Inf | 66.23% |
| −1000…−50 · Superior Conjunction | 76 | +32.25 | 102.35 | +402.31 | -150-03-06 12:41 Venus Sup | 21.05% |
| −1000…−50 · Conjunction | 88 | -30.17 | 98.66 | -452.29 | -400-05-02 01:14 Mars Conj | 27.27% |
| −1000…−50 · Eastern Quadrature | 86 | -33.63 | 61.62 | +164.74 | -950-09-21 23:26 Mars East | 36.05% |
| −1000…−50 · Opposition | 87 | -18.86 | 45.82 | -125.34 | -400-04-28 23:23 Saturn Opp | 41.38% |
| −1000…−50 · Western Quadrature | 87 | -26.27 | 62.07 | -160.75 | -600-04-29 10:47 Mars West | 32.18% |
| 0…950 · Inferior Conjunction | 76 | +5.81 | 24.56 | +50.44 | 450-06-21 07:36 Venus Inf | 72.37% |
| 0…950 · Superior Conjunction | 78 | -20.55 | 55.77 | -217.12 | 550-05-25 08:12 Venus Sup | 55.13% |
| 0…950 · Conjunction | 85 | +18.36 | 43.30 | +121.79 | 450-03-04 01:50 Mars Conj | 51.76% |
| 0…950 · Eastern Quadrature | 86 | +11.94 | 42.46 | -138.69 | 50-02-08 16:47 Mars East | 45.35% |
| 0…950 · Opposition | 87 | +9.10 | 29.52 | +68.81 | 350-11-21 23:31 Uranus Opp | 65.52% |
| 0…950 · Western Quadrature | 87 | +10.58 | 39.51 | +107.20 | 450-11-27 13:02 Mars West | 57.47% |
| 1000…1850 · Inferior Conjunction | 68 | -4.42 | 19.25 | -40.76 | 1850-06-10 06:36 Mercury Inf | 88.24% |
| 1000…1850 · Superior Conjunction | 69 | +6.10 | 38.64 | +164.04 | 1450-06-16 02:16 Venus Sup | 62.32% |
| 1000…1850 · Conjunction | 78 | -13.96 | 43.99 | -242.93 | 1050-03-18 12:21 Mars Conj | 60.26% |
| 1000…1850 · Eastern Quadrature | 77 | -8.12 | 27.14 | -66.07 | 1050-06-29 05:13 Uranus East | 71.43% |
| 1000…1850 · Opposition | 77 | -1.27 | 25.00 | +93.39 | 1150-12-31 14:03 Saturn Opp | 77.92% |
| 1000…1850 · Western Quadrature | 78 | -5.83 | 27.00 | -83.70 | 1050-04-26 15:49 Saturn West | 79.49% |
| 1900…1949 · Inferior Conjunction | 188 | +3.76 | 19.98 | +47.29 | 1930-05-20 05:09 Mercury Inf | 87.77% |
| 1900…1949 · Superior Conjunction | 189 | -4.33 | 31.52 | -142.72 | 1909-04-28 17:50 Venus Sup | 72.49% |
| 1900…1949 · Conjunction | 216 | +7.41 | 53.04 | +488.55 | 1920-08-03 23:24 Neptune Conj | 69.91% |
| 1900…1949 · Eastern Quadrature | 216 | +0.96 | 22.72 | -80.23 | 1939-11-29 08:12 Mars East | 80.09% |
| 1900…1949 · Opposition | 216 | +3.10 | 21.09 | -58.62 | 1933-10-19 06:18 Uranus Opp | 83.33% |
| 1900…1949 · Western Quadrature | 218 | +1.60 | 21.99 | +117.80 | 1909-05-13 15:09 Mars West | 86.24% |
| 1950…1999 · Inferior Conjunction | 190 | +2.88 | 18.96 | +48.76 | 1962-10-06 15:49 Mercury Inf | 91.58% |
| 1950…1999 · Superior Conjunction | 188 | -7.99 | 33.12 | -131.94 | 1986-01-19 16:06 Venus Sup | 73.40% |
| 1950…1999 · Conjunction | 215 | +9.07 | 35.13 | +299.28 | 1998-05-12 19:43 Mars Conj | 72.09% |
| 1950…1999 · Eastern Quadrature | 217 | +4.95 | 26.66 | +111.05 | 1952-08-16 09:29 Mars East | 75.12% |
| 1950…1999 · Opposition | 218 | +1.25 | 20.17 | -47.64 | 1995-06-01 11:23 Jupiter Opp | 86.24% |
| 1950…1999 · Western Quadrature | 216 | +4.07 | 23.82 | +84.48 | 1956-04-29 15:57 Mars West | 80.56% |
| 2000…2049 · Inferior Conjunction | 189 | +2.69 | 17.89 | +46.30 | 2002-05-27 07:10 Mercury Inf | 91.01% |
| 2000…2049 · Superior Conjunction | 190 | -10.18 | 60.43 | +634.21 | 2016-06-06 21:40 Venus Sup | 67.37% |
| 2000…2049 · Conjunction | 218 | +8.30 | 33.10 | +201.91 | 2003-01-30 23:33 Neptune Conj | 73.39% |
| 2000…2049 · Eastern Quadrature | 216 | +6.85 | 25.86 | -69.44 | 2018-12-03 00:35 Mars East | 73.15% |
| 2000…2049 · Opposition | 215 | +3.86 | 20.76 | +59.04 | 2026-10-04 12:30 Saturn Opp | 86.51% |
| 2000…2049 · Western Quadrature | 217 | +9.04 | 25.90 | +104.54 | 2033-03-04 14:29 Mars West | 76.04% |
| 2050…2100 · Inferior Conjunction | 192 | +1.07 | 18.96 | +46.42 | 2073-06-23 14:59 Mercury Inf | 90.62% |
| 2050…2100 · Superior Conjunction | 192 | -8.81 | 38.55 | -152.18 | 2078-10-06 03:45 Venus Sup | 67.71% |
| 2050…2100 · Conjunction | 222 | +7.55 | 37.70 | +302.75 | 2070-11-10 18:24 Mars Conj | 71.62% |
| 2050…2100 · Eastern Quadrature | 221 | +2.46 | 25.25 | -76.34 | 2059-06-03 00:06 Mars East | 78.73% |
| 2050…2100 · Opposition | 221 | +6.52 | 22.83 | +50.97 | 2076-01-13 07:24 Neptune Opp | 81.00% |
| 2050…2100 · Western Quadrature | 220 | +7.95 | 27.43 | +94.95 | 2082-04-21 14:54 Mars West | 69.55% |
| 2150…2950 · Inferior Conjunction | 61 | -5.12 | 20.72 | -46.65 | 2700-05-15 20:51 Mercury Inf | 86.89% |
| 2150…2950 · Superior Conjunction | 66 | +6.55 | 35.62 | +95.52 | 2750-04-02 04:50 Venus Sup | 66.67% |
| 2150…2950 · Conjunction | 74 | -7.09 | 36.36 | +134.79 | 2850-05-18 19:12 Mars Conj | 70.27% |
| 2150…2950 · Eastern Quadrature | 70 | -11.40 | 30.17 | -62.35 | 2550-10-24 05:49 Saturn East | 64.29% |
| 2150…2950 · Opposition | 74 | -4.84 | 21.54 | -48.35 | 2950-02-28 01:51 Saturn Opp | 81.08% |
| 2150…2950 · Western Quadrature | 75 | -4.05 | 24.23 | -67.75 | 2750-04-27 15:12 Uranus West | 80.00% |

</details>

### Large conjunction differences

The rates below are central differences of the two public longitudes at the printed
TT, evaluated 60 seconds either side. Δλ here is the library’s wrapped longitude
difference at that minute. A small relative rate can give a large time difference
even for a few arcseconds. The two examples also have small ecliptic latitudes.
The agreement of the two root searches checks the arithmetic only.

| NAOJ TT | Body | Library Δλ | Rate (°/day) | Latitude | Library TT | Difference |
|:---|:---|---:|---:|---:|:---|---:|
| 2016-06-06 21:40 | Venus Sup | −7.24″ | +0.27391 | −0.00595° | 21:50:34.21 | +634.21 s |
| 1920-08-03 23:24 | Neptune Conj | +18.80″ | −0.92336 | +0.01106° | 23:32:08.55 | +488.55 s |

### By body and event in each era

<details>
<summary>1900…2100 · 14,945 events</summary>

| Body and event | N | Mean (s) | RMS (s) | Worst (s) | NAOJ TT at worst | Within ±30 s |
|:---|---:|---:|---:|---:|:---|---:|
| Mercury · Inf | 633 | +2.66 | 19.00 | +48.76 | 1962-10-06 15:49 | 90.52% |
| Mercury · Sup | 634 | -6.38 | 26.31 | -125.64 | 2035-11-12 01:59 | 75.55% |
| Venus · Inf | 126 | +2.25 | 18.76 | +44.53 | 2081-03-06 07:13 | 88.89% |
| Venus · Sup | 125 | -15.22 | 86.46 | +634.21 | 2016-06-06 21:40 | 43.20% |
| Mars · Conj | 95 | +28.65 | 78.99 | +379.46 | 1919-05-09 18:08 | 44.21% |
| Mars · East | 94 | +0.26 | 35.45 | +111.05 | 1952-08-16 09:29 | 58.51% |
| Mars · Opp | 94 | +2.66 | 20.16 | +43.03 | 1956-09-10 21:58 | 87.23% |
| Mars · West | 94 | +18.66 | 37.52 | +117.80 | 1909-05-13 15:09 | 62.77% |
| Jupiter · Conj | 184 | +7.08 | 28.63 | +86.98 | 2044-01-05 19:39 | 69.57% |
| Jupiter · East | 184 | +2.58 | 22.72 | -59.81 | 1901-09-28 07:44 | 79.89% |
| Jupiter · Opp | 184 | +2.69 | 20.12 | +52.86 | 2046-10-07 01:30 | 87.50% |
| Jupiter · West | 184 | +6.01 | 23.54 | +66.31 | 2073-11-04 09:56 | 78.80% |
| Saturn · Conj | 194 | +4.67 | 27.48 | -153.19 | 2079-01-15 00:21 | 75.77% |
| Saturn · East | 194 | +6.27 | 24.32 | +63.78 | 2003-03-13 11:39 | 79.90% |
| Saturn · Opp | 194 | +5.70 | 21.38 | +59.04 | 2026-10-04 12:30 | 84.02% |
| Saturn · West | 194 | +4.75 | 22.84 | +58.58 | 2037-12-07 16:53 | 82.47% |
| Uranus · Conj | 198 | +4.65 | 27.89 | +97.13 | 2028-05-30 22:47 | 74.24% |
| Uranus · East | 198 | +5.03 | 24.44 | +68.26 | 2035-03-27 09:45 | 77.78% |
| Uranus · Opp | 199 | +3.33 | 22.31 | -58.62 | 1933-10-19 06:18 | 80.90% |
| Uranus · West | 199 | +3.75 | 22.43 | +61.06 | 2038-10-22 00:41 | 78.39% |
| Neptune · Conj | 200 | +5.93 | 43.78 | +488.55 | 1920-08-03 23:24 | 80.50% |
| Neptune · East | 200 | +2.96 | 22.90 | +61.82 | 2028-12-27 08:37 | 78.50% |
| Neptune · Opp | 199 | +3.51 | 21.52 | +50.97 | 2076-01-13 07:24 | 83.42% |
| Neptune · West | 200 | +2.06 | 22.74 | +55.45 | 2070-10-06 02:09 | 80.00% |
| Moon · New | 2,487 | +0.18 | 17.80 | +40.53 | 2060-04-30 10:12 | 95.66% |
| Moon · First | 2,486 | +0.81 | 17.61 | +36.44 | 1965-11-01 08:26 | 95.82% |
| Moon · Full | 2,486 | +0.32 | 17.41 | -39.22 | 1962-10-13 12:34 | 96.30% |
| Moon · Last | 2,486 | +0.07 | 17.56 | +36.79 | 2055-05-18 11:31 | 96.54% |

</details>

<details>
<summary>All 296 years · 22,014 events</summary>

| Body and event | N | Mean (s) | RMS (s) | Worst (s) | NAOJ TT at worst | Within ±30 s |
|:---|---:|---:|---:|---:|:---|---:|
| Mercury · Inf | 933 | +1.29 | 21.57 | -98.97 | -400-06-11 00:21 | 85.85% |
| Mercury · Sup | 935 | -4.54 | 35.85 | -206.38 | -1200-10-11 14:58 | 66.95% |
| Venus · Inf | 184 | +1.37 | 23.14 | +87.71 | -1200-08-14 10:50 | 82.61% |
| Venus · Sup | 187 | -8.93 | 115.85 | +634.21 | 2016-06-06 21:40 | 36.90% |
| Mars · Conj | 140 | +14.10 | 118.46 | -452.29 | -400-05-02 01:14 | 32.86% |
| Mars · East | 138 | -1.08 | 56.41 | +324.37 | -1200-12-11 09:38 | 50.72% |
| Mars · Opp | 139 | +2.44 | 23.44 | +117.09 | -1200-08-21 17:01 | 82.01% |
| Mars · West | 139 | +13.99 | 58.14 | +382.33 | -1200-04-12 17:00 | 54.68% |
| Jupiter · Conj | 270 | +5.42 | 39.35 | +155.41 | -1200-07-08 08:35 | 59.26% |
| Jupiter · East | 270 | -0.01 | 32.84 | -128.96 | -1850-05-27 23:00 | 71.48% |
| Jupiter · Opp | 270 | +2.52 | 26.92 | +83.09 | -1250-10-29 16:30 | 78.52% |
| Jupiter · West | 270 | +4.56 | 35.50 | +154.95 | -1250-08-04 13:49 | 70.00% |
| Saturn · Conj | 287 | +1.86 | 34.61 | +165.60 | -1250-12-15 16:27 | 68.99% |
| Saturn · East | 284 | +3.42 | 34.00 | +125.35 | -1350-04-23 08:06 | 69.01% |
| Saturn · Opp | 286 | +3.66 | 29.09 | -125.34 | -400-04-28 23:23 | 74.83% |
| Saturn · West | 287 | +2.27 | 32.60 | +157.79 | -1200-12-13 19:46 | 75.96% |
| Uranus · Conj | 292 | +1.26 | 34.48 | +122.76 | -1450-12-16 20:25 | 69.86% |
| Uranus · East | 291 | +1.83 | 32.42 | +123.00 | -1200-09-08 09:45 | 70.10% |
| Uranus · Opp | 293 | +2.20 | 28.40 | +129.89 | -1150-01-01 10:17 | 74.40% |
| Uranus · West | 292 | +2.21 | 31.08 | -136.81 | -1850-06-05 05:49 | 72.26% |
| Neptune · Conj | 295 | +3.56 | 43.92 | +488.55 | 1920-08-03 23:24 | 71.53% |
| Neptune · East | 294 | +1.46 | 32.56 | -149.52 | -400-03-01 11:07 | 70.07% |
| Neptune · Opp | 294 | +1.69 | 29.27 | -109.82 | -1850-02-04 23:54 | 73.47% |
| Neptune · West | 295 | +1.25 | 30.14 | +148.09 | -1200-10-26 14:21 | 73.56% |
| Moon · New | 3,662 | +0.03 | 17.86 | +40.53 | 2060-04-30 10:12 | 94.92% |
| Moon · First | 3,663 | +0.69 | 17.76 | -43.23 | -1350-02-16 15:50 | 95.06% |
| Moon · Full | 3,663 | -0.10 | 17.60 | -41.10 | 550-02-17 09:03 | 95.55% |
| Moon · Last | 3,661 | +0.12 | 17.54 | +42.45 | -1750-05-13 04:51 | 96.04% |

</details>

<details>
<summary>−2000…−1050 · 1,490 events</summary>

| Body and event | N | Mean (s) | RMS (s) | Worst (s) | NAOJ TT at worst | Within ±30 s |
|:---|---:|---:|---:|---:|:---|---:|
| Mercury · Inf | 64 | +7.63 | 29.37 | +69.60 | -1200-04-23 14:41 | 68.75% |
| Mercury · Sup | 61 | -17.88 | 77.41 | -206.38 | -1200-10-11 14:58 | 24.59% |
| Venus · Inf | 12 | +23.29 | 47.20 | +87.71 | -1200-08-14 10:50 | 41.67% |
| Venus · Sup | 13 | -44.22 | 239.71 | +377.64 | -2000-06-23 00:41 | 7.69% |
| Mars · Conj | 10 | +5.45 | 240.53 | -346.16 | -1850-06-01 03:07 | 0.00% |
| Mars · East | 11 | +42.95 | 133.81 | +324.37 | -1200-12-11 09:38 | 9.09% |
| Mars · Opp | 10 | +31.70 | 47.06 | +117.09 | -1200-08-21 17:01 | 50.00% |
| Mars · West | 9 | +67.06 | 144.35 | +382.33 | -1200-04-12 17:00 | 22.22% |
| Jupiter · Conj | 18 | +24.73 | 79.12 | +155.41 | -1200-07-08 08:35 | 33.33% |
| Jupiter · East | 18 | +20.51 | 67.29 | -128.96 | -1850-05-27 23:00 | 33.33% |
| Jupiter · Opp | 18 | +22.23 | 54.93 | +83.09 | -1250-10-29 16:30 | 11.11% |
| Jupiter · West | 17 | +16.02 | 78.60 | +154.95 | -1250-08-04 13:49 | 29.41% |
| Saturn · Conj | 20 | +13.92 | 67.83 | +165.60 | -1250-12-15 16:27 | 30.00% |
| Saturn · East | 19 | +11.47 | 66.21 | +125.35 | -1350-04-23 08:06 | 36.84% |
| Saturn · Opp | 19 | +19.97 | 58.44 | -113.58 | -1750-06-17 17:53 | 36.84% |
| Saturn · West | 20 | +17.99 | 73.17 | +157.79 | -1200-12-13 19:46 | 35.00% |
| Uranus · Conj | 20 | +2.91 | 64.57 | +122.76 | -1450-12-16 20:25 | 40.00% |
| Uranus · East | 20 | +19.39 | 61.38 | +123.00 | -1200-09-08 09:45 | 45.00% |
| Uranus · Opp | 20 | +8.45 | 57.04 | +129.89 | -1150-01-01 10:17 | 40.00% |
| Uranus · West | 19 | +21.19 | 65.71 | -136.81 | -1850-06-05 05:49 | 47.37% |
| Neptune · Conj | 20 | +11.33 | 64.76 | +123.79 | -1200-07-25 18:54 | 35.00% |
| Neptune · East | 20 | +15.77 | 65.54 | -141.83 | -2000-06-08 23:45 | 40.00% |
| Neptune · Opp | 20 | +1.58 | 55.77 | -109.82 | -1850-02-04 23:54 | 30.00% |
| Neptune · West | 20 | +19.40 | 60.27 | +148.09 | -1200-10-26 14:21 | 40.00% |
| Moon · New | 248 | -0.07 | 19.23 | +39.78 | -1950-10-06 23:08 | 90.73% |
| Moon · First | 249 | -1.62 | 19.09 | -43.23 | -1350-02-16 15:50 | 88.35% |
| Moon · Full | 247 | -2.50 | 17.89 | -37.70 | -1350-05-23 04:01 | 92.71% |
| Moon · Last | 248 | -1.32 | 17.57 | +42.45 | -1750-05-13 04:51 | 92.74% |

</details>

<details>
<summary>−1000…−50 · 1,491 events</summary>

| Body and event | N | Mean (s) | RMS (s) | Worst (s) | NAOJ TT at worst | Within ±30 s |
|:---|---:|---:|---:|---:|:---|---:|
| Mercury · Inf | 64 | -12.93 | 32.46 | -98.97 | -400-06-11 00:21 | 68.75% |
| Mercury · Sup | 64 | +22.44 | 56.30 | +124.40 | -150-11-29 18:05 | 21.88% |
| Venus · Inf | 13 | -21.46 | 31.81 | -67.14 | -150-12-20 11:55 | 53.85% |
| Venus · Sup | 12 | +84.54 | 222.35 | +402.31 | -150-03-06 12:41 | 16.67% |
| Mars · Conj | 11 | -72.07 | 235.98 | -452.29 | -400-05-02 01:14 | 0.00% |
| Mars · East | 9 | -33.28 | 88.26 | +164.74 | -950-09-21 23:26 | 33.33% |
| Mars · Opp | 9 | -22.13 | 31.75 | -59.79 | -100-03-23 23:25 | 55.56% |
| Mars · West | 10 | -52.56 | 100.72 | -160.75 | -600-04-29 10:47 | 20.00% |
| Jupiter · Conj | 18 | -22.51 | 64.71 | -109.71 | -350-02-18 21:45 | 11.11% |
| Jupiter · East | 18 | -38.97 | 60.18 | -127.20 | -150-10-10 19:05 | 38.89% |
| Jupiter · Opp | 18 | -17.38 | 46.42 | -81.09 | -200-04-16 10:31 | 44.44% |
| Jupiter · West | 19 | -19.69 | 65.32 | -133.90 | -400-03-11 16:10 | 31.58% |
| Saturn · Conj | 19 | -23.29 | 54.32 | -103.65 | -650-04-30 03:08 | 47.37% |
| Saturn · East | 20 | -27.55 | 59.72 | -105.84 | -550-06-26 20:41 | 20.00% |
| Saturn · Opp | 20 | -22.22 | 47.56 | -125.34 | -400-04-28 23:23 | 40.00% |
| Saturn · West | 18 | -32.10 | 55.14 | -140.57 | -400-01-30 20:40 | 38.89% |
| Uranus · Conj | 20 | -28.84 | 51.75 | -114.96 | -150-06-05 08:53 | 50.00% |
| Uranus · East | 19 | -38.39 | 54.45 | -103.81 | -150-02-27 14:51 | 42.11% |
| Uranus · Opp | 20 | -14.12 | 40.93 | -74.07 | -50-02-14 08:15 | 50.00% |
| Uranus · West | 20 | -23.49 | 50.35 | -97.20 | -150-09-10 20:09 | 30.00% |
| Neptune · Conj | 20 | -21.90 | 54.36 | -100.18 | -400-06-05 14:14 | 15.00% |
| Neptune · East | 20 | -30.53 | 56.40 | -149.52 | -400-03-01 11:07 | 45.00% |
| Neptune · Opp | 20 | -20.09 | 52.95 | +91.96 | -1000-04-08 08:08 | 25.00% |
| Neptune · West | 20 | -16.91 | 48.61 | -111.03 | -150-03-12 06:02 | 35.00% |
| Moon · New | 249 | -0.33 | 17.94 | +35.94 | -650-02-09 12:13 | 93.17% |
| Moon · First | 248 | +1.87 | 18.33 | +37.23 | -650-07-15 03:54 | 92.74% |
| Moon · Full | 247 | -0.21 | 17.90 | -37.82 | -1000-09-18 11:42 | 93.52% |
| Moon · Last | 246 | -0.05 | 17.75 | +35.36 | -350-09-09 21:12 | 93.90% |

</details>

<details>
<summary>0…950 · 1,489 events</summary>

| Body and event | N | Mean (s) | RMS (s) | Worst (s) | NAOJ TT at worst | Within ±30 s |
|:---|---:|---:|---:|---:|:---|---:|
| Mercury · Inf | 64 | +4.98 | 24.73 | +48.21 | 450-01-09 16:04 | 71.88% |
| Mercury · Sup | 64 | -16.90 | 43.31 | -121.20 | 600-11-24 07:57 | 59.38% |
| Venus · Inf | 12 | +10.22 | 23.60 | +50.44 | 450-06-21 07:36 | 75.00% |
| Venus · Sup | 14 | -37.24 | 93.56 | -217.12 | 550-05-25 08:12 | 35.71% |
| Mars · Conj | 8 | +43.93 | 83.59 | +121.79 | 450-03-04 01:50 | 0.00% |
| Mars · East | 8 | -8.01 | 70.38 | -138.69 | 50-02-08 16:47 | 12.50% |
| Mars · Opp | 9 | -1.51 | 21.52 | +37.57 | 750-02-17 07:38 | 66.67% |
| Mars · West | 9 | +15.07 | 57.81 | +107.20 | 450-11-27 13:02 | 33.33% |
| Jupiter · Conj | 19 | +24.73 | 48.12 | +98.96 | 450-08-26 14:39 | 36.84% |
| Jupiter · East | 19 | +9.79 | 38.62 | +73.94 | 450-05-04 10:21 | 47.37% |
| Jupiter · Opp | 19 | +6.94 | 25.68 | -57.88 | 50-05-18 08:11 | 78.95% |
| Jupiter · West | 18 | +9.72 | 40.88 | -76.66 | 50-02-18 07:31 | 44.44% |
| Saturn · Conj | 19 | +13.55 | 34.01 | +64.46 | 450-09-24 10:21 | 57.89% |
| Saturn · East | 19 | +19.25 | 41.70 | +75.92 | 350-01-02 14:35 | 42.11% |
| Saturn · Opp | 19 | +5.05 | 25.92 | +54.09 | 550-08-02 00:56 | 73.68% |
| Saturn · West | 20 | +7.83 | 33.86 | -72.22 | 50-05-08 23:59 | 65.00% |
| Uranus · Conj | 19 | +12.01 | 31.47 | +63.64 | 700-07-26 15:14 | 57.89% |
| Uranus · East | 20 | +14.06 | 34.84 | +69.73 | 450-04-28 05:00 | 60.00% |
| Uranus · Opp | 20 | +8.77 | 33.09 | +68.81 | 350-11-21 23:31 | 60.00% |
| Uranus · West | 20 | +13.20 | 35.95 | +79.40 | 450-11-07 21:55 | 65.00% |
| Neptune · Conj | 20 | +12.66 | 30.56 | +61.16 | 850-01-10 18:24 | 75.00% |
| Neptune · East | 20 | +12.91 | 38.58 | +64.98 | 450-05-06 07:53 | 45.00% |
| Neptune · Opp | 20 | +20.09 | 34.97 | +65.19 | 700-08-16 19:57 | 50.00% |
| Neptune · West | 20 | +9.46 | 36.65 | +89.95 | 450-11-11 20:19 | 65.00% |
| Moon · New | 246 | -1.90 | 18.32 | -37.90 | 0-04-22 23:32 | 94.31% |
| Moon · First | 248 | -2.18 | 18.13 | -34.61 | 300-11-06 16:38 | 95.16% |
| Moon · Full | 249 | -2.36 | 18.18 | -41.10 | 550-02-17 09:03 | 93.57% |
| Moon · Last | 247 | +0.95 | 17.40 | -35.81 | 200-06-21 08:33 | 95.95% |

</details>

<details>
<summary>1000…1850 · 1,338 events</summary>

| Body and event | N | Mean (s) | RMS (s) | Worst (s) | NAOJ TT at worst | Within ±30 s |
|:---|---:|---:|---:|---:|:---|---:|
| Mercury · Inf | 57 | -3.30 | 19.36 | -40.76 | 1850-06-10 06:36 | 87.72% |
| Mercury · Sup | 58 | +5.25 | 25.86 | -64.73 | 1750-12-25 22:14 | 65.52% |
| Venus · Inf | 11 | -10.21 | 18.68 | -36.22 | 1000-06-03 01:43 | 90.91% |
| Venus · Sup | 11 | +10.57 | 76.42 | +164.04 | 1450-06-16 02:16 | 45.45% |
| Mars · Conj | 8 | -44.92 | 101.69 | -242.93 | 1050-03-18 12:21 | 25.00% |
| Mars · East | 9 | -12.92 | 23.85 | -42.51 | 1000-04-12 10:27 | 66.67% |
| Mars · Opp | 9 | +0.92 | 16.58 | +32.41 | 1000-01-08 18:40 | 88.89% |
| Mars · West | 9 | -2.48 | 35.01 | -50.82 | 1450-03-11 11:49 | 44.44% |
| Jupiter · Conj | 16 | -17.17 | 35.96 | -72.98 | 1650-11-12 08:33 | 50.00% |
| Jupiter · East | 16 | -4.93 | 24.75 | -45.80 | 1100-02-19 22:24 | 75.00% |
| Jupiter · Opp | 16 | +4.31 | 22.52 | -50.28 | 1450-06-05 21:30 | 81.25% |
| Jupiter · West | 16 | +5.76 | 29.51 | +66.54 | 1150-12-22 01:49 | 75.00% |
| Saturn · Conj | 18 | -9.93 | 29.11 | -67.06 | 1050-01-16 11:31 | 66.67% |
| Saturn · East | 16 | -12.45 | 25.64 | -48.27 | 1550-10-17 19:27 | 81.25% |
| Saturn · Opp | 17 | +1.29 | 32.22 | +93.39 | 1150-12-31 14:03 | 64.71% |
| Saturn · West | 18 | -9.90 | 26.01 | -83.70 | 1050-04-26 15:49 | 94.44% |
| Uranus · Conj | 18 | -8.26 | 30.43 | +82.58 | 1150-12-14 00:20 | 77.78% |
| Uranus · East | 18 | -16.34 | 30.48 | -66.07 | 1050-06-29 05:13 | 66.67% |
| Uranus · Opp | 17 | -5.58 | 23.87 | -50.95 | 1050-03-29 11:56 | 76.47% |
| Uranus · West | 17 | -8.94 | 21.31 | -47.01 | 1350-07-26 04:46 | 88.24% |
| Neptune · Conj | 18 | -7.07 | 29.44 | -52.47 | 1250-06-22 20:59 | 61.11% |
| Neptune · East | 18 | +3.51 | 28.46 | -58.49 | 1300-07-10 07:19 | 66.67% |
| Neptune · Opp | 18 | -5.66 | 23.80 | -41.27 | 1450-03-08 15:56 | 83.33% |
| Neptune · West | 18 | -10.79 | 25.79 | -57.63 | 1050-07-06 01:38 | 77.78% |
| Moon · New | 222 | +0.69 | 16.97 | +35.60 | 1650-12-23 02:34 | 94.59% |
| Moon · First | 222 | +1.95 | 17.50 | +34.35 | 1600-08-16 23:23 | 95.05% |
| Moon · Full | 223 | -0.25 | 17.71 | +37.44 | 1100-05-25 06:24 | 94.62% |
| Moon · Last | 224 | +0.15 | 17.51 | +32.26 | 1050-03-18 23:48 | 97.32% |

</details>

<details>
<summary>1900…1949 · 3,717 events</summary>

| Body and event | N | Mean (s) | RMS (s) | Worst (s) | NAOJ TT at worst | Within ±30 s |
|:---|---:|---:|---:|---:|:---|---:|
| Mercury · Inf | 157 | +3.24 | 19.48 | +47.29 | 1930-05-20 05:09 | 89.81% |
| Mercury · Sup | 158 | -2.84 | 24.82 | -74.43 | 1941-12-22 00:36 | 77.22% |
| Venus · Inf | 31 | +6.37 | 22.33 | +37.46 | 1908-07-06 03:30 | 77.42% |
| Venus · Sup | 31 | -11.94 | 54.02 | -142.72 | 1909-04-28 17:50 | 48.39% |
| Mars · Conj | 24 | +30.61 | 99.05 | +379.46 | 1919-05-09 18:08 | 33.33% |
| Mars · East | 23 | -0.85 | 29.80 | -80.23 | 1939-11-29 08:12 | 56.52% |
| Mars · Opp | 23 | +4.21 | 18.69 | +35.57 | 1914-01-05 18:35 | 86.96% |
| Mars · West | 24 | +13.08 | 34.89 | +117.80 | 1909-05-13 15:09 | 79.17% |
| Jupiter · Conj | 45 | +6.40 | 27.64 | +67.60 | 1930-06-20 15:34 | 73.33% |
| Jupiter · East | 46 | +3.35 | 18.95 | -59.81 | 1901-09-28 07:44 | 89.13% |
| Jupiter · Opp | 46 | +0.27 | 21.83 | -47.34 | 1922-04-04 13:45 | 82.61% |
| Jupiter · West | 46 | -2.55 | 17.59 | -45.20 | 1936-03-14 00:22 | 91.30% |
| Saturn · Conj | 48 | +1.77 | 26.58 | +67.35 | 1909-04-03 11:10 | 77.08% |
| Saturn · East | 48 | +2.57 | 23.81 | +50.53 | 1904-11-07 11:54 | 77.08% |
| Saturn · Opp | 48 | +4.14 | 20.84 | +52.86 | 1938-10-08 13:16 | 83.33% |
| Saturn · West | 49 | +1.21 | 20.07 | +50.30 | 1914-09-25 22:05 | 91.84% |
| Uranus · Conj | 49 | -1.82 | 27.80 | -72.85 | 1942-05-22 03:19 | 71.43% |
| Uranus · East | 49 | +1.54 | 23.76 | -48.92 | 1940-02-07 23:12 | 77.55% |
| Uranus · Opp | 50 | +5.31 | 22.68 | -58.62 | 1933-10-19 06:18 | 80.00% |
| Uranus · West | 50 | +0.55 | 20.18 | +46.55 | 1915-05-07 05:35 | 84.00% |
| Neptune · Conj | 50 | +11.61 | 72.93 | +488.55 | 1920-08-03 23:24 | 76.00% |
| Neptune · East | 50 | -2.50 | 19.86 | -46.01 | 1904-03-24 05:32 | 88.00% |
| Neptune · Opp | 49 | +1.96 | 19.99 | -48.62 | 1946-03-28 13:19 | 85.71% |
| Neptune · West | 49 | +1.33 | 21.13 | +51.76 | 1914-10-24 16:38 | 81.63% |
| Moon · New | 619 | +0.66 | 17.15 | +39.10 | 1908-02-02 08:36 | 96.61% |
| Moon · First | 619 | +1.44 | 17.71 | +36.41 | 1929-10-10 18:05 | 95.48% |
| Moon · Full | 618 | +0.88 | 17.32 | +35.44 | 1914-12-02 18:20 | 96.93% |
| Moon · Last | 618 | +0.34 | 17.36 | +33.33 | 1926-11-27 07:15 | 96.12% |

</details>

<details>
<summary>1950…1999 · 3,718 events</summary>

| Body and event | N | Mean (s) | RMS (s) | Worst (s) | NAOJ TT at worst | Within ±30 s |
|:---|---:|---:|---:|---:|:---|---:|
| Mercury · Inf | 158 | +3.27 | 19.47 | +48.76 | 1962-10-06 15:49 | 90.51% |
| Mercury · Sup | 157 | -5.25 | 24.76 | -70.01 | 1987-12-23 07:53 | 78.98% |
| Venus · Inf | 32 | +1.00 | 16.22 | +34.43 | 1993-04-01 13:12 | 96.88% |
| Venus · Sup | 31 | -21.87 | 59.56 | -131.94 | 1986-01-19 16:06 | 45.16% |
| Mars · Conj | 23 | +30.91 | 75.36 | +299.28 | 1998-05-12 19:43 | 52.17% |
| Mars · East | 24 | +15.44 | 45.46 | +111.05 | 1952-08-16 09:29 | 50.00% |
| Mars · Opp | 24 | -1.08 | 22.68 | +43.03 | 1956-09-10 21:58 | 83.33% |
| Mars · West | 23 | +8.32 | 32.51 | +84.48 | 1956-04-29 15:57 | 60.87% |
| Jupiter · Conj | 46 | +7.50 | 31.79 | +81.98 | 1954-06-30 17:38 | 60.87% |
| Jupiter · East | 45 | +2.71 | 26.33 | +50.52 | 1994-07-29 04:27 | 68.89% |
| Jupiter · Opp | 46 | -0.17 | 19.54 | -47.64 | 1995-06-01 11:23 | 91.30% |
| Jupiter · West | 46 | +4.86 | 24.73 | +57.58 | 1962-06-02 07:05 | 76.09% |
| Saturn · Conj | 48 | +2.12 | 23.93 | -57.72 | 1974-06-30 12:12 | 81.25% |
| Saturn · East | 48 | +7.94 | 24.24 | +59.70 | 1962-10-28 23:41 | 85.42% |
| Saturn · Opp | 49 | +4.10 | 20.55 | +45.33 | 1955-05-09 06:40 | 83.67% |
| Saturn · West | 48 | +5.01 | 22.54 | +56.53 | 1988-03-22 15:52 | 85.42% |
| Uranus · Conj | 49 | +8.44 | 25.36 | +69.76 | 1988-12-22 19:47 | 79.59% |
| Uranus · East | 50 | +3.87 | 20.88 | +42.96 | 1996-10-23 20:46 | 80.00% |
| Uranus · Opp | 49 | -0.76 | 19.80 | +46.85 | 1956-01-21 08:42 | 85.71% |
| Uranus · West | 49 | +3.36 | 20.32 | +53.78 | 1971-01-04 11:51 | 87.76% |
| Neptune · Conj | 49 | +7.74 | 24.44 | -69.24 | 1986-12-27 14:05 | 75.51% |
| Neptune · East | 50 | +0.12 | 21.67 | +51.03 | 1994-10-14 04:39 | 78.00% |
| Neptune · Opp | 50 | +2.85 | 19.44 | +38.21 | 1962-05-03 01:01 | 86.00% |
| Neptune · West | 50 | +1.16 | 22.57 | +48.57 | 1956-01-21 10:55 | 82.00% |
| Moon · New | 618 | -0.54 | 17.79 | -38.12 | 1956-01-13 03:02 | 95.63% |
| Moon · First | 618 | -0.05 | 17.52 | +36.44 | 1965-11-01 08:26 | 96.60% |
| Moon · Full | 619 | -0.06 | 17.50 | -39.22 | 1962-10-13 12:34 | 96.28% |
| Moon · Last | 619 | -1.36 | 17.40 | -34.25 | 1967-08-28 05:36 | 97.42% |

</details>

<details>
<summary>2000…2049 · 3,719 events</summary>

| Body and event | N | Mean (s) | RMS (s) | Worst (s) | NAOJ TT at worst | Within ±30 s |
|:---|---:|---:|---:|---:|:---|---:|
| Mercury · Inf | 158 | +3.46 | 17.63 | +46.30 | 2002-05-27 07:10 | 91.77% |
| Mercury · Sup | 158 | -10.64 | 29.18 | -125.64 | 2035-11-12 01:59 | 71.52% |
| Venus · Inf | 31 | -1.23 | 19.19 | +38.32 | 2033-03-20 16:06 | 87.10% |
| Venus · Sup | 32 | -7.92 | 132.21 | +634.21 | 2016-06-06 21:40 | 46.88% |
| Mars · Conj | 24 | +18.75 | 52.48 | +128.29 | 2038-11-01 07:02 | 58.33% |
| Mars · East | 23 | -2.68 | 29.57 | -69.44 | 2018-12-03 00:35 | 60.87% |
| Mars · Opp | 23 | +3.06 | 16.46 | -31.49 | 2014-04-08 21:05 | 91.30% |
| Mars · West | 23 | +28.33 | 42.45 | +104.54 | 2033-03-04 14:29 | 52.17% |
| Jupiter · Conj | 46 | +8.10 | 28.66 | +86.98 | 2044-01-05 19:39 | 65.22% |
| Jupiter · East | 46 | +4.73 | 23.65 | +51.89 | 2041-07-14 23:46 | 73.91% |
| Jupiter · Opp | 45 | +4.20 | 18.87 | +52.86 | 2046-10-07 01:30 | 91.11% |
| Jupiter · West | 46 | +11.46 | 26.07 | +58.56 | 2000-09-02 04:47 | 71.74% |
| Saturn · Conj | 48 | +8.86 | 22.10 | +49.16 | 2009-09-17 18:23 | 81.25% |
| Saturn · East | 49 | +7.77 | 24.36 | +63.78 | 2003-03-13 11:39 | 77.55% |
| Saturn · Opp | 48 | +4.22 | 20.90 | +59.04 | 2026-10-04 12:30 | 89.58% |
| Saturn · West | 48 | +6.71 | 22.55 | +58.58 | 2037-12-07 16:53 | 77.08% |
| Uranus · Conj | 50 | +5.09 | 30.02 | +97.13 | 2028-05-30 22:47 | 72.00% |
| Uranus · East | 49 | +7.24 | 24.93 | +68.26 | 2035-03-27 09:45 | 77.55% |
| Uranus · Opp | 49 | +8.69 | 24.98 | +52.59 | 2031-12-17 09:28 | 75.51% |
| Uranus · West | 50 | +7.75 | 23.02 | +61.06 | 2038-10-22 00:41 | 80.00% |
| Neptune · Conj | 50 | +6.12 | 36.46 | +201.91 | 2003-01-30 23:33 | 82.00% |
| Neptune · East | 49 | +12.00 | 28.23 | +61.82 | 2028-12-27 08:37 | 69.39% |
| Neptune · Opp | 50 | -1.17 | 19.41 | -50.81 | 2029-10-02 15:26 | 88.00% |
| Neptune · West | 50 | +1.49 | 20.96 | +49.81 | 2002-05-01 12:11 | 86.00% |
| Moon · New | 619 | +0.84 | 18.10 | +38.26 | 2013-12-03 00:23 | 94.99% |
| Moon · First | 619 | +1.69 | 17.91 | +34.42 | 2025-08-01 12:42 | 95.80% |
| Moon · Full | 618 | -0.09 | 18.06 | -36.21 | 2004-05-04 20:35 | 95.95% |
| Moon · Last | 618 | -0.03 | 17.60 | -35.19 | 2030-10-19 14:52 | 96.60% |

</details>

<details>
<summary>2050…2100 · 3,791 events</summary>

| Body and event | N | Mean (s) | RMS (s) | Worst (s) | NAOJ TT at worst | Within ±30 s |
|:---|---:|---:|---:|---:|:---|---:|
| Mercury · Inf | 160 | +0.70 | 19.35 | +46.42 | 2073-06-23 14:59 | 90.00% |
| Mercury · Sup | 161 | -6.78 | 26.22 | -77.21 | 2081-11-12 09:04 | 74.53% |
| Venus · Inf | 32 | +2.89 | 16.83 | +44.53 | 2081-03-06 07:13 | 93.75% |
| Venus · Sup | 31 | -19.38 | 75.06 | -152.18 | 2078-10-06 03:45 | 32.26% |
| Mars · Conj | 24 | +34.43 | 81.81 | +302.75 | 2070-11-10 18:24 | 33.33% |
| Mars · East | 24 | -11.06 | 34.16 | -76.34 | 2059-06-03 00:06 | 66.67% |
| Mars · Opp | 24 | +4.52 | 21.98 | -39.99 | 2095-05-26 06:29 | 87.50% |
| Mars · West | 24 | +24.89 | 39.47 | +94.95 | 2082-04-21 14:54 | 58.33% |
| Jupiter · Conj | 47 | +6.30 | 26.15 | +59.14 | 2080-01-19 14:39 | 78.72% |
| Jupiter · East | 47 | -0.40 | 21.38 | +55.23 | 2057-11-30 15:04 | 87.23% |
| Jupiter · Opp | 47 | +6.41 | 20.10 | +41.70 | 2056-07-29 06:48 | 85.11% |
| Jupiter · West | 46 | +10.27 | 24.83 | +66.31 | 2073-11-04 09:56 | 76.09% |
| Saturn · Conj | 50 | +5.85 | 35.10 | -153.19 | 2079-01-15 00:21 | 64.00% |
| Saturn · East | 49 | +6.77 | 24.86 | +56.03 | 2079-10-20 23:53 | 79.59% |
| Saturn · Opp | 49 | +10.29 | 23.12 | +48.91 | 2056-10-11 19:21 | 79.59% |
| Saturn · West | 49 | +6.09 | 25.80 | -55.71 | 2051-05-10 23:17 | 75.51% |
| Uranus · Conj | 50 | +6.85 | 28.12 | +89.33 | 2069-12-10 20:06 | 74.00% |
| Uranus · East | 50 | +7.45 | 27.72 | +60.05 | 2085-11-13 19:56 | 76.00% |
| Uranus · Opp | 51 | +0.18 | 21.50 | -47.03 | 2053-03-23 06:33 | 82.35% |
| Uranus · West | 50 | +3.33 | 25.71 | +53.85 | 2067-02-28 16:50 | 62.00% |
| Neptune · Conj | 51 | -1.59 | 20.57 | -56.57 | 2084-08-03 04:15 | 88.24% |
| Neptune · East | 51 | +2.42 | 21.07 | +39.63 | 2096-05-25 23:06 | 78.43% |
| Neptune · Opp | 50 | +10.38 | 26.39 | +50.97 | 2076-01-13 07:24 | 74.00% |
| Neptune · West | 51 | +4.22 | 25.87 | +55.45 | 2070-10-06 02:09 | 70.59% |
| Moon · New | 631 | -0.23 | 18.14 | +40.53 | 2060-04-30 10:12 | 95.40% |
| Moon · First | 630 | +0.18 | 17.30 | -34.33 | 2070-02-18 02:36 | 95.40% |
| Moon · Full | 631 | +0.55 | 16.76 | +34.88 | 2087-10-12 02:16 | 96.04% |
| Moon · Last | 631 | +1.31 | 17.87 | +36.79 | 2055-05-18 11:31 | 96.04% |

</details>

<details>
<summary>2150…2950 · 1,261 events</summary>

| Body and event | N | Mean (s) | RMS (s) | Worst (s) | NAOJ TT at worst | Within ±30 s |
|:---|---:|---:|---:|---:|:---|---:|
| Mercury · Inf | 51 | -5.29 | 20.96 | -46.65 | 2700-05-15 20:51 | 86.27% |
| Mercury · Sup | 54 | +4.36 | 25.63 | +57.44 | 2700-07-14 10:58 | 77.78% |
| Venus · Inf | 10 | -4.24 | 19.43 | -34.57 | 2250-08-20 06:11 | 90.00% |
| Venus · Sup | 12 | +16.41 | 63.43 | +95.52 | 2750-04-02 04:50 | 16.67% |
| Mars · Conj | 8 | -0.15 | 72.56 | +134.79 | 2850-05-18 19:12 | 25.00% |
| Mars · East | 7 | -23.67 | 36.37 | -61.76 | 2900-10-04 10:59 | 57.14% |
| Mars · Opp | 8 | -2.97 | 6.61 | +8.98 | 2650-09-04 02:28 | 100.00% |
| Mars · West | 8 | -0.13 | 30.45 | +64.36 | 2300-02-10 13:04 | 75.00% |
| Jupiter · Conj | 15 | -4.92 | 31.23 | -61.75 | 2700-05-24 21:25 | 60.00% |
| Jupiter · East | 15 | -16.80 | 27.56 | -62.18 | 2650-12-06 21:27 | 80.00% |
| Jupiter · Opp | 15 | -6.90 | 22.31 | -39.05 | 2350-05-09 20:28 | 86.67% |
| Jupiter · West | 16 | -2.53 | 22.67 | -44.85 | 2900-07-19 13:02 | 81.25% |
| Saturn · Conj | 17 | -16.76 | 26.54 | -51.18 | 2350-03-30 15:50 | 76.47% |
| Saturn · East | 16 | -5.01 | 31.06 | -62.35 | 2550-10-24 05:49 | 56.25% |
| Saturn · Opp | 17 | -6.62 | 27.33 | -48.35 | 2950-02-28 01:51 | 64.71% |
| Saturn · West | 17 | -1.74 | 20.18 | -35.49 | 2850-07-07 02:37 | 82.35% |
| Uranus · Conj | 17 | -6.79 | 34.89 | -105.74 | 2700-06-10 04:20 | 82.35% |
| Uranus · East | 16 | -6.90 | 30.38 | -52.85 | 2800-05-18 17:24 | 56.25% |
| Uranus · Opp | 17 | +0.88 | 20.35 | -41.90 | 2600-10-08 04:29 | 82.35% |
| Uranus · West | 17 | -8.54 | 30.37 | -67.75 | 2750-04-27 15:12 | 70.59% |
| Neptune · Conj | 17 | -2.89 | 22.22 | +52.66 | 2150-12-27 21:51 | 82.35% |
| Neptune · East | 16 | -11.84 | 28.36 | -58.54 | 2800-09-14 11:37 | 68.75% |
| Neptune · Opp | 17 | -7.84 | 19.99 | +37.43 | 2200-10-19 11:19 | 82.35% |
| Neptune · West | 17 | -5.14 | 18.45 | -49.62 | 2950-02-14 04:33 | 88.24% |
| Moon · New | 210 | +0.33 | 17.07 | -35.12 | 2950-10-02 23:25 | 94.29% |
| Moon · First | 210 | +2.60 | 17.06 | +33.34 | 2400-09-25 18:59 | 96.67% |
| Moon · Full | 211 | +0.71 | 18.22 | +34.12 | 2450-01-28 06:42 | 95.73% |
| Moon · Last | 210 | +1.58 | 17.22 | +33.64 | 2500-10-16 10:32 | 95.24% |

</details>

## Outliers explained

**The two largest discrepancies survive all three tests.** At the library’s
conjunction instant, Venus was 0.021 solar radii from the Sun’s centre and Neptune
was 0.042 radii away. Both were farther from Earth than the Sun. The deflection
was almost entirely in latitude, whereas the event is defined by a crossing in
**longitude**.

| NAOJ TT | Separation / solar radius (both ″) | Total bend (″) | Change in longitude (″) | Change in latitude (″) |
|:---|---:|---:|---:|---:|
| 2016-06-06 21:40 Venus Sup | 19.82 / 945.11 | 0.15354 | +0.00148 | −0.15353 |
| 1920-08-03 23:24 Neptune Conj | 39.48 / 945.57 | 0.13194 | +0.00122 | +0.13193 |

| Event | Stock residual (s) | Off (s) | Floor (s) | Star (s) |
|:---|---:|---:|---:|---:|
| Venus Sup | +634.209 | +634.340 (+0.131) | +633.564 (−0.645) | +634.009 (−0.201) |
| Neptune Conj | +488.548 | +488.516 (−0.032) | +488.710 (+0.162) | +488.704 (+0.155) |

Parentheses give the signed change from stock. At the **printed** TT the separations
were 22.09″ and 43.72″, still well inside the disc. Across NAOJ’s ±30 s rounding
window the stock longitude miss spans −7.58″ to −6.90″ for Venus and +17.64″ to
+19.95″ for Neptune. Comparing the tested models bounds the effect of changing
our calculation. NAOJ’s minute tables do not reveal its deflection prescription.

### What changed in the probe

The library (`21337aa:src/planets/apparent.cpp`, lines 212–234) iterates planetary light
time three times, then forms unit directions `p` from Earth to the retarded planet,
`q` from the Sun to that planet, and `e` from the Sun to Earth. It reconstructs
the Sun from barycentric Earth minus heliocentric Earth. With Sun–Earth distance
`em` in au, it applies the finite-distance SOFA `iauLd` expression for one solar
mass before annual aberration and the rotations to the true ecliptic of date.

```text
d = q · (q + e)
w = (1.97412574336 × 10⁻⁸ / em) / max(d, floor)
deflected = p + w [p × (e × q)]
```

Here `×` denotes a vector cross product. Reducing the floor allows **more**
bending close to alignment.

| Run | Deflection before aberration |
|:---|:---|
| Stock | Shipped formula, floor `6e−6`, the Sun example in SOFA’s `iauLdn`. It clips the denominator below about 11.91′ between **q and −e**. The angle seen from Earth differs for a finite-distance planet. |
| Off | Pass `p` through unchanged. Retain the potential term in annual aberration, light time, solar position and frame transformations. |
| Floor | Call `iauLd` with the same finite-distance `q` and the floor from `iauLdsun`, `1e−6 / max(1, em²)`, about 4.86′ at 1 au. This isolates the limiter. |
| Star | Call `iauLdsun` itself. It also sets `q = p` for a distant source. This is a sensitivity test only. |

The probe re-solved **all 7,365 Mercury–Neptune events and 37 Pluto events**
on TT. Each run bisected the original longitude condition within one hour either
side of the printed centre. Each bracket changed sign and each final angular
miss was below 0.0001″. Stock reproduced every original residual to within
0.0002 s. The printed decimals distinguish model shifts, with NAOJ’s resolution
still one minute.

At the stock root and again at the printed centre, the probe computed great-circle
separation with SOFA `iauSeps`, including the solar latitude from
`ApparentSunEcliptic` (`21337aa:src/sun/solar_series.cpp`, line 425). It used the public
longitudes, planetary latitude and `mdcSunSemidiameter` (via `SunSemidiameterAt`
in `21337aa:src/core.cpp`, line 172)
for the apparent radius, `asin(695700 km / apparent Sun distance)`. Bend is the
angle from `p` to the deflected vector measured by `iauSepp`. The two coordinate
changes are Stock minus Off in the final apparent frame at the **same instant**.

### Outliers and matched controls

Selection used the original unrounded TT residuals. All **541** over 60 s in
absolute value were paired with a random draw from those within ±30 s. The
planet and event type match in every pair. The era matches in **517**. For 24
Mars conjunctions in the first three eras there was no eligible control in the
same era, so those draws used Mars conjunctions across all eras. The probe
shuffles each pool with a seeded generator (230417) and exhausts it before
reshuffling. The 541 draws contain 431 distinct controls. No Pluto event
exceeded 60 s. These counts describe the matched sample, with repeat draws.

**Disc proximity and timing sensitivity give different answers.** Of 298
superior or outer conjunctions in each group, 59 outliers and 30 control draws
lay behind the disc. Another 37 and 33 respectively were within one additional
radius of its limb. The stock floor was active in 39 outliers and seven control
draws. No tested change accounts for even 0.6% of any outlier’s absolute time
gap. We therefore classify **zero as deflection-dominated** under these tests.

| Group in order of assignment | Rule at the stock crossing unless specified | N | Mean (s) | RMS (s) | Worst (s) | NAOJ TT date and event |
|:---|:---|---:|---:|---:|---:|:---|
| Disc | Beyond Sun and separation ≤ one apparent solar radius | 59 | +22.24 | 189.74 | +634.21 | 2016-06-06 Venus Sup |
| Near | Beyond Sun and separation over one through two radii | 37 | +25.56 | 118.98 | −305.24 | −350-05-03 Venus Sup |
| Slow | Remaining events with a longitude miss below 1″ at the printed minute | 42 | −2.08 | 74.32 | +97.51 | 2043-02-20 Mars Conj |
| Other | Remaining events with at least 1″ miss at that minute | 403 | −5.05 | 113.77 | −414.01 | −150-02-17 Mars Conj |

The two-radius cutoff for “near” is descriptive. Distance order excludes foreground
transits. The disc and near assignments are unchanged at the printed time.
Counting slow events first would give 53, including 11 already on or near the
disc. The other group includes 71 cases where the rate is below 0.4°/day in
magnitude but the miss is at least 1″. At 0.4°/day, 1″ corresponds to exactly 60 s.

For a signed longitude miss `ε` in arcseconds and relative rate `v` in degrees
per day at the printed TT, `−24 ε/v` predicts the residual in seconds to within
0.003 s over all 541 outliers. Rates use centred ±60 s differences. For example,
Mars on 2043-02-20 has +0.884″ at −0.21749°/day, enough for +97.51 s. Across
the 53 sub-arcsecond cases the residual magnitudes run from 60.63 to 97.51 s.
None of the 111 gaps over two minutes has a sub-arcsecond miss at the printed
centre.

The slow group measures sensitivity to the relative rate. A miss at the rounded
minute includes rounding and cannot establish the true position error. Of the
541 outliers, 10 stay below 1″ at both ends of the minute window and 108 allow
a sub-arcsecond miss somewhere in it. The table below groups controls by their
paired outlier’s era.

| Years | Disc | Near | Slow | Other | Total | Controls on disc | Controls near |
|:---|---:|---:|---:|---:|---:|---:|---:|
| −2000…−1050 | 13 | 9 | 1 | 164 | 187 | 8 | 7 |
| −1000…−50 | 10 | 8 | 0 | 121 | 139 | 5 | 6 |
| 0…950 | 5 | 4 | 2 | 44 | 55 | 1 | 2 |
| 1000…1850 | 3 | 3 | 2 | 10 | 18 | 0 | 2 |
| 1900…1949 | 6 | 4 | 4 | 12 | 26 | 2 | 2 |
| 1950…1999 | 5 | 1 | 13 | 15 | 34 | 5 | 4 |
| 2000…2049 | 11 | 1 | 8 | 15 | 35 | 6 | 3 |
| 2050…2100 | 4 | 6 | 4 | 16 | 30 | 1 | 4 |
| 2150…2950 | 2 | 1 | 8 | 6 | 17 | 2 | 3 |

### Changes by era

Across the 541 outliers, the largest absolute shifts were **0.2101 s** with
deflection off, **0.9134 s** with only the floor changed and **0.3259 s** with
the stellar prescription. The numbers still exceeding 60 s were 539, 540 and
540 respectively. None entered the ±30 s window. The corresponding maximum
shifts in the controls were 0.1243, 0.1469 and 0.1923 s.

For **all** Mercury–Neptune events in the sampled years −2000…−1050 and
−1000…−50, the stock RMS values are 83.725 s (498 events) and 71.731 s
(501 events). Each variant changes each RMS by less than 0.003 s. Even
excluding the disc and near groups leaves 165 and 121 outliers respectively.
This tests the sensitivity of the comparison. Determining which ephemeris
is closer in those eras remains with task R.

<details>
<summary>Residuals and shifts by era for all runs, all outliers and the matched controls</summary>

Here each row uses the events’ own years. Worst and largest shift retain the
sign of the greatest absolute value. Times are NAOJ TT except for Pluto, where
the lookup column retains NAOJ UT and the residuals use the same conversion
to TT as in the Pluto section. A shift is a run’s residual minus Stock.

| Sample | Run | N | Mean (s) | RMS (s) | Worst (s) | Worst at | Mean shift (s) | RMS shift (s) | Largest shift (s) | Largest shift at |
|:---|:---|---:|---:|---:|---:|:---|---:|---:|---:|:---|
| Outliers all | Stock | 541 | +0.2472 | 122.3282 | +634.2091 | 2016-06-06 21:40 Venus Sup | — | — | — | — |
| Outliers all | Off | 541 | +0.2461 | 122.3317 | +634.3397 | 2016-06-06 21:40 Venus Sup | -0.0011 | 0.0609 | +0.2101 | -900-05-20 04:11 Venus Sup |
| Outliers all | Floor | 541 | +0.2450 | 122.3291 | +633.5637 | 2016-06-06 21:40 Venus Sup | -0.0022 | 0.0773 | -0.9134 | 550-05-25 08:12 Venus Sup |
| Outliers all | Star | 541 | +0.2464 | 122.3254 | +634.0085 | 2016-06-06 21:40 Venus Sup | -0.0008 | 0.0582 | +0.3259 | 1998-05-12 19:43 Mars Conj |
| Outliers −2000…−1050 | Stock | 187 | +17.6502 | 130.6105 | +382.3261 | -1200-04-12 17:00 Mars West | — | — | — | — |
| Outliers −2000…−1050 | Off | 187 | +17.6494 | 130.6138 | +382.4535 | -1200-04-12 17:00 Mars West | -0.0008 | 0.0624 | -0.1453 | -1450-10-13 17:45 Mercury Sup |
| Outliers −2000…−1050 | Floor | 187 | +17.6537 | 130.6068 | +382.3261 | -1200-04-12 17:00 Mars West | +0.0035 | 0.0546 | +0.6840 | -1450-10-13 17:45 Mercury Sup |
| Outliers −2000…−1050 | Star | 187 | +17.6530 | 130.6070 | +382.1401 | -1200-04-12 17:00 Mars West | +0.0029 | 0.0396 | -0.1860 | -1200-04-12 17:00 Mars West |
| Outliers −1000…−50 | Stock | 139 | -38.3883 | 125.3002 | -452.2876 | -400-05-02 01:14 Mars Conj | — | — | — | — |
| Outliers −1000…−50 | Off | 139 | -38.3896 | 125.3026 | -452.4100 | -400-05-02 01:14 Mars Conj | -0.0013 | 0.0657 | +0.2101 | -900-05-20 04:11 Venus Sup |
| Outliers −1000…−50 | Floor | 139 | -38.3918 | 125.3025 | -452.2045 | -400-05-02 01:14 Mars Conj | -0.0035 | 0.0437 | -0.4745 | -900-05-20 04:11 Venus Sup |
| Outliers −1000…−50 | Star | 139 | -38.3908 | 125.3008 | -452.0714 | -400-05-02 01:14 Mars Conj | -0.0025 | 0.0522 | -0.3240 | -900-05-20 04:11 Venus Sup |
| Outliers 0…950 | Stock | 55 | +10.8931 | 88.6472 | -217.1226 | 550-05-25 08:12 Venus Sup | — | — | — | — |
| Outliers 0…950 | Off | 55 | +10.8894 | 88.6362 | -216.9385 | 550-05-25 08:12 Venus Sup | -0.0037 | 0.0627 | +0.1841 | 550-05-25 08:12 Venus Sup |
| Outliers 0…950 | Floor | 55 | +10.8716 | 88.6840 | -218.0360 | 550-05-25 08:12 Venus Sup | -0.0215 | 0.1269 | -0.9134 | 550-05-25 08:12 Venus Sup |
| Outliers 0…950 | Star | 55 | +10.8854 | 88.6501 | -217.4060 | 550-05-25 08:12 Venus Sup | -0.0077 | 0.0525 | -0.2834 | 550-05-25 08:12 Venus Sup |
| Outliers 1000…1850 | Stock | 18 | -19.1745 | 102.7532 | -242.9297 | 1050-03-18 12:21 Mars Conj | — | — | — | — |
| Outliers 1000…1850 | Off | 18 | -19.1729 | 102.7653 | -242.9339 | 1050-03-18 12:21 Mars Conj | +0.0016 | 0.0561 | -0.1570 | 1400-11-20 07:37 Venus Sup |
| Outliers 1000…1850 | Floor | 18 | -19.1745 | 102.7532 | -242.9297 | 1050-03-18 12:21 Mars Conj | +0.0000 | 0.0000 | +0.0000 | 1050-01-16 11:31 Saturn Conj |
| Outliers 1000…1850 | Star | 18 | -19.1672 | 102.7400 | -242.9266 | 1050-03-18 12:21 Mars Conj | +0.0073 | 0.0512 | +0.2105 | 1400-11-20 07:37 Venus Sup |
| Outliers 1900…1949 | Stock | 26 | +31.2508 | 149.8869 | +488.5483 | 1920-08-03 23:24 Neptune Conj | — | — | — | — |
| Outliers 1900…1949 | Off | 26 | +31.2499 | 149.8853 | +488.5164 | 1920-08-03 23:24 Neptune Conj | -0.0009 | 0.0475 | +0.1254 | 1909-05-13 15:09 Mars West |
| Outliers 1900…1949 | Floor | 26 | +31.2648 | 149.9469 | +488.7098 | 1920-08-03 23:24 Neptune Conj | +0.0140 | 0.1226 | +0.5470 | 1919-05-09 18:08 Mars Conj |
| Outliers 1900…1949 | Star | 26 | +31.2524 | 149.9104 | +488.7036 | 1920-08-03 23:24 Neptune Conj | +0.0016 | 0.0936 | +0.2847 | 1919-05-09 18:08 Mars Conj |
| Outliers 1950…1999 | Stock | 34 | +7.3795 | 93.4557 | +299.2836 | 1998-05-12 19:43 Mars Conj | — | — | — | — |
| Outliers 1950…1999 | Off | 34 | +7.3676 | 93.4439 | +299.1576 | 1998-05-12 19:43 Mars Conj | -0.0120 | 0.0534 | -0.1260 | 1998-05-12 19:43 Mars Conj |
| Outliers 1950…1999 | Floor | 34 | +7.3967 | 93.5140 | +299.9085 | 1998-05-12 19:43 Mars Conj | +0.0171 | 0.1126 | +0.6249 | 1998-05-12 19:43 Mars Conj |
| Outliers 1950…1999 | Star | 34 | +7.4011 | 93.4865 | +299.6095 | 1998-05-12 19:43 Mars Conj | +0.0216 | 0.0967 | +0.3259 | 1998-05-12 19:43 Mars Conj |
| Outliers 2000…2049 | Stock | 35 | +19.8895 | 145.1166 | +634.2091 | 2016-06-06 21:40 Venus Sup | — | — | — | — |
| Outliers 2000…2049 | Off | 35 | +19.8970 | 145.1406 | +634.3397 | 2016-06-06 21:40 Venus Sup | +0.0075 | 0.0624 | +0.1748 | 2024-06-04 15:33 Venus Sup |
| Outliers 2000…2049 | Floor | 35 | +19.8611 | 145.0244 | +633.5637 | 2016-06-06 21:40 Venus Sup | -0.0284 | 0.1326 | -0.6454 | 2016-06-06 21:40 Venus Sup |
| Outliers 2000…2049 | Star | 35 | +19.8671 | 145.0748 | +634.0085 | 2016-06-06 21:40 Venus Sup | -0.0224 | 0.0856 | -0.2684 | 2024-06-04 15:33 Venus Sup |
| Outliers 2050…2100 | Stock | 30 | +10.0341 | 110.6262 | +302.7486 | 2070-11-10 18:24 Mars Conj | — | — | — | — |
| Outliers 2050…2100 | Off | 30 | +10.0416 | 110.6401 | +302.7719 | 2070-11-10 18:24 Mars Conj | +0.0076 | 0.0473 | +0.1169 | 2082-04-21 14:54 Mars West |
| Outliers 2050…2100 | Floor | 30 | +10.0211 | 110.6191 | +302.6356 | 2070-11-10 18:24 Mars Conj | -0.0130 | 0.0453 | -0.1666 | 2079-01-15 00:21 Saturn Conj |
| Outliers 2050…2100 | Star | 30 | +10.0157 | 110.6101 | +302.6875 | 2070-11-10 18:24 Mars Conj | -0.0183 | 0.0599 | -0.1499 | 2082-04-21 14:54 Mars West |
| Outliers 2150…2950 | Stock | 17 | -8.5543 | 82.5048 | +134.7859 | 2850-05-18 19:12 Mars Conj | — | — | — | — |
| Outliers 2150…2950 | Off | 17 | -8.5624 | 82.5172 | +134.7655 | 2850-05-18 19:12 Mars Conj | -0.0082 | 0.0525 | -0.1092 | 2900-10-04 10:59 Mars East |
| Outliers 2150…2950 | Floor | 17 | -8.5411 | 82.5052 | +134.8869 | 2850-05-18 19:12 Mars Conj | +0.0132 | 0.0387 | +0.1238 | 2700-06-10 04:20 Uranus Conj |
| Outliers 2150…2950 | Star | 17 | -8.5393 | 82.4884 | +134.8382 | 2850-05-18 19:12 Mars Conj | +0.0149 | 0.0552 | +0.1626 | 2900-10-04 10:59 Mars East |
| Controls all | Stock | 541 | -0.1242 | 17.2287 | -29.9532 | -300-05-24 03:59 Uranus East | — | — | — | — |
| Controls all | Off | 541 | -0.1250 | 17.2318 | -30.0499 | -300-05-24 03:59 Uranus East | -0.0008 | 0.0558 | +0.1243 | 2052-06-27 09:25 Mars West |
| Controls all | Floor | 541 | -0.1244 | 17.2285 | -29.9532 | -300-05-24 03:59 Uranus East | -0.0002 | 0.0079 | -0.1469 | -700-11-26 14:16 Uranus Conj |
| Controls all | Star | 541 | -0.1251 | 17.2263 | -29.9476 | -300-05-24 03:59 Uranus East | -0.0009 | 0.0357 | -0.1923 | 2052-06-27 09:25 Mars West |
| Controls −2000…−1050 | Stock | 178 | +1.7389 | 16.4692 | +29.4590 | -1500-05-06 10:00 Mercury Sup | — | — | — | — |
| Controls −2000…−1050 | Off | 178 | +1.7391 | 16.4758 | +29.4594 | -1500-05-06 10:00 Mercury Sup | +0.0002 | 0.0615 | +0.0982 | -1600-05-17 15:18 Neptune West |
| Controls −2000…−1050 | Floor | 178 | +1.7391 | 16.4695 | +29.4590 | -1500-05-06 10:00 Mercury Sup | +0.0002 | 0.0041 | +0.0494 | -1450-06-06 10:07 Jupiter Conj |
| Controls −2000…−1050 | Star | 178 | +1.7401 | 16.4666 | +29.4577 | -1500-05-06 10:00 Mercury Sup | +0.0012 | 0.0274 | +0.0977 | -1050-04-23 11:37 Mars East |
| Controls −1000…−50 | Stock | 130 | -4.5550 | 18.1899 | -29.9532 | -300-05-24 03:59 Uranus East | — | — | — | — |
| Controls −1000…−50 | Off | 130 | -4.5565 | 18.1899 | -30.0499 | -300-05-24 03:59 Uranus East | -0.0014 | 0.0619 | +0.0998 | -950-01-21 04:27 Mars West |
| Controls −1000…−50 | Floor | 130 | -4.5563 | 18.1887 | -29.9532 | -300-05-24 03:59 Uranus East | -0.0013 | 0.0130 | -0.1469 | -700-11-26 14:16 Uranus Conj |
| Controls −1000…−50 | Star | 130 | -4.5580 | 18.1911 | -29.9476 | -300-05-24 03:59 Uranus East | -0.0030 | 0.0319 | -0.1385 | -700-11-26 14:16 Uranus Conj |
| Controls 0…950 | Stock | 49 | +2.6188 | 16.9408 | +29.2087 | 300-10-27 19:31 Uranus Conj | — | — | — | — |
| Controls 0…950 | Off | 49 | +2.6087 | 16.9406 | +29.2591 | 100-05-19 20:22 Jupiter West | -0.0101 | 0.0629 | -0.1165 | 250-10-22 20:24 Mars East |
| Controls 0…950 | Floor | 49 | +2.6188 | 16.9408 | +29.2087 | 300-10-27 19:31 Uranus Conj | +0.0000 | 0.0000 | +0.0000 | 150-09-15 17:09 Venus Sup |
| Controls 0…950 | Star | 49 | +2.6216 | 16.9368 | +29.2084 | 300-10-27 19:31 Uranus Conj | +0.0027 | 0.0408 | +0.1607 | 250-10-22 20:24 Mars East |
| Controls 1000…1850 | Stock | 20 | +5.4339 | 17.7466 | -29.7045 | 1050-10-08 16:26 Venus Sup | — | — | — | — |
| Controls 1000…1850 | Off | 20 | +5.4385 | 17.7430 | -29.7059 | 1050-10-08 16:26 Venus Sup | +0.0045 | 0.0358 | -0.0951 | 1700-03-27 11:49 Uranus East |
| Controls 1000…1850 | Floor | 20 | +5.4339 | 17.7466 | -29.7045 | 1050-10-08 16:26 Venus Sup | +0.0000 | 0.0000 | +0.0000 | 1500-09-16 16:27 Mars Conj |
| Controls 1000…1850 | Star | 20 | +5.4320 | 17.7477 | -29.7027 | 1050-10-08 16:26 Venus Sup | -0.0019 | 0.0059 | -0.0203 | 1300-08-09 18:25 Jupiter West |
| Controls 1900…1949 | Stock | 29 | -2.8676 | 16.0758 | -25.1125 | 1938-07-24 19:08 Mars Conj | — | — | — | — |
| Controls 1900…1949 | Off | 29 | -2.8607 | 16.0697 | -25.1143 | 1938-07-24 19:08 Mars Conj | +0.0069 | 0.0364 | +0.0959 | 1922-02-20 04:25 Mars West |
| Controls 1900…1949 | Floor | 29 | -2.8651 | 16.0795 | -25.1125 | 1938-07-24 19:08 Mars Conj | +0.0024 | 0.0130 | +0.0702 | 1916-07-12 20:34 Saturn Conj |
| Controls 1900…1949 | Star | 29 | -2.8703 | 16.0860 | -25.1114 | 1938-07-24 19:08 Mars Conj | -0.0028 | 0.0384 | +0.1158 | 1935-07-16 19:57 Mars East |
| Controls 1950…1999 | Stock | 38 | +1.8298 | 15.4018 | -29.8889 | 1954-01-30 00:18 Venus Sup | — | — | — | — |
| Controls 1950…1999 | Off | 38 | +1.8220 | 15.4102 | -29.8900 | 1954-01-30 00:18 Venus Sup | -0.0078 | 0.0386 | -0.1109 | 1971-12-15 11:35 Mars East |
| Controls 1950…1999 | Floor | 38 | +1.8298 | 15.4018 | -29.8889 | 1954-01-30 00:18 Venus Sup | +0.0000 | 0.0000 | +0.0000 | 1959-10-30 01:47 Mars Conj |
| Controls 1950…1999 | Star | 38 | +1.8391 | 15.3907 | -29.8873 | 1954-01-30 00:18 Venus Sup | +0.0093 | 0.0439 | +0.1440 | 1971-12-15 11:35 Mars East |
| Controls 2000…2049 | Stock | 42 | +3.2066 | 18.6481 | +29.6872 | 2040-12-17 12:51 Mars Conj | — | — | — | — |
| Controls 2000…2049 | Off | 42 | +3.2110 | 18.6575 | +29.6930 | 2040-12-17 12:51 Mars Conj | +0.0044 | 0.0449 | +0.1091 | 2037-07-31 05:23 Mars West |
| Controls 2000…2049 | Floor | 42 | +3.2066 | 18.6481 | +29.6872 | 2040-12-17 12:51 Mars Conj | +0.0000 | 0.0000 | +0.0000 | 2000-07-01 15:51 Mars Conj |
| Controls 2000…2049 | Star | 42 | +3.1943 | 18.6401 | +29.6834 | 2040-12-17 12:51 Mars Conj | -0.0123 | 0.0471 | -0.1689 | 2037-07-31 05:23 Mars West |
| Controls 2050…2100 | Stock | 36 | -0.4639 | 18.3638 | -27.2715 | 2086-05-01 20:04 Mercury Sup | — | — | — | — |
| Controls 2050…2100 | Off | 36 | -0.4605 | 18.3633 | -27.2688 | 2086-05-01 20:04 Mercury Sup | +0.0034 | 0.0447 | +0.1243 | 2052-06-27 09:25 Mars West |
| Controls 2050…2100 | Floor | 36 | -0.4634 | 18.3645 | -27.2715 | 2086-05-01 20:04 Mercury Sup | +0.0005 | 0.0030 | +0.0181 | 2077-05-15 20:36 Mars Conj |
| Controls 2050…2100 | Star | 36 | -0.4698 | 18.3626 | -27.2797 | 2086-05-01 20:04 Mercury Sup | -0.0059 | 0.0547 | -0.1923 | 2052-06-27 09:25 Mars West |
| Controls 2150…2950 | Stock | 19 | -6.6278 | 17.2810 | +28.1398 | 2150-11-29 13:24 Uranus Conj | — | — | — | — |
| Controls 2150…2950 | Off | 19 | -6.6322 | 17.2878 | +28.1599 | 2150-11-29 13:24 Uranus Conj | -0.0045 | 0.0478 | +0.0939 | 2550-12-05 09:53 Uranus West |
| Controls 2150…2950 | Floor | 19 | -6.6308 | 17.2761 | +28.0825 | 2150-11-29 13:24 Uranus Conj | -0.0030 | 0.0131 | -0.0573 | 2150-11-29 13:24 Uranus Conj |
| Controls 2150…2950 | Star | 19 | -6.6262 | 17.2655 | +28.0785 | 2150-11-29 13:24 Uranus Conj | +0.0016 | 0.0368 | +0.1083 | 2550-07-14 22:09 Mars East |
| Mercury–Neptune all | Stock | 7365 | +1.4614 | 40.7499 | +634.2091 | 2016-06-06 21:40 Venus Sup | — | — | — | — |
| Mercury–Neptune all | Off | 7365 | +1.4615 | 40.7512 | +634.3397 | 2016-06-06 21:40 Venus Sup | +0.0001 | 0.0561 | +0.2101 | -900-05-20 04:11 Venus Sup |
| Mercury–Neptune all | Floor | 7365 | +1.4613 | 40.7501 | +633.5637 | 2016-06-06 21:40 Venus Sup | -0.0001 | 0.0256 | -0.9134 | 550-05-25 08:12 Venus Sup |
| Mercury–Neptune all | Star | 7365 | +1.4613 | 40.7489 | +634.0085 | 2016-06-06 21:40 Venus Sup | -0.0001 | 0.0298 | +0.3259 | 1998-05-12 19:43 Mars Conj |
| Mercury–Neptune −2000…−1050 | Stock | 498 | +10.5448 | 83.7249 | +382.3261 | -1200-04-12 17:00 Mars West | — | — | — | — |
| Mercury–Neptune −2000…−1050 | Off | 498 | +10.5441 | 83.7267 | +382.4535 | -1200-04-12 17:00 Mars West | -0.0007 | 0.0562 | -0.1453 | -1450-10-13 17:45 Mercury Sup |
| Mercury–Neptune −2000…−1050 | Floor | 498 | +10.5462 | 83.7228 | +382.3261 | -1200-04-12 17:00 Mars West | +0.0014 | 0.0336 | +0.6840 | -1450-10-13 17:45 Mercury Sup |
| Mercury–Neptune −2000…−1050 | Star | 498 | +10.5456 | 83.7229 | +382.1401 | -1200-04-12 17:00 Mars West | +0.0008 | 0.0293 | -0.1860 | -1200-04-12 17:00 Mars West |
| Mercury–Neptune −1000…−50 | Stock | 501 | -16.2252 | 71.7307 | -452.2876 | -400-05-02 01:14 Mars Conj | — | — | — | — |
| Mercury–Neptune −1000…−50 | Off | 501 | -16.2249 | 71.7320 | -452.4100 | -400-05-02 01:14 Mars Conj | +0.0003 | 0.0569 | +0.2101 | -900-05-20 04:11 Venus Sup |
| Mercury–Neptune −1000…−50 | Floor | 501 | -16.2274 | 71.7317 | -452.2045 | -400-05-02 01:14 Mars Conj | -0.0022 | 0.0320 | -0.4745 | -900-05-20 04:11 Venus Sup |
| Mercury–Neptune −1000…−50 | Star | 501 | -16.2258 | 71.7309 | -452.0714 | -400-05-02 01:14 Mars Conj | -0.0006 | 0.0339 | -0.3240 | -900-05-20 04:11 Venus Sup |
| Mercury–Neptune 0…950 | Stock | 499 | +6.2877 | 40.3995 | -217.1226 | 550-05-25 08:12 Venus Sup | — | — | — | — |
| Mercury–Neptune 0…950 | Off | 499 | +6.2882 | 40.3970 | -216.9385 | 550-05-25 08:12 Venus Sup | +0.0005 | 0.0565 | +0.1841 | 550-05-25 08:12 Venus Sup |
| Mercury–Neptune 0…950 | Floor | 499 | +6.2862 | 40.4086 | -218.0360 | 550-05-25 08:12 Venus Sup | -0.0016 | 0.0441 | -0.9134 | 550-05-25 08:12 Venus Sup |
| Mercury–Neptune 0…950 | Star | 499 | +6.2868 | 40.4012 | -217.4060 | 550-05-25 08:12 Venus Sup | -0.0009 | 0.0321 | -0.2834 | 550-05-25 08:12 Venus Sup |
| Mercury–Neptune 1000…1850 | Stock | 447 | -4.8009 | 31.4056 | -242.9297 | 1050-03-18 12:21 Mars Conj | — | — | — | — |
| Mercury–Neptune 1000…1850 | Off | 447 | -4.8011 | 31.4077 | -242.9339 | 1050-03-18 12:21 Mars Conj | -0.0002 | 0.0563 | -0.1570 | 1400-11-20 07:37 Venus Sup |
| Mercury–Neptune 1000…1850 | Floor | 447 | -4.8006 | 31.4052 | -242.9297 | 1050-03-18 12:21 Mars Conj | +0.0003 | 0.0146 | +0.2270 | 1100-06-13 04:27 Jupiter Conj |
| Mercury–Neptune 1000…1850 | Star | 447 | -4.8004 | 31.4034 | -242.9266 | 1050-03-18 12:21 Mars Conj | +0.0005 | 0.0310 | +0.2163 | 1100-06-13 04:27 Jupiter Conj |
| Mercury–Neptune 1900…1949 | Stock | 1243 | +2.1837 | 30.8564 | +488.5483 | 1920-08-03 23:24 Neptune Conj | — | — | — | — |
| Mercury–Neptune 1900…1949 | Off | 1243 | +2.1836 | 30.8560 | +488.5164 | 1920-08-03 23:24 Neptune Conj | -0.0001 | 0.0560 | +0.1281 | 1941-06-02 08:52 Mars West |
| Mercury–Neptune 1900…1949 | Floor | 1243 | +2.1842 | 30.8622 | +488.7098 | 1920-08-03 23:24 Neptune Conj | +0.0005 | 0.0263 | +0.5470 | 1919-05-09 18:08 Mars Conj |
| Mercury–Neptune 1900…1949 | Star | 1243 | +2.1838 | 30.8590 | +488.7036 | 1920-08-03 23:24 Neptune Conj | +0.0002 | 0.0296 | +0.2847 | 1919-05-09 18:08 Mars Conj |
| Mercury–Neptune 1950…1999 | Stock | 1244 | +2.5890 | 26.9782 | +299.2836 | 1998-05-12 19:43 Mars Conj | — | — | — | — |
| Mercury–Neptune 1950…1999 | Off | 1244 | +2.5891 | 26.9771 | +299.1576 | 1998-05-12 19:43 Mars Conj | +0.0001 | 0.0558 | -0.1260 | 1998-05-12 19:43 Mars Conj |
| Mercury–Neptune 1950…1999 | Floor | 1244 | +2.5896 | 26.9840 | +299.9085 | 1998-05-12 19:43 Mars Conj | +0.0006 | 0.0224 | +0.6249 | 1998-05-12 19:43 Mars Conj |
| Mercury–Neptune 1950…1999 | Star | 1244 | +2.5890 | 26.9811 | +299.6095 | 1998-05-12 19:43 Mars Conj | -0.0000 | 0.0289 | +0.3259 | 1998-05-12 19:43 Mars Conj |
| Mercury–Neptune 2000…2049 | Stock | 1245 | +3.7374 | 33.2435 | +634.2091 | 2016-06-06 21:40 Venus Sup | — | — | — | — |
| Mercury–Neptune 2000…2049 | Off | 1245 | +3.7381 | 33.2473 | +634.3397 | 2016-06-06 21:40 Venus Sup | +0.0007 | 0.0563 | +0.1748 | 2024-06-04 15:33 Venus Sup |
| Mercury–Neptune 2000…2049 | Floor | 1245 | +3.7367 | 33.2324 | +633.5637 | 2016-06-06 21:40 Venus Sup | -0.0008 | 0.0277 | -0.6454 | 2016-06-06 21:40 Venus Sup |
| Mercury–Neptune 2000…2049 | Star | 1245 | +3.7368 | 33.2370 | +634.0085 | 2016-06-06 21:40 Venus Sup | -0.0006 | 0.0312 | -0.2684 | 2024-06-04 15:33 Venus Sup |
| Mercury–Neptune 2050…2100 | Stock | 1268 | +3.0955 | 29.3375 | +302.7486 | 2070-11-10 18:24 Mars Conj | — | — | — | — |
| Mercury–Neptune 2050…2100 | Off | 1268 | +3.0953 | 29.3412 | +302.7719 | 2070-11-10 18:24 Mars Conj | -0.0002 | 0.0558 | +0.1281 | 2099-06-12 04:46 Mars West |
| Mercury–Neptune 2050…2100 | Floor | 1268 | +3.0954 | 29.3365 | +302.6356 | 2070-11-10 18:24 Mars Conj | -0.0001 | 0.0107 | +0.1679 | 2084-08-03 04:15 Neptune Conj |
| Mercury–Neptune 2050…2100 | Star | 1268 | +3.0956 | 29.3342 | +302.6875 | 2070-11-10 18:24 Mars Conj | +0.0001 | 0.0270 | -0.1930 | 2099-06-12 04:46 Mars West |
| Mercury–Neptune 2150…2950 | Stock | 420 | -4.4389 | 28.8604 | +134.7859 | 2850-05-18 19:12 Mars Conj | — | — | — | — |
| Mercury–Neptune 2150…2950 | Off | 420 | -4.4381 | 28.8640 | +134.7655 | 2850-05-18 19:12 Mars Conj | +0.0008 | 0.0558 | -0.1625 | 2850-12-13 14:43 Venus Sup |
| Mercury–Neptune 2150…2950 | Floor | 420 | -4.4385 | 28.8607 | +134.8869 | 2850-05-18 19:12 Mars Conj | +0.0004 | 0.0149 | -0.2107 | 2550-01-18 11:25 Saturn Conj |
| Mercury–Neptune 2150…2950 | Star | 420 | -4.4384 | 28.8588 | +134.8382 | 2850-05-18 19:12 Mars Conj | +0.0005 | 0.0288 | +0.2457 | 2850-12-13 14:43 Venus Sup |
| Pluto 2009…2027 | Stock | 37 | +4.0364 | 21.4698 | -49.0901 | 2012-06-29 15:02 Pluto Opp | — | — | — | — |
| Pluto 2009…2027 | Off | 37 | +4.0377 | 21.4697 | -49.0901 | 2012-06-29 15:02 Pluto Opp | +0.0013 | 0.0054 | +0.0321 | 2019-01-11 11:38 Pluto Conj |
| Pluto 2009…2027 | Floor | 37 | +4.0350 | 21.4703 | -49.0901 | 2012-06-29 15:02 Pluto Opp | -0.0014 | 0.0084 | -0.0509 | 2019-01-11 11:38 Pluto Conj |
| Pluto 2009…2027 | Star | 37 | +4.0350 | 21.4703 | -49.0901 | 2012-06-29 15:02 Pluto Opp | -0.0015 | 0.0088 | -0.0533 | 2019-01-11 11:38 Pluto Conj |

</details>

### Every outlier and control

Each O row is followed by its C draw. Sep is centre separation at the stock
root. Radius is the Sun’s apparent radius, Bend the total displacement and
δλ its signed longitude component. Miss and Rate refer to the printed minute.
For each run **add the signed Δ column to Stock** to get its new residual.
Controls show only the two proximity labels. Small shifts can round to zero.

<details>
<summary>Pairs for outliers in −2000…−1050</summary>

| Pair | NAOJ TT | Event | Group | Sep (°) | Radius (″) | Bend (″) | δλ (″) | Rate (°/day) | Miss (″) | Stock (s) | ΔOff (s) | ΔFloor (s) | ΔStar (s) |
|---:|:---|:---|:---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| O1 | -2000-01-22 11:07 | Mercury Sup | other | 1.815765 | 965.30 | 0.070180 | -0.000003 | +0.91665 | -3.0660 | +80.2734 | -0.0000 | +0.0000 | +0.0002 |
| C1 | -1800-03-26 17:15 | Mercury Sup | near | 0.383741 | 947.88 | 0.284809 | +0.000063 | +1.20168 | +1.3995 | -27.9512 | +0.0012 | +0.0000 | -0.0040 |
| O2 | -2000-02-07 10:11 | Uranus East | other | 90.000006 | 960.60 | 0.003869 | +0.003869 | -0.97705 | -3.7290 | -91.5973 | -0.0950 | +0.0000 | +0.0052 |
| C2 | -1650-04-17 01:41 | Uranus East | — | 89.999987 | 944.44 | 0.003792 | +0.003793 | -0.94293 | -0.1269 | -3.2291 | -0.0966 | +0.0000 | +0.0055 |
| O3 | -2000-02-20 04:53 | Mars East | other | 89.999937 | 956.72 | 0.002018 | +0.002020 | -0.55391 | -3.5858 | -155.3662 | -0.0875 | +0.0000 | +0.0886 |
| C3 | -1050-04-23 11:37 | Mars East | — | 89.999992 | 944.49 | 0.001898 | +0.001899 | -0.51922 | -0.3091 | -14.2864 | -0.0878 | +0.0000 | +0.0977 |
| O4 | -2000-03-21 00:35 | Saturn East | other | 89.999999 | 948.69 | 0.003607 | +0.003607 | -0.92994 | -3.6434 | -94.0300 | -0.0931 | +0.0000 | +0.0108 |
| C4 | -1650-02-03 03:36 | Saturn East | — | 90.000017 | 962.67 | 0.003654 | +0.003656 | -0.95644 | +0.4837 | +12.1364 | -0.0918 | +0.0000 | +0.0109 |
| O5 | -2000-04-20 00:43 | Jupiter West | other | 90.000022 | 943.43 | 0.003263 | -0.003263 | -0.86289 | -3.6543 | -101.6388 | +0.0908 | +0.0000 | -0.0206 |
| C5 | -1500-06-29 22:43 | Jupiter West | — | 90.000003 | 946.35 | 0.003271 | -0.003271 | -0.87127 | +0.5553 | +15.2961 | +0.0901 | +0.0000 | -0.0205 |
| O6 | -2000-05-07 20:49 | Mercury Sup | other | 0.747334 | 942.20 | 0.142809 | +0.000015 | +1.23357 | -5.6498 | +109.9210 | +0.0003 | +0.0000 | -0.0009 |
| C6 | -1900-08-01 06:26 | Mercury Sup | — | 1.777560 | 955.08 | 0.071126 | +0.000002 | +0.89118 | -0.6620 | +17.8274 | +0.0001 | +0.0000 | -0.0001 |
| O7 | -2000-05-15 03:03 | Uranus Conj | disc | 0.241332 | 942.09 | 1.805757 | +0.000926 | -0.89236 | -4.3577 | -117.2003 | -0.0250 | +0.0000 | +0.0013 |
| C7 | -1900-08-01 14:00 | Uranus Conj | — | 0.639286 | 955.17 | 0.689090 | +0.000058 | -0.91406 | -0.2283 | -5.9936 | -0.0015 | +0.0000 | +0.0001 |
| O8 | -2000-06-08 23:45 | Neptune East | other | 89.999980 | 943.70 | 0.003874 | +0.003877 | -0.94728 | -5.5979 | -141.8266 | -0.0982 | +0.0000 | +0.0033 |
| C8 | -1800-08-27 18:40 | Neptune East | — | 90.000036 | 962.61 | 0.003954 | +0.003956 | -0.98624 | +0.7072 | +17.2092 | -0.0962 | +0.0000 | +0.0033 |
| O9 | -2000-06-23 00:41 | Venus Sup | other | 0.724770 | 945.77 | 0.262900 | +0.000029 | +0.27789 | -4.3726 | +377.6431 | +0.0027 | +0.0000 | -0.0035 |
| C9 | -1600-03-02 00:43 | Venus Sup | — | 1.373113 | 954.71 | 0.141788 | +0.000004 | +0.25906 | -0.1130 | +10.4652 | +0.0004 | +0.0000 | -0.0003 |
| O10 | -2000-07-03 18:53 | Saturn Conj | disc | 0.186100 | 947.97 | 2.240785 | +0.000748 | -0.83782 | -4.1178 | -117.9583 | -0.0215 | +0.0000 | +0.0023 |
| C10 | -1050-10-09 16:51 | Saturn Conj | — | 2.327441 | 971.77 | 0.184947 | -0.000004 | -0.89373 | +0.3191 | +8.5678 | +0.0001 | +0.0000 | -0.0000 |
| O11 | -2000-07-19 10:18 | Jupiter Opp | other | 178.824301 | 951.73 | 0.000033 | +0.000000 | -1.10258 | -3.7944 | -82.5924 | -0.0000 | +0.0000 | +0.0000 |
| C11 | -1650-01-08 07:01 | Jupiter Opp | — | 179.053977 | 969.85 | 0.000028 | +0.000000 | -1.13912 | -0.7426 | -15.6456 | +0.0000 | +0.0000 | +0.0000 |
| O12 | -2000-08-20 18:54 | Uranus West | other | 89.999994 | 961.09 | 0.003870 | -0.003869 | -0.97830 | -3.0235 | -74.1721 | +0.0949 | +0.0000 | -0.0051 |
| C12 | -1050-12-26 04:18 | Uranus West | — | 90.000000 | 973.74 | 0.003918 | -0.003918 | -1.00184 | +0.7242 | +17.3477 | +0.0938 | +0.0000 | -0.0052 |
| O13 | -2000-08-25 06:23 | Mercury Sup | other | 1.472614 | 962.45 | 0.092730 | -0.000003 | +0.74659 | -2.3308 | +74.9261 | -0.0001 | +0.0000 | +0.0002 |
| C13 | -1050-07-07 13:36 | Mercury Sup | — | 1.718596 | 946.99 | 0.067169 | +0.000002 | +1.06899 | -1.3021 | +29.2328 | +0.0001 | +0.0000 | -0.0001 |
| O14 | -2000-09-11 19:24 | Neptune Conj | other | 1.847775 | 967.51 | 0.246627 | -0.000007 | -0.96494 | -3.6953 | -91.9094 | +0.0002 | +0.0000 | +0.0000 |
| C14 | -1450-01-10 04:21 | Neptune Conj | disc | 0.129576 | 969.78 | 1.597317 | -0.000748 | -0.97291 | +0.5783 | +14.2667 | +0.0185 | -0.0223 | -0.0237 |
| O15 | -2000-10-12 10:25 | Saturn West | other | 90.000012 | 974.39 | 0.003718 | -0.003718 | -0.98262 | -5.3901 | -131.6513 | +0.0908 | +0.0000 | -0.0102 |
| C15 | -1600-04-23 04:14 | Saturn West | — | 90.000011 | 943.66 | 0.003602 | -0.003602 | -0.91952 | +0.2070 | +5.4041 | +0.0940 | +0.0000 | -0.0105 |
| O16 | -2000-10-14 06:36 | Jupiter East | other | 89.999965 | 974.67 | 0.003390 | +0.003391 | -0.92634 | -4.6139 | -119.5385 | -0.0879 | +0.0000 | +0.0194 |
| C16 | -1600-06-26 12:02 | Jupiter East | — | 89.999999 | 945.87 | 0.003316 | +0.003317 | -0.87798 | -0.0567 | -1.5505 | -0.0907 | +0.0000 | +0.0191 |
| O17 | -2000-11-09 04:07 | Mars Conj | disc | 0.242728 | 977.04 | 1.163137 | -0.000585 | -0.25620 | -3.6279 | -339.8484 | +0.0548 | +0.0000 | -0.0376 |
| C17 | 2000-07-01 15:51 | Mars Conj | — | 0.872142 | 943.44 | 0.321282 | +0.000038 | -0.29110 | -0.2726 | -22.4722 | -0.0031 | +0.0000 | +0.0020 |
| O18 | -2000-11-15 21:31 | Uranus Opp | other | 179.763874 | 977.03 | 0.000008 | +0.000000 | -1.06589 | -4.2242 | -95.1145 | +0.0000 | +0.0000 | +0.0000 |
| C18 | -1600-08-28 04:08 | Uranus Opp | — | 179.166018 | 962.22 | 0.000028 | +0.000000 | -1.03179 | -0.4199 | -9.7674 | +0.0000 | +0.0000 | +0.0000 |
| O19 | -2000-12-11 15:57 | Neptune West | other | 90.000010 | 974.82 | 0.004005 | -0.004007 | -1.01157 | -3.3862 | -80.3401 | +0.0951 | +0.0000 | -0.0031 |
| C19 | -1800-02-25 18:06 | Neptune West | — | 89.999964 | 955.65 | 0.003924 | -0.003925 | -0.97153 | -1.1448 | -28.2808 | +0.0969 | +0.0000 | -0.0033 |
| O20 | -1950-01-04 07:20 | Mars Conj | other | 1.033623 | 970.15 | 0.266597 | -0.000015 | -0.22081 | -2.3704 | -257.6376 | +0.0016 | +0.0000 | -0.0012 |
| C20 | 2053-10-16 17:00 | Mars Conj | near | 0.504402 | 962.27 | 0.573822 | -0.000045 | -0.32589 | +0.0263 | +1.9394 | +0.0033 | +0.0000 | -0.0021 |
| O21 | -1950-01-19 12:47 | Venus Sup | other | 1.251617 | 966.08 | 0.158911 | -0.000008 | +0.24510 | -2.4997 | +244.7736 | -0.0009 | +0.0000 | +0.0010 |
| C21 | -1600-03-02 00:43 | Venus Sup | — | 1.373113 | 954.71 | 0.141788 | +0.000004 | +0.25906 | -0.1130 | +10.4652 | +0.0004 | +0.0000 | -0.0003 |
| O22 | -1950-06-06 15:35 | Saturn West | other | 90.000023 | 943.33 | 0.003582 | -0.003585 | -0.91749 | -5.2954 | -138.5187 | +0.0938 | +0.0000 | -0.0110 |
| C22 | -1150-08-19 14:48 | Saturn West | — | 89.999989 | 958.21 | 0.003633 | -0.003635 | -0.94711 | +0.3366 | +8.5304 | +0.0921 | +0.0000 | -0.0110 |
| O23 | -1950-06-19 02:24 | Mercury Sup | other | 1.559228 | 945.02 | 0.072182 | +0.000005 | +1.12036 | -4.4043 | +94.3478 | +0.0001 | +0.0000 | -0.0003 |
| C23 | -1900-04-16 20:11 | Mercury Sup | disc | 0.201367 | 944.02 | 0.531137 | +0.000213 | +1.23848 | +1.4010 | -27.1496 | +0.0041 | +0.0000 | -0.0136 |
| O24 | -1950-06-30 12:51 | Uranus Opp | other | 179.635225 | 947.11 | 0.000012 | +0.000000 | -1.00032 | -3.8597 | -92.6028 | +0.0000 | +0.0000 | +0.0000 |
| C24 | -1700-06-23 10:57 | Uranus Opp | — | 179.711827 | 945.51 | 0.000010 | +0.000000 | -0.99699 | +0.9246 | +22.2580 | +0.0000 | +0.0000 | +0.0000 |
| O25 | -1950-06-30 17:57 | Neptune Opp | other | 179.667788 | 947.15 | 0.000011 | +0.000000 | -0.98779 | -3.7078 | -90.0874 | +0.0000 | +0.0000 | +0.0000 |
| C25 | -1050-12-22 02:07 | Neptune Opp | — | 179.368595 | 974.38 | 0.000022 | +0.000000 | -1.04500 | +0.2858 | +6.5630 | -0.0000 | +0.0000 | +0.0000 |
| O26 | -1950-07-26 01:04 | Jupiter West | other | 89.999990 | 953.34 | 0.003308 | -0.003308 | -0.88875 | -3.2720 | -88.3589 | +0.0894 | +0.0000 | -0.0200 |
| C26 | -1650-11-15 00:03 | Jupiter West | — | 90.000009 | 976.91 | 0.003451 | -0.003452 | -0.94567 | +1.0879 | +27.6086 | +0.0876 | +0.0000 | -0.0176 |
| O27 | -1950-09-04 00:30 | Saturn Opp | other | 177.346493 | 965.03 | 0.000085 | +0.000000 | -1.07847 | -3.0965 | -68.9098 | -0.0000 | +0.0000 | +0.0000 |
| C27 | -1550-04-08 02:08 | Saturn Opp | — | 177.166137 | 946.08 | 0.000089 | +0.000000 | -1.03236 | +1.1582 | +26.9265 | +0.0000 | +0.0000 | +0.0000 |
| O28 | -1950-09-28 00:24 | Uranus East | other | 89.999987 | 971.34 | 0.003925 | +0.003925 | -0.99883 | -3.4443 | -82.7595 | -0.0943 | +0.0000 | +0.0048 |
| C28 | -1500-01-24 04:37 | Uranus East | — | 90.000002 | 966.10 | 0.003895 | +0.003896 | -0.98917 | -0.2527 | -6.1319 | -0.0945 | +0.0000 | +0.0050 |
| O29 | -1950-09-28 17:39 | Neptune East | other | 90.000011 | 971.50 | 0.003991 | +0.003992 | -1.00431 | -3.7661 | -89.9981 | -0.0954 | +0.0000 | +0.0032 |
| C29 | -1500-06-24 14:01 | Neptune East | — | 89.999993 | 945.39 | 0.003882 | +0.003884 | -0.95079 | +0.1988 | +5.0181 | -0.0981 | +0.0000 | +0.0033 |
| O30 | -1950-10-17 01:01 | Mercury Sup | disc | 0.213980 | 974.96 | 0.711914 | -0.000326 | +0.55889 | -3.9576 | +169.9487 | -0.0140 | +0.0000 | +0.0296 |
| C30 | -1300-03-25 04:57 | Mercury Sup | near | 0.485314 | 949.43 | 0.227271 | +0.000043 | +1.18642 | -0.0411 | +0.8306 | +0.0008 | +0.0000 | -0.0028 |
| O31 | -1950-10-18 06:28 | Mars West | other | 90.000044 | 975.14 | 0.002081 | -0.002081 | -0.59038 | -2.9306 | -119.1350 | +0.0846 | +0.0000 | -0.0837 |
| C31 | -1700-09-08 05:24 | Mars West | — | 90.000000 | 965.67 | 0.001939 | -0.001939 | -0.55388 | -0.5448 | -23.6049 | +0.0840 | +0.0000 | -0.0936 |
| O32 | -1950-11-28 16:31 | Saturn East | other | 89.999967 | 976.41 | 0.003721 | +0.003724 | -0.98532 | -4.1749 | -101.6918 | -0.0907 | +0.0000 | +0.0104 |
| C32 | -1500-03-15 08:42 | Saturn East | — | 90.000005 | 951.37 | 0.003615 | +0.003615 | -0.93506 | -0.5616 | -14.4152 | -0.0928 | +0.0000 | +0.0108 |
| O33 | -1950-12-28 11:41 | Neptune Conj | near | 0.272690 | 971.79 | 1.681291 | -0.000541 | -0.97527 | -3.8966 | -95.8903 | +0.0134 | +0.0000 | -0.0004 |
| C33 | -1850-08-11 22:17 | Neptune Conj | — | 1.085116 | 957.88 | 0.415679 | -0.000002 | -0.94582 | -1.1427 | -28.9952 | +0.0001 | +0.0000 | +0.0000 |
| O34 | -1950-12-29 03:50 | Uranus Conj | near | 0.353976 | 971.63 | 1.273622 | -0.000319 | -0.95432 | -3.6922 | -92.8536 | +0.0080 | +0.0000 | -0.0004 |
| C34 | -1650-07-24 20:58 | Uranus Conj | — | 0.578978 | 952.22 | 0.758462 | +0.000106 | -0.90858 | +0.8012 | +21.1646 | -0.0028 | +0.0000 | +0.0002 |
| O35 | -1900-06-01 16:12 | Mars East | other | 89.999994 | 942.87 | 0.001729 | +0.001729 | -0.44188 | -1.1994 | -65.1410 | -0.0939 | +0.0000 | +0.1236 |
| C35 | -1050-04-23 11:37 | Mars East | — | 89.999992 | 944.49 | 0.001898 | +0.001899 | -0.51922 | -0.3091 | -14.2864 | -0.0878 | +0.0000 | +0.0977 |
| O36 | -1900-10-17 12:11 | Jupiter West | other | 90.000019 | 975.01 | 0.003436 | -0.003436 | -0.94151 | -3.0180 | -76.9306 | +0.0876 | +0.0000 | -0.0179 |
| C36 | -1050-06-05 13:49 | Jupiter West | — | 89.999999 | 942.82 | 0.003252 | -0.003253 | -0.86128 | -0.1490 | -4.1532 | +0.0907 | +0.0000 | -0.0209 |
| O37 | -1900-11-18 13:16 | Saturn Conj | other | 1.470572 | 976.95 | 0.294567 | -0.000018 | -0.90491 | -2.6745 | -70.9325 | +0.0005 | +0.0000 | -0.0001 |
| C37 | -1850-08-10 10:52 | Saturn Conj | — | 1.532774 | 957.44 | 0.275208 | +0.000002 | -0.85968 | -1.0139 | -28.3063 | -0.0000 | +0.0000 | +0.0000 |
| O38 | -1900-12-09 19:13 | Mercury Sup | other | 1.839005 | 975.21 | 0.078668 | -0.000004 | +0.67045 | -1.7276 | +61.8419 | -0.0001 | +0.0000 | +0.0003 |
| C38 | -1050-03-24 22:34 | Mercury Sup | — | 0.536745 | 950.23 | 0.206531 | +0.000027 | +1.17791 | +0.1001 | -2.0402 | +0.0006 | +0.0000 | -0.0018 |
| O39 | -1850-01-29 05:05 | Saturn Opp | other | 178.369688 | 963.58 | 0.000052 | +0.000000 | -1.07261 | -3.3973 | -76.0152 | +0.0000 | +0.0000 | +0.0000 |
| C39 | -1600-07-23 02:55 | Saturn Opp | — | 178.879291 | 951.82 | 0.000035 | +0.000000 | -1.04686 | +0.5863 | +13.4405 | +0.0000 | +0.0000 | +0.0000 |
| O40 | -1850-02-04 23:54 | Neptune Opp | other | 178.876825 | 961.57 | 0.000039 | +0.000000 | -1.01764 | -4.6567 | -109.8239 | -0.0000 | +0.0000 | +0.0000 |
| C40 | -1700-01-05 03:40 | Neptune Opp | — | 179.961622 | 970.59 | 0.000001 | +0.000000 | -1.03716 | +0.3636 | +8.4134 | +0.0000 | +0.0000 | +0.0000 |
| O41 | -1850-02-12 17:00 | Mercury Sup | other | 1.450772 | 959.21 | 0.082632 | +0.000001 | +1.03233 | -5.4926 | +127.6922 | +0.0000 | +0.0000 | -0.0000 |
| C41 | -1750-08-24 13:47 | Mercury Sup | — | 1.514249 | 961.37 | 0.089293 | -0.000003 | +0.76428 | -0.8572 | +26.9190 | -0.0001 | +0.0000 | +0.0002 |
| O42 | -1850-04-28 18:56 | Saturn East | other | 89.999963 | 942.87 | 0.003599 | +0.003600 | -0.91912 | -3.5585 | -92.9175 | -0.0940 | +0.0000 | +0.0106 |
| C42 | -1050-07-01 06:09 | Saturn East | — | 89.999999 | 945.83 | 0.003629 | +0.003633 | -0.92650 | -0.5190 | -13.4433 | -0.0941 | +0.0000 | +0.0100 |
| O43 | -1850-05-07 16:25 | Neptune East | other | 89.999983 | 942.32 | 0.003868 | +0.003869 | -0.94522 | -3.8959 | -98.9210 | -0.0983 | +0.0000 | +0.0033 |
| C43 | -1550-03-02 23:29 | Neptune East | — | 90.000018 | 954.72 | 0.003919 | +0.003921 | -0.97137 | +0.4470 | +11.0433 | -0.0969 | +0.0000 | +0.0033 |
| O44 | -1850-05-27 23:00 | Jupiter East | other | 89.999981 | 942.51 | 0.003308 | +0.003310 | -0.87389 | -4.6958 | -128.9633 | -0.0909 | +0.0000 | +0.0191 |
| C44 | -1550-09-20 13:05 | Jupiter East | — | 89.999991 | 968.46 | 0.003374 | +0.003374 | -0.91504 | +0.4713 | +12.3602 | -0.0885 | +0.0000 | +0.0194 |
| O45 | -1850-05-28 17:41 | Mercury Sup | other | 1.185556 | 942.56 | 0.091471 | +0.000006 | +1.19754 | -4.3095 | +86.3673 | +0.0001 | +0.0000 | -0.0004 |
| C45 | -1800-07-09 14:49 | Mercury Sup | — | 1.764740 | 948.88 | 0.066881 | +0.000003 | +1.02491 | -0.7270 | +17.0237 | +0.0002 | +0.0000 | -0.0002 |
| O46 | -1850-06-01 03:07 | Mars Conj | other | 0.631439 | 942.79 | 0.447755 | +0.000071 | -0.30714 | -4.4301 | -346.1647 | -0.0056 | +0.0000 | +0.0035 |
| C46 | 2075-03-09 06:53 | Mars Conj | — | 0.944676 | 966.37 | 0.289734 | -0.000005 | -0.21371 | -0.0244 | -2.7380 | +0.0006 | +0.0000 | -0.0004 |
| O47 | -1850-06-05 05:49 | Uranus West | other | 90.000004 | 943.13 | 0.003804 | -0.003804 | -0.94181 | -5.3688 | -136.8115 | +0.0969 | +0.0000 | -0.0051 |
| C47 | -1400-10-18 22:20 | Uranus West | — | 90.000008 | 974.31 | 0.003919 | -0.003919 | -1.00438 | +0.1156 | +2.7626 | +0.0936 | +0.0000 | -0.0052 |
| O48 | -1850-09-03 21:44 | Uranus Opp | other | 179.157777 | 964.74 | 0.000029 | +0.000000 | -1.03748 | -3.1983 | -73.9873 | +0.0000 | +0.0000 | +0.0000 |
| C48 | -1650-01-17 00:19 | Uranus Opp | — | 179.378122 | 967.58 | 0.000021 | +0.000000 | -1.04633 | +0.1801 | +4.1320 | +0.0000 | +0.0000 | +0.0000 |
| O49 | -1850-09-17 10:00 | Jupiter Conj | other | 1.277286 | 968.49 | 0.311711 | -0.000016 | -0.78383 | -3.0298 | -92.7685 | +0.0005 | +0.0000 | -0.0001 |
| C49 | -1600-10-15 13:03 | Jupiter Conj | — | 1.048541 | 974.20 | 0.381600 | -0.000043 | -0.79136 | -0.7500 | -22.7469 | +0.0013 | +0.0000 | -0.0003 |
| O50 | -1850-09-19 06:11 | Mercury Sup | other | 0.838276 | 968.98 | 0.173526 | -0.000011 | +0.63301 | -2.5236 | +95.6823 | -0.0004 | +0.0000 | +0.0009 |
| C50 | -1650-04-16 14:42 | Mercury Sup | disc | 0.154284 | 944.51 | 0.694856 | +0.000416 | +1.23690 | -0.2094 | +4.0636 | +0.0081 | +0.0000 | -0.0265 |
| O51 | -1850-09-30 12:12 | Venus Sup | other | 1.109860 | 971.70 | 0.180155 | -0.000012 | +0.24929 | -3.1892 | +307.0439 | -0.0011 | +0.0000 | +0.0016 |
| C51 | -1600-03-02 00:43 | Venus Sup | — | 1.373113 | 954.71 | 0.141788 | +0.000004 | +0.25906 | -0.1130 | +10.4652 | +0.0004 | +0.0000 | -0.0003 |
| O52 | -1800-04-28 10:46 | Venus Sup | near | 0.514673 | 942.85 | 0.369273 | +0.000068 | +0.27497 | -0.9566 | +83.4977 | +0.0060 | +0.0000 | -0.0084 |
| C52 | -1600-03-02 00:43 | Venus Sup | — | 1.373113 | 954.71 | 0.141788 | +0.000004 | +0.25906 | -0.1130 | +10.4652 | +0.0004 | +0.0000 | -0.0003 |
| O53 | -1800-05-28 04:24 | Neptune Opp | other | 178.574129 | 942.48 | 0.000048 | +0.000000 | -0.97859 | -2.4791 | -60.7992 | +0.0000 | +0.0000 | +0.0000 |
| C53 | -1750-09-19 12:22 | Neptune Opp | — | 177.950942 | 968.72 | 0.000071 | +0.000000 | -1.03340 | -0.9414 | -21.8636 | +0.0000 | +0.0000 | +0.0000 |
| O54 | -1800-12-06 06:48 | Jupiter Conj | disc | 0.045918 | 975.78 | 0.656499 | -0.001486 | -0.78737 | -2.4464 | -74.5684 | +0.0455 | -0.2220 | -0.1799 |
| C54 | -1150-09-26 12:02 | Jupiter Conj | — | 1.215856 | 969.00 | 0.327619 | -0.000018 | -0.78418 | +0.1814 | +5.5525 | +0.0005 | +0.0000 | -0.0001 |
| O55 | -1750-01-06 15:17 | Mars East | other | 89.999996 | 970.06 | 0.002013 | +0.002013 | -0.52557 | -1.7022 | -77.7324 | -0.0919 | +0.0000 | +0.0962 |
| C55 | -1050-04-23 11:37 | Mars East | — | 89.999992 | 944.49 | 0.001898 | +0.001899 | -0.51922 | -0.3091 | -14.2864 | -0.0878 | +0.0000 | +0.0977 |
| O56 | -1750-01-29 19:43 | Jupiter Conj | other | 1.003662 | 963.69 | 0.389537 | -0.000006 | -0.75457 | -3.0861 | -98.1588 | +0.0002 | +0.0000 | -0.0000 |
| C56 | -1900-06-29 01:27 | Jupiter Conj | near | 0.397080 | 946.79 | 0.975052 | +0.000237 | -0.74061 | -0.6869 | -22.2587 | -0.0077 | +0.0000 | +0.0015 |
| O57 | -1750-03-18 15:38 | Saturn West | other | 89.999983 | 950.02 | 0.003642 | -0.003642 | -0.93460 | -2.4026 | -61.6983 | +0.0935 | +0.0000 | -0.0100 |
| C57 | -1650-08-29 21:29 | Saturn West | — | 89.999975 | 962.70 | 0.003654 | -0.003655 | -0.95646 | +0.5500 | +13.8000 | +0.0917 | +0.0000 | -0.0108 |
| O58 | -1750-05-07 22:26 | Uranus Conj | near | 0.319161 | 942.41 | 1.365197 | +0.000265 | -0.89247 | -3.8428 | -103.3387 | -0.0071 | +0.0000 | +0.0004 |
| C58 | -1400-07-15 21:13 | Uranus Conj | near | 0.505413 | 949.53 | 0.866536 | +0.000101 | -0.90364 | +0.8616 | +22.8823 | -0.0027 | +0.0000 | +0.0001 |
| O59 | -1750-05-26 01:29 | Jupiter West | other | 90.000011 | 942.37 | 0.003252 | -0.003253 | -0.86136 | -3.7462 | -104.3814 | +0.0907 | +0.0000 | -0.0208 |
| C59 | -1550-03-25 17:54 | Jupiter West | — | 90.000002 | 948.82 | 0.003297 | -0.003297 | -0.87526 | +0.2579 | +7.0725 | +0.0904 | +0.0000 | -0.0200 |
| O60 | -1750-06-17 17:53 | Saturn Opp | other | 179.412266 | 944.51 | 0.000018 | +0.000000 | -1.03034 | -4.8762 | -113.5811 | +0.0000 | +0.0000 | +0.0000 |
| C60 | -1300-10-06 04:32 | Saturn Opp | — | 177.107562 | 971.73 | 0.000093 | +0.000000 | -1.09335 | +1.0334 | +22.6836 | +0.0000 | +0.0000 | +0.0000 |
| O61 | -1750-06-21 00:01 | Neptune West | other | 90.000007 | 945.01 | 0.003877 | -0.003879 | -0.95089 | -2.3825 | -60.1337 | +0.0979 | +0.0000 | -0.0034 |
| C61 | -1950-03-29 20:19 | Neptune West | — | 89.999988 | 947.06 | 0.003887 | -0.003886 | -0.95383 | +0.0710 | +1.7865 | +0.0978 | +0.0000 | -0.0033 |
| O62 | -1750-09-10 13:39 | Mars Conj | other | 0.869583 | 966.31 | 0.331335 | -0.000013 | -0.31234 | -1.1196 | -86.0333 | +0.0010 | +0.0000 | -0.0005 |
| C62 | 2100-10-11 06:59 | Mars Conj | — | 0.612151 | 960.48 | 0.472993 | -0.000052 | -0.32869 | -0.2414 | -17.6255 | +0.0038 | +0.0000 | -0.0024 |
| O63 | -1700-03-23 03:49 | Uranus West | other | 90.000007 | 948.98 | 0.003828 | -0.003828 | -0.95247 | +2.8066 | +70.7195 | +0.0965 | +0.0000 | -0.0050 |
| C63 | -1750-08-13 22:01 | Uranus West | — | 89.999995 | 958.17 | 0.003859 | -0.003858 | -0.97238 | -1.0831 | -26.7333 | +0.0952 | +0.0000 | -0.0052 |
| O64 | -1700-03-28 01:41 | Venus Inf | other | 6.577203 | 947.87 | 0.000093 | +0.000000 | -1.59878 | +5.3867 | +80.8629 | +0.0000 | +0.0000 | +0.0001 |
| C64 | -1400-10-14 23:39 | Venus Inf | — | 5.493079 | 973.64 | 0.000073 | -0.000000 | -1.62072 | +0.5199 | +7.6984 | +0.0000 | +0.0000 | -0.0001 |
| O65 | -1700-04-04 06:24 | Neptune East | other | 90.000000 | 946.38 | 0.003885 | +0.003885 | -0.95415 | +2.8461 | +71.5894 | -0.0977 | +0.0000 | +0.0034 |
| C65 | -1050-03-18 15:42 | Neptune East | — | 90.000005 | 951.83 | 0.003907 | +0.003908 | -0.96523 | -0.4892 | -12.1634 | -0.0972 | +0.0000 | +0.0033 |
| O66 | -1700-07-10 03:56 | Neptune Conj | disc | 0.003528 | 948.81 | 0.042588 | +0.000646 | -0.93032 | -3.9134 | -100.9559 | -0.0167 | +0.0841 | +0.0809 |
| C66 | -1050-06-23 09:27 | Neptune Conj | — | 0.626844 | 944.56 | 0.709205 | +0.000122 | -0.91896 | -0.4966 | -12.9689 | -0.0032 | +0.0000 | +0.0001 |
| O67 | -1650-08-01 17:46 | Venus Sup | other | 1.305665 | 954.42 | 0.148164 | +0.000006 | +0.27149 | +1.2649 | -111.8125 | +0.0005 | +0.0000 | -0.0008 |
| C67 | -1600-03-02 00:43 | Venus Sup | — | 1.373113 | 954.71 | 0.141788 | +0.000004 | +0.25906 | -0.1130 | +10.4652 | +0.0004 | +0.0000 | -0.0003 |
| O68 | -1650-12-08 21:24 | Mercury Sup | other | 1.806309 | 975.61 | 0.080722 | -0.000004 | +0.65474 | +2.1779 | -79.8343 | -0.0001 | +0.0000 | +0.0003 |
| C68 | -1600-05-27 11:48 | Mercury Sup | — | 1.149401 | 942.46 | 0.094048 | +0.000005 | +1.20487 | -0.4576 | +9.1143 | +0.0001 | +0.0000 | -0.0003 |
| O69 | -1600-09-17 07:49 | Mercury Sup | other | 0.919166 | 967.96 | 0.156933 | -0.000017 | +0.64722 | -1.8607 | +68.9974 | -0.0006 | +0.0000 | +0.0014 |
| C69 | -1350-02-10 22:01 | Mercury Sup | — | 1.544010 | 961.18 | 0.078984 | -0.000002 | +1.00082 | +1.2061 | -28.9237 | -0.0000 | +0.0000 | +0.0001 |
| O70 | -1550-07-08 05:33 | Saturn East | other | 90.000006 | 947.97 | 0.003641 | +0.003645 | -0.93119 | +2.3399 | +60.3062 | -0.0940 | +0.0000 | +0.0099 |
| C70 | -1700-06-03 14:57 | Saturn East | — | 89.999988 | 942.93 | 0.003612 | +0.003616 | -0.92125 | -0.4273 | -11.1315 | -0.0942 | +0.0000 | +0.0102 |
| O71 | -1550-09-06 14:00 | Mars East | other | 89.999942 | 964.65 | 0.001668 | +0.001670 | -0.33768 | +2.0735 | +147.3727 | -0.1187 | +0.0000 | +0.1727 |
| C71 | -1050-04-23 11:37 | Mars East | — | 89.999992 | 944.49 | 0.001898 | +0.001899 | -0.51922 | -0.3091 | -14.2864 | -0.0878 | +0.0000 | +0.0977 |
| O72 | -1550-09-10 15:10 | Neptune West | other | 89.999977 | 965.82 | 0.003966 | -0.003966 | -0.99289 | +2.5722 | +62.1751 | +0.0959 | +0.0000 | -0.0032 |
| C72 | -1400-08-08 17:47 | Neptune West | — | 89.999988 | 955.90 | 0.003923 | -0.003925 | -0.97282 | +0.6940 | +17.1214 | +0.0968 | +0.0000 | -0.0033 |
| O73 | -1550-12-06 21:52 | Neptune Opp | other | 178.886751 | 975.97 | 0.000039 | +0.000000 | -1.04795 | +3.5877 | +82.1645 | +0.0000 | +0.0000 | +0.0000 |
| C73 | -1600-08-17 15:47 | Neptune Opp | — | 178.687118 | 959.08 | 0.000045 | +0.000000 | -1.01268 | -0.9897 | -23.4549 | +0.0000 | +0.0000 | +0.0000 |
| O74 | -1500-06-28 02:55 | Saturn Conj | disc | 0.059878 | 946.01 | 0.774080 | +0.001216 | -0.83296 | -2.0856 | -60.0913 | -0.0352 | +0.1778 | +0.1570 |
| C74 | -1750-12-20 22:34 | Saturn Conj | disc | 0.244082 | 973.68 | 1.767998 | -0.000620 | -0.89660 | +0.2214 | +5.9271 | +0.0166 | +0.0000 | -0.0017 |
| O75 | -1500-07-25 22:00 | Mars Conj | other | 1.168932 | 952.30 | 0.246311 | +0.000013 | -0.32798 | +1.9624 | +143.5943 | -0.0009 | +0.0000 | +0.0006 |
| C75 | 2079-07-05 01:21 | Mars Conj | — | 0.903689 | 943.47 | 0.310363 | +0.000025 | -0.29261 | -0.1166 | -9.5616 | -0.0020 | +0.0000 | +0.0013 |
| O76 | -1500-08-06 02:48 | Uranus West | other | 89.999996 | 955.36 | 0.003849 | -0.003848 | -0.96655 | +2.5631 | +63.6423 | +0.0956 | +0.0000 | -0.0051 |
| C76 | -1650-10-27 09:31 | Uranus West | — | 90.000009 | 975.82 | 0.003925 | -0.003924 | -1.00687 | +0.8103 | +19.3133 | +0.0936 | +0.0000 | -0.0052 |
| O77 | -1500-08-22 21:52 | Mercury Sup | other | 1.551763 | 960.32 | 0.086276 | -0.000000 | +0.78214 | +2.7662 | -84.8805 | +0.0000 | +0.0000 | +0.0000 |
| C77 | -1500-05-06 10:00 | Mercury Sup | — | 0.662645 | 942.65 | 0.160848 | +0.000020 | +1.23888 | -1.5207 | +29.4590 | +0.0004 | +0.0000 | -0.0013 |
| O78 | -1500-09-25 16:51 | Jupiter Opp | other | 178.185712 | 969.80 | 0.000052 | +0.000000 | -1.14282 | +3.0304 | +63.6402 | +0.0000 | +0.0000 | +0.0000 |
| C78 | -1750-08-23 09:46 | Jupiter Opp | — | 178.207232 | 961.02 | 0.000051 | +0.000000 | -1.12367 | +0.8864 | +18.9326 | +0.0000 | +0.0000 | +0.0000 |
| O79 | -1500-09-26 20:21 | Neptune Conj | other | 1.969035 | 970.08 | 0.232076 | -0.000012 | -0.96984 | +3.1452 | +77.8315 | +0.0003 | +0.0000 | +0.0000 |
| C79 | -1400-05-04 06:38 | Neptune Conj | — | 1.815435 | 942.89 | 0.244303 | +0.000012 | -0.91455 | +0.5720 | +15.0097 | -0.0003 | +0.0000 | +0.0000 |
| O80 | -1500-11-13 00:15 | Venus Sup | disc | 0.178409 | 976.78 | 1.135741 | -0.000616 | +0.23778 | +3.1063 | -313.5389 | -0.0623 | +0.0000 | +0.0837 |
| C80 | -1600-03-02 00:43 | Venus Sup | — | 1.373113 | 954.71 | 0.141788 | +0.000004 | +0.25906 | -0.1130 | +10.4652 | +0.0004 | +0.0000 | -0.0003 |
| O81 | -1500-12-19 10:24 | Jupiter East | other | 89.999996 | 974.18 | 0.003392 | +0.003393 | -0.92866 | +3.5156 | +90.8567 | -0.0877 | +0.0000 | +0.0193 |
| C81 | -1750-11-16 21:44 | Jupiter East | — | 89.999982 | 976.95 | 0.003398 | +0.003399 | -0.93201 | +0.6365 | +16.3910 | -0.0875 | +0.0000 | +0.0193 |
| O82 | -1500-12-26 15:04 | Neptune West | other | 89.999998 | 972.89 | 0.003997 | -0.004000 | -1.00696 | +2.5369 | +60.4648 | +0.0954 | +0.0000 | -0.0031 |
| C82 | -1600-05-17 15:18 | Neptune West | — | 90.000008 | 942.20 | 0.003865 | -0.003866 | -0.94476 | +0.2752 | +6.9914 | +0.0982 | +0.0000 | -0.0034 |
| O83 | -1450-02-16 18:04 | Saturn Conj | other | 1.843653 | 959.21 | 0.228465 | -0.000001 | -0.85743 | +2.3330 | +65.3029 | +0.0000 | +0.0000 | +0.0000 |
| C83 | -1800-04-03 18:52 | Saturn Conj | — | 2.323756 | 946.21 | 0.177885 | +0.000006 | -0.82756 | +0.3837 | +11.1284 | -0.0002 | +0.0000 | +0.0000 |
| O84 | -1450-03-16 22:44 | Uranus West | other | 90.000003 | 951.24 | 0.003836 | -0.003836 | -0.95696 | +4.1662 | +104.4862 | +0.0962 | +0.0000 | -0.0051 |
| C84 | -1550-01-05 09:46 | Uranus West | — | 90.000000 | 970.74 | 0.003908 | -0.003908 | -0.99633 | +0.6492 | +15.6370 | +0.0941 | +0.0000 | -0.0051 |
| O85 | -1450-04-14 12:46 | Neptune West | other | 90.000002 | 945.19 | 0.003878 | -0.003878 | -0.95023 | +3.5822 | +90.4759 | +0.0979 | +0.0000 | -0.0034 |
| C85 | -1050-09-25 22:40 | Neptune West | — | 89.999993 | 968.56 | 0.003978 | -0.003977 | -0.99884 | +0.1922 | +4.6172 | +0.0956 | +0.0000 | -0.0032 |
| O86 | -1450-06-06 14:33 | Venus Sup | near | 0.354587 | 943.01 | 0.535348 | +0.000129 | +0.27836 | +1.5547 | -134.0448 | +0.0111 | +0.0000 | -0.0158 |
| C86 | -1600-03-02 00:43 | Venus Sup | — | 1.373113 | 954.71 | 0.141788 | +0.000004 | +0.25906 | -0.1130 | +10.4652 | +0.0004 | +0.0000 | -0.0003 |
| O87 | -1450-07-16 08:28 | Neptune Opp | other | 179.820067 | 949.65 | 0.000006 | +0.000000 | -0.99274 | +2.5248 | +61.0377 | +0.0000 | +0.0000 | +0.0000 |
| C87 | -1500-03-23 18:15 | Neptune Opp | — | 177.906885 | 949.31 | 0.000071 | +0.000000 | -0.99266 | -0.6785 | -16.4056 | +0.0000 | +0.0000 | +0.0000 |
| O88 | -1450-07-18 06:07 | Mars West | other | 89.999999 | 950.10 | 0.001680 | -0.001682 | -0.43177 | +1.7494 | +97.2395 | +0.0934 | +0.0000 | -0.1308 |
| C88 | -1600-12-06 13:41 | Mars West | — | 90.000007 | 975.82 | 0.002079 | -0.002081 | -0.55385 | +0.3683 | +15.9576 | +0.0902 | +0.0000 | -0.0895 |
| O89 | -1450-08-29 13:00 | Saturn Opp | other | 177.510986 | 961.95 | 0.000079 | +0.000000 | -1.07160 | +2.9883 | +66.9270 | +0.0000 | +0.0000 | +0.0000 |
| C89 | -1900-05-14 10:18 | Saturn Opp | — | 177.993737 | 942.16 | 0.000063 | +0.000000 | -1.02355 | +0.3088 | +7.2407 | +0.0000 | +0.0000 | +0.0000 |
| O90 | -1450-09-15 11:15 | Uranus East | other | 89.999997 | 966.87 | 0.003904 | +0.003904 | -0.98889 | +3.3705 | +81.8010 | -0.0948 | +0.0000 | +0.0049 |
| C90 | -1600-11-23 06:22 | Uranus East | — | 89.999995 | 976.84 | 0.003949 | +0.003950 | -1.01103 | +0.0779 | +1.8490 | -0.0938 | +0.0000 | +0.0047 |
| O91 | -1450-09-27 02:08 | Jupiter West | other | 90.000002 | 969.84 | 0.003405 | -0.003404 | -0.93006 | +3.7080 | +95.6824 | +0.0878 | +0.0000 | -0.0184 |
| C91 | -1100-03-02 08:45 | Jupiter West | — | 89.999997 | 956.03 | 0.003339 | -0.003339 | -0.89232 | +0.9024 | +24.2702 | +0.0898 | +0.0000 | -0.0193 |
| O92 | -1450-10-13 17:45 | Mercury Sup | disc | 0.004889 | 973.49 | 0.182364 | -0.003446 | +0.57489 | +2.7450 | -114.5973 | -0.1453 | +0.6840 | +0.1302 |
| C92 | -1950-03-06 14:19 | Mercury Sup | — | 0.917743 | 952.61 | 0.123371 | +0.000008 | +1.13808 | -0.5895 | +12.4312 | +0.0001 | +0.0000 | -0.0005 |
| O93 | -1450-10-13 19:27 | Neptune East | other | 89.999998 | 973.50 | 0.003999 | +0.004000 | -1.00814 | +2.7659 | +65.8464 | -0.0952 | +0.0000 | +0.0032 |
| C93 | -1600-11-13 14:35 | Neptune East | — | 89.999993 | 976.93 | 0.004013 | +0.004015 | -1.01588 | +0.4701 | +11.1067 | -0.0948 | +0.0000 | +0.0032 |
| O94 | -1450-11-23 12:14 | Saturn East | other | 89.999987 | 976.79 | 0.003725 | +0.003728 | -0.98656 | +2.9391 | +71.4985 | -0.0907 | +0.0000 | +0.0103 |
| C94 | -1100-10-11 03:23 | Saturn East | — | 89.999995 | 972.33 | 0.003729 | +0.003730 | -0.97902 | +0.7955 | +19.5001 | -0.0914 | +0.0000 | +0.0098 |
| O95 | -1450-12-16 20:25 | Uranus Conj | disc | 0.210280 | 974.75 | 2.154080 | -0.000996 | -0.96133 | +4.9171 | +122.7568 | +0.0249 | +0.0000 | -0.0012 |
| C95 | -1500-04-29 21:29 | Uranus Conj | near | 0.394600 | 943.15 | 1.105206 | +0.000263 | -0.89420 | -0.5837 | -15.6654 | -0.0071 | +0.0000 | +0.0004 |
| O96 | -1450-12-20 13:13 | Jupiter Opp | other | 179.651346 | 974.14 | 0.000010 | +0.000000 | -1.15020 | +3.8132 | +79.5651 | +0.0000 | +0.0000 | +0.0000 |
| C96 | -1650-01-08 07:01 | Jupiter Opp | — | 179.053977 | 969.85 | 0.000028 | +0.000000 | -1.13912 | -0.7426 | -15.6456 | +0.0000 | +0.0000 | +0.0000 |
| O97 | -1400-01-09 11:08 | Uranus Opp | other | 179.462997 | 970.20 | 0.000018 | +0.000000 | -1.05151 | +2.7101 | +61.8568 | +0.0000 | +0.0000 | +0.0000 |
| C97 | -1750-11-09 09:08 | Uranus Opp | — | 179.675283 | 976.84 | 0.000011 | +0.000000 | -1.06508 | -0.8613 | -19.4084 | +0.0000 | +0.0000 | +0.0000 |
| O98 | -1400-03-01 17:01 | Mars East | other | 89.999962 | 955.38 | 0.002014 | +0.002016 | -0.55244 | +2.5676 | +111.5443 | -0.0875 | +0.0000 | +0.0889 |
| C98 | -1050-04-23 11:37 | Mars East | — | 89.999992 | 944.49 | 0.001898 | +0.001899 | -0.51922 | -0.3091 | -14.2864 | -0.0878 | +0.0000 | +0.0977 |
| O99 | -1400-04-07 23:58 | Uranus East | other | 89.999993 | 946.33 | 0.003801 | +0.003802 | -0.94668 | +2.9391 | +74.5109 | -0.0964 | +0.0000 | +0.0055 |
| C99 | -1700-09-21 08:48 | Uranus East | — | 89.999993 | 969.24 | 0.003915 | +0.003915 | -0.99414 | -1.1297 | -27.2731 | -0.0945 | +0.0000 | +0.0048 |
| O100 | -1400-07-30 07:18 | Mercury Sup | other | 1.790365 | 953.27 | 0.069319 | +0.000003 | +0.92625 | +2.6857 | -69.5884 | +0.0001 | +0.0000 | -0.0002 |
| C100 | -1450-06-17 12:38 | Mercury Sup | — | 1.504796 | 944.23 | 0.073962 | +0.000003 | +1.14348 | +0.1216 | -2.5523 | +0.0001 | +0.0000 | -0.0002 |
| O101 | -1400-11-14 21:32 | Saturn Conj | other | 1.602118 | 976.77 | 0.270465 | -0.000014 | -0.90538 | +3.0890 | +81.8840 | +0.0004 | +0.0000 | -0.0000 |
| C101 | -1600-01-12 09:54 | Saturn Conj | — | 0.663294 | 968.98 | 0.644596 | -0.000103 | -0.88287 | -0.0318 | -0.8642 | +0.0028 | +0.0000 | -0.0003 |
| O102 | -1400-11-22 05:31 | Mars Conj | near | 0.478458 | 976.81 | 0.587414 | -0.000119 | -0.24931 | +3.1129 | +299.6682 | +0.0115 | +0.0000 | -0.0080 |
| C102 | 1959-10-30 01:47 | Mars Conj | disc | 0.263058 | 965.92 | 1.098871 | -0.000122 | -0.31778 | -0.2370 | -17.8974 | +0.0092 | +0.0000 | -0.0058 |
| O103 | -1400-12-06 22:49 | Mercury Sup | other | 1.767721 | 975.92 | 0.083091 | -0.000005 | +0.63985 | +3.2309 | -121.1875 | -0.0002 | +0.0000 | +0.0005 |
| C103 | -1350-05-27 06:02 | Mercury Sup | — | 1.112878 | 942.40 | 0.096857 | +0.000005 | +1.21154 | +1.1943 | -23.6577 | +0.0001 | +0.0000 | -0.0004 |
| O104 | -1400-12-12 17:27 | Jupiter West | other | 90.000005 | 975.24 | 0.003446 | -0.003447 | -0.94095 | +2.5359 | +64.6812 | +0.0879 | +0.0000 | -0.0177 |
| C104 | -1550-03-25 17:54 | Jupiter West | — | 90.000002 | 948.82 | 0.003297 | -0.003297 | -0.87526 | +0.2579 | +7.0725 | +0.0904 | +0.0000 | -0.0200 |
| O105 | -1350-01-18 22:01 | Mars Conj | other | 1.092465 | 967.79 | 0.251481 | -0.000021 | -0.21865 | +3.1497 | +345.7369 | +0.0023 | +0.0000 | -0.0016 |
| C105 | 2028-03-21 02:37 | Mars Conj | — | 0.810923 | 962.92 | 0.336680 | -0.000012 | -0.21447 | -0.1166 | -13.0430 | +0.0014 | +0.0000 | -0.0010 |
| O106 | -1350-01-24 05:32 | Saturn Opp | other | 178.619251 | 966.37 | 0.000044 | +0.000000 | -1.07912 | +3.6173 | +80.4497 | +0.0000 | +0.0000 | +0.0000 |
| C106 | -1400-05-10 04:29 | Saturn Opp | — | 177.853133 | 942.53 | 0.000067 | +0.000000 | -1.02427 | +1.2069 | +28.2793 | -0.0000 | +0.0000 | +0.0000 |
| O107 | -1350-01-29 22:22 | Jupiter West | other | 89.999991 | 964.74 | 0.003389 | -0.003390 | -0.91328 | +2.5356 | +66.6327 | +0.0891 | +0.0000 | -0.0185 |
| C107 | -1500-06-29 22:43 | Jupiter West | — | 90.000003 | 946.35 | 0.003271 | -0.003271 | -0.87127 | +0.5553 | +15.2961 | +0.0901 | +0.0000 | -0.0205 |
| O108 | -1350-02-20 08:04 | Neptune Opp | other | 178.502389 | 958.42 | 0.000051 | +0.000000 | -1.01101 | +3.6752 | +87.2457 | +0.0000 | +0.0000 | +0.0000 |
| C108 | -1100-09-02 03:18 | Neptune Opp | — | 178.352885 | 962.14 | 0.000057 | +0.000000 | -1.01969 | +0.4241 | +9.9813 | -0.0000 | +0.0000 | +0.0000 |
| O109 | -1350-04-23 08:06 | Saturn East | other | 89.999983 | 944.08 | 0.003599 | +0.003600 | -0.92099 | +4.8102 | +125.3494 | -0.0938 | +0.0000 | +0.0107 |
| C109 | -1900-08-12 19:56 | Saturn East | — | 90.000031 | 958.51 | 0.003685 | +0.003687 | -0.95224 | +0.2556 | +6.4429 | -0.0929 | +0.0000 | +0.0097 |
| O110 | -1350-04-28 17:24 | Jupiter Opp | other | 178.761003 | 943.45 | 0.000035 | +0.000000 | -1.08048 | +3.2754 | +72.7552 | +0.0000 | +0.0000 | +0.0000 |
| C110 | -1750-08-23 09:46 | Jupiter Opp | — | 178.207232 | 961.02 | 0.000051 | +0.000000 | -1.12367 | +0.8864 | +18.9326 | +0.0000 | +0.0000 | +0.0000 |
| O111 | -1350-05-07 12:25 | Venus Inf | other | 2.030517 | 942.68 | 0.000028 | +0.000000 | -1.57870 | +4.1697 | +63.3894 | +0.0000 | +0.0000 | +0.0001 |
| C111 | -1500-01-29 17:47 | Venus Inf | — | 8.158962 | 964.55 | 0.000113 | -0.000000 | -1.63132 | -1.1420 | -16.8010 | +0.0000 | +0.0000 | -0.0000 |
| O112 | -1350-05-23 02:16 | Uranus West | other | 90.000004 | 942.33 | 0.003802 | -0.003802 | -0.93984 | +3.3962 | +86.7264 | +0.0971 | +0.0000 | -0.0050 |
| C112 | -1950-03-30 04:35 | Uranus West | — | 90.000011 | 946.99 | 0.003820 | -0.003820 | -0.94864 | +0.1252 | +3.1663 | +0.0966 | +0.0000 | -0.0050 |
| O113 | -1350-07-27 21:23 | Jupiter East | other | 90.000007 | 952.31 | 0.003331 | +0.003332 | -0.88784 | +3.9826 | +107.6573 | -0.0901 | +0.0000 | +0.0192 |
| C113 | -1700-01-10 22:31 | Jupiter East | — | 90.000002 | 969.14 | 0.003379 | +0.003380 | -0.92201 | -0.0561 | -1.4599 | -0.0880 | +0.0000 | +0.0192 |
| O114 | -1350-08-22 11:28 | Uranus Opp | other | 179.184256 | 959.65 | 0.000028 | +0.000000 | -1.02619 | +3.6373 | +85.0663 | +0.0000 | +0.0000 | +0.0000 |
| C114 | -1450-06-17 03:08 | Uranus Opp | — | 179.796232 | 944.18 | 0.000007 | +0.000000 | -0.99438 | +0.5502 | +13.2783 | +0.0000 | +0.0000 | +0.0000 |
| O115 | -1350-08-27 06:04 | Neptune Conj | other | 1.429843 | 961.04 | 0.316529 | -0.000005 | -0.95189 | +2.4221 | +61.0675 | +0.0001 | +0.0000 | +0.0000 |
| C115 | -1650-10-27 22:57 | Neptune Conj | — | 1.927420 | 975.88 | 0.238542 | -0.000013 | -0.98195 | -0.2559 | -6.2541 | +0.0003 | +0.0000 | +0.0000 |
| O116 | -1350-10-28 08:42 | Mars West | other | 90.000012 | 975.51 | 0.002087 | -0.002088 | -0.59065 | +2.1953 | +89.2028 | +0.0849 | +0.0000 | -0.0835 |
| C116 | -1700-09-08 05:24 | Mars West | — | 90.000000 | 965.67 | 0.001939 | -0.001939 | -0.55388 | -0.5448 | -23.6049 | +0.0840 | +0.0000 | -0.0936 |
| O117 | -1350-11-12 07:52 | Saturn West | other | 90.000011 | 976.75 | 0.003739 | -0.003740 | -0.98842 | +3.9156 | +95.0746 | +0.0908 | +0.0000 | -0.0099 |
| C117 | -1450-05-31 17:24 | Saturn West | — | 90.000009 | 942.59 | 0.003582 | -0.003585 | -0.91640 | +0.7201 | +18.8591 | +0.0939 | +0.0000 | -0.0110 |
| O118 | -1350-11-14 17:36 | Jupiter Conj | other | 0.549454 | 976.83 | 0.728441 | -0.000146 | -0.79125 | +3.8533 | +116.8756 | +0.0044 | +0.0000 | -0.0008 |
| C118 | -1450-06-06 10:07 | Jupiter Conj | disc | 0.110759 | 942.99 | 1.534307 | +0.001193 | -0.73188 | +0.6343 | +20.7993 | -0.0393 | +0.0494 | +0.0664 |
| O119 | -1350-11-17 20:42 | Uranus East | other | 89.999996 | 976.89 | 0.003949 | +0.003950 | -1.01094 | +3.6601 | +86.8929 | -0.0938 | +0.0000 | +0.0047 |
| C119 | -1100-11-11 11:38 | Uranus East | — | 90.000001 | 976.53 | 0.003948 | +0.003949 | -1.01002 | +1.1106 | +26.3907 | -0.0938 | +0.0000 | +0.0047 |
| O120 | -1350-11-26 15:53 | Neptune West | other | 89.999999 | 976.71 | 0.004013 | -0.004014 | -1.01576 | +2.8568 | +67.4986 | +0.0948 | +0.0000 | -0.0031 |
| C120 | -1900-07-24 00:20 | Neptune West | — | 89.999985 | 952.75 | 0.003910 | -0.003912 | -0.96677 | +0.1608 | +3.9915 | +0.0971 | +0.0000 | -0.0033 |
| O121 | -1300-06-13 19:39 | Mars East | other | 90.000000 | 943.67 | 0.001713 | +0.001713 | -0.43268 | +1.3477 | +74.7539 | -0.0950 | +0.0000 | +0.1272 |
| C121 | -1050-04-23 11:37 | Mars East | — | 89.999992 | 944.49 | 0.001898 | +0.001899 | -0.51922 | -0.3091 | -14.2864 | -0.0878 | +0.0000 | +0.0977 |
| O122 | -1300-06-27 14:32 | Uranus East | other | 90.000002 | 945.58 | 0.003801 | +0.003801 | -0.94477 | +2.4744 | +62.8577 | -0.0966 | +0.0000 | +0.0054 |
| C122 | -1800-07-13 13:44 | Uranus East | — | 90.000001 | 949.83 | 0.003822 | +0.003822 | -0.95279 | -0.4929 | -12.4153 | -0.0963 | +0.0000 | +0.0053 |
| O123 | -1300-07-10 03:35 | Saturn West | other | 90.000004 | 948.04 | 0.003593 | -0.003597 | -0.92555 | +2.9586 | +76.7173 | +0.0933 | +0.0000 | -0.0112 |
| C123 | -1900-02-14 01:38 | Saturn West | — | 89.999955 | 958.86 | 0.003687 | -0.003688 | -0.95298 | -0.4573 | -11.5175 | +0.0929 | +0.0000 | -0.0096 |
| O124 | -1300-07-28 20:15 | Jupiter Opp | other | 178.671923 | 952.55 | 0.000037 | +0.000000 | -1.10425 | +3.0619 | +66.5488 | +0.0000 | +0.0000 | +0.0000 |
| C124 | -1650-01-08 07:01 | Jupiter Opp | — | 179.053977 | 969.85 | 0.000028 | +0.000000 | -1.13912 | -0.7426 | -15.6456 | +0.0000 | +0.0000 | +0.0000 |
| O125 | -1300-09-10 21:25 | Venus Sup | other | 1.339859 | 965.28 | 0.147368 | -0.000006 | +0.25853 | +2.2549 | -209.3286 | -0.0006 | +0.0000 | +0.0007 |
| C125 | -1600-03-02 00:43 | Venus Sup | — | 1.373113 | 954.71 | 0.141788 | +0.000004 | +0.25906 | -0.1130 | +10.4652 | +0.0004 | +0.0000 | -0.0003 |
| O126 | -1300-11-09 03:19 | Mercury Sup | other | 0.998948 | 976.52 | 0.152678 | -0.000015 | +0.56023 | +1.8258 | -78.2173 | -0.0007 | +0.0000 | +0.0013 |
| C126 | -1800-03-26 17:15 | Mercury Sup | near | 0.383741 | 947.88 | 0.284809 | +0.000063 | +1.20168 | +1.3995 | -27.9512 | +0.0012 | +0.0000 | -0.0040 |
| O127 | -1300-12-11 23:13 | Neptune Conj | other | 0.886131 | 975.46 | 0.518647 | -0.000055 | -0.98138 | +3.1639 | +77.3743 | +0.0014 | +0.0000 | -0.0000 |
| C127 | -1750-03-16 02:52 | Neptune Conj | — | 1.901853 | 950.67 | 0.235181 | +0.000003 | -0.93060 | -0.9214 | -23.7630 | -0.0001 | +0.0000 | +0.0000 |
| O128 | -1250-01-17 01:41 | Uranus East | other | 90.000000 | 968.48 | 0.003907 | +0.003908 | -0.99434 | +3.3635 | +81.1834 | -0.0943 | +0.0000 | +0.0049 |
| C128 | -1900-04-24 23:39 | Uranus East | — | 89.999983 | 943.06 | 0.003786 | +0.003787 | -0.94034 | -0.5071 | -12.9421 | -0.0967 | +0.0000 | +0.0056 |
| O129 | -1250-01-18 20:50 | Mercury Sup | other | 1.912006 | 968.01 | 0.068585 | -0.000003 | +0.86218 | +4.9824 | -138.6940 | -0.0001 | +0.0000 | +0.0002 |
| C129 | -1900-08-01 06:26 | Mercury Sup | — | 1.777560 | 955.08 | 0.071126 | +0.000002 | +0.89118 | -0.6620 | +17.8274 | +0.0001 | +0.0000 | -0.0001 |
| O130 | -1250-03-03 09:27 | Mercury Inf | other | 3.102148 | 955.49 | 0.000154 | +0.000000 | -1.73920 | +4.9812 | +68.7373 | +0.0000 | +0.0000 | +0.0000 |
| C130 | -2000-03-06 17:44 | Mercury Inf | — | 2.739365 | 952.32 | 0.000129 | +0.000000 | -1.67474 | -1.4127 | -20.2452 | +0.0000 | +0.0000 | +0.0001 |
| O131 | -1250-03-13 00:51 | Saturn West | other | 89.999990 | 952.76 | 0.003658 | -0.003658 | -0.94083 | +4.3121 | +109.9986 | +0.0933 | +0.0000 | -0.0098 |
| C131 | -1800-07-17 23:33 | Saturn West | — | 89.999990 | 950.93 | 0.003603 | -0.003607 | -0.93136 | -0.5893 | -15.1848 | +0.0930 | +0.0000 | -0.0111 |
| O132 | -1250-03-31 22:59 | Neptune Conj | other | 1.979284 | 948.18 | 0.225364 | +0.000011 | -0.92508 | +4.0574 | +105.2646 | -0.0003 | +0.0000 | +0.0000 |
| C132 | -1800-11-27 00:50 | Neptune Conj | — | 1.304731 | 976.59 | 0.352644 | -0.000023 | -0.98387 | -0.9753 | -23.7898 | +0.0006 | +0.0000 | +0.0000 |
| O133 | -1250-04-09 21:28 | Jupiter Conj | other | 1.075615 | 946.34 | 0.356361 | +0.000026 | -0.72537 | +4.3984 | +145.5288 | -0.0009 | +0.0000 | +0.0002 |
| C133 | -1950-03-31 04:03 | Jupiter Conj | — | 1.178526 | 946.79 | 0.325291 | +0.000025 | -0.72503 | -0.4920 | -16.2859 | -0.0008 | +0.0000 | +0.0002 |
| O134 | -1250-04-11 15:53 | Venus Sup | other | 0.875714 | 946.01 | 0.218503 | +0.000021 | +0.26987 | +4.0768 | -362.5585 | +0.0019 | +0.0000 | -0.0026 |
| C134 | -1600-03-02 00:43 | Venus Sup | — | 1.373113 | 954.71 | 0.141788 | +0.000004 | +0.25906 | -0.1130 | +10.4652 | +0.0004 | +0.0000 | -0.0003 |
| O135 | -1250-04-23 06:17 | Uranus Conj | near | 0.457316 | 944.25 | 0.954961 | +0.000164 | -0.89684 | +3.0991 | +82.9331 | -0.0044 | +0.0000 | +0.0002 |
| C135 | -1550-10-09 16:00 | Uranus Conj | — | 0.609027 | 972.94 | 0.738432 | -0.000107 | -0.95107 | -0.0572 | -1.4432 | +0.0027 | +0.0000 | -0.0001 |
| O136 | -1250-05-06 04:38 | Mercury Sup | other | 0.619657 | 942.90 | 0.171970 | +0.000024 | +1.24055 | +4.5764 | -88.5372 | +0.0005 | +0.0000 | -0.0015 |
| C136 | -1600-05-27 11:48 | Mercury Sup | — | 1.149401 | 942.46 | 0.094048 | +0.000005 | +1.20487 | -0.4576 | +9.1143 | +0.0001 | +0.0000 | -0.0003 |
| O137 | -1250-06-12 03:02 | Mars Conj | other | 0.796742 | 943.37 | 0.355687 | +0.000027 | -0.31113 | +2.3473 | +181.0695 | -0.0020 | +0.0000 | +0.0014 |
| C137 | 1906-07-15 19:57 | Mars Conj | — | 1.018873 | 943.74 | 0.277075 | +0.000021 | -0.30387 | -0.3002 | -23.7093 | -0.0017 | +0.0000 | +0.0010 |
| O138 | -1250-07-06 21:31 | Neptune West | other | 90.000003 | 947.13 | 0.003886 | -0.003888 | -0.95513 | +2.7444 | +68.9587 | +0.0977 | +0.0000 | -0.0033 |
| C138 | -1650-01-24 14:18 | Neptune West | — | 89.999978 | 965.43 | 0.003966 | -0.003968 | -0.99215 | -0.6706 | -16.2226 | +0.0960 | +0.0000 | -0.0032 |
| O139 | -1250-07-30 15:37 | Uranus West | other | 89.999999 | 952.80 | 0.003839 | -0.003839 | -0.96117 | +4.5504 | +113.6213 | +0.0959 | +0.0000 | -0.0051 |
| C139 | -1150-10-11 21:26 | Uranus West | — | 90.000004 | 972.45 | 0.003912 | -0.003912 | -1.00087 | +0.4276 | +10.2529 | +0.0938 | +0.0000 | -0.0051 |
| O140 | -1250-08-04 13:49 | Jupiter West | other | 89.999997 | 954.12 | 0.003313 | -0.003313 | -0.89153 | +5.7558 | +154.9461 | +0.0892 | +0.0000 | -0.0199 |
| C140 | -1650-11-15 00:03 | Jupiter West | — | 90.000009 | 976.91 | 0.003451 | -0.003452 | -0.94567 | +1.0879 | +27.6086 | +0.0876 | +0.0000 | -0.0176 |
| O141 | -1250-08-22 06:34 | Mercury Sup | other | 1.585651 | 959.29 | 0.083602 | +0.000000 | +0.80016 | +4.4212 | -132.6085 | +0.0000 | +0.0000 | -0.0001 |
| C141 | -1500-05-06 10:00 | Mercury Sup | — | 0.662645 | 942.65 | 0.160848 | +0.000020 | +1.23888 | -1.5207 | +29.4590 | +0.0004 | +0.0000 | -0.0013 |
| O142 | -1250-09-09 11:38 | Saturn East | other | 90.000009 | 964.59 | 0.003707 | +0.003707 | -0.96507 | +3.7053 | +92.1468 | -0.0922 | +0.0000 | +0.0097 |
| C142 | -1400-08-08 20:12 | Saturn East | — | 90.000012 | 955.92 | 0.003676 | +0.003679 | -0.94761 | +0.7124 | +18.0440 | -0.0932 | +0.0000 | +0.0097 |
| O143 | -1250-10-29 16:30 | Jupiter Opp | other | 178.753639 | 975.51 | 0.000036 | +0.000000 | -1.15563 | +4.0008 | +83.0877 | +0.0000 | +0.0000 | +0.0000 |
| C143 | -1750-08-23 09:46 | Jupiter Opp | — | 178.207232 | 961.02 | 0.000051 | +0.000000 | -1.12367 | +0.8864 | +18.9326 | +0.0000 | +0.0000 | +0.0000 |
| O144 | -1250-12-15 16:27 | Saturn Conj | near | 0.488542 | 975.11 | 0.884325 | -0.000165 | -0.89955 | +6.2070 | +165.6034 | +0.0044 | +0.0000 | -0.0005 |
| C144 | -1550-10-15 22:08 | Saturn Conj | — | 2.270096 | 974.06 | 0.190253 | -0.000012 | -0.89918 | +0.7878 | +21.0282 | +0.0003 | +0.0000 | -0.0000 |
| O145 | -1250-12-30 21:43 | Neptune East | other | 89.999997 | 972.51 | 0.003994 | +0.003997 | -1.00757 | +5.7314 | +136.5197 | -0.0952 | +0.0000 | +0.0032 |
| C145 | -1900-01-14 12:12 | Neptune East | — | 90.000019 | 967.80 | 0.003974 | +0.003977 | -0.99729 | +0.0662 | +1.5924 | -0.0957 | +0.0000 | +0.0032 |
| O146 | -1250-12-31 23:43 | Mercury Sup | other | 1.997439 | 972.28 | 0.069329 | -0.000003 | +0.75618 | +5.3694 | -170.4198 | -0.0001 | +0.0000 | +0.0002 |
| C146 | -1350-05-27 06:02 | Mercury Sup | — | 1.112878 | 942.40 | 0.096857 | +0.000005 | +1.21154 | +1.1943 | -23.6577 | +0.0001 | +0.0000 | -0.0004 |
| O147 | -1200-01-20 09:12 | Neptune Opp | other | 179.537563 | 967.90 | 0.000016 | +0.000000 | -1.03092 | +2.8170 | +65.5804 | +0.0000 | +0.0000 | +0.0000 |
| C147 | -1700-01-05 03:40 | Neptune Opp | — | 179.961622 | 970.59 | 0.000001 | +0.000000 | -1.03716 | +0.3636 | +8.4134 | +0.0000 | +0.0000 | +0.0000 |
| O148 | -1200-02-27 13:48 | Saturn Opp | other | 177.456679 | 956.84 | 0.000081 | +0.000000 | -1.05760 | +4.4521 | +101.0317 | +0.0000 | +0.0000 | +0.0000 |
| C148 | -1800-10-13 09:34 | Saturn Opp | — | 177.164474 | 974.24 | 0.000091 | +0.000000 | -1.09914 | -0.9445 | -20.6227 | +0.0000 | +0.0000 | +0.0000 |
| O149 | -1200-03-03 16:04 | Mercury Sup | other | 1.071791 | 955.37 | 0.107809 | +0.000002 | +1.10196 | +2.7670 | -60.2642 | +0.0000 | +0.0000 | -0.0002 |
| C149 | -1950-03-06 14:19 | Mercury Sup | — | 0.917743 | 952.61 | 0.123371 | +0.000008 | +1.13808 | -0.5895 | +12.4312 | +0.0001 | +0.0000 | -0.0005 |
| O150 | -1200-03-09 16:08 | Uranus West | other | 90.000001 | 953.71 | 0.003845 | -0.003845 | -0.96205 | +3.9014 | +97.3280 | +0.0959 | +0.0000 | -0.0051 |
| C150 | -1600-05-29 03:02 | Uranus West | — | 90.000004 | 942.54 | 0.003803 | -0.003803 | -0.94042 | +0.3948 | +10.0762 | +0.0971 | +0.0000 | -0.0050 |
| O151 | -1200-03-15 08:08 | Jupiter East | other | 89.999994 | 952.21 | 0.003336 | +0.003337 | -0.89366 | +4.4929 | +120.6621 | -0.0896 | +0.0000 | +0.0189 |
| C151 | -1800-08-19 04:52 | Jupiter East | — | 90.000007 | 960.09 | 0.003352 | +0.003352 | -0.90012 | -0.1358 | -3.6203 | -0.0894 | +0.0000 | +0.0194 |
| O152 | -1200-04-12 17:00 | Mars West | other | 90.000016 | 945.90 | 0.001633 | -0.001633 | -0.30751 | +4.8988 | +382.3261 | +0.1274 | +0.0000 | -0.1860 |
| C152 | -1600-12-06 13:41 | Mars West | — | 90.000007 | 975.82 | 0.002079 | -0.002081 | -0.55385 | +0.3683 | +15.9576 | +0.0902 | +0.0000 | -0.0895 |
| O153 | -1200-04-20 00:34 | Neptune East | other | 89.999996 | 944.72 | 0.003878 | +0.003878 | -0.95016 | +3.8573 | +97.4315 | -0.0979 | +0.0000 | +0.0034 |
| C153 | -1750-12-15 14:50 | Neptune East | — | 89.999994 | 974.55 | 0.004003 | +0.004006 | -1.01177 | +0.4789 | +11.3597 | -0.0950 | +0.0000 | +0.0032 |
| O154 | -1200-04-23 14:41 | Mercury Inf | other | 1.106664 | 944.21 | 0.000046 | +0.000000 | -1.51770 | +4.4010 | +69.5953 | +0.0000 | +0.0000 | +0.0003 |
| C154 | -1050-05-20 01:24 | Mercury Inf | — | 3.287224 | 942.40 | 0.000139 | +0.000000 | -1.53712 | -0.1766 | -2.7575 | +0.0000 | +0.0000 | +0.0000 |
| O155 | -1200-05-28 00:30 | Saturn East | other | 90.000003 | 942.44 | 0.003606 | +0.003609 | -0.91977 | +3.7592 | +98.0897 | -0.0942 | +0.0000 | +0.0103 |
| C155 | -1400-08-08 20:12 | Saturn East | — | 90.000012 | 955.92 | 0.003676 | +0.003679 | -0.94761 | +0.7124 | +18.0440 | -0.0932 | +0.0000 | +0.0097 |
| O156 | -1200-06-09 15:57 | Uranus Opp | other | 179.881446 | 943.23 | 0.000004 | +0.000000 | -0.99277 | +2.5759 | +62.2727 | +0.0000 | +0.0000 | +0.0000 |
| C156 | -1550-04-04 22:25 | Uranus Opp | — | 179.302470 | 946.65 | 0.000023 | +0.000000 | -1.00207 | +0.9456 | +22.6469 | +0.0000 | +0.0000 | +0.0000 |
| O157 | -1200-06-16 06:01 | Mercury Sup | other | 1.476627 | 943.91 | 0.074992 | +0.000003 | +1.15418 | +2.9071 | -60.4499 | +0.0001 | +0.0000 | -0.0002 |
| C157 | -1800-07-09 14:49 | Mercury Sup | — | 1.764740 | 948.88 | 0.066881 | +0.000003 | +1.02491 | -0.7270 | +17.0237 | +0.0002 | +0.0000 | -0.0002 |
| O158 | -1200-07-08 08:35 | Jupiter Conj | other | 0.535618 | 947.51 | 0.723681 | +0.000122 | -0.74209 | +4.8052 | +155.4064 | -0.0040 | +0.0000 | +0.0007 |
| C158 | -1050-02-09 01:50 | Jupiter Conj | — | 1.073757 | 962.62 | 0.363428 | -0.000012 | -0.75130 | -0.4883 | -15.5996 | +0.0004 | +0.0000 | -0.0001 |
| O159 | -1200-07-25 18:54 | Neptune Conj | near | 0.470711 | 951.51 | 0.952042 | +0.000181 | -0.93337 | +4.8144 | +123.7940 | -0.0047 | +0.0000 | +0.0002 |
| C159 | -1400-05-04 06:38 | Neptune Conj | — | 1.815435 | 942.89 | 0.244303 | +0.000012 | -0.91455 | +0.5720 | +15.0097 | -0.0003 | +0.0000 | +0.0000 |
| O160 | -1200-08-14 10:50 | Venus Inf | other | 8.692807 | 956.99 | 0.000118 | -0.000000 | -1.59319 | +5.8222 | +87.7069 | +0.0000 | +0.0000 | +0.0000 |
| C160 | -1050-11-27 08:33 | Venus Inf | — | 1.002437 | 976.67 | 0.000013 | -0.000000 | -1.63537 | +0.3129 | +4.5921 | +0.0000 | +0.0000 | -0.0007 |
| O161 | -1200-08-21 17:01 | Mars Opp | other | 174.034182 | 959.08 | 0.000062 | +0.000000 | -1.29575 | +6.3217 | +117.0914 | +0.0000 | +0.0000 | +0.0000 |
| C161 | -1050-01-17 06:04 | Mars Opp | — | 175.394743 | 968.90 | 0.000067 | +0.000000 | -1.40254 | +1.6050 | +27.4650 | +0.0000 | +0.0000 | +0.0000 |
| O162 | -1200-09-07 10:31 | Saturn Conj | other | 2.180186 | 964.04 | 0.195340 | -0.000006 | -0.87499 | +4.5906 | +125.9154 | +0.0002 | +0.0000 | -0.0000 |
| C162 | -1750-12-20 22:34 | Saturn Conj | disc | 0.244082 | 973.68 | 1.767998 | -0.000620 | -0.89660 | +0.2214 | +5.9271 | +0.0166 | +0.0000 | -0.0017 |
| O163 | -1200-09-08 09:45 | Uranus East | other | 89.999998 | 964.32 | 0.003891 | +0.003892 | -0.98341 | +5.0399 | +122.9975 | -0.0950 | +0.0000 | +0.0049 |
| C163 | -1850-11-29 18:03 | Uranus East | — | 89.999995 | 976.41 | 0.003946 | +0.003947 | -1.01032 | -0.3812 | -9.0548 | -0.0938 | +0.0000 | +0.0047 |
| O164 | -1200-10-11 14:58 | Mercury Sup | disc | 0.111893 | 972.64 | 1.347699 | -0.001084 | +0.57828 | +4.9728 | -206.3850 | -0.0451 | +0.0000 | +0.0959 |
| C164 | -1350-02-10 22:01 | Mercury Sup | — | 1.544010 | 961.18 | 0.078984 | -0.000002 | +1.00082 | +1.2061 | -28.9237 | -0.0000 | +0.0000 | +0.0001 |
| O165 | -1200-10-26 13:14 | Jupiter West | other | 90.000004 | 975.07 | 0.003438 | -0.003438 | -0.94232 | +5.9660 | +151.9484 | +0.0875 | +0.0000 | -0.0179 |
| C165 | -1050-06-05 13:49 | Jupiter West | — | 89.999999 | 942.82 | 0.003252 | -0.003253 | -0.86128 | -0.1490 | -4.1532 | +0.0907 | +0.0000 | -0.0209 |
| O166 | -1200-10-26 14:21 | Neptune West | other | 90.000003 | 975.08 | 0.004006 | -0.004006 | -1.01272 | +6.2487 | +148.0862 | +0.0949 | +0.0000 | -0.0032 |
| C166 | -1100-06-02 13:13 | Neptune West | — | 90.000004 | 942.62 | 0.003867 | -0.003868 | -0.94593 | +0.4525 | +11.4818 | +0.0981 | +0.0000 | -0.0034 |
| O167 | -1200-12-10 00:32 | Uranus Conj | disc | 0.134268 | 975.79 | 1.692844 | -0.000932 | -0.96347 | +4.5997 | +114.5775 | +0.0233 | -0.0230 | -0.0253 |
| C167 | -1600-02-21 07:40 | Uranus Conj | — | 0.752041 | 957.51 | 0.590056 | +0.000030 | -0.92534 | -0.9731 | -25.2380 | -0.0008 | +0.0000 | +0.0000 |
| O168 | -1200-12-11 09:38 | Mars East | other | 90.000001 | 975.63 | 0.001946 | +0.001946 | -0.47601 | +6.4334 | +324.3687 | -0.0982 | +0.0000 | +0.1107 |
| C168 | -1050-04-23 11:37 | Mars East | — | 89.999992 | 944.49 | 0.001898 | +0.001899 | -0.51922 | -0.3091 | -14.2864 | -0.0878 | +0.0000 | +0.0977 |
| O169 | -1200-12-13 19:46 | Saturn West | other | 89.999992 | 975.33 | 0.003746 | -0.003749 | -0.98679 | +6.4878 | +157.7912 | +0.0912 | +0.0000 | -0.0096 |
| C169 | -1700-12-19 08:47 | Saturn West | — | 89.999997 | 973.92 | 0.003744 | -0.003748 | -0.98407 | +0.7246 | +17.6730 | +0.0914 | +0.0000 | -0.0095 |
| O170 | -1150-01-01 10:17 | Uranus Opp | other | 179.547621 | 972.37 | 0.000015 | +0.000000 | -1.05603 | +5.7154 | +129.8925 | +0.0000 | +0.0000 | +0.0000 |
| C170 | -1100-08-15 18:11 | Uranus Opp | — | 179.206212 | 957.08 | 0.000027 | +0.000000 | -1.02062 | +1.1942 | +28.0826 | -0.0000 | +0.0000 | +0.0000 |
| O171 | -1150-01-17 17:41 | Mars East | other | 89.999995 | 968.52 | 0.002018 | +0.002018 | -0.53105 | +2.7178 | +122.8285 | -0.0912 | +0.0000 | +0.0947 |
| C171 | -1050-04-23 11:37 | Mars East | — | 89.999992 | 944.49 | 0.001898 | +0.001899 | -0.51922 | -0.3091 | -14.2864 | -0.0878 | +0.0000 | +0.0977 |
| O172 | -1150-01-23 22:40 | Saturn East | other | 90.000008 | 966.89 | 0.003671 | +0.003674 | -0.96506 | +2.7697 | +68.8802 | -0.0913 | +0.0000 | +0.0108 |
| C172 | -1050-07-01 06:09 | Saturn East | — | 89.999999 | 945.83 | 0.003629 | +0.003633 | -0.92650 | -0.5190 | -13.4433 | -0.0941 | +0.0000 | +0.0100 |
| O173 | -1150-02-08 18:50 | Neptune West | other | 89.999991 | 962.40 | 0.003953 | -0.003954 | -0.98530 | +3.3903 | +82.5808 | +0.0963 | +0.0000 | -0.0033 |
| C173 | -1950-03-29 20:19 | Neptune West | — | 89.999988 | 947.06 | 0.003887 | -0.003886 | -0.95383 | +0.0710 | +1.7865 | +0.0978 | +0.0000 | -0.0033 |
| O174 | -1150-03-08 10:18 | Jupiter Opp | other | 178.184276 | 954.33 | 0.000052 | +0.000000 | -1.10334 | +3.3222 | +72.2644 | +0.0000 | +0.0000 | +0.0000 |
| C174 | -1650-01-08 07:01 | Jupiter Opp | — | 179.053977 | 969.85 | 0.000028 | +0.000000 | -1.13912 | -0.7426 | -15.6456 | +0.0000 | +0.0000 | +0.0000 |
| O175 | -1150-03-31 11:03 | Uranus East | other | 89.999996 | 948.51 | 0.003811 | +0.003812 | -0.95131 | +3.6815 | +92.8786 | -0.0962 | +0.0000 | +0.0054 |
| C175 | -1050-06-19 21:18 | Uranus East | — | 90.000000 | 944.09 | 0.003793 | +0.003794 | -0.94196 | +0.0517 | +1.3170 | -0.0967 | +0.0000 | +0.0055 |
| O176 | -1150-09-21 14:20 | Mars Conj | slow | 0.706097 | 967.72 | 0.407869 | -0.000040 | -0.30945 | +0.8589 | +66.6109 | +0.0031 | +0.0000 | -0.0020 |
| C176 | 2032-07-11 05:17 | Mars Conj | — | 0.979347 | 943.52 | 0.287456 | +0.000033 | -0.29929 | +0.2657 | +21.3078 | -0.0026 | +0.0000 | +0.0016 |
| O177 | -1150-11-13 22:26 | Saturn Opp | other | 177.955952 | 976.58 | 0.000066 | +0.000000 | -1.10524 | +4.0960 | +88.9439 | +0.0000 | +0.0000 | +0.0000 |
| C177 | -1050-04-01 04:14 | Saturn Opp | — | 177.125067 | 948.58 | 0.000091 | +0.000000 | -1.03814 | +0.1868 | +4.3182 | -0.0000 | +0.0000 | +0.0000 |
| O178 | -1150-12-05 23:27 | Mercury Sup | other | 1.723181 | 976.16 | 0.085825 | -0.000005 | +0.62584 | +4.1682 | -159.8472 | -0.0002 | +0.0000 | +0.0005 |
| C178 | -1650-04-16 14:42 | Mercury Sup | disc | 0.154284 | 944.51 | 0.694856 | +0.000416 | +1.23690 | -0.2094 | +4.0636 | +0.0081 | +0.0000 | -0.0265 |
| O179 | -1150-12-28 06:22 | Venus Sup | other | 0.879566 | 973.21 | 0.228901 | -0.000027 | +0.23842 | +2.8926 | -291.1812 | -0.0027 | +0.0000 | +0.0037 |
| C179 | -1600-03-02 00:43 | Venus Sup | — | 1.373113 | 954.71 | 0.141788 | +0.000004 | +0.25906 | -0.1130 | +10.4652 | +0.0004 | +0.0000 | -0.0003 |
| O180 | -1100-02-10 11:59 | Mercury Sup | other | 1.589743 | 962.18 | 0.077393 | -0.000001 | +0.98452 | +2.6593 | -64.8277 | -0.0000 | +0.0000 | +0.0001 |
| C180 | -1750-08-24 13:47 | Mercury Sup | — | 1.514249 | 961.37 | 0.089293 | -0.000003 | +0.76428 | -0.8572 | +26.9190 | -0.0001 | +0.0000 | +0.0002 |
| O181 | -1100-02-27 05:14 | Neptune Conj | other | 1.514877 | 957.26 | 0.297398 | +0.000011 | -0.94371 | +2.3844 | +60.6397 | -0.0003 | +0.0000 | +0.0000 |
| C181 | -1050-06-23 09:27 | Neptune Conj | — | 0.626844 | 944.56 | 0.709205 | +0.000122 | -0.91896 | -0.4966 | -12.9689 | -0.0032 | +0.0000 | +0.0001 |
| O182 | -1100-05-16 01:55 | Uranus West | other | 89.999999 | 942.50 | 0.003803 | -0.003803 | -0.94017 | +2.6317 | +67.1807 | +0.0971 | +0.0000 | -0.0050 |
| C182 | -1800-01-13 07:16 | Uranus West | — | 89.999997 | 968.35 | 0.003899 | -0.003899 | -0.99120 | -0.0996 | -2.4108 | +0.0944 | +0.0000 | -0.0051 |
| O183 | -1100-07-14 20:56 | Venus Sup | other | 1.093230 | 948.69 | 0.175188 | +0.000017 | +0.27608 | +2.6143 | -227.2624 | +0.0015 | +0.0000 | -0.0021 |
| C183 | -1600-03-02 00:43 | Venus Sup | — | 1.373113 | 954.71 | 0.141788 | +0.000004 | +0.25906 | -0.1130 | +10.4652 | +0.0004 | +0.0000 | -0.0003 |
| O184 | -1100-08-28 17:43 | Jupiter East | other | 90.000001 | 960.84 | 0.003352 | +0.003353 | -0.90182 | +2.3037 | +61.3067 | -0.0892 | +0.0000 | +0.0193 |
| C184 | -1150-06-06 05:01 | Jupiter East | — | 89.999996 | 942.87 | 0.003310 | +0.003311 | -0.87482 | +1.0346 | +28.3825 | -0.0908 | +0.0000 | +0.0190 |
| O185 | -1100-09-18 17:59 | Mars West | other | 90.000004 | 966.91 | 0.001958 | -0.001957 | -0.55947 | +1.4905 | +63.9373 | +0.0839 | +0.0000 | -0.0920 |
| C185 | -1700-09-08 05:24 | Mars West | — | 90.000000 | 965.67 | 0.001939 | -0.001939 | -0.55388 | -0.5448 | -23.6049 | +0.0840 | +0.0000 | -0.0936 |
| O186 | -1100-12-15 21:08 | Jupiter Conj | disc | 0.124441 | 975.20 | 1.779451 | -0.001627 | -0.78525 | +4.5133 | +137.9442 | +0.0499 | -0.0399 | -0.0570 |
| C186 | -1950-03-31 04:03 | Jupiter Conj | — | 1.178526 | 946.79 | 0.325291 | +0.000025 | -0.72503 | -0.4920 | -16.2859 | -0.0008 | +0.0000 | +0.0002 |
| O187 | -1050-11-07 23:11 | Mercury Sup | other | 0.901096 | 976.13 | 0.169424 | -0.000014 | +0.55658 | +1.7528 | -75.5814 | -0.0006 | +0.0000 | +0.0013 |
| C187 | -1450-06-17 12:38 | Mercury Sup | — | 1.504796 | 944.23 | 0.073962 | +0.000003 | +1.14348 | +0.1216 | -2.5523 | +0.0001 | +0.0000 | -0.0002 |

</details>

<details>
<summary>Pairs for outliers in −1000…−50</summary>

| Pair | NAOJ TT | Event | Group | Sep (°) | Radius (″) | Bend (″) | δλ (″) | Rate (°/day) | Miss (″) | Stock (s) | ΔOff (s) | ΔFloor (s) | ΔStar (s) |
|---:|:---|:---|:---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| O188 | -1000-04-08 08:08 | Neptune Opp | other | 177.887544 | 947.07 | 0.000072 | +0.000000 | -0.98824 | +3.7865 | +91.9578 | +0.0000 | +0.0000 | +0.0000 |
| C188 | -400-12-05 20:16 | Neptune Opp | — | 178.797727 | 976.35 | 0.000042 | +0.000000 | -1.04926 | -1.0936 | -25.0139 | -0.0000 | +0.0000 | +0.0000 |
| O189 | -1000-04-15 15:20 | Uranus Conj | near | 0.517253 | 945.76 | 0.845957 | +0.000124 | -0.90049 | +2.8214 | +75.1962 | -0.0033 | +0.0000 | +0.0002 |
| C189 | -50-08-22 09:17 | Uranus Conj | — | 0.725928 | 956.01 | 0.607498 | -0.000001 | -0.91584 | -0.9650 | -25.2877 | +0.0000 | +0.0000 | +0.0000 |
| O190 | -1000-04-19 16:59 | Mars Conj | disc | 0.141001 | 945.12 | 1.968494 | +0.001324 | -0.26559 | +3.8376 | +346.7760 | -0.1201 | +0.0000 | +0.0791 |
| C190 | 2026-01-09 11:42 | Mars Conj | — | 0.941332 | 975.42 | 0.297838 | -0.000036 | -0.24708 | +0.1614 | +15.6758 | +0.0035 | +0.0000 | -0.0024 |
| O191 | -1000-05-14 11:48 | Jupiter Conj | other | 0.563503 | 942.62 | 0.679408 | +0.000099 | -0.72359 | +2.1623 | +71.7175 | -0.0033 | +0.0000 | +0.0006 |
| C191 | -600-01-15 20:46 | Jupiter Conj | — | 0.695106 | 970.37 | 0.567704 | -0.000085 | -0.76858 | +0.6893 | +21.5258 | +0.0026 | +0.0000 | -0.0005 |
| O192 | -1000-07-23 02:32 | Uranus West | other | 90.000000 | 950.42 | 0.003831 | -0.003831 | -0.95626 | +2.6305 | +66.0205 | +0.0961 | +0.0000 | -0.0051 |
| C192 | -600-05-02 14:32 | Uranus West | — | 90.000002 | 943.98 | 0.003809 | -0.003809 | -0.94329 | -1.1371 | -28.9313 | +0.0969 | +0.0000 | -0.0050 |
| O193 | -1000-08-20 16:00 | Mercury Sup | other | 1.615526 | 958.25 | 0.081249 | +0.000001 | +0.81814 | +3.0771 | -90.2644 | +0.0000 | +0.0000 | -0.0001 |
| C193 | -800-11-05 18:52 | Mercury Sup | — | 0.799516 | 975.68 | 0.190975 | -0.000020 | +0.55454 | +0.3983 | -17.2396 | -0.0009 | +0.0000 | +0.0018 |
| O194 | -1000-09-06 06:24 | Jupiter West | other | 89.999997 | 963.08 | 0.003364 | -0.003364 | -0.91380 | +3.8399 | +100.8501 | +0.0884 | +0.0000 | -0.0190 |
| C194 | -500-11-04 10:36 | Jupiter West | — | 89.999998 | 975.14 | 0.003440 | -0.003440 | -0.94205 | +0.1890 | +4.8161 | +0.0876 | +0.0000 | -0.0178 |
| O195 | -1000-10-11 21:20 | Neptune Conj | other | 1.977669 | 972.26 | 0.231599 | -0.000008 | -0.97462 | +3.1569 | +77.7377 | +0.0002 | +0.0000 | -0.0000 |
| C195 | -950-01-25 11:31 | Neptune Conj | — | 0.585875 | 966.95 | 0.777396 | -0.000066 | -0.96423 | -0.8109 | -20.1838 | +0.0016 | +0.0000 | -0.0001 |
| O196 | -1000-10-19 20:01 | Uranus Opp | other | 179.449653 | 973.77 | 0.000019 | +0.000000 | -1.05702 | +2.7620 | +62.7123 | +0.0000 | +0.0000 | +0.0000 |
| C196 | -600-08-02 16:37 | Uranus Opp | — | 179.276973 | 952.18 | 0.000024 | +0.000000 | -1.01070 | -0.3000 | -7.1229 | -0.0000 | +0.0000 | +0.0000 |
| O197 | -1000-12-17 01:07 | Mars West | other | 90.000004 | 975.12 | 0.002071 | -0.002073 | -0.54606 | +2.5095 | +110.2951 | +0.0911 | +0.0000 | -0.0909 |
| C197 | -500-09-29 04:21 | Mars West | — | 90.000003 | 968.02 | 0.001975 | -0.001975 | -0.56637 | -0.0793 | -3.3605 | +0.0837 | +0.0000 | -0.0904 |
| O198 | -1000-12-30 06:00 | Mercury Sup | other | 2.000061 | 972.94 | 0.069878 | -0.000004 | +0.73817 | +2.6292 | -85.4829 | -0.0001 | +0.0000 | +0.0003 |
| C198 | -950-03-03 08:11 | Mercury Sup | — | 1.123399 | 956.31 | 0.103607 | +0.000001 | +1.08892 | +0.2967 | -6.5387 | +0.0000 | +0.0000 | -0.0001 |
| O199 | -950-09-21 23:26 | Mars East | other | 89.999973 | 967.21 | 0.001687 | +0.001689 | -0.34215 | +2.3486 | +164.7401 | -0.1184 | +0.0000 | +0.1699 |
| C199 | -550-01-28 17:16 | Mars East | — | 90.000003 | 967.14 | 0.002022 | +0.002023 | -0.53421 | -0.3862 | -17.3504 | -0.0909 | +0.0000 | +0.0936 |
| O200 | -950-10-10 12:48 | Mercury Sup | disc | 0.215572 | 971.74 | 0.693843 | -0.000421 | +0.58558 | +2.0324 | -83.2970 | -0.0173 | +0.0000 | +0.0373 |
| C200 | -500-08-18 12:40 | Mercury Sup | — | 1.665479 | 956.27 | 0.077290 | -0.000001 | +0.85400 | +0.2340 | -6.5765 | +0.0000 | +0.0000 | +0.0001 |
| O201 | -950-10-24 04:27 | Venus Sup | other | 0.686834 | 974.23 | 0.292763 | -0.000033 | +0.24350 | +2.4245 | -238.9601 | -0.0032 | +0.0000 | +0.0044 |
| C201 | -700-03-24 09:43 | Venus Sup | — | 1.172933 | 951.10 | 0.164795 | +0.000008 | +0.26349 | -0.2733 | +24.8913 | +0.0007 | +0.0000 | -0.0011 |
| O202 | -950-11-15 02:07 | Saturn East | other | 89.999994 | 976.46 | 0.003731 | +0.003734 | -0.98675 | +2.7806 | +67.6304 | -0.0908 | +0.0000 | +0.0101 |
| C202 | -750-09-04 14:58 | Saturn East | — | 90.000004 | 961.73 | 0.003696 | +0.003696 | -0.95907 | +1.1161 | +27.9289 | -0.0925 | +0.0000 | +0.0097 |
| O203 | -950-11-24 19:17 | Jupiter West | other | 89.999998 | 976.65 | 0.003451 | -0.003452 | -0.94516 | +3.1967 | +81.1727 | +0.0877 | +0.0000 | -0.0176 |
| C203 | -550-08-14 05:49 | Jupiter West | — | 90.000002 | 954.98 | 0.003317 | -0.003317 | -0.89374 | -0.6976 | -18.7321 | +0.0891 | +0.0000 | -0.0198 |
| O204 | -900-05-20 04:11 | Venus Sup | disc | 0.045467 | 942.47 | 1.268419 | +0.002421 | +0.27872 | +1.9089 | -164.3702 | +0.2101 | -0.4745 | -0.3240 |
| C204 | -600-12-07 03:45 | Venus Sup | near | 0.398011 | 976.25 | 0.508235 | -0.000116 | +0.23686 | -0.0961 | +9.7421 | -0.0117 | +0.0000 | +0.0159 |
| O205 | -900-07-28 09:57 | Mercury Sup | other | 1.793868 | 951.51 | 0.067952 | +0.000002 | +0.96029 | +2.4634 | -61.5647 | +0.0000 | +0.0000 | -0.0001 |
| C205 | -700-10-08 11:18 | Mercury Sup | near | 0.316706 | 970.84 | 0.469093 | -0.000136 | +0.59522 | -0.6874 | +27.7177 | -0.0055 | +0.0000 | +0.0120 |
| O206 | -900-08-05 11:31 | Mars Conj | other | 1.160547 | 953.61 | 0.248412 | +0.000018 | -0.32924 | +2.4277 | +176.9710 | -0.0013 | +0.0000 | +0.0007 |
| C206 | 2017-07-27 00:58 | Mars Conj | — | 1.101011 | 944.52 | 0.257719 | +0.000018 | -0.31208 | +0.1917 | +14.7452 | -0.0014 | +0.0000 | +0.0008 |
| O207 | -900-08-24 09:18 | Neptune West | other | 89.999988 | 959.07 | 0.003937 | -0.003938 | -0.97906 | +2.9777 | +72.9925 | +0.0965 | +0.0000 | -0.0033 |
| C207 | -850-12-11 16:52 | Neptune West | — | 90.000000 | 975.89 | 0.004010 | -0.004011 | -1.01343 | -0.2410 | -5.7063 | +0.0950 | +0.0000 | -0.0031 |
| O208 | -900-10-25 06:18 | Jupiter Conj | other | 0.912090 | 974.48 | 0.438677 | -0.000031 | -0.79117 | +2.1410 | +64.9452 | +0.0009 | +0.0000 | -0.0002 |
| C208 | -800-03-15 06:01 | Jupiter Conj | — | 1.212850 | 953.28 | 0.318099 | +0.000010 | -0.73469 | -0.9047 | -29.5549 | -0.0004 | +0.0000 | +0.0001 |
| O209 | -900-11-09 00:20 | Saturn Conj | other | 1.791542 | 976.13 | 0.241642 | -0.000017 | -0.90369 | +3.4040 | +90.4031 | +0.0004 | +0.0000 | -0.0001 |
| C209 | -950-02-08 04:31 | Saturn Conj | — | 1.587327 | 963.14 | 0.267022 | -0.000009 | -0.86784 | -0.4449 | -12.3037 | +0.0003 | +0.0000 | -0.0000 |
| O210 | -900-11-20 08:02 | Neptune Opp | other | 178.394874 | 976.72 | 0.000056 | +0.000000 | -1.04966 | +3.9638 | +90.6316 | -0.0000 | +0.0000 | +0.0000 |
| C210 | -750-10-20 07:28 | Neptune Opp | — | 177.929806 | 973.22 | 0.000072 | +0.000000 | -1.04259 | +1.0805 | +24.8737 | +0.0000 | +0.0000 | +0.0000 |
| O211 | -900-12-03 23:15 | Mercury Sup | other | 1.672483 | 976.37 | 0.088991 | -0.000005 | +0.61279 | +3.1309 | -122.6232 | -0.0002 | +0.0000 | +0.0004 |
| C211 | -750-05-04 17:53 | Mercury Sup | — | 0.532776 | 943.61 | 0.200171 | +0.000037 | +1.24201 | +0.8815 | -17.0332 | +0.0007 | +0.0000 | -0.0023 |
| O212 | -850-02-02 04:56 | Uranus Conj | other | 0.677950 | 965.09 | 0.660006 | -0.000027 | -0.94098 | -3.8527 | -98.2655 | +0.0007 | +0.0000 | -0.0000 |
| C212 | -250-03-26 02:35 | Uranus Conj | — | 0.650563 | 951.99 | 0.677643 | +0.000058 | -0.91400 | -1.0676 | -28.0344 | -0.0015 | +0.0000 | +0.0001 |
| O213 | -850-05-09 22:00 | Uranus West | other | 90.000000 | 943.07 | 0.003805 | -0.003805 | -0.94136 | -3.0501 | -77.7634 | +0.0970 | +0.0000 | -0.0050 |
| C213 | -300-12-01 18:33 | Uranus West | — | 90.000001 | 976.40 | 0.003928 | -0.003928 | -1.00846 | -0.4365 | -10.3880 | +0.0935 | +0.0000 | -0.0052 |
| O214 | -800-06-10 17:24 | Uranus East | other | 89.999999 | 943.07 | 0.003788 | +0.003789 | -0.93979 | -2.3941 | -61.1404 | -0.0968 | +0.0000 | +0.0055 |
| C214 | -700-08-25 07:04 | Uranus East | — | 90.000000 | 958.79 | 0.003865 | +0.003865 | -0.97206 | -0.2650 | -6.5439 | -0.0954 | +0.0000 | +0.0051 |
| O215 | -800-12-05 14:55 | Mars Conj | other | 0.691864 | 976.25 | 0.404596 | -0.000048 | -0.24275 | +1.3137 | +129.8864 | +0.0047 | +0.0000 | -0.0033 |
| C215 | 1966-04-29 05:30 | Mars Conj | disc | 0.205802 | 952.46 | 1.330607 | +0.000224 | -0.23344 | +0.0403 | +4.1467 | -0.0231 | +0.0000 | +0.0160 |
| O216 | -750-02-02 15:25 | Mars Conj | other | 1.083540 | 965.21 | 0.252884 | -0.000016 | -0.21789 | -1.0570 | -116.4304 | +0.0018 | +0.0000 | -0.0013 |
| C216 | 2040-12-17 12:51 | Mars Conj | — | 0.655839 | 974.81 | 0.432585 | -0.000065 | -0.27105 | +0.3353 | +29.6872 | +0.0058 | +0.0000 | -0.0039 |
| O217 | -750-04-17 00:12 | Neptune Conj | other | 1.940939 | 946.12 | 0.229299 | +0.000008 | -0.92092 | +2.4200 | +63.0686 | -0.0002 | +0.0000 | +0.0000 |
| C217 | -500-10-27 03:23 | Neptune Conj | — | 1.876449 | 973.94 | 0.244525 | -0.000012 | -0.97858 | -1.0326 | -25.3240 | +0.0003 | +0.0000 | -0.0000 |
| O218 | -750-08-24 01:57 | Venus Sup | other | 1.407811 | 958.36 | 0.138452 | +0.000004 | +0.26664 | +2.0387 | -183.5000 | +0.0004 | +0.0000 | -0.0006 |
| C218 | -700-03-24 09:43 | Venus Sup | — | 1.172933 | 951.10 | 0.164795 | +0.000008 | +0.26349 | -0.2733 | +24.8913 | +0.0007 | +0.0000 | -0.0011 |
| O219 | -750-11-07 08:52 | Mars West | other | 90.000005 | 975.75 | 0.002092 | -0.002094 | -0.59024 | +1.5608 | +63.4621 | +0.0851 | +0.0000 | -0.0834 |
| C219 | -950-01-21 04:27 | Mars West | — | 90.000003 | 968.11 | 0.001966 | -0.001967 | -0.47282 | -0.4563 | -23.1617 | +0.0998 | +0.0000 | -0.1088 |
| O220 | -750-12-11 02:20 | Saturn Conj | other | 0.706758 | 975.98 | 0.611866 | -0.000073 | -0.90129 | +2.5446 | +67.7591 | +0.0019 | +0.0000 | -0.0002 |
| C220 | -50-09-28 14:36 | Saturn Conj | — | 2.322397 | 966.50 | 0.183943 | -0.000004 | -0.88108 | -1.0890 | -29.6622 | +0.0001 | +0.0000 | +0.0000 |
| O221 | -750-12-29 11:26 | Mercury Sup | other | 1.998178 | 973.54 | 0.070577 | -0.000005 | +0.72052 | +2.3215 | -77.3283 | -0.0001 | +0.0000 | +0.0004 |
| C221 | -500-01-16 01:16 | Mercury Sup | — | 1.987949 | 970.48 | 0.067895 | -0.000003 | +0.80685 | -0.6107 | +18.1667 | -0.0001 | +0.0000 | +0.0002 |
| O222 | -650-02-08 10:36 | Jupiter West | other | 89.999998 | 963.84 | 0.003384 | -0.003384 | -0.91171 | -2.9616 | -77.9626 | +0.0891 | +0.0000 | -0.0186 |
| C222 | -100-07-21 07:40 | Jupiter West | — | 90.000004 | 948.17 | 0.003279 | -0.003279 | -0.87625 | -0.4454 | -12.1994 | +0.0898 | +0.0000 | -0.0205 |
| O223 | -650-03-15 08:36 | Uranus East | other | 89.999998 | 953.79 | 0.003836 | +0.003837 | -0.96319 | -3.0545 | -76.1093 | -0.0956 | +0.0000 | +0.0053 |
| C223 | -750-01-04 00:53 | Uranus East | — | 89.999999 | 972.45 | 0.003927 | +0.003927 | -1.00272 | -0.6851 | -16.3971 | -0.0940 | +0.0000 | +0.0048 |
| O224 | -650-04-13 16:18 | Mercury Sup | disc | 0.038953 | 946.87 | 1.911959 | +0.003031 | +1.23718 | -3.7902 | +73.5255 | +0.0596 | -0.0276 | -0.0261 |
| C224 | -50-11-01 06:05 | Mercury Sup | near | 0.480954 | 973.83 | 0.315905 | -0.000062 | +0.55829 | +0.4331 | -18.6201 | -0.0027 | +0.0000 | +0.0057 |
| O225 | -650-04-30 03:08 | Saturn Conj | other | 1.981967 | 944.28 | 0.208075 | +0.000006 | -0.82312 | -3.5548 | -103.6485 | -0.0002 | +0.0000 | +0.0000 |
| C225 | -700-09-01 21:37 | Saturn Conj | — | 2.054741 | 961.05 | 0.206361 | -0.000002 | -0.86766 | -0.7691 | -21.2751 | +0.0000 | +0.0000 | -0.0000 |
| O226 | -650-05-08 08:21 | Jupiter Opp | other | 178.982512 | 943.36 | 0.000029 | +0.000000 | -1.08117 | -3.2615 | -72.3984 | +0.0000 | +0.0000 | +0.0000 |
| C226 | -100-10-16 16:02 | Jupiter Opp | — | 178.495005 | 971.18 | 0.000043 | +0.000000 | -1.14694 | -0.6979 | -14.6043 | +0.0000 | +0.0000 | +0.0000 |
| O227 | -650-06-23 00:41 | Mars Conj | other | 0.934537 | 944.15 | 0.303986 | +0.000028 | -0.31399 | -2.1444 | -163.9070 | -0.0021 | +0.0000 | +0.0013 |
| C227 | 1500-09-16 16:27 | Mars Conj | — | 0.780133 | 959.09 | 0.370927 | -0.000009 | -0.32940 | +0.2491 | +18.1477 | +0.0007 | +0.0000 | -0.0004 |
| O228 | -650-11-24 05:29 | Jupiter Conj | near | 0.381014 | 976.62 | 1.050170 | -0.000202 | -0.79082 | +2.5498 | +77.3813 | +0.0061 | +0.0000 | -0.0012 |
| C228 | -600-01-15 20:46 | Jupiter Conj | — | 0.695106 | 970.37 | 0.567704 | -0.000085 | -0.76858 | +0.6893 | +21.5258 | +0.0026 | +0.0000 | -0.0005 |
| O229 | -650-12-02 22:16 | Mercury Sup | other | 1.615362 | 976.48 | 0.092663 | -0.000005 | +0.60087 | +2.8273 | -112.9295 | -0.0003 | +0.0000 | +0.0004 |
| C229 | -850-09-13 18:05 | Mercury Sup | — | 1.132666 | 964.68 | 0.123926 | -0.000006 | +0.69381 | -0.3500 | +12.1054 | -0.0002 | +0.0000 | +0.0005 |
| O230 | -600-04-10 07:08 | Saturn West | other | 90.000001 | 947.58 | 0.003628 | -0.003628 | -0.92847 | -2.6151 | -67.5964 | +0.0938 | +0.0000 | -0.0102 |
| C230 | -800-07-01 14:21 | Saturn West | — | 90.000002 | 945.63 | 0.003589 | -0.003592 | -0.92127 | +0.3479 | +9.0627 | +0.0936 | +0.0000 | -0.0111 |
| O231 | -600-04-29 10:47 | Mars West | other | 90.000007 | 944.35 | 0.001605 | -0.001606 | -0.30271 | -2.0275 | -160.7523 | +0.1274 | +0.0000 | -0.1905 |
| C231 | -950-01-21 04:27 | Mars West | — | 90.000003 | 968.11 | 0.001966 | -0.001967 | -0.47282 | -0.4563 | -23.1617 | +0.0998 | +0.0000 | -0.1088 |
| O232 | -550-06-02 16:55 | Uranus East | other | 90.000001 | 942.64 | 0.003786 | +0.003786 | -0.93864 | -2.7863 | -71.2434 | -0.0968 | +0.0000 | +0.0055 |
| C232 | -600-10-30 04:45 | Uranus East | — | 89.999999 | 974.61 | 0.003940 | +0.003940 | -1.00591 | +0.3761 | +8.9724 | -0.0940 | +0.0000 | +0.0047 |
| O233 | -550-06-26 20:41 | Saturn East | other | 89.999997 | 944.55 | 0.003622 | +0.003626 | -0.92381 | -4.0739 | -105.8386 | -0.0942 | +0.0000 | +0.0101 |
| C233 | -850-04-14 02:18 | Saturn East | — | 89.999995 | 946.42 | 0.003603 | +0.003604 | -0.92513 | -0.4502 | -11.6803 | -0.0935 | +0.0000 | +0.0108 |
| O234 | -550-06-28 07:44 | Venus Sup | other | 0.793591 | 944.75 | 0.239792 | +0.000037 | +0.27798 | -3.2480 | +280.4289 | +0.0033 | +0.0000 | -0.0045 |
| C234 | -600-12-07 03:45 | Venus Sup | near | 0.398011 | 976.25 | 0.508235 | -0.000116 | +0.23686 | -0.0961 | +9.7421 | -0.0117 | +0.0000 | +0.0159 |
| O235 | -550-09-08 08:48 | Uranus Conj | other | 0.732839 | 962.23 | 0.605915 | -0.000035 | -0.92893 | -2.3554 | -60.8540 | +0.0009 | +0.0000 | -0.0001 |
| C235 | -750-04-09 04:19 | Uranus Conj | — | 0.567217 | 947.55 | 0.773127 | +0.000155 | -0.90457 | -0.0527 | -1.3991 | -0.0041 | +0.0000 | +0.0002 |
| O236 | -550-10-02 17:32 | Mars Conj | near | 0.517637 | 968.92 | 0.555860 | -0.000096 | -0.30628 | -0.8922 | -69.9116 | +0.0076 | +0.0000 | -0.0049 |
| C236 | 1912-11-05 02:18 | Mars Conj | disc | 0.130346 | 967.75 | 2.221896 | -0.000982 | -0.31332 | +0.1181 | +9.0452 | +0.0755 | +0.0000 | -0.0475 |
| O237 | -500-01-23 15:05 | Venus Sup | other | 1.276318 | 968.64 | 0.156465 | -0.000008 | +0.24369 | -1.6111 | +158.6754 | -0.0007 | +0.0000 | +0.0011 |
| C237 | -700-03-24 09:43 | Venus Sup | — | 1.172933 | 951.10 | 0.164795 | +0.000008 | +0.26349 | -0.2733 | +24.8913 | +0.0007 | +0.0000 | -0.0011 |
| O238 | -500-02-28 06:34 | Mercury Inf | other | 3.365107 | 958.60 | 0.000177 | -0.000000 | -1.80795 | -4.9499 | -65.7092 | +0.0000 | +0.0000 | +0.0000 |
| C238 | -500-10-24 20:07 | Mercury Inf | — | 0.409559 | 973.56 | 0.000032 | -0.000000 | -2.38746 | +1.2737 | +12.8043 | +0.0000 | +0.0000 | -0.0022 |
| O239 | -450-05-16 15:11 | Neptune West | other | 90.000001 | 942.93 | 0.003869 | -0.003869 | -0.94642 | -3.0417 | -77.1341 | +0.0981 | +0.0000 | -0.0034 |
| C239 | -50-10-27 00:56 | Neptune West | — | 90.000000 | 972.97 | 0.003997 | -0.003996 | -1.00845 | +0.4218 | +10.0381 | +0.0951 | +0.0000 | -0.0032 |
| O240 | -450-05-18 15:45 | Uranus Opp | other | 179.840139 | 942.82 | 0.000005 | +0.000000 | -0.99340 | -2.8707 | -69.3537 | +0.0000 | +0.0000 | +0.0000 |
| C240 | -400-12-13 21:06 | Uranus Opp | — | 179.776514 | 975.88 | 0.000008 | +0.000000 | -1.06299 | -0.3806 | -8.5927 | +0.0000 | +0.0000 | +0.0000 |
| O241 | -450-06-15 04:06 | Jupiter East | other | 89.999998 | 943.19 | 0.003311 | +0.003312 | -0.87582 | -2.9789 | -81.6300 | -0.0908 | +0.0000 | +0.0190 |
| C241 | -950-04-15 23:57 | Jupiter East | — | 89.999996 | 945.88 | 0.003320 | +0.003321 | -0.88252 | +0.8444 | +22.9624 | -0.0903 | +0.0000 | +0.0189 |
| O242 | -450-08-18 09:45 | Uranus East | other | 90.000000 | 955.93 | 0.003851 | +0.003852 | -0.96635 | -2.5238 | -62.6800 | -0.0957 | +0.0000 | +0.0051 |
| C242 | -300-05-24 03:59 | Uranus East | — | 90.000003 | 942.80 | 0.003786 | +0.003787 | -0.93888 | -1.1718 | -29.9532 | -0.0968 | +0.0000 | +0.0056 |
| O243 | -450-10-05 08:04 | Jupiter Conj | other | 1.140045 | 969.37 | 0.349519 | -0.000017 | -0.78512 | -2.1493 | -65.7020 | +0.0005 | +0.0000 | -0.0001 |
| C243 | -800-03-15 06:01 | Jupiter Conj | — | 1.212850 | 953.28 | 0.318099 | +0.000010 | -0.73469 | -0.9047 | -29.5549 | -0.0004 | +0.0000 | +0.0001 |
| O244 | -450-10-07 10:33 | Mercury Sup | near | 0.414485 | 969.87 | 0.355890 | -0.000068 | +0.60619 | -2.0711 | +81.9980 | -0.0027 | +0.0000 | +0.0059 |
| C244 | -950-06-15 23:33 | Mercury Sup | — | 1.447678 | 943.61 | 0.076126 | +0.000005 | +1.16431 | +0.3484 | -7.1822 | +0.0001 | +0.0000 | -0.0003 |
| O245 | -400-01-30 20:40 | Saturn West | other | 89.999997 | 967.01 | 0.003721 | -0.003724 | -0.97038 | -5.6835 | -140.5675 | +0.0921 | +0.0000 | -0.0095 |
| C245 | -950-05-22 07:20 | Saturn West | — | 90.000005 | 942.44 | 0.003589 | -0.003591 | -0.91693 | +0.9766 | +25.5610 | +0.0940 | +0.0000 | -0.0108 |
| O246 | -400-02-04 11:02 | Mercury Inf | other | 3.853217 | 965.74 | 0.000234 | -0.000000 | -1.99957 | -7.2079 | -86.5138 | +0.0000 | +0.0000 | +0.0000 |
| C246 | -50-05-14 00:07 | Mercury Inf | — | 2.522121 | 943.63 | 0.000104 | +0.000000 | -1.51638 | -1.6988 | -26.8874 | +0.0000 | +0.0000 | +0.0001 |
| O247 | -400-03-01 11:07 | Neptune East | other | 90.000002 | 958.28 | 0.003934 | +0.003935 | -0.97836 | -6.0954 | -149.5250 | -0.0965 | +0.0000 | +0.0033 |
| C247 | -500-07-25 23:43 | Neptune East | — | 90.000002 | 950.04 | 0.003901 | +0.003904 | -0.96077 | +0.0977 | +2.4407 | -0.0975 | +0.0000 | +0.0033 |
| O248 | -400-03-06 20:26 | Uranus East | other | 90.000000 | 956.70 | 0.003850 | +0.003851 | -0.96956 | -3.8845 | -96.1542 | -0.0953 | +0.0000 | +0.0052 |
| C248 | -250-12-26 03:48 | Uranus East | — | 89.999999 | 974.62 | 0.003937 | +0.003938 | -1.00685 | -1.0385 | -24.7552 | -0.0939 | +0.0000 | +0.0048 |
| O249 | -400-03-11 16:10 | Jupiter West | other | 90.000000 | 955.35 | 0.003334 | -0.003334 | -0.89051 | -4.9684 | -133.9015 | +0.0898 | +0.0000 | -0.0194 |
| C249 | -250-12-03 21:30 | Jupiter West | — | 89.999998 | 976.40 | 0.003452 | -0.003453 | -0.94425 | -0.3926 | -9.9785 | +0.0878 | +0.0000 | -0.0176 |
| O250 | -400-04-12 10:32 | Mercury Sup | disc | 0.088122 | 947.56 | 1.237234 | +0.000770 | +1.21974 | -4.2114 | +82.8638 | +0.0152 | +0.0000 | -0.0486 |
| C250 | -550-11-04 14:26 | Mercury Sup | — | 0.694986 | 975.15 | 0.219535 | -0.000033 | +0.55413 | +0.3220 | -13.9483 | -0.0015 | +0.0000 | +0.0030 |
| O251 | -400-04-28 23:23 | Saturn Opp | other | 177.534365 | 944.74 | 0.000078 | +0.000000 | -1.02954 | -5.3768 | -125.3401 | -0.0000 | +0.0000 | +0.0000 |
| C251 | -850-01-15 16:04 | Saturn Opp | — | 179.060153 | 969.78 | 0.000030 | +0.000000 | -1.08739 | -0.7155 | -15.7918 | +0.0000 | +0.0000 | +0.0000 |
| O252 | -400-05-02 01:14 | Mars Conj | disc | 0.092712 | 944.32 | 1.782528 | +0.001376 | -0.27159 | -5.1182 | -452.2876 | -0.1223 | +0.0831 | +0.2162 |
| C252 | 2019-09-02 10:44 | Mars Conj | — | 1.082453 | 950.58 | 0.266026 | +0.000007 | -0.33092 | -0.1662 | -12.0515 | -0.0005 | +0.0000 | +0.0003 |
| O253 | -400-06-05 14:14 | Neptune Conj | other | 1.154443 | 942.71 | 0.384166 | +0.000022 | -0.91505 | -3.8194 | -100.1761 | -0.0006 | +0.0000 | +0.0000 |
| C253 | -850-09-11 13:23 | Neptune Conj | — | 1.682981 | 964.06 | 0.269786 | -0.000008 | -0.95761 | +0.3005 | +7.5321 | +0.0002 | +0.0000 | +0.0000 |
| O254 | -400-06-09 16:57 | Jupiter Opp | other | 179.883199 | 942.90 | 0.000003 | +0.000000 | -1.08093 | -3.4661 | -76.9580 | -0.0000 | +0.0000 | +0.0000 |
| C254 | -600-08-07 14:12 | Jupiter Opp | — | 178.544167 | 953.49 | 0.000041 | +0.000000 | -1.10593 | -0.3841 | -8.3353 | +0.0000 | +0.0000 | +0.0000 |
| O255 | -400-06-11 00:21 | Mercury Inf | other | 4.373344 | 942.98 | 0.000196 | +0.000000 | -1.59899 | -6.5939 | -98.9702 | +0.0000 | +0.0000 | +0.0000 |
| C255 | -900-02-06 12:01 | Mercury Inf | — | 3.852289 | 963.89 | 0.000226 | -0.000000 | -1.95207 | +1.6449 | +20.2229 | +0.0000 | +0.0000 | -0.0000 |
| O256 | -400-06-12 23:57 | Uranus Conj | disc | 0.173252 | 943.11 | 2.119748 | +0.000944 | -0.89486 | -3.4248 | -91.8527 | -0.0254 | +0.0048 | +0.0064 |
| C256 | -300-08-30 06:02 | Uranus Conj | — | 0.734694 | 959.03 | 0.602221 | +0.000007 | -0.92219 | -0.0651 | -1.6930 | -0.0002 | +0.0000 | +0.0000 |
| O257 | -400-07-26 14:16 | Mercury Sup | other | 1.789346 | 949.94 | 0.066977 | +0.000002 | +0.99305 | -2.9115 | +70.3659 | +0.0000 | +0.0000 | -0.0002 |
| C257 | -750-01-16 16:26 | Mercury Sup | — | 1.965253 | 969.71 | 0.068025 | -0.000002 | +0.82535 | -0.9000 | +26.1716 | -0.0000 | +0.0000 | +0.0001 |
| O258 | -400-07-28 23:33 | Saturn East | other | 90.000000 | 950.49 | 0.003652 | +0.003655 | -0.93694 | -2.8895 | -74.0166 | -0.0936 | +0.0000 | +0.0098 |
| C258 | -450-11-10 01:50 | Saturn East | — | 89.999997 | 975.63 | 0.003731 | +0.003734 | -0.98553 | -1.0031 | -24.4289 | -0.0909 | +0.0000 | +0.0100 |
| O259 | -400-09-06 23:26 | Jupiter East | other | 90.000000 | 961.57 | 0.003354 | +0.003354 | -0.90244 | -2.5607 | -68.1008 | -0.0892 | +0.0000 | +0.0194 |
| C259 | -700-05-15 11:04 | Jupiter East | — | 90.000001 | 942.77 | 0.003311 | +0.003312 | -0.87640 | -1.0214 | -27.9708 | -0.0907 | +0.0000 | +0.0189 |
| O260 | -400-09-09 05:18 | Neptune West | other | 89.999997 | 962.24 | 0.003950 | -0.003951 | -0.98585 | -3.1922 | -77.7119 | +0.0962 | +0.0000 | -0.0033 |
| C260 | -200-11-26 03:38 | Neptune West | — | 90.000001 | 976.41 | 0.004012 | -0.004013 | -1.01480 | -0.3799 | -8.9851 | +0.0949 | +0.0000 | -0.0031 |
| O261 | -400-10-04 00:57 | Venus Sup | other | 1.080894 | 968.97 | 0.184059 | -0.000008 | +0.25208 | -3.1038 | +295.5059 | -0.0008 | +0.0000 | +0.0010 |
| C261 | -600-12-07 03:45 | Venus Sup | near | 0.398011 | 976.25 | 0.508235 | -0.000116 | +0.23686 | -0.0961 | +9.7421 | -0.0117 | +0.0000 | +0.0159 |
| O262 | -400-11-30 20:28 | Mercury Sup | other | 1.551790 | 976.46 | 0.096937 | -0.000004 | +0.59013 | -1.5724 | +63.9491 | -0.0002 | +0.0000 | +0.0003 |
| C262 | -250-01-14 09:27 | Mercury Sup | — | 2.007865 | 971.24 | 0.067867 | -0.000003 | +0.78839 | +0.3852 | -11.7277 | -0.0001 | +0.0000 | +0.0002 |
| O263 | -400-12-25 04:02 | Jupiter Conj | near | 0.275124 | 974.57 | 1.446675 | -0.000462 | -0.78197 | -2.1989 | -67.4878 | +0.0142 | +0.0000 | -0.0027 |
| C263 | -800-03-15 06:01 | Jupiter Conj | — | 1.212850 | 953.28 | 0.318099 | +0.000010 | -0.73469 | -0.9047 | -29.5549 | -0.0004 | +0.0000 | +0.0001 |
| O264 | -400-12-27 17:15 | Mars West | other | 90.000000 | 974.20 | 0.002062 | -0.002063 | -0.53922 | -2.4528 | -109.1739 | +0.0918 | +0.0000 | -0.0923 |
| C264 | -500-09-29 04:21 | Mars West | — | 90.000003 | 968.02 | 0.001975 | -0.001975 | -0.56637 | -0.0793 | -3.3605 | +0.0837 | +0.0000 | -0.0904 |
| O265 | -350-01-20 06:35 | Uranus Conj | other | 0.595064 | 969.68 | 0.755567 | -0.000114 | -0.94988 | -2.4270 | -61.3205 | +0.0029 | +0.0000 | -0.0001 |
| C265 | -800-09-15 21:32 | Uranus Conj | — | 0.717561 | 965.28 | 0.620949 | -0.000039 | -0.93509 | -0.0401 | -1.0290 | +0.0010 | +0.0000 | -0.0001 |
| O266 | -350-02-02 01:49 | Mars West | other | 90.000003 | 966.44 | 0.001944 | -0.001945 | -0.45966 | -2.1420 | -111.8362 | +0.1015 | +0.0000 | -0.1127 |
| C266 | -500-09-29 04:21 | Mars West | — | 90.000003 | 968.02 | 0.001975 | -0.001975 | -0.56637 | -0.0793 | -3.3605 | +0.0837 | +0.0000 | -0.0904 |
| O267 | -350-02-18 21:45 | Jupiter Conj | other | 1.114698 | 961.65 | 0.349587 | -0.000010 | -0.74971 | -3.4271 | -109.7088 | +0.0003 | +0.0000 | -0.0001 |
| C267 | -600-01-15 20:46 | Jupiter Conj | — | 0.695106 | 970.37 | 0.567704 | -0.000085 | -0.76858 | +0.6893 | +21.5258 | +0.0026 | +0.0000 | -0.0005 |
| O268 | -350-03-23 14:29 | Neptune Opp | other | 178.051879 | 952.39 | 0.000066 | +0.000000 | -0.99924 | -3.8247 | -91.8633 | -0.0000 | +0.0000 | +0.0000 |
| C268 | -550-01-04 00:58 | Neptune Opp | — | 179.792809 | 972.83 | 0.000007 | +0.000000 | -1.04141 | +0.0710 | +1.6353 | +0.0000 | +0.0000 | +0.0000 |
| O269 | -350-04-06 23:22 | Saturn East | other | 89.999999 | 948.96 | 0.003608 | +0.003609 | -0.92956 | -3.6389 | -93.9518 | -0.0932 | +0.0000 | +0.0108 |
| C269 | -600-10-06 21:07 | Saturn East | — | 89.999999 | 970.20 | 0.003723 | +0.003723 | -0.97489 | +0.2716 | +6.6852 | -0.0917 | +0.0000 | +0.0098 |
| O270 | -350-04-26 02:14 | Uranus West | other | 90.000000 | 945.29 | 0.003814 | -0.003814 | -0.94601 | -3.2900 | -83.4671 | +0.0968 | +0.0000 | -0.0050 |
| C270 | -550-12-10 12:16 | Uranus West | — | 89.999999 | 976.06 | 0.003927 | -0.003927 | -1.00743 | +0.3348 | +7.9752 | +0.0935 | +0.0000 | -0.0052 |
| O271 | -350-05-03 13:10 | Venus Sup | near | 0.448724 | 944.30 | 0.424892 | +0.000100 | +0.27294 | -3.4714 | +305.2429 | +0.0088 | +0.0000 | -0.0124 |
| C271 | -600-12-07 03:45 | Venus Sup | near | 0.398011 | 976.25 | 0.508235 | -0.000116 | +0.23686 | -0.0961 | +9.7421 | -0.0117 | +0.0000 | +0.0159 |
| O272 | -350-06-15 12:53 | Jupiter West | other | 89.999999 | 943.18 | 0.003253 | -0.003254 | -0.86278 | -3.6284 | -100.9315 | +0.0905 | +0.0000 | -0.0209 |
| C272 | -50-10-17 01:06 | Jupiter West | — | 90.000002 | 971.05 | 0.003414 | -0.003414 | -0.93265 | +0.6944 | +17.8698 | +0.0879 | +0.0000 | -0.0182 |
| O273 | -350-09-11 04:58 | Mercury Sup | other | 1.252357 | 962.53 | 0.109955 | -0.000004 | +0.72728 | -1.9274 | +63.6050 | -0.0002 | +0.0000 | +0.0003 |
| C273 | -550-03-23 09:23 | Mercury Sup | — | 0.640860 | 951.97 | 0.174910 | +0.000012 | +1.15917 | -0.3359 | +6.9552 | +0.0002 | +0.0000 | -0.0008 |
| O274 | -350-09-27 01:02 | Neptune Conj | other | 1.834934 | 966.98 | 0.248212 | -0.000011 | -0.96379 | -3.1979 | -79.6330 | +0.0003 | +0.0000 | -0.0000 |
| C274 | -950-01-25 11:31 | Neptune Conj | — | 0.585875 | 966.95 | 0.777396 | -0.000066 | -0.96423 | -0.8109 | -20.1838 | +0.0016 | +0.0000 | -0.0001 |
| O275 | -350-10-07 12:19 | Mars East | other | 89.999987 | 969.62 | 0.001710 | +0.001711 | -0.34887 | -2.0757 | -142.7950 | -0.1177 | +0.0000 | +0.1658 |
| C275 | -600-12-23 10:25 | Mars East | — | 90.000000 | 974.59 | 0.001959 | +0.001959 | -0.48509 | -0.3290 | -16.2753 | -0.0970 | +0.0000 | +0.1078 |
| O276 | -350-10-24 05:31 | Uranus East | other | 90.000001 | 973.13 | 0.003933 | +0.003933 | -1.00292 | -3.4846 | -83.3869 | -0.0941 | +0.0000 | +0.0047 |
| C276 | -100-10-16 23:46 | Uranus East | — | 89.999998 | 971.25 | 0.003924 | +0.003925 | -0.99911 | -1.2206 | -29.3205 | -0.0943 | +0.0000 | +0.0048 |
| O277 | -350-12-06 21:16 | Jupiter East | other | 90.000000 | 976.31 | 0.003394 | +0.003395 | -0.93053 | -3.0910 | -79.7222 | -0.0876 | +0.0000 | +0.0194 |
| C277 | -800-12-29 20:40 | Jupiter East | — | 89.999997 | 973.32 | 0.003388 | +0.003389 | -0.92721 | +1.0885 | +28.1741 | -0.0877 | +0.0000 | +0.0193 |
| O278 | -300-01-10 07:13 | Neptune Conj | disc | 0.027545 | 972.03 | 0.340295 | -0.001320 | -0.97774 | -3.1396 | -77.0668 | +0.0325 | -0.1593 | -0.1533 |
| C278 | -850-09-11 13:23 | Neptune Conj | — | 1.682981 | 964.06 | 0.269786 | -0.000008 | -0.95761 | +0.3005 | +7.5321 | +0.0002 | +0.0000 | +0.0000 |
| O279 | -300-01-31 03:56 | Jupiter East | other | 89.999999 | 967.18 | 0.003374 | +0.003375 | -0.91827 | -3.7378 | -97.6914 | -0.0882 | +0.0000 | +0.0191 |
| C279 | -900-07-06 08:32 | Jupiter East | — | 90.000001 | 946.54 | 0.003318 | +0.003319 | -0.87976 | +0.3461 | +9.4407 | -0.0905 | +0.0000 | +0.0191 |
| O280 | -300-03-10 11:50 | Saturn Conj | other | 2.206185 | 955.97 | 0.190127 | +0.000003 | -0.85115 | -2.8058 | -79.1167 | -0.0001 | +0.0000 | +0.0000 |
| C280 | -800-03-18 19:01 | Saturn Conj | — | 2.293159 | 952.33 | 0.181921 | +0.000005 | -0.84226 | -0.7803 | -22.2339 | -0.0001 | +0.0000 | +0.0000 |
| O281 | -300-05-24 06:24 | Jupiter Conj | near | 0.400171 | 942.80 | 0.957741 | +0.000176 | -0.72454 | -2.2920 | -75.9220 | -0.0058 | +0.0000 | +0.0011 |
| C281 | -800-03-15 06:01 | Jupiter Conj | — | 1.212850 | 953.28 | 0.318099 | +0.000010 | -0.73469 | -0.9047 | -29.5549 | -0.0004 | +0.0000 | +0.0001 |
| O282 | -300-06-22 19:28 | Saturn West | other | 89.999994 | 943.95 | 0.003587 | -0.003590 | -0.91836 | -3.7848 | -98.9107 | +0.0938 | +0.0000 | -0.0110 |
| C282 | -450-05-16 13:41 | Saturn West | — | 90.000002 | 942.94 | 0.003595 | -0.003596 | -0.91842 | -0.8166 | -21.3399 | +0.0940 | +0.0000 | -0.0107 |
| O283 | -300-09-15 17:35 | Jupiter West | other | 89.999999 | 963.83 | 0.003369 | -0.003369 | -0.91523 | -2.6226 | -68.7732 | +0.0883 | +0.0000 | -0.0189 |
| C283 | -800-07-10 13:43 | Jupiter West | — | 90.000003 | 947.21 | 0.003273 | -0.003274 | -0.87372 | -0.5770 | -15.8482 | +0.0900 | +0.0000 | -0.0205 |
| O284 | -300-10-12 21:02 | Neptune East | other | 90.000000 | 970.82 | 0.003988 | +0.003989 | -1.00289 | -2.8482 | -68.1595 | -0.0955 | +0.0000 | +0.0032 |
| C284 | -50-04-19 19:51 | Neptune East | — | 89.999999 | 947.01 | 0.003887 | +0.003888 | -0.95455 | -0.5138 | -12.9186 | -0.0978 | +0.0000 | +0.0034 |
| O285 | -250-08-12 03:12 | Mars West | other | 89.999997 | 953.74 | 0.001731 | -0.001732 | -0.46185 | -2.5672 | -133.4048 | +0.0900 | +0.0000 | -0.1205 |
| C285 | -950-01-21 04:27 | Mars West | — | 90.000003 | 968.11 | 0.001966 | -0.001967 | -0.47282 | -0.4563 | -23.1617 | +0.0998 | +0.0000 | -0.1088 |
| O286 | -250-08-17 18:19 | Jupiter Conj | other | 1.063378 | 955.25 | 0.368746 | +0.000001 | -0.76037 | -2.1173 | -66.8312 | -0.0000 | +0.0000 | +0.0000 |
| C286 | -600-01-15 20:46 | Jupiter Conj | — | 0.695106 | 970.37 | 0.567704 | -0.000085 | -0.76858 | +0.6893 | +21.5258 | +0.0026 | +0.0000 | -0.0005 |
| O287 | -200-01-19 18:49 | Jupiter West | other | 90.000000 | 970.19 | 0.003421 | -0.003421 | -0.92811 | -2.7890 | -72.1222 | +0.0885 | +0.0000 | -0.0180 |
| C287 | -800-07-10 13:43 | Jupiter West | — | 90.000003 | 947.21 | 0.003273 | -0.003274 | -0.87372 | -0.5770 | -15.8482 | +0.0900 | +0.0000 | -0.0205 |
| O288 | -200-02-14 08:43 | Saturn Opp | other | 177.891984 | 963.48 | 0.000067 | +0.000000 | -1.07343 | -4.2232 | -94.4229 | +0.0000 | +0.0000 | +0.0000 |
| C288 | -700-02-21 20:10 | Saturn Opp | — | 177.637446 | 959.91 | 0.000075 | +0.000000 | -1.06480 | -1.1639 | -26.2343 | +0.0000 | +0.0000 | +0.0000 |
| O289 | -200-03-22 14:25 | Mars East | other | 90.000002 | 952.95 | 0.002003 | +0.002005 | -0.55062 | -2.4778 | -107.9991 | -0.0874 | +0.0000 | +0.0891 |
| C289 | -800-03-12 02:55 | Mars East | — | 89.999989 | 954.16 | 0.002009 | +0.002011 | -0.55237 | -0.1855 | -8.0598 | -0.0873 | +0.0000 | +0.0888 |
| O290 | -200-04-16 10:31 | Jupiter Opp | other | 178.545944 | 947.18 | 0.000041 | +0.000000 | -1.08865 | -3.6785 | -81.0944 | +0.0000 | +0.0000 | +0.0000 |
| C290 | -800-10-06 03:04 | Jupiter Opp | — | 178.322001 | 970.50 | 0.000048 | +0.000000 | -1.14533 | -0.4747 | -9.9465 | -0.0000 | +0.0000 | +0.0000 |
| O291 | -200-05-09 21:14 | Uranus Opp | other | 179.742825 | 943.73 | 0.000009 | +0.000000 | -0.99537 | -2.7250 | -65.7039 | -0.0000 | +0.0000 | +0.0000 |
| C291 | -500-10-06 16:35 | Uranus Opp | — | 179.339108 | 969.91 | 0.000023 | +0.000000 | -1.04855 | -0.3464 | -7.9290 | -0.0000 | +0.0000 | +0.0000 |
| O292 | -200-05-13 21:23 | Saturn East | other | 90.000005 | 943.36 | 0.003599 | +0.003601 | -0.92047 | -3.3157 | -86.4537 | -0.0939 | +0.0000 | +0.0106 |
| C292 | -850-04-14 02:18 | Saturn East | — | 89.999995 | 946.42 | 0.003603 | +0.003604 | -0.92513 | -0.4502 | -11.6803 | -0.0935 | +0.0000 | +0.0108 |
| O293 | -200-05-22 01:48 | Neptune East | other | 90.000003 | 942.88 | 0.003870 | +0.003872 | -0.94624 | -3.4988 | -88.7418 | -0.0982 | +0.0000 | +0.0034 |
| C293 | -650-08-27 07:48 | Neptune East | — | 90.000004 | 959.03 | 0.003939 | +0.003941 | -0.97854 | -0.4076 | -9.9981 | -0.0967 | +0.0000 | +0.0033 |
| O294 | -200-06-13 04:57 | Mercury Sup | other | 1.356879 | 943.01 | 0.080217 | +0.000006 | +1.19152 | -4.0007 | +80.5847 | +0.0001 | +0.0000 | -0.0004 |
| C294 | -100-09-09 11:37 | Mercury Sup | — | 1.305434 | 961.45 | 0.104457 | -0.000004 | +0.74453 | -0.1988 | +6.4093 | -0.0002 | +0.0000 | +0.0003 |
| O295 | -200-07-15 15:36 | Jupiter East | other | 90.000000 | 947.20 | 0.003320 | +0.003321 | -0.88088 | -3.5518 | -96.7697 | -0.0905 | +0.0000 | +0.0191 |
| C295 | -600-11-02 04:50 | Jupiter East | — | 90.000000 | 975.02 | 0.003389 | +0.003390 | -0.92598 | -0.8872 | -22.9960 | -0.0879 | +0.0000 | +0.0195 |
| O296 | -200-08-05 21:06 | Venus Sup | other | 1.334028 | 952.01 | 0.144447 | +0.000005 | +0.27265 | -1.8679 | +164.4268 | +0.0004 | +0.0000 | -0.0006 |
| C296 | -700-03-24 09:43 | Venus Sup | — | 1.172933 | 951.10 | 0.164795 | +0.000008 | +0.26349 | -0.2733 | +24.8913 | +0.0007 | +0.0000 | -0.0011 |
| O297 | -200-08-09 20:40 | Uranus East | other | 90.000000 | 953.04 | 0.003838 | +0.003838 | -0.96047 | -2.4418 | -61.0148 | -0.0959 | +0.0000 | +0.0052 |
| C297 | -1000-01-10 23:36 | Uranus East | — | 90.000002 | 970.63 | 0.003918 | +0.003918 | -0.99896 | +0.6200 | +14.8945 | -0.0941 | +0.0000 | +0.0049 |
| O298 | -200-08-25 13:12 | Saturn Conj | other | 1.874749 | 957.45 | 0.224883 | -0.000000 | -0.85827 | -2.3659 | -66.1574 | +0.0000 | +0.0000 | +0.0000 |
| C298 | -600-01-01 02:56 | Saturn Conj | disc | 0.141591 | 973.35 | 1.864449 | -0.001299 | -0.89813 | -0.8982 | -24.0009 | +0.0348 | -0.0221 | -0.0277 |
| O299 | -200-08-26 06:45 | Neptune Conj | other | 1.257048 | 957.66 | 0.358716 | -0.000001 | -0.94462 | -2.5456 | -64.6774 | +0.0000 | +0.0000 | -0.0000 |
| C299 | -500-10-27 03:23 | Neptune Conj | — | 1.876449 | 973.94 | 0.244525 | -0.000012 | -0.97858 | -1.0326 | -25.3240 | +0.0003 | +0.0000 | -0.0000 |
| O300 | -200-10-05 10:33 | Mercury Sup | near | 0.508814 | 968.82 | 0.287697 | -0.000028 | +0.61834 | -2.9470 | +114.3841 | -0.0011 | +0.0000 | +0.0024 |
| C300 | -850-09-13 18:05 | Mercury Sup | — | 1.132666 | 964.68 | 0.123926 | -0.000006 | +0.69381 | -0.3500 | +12.1054 | -0.0002 | +0.0000 | +0.0005 |
| O301 | -150-01-07 18:29 | Saturn East | other | 90.000002 | 972.70 | 0.003700 | +0.003704 | -0.97753 | -3.5048 | -86.0499 | -0.0910 | +0.0000 | +0.0105 |
| C301 | -750-09-04 14:58 | Saturn East | — | 90.000004 | 961.73 | 0.003696 | +0.003696 | -0.95907 | +1.1161 | +27.9289 | -0.0925 | +0.0000 | +0.0097 |
| O302 | -150-02-17 09:12 | Mars Conj | other | 1.007459 | 962.66 | 0.271474 | -0.000008 | -0.21782 | -3.7575 | -414.0051 | +0.0008 | +0.0000 | -0.0006 |
| C302 | 2077-05-15 20:36 | Mars Conj | disc | 0.106253 | 948.89 | 2.082866 | +0.000756 | -0.24692 | +0.2776 | +26.9778 | -0.0739 | +0.0181 | +0.0801 |
| O303 | -150-02-27 14:51 | Uranus East | other | 90.000000 | 959.64 | 0.003864 | +0.003865 | -0.97563 | -4.2202 | -103.8144 | -0.0951 | +0.0000 | +0.0052 |
| C303 | -50-05-15 23:35 | Uranus East | — | 90.000000 | 943.47 | 0.003789 | +0.003790 | -0.94054 | -0.1059 | -2.7035 | -0.0967 | +0.0000 | +0.0055 |
| O304 | -150-03-06 12:41 | Venus Sup | other | 1.369266 | 957.63 | 0.142923 | +0.000005 | +0.25615 | -4.2937 | +402.3085 | +0.0004 | +0.0000 | -0.0006 |
| C304 | -700-03-24 09:43 | Venus Sup | — | 1.172933 | 951.10 | 0.164795 | +0.000008 | +0.26349 | -0.2733 | +24.8913 | +0.0007 | +0.0000 | -0.0011 |
| O305 | -150-03-12 06:02 | Neptune West | other | 89.999997 | 956.04 | 0.003925 | -0.003926 | -0.97217 | -4.4975 | -111.0311 | +0.0969 | +0.0000 | -0.0033 |
| C305 | -800-03-27 20:58 | Neptune West | — | 89.999997 | 950.08 | 0.003900 | -0.003900 | -0.96012 | +0.1557 | +3.8931 | +0.0975 | +0.0000 | -0.0033 |
| O306 | -150-04-12 04:36 | Mercury Sup | disc | 0.138147 | 948.26 | 0.790412 | +0.000326 | +1.21096 | -3.6380 | +72.1009 | +0.0065 | +0.0000 | -0.0208 |
| C306 | -750-05-04 17:53 | Mercury Sup | — | 0.532776 | 943.61 | 0.200171 | +0.000037 | +1.24201 | +0.8815 | -17.0332 | +0.0007 | +0.0000 | -0.0023 |
| O307 | -150-04-15 08:35 | Jupiter West | other | 90.000000 | 947.62 | 0.003287 | -0.003286 | -0.87108 | -3.7543 | -103.4396 | +0.0905 | +0.0000 | -0.0203 |
| C307 | -550-08-14 05:49 | Jupiter West | — | 90.000002 | 954.98 | 0.003317 | -0.003317 | -0.89374 | -0.6976 | -18.7321 | +0.0891 | +0.0000 | -0.0198 |
| O308 | -150-04-19 05:16 | Saturn Conj | other | 2.164829 | 946.87 | 0.191218 | +0.000005 | -0.82891 | -3.4043 | -98.5657 | -0.0002 | +0.0000 | +0.0000 |
| C308 | -250-12-05 18:54 | Saturn Conj | — | 0.938552 | 976.35 | 0.461292 | -0.000061 | -0.90317 | +0.2052 | +5.4517 | +0.0016 | +0.0000 | -0.0002 |
| O309 | -150-06-05 08:53 | Uranus Conj | disc | 0.084672 | 942.71 | 1.035167 | +0.000829 | -0.89494 | -4.2869 | -114.9649 | -0.0223 | +0.0874 | +0.0932 |
| C309 | -700-11-26 14:16 | Uranus Conj | disc | 0.032081 | 976.62 | 0.405091 | -0.001201 | -0.96411 | +0.9631 | +23.9760 | +0.0300 | -0.1469 | -0.1385 |
| O310 | -150-06-12 13:58 | Neptune Opp | other | 178.937689 | 943.01 | 0.000036 | +0.000000 | -0.97900 | -3.2269 | -79.1063 | +0.0000 | +0.0000 | +0.0000 |
| C310 | -250-11-05 01:22 | Neptune Opp | — | 178.102784 | 974.79 | 0.000066 | +0.000000 | -1.04562 | -0.4813 | -11.0464 | +0.0000 | +0.0000 | +0.0000 |
| O311 | -150-07-14 20:55 | Jupiter Opp | other | 179.139962 | 946.95 | 0.000024 | +0.000000 | -1.09057 | -3.5423 | -77.9542 | +0.0000 | +0.0000 | +0.0000 |
| C311 | -950-01-18 07:55 | Jupiter Opp | — | 178.868390 | 968.86 | 0.000033 | +0.000000 | -1.13681 | +1.4092 | +29.7507 | +0.0000 | +0.0000 | +0.0000 |
| O312 | -150-08-02 05:14 | Saturn West | other | 89.999997 | 950.89 | 0.003606 | -0.003608 | -0.93244 | -2.9517 | -75.9724 | +0.0929 | +0.0000 | -0.0111 |
| C312 | -900-02-03 22:18 | Saturn West | — | 89.999992 | 964.65 | 0.003711 | -0.003714 | -0.96505 | -0.9387 | -23.3453 | +0.0924 | +0.0000 | -0.0095 |
| O313 | -150-09-10 20:09 | Uranus West | other | 90.000000 | 961.90 | 0.003873 | -0.003872 | -0.97916 | -3.9654 | -97.1957 | +0.0949 | +0.0000 | -0.0052 |
| C313 | -900-10-03 12:13 | Uranus West | — | 90.000002 | 970.16 | 0.003903 | -0.003903 | -0.99628 | +0.7171 | +17.2756 | +0.0940 | +0.0000 | -0.0052 |
| O314 | -150-09-12 03:43 | Neptune East | other | 90.000000 | 962.28 | 0.003953 | +0.003954 | -0.98484 | -4.2676 | -103.9990 | -0.0964 | +0.0000 | +0.0032 |
| C314 | -600-12-14 05:13 | Neptune East | — | 90.000000 | 975.67 | 0.004008 | +0.004010 | -1.01392 | -0.6028 | -14.2675 | -0.0949 | +0.0000 | +0.0032 |
| O315 | -150-10-10 19:05 | Jupiter East | other | 90.000000 | 969.91 | 0.003374 | +0.003375 | -0.91616 | -4.8557 | -127.2009 | -0.0884 | +0.0000 | +0.0195 |
| C315 | -650-08-06 10:23 | Jupiter East | — | 90.000002 | 953.08 | 0.003333 | +0.003333 | -0.88945 | -0.7840 | -21.1540 | -0.0899 | +0.0000 | +0.0192 |
| O316 | -150-11-17 11:20 | Mars West | other | 90.000001 | 975.88 | 0.002097 | -0.002098 | -0.58883 | -3.0595 | -124.7028 | +0.0855 | +0.0000 | -0.0834 |
| C316 | -500-09-29 04:21 | Mars West | — | 90.000003 | 968.02 | 0.001975 | -0.001975 | -0.56637 | -0.0793 | -3.3605 | +0.0837 | +0.0000 | -0.0904 |
| O317 | -150-11-29 18:05 | Mercury Sup | other | 1.482179 | 976.37 | 0.101922 | -0.000006 | +0.58072 | -3.0102 | +124.4043 | -0.0002 | +0.0000 | +0.0005 |
| C317 | -950-06-15 23:33 | Mercury Sup | — | 1.447678 | 943.61 | 0.076126 | +0.000005 | +1.16431 | +0.3484 | -7.1822 | +0.0001 | +0.0000 | -0.0003 |
| O318 | -150-12-20 11:55 | Venus Inf | other | 4.332261 | 975.37 | 0.000058 | -0.000000 | -1.63509 | -4.5739 | -67.1359 | +0.0000 | +0.0000 | -0.0000 |
| C318 | -800-04-19 08:54 | Venus Inf | — | 4.375058 | 945.48 | 0.000061 | +0.000000 | -1.58847 | -1.0919 | -16.4966 | +0.0000 | +0.0000 | +0.0000 |
| O319 | -100-03-26 01:41 | Jupiter Conj | other | 1.149952 | 952.34 | 0.335151 | +0.000011 | -0.73298 | -3.2413 | -106.1300 | -0.0003 | +0.0000 | +0.0001 |
| C319 | -800-03-15 06:01 | Jupiter Conj | — | 1.212850 | 953.28 | 0.318099 | +0.000010 | -0.73469 | -0.9047 | -29.5549 | -0.0004 | +0.0000 | +0.0001 |
| O320 | -100-04-18 08:43 | Uranus West | other | 90.000000 | 947.04 | 0.003820 | -0.003820 | -0.94949 | -2.5578 | -64.6531 | +0.0965 | +0.0000 | -0.0051 |
| C320 | -950-03-03 05:49 | Uranus West | — | 90.000000 | 956.34 | 0.003855 | -0.003855 | -0.96744 | -0.2861 | -7.0977 | +0.0956 | +0.0000 | -0.0051 |
| O321 | -100-07-08 17:44 | Mars East | other | 89.999999 | 945.83 | 0.001682 | +0.001682 | -0.41267 | -1.2406 | -72.1526 | -0.0978 | +0.0000 | +0.1358 |
| C321 | -800-03-12 02:55 | Mars East | — | 89.999989 | 954.16 | 0.002009 | +0.002011 | -0.55237 | -0.1855 | -8.0598 | -0.0873 | +0.0000 | +0.0888 |
| O322 | -100-09-30 02:45 | Saturn East | other | 89.999999 | 967.25 | 0.003715 | +0.003715 | -0.96946 | -3.2908 | -81.4679 | -0.0920 | +0.0000 | +0.0097 |
| C322 | -450-11-10 01:50 | Saturn East | — | 89.999997 | 975.63 | 0.003731 | +0.003734 | -0.98553 | -1.0031 | -24.4289 | -0.0909 | +0.0000 | +0.0100 |
| O323 | -50-02-14 08:15 | Uranus Opp | other | 179.196518 | 963.75 | 0.000027 | +0.000000 | -1.03822 | -3.2041 | -74.0669 | -0.0000 | +0.0000 | +0.0000 |
| C323 | -700-05-25 19:58 | Uranus Opp | — | 179.934094 | 942.48 | 0.000002 | +0.000000 | -0.99229 | -0.1392 | -3.3668 | +0.0000 | +0.0000 | +0.0000 |
| O324 | -50-03-21 19:27 | Mercury Sup | other | 0.746995 | 953.71 | 0.151888 | +0.000012 | +1.13789 | -3.0632 | +64.6073 | +0.0002 | +0.0000 | -0.0008 |
| C324 | -950-03-03 08:11 | Mercury Sup | — | 1.123399 | 956.31 | 0.103607 | +0.000001 | +1.08892 | +0.2967 | -6.5387 | +0.0000 | +0.0000 | -0.0001 |
| O325 | -50-06-18 18:26 | Saturn East | other | 89.999995 | 943.41 | 0.003611 | +0.003615 | -0.92084 | -2.5381 | -66.1511 | -0.0942 | +0.0000 | +0.0103 |
| C325 | -600-10-06 21:07 | Saturn East | — | 89.999999 | 970.20 | 0.003723 | +0.003723 | -0.97489 | +0.2716 | +6.6852 | -0.0917 | +0.0000 | +0.0098 |
| O326 | -50-07-03 21:51 | Mars Conj | other | 1.041306 | 944.99 | 0.273485 | +0.000032 | -0.31786 | -1.7849 | -134.7663 | -0.0023 | +0.0000 | +0.0014 |
| C326 | 1953-07-08 21:00 | Mars Conj | — | 0.952671 | 943.48 | 0.295248 | +0.000022 | -0.29782 | +0.3457 | +27.8578 | -0.0018 | +0.0000 | +0.0011 |

</details>

<details>
<summary>Pairs for outliers in 0…950</summary>

| Pair | NAOJ TT | Event | Group | Sep (°) | Radius (″) | Bend (″) | δλ (″) | Rate (°/day) | Miss (″) | Stock (s) | ΔOff (s) | ΔFloor (s) | ΔStar (s) |
|---:|:---|:---|:---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| O327 | 0-06-10 20:48 | Venus Sup | near | 0.430852 | 942.90 | 0.440691 | +0.000119 | +0.27746 | -0.8993 | +77.7854 | +0.0103 | +0.0000 | -0.0146 |
| C327 | 150-09-15 17:09 | Venus Sup | — | 1.322807 | 962.38 | 0.148516 | -0.000007 | +0.26098 | -0.1885 | +17.3344 | -0.0006 | +0.0000 | +0.0008 |
| O328 | 50-02-08 16:47 | Mars East | other | 90.000007 | 965.55 | 0.002024 | +0.002026 | -0.53853 | -3.1121 | -138.6908 | -0.0903 | +0.0000 | +0.0925 |
| C328 | 250-10-22 20:24 | Mars East | — | 89.999996 | 971.62 | 0.001734 | +0.001735 | -0.35738 | -0.0814 | -5.4694 | -0.1165 | +0.0000 | +0.1607 |
| O329 | 50-02-18 07:31 | Jupiter West | other | 90.000000 | 962.89 | 0.003380 | -0.003380 | -0.90918 | -2.9040 | -76.6583 | +0.0892 | +0.0000 | -0.0187 |
| C329 | 0-12-31 20:00 | Jupiter West | — | 90.000002 | 974.06 | 0.003442 | -0.003442 | -0.93757 | +0.2234 | +5.7177 | +0.0881 | +0.0000 | -0.0177 |
| O330 | 50-02-27 21:44 | Mercury Sup | other | 1.330516 | 960.15 | 0.090282 | +0.000001 | +1.03129 | -3.0016 | +69.8527 | +0.0000 | +0.0000 | -0.0000 |
| C330 | 800-02-25 16:28 | Mercury Sup | — | 1.484381 | 962.95 | 0.083031 | -0.000002 | +0.98286 | -0.9155 | +22.3540 | -0.0000 | +0.0000 | +0.0002 |
| O331 | 50-05-08 23:59 | Saturn West | other | 90.000000 | 944.21 | 0.003607 | -0.003607 | -0.92170 | -2.7737 | -72.2243 | +0.0939 | +0.0000 | -0.0104 |
| C331 | 950-12-23 15:36 | Saturn West | — | 89.999997 | 975.61 | 0.003740 | -0.003743 | -0.98630 | -0.4671 | -11.3672 | +0.0911 | +0.0000 | -0.0098 |
| O332 | 50-06-12 22:59 | Mercury Sup | other | 1.325370 | 942.97 | 0.081848 | +0.000005 | +1.19957 | -3.0761 | +61.5437 | +0.0001 | +0.0000 | -0.0004 |
| C332 | 900-05-20 04:38 | Mercury Sup | — | 0.763157 | 944.15 | 0.139820 | +0.000019 | +1.24424 | -0.5444 | +10.5004 | +0.0004 | +0.0000 | -0.0012 |
| O333 | 50-10-14 01:10 | Mars Conj | near | 0.308224 | 970.15 | 0.932940 | -0.000230 | -0.30249 | -1.1370 | -90.2088 | +0.0183 | +0.0000 | -0.0117 |
| C333 | 1951-05-22 13:22 | Mars Conj | disc | 0.220114 | 947.51 | 1.251966 | +0.000337 | -0.25269 | +0.0301 | +2.8560 | -0.0320 | +0.0000 | +0.0216 |
| O334 | 50-12-04 00:38 | Jupiter Conj | disc | 0.208165 | 976.30 | 1.924298 | -0.000616 | -0.79153 | -2.1890 | -66.3726 | +0.0187 | +0.0000 | -0.0035 |
| C334 | 350-02-28 10:44 | Jupiter Conj | — | 1.130798 | 960.84 | 0.344220 | -0.000001 | -0.74787 | +0.2965 | +9.5138 | +0.0000 | +0.0000 | -0.0000 |
| O335 | 150-02-05 03:04 | Mercury Sup | other | 1.805679 | 966.81 | 0.071350 | -0.000002 | +0.89736 | -2.5964 | +69.4400 | -0.0000 | +0.0000 | +0.0002 |
| C335 | 900-09-04 21:18 | Mercury Sup | — | 1.478349 | 957.42 | 0.088696 | +0.000002 | +0.81582 | +0.8852 | -26.0404 | +0.0001 | +0.0000 | -0.0001 |
| O336 | 150-05-15 00:27 | Mars East | other | 89.999999 | 943.75 | 0.001872 | +0.001872 | -0.50959 | -1.9956 | -93.9853 | -0.0882 | +0.0000 | +0.1006 |
| C336 | 250-10-22 20:24 | Mars East | — | 89.999996 | 971.62 | 0.001734 | +0.001735 | -0.35738 | -0.0814 | -5.4694 | -0.1165 | +0.0000 | +0.1607 |
| O337 | 200-04-15 13:13 | Venus Sup | slow | 0.828567 | 948.25 | 0.231937 | +0.000022 | +0.26757 | +0.8210 | -73.6389 | +0.0020 | +0.0000 | -0.0028 |
| C337 | 400-02-15 22:25 | Venus Sup | — | 1.422540 | 964.58 | 0.139321 | -0.000003 | +0.24877 | -0.1287 | +12.4118 | -0.0003 | +0.0000 | +0.0004 |
| O338 | 200-05-14 07:10 | Mars Conj | near | 0.319662 | 943.83 | 0.869854 | +0.000281 | -0.27537 | +1.1374 | +99.1313 | -0.0245 | +0.0000 | +0.0160 |
| C338 | 1947-01-06 07:16 | Mars Conj | — | 0.907661 | 975.56 | 0.309367 | -0.000033 | -0.24976 | -0.0623 | -5.9865 | +0.0031 | +0.0000 | -0.0022 |
| O339 | 200-07-27 07:54 | Jupiter Conj | other | 0.769267 | 948.94 | 0.505084 | +0.000041 | -0.74653 | +2.5558 | +82.1670 | -0.0013 | +0.0000 | +0.0002 |
| C339 | 150-04-30 07:42 | Jupiter Conj | — | 0.811708 | 945.62 | 0.472048 | +0.000041 | -0.72415 | -0.2222 | -7.3626 | -0.0014 | +0.0000 | +0.0002 |
| O340 | 200-10-30 02:21 | Mercury Sup | near | 0.372746 | 973.13 | 0.406315 | -0.000071 | +0.56276 | +1.8911 | -80.6482 | -0.0030 | +0.0000 | +0.0064 |
| C340 | 250-08-15 23:45 | Mercury Sup | — | 1.718366 | 953.45 | 0.072808 | +0.000001 | +0.90720 | +0.4937 | -13.0599 | +0.0000 | +0.0000 | -0.0001 |
| O341 | 200-12-08 17:21 | Saturn East | other | 90.000011 | 976.22 | 0.003725 | +0.003729 | -0.98513 | +2.8478 | +69.3791 | -0.0908 | +0.0000 | +0.0102 |
| C341 | 150-03-29 13:15 | Saturn East | — | 90.000000 | 952.26 | 0.003619 | +0.003619 | -0.93589 | +0.1032 | +2.6458 | -0.0928 | +0.0000 | +0.0109 |
| O342 | 250-01-11 23:42 | Mercury Sup | other | 2.037143 | 972.51 | 0.068145 | -0.000004 | +0.75180 | +2.5512 | -81.4441 | -0.0001 | +0.0000 | +0.0003 |
| C342 | 100-07-24 19:56 | Mercury Sup | — | 1.778213 | 948.56 | 0.066329 | +0.000003 | +1.02450 | -0.0744 | +1.7432 | +0.0001 | +0.0000 | -0.0002 |
| O343 | 250-12-24 01:18 | Mercury Sup | other | 1.941258 | 975.33 | 0.075088 | -0.000004 | +0.65497 | +2.0072 | -73.5518 | -0.0001 | +0.0000 | +0.0003 |
| C343 | 300-10-02 13:15 | Mercury Sup | — | 0.684683 | 966.74 | 0.210319 | -0.000023 | +0.64547 | -0.1076 | +3.9997 | -0.0008 | +0.0000 | +0.0019 |
| O344 | 300-08-26 14:40 | Mars Conj | slow | 1.035280 | 956.38 | 0.279098 | -0.000006 | -0.32999 | +0.8746 | +63.6121 | +0.0004 | +0.0000 | -0.0003 |
| C344 | 2098-09-04 12:05 | Mars Conj | — | 1.066265 | 951.02 | 0.270235 | +0.000003 | -0.33124 | +0.2308 | +16.7230 | -0.0002 | +0.0000 | +0.0001 |
| O345 | 300-12-31 05:04 | Venus Sup | other | 0.907913 | 974.41 | 0.222080 | -0.000019 | +0.23825 | +1.1077 | -111.5826 | -0.0020 | +0.0000 | +0.0025 |
| C345 | 950-01-26 16:14 | Venus Sup | — | 1.298557 | 970.68 | 0.154262 | -0.000009 | +0.24259 | -0.2458 | +24.3210 | -0.0009 | +0.0000 | +0.0012 |
| O346 | 350-01-02 14:35 | Saturn East | other | 90.000002 | 974.20 | 0.003709 | +0.003713 | -0.98057 | +3.1021 | +75.9250 | -0.0909 | +0.0000 | +0.0104 |
| C346 | 500-02-10 11:24 | Saturn East | — | 89.999993 | 966.31 | 0.003670 | +0.003672 | -0.96424 | -0.3526 | -8.7770 | -0.0914 | +0.0000 | +0.0108 |
| O347 | 350-11-21 23:31 | Uranus Opp | other | 179.925588 | 975.67 | 0.000003 | +0.000000 | -1.06239 | +3.0459 | +68.8092 | -0.0000 | +0.0000 | +0.0000 |
| C347 | 450-01-28 14:09 | Uranus Opp | — | 179.267945 | 969.32 | 0.000025 | +0.000000 | -1.05047 | +0.5152 | +11.7697 | -0.0000 | +0.0000 | +0.0000 |
| O348 | 350-12-16 07:58 | Jupiter East | other | 89.999998 | 975.88 | 0.003392 | +0.003393 | -0.93015 | +2.4131 | +62.2637 | -0.0876 | +0.0000 | +0.0194 |
| C348 | 400-02-09 10:50 | Jupiter East | — | 89.999999 | 966.32 | 0.003372 | +0.003372 | -0.91747 | +0.7339 | +19.1992 | -0.0882 | +0.0000 | +0.0191 |
| O349 | 450-03-04 01:50 | Mars Conj | other | 0.869774 | 960.03 | 0.314000 | -0.000001 | -0.21960 | +1.1144 | +121.7923 | +0.0002 | +0.0000 | -0.0000 |
| C349 | 1150-07-25 08:33 | Mars Conj | — | 1.148155 | 946.87 | 0.249180 | +0.000012 | -0.32377 | +0.3138 | +23.2631 | -0.0009 | +0.0000 | +0.0006 |
| O350 | 450-04-28 05:00 | Uranus East | other | 90.000000 | 946.42 | 0.003802 | +0.003803 | -0.94761 | +2.7533 | +69.7315 | -0.0963 | +0.0000 | +0.0055 |
| C350 | 250-12-12 18:55 | Uranus East | — | 90.000002 | 976.08 | 0.003945 | +0.003945 | -1.01016 | +0.7679 | +18.2451 | -0.0937 | +0.0000 | +0.0047 |
| O351 | 450-05-04 10:21 | Jupiter East | other | 90.000003 | 945.44 | 0.003321 | +0.003322 | -0.88223 | +2.7179 | +73.9372 | -0.0903 | +0.0000 | +0.0189 |
| C351 | 200-04-03 12:28 | Jupiter East | — | 89.999998 | 950.91 | 0.003335 | +0.003335 | -0.89241 | +0.6402 | +17.2170 | -0.0897 | +0.0000 | +0.0189 |
| O352 | 450-05-06 07:53 | Neptune East | other | 90.000002 | 945.18 | 0.003880 | +0.003881 | -0.95110 | +2.5753 | +64.9838 | -0.0979 | +0.0000 | +0.0034 |
| C352 | 800-06-23 23:00 | Neptune East | — | 89.999998 | 943.41 | 0.003873 | +0.003875 | -0.94771 | -0.3672 | -9.2983 | -0.0981 | +0.0000 | +0.0034 |
| O353 | 450-06-14 01:45 | Saturn East | other | 89.999995 | 943.02 | 0.003607 | +0.003611 | -0.91995 | +2.3020 | +60.0550 | -0.0942 | +0.0000 | +0.0104 |
| C353 | 0-02-17 01:25 | Saturn East | — | 89.999996 | 963.27 | 0.003658 | +0.003660 | -0.95805 | -0.1084 | -2.7151 | -0.0917 | +0.0000 | +0.0108 |
| O354 | 450-08-26 14:39 | Jupiter Conj | other | 1.094671 | 955.88 | 0.358513 | +0.000002 | -0.76185 | +3.1415 | +98.9641 | -0.0001 | +0.0000 | +0.0000 |
| C354 | 250-10-14 13:03 | Jupiter Conj | — | 1.045785 | 969.76 | 0.381211 | -0.000027 | -0.78627 | +0.9253 | +28.2442 | +0.0008 | +0.0000 | -0.0002 |
| O355 | 450-09-24 10:21 | Saturn Conj | other | 2.286052 | 964.04 | 0.186238 | -0.000005 | -0.87534 | +2.3509 | +64.4556 | +0.0001 | +0.0000 | -0.0000 |
| C355 | 50-01-27 08:56 | Saturn Conj | — | 1.140165 | 968.81 | 0.375073 | -0.000022 | -0.88245 | -0.5295 | -14.4016 | +0.0006 | +0.0000 | -0.0001 |
| O356 | 450-10-28 23:05 | Mercury Sup | disc | 0.265143 | 972.36 | 0.569020 | -0.000081 | +0.56880 | +2.2372 | -94.3975 | -0.0034 | +0.0000 | +0.0073 |
| C356 | 600-07-23 02:55 | Mercury Sup | — | 1.761108 | 947.38 | 0.065984 | +0.000003 | +1.05458 | +1.1889 | -27.0556 | +0.0000 | +0.0000 | -0.0002 |
| O357 | 450-11-07 21:55 | Uranus West | other | 90.000001 | 974.05 | 0.003918 | -0.003918 | -1.00322 | +3.3188 | +79.3951 | +0.0937 | +0.0000 | -0.0052 |
| C357 | 250-06-17 17:37 | Uranus West | — | 89.999998 | 943.15 | 0.003804 | -0.003804 | -0.94239 | -0.6728 | -17.1335 | +0.0969 | +0.0000 | -0.0051 |
| O358 | 450-11-11 20:19 | Neptune West | other | 90.000002 | 974.56 | 0.004004 | -0.004004 | -1.01123 | +3.7900 | +89.9487 | +0.0950 | +0.0000 | -0.0032 |
| C358 | 950-11-27 15:05 | Neptune West | — | 89.999999 | 975.48 | 0.004008 | -0.004008 | -1.01280 | -1.0152 | -24.0558 | +0.0950 | +0.0000 | -0.0031 |
| O359 | 450-11-27 13:02 | Mars West | other | 89.999992 | 975.94 | 0.002100 | -0.002101 | -0.58783 | +2.6257 | +107.2032 | +0.0858 | +0.0000 | -0.0835 |
| C359 | 850-02-26 17:04 | Mars West | — | 89.999999 | 962.66 | 0.001895 | -0.001894 | -0.42966 | +0.0682 | +3.8079 | +0.1058 | +0.0000 | -0.1224 |
| O360 | 450-12-12 16:13 | Jupiter West | other | 90.000000 | 976.07 | 0.003451 | -0.003451 | -0.94384 | +2.5131 | +63.9037 | +0.0878 | +0.0000 | -0.0176 |
| C360 | 100-05-19 20:22 | Jupiter West | — | 89.999999 | 943.24 | 0.003257 | -0.003258 | -0.86155 | +1.0471 | +29.1684 | +0.0907 | +0.0000 | -0.0208 |
| O361 | 500-10-27 12:38 | Venus Sup | other | 0.651161 | 972.09 | 0.307540 | -0.000040 | +0.24653 | +1.0035 | -97.6878 | -0.0039 | +0.0000 | +0.0053 |
| C361 | 350-07-20 02:56 | Venus Sup | — | 1.143035 | 947.07 | 0.167153 | +0.000011 | +0.27615 | -0.1009 | +8.7696 | +0.0010 | +0.0000 | -0.0014 |
| O362 | 500-12-22 02:40 | Mercury Sup | other | 1.913076 | 975.57 | 0.076745 | -0.000005 | +0.64022 | +2.9335 | -109.9696 | -0.0002 | +0.0000 | +0.0004 |
| C362 | 0-05-02 01:37 | Mercury Sup | near | 0.398407 | 944.96 | 0.268665 | +0.000048 | +1.23971 | -0.1792 | +3.4698 | +0.0009 | +0.0000 | -0.0031 |
| O363 | 550-04-15 11:51 | Uranus Opp | other | 179.477414 | 949.17 | 0.000017 | +0.000000 | -1.00655 | +2.6586 | +63.3918 | +0.0000 | +0.0000 | +0.0000 |
| C363 | 600-11-14 02:44 | Uranus Opp | — | 179.830483 | 974.61 | 0.000006 | +0.000000 | -1.06021 | +0.7192 | +16.2795 | -0.0000 | +0.0000 | +0.0000 |
| O364 | 550-05-25 08:12 | Venus Sup | disc | 0.029766 | 943.34 | 0.830205 | +0.002106 | +0.27683 | +2.5044 | -217.1226 | +0.1841 | -0.9134 | -0.2834 |
| C364 | 900-07-02 14:11 | Venus Sup | — | 0.859366 | 944.08 | 0.221291 | +0.000026 | +0.27717 | -0.1812 | +15.6928 | +0.0023 | +0.0000 | -0.0032 |
| O365 | 550-07-14 16:42 | Mars Conj | other | 1.113076 | 945.92 | 0.256449 | +0.000019 | -0.32033 | +1.1733 | +87.9045 | -0.0014 | +0.0000 | +0.0009 |
| C365 | 2950-09-15 01:21 | Mars Conj | — | 1.034283 | 950.18 | 0.278361 | +0.000007 | -0.33066 | -0.0549 | -3.9855 | -0.0005 | +0.0000 | +0.0003 |
| O366 | 550-10-01 15:50 | Mercury Sup | other | 0.766372 | 965.72 | 0.186277 | -0.000020 | +0.66027 | +1.9321 | -70.2288 | -0.0007 | +0.0000 | +0.0016 |
| C366 | 200-03-20 12:13 | Mercury Sup | — | 0.800465 | 954.58 | 0.142656 | +0.000012 | +1.12629 | +1.0880 | -23.1836 | +0.0002 | +0.0000 | -0.0008 |
| O367 | 600-04-03 05:38 | Neptune East | other | 90.000000 | 952.12 | 0.003909 | +0.003909 | -0.96506 | +2.4636 | +61.2673 | -0.0972 | +0.0000 | +0.0033 |
| C367 | 300-06-07 11:41 | Neptune East | — | 90.000005 | 942.84 | 0.003870 | +0.003872 | -0.94656 | -0.2274 | -5.7650 | -0.0982 | +0.0000 | +0.0033 |
| O368 | 600-11-24 07:57 | Mercury Sup | other | 1.238392 | 975.64 | 0.122967 | -0.000009 | +0.56096 | +2.8329 | -121.2046 | -0.0004 | +0.0000 | +0.0008 |
| C368 | 550-06-11 11:25 | Mercury Sup | — | 1.260721 | 942.95 | 0.085541 | +0.000005 | +1.21388 | +0.1508 | -2.9818 | +0.0001 | +0.0000 | -0.0003 |
| O369 | 650-07-26 18:44 | Neptune East | other | 89.999993 | 947.96 | 0.003892 | +0.003895 | -0.95625 | +2.5576 | +64.1908 | -0.0977 | +0.0000 | +0.0033 |
| C369 | 950-05-22 20:51 | Neptune East | — | 90.000001 | 943.98 | 0.003875 | +0.003876 | -0.94902 | -1.0839 | -27.4114 | -0.0980 | +0.0000 | +0.0034 |
| O370 | 700-05-16 07:07 | Neptune West | other | 89.999997 | 944.26 | 0.003874 | -0.003874 | -0.94866 | +2.9640 | +74.9867 | +0.0980 | +0.0000 | -0.0034 |
| C370 | 0-02-09 08:44 | Neptune West | — | 90.000005 | 965.46 | 0.003966 | -0.003967 | -0.99135 | -0.3972 | -9.6161 | +0.0960 | +0.0000 | -0.0032 |
| O371 | 700-06-03 16:14 | Jupiter East | other | 89.999999 | 943.07 | 0.003314 | +0.003315 | -0.87662 | +2.5189 | +68.9610 | -0.0908 | +0.0000 | +0.0189 |
| C371 | 50-08-16 07:41 | Jupiter East | — | 90.000001 | 954.07 | 0.003336 | +0.003336 | -0.89058 | -0.9406 | -25.3488 | -0.0899 | +0.0000 | +0.0192 |
| O372 | 700-07-26 15:14 | Uranus Conj | other | 0.623858 | 947.90 | 0.700826 | +0.000070 | -0.90053 | +2.3880 | +63.6417 | -0.0019 | +0.0000 | +0.0001 |
| C372 | 300-10-27 19:31 | Uranus Conj | near | 0.371549 | 972.50 | 1.210895 | -0.000246 | -0.95207 | +1.1587 | +29.2087 | +0.0062 | +0.0000 | -0.0003 |
| O373 | 700-08-16 19:57 | Neptune Opp | other | 179.050567 | 952.75 | 0.000032 | +0.000000 | -1.00013 | +2.7164 | +65.1859 | -0.0000 | +0.0000 | +0.0000 |
| C373 | 100-12-21 15:45 | Neptune Opp | — | 179.263652 | 975.35 | 0.000026 | +0.000000 | -1.04758 | -0.9715 | -22.2581 | -0.0000 | +0.0000 | +0.0000 |
| O374 | 700-08-28 02:43 | Venus Sup | other | 1.410576 | 955.79 | 0.137590 | -0.000001 | +0.26850 | +1.5936 | -142.4492 | -0.0002 | +0.0000 | +0.0001 |
| C374 | 950-01-26 16:14 | Venus Sup | — | 1.298557 | 970.68 | 0.154262 | -0.000009 | +0.24259 | -0.2458 | +24.3210 | -0.0009 | +0.0000 | +0.0012 |
| O375 | 700-10-19 20:47 | Mars West | other | 90.000001 | 969.98 | 0.002007 | -0.002008 | -0.57609 | +2.1489 | +89.5247 | +0.0836 | +0.0000 | -0.0879 |
| C375 | 950-09-04 20:24 | Mars West | — | 90.000001 | 957.16 | 0.001783 | -0.001783 | -0.48841 | +0.1958 | +9.6214 | +0.0876 | +0.0000 | -0.1120 |
| O376 | 700-12-01 01:45 | Saturn East | other | 90.000005 | 975.94 | 0.003730 | +0.003734 | -0.98528 | +2.6393 | +64.2897 | -0.0910 | +0.0000 | +0.0101 |
| C376 | 250-08-25 08:05 | Saturn East | — | 89.999998 | 956.05 | 0.003675 | +0.003676 | -0.94737 | +1.0889 | +27.5859 | -0.0931 | +0.0000 | +0.0097 |
| O377 | 750-01-09 11:07 | Mercury Sup | other | 2.050727 | 973.58 | 0.068911 | -0.000003 | +0.71629 | +2.4931 | -83.5341 | -0.0001 | +0.0000 | +0.0002 |
| C377 | 300-06-11 17:10 | Mercury Sup | — | 1.293360 | 942.95 | 0.083614 | +0.000006 | +1.20703 | -0.4710 | +9.3645 | +0.0001 | +0.0000 | -0.0004 |
| O378 | 750-03-29 01:19 | Venus Sup | other | 1.147897 | 953.90 | 0.169244 | +0.000006 | +0.26106 | +1.3690 | -125.8536 | +0.0005 | +0.0000 | -0.0007 |
| C378 | 350-07-20 02:56 | Venus Sup | — | 1.143035 | 947.07 | 0.167153 | +0.000011 | +0.27615 | -0.1009 | +8.7696 | +0.0010 | +0.0000 | -0.0014 |
| O379 | 750-12-13 15:10 | Jupiter Conj | disc | 0.045741 | 976.04 | 0.653199 | -0.001499 | -0.79034 | +2.4063 | +73.0715 | +0.0457 | -0.2231 | -0.1811 |
| C379 | 0-09-15 15:16 | Jupiter Conj | — | 1.196342 | 962.95 | 0.330933 | -0.000013 | -0.77546 | -0.0543 | -1.6803 | +0.0004 | +0.0000 | -0.0001 |
| O380 | 850-01-10 18:24 | Neptune Conj | disc | 0.128361 | 973.50 | 1.588053 | -0.001448 | -0.98048 | +2.4985 | +61.1581 | +0.0356 | -0.0444 | -0.0469 |
| C380 | 500-11-27 08:20 | Neptune Conj | — | 1.368164 | 975.93 | 0.336077 | -0.000020 | -0.98209 | +1.1252 | +27.4967 | +0.0005 | +0.0000 | -0.0000 |
| O381 | 900-09-06 02:25 | Mars Conj | other | 0.922755 | 957.77 | 0.313419 | +0.000011 | -0.32979 | +1.2192 | +88.7221 | -0.0009 | +0.0000 | +0.0005 |
| C381 | 2350-08-31 14:58 | Mars Conj | — | 1.107737 | 949.00 | 0.259372 | +0.000014 | -0.32884 | +0.0838 | +6.1132 | -0.0010 | +0.0000 | +0.0006 |

</details>

<details>
<summary>Pairs for outliers in 1000…1850</summary>

| Pair | NAOJ TT | Event | Group | Sep (°) | Radius (″) | Bend (″) | δλ (″) | Rate (°/day) | Miss (″) | Stock (s) | ΔOff (s) | ΔFloor (s) | ΔStar (s) |
|---:|:---|:---|:---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| O382 | 1050-01-16 11:31 | Saturn Conj | other | 0.671622 | 972.84 | 0.640894 | -0.000097 | -0.89353 | -2.4966 | -67.0590 | +0.0026 | +0.0000 | -0.0003 |
| C382 | 1600-10-24 11:08 | Saturn Conj | — | 2.232613 | 966.42 | 0.191254 | -0.000006 | -0.87963 | +0.4147 | +11.3149 | +0.0002 | +0.0000 | -0.0000 |
| O383 | 1050-03-18 12:21 | Mars Conj | other | 0.683050 | 957.63 | 0.399650 | +0.000040 | -0.22229 | -2.2501 | -242.9297 | -0.0043 | +0.0000 | +0.0031 |
| C383 | 1150-07-25 08:33 | Mars Conj | — | 1.148155 | 946.87 | 0.249180 | +0.000012 | -0.32377 | +0.3138 | +23.2631 | -0.0009 | +0.0000 | +0.0006 |
| O384 | 1050-04-26 15:49 | Saturn West | other | 89.999998 | 947.97 | 0.003630 | -0.003630 | -0.93014 | -3.2439 | -83.7000 | +0.0937 | +0.0000 | -0.0102 |
| C384 | 1650-10-07 09:30 | Saturn West | — | 89.999998 | 961.61 | 0.003652 | -0.003652 | -0.95438 | -0.4358 | -10.9600 | +0.0918 | +0.0000 | -0.0108 |
| O385 | 1050-06-29 05:13 | Uranus East | other | 89.999999 | 943.70 | 0.003792 | +0.003793 | -0.94106 | -2.5908 | -66.0742 | -0.0967 | +0.0000 | +0.0055 |
| C385 | 1700-03-27 11:49 | Uranus East | — | 90.000001 | 959.79 | 0.003863 | +0.003864 | -0.97539 | -0.0540 | -1.3286 | -0.0951 | +0.0000 | +0.0052 |
| O386 | 1150-12-14 00:20 | Uranus Conj | disc | 0.240990 | 975.88 | 1.879200 | -0.000846 | -0.96221 | +3.3108 | +82.5789 | +0.0211 | +0.0000 | -0.0011 |
| C386 | 1550-09-17 14:19 | Uranus Conj | — | 0.676926 | 959.09 | 0.653762 | -0.000051 | -0.92247 | -0.7328 | -19.0657 | +0.0013 | +0.0000 | -0.0001 |
| O387 | 1150-12-22 01:49 | Jupiter West | other | 90.000002 | 975.67 | 0.003451 | -0.003451 | -0.94374 | +2.6167 | +66.5448 | +0.0878 | +0.0000 | -0.0176 |
| C387 | 1300-08-09 18:25 | Jupiter West | — | 90.000003 | 949.81 | 0.003287 | -0.003287 | -0.87998 | -0.1187 | -3.2370 | +0.0896 | +0.0000 | -0.0203 |
| O388 | 1150-12-31 14:03 | Saturn Opp | other | 179.973557 | 975.08 | 0.000001 | +0.000000 | -1.10038 | +4.2820 | +93.3942 | -0.0000 | +0.0000 | +0.0000 |
| C388 | 1100-04-11 05:18 | Saturn Opp | — | 177.252044 | 951.32 | 0.000087 | +0.000000 | -1.04523 | +0.3426 | +7.8674 | -0.0000 | +0.0000 | +0.0000 |
| O389 | 1250-08-11 01:38 | Venus Sup | other | 1.359444 | 950.08 | 0.141318 | +0.000002 | +0.27384 | -1.0159 | +89.0317 | +0.0002 | +0.0000 | -0.0003 |
| C389 | 1300-03-09 21:42 | Venus Sup | — | 1.365010 | 960.57 | 0.144090 | +0.000002 | +0.25396 | -0.1890 | +17.8631 | +0.0002 | +0.0000 | -0.0003 |
| O390 | 1250-11-05 21:58 | Mars Conj | disc | 0.137745 | 972.15 | 2.087447 | -0.000894 | -0.29427 | -0.8965 | -73.1184 | +0.0732 | +0.0000 | -0.0474 |
| C390 | 1500-09-16 16:27 | Mars Conj | — | 0.780133 | 959.09 | 0.370927 | -0.000009 | -0.32940 | +0.2491 | +18.1477 | +0.0007 | +0.0000 | -0.0004 |
| O391 | 1400-06-07 00:03 | Mars Conj | other | 0.714610 | 943.45 | 0.391013 | +0.000032 | -0.28555 | -1.1495 | -96.6103 | -0.0027 | +0.0000 | +0.0018 |
| C391 | 1500-09-16 16:27 | Mars Conj | — | 0.780133 | 959.09 | 0.370927 | -0.000009 | -0.32940 | +0.2491 | +18.1477 | +0.0007 | +0.0000 | -0.0004 |
| O392 | 1400-11-20 07:37 | Venus Sup | disc | 0.107967 | 974.15 | 1.871947 | -0.001583 | +0.24314 | +1.1492 | -113.4330 | -0.1570 | +0.0000 | +0.2105 |
| C392 | 1050-10-08 16:26 | Venus Sup | — | 1.048543 | 966.24 | 0.188813 | -0.000014 | +0.25504 | +0.3157 | -29.7045 | -0.0014 | +0.0000 | +0.0018 |
| O393 | 1450-06-16 02:16 | Venus Sup | near | 0.504954 | 943.23 | 0.376393 | +0.000064 | +0.27604 | -1.8868 | +164.0394 | +0.0056 | +0.0000 | -0.0079 |
| C393 | 1800-08-05 08:53 | Venus Sup | — | 1.189994 | 946.03 | 0.160334 | +0.000007 | +0.27653 | -0.3272 | +28.3991 | +0.0006 | +0.0000 | -0.0010 |
| O394 | 1450-07-01 00:50 | Uranus Conj | near | 0.427713 | 943.69 | 1.018518 | +0.000268 | -0.89329 | -2.5603 | -68.7878 | -0.0072 | +0.0000 | +0.0004 |
| C394 | 1100-04-25 23:11 | Uranus Conj | near | 0.341394 | 948.14 | 1.285803 | +0.000229 | -0.90514 | -0.2476 | -6.5640 | -0.0061 | +0.0000 | +0.0003 |
| O395 | 1500-01-06 21:03 | Venus Sup | slow | 0.988214 | 974.64 | 0.204026 | -0.000026 | +0.23903 | +0.6184 | -62.0944 | -0.0026 | +0.0000 | +0.0035 |
| C395 | 1650-04-30 08:18 | Venus Sup | — | 0.782821 | 950.63 | 0.246579 | +0.000012 | +0.26461 | +0.1458 | -13.2276 | +0.0011 | +0.0000 | -0.0015 |
| O396 | 1650-11-12 08:33 | Jupiter Conj | other | 0.813210 | 970.64 | 0.490637 | -0.000030 | -0.78692 | -2.3930 | -72.9825 | +0.0009 | +0.0000 | -0.0002 |
| C396 | 1400-10-03 12:09 | Jupiter Conj | — | 1.093416 | 964.10 | 0.362641 | -0.000015 | -0.77716 | +0.3167 | +9.7787 | +0.0004 | +0.0000 | -0.0001 |
| O397 | 1750-12-25 22:14 | Mercury Sup | other | 1.678063 | 975.53 | 0.089898 | -0.000005 | +0.58138 | +1.5679 | -64.7266 | -0.0003 | +0.0000 | +0.0004 |
| C397 | 1250-08-12 05:08 | Mercury Sup | — | 1.754241 | 950.35 | 0.068859 | +0.000001 | +0.97571 | -0.6012 | +14.7870 | +0.0000 | +0.0000 | -0.0001 |
| O398 | 1850-03-03 02:04 | Venus Sup | slow | 1.433604 | 967.09 | 0.138802 | -0.000006 | +0.24733 | -0.9615 | +93.2970 | -0.0006 | +0.0000 | +0.0008 |
| C398 | 1100-05-07 13:07 | Venus Sup | near | 0.385746 | 946.03 | 0.496029 | +0.000094 | +0.27034 | +0.2419 | -21.4767 | +0.0083 | +0.0000 | -0.0116 |
| O399 | 1850-11-29 15:36 | Mars Conj | near | 0.359087 | 972.93 | 0.796009 | -0.000185 | -0.28796 | +0.9297 | +77.4891 | +0.0154 | +0.0000 | -0.0101 |
| C399 | 1150-07-25 08:33 | Mars Conj | — | 1.148155 | 946.87 | 0.249180 | +0.000012 | -0.32377 | +0.3138 | +23.2631 | -0.0009 | +0.0000 | +0.0006 |

</details>

<details>
<summary>Pairs for outliers in 1900…1949</summary>

| Pair | NAOJ TT | Event | Group | Sep (°) | Radius (″) | Bend (″) | δλ (″) | Rate (°/day) | Miss (″) | Stock (s) | ΔOff (s) | ΔFloor (s) | ΔStar (s) |
|---:|:---|:---|:---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| O400 | 1900-01-16 04:49 | Mars Conj | slow | 1.001669 | 975.11 | 0.278764 | -0.000032 | -0.23931 | +0.6231 | +62.4892 | +0.0033 | +0.0000 | -0.0023 |
| C400 | 1947-01-06 07:16 | Mars Conj | — | 0.907661 | 975.56 | 0.309367 | -0.000033 | -0.24976 | -0.0623 | -5.9865 | +0.0031 | +0.0000 | -0.0022 |
| O401 | 1901-12-09 20:42 | Uranus Conj | disc | 0.045661 | 974.16 | 0.575522 | -0.001072 | -0.95913 | +2.8476 | +71.2533 | +0.0269 | -0.1318 | -0.1242 |
| C401 | 1917-02-09 00:19 | Uranus Conj | — | 0.673082 | 972.14 | 0.669661 | -0.000070 | -0.95405 | +0.3669 | +9.2302 | +0.0018 | +0.0000 | -0.0001 |
| O402 | 1904-05-30 17:06 | Mars Conj | near | 0.380092 | 945.96 | 0.726878 | +0.000087 | -0.26121 | -1.1250 | -103.3688 | -0.0080 | +0.0000 | +0.0053 |
| C402 | 1925-09-13 11:31 | Mars Conj | — | 0.985888 | 953.59 | 0.292966 | +0.000007 | -0.33270 | +0.1958 | +14.1267 | -0.0005 | +0.0000 | +0.0003 |
| O403 | 1906-02-14 09:38 | Venus Sup | slow | 1.344523 | 971.15 | 0.149058 | -0.000009 | +0.24301 | -0.7406 | +73.1395 | -0.0008 | +0.0000 | +0.0013 |
| C403 | 1938-02-04 04:05 | Venus Sup | — | 1.230958 | 972.98 | 0.163323 | -0.000010 | +0.24094 | +0.1337 | -13.3166 | -0.0010 | +0.0000 | +0.0013 |
| O404 | 1909-04-03 11:10 | Saturn Conj | other | 2.218937 | 959.03 | 0.190011 | +0.000001 | -0.85890 | +2.4103 | +67.3515 | -0.0000 | +0.0000 | +0.0000 |
| C404 | 1913-05-29 13:06 | Saturn Conj | — | 1.596120 | 946.15 | 0.259307 | +0.000010 | -0.82902 | +0.1127 | +3.2622 | -0.0003 | +0.0000 | +0.0000 |
| O405 | 1909-04-28 17:50 | Venus Sup | other | 0.875592 | 952.33 | 0.221159 | +0.000007 | +0.26297 | +1.5637 | -142.7173 | +0.0006 | +0.0000 | -0.0008 |
| C405 | 1923-09-10 11:01 | Venus Sup | — | 1.414189 | 952.68 | 0.136515 | +0.000003 | +0.27066 | +0.2625 | -23.2733 | +0.0003 | +0.0000 | -0.0003 |
| O406 | 1909-05-13 15:09 | Mars West | other | 89.999995 | 948.96 | 0.001681 | -0.001682 | -0.32186 | +1.5798 | +117.8012 | +0.1254 | +0.0000 | -0.1751 |
| C406 | 1922-02-20 04:25 | Mars West | — | 89.999997 | 969.97 | 0.002013 | -0.002013 | -0.50396 | -0.3779 | -17.9970 | +0.0959 | +0.0000 | -0.1002 |
| O407 | 1909-12-03 06:49 | Mercury Sup | other | 0.890785 | 973.30 | 0.170629 | -0.000019 | +0.55613 | +1.4206 | -61.3080 | -0.0008 | +0.0000 | +0.0017 |
| C407 | 1946-02-11 02:44 | Mercury Sup | — | 2.033945 | 971.82 | 0.067583 | -0.000003 | +0.77093 | +0.4318 | -13.4435 | -0.0001 | +0.0000 | +0.0002 |
| O408 | 1910-11-26 13:53 | Venus Sup | near | 0.309847 | 972.15 | 0.646940 | -0.000172 | +0.24527 | +0.6688 | -65.4462 | -0.0169 | +0.0000 | +0.0229 |
| C408 | 1904-07-08 08:13 | Venus Sup | — | 0.701230 | 943.43 | 0.271070 | +0.000038 | +0.27626 | -0.2179 | +18.9297 | +0.0034 | +0.0000 | -0.0047 |
| O409 | 1915-09-12 18:19 | Venus Sup | other | 1.413081 | 953.28 | 0.136771 | +0.000003 | +0.27011 | +1.3485 | -119.8202 | +0.0003 | +0.0000 | -0.0004 |
| C409 | 1907-09-15 01:36 | Venus Sup | — | 1.409645 | 953.91 | 0.137263 | +0.000004 | +0.26959 | +0.2794 | -24.8776 | +0.0003 | +0.0000 | -0.0005 |
| O410 | 1917-02-28 21:09 | Mars Conj | slow | 1.007553 | 967.95 | 0.272172 | -0.000022 | -0.21495 | +0.6671 | +74.4798 | +0.0024 | +0.0000 | -0.0018 |
| C410 | 1906-07-15 19:57 | Mars Conj | — | 1.018873 | 943.74 | 0.277075 | +0.000021 | -0.30387 | -0.3002 | -23.7093 | -0.0017 | +0.0000 | +0.0010 |
| O411 | 1919-05-09 18:08 | Mars Conj | disc | 0.016848 | 949.97 | 0.331419 | +0.001112 | -0.24285 | +3.8397 | +379.4563 | -0.1105 | +0.5470 | +0.2847 |
| C411 | 1929-12-03 07:12 | Mars Conj | near | 0.411501 | 973.21 | 0.693820 | -0.000125 | -0.28570 | +0.1241 | +10.4218 | +0.0105 | +0.0000 | -0.0069 |
| O412 | 1920-08-03 23:24 | Neptune Conj | disc | 0.010967 | 945.57 | 0.131938 | +0.001222 | -0.92336 | +18.7960 | +488.5483 | -0.0319 | +0.1615 | +0.1553 |
| C412 | 1940-09-18 08:07 | Neptune Conj | — | 1.196639 | 954.92 | 0.375714 | -0.000000 | -0.93917 | +0.2686 | +6.8642 | +0.0000 | +0.0000 | +0.0000 |
| O413 | 1930-06-20 15:34 | Jupiter Conj | disc | 0.212418 | 943.89 | 1.807970 | +0.000843 | -0.72668 | +2.0468 | +67.6000 | -0.0279 | +0.0000 | +0.0055 |
| C413 | 1909-09-18 13:25 | Jupiter Conj | — | 1.069754 | 954.98 | 0.366593 | +0.000007 | -0.76074 | +0.5449 | +17.1914 | -0.0002 | +0.0000 | +0.0000 |
| O414 | 1932-11-29 15:10 | Mars West | other | 90.000006 | 972.70 | 0.002055 | -0.002057 | -0.58782 | +1.6700 | +68.1854 | +0.0840 | +0.0000 | -0.0847 |
| C414 | 1947-11-17 18:48 | Mars West | — | 90.000005 | 970.35 | 0.002014 | -0.002015 | -0.57807 | -0.0980 | -4.0686 | +0.0837 | +0.0000 | -0.0874 |
| O415 | 1934-04-14 13:55 | Mars Conj | near | 0.461145 | 956.09 | 0.591736 | +0.000033 | -0.22392 | -0.6395 | -68.5372 | -0.0036 | +0.0000 | +0.0025 |
| C415 | 1914-12-24 04:19 | Mars Conj | — | 0.746679 | 975.31 | 0.378520 | -0.000051 | -0.26326 | -0.1767 | -16.1053 | +0.0047 | +0.0000 | -0.0031 |
| O416 | 1936-06-11 00:02 | Mars Conj | other | 0.572349 | 944.59 | 0.484855 | +0.000073 | -0.27175 | -1.0723 | -94.7047 | -0.0065 | +0.0000 | +0.0043 |
| C416 | 1912-11-05 02:18 | Mars Conj | disc | 0.130346 | 967.75 | 2.221896 | -0.000982 | -0.31332 | +0.1181 | +9.0452 | +0.0755 | +0.0000 | -0.0475 |
| O417 | 1939-11-29 08:12 | Mars East | other | 89.999997 | 972.55 | 0.001749 | +0.001749 | -0.36389 | -1.2165 | -80.2322 | -0.1153 | +0.0000 | +0.1571 |
| C417 | 1935-07-16 19:57 | Mars East | — | 90.000000 | 943.78 | 0.001769 | +0.001769 | -0.46391 | +0.2008 | +10.3894 | -0.0915 | +0.0000 | +0.1158 |
| O418 | 1940-01-31 18:54 | Mercury Sup | other | 2.081535 | 973.58 | 0.068017 | -0.000004 | +0.71244 | -2.1368 | +71.9835 | -0.0002 | +0.0000 | +0.0003 |
| C418 | 1927-01-28 14:03 | Mercury Sup | — | 2.080271 | 973.93 | 0.068549 | -0.000002 | +0.69782 | +0.6969 | -23.9678 | -0.0000 | +0.0000 | +0.0002 |
| O419 | 1941-04-19 07:34 | Venus Sup | slow | 1.045638 | 954.83 | 0.186070 | +0.000005 | +0.26019 | +0.8472 | -78.1476 | +0.0005 | +0.0000 | -0.0008 |
| C419 | 1918-11-24 01:06 | Venus Sup | near | 0.372591 | 971.68 | 0.537396 | -0.000121 | +0.24612 | -0.2066 | +20.1485 | -0.0119 | +0.0000 | +0.0161 |
| O420 | 1941-12-22 00:36 | Mercury Sup | other | 1.508813 | 975.16 | 0.100596 | -0.000007 | +0.56672 | +1.7575 | -74.4269 | -0.0003 | +0.0000 | +0.0006 |
| C420 | 1916-11-24 02:19 | Mercury Sup | — | 0.548959 | 971.78 | 0.274889 | -0.000018 | +0.56528 | -0.2866 | +12.1689 | -0.0008 | +0.0000 | +0.0016 |
| O421 | 1942-05-22 03:19 | Uranus Conj | disc | 0.170326 | 947.51 | 2.089320 | +0.001112 | -0.90629 | -2.7509 | -72.8481 | -0.0296 | +0.0069 | +0.0088 |
| C421 | 1930-04-01 19:20 | Uranus Conj | — | 0.652099 | 959.58 | 0.681971 | +0.000047 | -0.92963 | -0.3574 | -9.2265 | -0.0012 | +0.0000 | +0.0001 |
| O422 | 1944-06-27 03:57 | Venus Sup | near | 0.462940 | 943.54 | 0.410906 | +0.000076 | +0.27523 | -0.8525 | +74.3401 | +0.0066 | +0.0000 | -0.0094 |
| C422 | 1930-02-06 17:40 | Venus Sup | — | 1.263441 | 972.54 | 0.159006 | -0.000006 | +0.24154 | +0.1849 | -18.3757 | -0.0005 | +0.0000 | +0.0008 |
| O423 | 1944-11-14 18:26 | Mars Conj | disc | 0.062560 | 969.86 | 1.222992 | -0.001018 | -0.30564 | +2.5017 | +196.4424 | +0.0804 | -0.2187 | -0.2093 |
| C423 | 1938-07-24 19:08 | Mars Conj | — | 1.086877 | 944.32 | 0.260840 | +0.000023 | -0.31074 | -0.3251 | -25.1125 | -0.0018 | +0.0000 | +0.0011 |
| O424 | 1947-08-05 17:24 | Saturn Conj | other | 0.738675 | 945.65 | 0.560622 | +0.000066 | -0.82918 | +2.1516 | +62.2778 | -0.0019 | +0.0000 | +0.0002 |
| C424 | 1916-07-12 20:34 | Saturn Conj | disc | 0.112054 | 943.62 | 1.447266 | +0.001564 | -0.82641 | +0.8585 | +24.9307 | -0.0456 | +0.0702 | +0.0830 |
| O425 | 1947-09-03 14:24 | Venus Sup | other | 1.405027 | 951.04 | 0.136998 | +0.000004 | +0.27257 | +1.1502 | -101.2709 | +0.0004 | +0.0000 | -0.0006 |
| C425 | 1933-04-21 16:20 | Venus Sup | — | 1.005078 | 954.14 | 0.193327 | +0.000005 | +0.26079 | -0.0026 | +0.2426 | +0.0005 | +0.0000 | -0.0005 |

</details>

<details>
<summary>Pairs for outliers in 1950…1999</summary>

| Pair | NAOJ TT | Event | Group | Sep (°) | Radius (″) | Bend (″) | δλ (″) | Rate (°/day) | Miss (″) | Stock (s) | ΔOff (s) | ΔFloor (s) | ΔStar (s) |
|---:|:---|:---|:---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| O426 | 1950-11-13 24:00 | Venus Sup | slow | 0.611214 | 969.55 | 0.326137 | -0.000051 | +0.24910 | +0.9297 | -89.5748 | -0.0050 | +0.0000 | +0.0068 |
| C426 | 1957-04-14 13:39 | Venus Sup | — | 1.121587 | 956.13 | 0.173892 | +0.000004 | +0.25901 | -0.0008 | +0.0756 | +0.0003 | +0.0000 | -0.0005 |
| O427 | 1952-08-16 09:29 | Mars East | other | 90.000004 | 947.40 | 0.001675 | +0.001676 | -0.40838 | +1.8896 | +111.0536 | -0.0985 | +0.0000 | +0.1380 |
| C427 | 1997-06-23 01:50 | Mars East | — | 89.999999 | 943.79 | 0.001854 | +0.001854 | -0.50233 | -0.2040 | -9.7462 | -0.0886 | +0.0000 | +0.1029 |
| O428 | 1954-01-14 18:34 | Mercury Sup | other | 1.991934 | 975.20 | 0.073834 | -0.000005 | +0.63543 | +1.7802 | -67.2369 | -0.0002 | +0.0000 | +0.0004 |
| C428 | 1984-10-10 17:37 | Mercury Sup | — | 1.046633 | 960.91 | 0.130741 | -0.000003 | +0.73384 | +0.5520 | -18.0542 | -0.0001 | +0.0000 | +0.0002 |
| O429 | 1954-05-08 23:02 | Mercury Sup | disc | 0.000268 | 950.15 | 0.013080 | +0.000537 | +1.21908 | -3.1620 | +62.2494 | +0.0107 | -0.0505 | -0.0047 |
| C429 | 1963-11-05 01:08 | Mercury Sup | disc | 0.228478 | 967.43 | 0.639308 | -0.000172 | +0.61942 | -0.3197 | +12.3868 | -0.0067 | +0.0000 | +0.0148 |
| O430 | 1954-06-30 17:38 | Jupiter Conj | disc | 0.031213 | 943.49 | 0.433515 | +0.000845 | -0.72955 | +2.4920 | +81.9795 | -0.0279 | +0.1417 | +0.1144 |
| C430 | 1965-05-30 07:12 | Jupiter Conj | — | 0.567505 | 946.13 | 0.675632 | +0.000115 | -0.72575 | -0.1833 | -6.0631 | -0.0038 | +0.0000 | +0.0008 |
| O431 | 1956-04-29 15:57 | Mars West | other | 90.000002 | 952.19 | 0.001735 | -0.001735 | -0.34451 | +1.2126 | +84.4752 | +0.1209 | +0.0000 | -0.1607 |
| C431 | 1994-11-12 03:57 | Mars West | — | 89.999995 | 969.10 | 0.001992 | -0.001993 | -0.57129 | +0.6428 | +27.0035 | +0.0837 | +0.0000 | -0.0892 |
| O432 | 1956-09-04 16:18 | Jupiter Conj | other | 0.973455 | 951.44 | 0.400859 | +0.000014 | -0.75322 | +2.0025 | +63.8071 | -0.0004 | +0.0000 | +0.0001 |
| C432 | 1992-09-17 18:32 | Jupiter Conj | — | 1.062432 | 954.66 | 0.368940 | +0.000009 | -0.75959 | +0.2866 | +9.0550 | -0.0003 | +0.0000 | +0.0001 |
| O433 | 1957-01-08 14:23 | Mars East | other | 89.999999 | 975.45 | 0.001882 | +0.001883 | -0.43557 | +1.3119 | +72.2882 | -0.1037 | +0.0000 | +0.1245 |
| C433 | 1978-04-26 19:13 | Mars East | — | 89.999994 | 953.10 | 0.002008 | +0.002010 | -0.55134 | -0.2073 | -9.0255 | -0.0875 | +0.0000 | +0.0888 |
| O434 | 1958-11-11 12:21 | Venus Sup | slow | 0.667116 | 968.99 | 0.298474 | -0.000025 | +0.24990 | +0.6866 | -65.9432 | -0.0024 | +0.0000 | +0.0032 |
| C434 | 1960-06-22 16:25 | Venus Sup | near | 0.362435 | 943.70 | 0.525184 | +0.000098 | +0.27457 | -0.1036 | +9.0531 | +0.0085 | +0.0000 | -0.0121 |
| O435 | 1961-12-14 18:29 | Mars Conj | slow | 0.608352 | 974.59 | 0.466828 | -0.000070 | -0.27360 | +0.9270 | +81.3153 | +0.0062 | +0.0000 | -0.0041 |
| C435 | 1976-11-25 01:21 | Mars Conj | disc | 0.262612 | 971.84 | 1.091830 | -0.000379 | -0.29464 | -0.0554 | -4.5152 | +0.0309 | +0.0000 | -0.0200 |
| O436 | 1962-01-27 10:20 | Venus Sup | other | 1.116867 | 974.08 | 0.180334 | -0.000017 | +0.24000 | +1.0188 | -101.8794 | -0.0016 | +0.0000 | +0.0024 |
| C436 | 1968-06-20 10:22 | Venus Sup | near | 0.310892 | 943.85 | 0.612563 | +0.000148 | +0.27436 | -0.1876 | +16.4087 | +0.0130 | +0.0000 | -0.0182 |
| O437 | 1962-08-24 13:40 | Uranus Conj | other | 0.713992 | 948.88 | 0.612811 | +0.000027 | -0.90212 | +2.3168 | +61.6374 | -0.0007 | +0.0000 | +0.0000 |
| C437 | 1976-10-30 18:49 | Uranus Conj | near | 0.435797 | 966.27 | 1.024419 | -0.000121 | -0.93791 | -0.6279 | -16.0675 | +0.0031 | +0.0000 | -0.0002 |
| O438 | 1965-04-12 04:22 | Venus Sup | slow | 1.157395 | 956.80 | 0.168723 | +0.000002 | +0.25823 | +0.9256 | -86.0300 | +0.0002 | +0.0000 | -0.0002 |
| C438 | 1963-08-30 01:31 | Venus Sup | — | 1.388592 | 949.99 | 0.138357 | +0.000008 | +0.27351 | -0.3138 | +27.5374 | +0.0007 | +0.0000 | -0.0010 |
| O439 | 1966-11-09 00:40 | Venus Sup | slow | 0.721757 | 968.38 | 0.275546 | -0.000022 | +0.25083 | +0.6999 | -66.9730 | -0.0021 | +0.0000 | +0.0029 |
| C439 | 1992-06-13 16:31 | Venus Sup | disc | 0.154656 | 944.43 | 1.235069 | +0.000441 | +0.27395 | -0.0313 | +2.7405 | +0.0387 | +0.0000 | -0.0543 |
| O440 | 1970-01-24 20:28 | Venus Sup | slow | 1.073927 | 974.37 | 0.187633 | -0.000017 | +0.23988 | +0.7278 | -72.8142 | -0.0017 | +0.0000 | +0.0023 |
| C440 | 1995-08-21 00:05 | Venus Sup | — | 1.331975 | 948.05 | 0.143747 | +0.000005 | +0.27487 | -0.0063 | +0.5527 | +0.0005 | +0.0000 | -0.0006 |
| O441 | 1971-03-06 19:04 | Mercury Sup | other | 1.696794 | 966.78 | 0.075588 | -0.000003 | +0.90676 | +2.3015 | -60.9161 | -0.0001 | +0.0000 | +0.0002 |
| C441 | 1965-09-27 14:28 | Mercury Sup | — | 1.369048 | 957.23 | 0.096007 | -0.000001 | +0.80886 | +0.0762 | -2.2615 | -0.0000 | +0.0000 | +0.0001 |
| O442 | 1973-04-09 19:14 | Venus Sup | slow | 1.190901 | 957.44 | 0.164170 | -0.000001 | +0.25741 | +0.7240 | -67.5041 | -0.0000 | +0.0000 | +0.0002 |
| C442 | 1997-04-02 13:46 | Venus Sup | — | 1.281287 | 959.47 | 0.153165 | +0.000005 | +0.25518 | +0.0362 | -3.4030 | +0.0005 | +0.0000 | -0.0005 |
| O443 | 1974-10-14 12:57 | Mars Conj | other | 0.547370 | 961.75 | 0.528743 | -0.000025 | -0.32650 | +1.0843 | +79.7024 | +0.0018 | +0.0000 | -0.0011 |
| C443 | 1953-07-08 21:00 | Mars Conj | — | 0.952671 | 943.48 | 0.295248 | +0.000022 | -0.29782 | +0.3457 | +27.8578 | -0.0018 | +0.0000 | +0.0011 |
| O444 | 1978-01-22 06:16 | Venus Sup | slow | 1.028284 | 974.63 | 0.196041 | -0.000020 | +0.23966 | -0.6404 | +64.1278 | -0.0021 | +0.0000 | +0.0028 |
| C444 | 1979-08-25 12:39 | Venus Sup | — | 1.364096 | 948.99 | 0.140594 | +0.000005 | +0.27407 | +0.2263 | -19.8156 | +0.0005 | +0.0000 | -0.0006 |
| O445 | 1984-08-29 22:03 | Mars East | slow | 90.000004 | 950.05 | 0.001648 | +0.001650 | -0.38508 | +0.9883 | +61.5941 | -0.1028 | +0.0000 | +0.1487 |
| C445 | 1971-12-15 11:35 | Mars East | — | 89.999998 | 974.62 | 0.001800 | +0.001800 | -0.38959 | -0.4756 | -29.2972 | -0.1109 | +0.0000 | +0.1440 |
| O446 | 1986-01-19 16:06 | Venus Sup | other | 0.980537 | 974.88 | 0.205668 | -0.000022 | +0.23933 | +1.3157 | -131.9371 | -0.0021 | +0.0000 | +0.0031 |
| C446 | 1984-06-15 22:33 | Venus Sup | disc | 0.207160 | 944.22 | 0.920691 | +0.000256 | +0.27410 | -0.0955 | +8.3577 | +0.0224 | +0.0000 | -0.0317 |
| O447 | 1986-11-15 18:43 | Mars East | other | 90.000001 | 969.90 | 0.001708 | +0.001708 | -0.34732 | -1.1758 | -81.2464 | -0.1181 | +0.0000 | +0.1666 |
| C447 | 1982-07-09 07:04 | Mars East | — | 89.999999 | 943.52 | 0.001796 | +0.001797 | -0.47743 | +0.2003 | +10.0677 | -0.0903 | +0.0000 | +0.1110 |
| O448 | 1986-12-27 14:05 | Neptune Conj | other | 1.011460 | 975.38 | 0.454359 | -0.000026 | -0.98154 | -2.8316 | -69.2357 | +0.0006 | +0.0000 | -0.0000 |
| C448 | 1970-11-23 08:08 | Neptune Conj | — | 1.621665 | 971.46 | 0.282206 | -0.000010 | -0.97340 | +0.1054 | +2.5991 | +0.0002 | +0.0000 | -0.0000 |
| O449 | 1987-12-23 07:53 | Mercury Sup | other | 1.525922 | 975.17 | 0.099437 | -0.000007 | +0.56750 | +1.6554 | -70.0068 | -0.0003 | +0.0000 | +0.0006 |
| C449 | 1966-05-27 06:38 | Mercury Sup | near | 0.496755 | 946.68 | 0.216360 | +0.000020 | +1.23814 | -0.0358 | +0.6939 | +0.0004 | +0.0000 | -0.0013 |
| O450 | 1988-12-22 19:47 | Uranus Conj | disc | 0.218436 | 975.24 | 2.071987 | -0.001154 | -0.96039 | +2.7916 | +69.7620 | +0.0289 | +0.0000 | -0.0015 |
| C450 | 1968-09-22 14:02 | Uranus Conj | — | 0.705237 | 955.95 | 0.625236 | +0.000009 | -0.91626 | +0.3787 | +9.9193 | -0.0002 | +0.0000 | +0.0000 |
| O451 | 1989-04-04 23:30 | Venus Sup | slow | 1.253336 | 958.79 | 0.156383 | +0.000003 | +0.25583 | -0.6663 | +62.5097 | +0.0003 | +0.0000 | -0.0003 |
| C451 | 1954-01-30 00:18 | Venus Sup | — | 1.157321 | 973.70 | 0.173922 | -0.000012 | +0.24021 | +0.2992 | -29.8889 | -0.0011 | +0.0000 | +0.0016 |
| O452 | 1990-11-01 15:16 | Venus Sup | slow | 0.874709 | 966.56 | 0.226558 | -0.000005 | +0.25374 | +0.7825 | -74.0166 | -0.0005 | +0.0000 | +0.0007 |
| C452 | 1981-04-07 09:23 | Venus Sup | — | 1.223033 | 958.08 | 0.160049 | +0.000002 | +0.25661 | -0.0453 | +4.2369 | +0.0002 | +0.0000 | -0.0003 |
| O453 | 1991-11-08 09:17 | Mars Conj | disc | 0.079924 | 968.12 | 1.553321 | -0.001317 | -0.31228 | +1.0169 | +78.1504 | +0.1017 | -0.1340 | -0.2664 |
| C453 | 1979-01-20 12:18 | Mars Conj | — | 1.024979 | 974.81 | 0.271989 | -0.000030 | -0.23685 | +0.1099 | +11.1351 | +0.0031 | +0.0000 | -0.0021 |
| O454 | 1993-12-27 02:29 | Mars Conj | slow | 0.789671 | 975.40 | 0.357489 | -0.000039 | -0.26050 | +0.8845 | +81.4892 | +0.0036 | +0.0000 | -0.0025 |
| C454 | 1987-08-25 07:33 | Mars Conj | — | 1.125546 | 948.89 | 0.255197 | +0.000013 | -0.32847 | +0.3364 | +24.5826 | -0.0010 | +0.0000 | +0.0006 |
| O455 | 1994-01-17 02:05 | Venus Sup | slow | 0.930829 | 975.02 | 0.216695 | -0.000023 | +0.23907 | +0.6253 | -62.7778 | -0.0023 | +0.0000 | +0.0031 |
| C455 | 1971-08-27 18:55 | Venus Sup | — | 1.377339 | 949.45 | 0.139356 | +0.000007 | +0.27381 | -0.1809 | +15.8535 | +0.0006 | +0.0000 | -0.0009 |
| O456 | 1997-01-19 13:08 | Jupiter Conj | near | 0.357926 | 974.90 | 1.112697 | -0.000431 | -0.78299 | +2.2198 | +68.0405 | +0.0132 | +0.0000 | -0.0025 |
| C456 | 1973-01-10 09:20 | Jupiter Conj | disc | 0.188083 | 975.42 | 2.125862 | -0.000941 | -0.78785 | -0.2945 | -8.9710 | +0.0287 | +0.0000 | -0.0054 |
| O457 | 1998-05-12 19:43 | Mars Conj | disc | 0.045014 | 949.45 | 0.883944 | +0.001278 | -0.24476 | +3.0522 | +299.2836 | -0.1260 | +0.6249 | +0.3259 |
| C457 | 1968-06-21 15:48 | Mars Conj | — | 0.737269 | 943.77 | 0.378235 | +0.000040 | -0.28198 | -0.2729 | -23.2260 | -0.0034 | +0.0000 | +0.0022 |
| O458 | 1998-10-30 04:23 | Venus Sup | other | 0.922239 | 965.91 | 0.214613 | -0.000005 | +0.25460 | +1.3833 | -130.3974 | -0.0005 | +0.0000 | +0.0006 |
| C458 | 1974-11-06 13:09 | Venus Sup | — | 0.774825 | 967.79 | 0.256376 | -0.000016 | +0.25184 | -0.0009 | +0.0867 | -0.0015 | +0.0000 | +0.0021 |
| O459 | 1999-08-07 20:57 | Mars East | other | 89.999996 | 945.86 | 0.001701 | +0.001701 | -0.42627 | +1.1710 | +65.9285 | -0.0958 | +0.0000 | +0.1304 |
| C459 | 1961-04-05 07:07 | Mars East | — | 89.999993 | 958.66 | 0.002028 | +0.002030 | -0.55000 | +0.2911 | +12.7019 | -0.0886 | +0.0000 | +0.0892 |

</details>

<details>
<summary>Pairs for outliers in 2000…2049</summary>

| Pair | NAOJ TT | Event | Group | Sep (°) | Radius (″) | Bend (″) | δλ (″) | Rate (°/day) | Miss (″) | Stock (s) | ΔOff (s) | ΔFloor (s) | ΔStar (s) |
|---:|:---|:---|:---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| O460 | 2002-11-14 04:41 | Mercury Sup | disc | 0.126938 | 969.50 | 1.173183 | -0.000658 | +0.59099 | +1.4834 | -60.2416 | -0.0268 | +0.0000 | +0.0579 |
| C460 | 2018-02-17 12:28 | Mercury Sup | — | 1.975785 | 970.67 | 0.068403 | -0.000003 | +0.80404 | -0.5205 | +15.5356 | -0.0001 | +0.0000 | +0.0002 |
| O461 | 2003-01-30 23:33 | Neptune Conj | disc | 0.034545 | 973.68 | 0.427470 | -0.001444 | -0.98119 | +8.2545 | +201.9062 | +0.0354 | -0.1736 | -0.1671 |
| C461 | 2015-02-26 04:56 | Neptune Conj | — | 0.732344 | 968.90 | 0.623126 | -0.000083 | -0.96772 | -0.2057 | -5.1018 | +0.0021 | +0.0000 | -0.0001 |
| O462 | 2003-03-13 11:39 | Saturn East | other | 90.000002 | 965.14 | 0.003669 | +0.003670 | -0.96188 | +2.5560 | +63.7757 | -0.0916 | +0.0000 | +0.0107 |
| C462 | 2019-10-07 19:08 | Saturn East | — | 90.000000 | 959.75 | 0.003687 | +0.003688 | -0.95469 | -0.1509 | -3.7935 | -0.0927 | +0.0000 | +0.0097 |
| O463 | 2005-02-03 19:29 | Neptune Conj | disc | 0.097197 | 973.05 | 1.202005 | -0.000582 | -0.97965 | +2.9104 | +71.3009 | +0.0143 | -0.0415 | -0.0433 |
| C463 | 2042-04-27 22:16 | Neptune Conj | — | 1.703636 | 952.95 | 0.263201 | +0.000000 | -0.93497 | +0.4176 | +10.7199 | -0.0000 | +0.0000 | +0.0000 |
| O464 | 2008-06-09 04:22 | Venus Sup | disc | 0.048602 | 944.86 | 1.355611 | +0.001257 | +0.27442 | +1.4198 | -124.1718 | +0.1108 | -0.2078 | -0.1701 |
| C464 | 2040-05-31 02:26 | Venus Sup | disc | 0.166884 | 946.11 | 1.148316 | +0.000240 | +0.27113 | +0.3094 | -27.3863 | +0.0213 | +0.0000 | -0.0297 |
| O465 | 2010-10-17 01:06 | Mercury Sup | other | 0.879881 | 962.39 | 0.158051 | -0.000008 | +0.70403 | +1.8097 | -61.6922 | -0.0003 | +0.0000 | +0.0007 |
| C465 | 2013-08-24 20:57 | Mercury Sup | — | 1.755379 | 948.96 | 0.067632 | +0.000002 | +1.01040 | -1.2225 | +29.0377 | +0.0000 | +0.0000 | -0.0001 |
| O466 | 2014-10-25 07:32 | Venus Sup | slow | 1.010705 | 964.56 | 0.195322 | -0.000006 | +0.25614 | +0.8606 | -80.6343 | -0.0006 | +0.0000 | +0.0008 |
| C466 | 2021-03-26 06:59 | Venus Sup | — | 1.352708 | 961.60 | 0.145644 | +0.000001 | +0.25326 | +0.2583 | -24.4801 | +0.0000 | +0.0000 | -0.0002 |
| O467 | 2016-06-06 21:40 | Venus Sup | disc | 0.005505 | 945.11 | 0.153541 | +0.001479 | +0.27391 | -7.2382 | +634.2091 | +0.1306 | -0.6454 | -0.2005 |
| C467 | 2011-08-16 12:09 | Venus Sup | — | 1.292479 | 947.25 | 0.147934 | +0.000009 | +0.27571 | +0.3114 | -27.1102 | +0.0008 | +0.0000 | -0.0011 |
| O468 | 2018-01-09 07:03 | Venus Sup | other | 0.768546 | 975.43 | 0.262598 | -0.000045 | +0.23901 | +1.2794 | -128.4742 | -0.0045 | +0.0000 | +0.0061 |
| C468 | 2032-06-02 09:09 | Venus Sup | disc | 0.113197 | 945.74 | 1.695479 | +0.001111 | +0.27212 | +0.0454 | -4.0006 | +0.0985 | +0.0000 | -0.1371 |
| O469 | 2018-12-03 00:35 | Mars East | other | 90.000003 | 973.02 | 0.001758 | +0.001759 | -0.36905 | -1.0678 | -69.4402 | -0.1143 | +0.0000 | +0.1543 |
| C469 | 2012-06-08 02:31 | Mars East | — | 89.999998 | 945.05 | 0.001904 | +0.001905 | -0.52168 | -0.4912 | -22.5973 | -0.0876 | +0.0000 | +0.0970 |
| O470 | 2022-10-22 21:19 | Venus Sup | other | 1.052001 | 963.89 | 0.187413 | -0.000007 | +0.25708 | +1.4840 | -138.5380 | -0.0005 | +0.0000 | +0.0009 |
| C470 | 2029-03-23 20:13 | Venus Sup | — | 1.371938 | 962.25 | 0.143771 | +0.000002 | +0.25249 | -0.1118 | +10.6264 | +0.0002 | +0.0000 | -0.0003 |
| O471 | 2024-06-04 15:33 | Venus Sup | disc | 0.059545 | 945.45 | 1.660821 | +0.001977 | +0.27344 | -0.9181 | +80.5848 | +0.1748 | -0.1630 | -0.2684 |
| C471 | 2000-06-11 10:32 | Venus Sup | disc | 0.101944 | 944.65 | 1.880071 | +0.000998 | +0.27423 | -0.2876 | +25.1660 | +0.0878 | +0.0000 | -0.1222 |
| O472 | 2024-09-30 21:11 | Mercury Sup | other | 1.297853 | 958.03 | 0.102230 | -0.000002 | +0.79088 | +2.3578 | -71.5491 | -0.0000 | +0.0000 | +0.0002 |
| C472 | 2011-02-25 08:49 | Mercury Sup | — | 1.870782 | 969.11 | 0.070620 | -0.000004 | +0.84899 | +0.9120 | -25.7818 | -0.0001 | +0.0000 | +0.0003 |
| O473 | 2026-05-22 14:27 | Uranus Conj | disc | 0.161173 | 947.58 | 1.977179 | +0.000265 | -0.90651 | +2.4789 | +65.6289 | -0.0070 | +0.0027 | +0.0032 |
| C473 | 2036-07-06 19:20 | Uranus Conj | near | 0.379011 | 943.52 | 1.149779 | +0.000248 | -0.89329 | +0.6036 | +16.2168 | -0.0067 | +0.0000 | +0.0004 |
| O474 | 2027-08-12 00:22 | Venus Sup | slow | 1.246059 | 946.51 | 0.153253 | +0.000006 | +0.27607 | -0.8982 | +78.0841 | +0.0005 | +0.0000 | -0.0007 |
| C474 | 2035-08-09 18:41 | Venus Sup | — | 1.220150 | 946.10 | 0.156397 | +0.000007 | +0.27616 | +0.2313 | -20.0977 | +0.0006 | +0.0000 | -0.0008 |
| O475 | 2028-05-30 22:47 | Uranus Conj | disc | 0.052730 | 946.10 | 0.646132 | +0.000807 | -0.90302 | +3.6547 | +97.1343 | -0.0215 | +0.1089 | +0.1025 |
| C475 | 2018-04-18 14:01 | Uranus Conj | near | 0.525184 | 955.26 | 0.842634 | +0.000076 | -0.92074 | +0.2877 | +7.4991 | -0.0020 | +0.0000 | +0.0001 |
| O476 | 2028-12-21 08:01 | Mars West | other | 89.999996 | 975.06 | 0.002095 | -0.002097 | -0.59009 | +2.0170 | +82.0363 | +0.0853 | +0.0000 | -0.0832 |
| C476 | 2022-08-27 05:29 | Mars West | — | 90.000003 | 949.29 | 0.001640 | -0.001641 | -0.40749 | +0.0926 | +5.4553 | +0.0966 | +0.0000 | -0.1407 |
| O477 | 2028-12-27 08:37 | Neptune East | other | 90.000003 | 975.40 | 0.004007 | +0.004008 | -1.01264 | +2.6084 | +61.8207 | -0.0950 | +0.0000 | +0.0032 |
| C477 | 2004-11-04 17:35 | Neptune East | — | 90.000000 | 967.45 | 0.003974 | +0.003974 | -0.99606 | +1.0666 | +25.6995 | -0.0958 | +0.0000 | +0.0032 |
| O478 | 2030-10-20 11:14 | Venus Sup | other | 1.091381 | 963.27 | 0.180434 | -0.000002 | +0.25805 | +1.2636 | -117.5207 | -0.0002 | +0.0000 | +0.0002 |
| C478 | 2045-03-18 22:25 | Venus Sup | — | 1.403240 | 963.61 | 0.140912 | +0.000000 | +0.25078 | -0.1860 | +17.7972 | +0.0000 | +0.0000 | -0.0001 |
| O479 | 2033-01-12 23:58 | Mercury Sup | other | 1.970213 | 975.35 | 0.074960 | -0.000005 | +0.62698 | +2.0128 | -77.0476 | -0.0002 | +0.0000 | +0.0005 |
| C479 | 2049-03-22 04:46 | Mercury Sup | — | 1.343055 | 962.77 | 0.091252 | +0.000001 | +0.99466 | -0.4814 | +11.6156 | +0.0000 | +0.0000 | +0.0000 |
| O480 | 2033-03-04 14:29 | Mars West | other | 90.000000 | 967.30 | 0.001972 | -0.001972 | -0.47789 | +2.0817 | +104.5420 | +0.0990 | +0.0000 | -0.1072 |
| C480 | 2037-07-31 05:23 | Mars West | — | 89.999995 | 945.00 | 0.001575 | -0.001576 | -0.34662 | +0.0508 | +3.5195 | +0.1091 | +0.0000 | -0.1689 |
| O481 | 2034-01-04 02:11 | Venus Sup | slow | 0.651477 | 975.53 | 0.309808 | -0.000058 | +0.23925 | -0.8674 | +87.0088 | -0.0058 | +0.0000 | +0.0079 |
| C481 | 2010-01-11 21:07 | Venus Sup | — | 0.824083 | 975.32 | 0.244867 | -0.000040 | +0.23886 | +0.1147 | -11.5292 | -0.0040 | +0.0000 | +0.0054 |
| O482 | 2034-08-19 05:23 | Mars Conj | slow | 1.142535 | 947.72 | 0.250846 | +0.000010 | -0.32582 | +0.9630 | +70.9314 | -0.0008 | +0.0000 | +0.0004 |
| C482 | 2028-03-21 02:37 | Mars Conj | — | 0.810923 | 962.92 | 0.336680 | -0.000012 | -0.21447 | -0.1166 | -13.0430 | +0.0014 | +0.0000 | -0.0010 |
| O483 | 2035-03-27 09:45 | Uranus East | other | 89.999999 | 961.51 | 0.003872 | +0.003872 | -0.97869 | +2.7837 | +68.2641 | -0.0950 | +0.0000 | +0.0052 |
| C483 | 2023-02-04 02:52 | Uranus East | — | 90.000001 | 973.17 | 0.003929 | +0.003930 | -1.00326 | -1.1659 | -27.8902 | -0.0940 | +0.0000 | +0.0048 |
| O484 | 2035-11-12 01:59 | Mercury Sup | disc | 0.029156 | 968.92 | 1.100362 | -0.001855 | +0.60351 | +3.1593 | -125.6377 | -0.0746 | +0.2599 | +0.0645 |
| C484 | 2040-04-30 15:11 | Mercury Sup | disc | 0.233252 | 952.16 | 0.477329 | +0.000102 | +1.17770 | -1.1549 | +23.5343 | +0.0021 | +0.0000 | -0.0066 |
| O485 | 2036-09-23 15:46 | Mars Conj | other | 0.863455 | 956.04 | 0.335018 | -0.000010 | -0.33262 | +1.6922 | +122.0967 | +0.0007 | +0.0000 | -0.0005 |
| C485 | 2015-06-14 15:57 | Mars Conj | — | 0.619409 | 944.41 | 0.448463 | +0.000041 | -0.27414 | +0.1429 | +12.5098 | -0.0036 | +0.0000 | +0.0023 |
| O486 | 2038-10-18 01:42 | Venus Sup | other | 1.128040 | 962.59 | 0.174347 | +0.000000 | +0.25910 | +1.5827 | -146.6043 | +0.0000 | +0.0000 | -0.0001 |
| C486 | 2048-05-28 19:52 | Venus Sup | disc | 0.220361 | 946.51 | 0.869640 | +0.000199 | +0.27047 | -0.3311 | +29.3841 | +0.0177 | +0.0000 | -0.0248 |
| O487 | 2038-10-22 00:41 | Uranus West | other | 89.999999 | 963.64 | 0.003878 | -0.003877 | -0.98293 | +2.5009 | +61.0649 | +0.0947 | +0.0000 | -0.0052 |
| C487 | 2013-07-04 06:23 | Uranus West | — | 90.000000 | 943.48 | 0.003806 | -0.003806 | -0.94280 | +0.9996 | +25.4467 | +0.0969 | +0.0000 | -0.0050 |
| O488 | 2038-11-01 07:02 | Mars Conj | disc | 0.214864 | 966.31 | 1.345655 | -0.000389 | -0.31676 | +1.6932 | +128.2903 | +0.0295 | +0.0000 | -0.0185 |
| C488 | 2008-12-05 22:05 | Mars Conj | near | 0.462787 | 973.55 | 0.616384 | -0.000071 | -0.28337 | +0.0750 | +6.3532 | +0.0060 | +0.0000 | -0.0040 |
| O489 | 2042-01-01 12:18 | Venus Sup | slow | 0.591487 | 975.50 | 0.341192 | -0.000058 | +0.23931 | +0.8443 | -84.6763 | -0.0058 | +0.0000 | +0.0079 |
| C489 | 2026-01-06 16:37 | Venus Sup | — | 0.710817 | 975.49 | 0.283937 | -0.000054 | +0.23917 | -0.1778 | +17.8393 | -0.0055 | +0.0000 | +0.0073 |
| O490 | 2043-02-20 17:48 | Mars Conj | slow | 1.054318 | 970.19 | 0.260931 | -0.000023 | -0.21749 | +0.8837 | +97.5145 | +0.0025 | +0.0000 | -0.0018 |
| C490 | 2032-07-11 05:17 | Mars Conj | — | 0.979347 | 943.52 | 0.287456 | +0.000033 | -0.29929 | +0.2657 | +21.3078 | -0.0026 | +0.0000 | +0.0016 |
| O491 | 2044-01-05 19:39 | Jupiter Conj | disc | 0.079466 | 975.53 | 1.133909 | -0.001298 | -0.79037 | +2.8643 | +86.9752 | +0.0396 | -0.1340 | -0.1569 |
| C491 | 2007-12-23 05:57 | Jupiter Conj | disc | 0.182904 | 975.24 | 2.191787 | -0.001217 | -0.79158 | -0.2131 | -6.4598 | +0.0370 | +0.0000 | -0.0069 |
| O492 | 2046-10-15 16:03 | Venus Sup | slow | 1.162816 | 961.93 | 0.168919 | -0.000004 | +0.26008 | +0.9849 | -90.8841 | -0.0003 | +0.0000 | +0.0005 |
| C492 | 2037-03-21 09:17 | Venus Sup | — | 1.388767 | 962.92 | 0.142204 | +0.000002 | +0.25160 | -0.2374 | +22.6412 | +0.0002 | +0.0000 | -0.0003 |
| O493 | 2047-06-25 02:58 | Mars Conj | slow | 0.775831 | 943.71 | 0.359775 | +0.000048 | -0.28384 | -0.7317 | -61.8720 | -0.0041 | +0.0000 | +0.0026 |
| C493 | 2019-09-02 10:44 | Mars Conj | — | 1.082453 | 950.58 | 0.266026 | +0.000007 | -0.33092 | -0.1662 | -12.0515 | -0.0005 | +0.0000 | +0.0003 |
| O494 | 2049-12-29 21:55 | Venus Sup | near | 0.529528 | 975.41 | 0.381035 | -0.000067 | +0.23937 | +1.2772 | -128.0525 | -0.0067 | +0.0000 | +0.0092 |
| C494 | 2002-01-14 11:33 | Venus Sup | — | 0.878292 | 975.18 | 0.229707 | -0.000030 | +0.23889 | +0.0573 | -5.7532 | -0.0029 | +0.0000 | +0.0040 |

</details>

<details>
<summary>Pairs for outliers in 2050…2100</summary>

| Pair | NAOJ TT | Event | Group | Sep (°) | Radius (″) | Bend (″) | δλ (″) | Rate (°/day) | Miss (″) | Stock (s) | ΔOff (s) | ΔFloor (s) | ΔStar (s) |
|---:|:---|:---|:---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| O495 | 2050-04-06 18:51 | Mars West | other | 89.999999 | 958.58 | 0.001837 | -0.001837 | -0.39667 | +1.0756 | +65.0791 | +0.1112 | +0.0000 | -0.1350 |
| C495 | 2069-08-16 05:40 | Mars West | — | 89.999995 | 947.19 | 0.001606 | -0.001607 | -0.38061 | +0.2199 | +13.8646 | +0.1013 | +0.0000 | -0.1523 |
| O496 | 2053-03-16 11:06 | Venus Sup | other | 1.415169 | 964.27 | 0.139892 | +0.000001 | +0.25014 | -1.2551 | +120.4180 | +0.0001 | +0.0000 | -0.0002 |
| C496 | 2080-05-19 16:27 | Venus Sup | near | 0.432327 | 948.06 | 0.444298 | +0.000087 | +0.26783 | -0.2134 | +19.1242 | +0.0077 | +0.0000 | -0.0109 |
| O497 | 2055-11-28 13:53 | Mars Conj | near | 0.314675 | 972.22 | 0.910244 | -0.000217 | -0.29238 | +1.1237 | +92.2346 | +0.0178 | +0.0000 | -0.0117 |
| C497 | 2081-08-13 01:28 | Mars Conj | — | 1.148162 | 946.67 | 0.248996 | +0.000010 | -0.32246 | -0.1633 | -12.1506 | -0.0008 | +0.0000 | +0.0005 |
| O498 | 2059-06-03 00:06 | Mars East | other | 90.000003 | 945.85 | 0.001924 | +0.001925 | -0.52901 | -1.6828 | -76.3439 | -0.0873 | +0.0000 | +0.0949 |
| C498 | 2095-09-18 11:58 | Mars East | — | 89.999997 | 954.37 | 0.001630 | +0.001632 | -0.35941 | +0.3466 | +23.1457 | -0.1090 | +0.0000 | +0.1619 |
| O499 | 2062-10-10 21:47 | Venus Sup | other | 1.225555 | 960.57 | 0.159860 | -0.000004 | +0.26162 | +1.3113 | -120.2961 | -0.0004 | +0.0000 | +0.0005 |
| C499 | 2093-03-04 00:39 | Venus Sup | — | 1.434674 | 967.57 | 0.138807 | -0.000005 | +0.24680 | +0.2478 | -24.0959 | -0.0006 | +0.0000 | +0.0007 |
| O500 | 2065-01-30 09:12 | Mercury Sup | other | 2.084781 | 973.74 | 0.068193 | -0.000003 | +0.70393 | +2.1551 | -73.4791 | -0.0001 | +0.0000 | +0.0003 |
| C500 | 2090-06-11 16:20 | Mercury Sup | — | 0.863078 | 944.83 | 0.123734 | +0.000007 | +1.24615 | -0.9631 | +18.5493 | +0.0001 | +0.0000 | -0.0004 |
| O501 | 2065-12-24 17:34 | Venus Sup | near | 0.402874 | 975.20 | 0.500635 | -0.000091 | +0.23985 | -1.4152 | +141.6132 | -0.0091 | +0.0000 | +0.0122 |
| C501 | 2054-10-13 06:46 | Venus Sup | — | 1.195359 | 961.26 | 0.164111 | -0.000003 | +0.26089 | +0.1228 | -11.2995 | -0.0003 | +0.0000 | +0.0003 |
| O502 | 2068-10-01 21:52 | Mars Conj | other | 0.746489 | 958.21 | 0.387787 | -0.000001 | -0.33119 | +1.0551 | +76.4581 | +0.0001 | +0.0000 | -0.0001 |
| C502 | 2079-07-05 01:21 | Mars Conj | — | 0.903689 | 943.47 | 0.310363 | +0.000025 | -0.29261 | -0.1166 | -9.5616 | -0.0020 | +0.0000 | +0.0013 |
| O503 | 2069-03-11 12:15 | Venus Sup | slow | 1.431130 | 965.68 | 0.138682 | -0.000003 | +0.24898 | +0.6290 | -60.6315 | -0.0003 | +0.0000 | +0.0003 |
| C503 | 2099-07-22 21:25 | Venus Sup | — | 0.957464 | 944.08 | 0.198676 | +0.000021 | +0.27670 | -0.2943 | +25.5227 | +0.0019 | +0.0000 | -0.0026 |
| O504 | 2069-12-10 20:06 | Uranus Conj | disc | 0.064461 | 973.97 | 0.812377 | -0.001147 | -0.95865 | +3.5680 | +89.3264 | +0.0288 | -0.1411 | -0.1329 |
| C504 | 2051-09-18 21:44 | Uranus Conj | — | 0.717502 | 954.61 | 0.613620 | +0.000020 | -0.91272 | +0.1113 | +2.9257 | -0.0005 | +0.0000 | +0.0000 |
| O505 | 2070-10-08 12:47 | Venus Sup | other | 1.253560 | 959.85 | 0.156078 | -0.000005 | +0.26236 | +1.6351 | -149.5705 | -0.0005 | +0.0000 | +0.0005 |
| C505 | 2067-07-31 19:40 | Venus Sup | — | 1.100443 | 944.93 | 0.173082 | +0.000014 | +0.27684 | +0.2818 | -24.4322 | +0.0012 | +0.0000 | -0.0017 |
| O506 | 2070-11-10 18:24 | Mars Conj | disc | 0.027675 | 968.54 | 0.538609 | -0.000300 | -0.31048 | +3.9165 | +302.7486 | +0.0233 | -0.1130 | -0.0611 |
| C506 | 2096-07-29 05:29 | Mars Conj | — | 1.112945 | 944.74 | 0.255183 | +0.000023 | -0.31305 | -0.1476 | -11.3193 | -0.0018 | +0.0000 | +0.0011 |
| O507 | 2073-11-04 09:56 | Jupiter West | other | 89.999999 | 967.07 | 0.003392 | -0.003392 | -0.92429 | +2.5536 | +66.3073 | +0.0881 | +0.0000 | -0.0185 |
| C507 | 2080-05-10 04:49 | Jupiter West | — | 89.999998 | 950.04 | 0.003298 | -0.003298 | -0.87628 | -0.4686 | -12.8335 | +0.0903 | +0.0000 | -0.0201 |
| O508 | 2073-11-14 03:26 | Mars West | other | 90.000006 | 969.39 | 0.001998 | -0.001999 | -0.57234 | +1.9203 | +80.5251 | +0.0838 | +0.0000 | -0.0888 |
| C508 | 2065-03-15 13:02 | Mars West | — | 90.000000 | 964.58 | 0.001931 | -0.001931 | -0.45165 | -0.2000 | -10.6264 | +0.1026 | +0.0000 | -0.1150 |
| O509 | 2078-10-06 03:45 | Venus Sup | other | 1.279510 | 959.18 | 0.152721 | -0.000003 | +0.26313 | +1.6684 | -152.1790 | -0.0003 | +0.0000 | +0.0003 |
| C509 | 2061-03-13 23:36 | Venus Sup | — | 1.424389 | 964.96 | 0.139159 | +0.000001 | +0.24955 | -0.1289 | +12.3927 | +0.0001 | +0.0000 | -0.0000 |
| O510 | 2079-01-15 00:21 | Saturn Conj | disc | 0.026660 | 975.27 | 0.351265 | -0.001276 | -0.90313 | -5.7648 | -153.1947 | +0.0341 | -0.1666 | -0.1490 |
| C510 | 2052-02-12 01:54 | Saturn Conj | — | 1.094068 | 971.94 | 0.392784 | -0.000036 | -0.89082 | +0.8521 | +22.9561 | +0.0010 | +0.0000 | -0.0001 |
| O511 | 2080-12-03 00:07 | Mercury Sup | other | 0.862040 | 972.99 | 0.176151 | -0.000018 | +0.55698 | -1.4170 | +61.0567 | -0.0008 | +0.0000 | +0.0016 |
| C511 | 2060-04-26 08:18 | Mercury Sup | near | 0.359321 | 953.25 | 0.312385 | +0.000030 | +1.16163 | +0.0122 | -0.2519 | +0.0006 | +0.0000 | -0.0020 |
| O512 | 2081-11-12 09:04 | Mercury Sup | disc | 0.052812 | 968.96 | 1.991930 | -0.001918 | +0.60218 | +1.9372 | -77.2067 | -0.0773 | +0.0320 | +0.0669 |
| C512 | 2086-05-01 20:04 | Mercury Sup | disc | 0.218610 | 952.14 | 0.509078 | +0.000128 | +1.17896 | +1.3397 | -27.2715 | +0.0026 | +0.0000 | -0.0082 |
| O513 | 2081-12-19 13:18 | Venus Sup | near | 0.272914 | 974.87 | 0.738768 | -0.000243 | +0.24089 | +0.7614 | -75.8572 | -0.0242 | +0.0000 | +0.0328 |
| C513 | 2077-03-09 00:36 | Venus Sup | — | 1.435134 | 966.30 | 0.138448 | -0.000003 | +0.24839 | -0.2157 | +20.8403 | -0.0003 | +0.0000 | +0.0005 |
| O514 | 2082-04-21 14:54 | Mars West | other | 89.999999 | 954.69 | 0.001776 | -0.001776 | -0.36461 | +1.4425 | +94.9482 | +0.1169 | +0.0000 | -0.1499 |
| C514 | 2052-06-27 09:25 | Mars West | — | 89.999993 | 943.57 | 0.001572 | -0.001574 | -0.30387 | +0.3157 | +24.9359 | +0.1243 | +0.0000 | -0.1923 |
| O515 | 2085-03-06 12:37 | Venus Sup | slow | 1.436270 | 966.94 | 0.138496 | -0.000006 | +0.24763 | -0.7372 | +71.4454 | -0.0005 | +0.0000 | +0.0008 |
| C515 | 2051-08-05 06:59 | Venus Sup | — | 1.163474 | 945.47 | 0.163847 | +0.000010 | +0.27636 | +0.2798 | -24.3010 | +0.0008 | +0.0000 | -0.0012 |
| O516 | 2085-10-25 11:06 | Mars Conj | near | 0.342065 | 964.51 | 0.845551 | -0.000076 | -0.32113 | +1.5538 | +116.1293 | +0.0057 | +0.0000 | -0.0035 |
| C516 | 2100-10-11 06:59 | Mars Conj | — | 0.612151 | 960.48 | 0.472993 | -0.000052 | -0.32869 | -0.2414 | -17.6255 | +0.0038 | +0.0000 | -0.0024 |
| O517 | 2085-11-13 19:56 | Uranus East | other | 89.999998 | 969.24 | 0.003916 | +0.003917 | -0.99515 | +2.4899 | +60.0495 | -0.0945 | +0.0000 | +0.0048 |
| C517 | 2060-07-26 11:11 | Uranus East | — | 89.999999 | 944.46 | 0.003796 | +0.003796 | -0.94300 | -0.3537 | -9.0012 | -0.0966 | +0.0000 | +0.0055 |
| O518 | 2086-10-03 19:25 | Venus Sup | other | 1.302990 | 958.53 | 0.149787 | -0.000002 | +0.26401 | +1.1837 | -107.5990 | -0.0002 | +0.0000 | +0.0003 |
| C518 | 2075-07-29 13:58 | Venus Sup | — | 1.066830 | 944.73 | 0.178481 | +0.000012 | +0.27692 | -0.2456 | +21.2883 | +0.0010 | +0.0000 | -0.0014 |
| O519 | 2087-12-09 13:25 | Mars Conj | near | 0.512921 | 973.82 | 0.555599 | -0.000089 | -0.28099 | +1.3538 | +115.6264 | +0.0076 | +0.0000 | -0.0051 |
| C519 | 2075-03-09 06:53 | Mars Conj | — | 0.944676 | 966.37 | 0.289734 | -0.000005 | -0.21371 | -0.0244 | -2.7380 | +0.0006 | +0.0000 | -0.0004 |
| O520 | 2088-05-17 09:03 | Venus Sup | near | 0.484835 | 948.54 | 0.396526 | +0.000057 | +0.26725 | +0.6907 | -62.0288 | +0.0051 | +0.0000 | -0.0071 |
| C520 | 2073-12-22 03:25 | Venus Sup | near | 0.338223 | 975.03 | 0.596184 | -0.000177 | +0.24033 | +0.2700 | -26.9602 | -0.0177 | +0.0000 | +0.0239 |
| O521 | 2091-07-25 02:59 | Venus Sup | other | 0.995268 | 944.27 | 0.191181 | +0.000015 | +0.27688 | -1.0917 | +94.6274 | +0.0013 | +0.0000 | -0.0019 |
| C521 | 2077-03-09 00:36 | Venus Sup | — | 1.435134 | 966.30 | 0.138448 | -0.000003 | +0.24839 | -0.2157 | +20.8403 | -0.0003 | +0.0000 | +0.0005 |
| O522 | 2094-06-17 05:48 | Mars Conj | slow | 0.663451 | 944.27 | 0.419085 | +0.000052 | -0.27601 | -0.7524 | -65.4233 | -0.0046 | +0.0000 | +0.0029 |
| C522 | 2098-09-04 12:05 | Mars Conj | — | 1.066265 | 951.02 | 0.270235 | +0.000003 | -0.33124 | +0.2308 | +16.7230 | -0.0002 | +0.0000 | +0.0001 |
| O523 | 2094-10-01 10:54 | Venus Sup | other | 1.324288 | 957.87 | 0.147195 | -0.000004 | +0.26498 | +1.2441 | -112.6802 | -0.0003 | +0.0000 | +0.0005 |
| C523 | 2073-12-22 03:25 | Venus Sup | near | 0.338223 | 975.03 | 0.596184 | -0.000177 | +0.24033 | +0.2700 | -26.9602 | -0.0177 | +0.0000 | +0.0239 |
| O524 | 2096-05-15 01:43 | Venus Sup | slow | 0.536483 | 949.07 | 0.358706 | +0.000040 | +0.26674 | +0.6789 | -61.0814 | +0.0037 | +0.0000 | -0.0050 |
| C524 | 2093-03-04 00:39 | Venus Sup | — | 1.434674 | 967.57 | 0.138807 | -0.000005 | +0.24680 | +0.2478 | -24.0959 | -0.0006 | +0.0000 | +0.0007 |

</details>

<details>
<summary>Pairs for outliers in 2150…2950</summary>

| Pair | NAOJ TT | Event | Group | Sep (°) | Radius (″) | Bend (″) | δλ (″) | Rate (°/day) | Miss (″) | Stock (s) | ΔOff (s) | ΔFloor (s) | ΔStar (s) |
|---:|:---|:---|:---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| O525 | 2200-04-16 14:14 | Venus Sup | slow | 1.123574 | 956.67 | 0.173750 | +0.000000 | +0.25813 | +0.7135 | -66.3331 | +0.0000 | +0.0000 | -0.0000 |
| C525 | 2400-02-15 16:11 | Venus Sup | — | 1.317923 | 972.28 | 0.152341 | -0.000009 | +0.24224 | +0.2725 | -26.9969 | -0.0009 | +0.0000 | +0.0012 |
| O526 | 2300-02-10 13:04 | Mars West | other | 89.999996 | 972.81 | 0.002060 | -0.002060 | -0.53727 | +1.4408 | +64.3613 | +0.0920 | +0.0000 | -0.0924 |
| C526 | 2900-02-25 06:04 | Mars West | — | 89.999998 | 971.81 | 0.002048 | -0.002049 | -0.52962 | +0.2960 | +13.4113 | +0.0928 | +0.0000 | -0.0941 |
| O527 | 2350-07-23 19:44 | Venus Sup | slow | 0.921739 | 943.92 | 0.206351 | +0.000020 | +0.27673 | -0.9265 | +80.3499 | +0.0018 | +0.0000 | -0.0025 |
| C527 | 2300-12-30 05:48 | Venus Sup | near | 0.461636 | 975.15 | 0.436836 | -0.000123 | +0.24019 | +0.0780 | -7.7921 | -0.0124 | +0.0000 | +0.0167 |
| O528 | 2500-02-03 02:05 | Mars Conj | slow | 1.069680 | 974.04 | 0.259865 | -0.000027 | -0.23248 | -0.7635 | -78.8210 | +0.0028 | +0.0000 | -0.0020 |
| C528 | 2350-08-31 14:58 | Mars Conj | — | 1.107737 | 949.00 | 0.259372 | +0.000014 | -0.32884 | +0.0838 | +6.1132 | -0.0010 | +0.0000 | +0.0006 |
| O529 | 2500-10-29 10:29 | Venus Sup | slow | 1.012002 | 963.44 | 0.194685 | -0.000003 | +0.25733 | +0.8402 | -78.3610 | -0.0003 | +0.0000 | +0.0003 |
| C529 | 2300-12-30 05:48 | Venus Sup | near | 0.461636 | 975.15 | 0.436836 | -0.000123 | +0.24019 | +0.0780 | -7.7921 | -0.0124 | +0.0000 | +0.0167 |
| O530 | 2550-10-24 05:49 | Saturn East | other | 90.000001 | 961.88 | 0.003696 | +0.003696 | -0.95884 | -2.4908 | -62.3462 | -0.0925 | +0.0000 | +0.0097 |
| C530 | 2300-04-22 07:17 | Saturn East | — | 90.000001 | 955.66 | 0.003631 | +0.003632 | -0.94341 | +0.3807 | +9.6837 | -0.0924 | +0.0000 | +0.0108 |
| O531 | 2650-12-06 21:27 | Jupiter East | other | 90.000001 | 971.59 | 0.003373 | +0.003374 | -0.91858 | -2.3799 | -62.1793 | -0.0882 | +0.0000 | +0.0196 |
| C531 | 2750-05-01 09:48 | Jupiter East | — | 89.999999 | 955.37 | 0.003349 | +0.003349 | -0.90040 | -0.7801 | -20.7923 | -0.0893 | +0.0000 | +0.0188 |
| O532 | 2700-05-24 21:25 | Jupiter Conj | other | 0.729090 | 949.69 | 0.527171 | +0.000016 | -0.72846 | -1.8742 | -61.7479 | -0.0005 | +0.0000 | +0.0001 |
| C532 | 2600-12-28 13:45 | Jupiter Conj | disc | 0.188010 | 974.61 | 2.131591 | -0.000785 | -0.79203 | +0.4159 | +12.6014 | +0.0239 | +0.0000 | -0.0044 |
| O533 | 2700-06-10 04:20 | Uranus Conj | disc | 0.023347 | 946.68 | 0.286216 | +0.000920 | -0.90468 | -3.9861 | -105.7448 | -0.0245 | +0.1238 | +0.1166 |
| C533 | 2150-11-29 13:24 | Uranus Conj | disc | 0.096037 | 972.05 | 1.208671 | -0.000797 | -0.95341 | +1.1179 | +28.1398 | +0.0201 | -0.0573 | -0.0613 |
| O534 | 2700-09-03 06:20 | Venus Sup | slow | 1.381733 | 948.46 | 0.138696 | +0.000005 | +0.27415 | -0.9944 | +87.0553 | +0.0005 | +0.0000 | -0.0007 |
| C534 | 2400-02-15 16:11 | Venus Sup | — | 1.317923 | 972.28 | 0.152341 | -0.000009 | +0.24224 | +0.2725 | -26.9969 | -0.0009 | +0.0000 | +0.0012 |
| O535 | 2700-10-26 20:18 | Mars Conj | near | 0.425129 | 961.69 | 0.681238 | -0.000020 | -0.32735 | -1.4751 | -108.1504 | +0.0015 | +0.0000 | -0.0009 |
| C535 | 2950-09-15 01:21 | Mars Conj | — | 1.034283 | 950.18 | 0.278361 | +0.000007 | -0.33066 | -0.0549 | -3.9855 | -0.0005 | +0.0000 | +0.0003 |
| O536 | 2750-04-02 04:50 | Venus Sup | other | 1.360082 | 963.18 | 0.145241 | -0.000002 | +0.25165 | -1.0015 | +95.5159 | -0.0002 | +0.0000 | +0.0002 |
| C536 | 2300-12-30 05:48 | Venus Sup | near | 0.461636 | 975.15 | 0.436836 | -0.000123 | +0.24019 | +0.0780 | -7.7921 | -0.0124 | +0.0000 | +0.0167 |
| O537 | 2750-04-27 15:12 | Uranus West | other | 90.000000 | 956.36 | 0.003857 | -0.003857 | -0.96793 | -2.7325 | -67.7522 | +0.0956 | +0.0000 | -0.0050 |
| C537 | 2550-12-05 09:53 | Uranus West | — | 90.000002 | 971.73 | 0.003908 | -0.003908 | -0.99912 | -1.0520 | -25.2701 | +0.0939 | +0.0000 | -0.0052 |
| O538 | 2850-05-18 19:12 | Mars Conj | disc | 0.046530 | 951.43 | 0.920022 | +0.000201 | -0.23666 | +1.3291 | +134.7859 | -0.0205 | +0.1010 | +0.0523 |
| C538 | 2950-09-15 01:21 | Mars Conj | — | 1.034283 | 950.18 | 0.278361 | +0.000007 | -0.33066 | -0.0549 | -3.9855 | -0.0005 | +0.0000 | +0.0003 |
| O539 | 2900-07-10 06:05 | Venus Sup | slow | 0.575123 | 944.02 | 0.331053 | +0.000057 | +0.27465 | -0.7860 | +68.6831 | +0.0050 | +0.0000 | -0.0070 |
| C539 | 2400-02-15 16:11 | Venus Sup | — | 1.317923 | 972.28 | 0.152341 | -0.000009 | +0.24224 | +0.2725 | -26.9969 | -0.0009 | +0.0000 | +0.0012 |
| O540 | 2900-10-04 10:59 | Mars East | slow | 90.000008 | 954.97 | 0.001629 | +0.001631 | -0.35838 | -0.9222 | -61.7596 | -0.1092 | +0.0000 | +0.1626 |
| C540 | 2550-07-14 22:09 | Mars East | — | 90.000000 | 943.64 | 0.001814 | +0.001814 | -0.48600 | -0.2553 | -12.6072 | -0.0896 | +0.0000 | +0.1083 |
| O541 | 2950-01-29 20:54 | Venus Sup | slow | 1.013600 | 974.85 | 0.198886 | -0.000023 | +0.24006 | -0.7704 | +77.0215 | -0.0022 | +0.0000 | +0.0031 |
| C541 | 2400-02-15 16:11 | Venus Sup | — | 1.317923 | 972.28 | 0.152341 | -0.000009 | +0.24224 | +0.2725 | -26.9969 | -0.0009 | +0.0000 | +0.0012 |

</details>

### Reproducing the deflection test

After the [main run](#reproduction-and-provenance), run
`python3 -B _analysis/23-probes/D/outliers.py`. The [driver](../23-probes/D/outliers.py)
creates a temporary copy of `src/planets/apparent.cpp` inside the probe folder,
substitutes just the deflection step, and compiles [the probe](../23-probes/D/deflection.cpp)
in place of that translation unit. It checks the stock vector against `iauLd`
component by component to 2 × 10⁻¹⁵. Under `$D`, `geometry.tsv` covers every
planetary event and `matched.tsv` contains both rows of each pair. The
`ref_` fields are measured at the NAOJ minute. All other geometry uses the stock
instant. Separations in the TSV files are in arcseconds.

This reuses the NAOJ responses below and the study’s shared
[IAU SOFA C release of 2023-10-11](https://www.iausofa.org/2023-10-11c),
`sofa_c-20231011.zip`, fetched 2026-12-17, 3,686,708 bytes, SHA-256
`375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538`.
The driver verifies the archive digest and requires `sofa/build/t_sofa_c`
to pass before using the shared static library. The source references are
`ld.c`, `ldn.c` and `ldsun.c` under `sofa/20231011/c/src` in that archive.

## ΔT and UT

MDC denotes MoonDataCalculator. The UT run explicitly sends `dtm=0`. NAOJ labels
1960…2051 as Predicted and all other requested years as S2020. The values include
46,095.3 s in −2000, 10,481.7 s in year 0, −1.9 s in 1900 and 3,973.1 s in 2950.
The TT run overrides every one of these values with zero.

For a fixed event the **UT shift** added to its TT residual is
`ΔT_NAOJ(year) − ΔT_MDC(event)`. This uses the displayed NAOJ year value and the
library’s model at the unrounded instant. The shift table uses the TT sample, and
its last column counts shifts of at most half a minute. It isolates the convention
difference to the precision of NAOJ’s heading. The separate UT table uses the
printed UT minute itself. Re-rounding after conversion can change the difference
between two printed minutes by up to 60 seconds.

A practical example is **2100**. Of 50 lunar phases, **48** are inside the TT
rounding window and **zero** are inside the UT window. The mean residual changes from
−3.47 s to −98.11 s. Separate rounding of the two tables explains why the change
in a sample mean need not equal the model shift exactly.

Of 22,014 TT and 22,012 UT entries, **22,011** represent the same event in the
same requested year. For every shared event the printed TT minus printed UT less
the stated ΔT lies between −59.3 s and +59.6 s. The four others cross New Year.
First quarters on −1750-01-01 and −1400-01-01 and Saturn’s conjunction on
−600-01-01 in TT fall on the preceding UT date. The first quarter printed
−1800-12-31 23:50 UT belongs to the next TT year. Each table includes all the
events printed on its own time scale.

| Years | N | Mean (s) | RMS (s) | Worst (s) | NAOJ TT at worst | Within ±30 s |
|:---|---:|---:|---:|---:|:---|---:|
| 1900…2100 | 14,945 | -17.79 | 34.08 | -102.80 | 2100-12-30 24:00 New | 77.36% |
| All 296 years | 22,014 | -53.34 | 131.53 | -582.32 | -2000-01-05 08:48 First | 56.49% |
| −2000…−1050 | 1,490 | -418.93 | 428.80 | -582.32 | -2000-01-05 08:48 First | 0.00% |
| −1000…−50 | 1,491 | -101.66 | 145.13 | -241.40 | -1000-01-03 13:07 Last | 12.61% |
| 0…950 | 1,489 | -83.46 | 113.12 | -184.72 | 250-01-06 04:38 Full | 16.45% |
| 1000…1850 | 1,338 | +95.89 | 122.87 | +196.11 | 1250-12-24 21:23 New | 33.03% |
| 1900…1949 | 3,717 | +0.07 | 0.34 | +1.24 | 1906-01-02 14:52 First | 100.00% |
| 1950…1999 | 3,718 | -0.61 | 0.98 | -2.40 | 1974-12-29 03:52 Full | 100.00% |
| 2000…2049 | 3,719 | -7.11 | 9.79 | -20.97 | 2049-12-31 08:54 First | 100.00% |
| 2050…2100 | 3,791 | -62.63 | 66.95 | -102.80 | 2100-12-30 24:00 New | 10.74% |
| 2150…2950 | 1,261 | -108.36 | 122.37 | -202.72 | 2250-12-31 15:03 First | 0.00% |

<details>
<summary>Annual ΔT settings and library values for all 296 years</summary>

| Year | NAOJ setting | NAOJ ΔT (s) | MDC ΔT range (s) | Mean UT shift (s) |
|---:|:---|---:|---:|---:|
| -2000 | S2020 | 46095.3 | 46653.44…46677.62 | -570.30 |
| -1950 | S2020 | 44897.9 | 45439.50…45463.21 | -553.05 |
| -1900 | S2020 | 43716.3 | 44241.37…44264.96 | -537.14 |
| -1850 | S2020 | 42550.5 | 43059.12…43082.37 | -520.29 |
| -1800 | S2020 | 41400.4 | 41892.90…41915.77 | -504.03 |
| -1750 | S2020 | 40266.1 | 40742.98…40765.60 | -488.17 |
| -1700 | S2020 | 39147.5 | 39608.72…39631.05 | -472.15 |
| -1650 | S2020 | 38044.6 | 38490.96…38512.50 | -457.45 |
| -1600 | S2020 | 36957.6 | 37388.67…37409.93 | -441.68 |
| -1550 | S2020 | 35886.2 | 36302.29…36323.73 | -427.12 |
| -1500 | S2020 | 34830.7 | 35232.10…35253.16 | -411.81 |
| -1450 | S2020 | 33790.8 | 34178.33…34198.61 | -397.41 |
| -1400 | S2020 | 32766.8 | 33140.08…33160.48 | -383.45 |
| -1350 | S2020 | 31758.5 | 32117.81…32137.88 | -369.52 |
| -1300 | S2020 | 30765.9 | 31111.67…31131.30 | -355.59 |
| -1250 | S2020 | 29789.1 | 30121.49…30140.75 | -342.04 |
| -1200 | S2020 | 28828.0 | 29147.50…29166.63 | -328.78 |
| -1150 | S2020 | 27897.9 | 28189.27…28208.21 | -300.96 |
| -1100 | S2020 | 26981.1 | 27247.36…27265.60 | -275.21 |
| -1050 | S2020 | 26077.6 | 26321.11…26339.32 | -252.62 |
| -1000 | S2020 | 25187.4 | 25410.91…25428.80 | -232.50 |
| -950 | S2020 | 24310.4 | 24517.06…24534.27 | -215.33 |
| -900 | S2020 | 23446.7 | 23638.75…23656.03 | -200.69 |
| -850 | S2020 | 22596.3 | 22776.56…22793.49 | -188.65 |
| -800 | S2020 | 21759.2 | 21930.47…21946.97 | -179.22 |
| -750 | S2020 | 20935.3 | 21100.34…21116.57 | -173.18 |
| -700 | S2020 | 20124.5 | 20286.28…20302.23 | -169.75 |
| -650 | S2020 | 19325.0 | 19488.05…19503.68 | -170.82 |
| -600 | S2020 | 18537.4 | 18706.15…18721.41 | -176.27 |
| -550 | S2020 | 17763.1 | 17939.96…17954.83 | -184.23 |
| -500 | S2020 | 17003.2 | 17186.69…17204.45 | -192.24 |
| -450 | S2020 | 16259.2 | 16319.81…16336.00 | -68.83 |
| -400 | S2020 | 15532.4 | 15516.46…15531.51 | +8.64 |
| -350 | S2020 | 14823.9 | 14767.41…14781.79 | +49.22 |
| -300 | S2020 | 14135.0 | 14065.33…14078.83 | +63.04 |
| -250 | S2020 | 13467.2 | 13404.80…13417.27 | +56.28 |
| -200 | S2020 | 12821.6 | 12780.72…12792.75 | +34.91 |
| -150 | S2020 | 12199.5 | 12189.40…12200.83 | +4.44 |
| -100 | S2020 | 11602.2 | 11627.14…11637.95 | -30.43 |
| -50 | S2020 | 11030.4 | 11090.09…11100.30 | -64.84 |
| 0 | S2020 | 10481.7 | 10573.92…10584.01 | -97.21 |
| 50 | S2020 | 9953.0 | 10074.87…10084.48 | -126.66 |
| 100 | S2020 | 9441.4 | 9587.79…9597.13 | -151.02 |
| 150 | S2020 | 8943.8 | 9108.22…9117.67 | -169.37 |
| 200 | S2020 | 8457.2 | 8631.60…8641.03 | -179.19 |
| 250 | S2020 | 7978.6 | 8154.01…8163.32 | -180.02 |
| 300 | S2020 | 7505.0 | 7671.82…7681.30 | -171.57 |
| 350 | S2020 | 7033.4 | 7183.68…7193.42 | -155.00 |
| 400 | S2020 | 6560.6 | 6689.66…6699.49 | -134.06 |
| 450 | S2020 | 6085.0 | 6193.12…6202.84 | -113.00 |
| 500 | S2020 | 5608.9 | 5700.53…5710.44 | -96.58 |
| 550 | S2020 | 5136.4 | 5210.47…5219.93 | -78.81 |
| 600 | S2020 | 4671.0 | 4730.21…4739.46 | -63.84 |
| 650 | S2020 | 4216.7 | 4260.67…4269.84 | -48.58 |
| 700 | S2020 | 3777.0 | 3804.48…3813.36 | -31.90 |
| 750 | S2020 | 3355.9 | 3365.59…3373.90 | -13.87 |
| 800 | S2020 | 2957.1 | 2947.90…2955.78 | +5.26 |
| 850 | S2020 | 2584.3 | 2555.95…2563.42 | +24.59 |
| 900 | S2020 | 2241.4 | 2193.54…2200.40 | +44.46 |
| 950 | S2020 | 1932.0 | 1863.90…1869.97 | +65.07 |
| 1000 | S2020 | 1660.0 | 1568.83…1574.34 | +88.39 |
| 1050 | S2020 | 1427.6 | 1309.27…1314.08 | +116.01 |
| 1100 | S2020 | 1230.6 | 1084.87…1088.95 | +143.61 |
| 1150 | S2020 | 1063.5 | 893.87…897.30 | +167.94 |
| 1200 | S2020 | 920.6 | 733.59…736.49 | +185.55 |
| 1250 | S2020 | 796.5 | 600.39…602.74 | +194.95 |
| 1300 | S2020 | 685.7 | 489.95…491.91 | +194.79 |
| 1350 | S2020 | 583.1 | 397.96…399.63 | +184.29 |
| 1400 | S2020 | 485.5 | 320.34…321.76 | +164.45 |
| 1450 | S2020 | 390.3 | 253.97…255.18 | +135.74 |
| 1500 | S2020 | 294.5 | 197.31…198.34 | +96.68 |
| 1550 | S2020 | 198.0 | 151.21…152.00 | +46.40 |
| 1600 | S2020 | 110.5 | 119.06…120.26 | -9.05 |
| 1650 | S2020 | 44.9 | 48.80…50.24 | -4.62 |
| 1700 | S2020 | 14.8 | 8.83…8.99 | +5.89 |
| 1750 | S2020 | 17.3 | 13.37…13.51 | +3.86 |
| 1800 | S2020 | 18.6 | 13.41…13.77 | +5.03 |
| 1850 | S2020 | 9.5 | 7.10…7.21 | +2.34 |
| 1900 | S2020 | -1.9 | -2.79…-1.41 | +0.20 |
| 1901 | S2020 | -0.7 | -1.39…-0.07 | +0.03 |
| 1902 | S2020 | 0.6 | -0.05…1.24 | -0.01 |
| 1903 | S2020 | 2.1 | 1.27…2.51 | +0.20 |
| 1904 | S2020 | 3.5 | 2.53…3.78 | +0.33 |
| 1905 | S2020 | 4.9 | 3.80…5.05 | +0.47 |
| 1906 | S2020 | 6.3 | 5.06…6.33 | +0.59 |
| 1907 | S2020 | 7.5 | 6.34…7.63 | +0.51 |
| 1908 | S2020 | 8.7 | 7.65…8.97 | +0.40 |
| 1909 | S2020 | 9.9 | 9.00…10.31 | +0.26 |
| 1910 | S2020 | 11.2 | 10.34…11.70 | +0.21 |
| 1911 | S2020 | 12.5 | 11.73…13.07 | +0.11 |
| 1912 | S2020 | 13.8 | 13.09…14.44 | +0.03 |
| 1913 | S2020 | 15.1 | 14.47…15.76 | -0.01 |
| 1914 | S2020 | 16.3 | 15.78…17.01 | -0.09 |
| 1915 | S2020 | 17.5 | 17.04…18.20 | -0.13 |
| 1916 | S2020 | 18.5 | 18.22…19.25 | -0.23 |
| 1917 | S2020 | 19.5 | 19.27…20.12 | -0.20 |
| 1918 | S2020 | 20.3 | 20.13…20.77 | -0.17 |
| 1919 | S2020 | 21.0 | 20.79…21.18 | -0.00 |
| 1920 | S2020 | 21.6 | 21.18…21.93 | +0.04 |
| 1921 | S2020 | 22.2 | 21.94…22.58 | -0.07 |
| 1922 | S2020 | 22.7 | 22.59…23.08 | -0.14 |
| 1923 | S2020 | 23.1 | 23.09…23.48 | -0.19 |
| 1924 | S2020 | 23.5 | 23.49…23.77 | -0.14 |
| 1925 | S2020 | 23.8 | 23.77…23.97 | -0.08 |
| 1926 | S2020 | 24.0 | 23.98…24.10 | -0.05 |
| 1927 | S2020 | 24.2 | 24.10…24.16 | +0.06 |
| 1928 | S2020 | 24.3 | 24.16…24.17 | +0.13 |
| 1929 | S2020 | 24.4 | 24.13…24.17 | +0.25 |
| 1930 | S2020 | 24.4 | 24.08…24.13 | +0.29 |
| 1931 | S2020 | 24.4 | 24.00…24.08 | +0.36 |
| 1932 | S2020 | 24.4 | 23.93…24.00 | +0.44 |
| 1933 | S2020 | 24.3 | 23.86…23.93 | +0.41 |
| 1934 | S2020 | 24.2 | 23.82…23.86 | +0.36 |
| 1935 | S2020 | 24.2 | 23.81…23.82 | +0.39 |
| 1936 | S2020 | 24.1 | 23.81…23.85 | +0.27 |
| 1937 | S2020 | 24.0 | 23.85…23.96 | +0.10 |
| 1938 | S2020 | 24.1 | 23.96…24.13 | +0.06 |
| 1939 | S2020 | 24.2 | 24.13…24.39 | -0.06 |
| 1940 | S2020 | 24.4 | 24.40…24.75 | -0.17 |
| 1941 | S2020 | 24.8 | 24.76…25.31 | -0.24 |
| 1942 | S2020 | 25.3 | 25.32…25.85 | -0.29 |
| 1943 | S2020 | 25.9 | 25.86…26.36 | -0.22 |
| 1944 | S2020 | 26.5 | 26.37…26.86 | -0.12 |
| 1945 | S2020 | 27.1 | 26.87…27.33 | -0.00 |
| 1946 | S2020 | 27.5 | 27.33…27.78 | -0.05 |
| 1947 | S2020 | 27.9 | 27.78…28.21 | -0.10 |
| 1948 | S2020 | 28.2 | 28.22…28.64 | -0.23 |
| 1949 | S2020 | 28.6 | 28.64…29.05 | -0.25 |
| 1950 | S2020 | 28.9 | 29.06…29.45 | -0.35 |
| 1951 | S2020 | 29.3 | 29.46…29.85 | -0.35 |
| 1952 | S2020 | 29.7 | 29.86…30.25 | -0.34 |
| 1953 | S2020 | 30.0 | 30.25…30.64 | -0.44 |
| 1954 | S2020 | 30.2 | 30.64…31.02 | -0.63 |
| 1955 | S2020 | 30.4 | 31.03…31.42 | -0.83 |
| 1956 | S2020 | 30.8 | 31.43…31.82 | -0.82 |
| 1957 | S2020 | 31.3 | 31.83…32.23 | -0.73 |
| 1958 | S2020 | 32.0 | 32.24…32.65 | -0.45 |
| 1959 | S2020 | 32.7 | 32.66…33.09 | -0.17 |
| 1960 | Predicted | 34.0 | 33.09…33.53 | +0.69 |
| 1961 | Predicted | 34.0 | 33.53…33.97 | +0.25 |
| 1962 | Predicted | 35.0 | 33.98…34.47 | +0.78 |
| 1963 | Predicted | 34.0 | 34.48…35.07 | -0.76 |
| 1964 | Predicted | 35.0 | 35.08…35.75 | -0.41 |
| 1965 | Predicted | 36.0 | 35.76…36.52 | -0.14 |
| 1966 | Predicted | 36.0 | 36.53…37.34 | -0.93 |
| 1967 | Predicted | 36.0 | 37.35…38.23 | -1.79 |
| 1968 | Predicted | 37.0 | 38.25…39.16 | -1.71 |
| 1969 | Predicted | 38.0 | 39.18…40.15 | -1.66 |
| 1970 | Predicted | 39.0 | 40.17…41.16 | -1.66 |
| 1971 | Predicted | 40.0 | 41.18…42.21 | -1.70 |
| 1972 | Predicted | 41.0 | 42.23…43.26 | -1.74 |
| 1973 | Predicted | 42.0 | 43.28…44.32 | -1.80 |
| 1974 | Predicted | 43.0 | 44.34…45.40 | -1.87 |
| 1975 | Predicted | 45.0 | 45.42…46.45 | -0.94 |
| 1976 | Predicted | 46.0 | 46.47…47.51 | -0.99 |
| 1977 | Predicted | 47.0 | 47.53…48.52 | -1.03 |
| 1978 | Predicted | 48.0 | 48.54…49.52 | -1.03 |
| 1979 | Predicted | 49.0 | 49.54…50.46 | -1.01 |
| 1980 | Predicted | 50.0 | 50.48…51.38 | -0.94 |
| 1981 | Predicted | 51.0 | 51.39…52.21 | -0.81 |
| 1982 | Predicted | 51.0 | 52.23…52.99 | -1.61 |
| 1983 | Predicted | 52.0 | 53.01…53.70 | -1.36 |
| 1984 | Predicted | 53.0 | 53.70…54.32 | -1.02 |
| 1985 | Predicted | 55.0 | 54.33…54.84 | +0.40 |
| 1986 | Predicted | 56.0 | 54.85…55.30 | +0.91 |
| 1987 | Predicted | 56.0 | 55.31…55.75 | +0.47 |
| 1988 | Predicted | 56.0 | 55.76…56.27 | -0.02 |
| 1989 | Predicted | 57.0 | 56.29…56.86 | +0.43 |
| 1990 | Predicted | 57.0 | 56.87…57.55 | -0.21 |
| 1991 | Predicted | 57.0 | 57.55…58.29 | -0.92 |
| 1992 | Predicted | 58.0 | 58.30…59.08 | -0.68 |
| 1993 | Predicted | 59.0 | 59.10…59.93 | -0.49 |
| 1994 | Predicted | 60.0 | 59.94…60.75 | -0.34 |
| 1995 | Predicted | 61.0 | 60.76…61.55 | -0.16 |
| 1996 | Predicted | 62.0 | 61.57…62.27 | +0.08 |
| 1997 | Predicted | 63.0 | 62.29…62.92 | +0.40 |
| 1998 | Predicted | 63.0 | 62.93…63.44 | -0.19 |
| 1999 | Predicted | 64.0 | 63.45…63.84 | +0.35 |
| 2000 | Predicted | 64.0 | 63.85…64.12 | +0.00 |
| 2001 | Predicted | 65.0 | 64.13…64.31 | +0.78 |
| 2002 | Predicted | 65.0 | 64.31…64.42 | +0.63 |
| 2003 | Predicted | 65.0 | 64.42…64.53 | +0.53 |
| 2004 | Predicted | 65.0 | 64.53…64.71 | +0.39 |
| 2005 | Predicted | 65.0 | 64.67…65.04 | +0.15 |
| 2006 | Predicted | 65.0 | 65.05…65.43 | -0.23 |
| 2007 | Predicted | 65.0 | 65.44…65.84 | -0.64 |
| 2008 | Predicted | 65.0 | 65.85…66.25 | -1.05 |
| 2009 | Predicted | 66.0 | 66.26…66.68 | -0.47 |
| 2010 | Predicted | 66.0 | 66.69…67.12 | -0.90 |
| 2011 | Predicted | 67.0 | 67.13…67.56 | -0.35 |
| 2012 | Predicted | 67.0 | 67.57…68.03 | -0.80 |
| 2013 | Predicted | 67.0 | 68.04…68.51 | -1.27 |
| 2014 | Predicted | 67.0 | 68.51…68.99 | -1.74 |
| 2015 | Predicted | 68.0 | 68.99…69.48 | -1.24 |
| 2016 | Predicted | 68.0 | 69.49…69.99 | -1.74 |
| 2017 | Predicted | 68.0 | 70.00…70.50 | -2.25 |
| 2018 | Predicted | 69.0 | 70.51…71.03 | -1.77 |
| 2019 | Predicted | 70.0 | 71.04…71.57 | -1.31 |
| 2020 | Predicted | 70.0 | 71.58…72.13 | -1.85 |
| 2021 | Predicted | 70.0 | 72.14…72.68 | -2.41 |
| 2022 | Predicted | 70.0 | 72.69…73.26 | -2.98 |
| 2023 | Predicted | 69.0 | 73.27…73.84 | -4.56 |
| 2024 | Predicted | 69.0 | 73.85…74.44 | -5.15 |
| 2025 | Predicted | 69.0 | 74.45…75.04 | -5.75 |
| 2026 | Predicted | 69.0 | 75.06…75.67 | -6.36 |
| 2027 | Predicted | 69.0 | 75.67…76.29 | -6.99 |
| 2028 | Predicted | 69.0 | 76.30…76.94 | -7.62 |
| 2029 | Predicted | 69.0 | 76.95…77.59 | -8.26 |
| 2030 | Predicted | 69.0 | 77.60…78.25 | -8.93 |
| 2031 | Predicted | 69.0 | 78.25…78.92 | -9.59 |
| 2032 | Predicted | 69.0 | 78.93…79.60 | -10.26 |
| 2033 | Predicted | 69.0 | 79.61…80.30 | -10.95 |
| 2034 | Predicted | 70.0 | 80.31…81.01 | -10.66 |
| 2035 | Predicted | 70.0 | 81.02…81.73 | -11.37 |
| 2036 | Predicted | 70.0 | 81.74…82.45 | -12.09 |
| 2037 | Predicted | 70.0 | 82.47…83.20 | -12.83 |
| 2038 | Predicted | 70.0 | 83.21…83.94 | -13.57 |
| 2039 | Predicted | 70.0 | 83.96…84.72 | -14.33 |
| 2040 | Predicted | 70.0 | 84.72…85.48 | -15.09 |
| 2041 | Predicted | 70.0 | 85.50…86.28 | -15.88 |
| 2042 | Predicted | 71.0 | 86.28…87.07 | -15.66 |
| 2043 | Predicted | 71.0 | 87.08…87.88 | -16.48 |
| 2044 | Predicted | 71.0 | 87.89…88.70 | -17.29 |
| 2045 | Predicted | 71.0 | 88.71…89.53 | -18.11 |
| 2046 | Predicted | 72.0 | 89.54…90.38 | -17.96 |
| 2047 | Predicted | 72.0 | 90.38…91.22 | -18.81 |
| 2048 | Predicted | 72.0 | 91.23…92.09 | -19.66 |
| 2049 | Predicted | 72.0 | 92.10…92.97 | -20.54 |
| 2050 | Predicted | 73.0 | 92.99…94.94 | -20.97 |
| 2051 | Predicted | 73.0 | 94.98…96.98 | -23.00 |
| 2052 | S2020 | 73.2 | 97.01…99.04 | -24.83 |
| 2053 | S2020 | 73.5 | 99.08…101.11 | -26.59 |
| 2054 | S2020 | 73.9 | 101.11…103.16 | -28.28 |
| 2055 | S2020 | 74.2 | 103.20…105.21 | -30.01 |
| 2056 | S2020 | 74.6 | 105.26…107.31 | -31.67 |
| 2057 | S2020 | 74.9 | 107.35…109.38 | -33.44 |
| 2058 | S2020 | 75.3 | 109.41…111.48 | -35.15 |
| 2059 | S2020 | 75.7 | 111.52…113.58 | -36.83 |
| 2060 | S2020 | 76.1 | 113.60…115.68 | -38.56 |
| 2061 | S2020 | 76.5 | 115.72…117.77 | -40.26 |
| 2062 | S2020 | 77.0 | 117.81…119.91 | -41.87 |
| 2063 | S2020 | 77.4 | 119.92…122.03 | -43.58 |
| 2064 | S2020 | 77.9 | 122.05…124.16 | -45.20 |
| 2065 | S2020 | 78.3 | 124.20…126.27 | -46.94 |
| 2066 | S2020 | 78.8 | 126.31…128.43 | -48.60 |
| 2067 | S2020 | 79.3 | 128.48…130.56 | -50.25 |
| 2068 | S2020 | 79.8 | 130.61…132.74 | -51.87 |
| 2069 | S2020 | 80.3 | 132.78…134.89 | -53.57 |
| 2070 | S2020 | 80.8 | 134.92…137.02 | -55.19 |
| 2071 | S2020 | 81.4 | 137.06…139.22 | -56.73 |
| 2072 | S2020 | 81.9 | 139.25…141.40 | -58.40 |
| 2073 | S2020 | 82.5 | 141.42…143.58 | -60.01 |
| 2074 | S2020 | 83.1 | 143.62…145.75 | -61.57 |
| 2075 | S2020 | 83.6 | 145.79…147.98 | -63.26 |
| 2076 | S2020 | 84.2 | 147.99…150.16 | -64.84 |
| 2077 | S2020 | 84.8 | 150.20…152.39 | -66.47 |
| 2078 | S2020 | 85.5 | 152.42…154.58 | -67.97 |
| 2079 | S2020 | 86.1 | 154.63…156.84 | -69.61 |
| 2080 | S2020 | 86.7 | 156.88…159.04 | -71.23 |
| 2081 | S2020 | 87.4 | 159.08…161.30 | -72.79 |
| 2082 | S2020 | 88.1 | 161.35…163.52 | -74.34 |
| 2083 | S2020 | 88.8 | 163.56…165.75 | -75.86 |
| 2084 | S2020 | 89.5 | 165.80…168.05 | -77.44 |
| 2085 | S2020 | 90.2 | 168.07…170.31 | -79.00 |
| 2086 | S2020 | 90.9 | 170.34…172.56 | -80.58 |
| 2087 | S2020 | 91.6 | 172.61…174.81 | -82.11 |
| 2088 | S2020 | 92.3 | 174.86…177.12 | -83.68 |
| 2089 | S2020 | 93.1 | 177.16…179.43 | -85.18 |
| 2090 | S2020 | 93.9 | 179.48…181.70 | -86.72 |
| 2091 | S2020 | 94.6 | 181.75…183.99 | -88.27 |
| 2092 | S2020 | 95.4 | 184.03…186.31 | -89.77 |
| 2093 | S2020 | 96.2 | 186.35…188.60 | -91.28 |
| 2094 | S2020 | 97.1 | 188.65…190.95 | -92.72 |
| 2095 | S2020 | 97.9 | 190.99…193.26 | -94.23 |
| 2096 | S2020 | 98.7 | 193.30…195.60 | -95.78 |
| 2097 | S2020 | 99.6 | 195.65…197.95 | -97.22 |
| 2098 | S2020 | 100.4 | 197.97…200.29 | -98.74 |
| 2099 | S2020 | 101.3 | 200.32…202.62 | -100.16 |
| 2100 | S2020 | 102.2 | 202.67…205.00 | -101.60 |
| 2150 | S2020 | 161.9 | 328.42…330.50 | -167.60 |
| 2200 | S2020 | 251.7 | 441.99…444.40 | -191.49 |
| 2250 | S2020 | 371.6 | 571.59…574.32 | -201.35 |
| 2300 | S2020 | 521.7 | 717.21…720.22 | -197.02 |
| 2350 | S2020 | 701.8 | 878.76…882.12 | -178.65 |
| 2400 | S2020 | 912.1 | 1056.38…1060.06 | -146.12 |
| 2450 | S2020 | 1152.5 | 1249.95…1253.90 | -99.45 |
| 2500 | S2020 | 1423.0 | 1459.53…1463.83 | -38.65 |
| 2550 | S2020 | 1643.4 | 1685.12…1689.69 | -44.00 |
| 2600 | S2020 | 1879.5 | 1926.78…1931.66 | -49.75 |
| 2650 | S2020 | 2131.3 | 2184.29…2189.56 | -55.63 |
| 2700 | S2020 | 2398.9 | 2457.92…2463.39 | -61.79 |
| 2750 | S2020 | 2682.2 | 2747.56…2753.34 | -68.24 |
| 2800 | S2020 | 2981.3 | 3053.07…3059.29 | -74.87 |
| 2850 | S2020 | 3296.1 | 3374.70…3381.22 | -81.93 |
| 2900 | S2020 | 3626.7 | 3712.34…3719.05 | -88.99 |
| 2950 | S2020 | 3973.1 | 4065.85…4073.01 | -96.36 |

</details>

<details>
<summary>Direct comparison with the separately printed UT minutes</summary>

| Years and group | N | Mean (s) | RMS (s) | Worst (s) | NAOJ UT at worst | Within ±30 s |
|:---|---:|---:|---:|---:|:---|---:|
| 1900…2100 · Planets | 5,000 | -14.80 | 43.85 | +624.51 | 2016-06-06 21:39 Venus Sup | 62.86% |
| 1900…2100 · Moon | 9,945 | -17.69 | 38.37 | -129.98 | 2096-12-29 08:25 Full | 73.21% |
| All 296 years · Planets | 7,364 | -51.91 | 135.75 | -916.80 | -2000-11-08 15:19 Mars Conj | 46.84% |
| All 296 years · Moon | 14,648 | -53.31 | 133.18 | -593.94 | -2000-04-01 15:15 First | 54.01% |
| −2000…−1050 · Planets | 498 | -407.63 | 430.96 | -916.80 | -2000-11-08 15:19 Mars Conj | 0.40% |
| −2000…−1050 · Moon | 991 | -421.17 | 430.85 | -593.94 | -2000-04-01 15:15 First | 0.00% |
| −1000…−50 · Planets | 500 | -120.44 | 161.52 | -438.92 | -400-05-01 20:55 Mars Conj | 12.40% |
| −1000…−50 · Moon | 990 | -99.70 | 145.98 | -266.40 | -1000-01-25 12:22 Full | 13.84% |
| 0…950 · Planets | 499 | -76.57 | 117.47 | -283.40 | 300-12-31 02:59 Venus Sup | 19.44% |
| 0…950 · Moon | 990 | -85.11 | 116.18 | -214.90 | 250-04-19 11:59 New | 16.16% |
| 1000…1850 · Planets | 447 | +91.27 | 122.70 | +269.40 | 1450-06-16 02:10 Venus Sup | 25.73% |
| 1000…1850 · Moon | 891 | +96.34 | 125.03 | +229.23 | 1300-07-24 11:44 First | 31.09% |
| 1900…1949 · Planets | 1,243 | +2.18 | 31.24 | +466.91 | 1920-08-03 23:24 Neptune Conj | 77.96% |
| 1900…1949 · Moon | 2,474 | +0.76 | 17.83 | +39.61 | 1906-05-08 14:09 Full | 96.20% |
| 1950…1999 · Planets | 1,244 | +1.21 | 27.34 | +296.16 | 1998-05-12 19:42 Mars Conj | 78.05% |
| 1950…1999 · Moon | 2,474 | -1.02 | 17.73 | -36.87 | 1971-02-25 09:49 New | 96.12% |
| 2000…2049 · Planets | 1,245 | -2.87 | 33.19 | +624.51 | 2016-06-06 21:39 Venus Sup | 76.22% |
| 2000…2049 · Moon | 2,474 | -6.84 | 20.08 | -51.31 | 2048-10-29 22:15 Last | 86.90% |
| 2050…2100 · Planets | 1,268 | -58.86 | 69.35 | +285.99 | 2070-11-10 18:22 Mars Conj | 20.03% |
| 2050…2100 · Moon | 2,523 | -62.77 | 69.19 | -129.98 | 2096-12-29 08:25 Full | 14.78% |
| 2150…2950 · Planets | 420 | -113.39 | 128.47 | -244.89 | 2300-03-06 18:12 Mercury Sup | 7.14% |
| 2150…2950 · Moon | 841 | -107.62 | 123.50 | -230.84 | 2250-10-19 13:16 Last | 6.66% |

</details>

## Pluto

The [standard edition](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2026)
lists Pluto for **2009…2027**. The entire offered interval falls in one era.
It limits dwarf planets to conjunctions and oppositions, so it supplies no Pluto
quadratures or stations. All 37 published events matched the same longitude search
using library body 9. There is no conjunction in calendar year 2013.

This [form](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2026&lst=0&coord=1&body=15&phenom=0&phenom=2)
offers no ΔT override. We requested UT, checked the printed ΔT against the annual
values above in all 19 years and added it to the printed minute to obtain the TT
centre. The ±30 s window moves with it. Dates below retain the original printed
UT for lookup. The shift is again NAOJ ΔT minus the library value.

| Pluto, 2009…2027 | N | Mean (s) | RMS (s) | Worst (s) | NAOJ UT at worst | Within ±30 s |
|:---|---:|---:|---:|---:|:---|---:|
| TT · Conj | 18 | +4.89 | 20.95 | +41.33 | 2020-01-13 13:20 | 77.78% |
| TT · Opp | 19 | +3.23 | 21.95 | -49.09 | 2012-06-29 15:02 | 84.21% |
| UT · Conj | 18 | +2.34 | 20.56 | +39.73 | 2020-01-13 13:20 | 83.33% |
| UT · Opp | 19 | +0.59 | 22.20 | -49.89 | 2012-06-29 15:02 | 89.47% |
| UT shift · Conj | 18 | -2.55 | 3.21 | -6.71 | 2027-01-25 08:01 | 100.00% |
| UT shift · Opp | 19 | -2.64 | 3.33 | -7.03 | 2027-07-29 06:48 | 100.00% |

## Stations

| Years | Mercury | Venus | Mars | Jupiter | Saturn | Uranus | Neptune | Total |
|:---|---:|---:|---:|---:|---:|---:|---:|---:|
| 1900…2100 | 1266 | 252 | 188 | 368 | 388 | 398 | 400 | 3260 |
| All 296 years | 1863 | 368 | 277 | 542 | 570 | 584 | 590 | 4794 |
| −2000…−1050 | 128 | 24 | 19 | 37 | 38 | 40 | 40 | 326 |
| −1000…−50 | 128 | 26 | 18 | 37 | 38 | 38 | 40 | 325 |
| 0…950 | 122 | 24 | 18 | 36 | 39 | 40 | 40 | 319 |
| 1000…1850 | 110 | 22 | 17 | 33 | 35 | 34 | 36 | 287 |
| 1900…1949 | 314 | 62 | 46 | 92 | 97 | 99 | 99 | 809 |
| 1950…1999 | 316 | 64 | 48 | 92 | 96 | 99 | 100 | 815 |
| 2000…2049 | 315 | 62 | 46 | 91 | 97 | 99 | 99 | 809 |
| 2050…2100 | 321 | 64 | 48 | 93 | 98 | 101 | 102 | 827 |
| 2150…2950 | 109 | 20 | 17 | 31 | 32 | 34 | 34 | 277 |

<details>
<summary>Station dates and times by planet, TT as printed</summary>

Each entry is MM-DD hh:mm in the year at left. A dash means no station that year.

| Year | Mercury | Venus | Mars | Jupiter | Saturn | Uranus | Neptune |
|---:|:---|:---|:---|:---|:---|:---|:---|
| -2000 | 02-25 04:36, 03-19 02:59, 06-29 04:52, 07-22 19:44, 10-20 03:31, 11-08 08:27 | — | — | 05-20 02:45, 09-16 04:42 | 03-01 13:15, 10-31 00:10 | 01-26 05:45, 09-02 10:43 | 05-29 06:45, 12-23 12:06 |
| -1950 | 01-08 23:19, 04-17 19:56, 05-10 06:04, 08-14 12:43, 09-04 16:41, 12-02 08:41, 12-23 03:08 | 10-15 03:24, 11-22 12:14 | 12-11 11:49 | 08-22 03:18, 12-18 11:41 | 06-28 09:08, 11-10 04:48 | 04-13 07:36, 09-14 14:16 | 04-10 18:52, 09-17 15:05 |
| -1900 | 01-31 19:20, 02-23 22:12, 06-05 08:33, 06-29 11:19, 09-27 21:07, 10-17 03:19 | 05-04 02:43, 06-14 15:05 | 01-13 20:30, 04-01 06:37 | 02-09 04:51, 11-11 06:43 | 03-04 23:24, 07-25 08:33 | 04-10 20:12, 11-17 08:45 | 01-05 21:19, 08-04 00:30 |
| -1850 | 03-21 16:33, 04-12 22:12, 07-22 04:09, 08-13 18:13, 11-10 16:20, 11-30 10:18 | 01-08 04:03 | — | 05-01 10:12 | 04-09 05:55, 12-05 22:12 | 06-18 15:28, 11-17 22:49 | 04-27 02:15, 11-22 10:53 |
| -1800 | 01-08 23:38, 01-31 12:00, 05-11 19:32, 06-04 08:47, 09-05 03:37, 09-25 04:17, 12-22 17:41 | — | 07-06 04:57, 09-07 10:13 | 03-21 16:17, 07-22 03:02 | 08-08 02:16, 12-19 16:44 | 01-28 02:35, 06-28 23:14 | 03-09 01:49, 08-16 17:39 |
| -1750 | 02-23 10:29, 03-18 08:56, 06-28 14:01, 07-22 07:47, 10-19 18:43, 11-07 23:20 | 08-11 03:11, 09-22 01:24 | — | 06-24 21:49, 10-20 19:26 | 04-07 18:12, 08-26 17:41 | 01-18 17:13, 08-26 14:16 | 07-02 17:39, 12-06 14:30 |
| -1700 | 01-08 10:59, 04-15 20:54, 05-08 05:41, 08-13 00:35, 09-03 08:04, 12-01 00:15, 12-21 15:47 | 03-05 13:35, 04-16 07:02 | 10-29 23:07 | 09-21 11:44 | 05-15 19:41 | 04-06 09:16, 09-07 18:52 | 03-25 05:02, 10-21 13:43 |
| -1650 | 01-30 06:09, 02-22 06:55, 06-04 15:45, 06-28 19:32, 09-27 11:19, 10-16 18:54 | — | 02-16 21:38 | 03-10 18:58, 12-10 10:55 | 01-15 17:08, 09-18 10:30 | 04-03 02:55, 11-10 00:04 | 02-06 02:54, 07-16 15:53 |
| -1600 | 03-19 17:45, 04-11 00:32, 07-20 14:34, 08-12 08:17, 11-09 07:54, 11-29 00:12 | 11-25 22:33 | — | 01-28 01:01, 05-30 14:20 | 05-14 00:25, 09-29 08:35 | 06-11 16:22, 11-11 07:58 | 05-29 13:32, 11-03 14:58 |
| -1550 | 01-07 13:18, 01-29 22:28, 05-10 23:50, 06-03 11:42, 09-04 16:39, 09-24 20:05, 12-22 08:34 | 06-13 04:07, 07-26 08:51 | 03-31 05:39, 06-08 17:15 | 04-24 10:11, 08-23 03:38 | 01-29 09:49, 06-19 23:15 | 01-20 04:24, 06-21 14:19 | 02-21 17:30, 09-20 13:41 |
| -1500 | 02-22 17:03, 03-16 15:26, 06-26 22:55, 07-20 19:26, 10-18 09:46, 11-06 14:20 | 01-07 07:35, 02-19 01:55 | — | 07-28 14:53, 11-23 10:16 | 02-24 22:51, 10-26 04:21 | 01-12 09:31, 08-18 18:36 | 01-06 09:38, 06-14 00:28 |
| -1450 | 01-06 22:57, 04-14 21:38, 05-07 05:26, 08-12 12:14, 09-02 23:20, 11-30 15:49, 12-21 04:37 | — | 09-17 00:29, 12-02 16:44 | 01-17 02:39, 10-21 20:26 | 06-22 10:59, 11-04 22:25 | 03-31 07:32, 09-01 16:23 | 04-26 11:59, 10-02 20:45 |
| -1400 | 01-29 17:22, 02-21 15:59, 06-02 22:37, 06-27 03:07, 09-26 01:26, 10-15 10:35 | 09-23 23:29, 11-01 21:22 | 01-05 18:54 | 04-09 13:50 | 02-29 23:18, 07-21 09:27 | 03-25 08:45, 11-01 07:30 | 01-21 05:16, 08-19 07:29 |
| -1350 | 03-18 19:25, 04-10 03:29, 07-20 00:47, 08-11 22:08, 11-08 23:25, 11-28 14:18 | 04-16 12:28, 05-27 15:59 | 12-22 10:47 | 02-27 00:20, 06-30 08:34 | 04-03 18:17, 12-01 09:50 | 06-05 17:55, 11-05 17:26 | 05-12 19:52, 12-07 20:44 |
| -1300 | 01-07 03:14, 01-29 09:16, 05-09 03:41, 06-01 14:05, 09-03 05:30, 09-23 11:52, 12-20 23:32 | — | 01-25 01:53, 04-12 11:06 | 05-29 17:50, 09-25 13:49 | 07-31 14:47, 12-12 10:49 | 01-13 02:20, 06-13 00:09 | 03-24 08:00, 08-31 15:57 |
| -1250 | 02-21 00:16, 03-15 22:27, 06-26 07:31, 07-20 06:37, 10-18 00:44, 11-06 05:29 | — | — | 08-31 10:00, 12-27 23:04 | 04-01 21:50, 08-21 12:15 | 01-05 08:33, 08-12 09:03 | 07-18 08:10, 12-22 00:02 |
| -1200 | 01-06 11:12, 04-12 22:08, 05-05 05:18, 08-10 23:44, 09-01 14:30, 11-29 07:26, 12-19 17:43 | 07-22 13:22, 09-03 15:27 | 07-20 02:14, 09-23 03:25 | 02-18 15:38, 11-20 10:12 | 05-09 00:05 | 03-24 03:53, 08-25 09:16 | 04-09 15:23, 11-05 19:08 |
| -1150 | 01-28 05:03, 02-20 01:25, 06-02 05:11, 06-26 10:08, 09-25 15:24, 10-15 02:22 | 02-15 20:28, 03-30 01:37 | — | 01-07 13:33, 05-10 19:21 | 01-05 16:29, 09-08 15:42 | 03-18 02:42, 10-24 23:58 | 02-21 02:48, 07-31 18:58 |
| -1100 | 03-16 21:39, 04-08 07:00, 07-18 10:49, 08-10 11:42, 11-07 14:54, 11-27 04:36 | — | 11-09 15:50 | 03-31 08:50, 07-31 11:10 | 05-05 12:25, 09-22 00:25 | 05-29 21:07, 10-30 04:29 | 06-14 10:59, 11-19 02:59 |
| -1050 | 01-05 17:23, 01-27 20:20, 05-08 07:06, 05-31 15:49, 09-02 18:14, 09-23 03:38, 12-20 14:39 | 11-07 12:20, 12-16 22:37 | 02-27 13:54 | 07-05 12:26, 10-31 05:11 | 01-22 23:52, 06-12 21:09 | 01-04 20:21, 06-05 07:05 | 03-09 00:28, 10-05 18:53 |
| -1000 | 02-20 08:04, 03-14 05:51, 06-24 15:57, 07-18 17:23, 10-16 15:36, 11-04 20:48 | 05-26 00:32, 07-07 19:06 | — | 10-01 14:32 | 02-14 07:28, 10-16 11:01 | 08-04 23:06 | 01-21 13:12, 06-29 15:12 |
| -950 | 01-04 23:39, 04-11 22:35, 05-04 05:24, 08-10 11:06, 09-01 05:30, 11-28 23:02, 12-19 07:01 | 01-31 02:45 | 04-14 16:49, 06-21 08:43 | 03-21 01:50, 12-20 09:51 | 06-12 19:33, 10-27 10:44 | 03-17 18:56, 08-18 20:43 | 05-12 09:00, 10-18 08:49 |
| -900 | 01-27 17:08, 02-19 11:10, 05-31 11:27, 06-24 16:32, 09-24 05:17, 10-13 18:12 | — | — | 02-06 18:56, 06-09 10:01 | 02-23 17:51, 07-14 19:59 | 03-09 14:30, 10-16 10:02 | 02-05 15:06, 09-03 17:00 |
| -850 | 03-16 00:23, 04-07 11:03, 07-17 20:43, 08-10 00:59, 11-07 06:21, 11-26 19:08 | 09-03 20:10, 10-14 03:30 | 09-27 20:07, 12-13 22:38 | 05-05 00:56, 09-02 06:08 | 03-25 12:13, 11-23 09:09 | 05-23 21:21, 10-24 10:32 | 05-28 18:04, 12-23 08:17 |
| -800 | 01-05 07:44, 01-27 07:35, 05-06 10:11, 05-29 17:09, 09-01 06:52, 09-21 19:22, 12-19 05:52 | 03-28 18:06, 05-08 19:29 | 01-16 12:28 | 08-08 01:00, 12-03 21:27 | 07-23 04:11, 12-04 17:55 | 05-27 07:15 | 04-09 00:06, 09-16 00:14 |
| -750 | 02-18 16:29, 03-13 13:39, 06-24 00:09, 07-18 03:39, 10-16 06:24, 11-04 12:13 | — | — | 01-27 03:35, 10-31 19:31 | 03-27 20:37, 08-16 15:16 | 07-29 16:16, 12-27 15:42 | 01-04 01:56, 08-03 01:12 |
| -700 | 01-04 12:17, 04-09 23:01, 05-02 05:48, 08-08 22:17, 08-30 20:18, 11-27 14:40, 12-17 20:32 | 12-17 14:44 | 02-05 05:52, 04-23 14:00 | 04-19 09:28 | 05-02 19:14, 12-28 09:13 | 03-09 23:27, 08-10 21:50 | 04-25 11:19, 11-21 09:26 |
| -650 | 01-26 05:34, 02-17 21:07, 05-30 17:25, 06-23 22:18, 09-23 19:03, 10-13 10:04 | 07-04 18:05, 08-17 11:00 | — | 03-08 12:32, 07-09 16:32 | 09-02 06:29 | 03-02 13:03, 10-09 05:29 | 03-08 13:09, 08-16 00:22 |
| -600 | 03-14 03:54, 04-05 15:40, 07-16 06:25, 08-08 13:55, 11-05 21:46, 11-25 09:49 | 01-29 05:09, 03-11 18:30 | 08-02 02:53, 10-08 00:24 | 06-08 19:32, 10-05 07:39 | 04-30 16:39, 09-17 16:12 | 05-16 18:12, 10-17 11:33 | 06-30 14:03, 12-04 19:59 |
| -550 | 01-03 22:20, 01-25 19:04, 05-05 12:56, 05-28 18:01, 08-31 19:20, 09-21 11:01, 12-18 21:12 | — | — | 09-09 19:21 | 01-19 00:09, 06-08 11:13 | 05-19 08:53, 12-24 20:11 | 03-24 12:54, 10-21 05:25 |
| -500 | 02-18 01:29, 03-11 21:47, 06-22 08:03, 07-16 13:20, 10-14 21:07, 11-03 03:44 | 10-18 04:55, 11-25 23:09 | 11-20 08:25 | 02-27 18:57, 11-29 10:32 | 02-08 13:56, 10-11 04:23 | 07-22 04:04, 12-20 14:44 | 02-05 20:15, 07-15 04:45 |
| -450 | 01-03 01:03, 04-08 23:40, 05-01 06:29, 08-08 09:19, 08-30 10:53, 11-27 06:20, 12-17 10:15 | 05-08 21:49, 06-20 01:18 | 03-10 09:46 | 01-16 10:30, 05-19 18:11 | 06-06 23:34, 10-22 08:06 | 03-03 06:01, 08-03 21:31 | 05-28 15:07, 11-03 03:12 |
| -400 | 01-25 18:23, 02-17 07:20, 05-28 23:00, 06-22 03:22, 09-22 08:42, 10-12 01:56 | 01-12 10:01 | — | 04-09 18:04, 08-09 12:33 | 02-19 13:13, 07-10 11:12 | 02-23 07:31, 09-30 16:30 | 02-21 04:32, 09-19 04:47 |
| -350 | 03-13 08:06, 04-04 20:48, 07-15 15:51, 08-08 02:26, 11-05 13:09, 11-25 00:37 | — | 04-29 21:11, 07-04 08:06 | 07-15 08:27, 11-10 03:10 | 03-18 08:02, 11-17 08:29 | 05-10 08:52, 10-11 05:57 | 01-05 10:59, 06-13 19:24 |
| -300 | 01-03 13:08, 01-25 06:43, 05-03 15:14, 05-26 18:27, 08-30 07:41, 09-20 02:34, 12-17 12:39 | 08-14 09:05, 09-25 06:14 | — | 01-05 12:02, 10-10 23:01 | 07-14 12:23, 11-26 19:23 | 05-10 00:47, 12-15 22:15 | 04-25 01:00, 10-01 19:32 |
| -250 | 02-16 11:08, 03-11 06:14, 06-21 15:40, 07-15 22:32, 10-14 11:46, 11-02 19:19 | 03-10 19:38, 04-21 02:13 | 10-08 22:49, 12-25 02:20 | 03-30 15:30, 12-29 13:26 | 03-22 00:40, 08-11 02:57 | 07-15 14:24, 12-14 12:24 | 01-19 23:48, 08-18 23:03 |
| -200 | 01-02 14:00, 04-07 00:27, 04-29 07:30, 08-06 20:08, 08-29 01:15, 11-25 22:00, 12-16 00:07 | — | 01-27 06:02 | 02-15 21:40, 06-18 14:40 | 04-24 13:23, 12-21 16:48 | 02-23 22:11, 07-26 04:44 | 05-11 18:16, 12-07 06:10 |
| -150 | 01-24 07:34, 02-15 17:43, 05-28 04:06, 06-21 07:46, 09-21 22:12, 10-11 17:46 | 11-29 18:26 | — | 05-15 12:05, 09-12 07:52 | 08-23 00:04 | 02-15 04:59, 09-23 10:39 | 03-24 09:44, 08-31 18:12 |
| -100 | 03-11 12:59, 04-03 02:14, 07-14 01:05, 08-06 14:38, 11-04 04:31, 11-23 15:33 | 06-16 12:31, 07-30 07:12 | 02-16 13:40, 05-04 15:41 | 08-18 09:35, 12-14 09:45 | 04-23 03:38, 09-10 22:05 | 05-02 15:51, 10-03 17:14 | 07-17 00:58, 12-20 23:52 |
| -50 | 01-02 04:08, 01-23 18:35, 05-02 17:11, 05-25 18:38, 08-29 19:51, 09-19 18:00, 12-17 04:10 | 01-10 14:00, 02-22 04:52 | — | 02-06 14:22, 11-10 21:19 | 01-11 19:18, 05-31 03:10 | 05-02 02:14, 12-08 05:37 | 04-09 16:11, 11-06 04:12 |
| 0 | 02-15 21:20, 03-09 14:56, 06-19 22:57, 07-14 07:14, 10-13 02:18, 11-01 10:57 | — | 08-14 20:12, 10-22 08:53 | 04-29 10:23 | 01-29 07:00, 09-30 22:04 | 07-08 00:03, 12-07 06:20 | 02-21 13:18, 07-30 21:26 |
| 50 | 01-01 03:05, 04-06 01:25, 04-28 08:48, 08-06 06:46, 08-28 15:25, 11-25 13:42, 12-15 14:09 | 09-28 05:20, 11-06 07:47 | — | 03-18 09:04, 07-19 09:42 | 05-30 04:16, 10-15 10:47 | 02-15 18:55, 07-18 16:57 | 06-14 09:02, 11-19 08:46 |
| 100 | 01-23 21:01, 02-15 04:17, 05-26 08:50, 06-19 11:40, 09-20 11:36, 10-10 09:35 | 04-20 15:09, 06-01 03:23 | 12-01 01:14 | 06-19 08:46, 10-15 17:09 | 02-13 19:04, 07-04 02:04 | 02-08 02:38, 09-15 02:53 | 03-08 01:32, 10-05 00:44 |
| 150 | 03-10 18:32, 04-02 08:08, 07-13 10:02, 08-06 02:29, 11-03 19:48, 11-23 06:34 | — | 03-21 04:51 | 09-19 22:39 | 03-09 23:16, 11-09 18:49 | 04-25 22:09, 09-27 04:04 | 01-21 02:35, 06-29 20:11 |
| 200 | 01-01 19:17, 01-23 06:37, 04-30 18:48, 05-23 18:45, 08-28 07:47, 09-18 09:18, 12-15 19:47 | — | — | 03-08 18:32, 12-09 05:54 | 07-07 14:54, 11-20 15:42 | 04-22 16:22, 11-29 05:55 | 05-11 14:05, 10-17 21:38 |
| 250 | 02-14 08:01, 03-08 23:53, 06-19 05:54, 07-13 15:26, 10-12 16:45, 11-01 02:39 | 07-26 19:15, 09-07 23:05 | 05-15 22:47, 07-18 04:54 | 01-25 14:46, 05-29 04:25 | 03-17 08:07, 08-06 08:17 | 07-01 08:15, 11-30 21:12 | 02-04 22:48, 09-03 22:22 |
| 300 | 04-04 02:49, 04-26 10:47, 08-04 17:09, 08-27 05:22, 11-24 05:24, 12-14 04:19 | 02-20 19:07, 04-02 11:47 | — | 04-19 06:27, 08-18 17:09 | 04-18 16:52, 12-16 15:51 | 02-08 04:37, 07-09 18:22 | 05-28 04:55, 12-23 04:16 |
| 350 | 01-22 10:46, 02-13 15:03, 05-25 13:11, 06-18 15:06, 09-20 00:46, 10-10 01:23 | — | 10-19 22:45 | 07-24 19:27, 11-19 14:21 | 08-17 07:00, 12-29 13:04 | 01-31 03:44, 09-07 19:53 | 04-09 12:16, 09-16 18:36 |
| 400 | 03-09 00:48, 03-31 14:28, 07-11 18:37, 08-04 13:55, 11-02 11:00, 11-21 21:42 | 11-10 08:33, 12-20 09:43 | 02-07 04:39 | 01-14 15:21, 10-20 03:04 | 04-18 20:10, 09-06 22:41 | 04-18 01:19, 09-19 06:41 | 01-04 19:57, 08-02 12:10 |
| 450 | 01-21 18:50, 04-29 20:14, 05-22 18:54, 08-27 19:32, 09-18 00:31, 12-15 11:28 | 05-30 14:24, 07-13 00:08 | — | 04-08 16:38 | 01-07 16:53, 05-26 08:11 | 04-14 16:59, 11-21 11:12 | 04-26 04:26, 11-22 09:20 |
| 500 | 02-13 19:12, 03-07 09:08, 06-17 12:26, 07-11 23:09, 10-11 07:01, 10-30 18:25 | 02-04 04:34 | 02-28 00:12, 05-15 16:13 | 02-24 18:50, 06-27 08:52 | 01-22 19:46, 09-24 12:19 | 06-23 14:03, 11-23 11:09 | 03-08 11:50, 08-15 20:47 |
| 550 | 04-03 04:42, 04-25 13:18, 08-04 03:13, 08-26 19:04, 11-23 21:04, 12-13 18:38 | — | — | 05-25 01:20, 09-21 12:43 | 05-23 23:36, 10-10 01:56 | 01-30 21:15, 07-01 23:29 | 07-01 06:51, 12-05 20:25 |
| 600 | 01-22 00:46, 02-13 02:06, 05-23 17:02, 06-16 18:00, 09-18 13:48, 10-08 17:14 | 09-07 05:35, 10-17 13:36 | 08-27 04:30, 11-05 01:38 | 08-27 21:20, 12-23 20:15 | 02-09 02:41, 06-28 23:44 | 01-24 07:36, 08-30 13:01 | 03-24 07:49, 10-21 06:07 |
| 650 | 03-08 07:47, 03-30 21:17, 07-11 02:53, 08-04 01:01, 11-02 02:07, 11-21 13:00 | 04-03 01:00, 05-14 02:46 | — | 02-15 22:12, 11-20 04:44 | 03-01 15:49, 11-02 05:46 | 04-11 05:26, 09-12 09:47 | 02-05 22:57, 07-15 20:13 |
| 700 | 01-21 07:18, 04-27 21:24, 05-20 19:07, 08-26 07:01, 09-16 15:37, 12-14 03:11 | — | 12-11 14:42 | 01-06 20:11, 05-08 18:37 | 06-28 22:37, 11-12 22:38 | 04-05 14:40, 11-12 11:51 | 05-28 11:40, 11-03 06:07 |
| 750 | 02-12 06:50, 03-06 18:43, 06-16 18:31, 07-11 06:18, 10-10 21:08, 10-30 10:14 | 12-21 09:58 | 01-10 01:07, 03-31 22:49 | 03-28 02:16, 07-28 19:29 | 03-11 05:52, 07-31 02:58 | 06-16 20:53, 11-17 03:12 | 02-21 00:28, 09-20 00:39 |
| 800 | 04-01 07:00, 04-23 16:20, 08-02 13:05, 08-25 08:34, 11-22 12:42, 12-12 09:09 | 07-08 01:13, 08-20 23:54 | — | 06-30 01:42, 10-26 04:23 | 04-08 15:42, 12-08 03:58 | 01-23 04:56, 06-22 20:48 | 01-06 14:40, 06-13 13:10 |
| 850 | 01-20 15:01, 02-11 13:25, 05-22 20:26, 06-15 20:29, 09-18 02:39, 10-08 09:05 | 02-01 18:01, 03-15 21:40 | 06-01 12:18, 08-01 17:01 | 09-30 06:35 | 08-06 22:23, 12-19 23:31 | 01-16 11:12, 08-23 08:17 | 04-25 23:15, 10-02 20:10 |
| 900 | 03-06 15:24, 03-29 04:34, 07-09 10:51, 08-02 11:44, 10-31 17:07, 11-20 04:24 | — | — | 03-19 03:13, 12-19 04:37 | 04-12 01:54, 08-31 11:59 | 04-03 04:21, 09-04 06:20 | 01-20 23:29, 08-18 18:05 |
| 950 | 01-19 20:01, 04-26 22:20, 05-19 19:26, 08-25 18:20, 09-16 06:37, 12-13 18:57 | 10-22 06:08, 11-30 14:52 | 10-31 01:05 | 02-04 09:57, 06-08 03:19 | 05-17 13:37 | 03-28 15:23, 11-04 15:22 | 05-12 17:27, 12-08 12:46 |
| 1000 | 02-11 18:49, 03-05 04:33, 06-15 00:18, 07-09 12:59, 10-09 11:06, 10-29 02:10 | 05-12 17:36, 06-24 11:08 | 02-17 23:33 | 04-29 21:23, 08-28 22:11 | 01-13 22:38, 09-15 01:02 | 06-09 05:29, 11-09 17:20 | 03-24 09:36, 08-31 20:21 |
| 1050 | 03-31 09:48, 04-22 19:57, 08-01 22:43, 08-24 21:49, 11-22 04:15, 12-11 23:49 | 01-15 14:10 | — | 08-04 13:05, 11-30 06:39 | 05-17 09:19, 10-04 01:10 | 01-14 14:38, 06-14 22:25 | 07-17 21:44, 12-22 04:37 |
| 1100 | 01-20 05:28, 02-11 01:01, 05-20 23:25, 06-13 22:38, 09-16 15:19, 10-07 00:53 | — | 03-10 14:52, 05-26 13:03 | 01-24 23:05, 10-30 07:30 | 02-03 06:33, 06-22 08:07 | 01-09 20:47, 08-15 07:10 | 04-09 18:24, 11-06 12:53 |
| 1150 | 03-05 23:31, 03-28 12:14, 07-08 18:34, 08-01 22:02, 10-31 08:02, 11-19 19:58 | 08-18 20:37, 09-29 17:27 | — | 04-18 14:12 | 02-22 10:13, 10-26 03:20 | 03-27 08:41, 08-28 07:18 | 02-21 18:02, 07-31 21:32 |
| 1200 | 01-19 08:56, 04-24 23:19, 05-17 20:10, 08-24 05:27, 09-14 21:30, 12-12 10:42 | 03-15 02:29, 04-25 02:08 | 09-08 08:07, 11-18 01:32 | 03-05 04:41, 07-06 18:56 | 06-23 10:47, 11-07 23:21 | 03-19 22:24, 10-26 20:25 | 06-14 08:08, 11-19 16:09 |
| 1250 | 02-10 07:11, 03-04 14:44, 06-14 05:45, 07-08 19:07, 10-09 00:55, 10-28 18:08 | — | — | 06-03 22:24, 10-01 05:49 | 03-07 01:04, 07-26 15:11 | 06-02 17:09, 11-03 10:01 | 03-09 03:59, 10-06 04:08 |
| 1300 | 03-29 13:08, 04-21 00:09, 07-31 08:05, 08-23 10:42, 11-20 19:44, 12-10 14:38 | 12-02 10:21 | 12-21 24:00 | 09-06 09:51 | 04-02 19:54, 12-03 02:25 | 01-06 23:49, 06-05 16:35 | 01-22 10:08, 06-29 16:34 |
| 1350 | 01-18 20:05, 02-09 12:51, 05-20 02:11, 06-13 00:30, 09-16 03:50, 10-06 16:40 | 06-20 21:35, 08-04 02:33 | 01-20 09:44, 04-11 13:01 | 02-25 08:34, 11-29 06:45 | 08-01 01:06, 12-14 15:11 | 01-02 09:19, 08-08 04:45 | 05-12 14:52, 10-19 01:32 |
| 1400 | 03-04 08:18, 03-26 20:24, 07-07 01:59, 07-31 07:50, 10-29 22:48, 11-18 11:39 | 01-14 17:31, 02-26 04:29 | — | 01-15 15:04, 05-17 19:45 | 04-07 17:17, 08-27 06:04 | 03-19 11:08, 08-20 02:52 | 02-05 22:10, 09-03 19:08 |
| 1450 | 01-17 22:08, 04-24 00:25, 05-16 21:14, 08-23 16:22, 09-14 12:10, 12-12 02:25 | — | 06-17 21:17, 08-17 00:02 | 04-06 00:23, 08-06 11:44 | 05-12 01:36 | 03-12 07:42, 10-18 22:59 | 05-28 23:24, 12-24 09:22 |
| 1500 | 02-09 19:51, 03-03 01:12, 06-12 10:50, 07-07 00:39, 10-07 14:39, 10-27 10:11 | 10-01 14:05, 11-10 01:46 | — | 07-09 15:13, 11-04 16:34 | 01-07 05:13, 09-07 23:19 | 05-26 04:33, 10-27 00:53 | 04-09 11:33, 09-16 16:31 |
| 1550 | 03-28 17:10, 04-20 05:01, 07-30 17:14, 08-22 23:17, 11-20 11:09, 12-10 05:40 | 04-25 15:55, 06-06 14:03 | 11-10 23:56 | 01-01 03:05, 10-09 11:54 | 05-11 08:45, 09-28 16:25 | 05-28 13:45 | 01-04 19:16, 08-03 03:43 |
| 1600 | 01-28 10:53, 02-19 00:57, 05-28 04:37, 06-21 02:01, 09-24 16:12, 10-15 08:21 | 01-06 09:57 | 03-10 00:31 | 04-07 14:36 | 02-07 14:57, 06-25 19:47 | 01-06 02:50, 08-10 11:14 | 05-05 23:59, 12-02 12:46 |
| 1650 | 03-13 17:39, 04-05 04:58, 07-16 09:05, 08-09 17:05, 11-08 13:29, 11-28 03:25 | — | — | 02-23 10:32, 06-27 04:28 | 02-22 23:27, 10-26 18:26 | 03-22 15:31, 08-22 22:56 | 03-19 06:40, 08-26 15:31 |
| 1700 | 01-06 15:59, 01-27 11:30, 05-03 01:42, 05-25 22:37, 09-02 03:11, 09-24 02:41, 12-21 18:09 | 08-10 08:05, 09-22 13:08 | 04-02 18:53, 06-17 16:27 | 05-20 17:26, 09-18 09:46 | 06-26 04:07, 11-11 15:45 | 03-14 23:43, 10-21 10:54 | 07-11 20:42, 12-16 19:59 |
| 1750 | 02-19 08:54, 03-13 11:57, 06-22 15:37, 07-17 05:38, 10-18 04:17, 11-07 02:15 | 03-07 20:16, 04-18 02:16 | — | 08-25 17:22, 12-21 10:01 | 03-11 19:05, 07-30 20:43 | 05-30 19:59, 10-31 22:38 | 04-05 05:54, 11-02 05:33 |
| 1800 | 01-06 04:34, 04-07 21:55, 04-30 10:24, 08-10 02:12, 09-02 11:28, 12-01 02:32, 12-20 20:52 | — | 10-02 16:21, 12-13 02:15 | 02-15 06:00, 11-21 08:29 | 04-04 12:07, 12-05 20:29 | 01-01 17:13, 05-31 14:34 | 02-17 21:52, 07-27 13:22 |
| 1850 | 01-29 01:51, 02-19 13:14, 05-29 06:47, 06-22 03:13, 09-26 04:28, 10-16 23:57 | 11-26 01:50 | 01-23 23:02 | 01-08 10:09, 05-10 16:31 | 08-03 21:43, 12-18 10:17 | 08-05 22:02 | 06-10 02:38, 11-16 03:47 |
| 1900 | 03-15 03:33, 04-06 13:50, 07-17 15:59, 08-11 01:52, 11-10 04:07, 11-29 19:19 | 06-16 02:32, 07-30 02:07 | — | 03-27 22:29, 07-29 08:35 | 04-14 06:44, 09-02 15:43 | 03-17 19:04, 08-17 19:06 | 03-05 18:23, 10-02 17:55 |
| 1901 | 02-25 22:24, 03-20 02:31, 06-29 11:33, 07-24 02:35, 10-24 16:58, 11-13 13:12 | — | 01-14 09:34, 04-05 11:32 | 04-30 21:52, 08-30 21:26 | 04-26 05:24, 09-14 12:07 | 03-22 11:00, 08-22 14:23 | 03-08 07:19, 10-05 06:42 |
| 1902 | 02-09 07:54, 03-03 02:06, 06-11 00:43, 07-05 07:00, 10-07 22:09, 10-28 06:39 | 01-22 22:11, 03-06 08:37 | — | 06-06 14:10, 10-04 13:14 | 05-08 10:14, 09-26 08:23 | 03-27 03:26, 08-27 10:32 | 03-10 18:35, 10-07 17:01 |
| 1903 | 01-24 02:49, 02-14 08:48, 05-23 03:34, 06-15 16:12, 09-20 19:01, 10-11 22:41 | 08-25 13:24, 10-06 23:30 | 02-19 02:51, 05-11 01:47 | 07-14 20:27, 11-10 04:53 | 05-20 20:52, 10-08 07:25 | 03-31 17:36, 09-01 04:23 | 03-13 05:19, 10-10 05:42 |
| 1904 | 01-08 02:59, 01-28 20:04, 05-02 20:54, 05-25 17:19, 09-02 08:01, 09-24 11:44, 12-22 05:10 | — | — | 08-20 16:23, 12-16 10:29 | 06-01 14:00, 10-19 10:00 | 04-04 09:09, 09-04 23:10 | 03-14 16:18, 10-11 16:38 |
| 1905 | 01-11 10:18, 04-13 15:53, 05-06 04:46, 08-15 14:59, 09-07 19:29, 12-06 06:38, 12-26 02:31 | 04-05 18:13, 05-16 16:06 | 04-02 11:18, 06-18 00:39 | 09-25 21:04 | 06-14 11:43, 10-31 17:15 | 04-08 21:39, 09-09 15:17 | 03-17 01:18, 10-14 04:03 |
| 1906 | 03-26 02:33, 04-17 13:56, 07-28 17:34, 08-21 18:37, 11-20 04:52, 12-09 20:00 | 11-09 21:33, 12-19 20:38 | — | 01-21 21:39, 10-30 01:08 | 06-27 15:28, 11-13 07:10 | 04-13 12:37, 09-14 08:19 | 03-19 13:34, 10-16 15:34 |
| 1907 | 03-08 10:15, 03-30 18:35, 07-10 15:54, 08-04 05:02, 11-03 21:37, 11-23 14:02 | — | 06-06 02:24, 08-09 05:56 | 02-25 21:33, 12-01 09:16 | 07-11 01:50, 11-25 23:39 | 04-17 23:53, 09-18 22:23 | 03-21 23:56, 10-19 03:06 |
| 1908 | 02-19 11:52, 03-12 12:28, 06-21 08:38, 07-15 21:51, 10-17 07:14, 11-06 07:58 | 06-13 21:14, 07-27 18:21 | — | 03-30 14:35, 12-31 04:52 | 07-23 16:39, 12-07 20:20 | 04-21 14:00, 09-22 14:02 | 03-23 12:42, 10-20 15:49 |
| 1909 | 02-02 02:02, 02-23 15:16, 06-02 17:31, 06-26 17:33, 09-30 08:42, 10-21 00:52 | — | 08-23 14:42, 10-26 17:31 | 05-01 23:59 | 08-06 10:41, 12-20 22:40 | 04-26 00:41, 09-27 02:26 | 03-25 23:37, 10-23 03:45 |
| 1910 | 01-16 23:47, 02-07 00:01, 05-14 16:16, 06-06 20:36, 09-13 02:18, 10-04 15:43 | 01-20 13:37, 03-04 00:19 | — | 01-30 08:03, 06-02 11:58 | 08-20 08:40 | 04-30 13:43, 10-01 16:29 | 03-28 13:24, 10-25 16:19 |
| 1911 | 01-01 01:14, 01-21 12:49, 04-25 08:27, 05-18 00:18, 08-26 12:45, 09-18 02:44, 12-16 03:22 | 08-23 02:16, 10-04 16:40 | 10-17 23:25, 12-29 21:27 | 03-01 15:50, 07-03 10:14 | 01-03 04:58, 09-03 10:23 | 05-04 23:44, 10-06 03:48 | 03-31 01:41, 10-28 02:55 |
| 1912 | 01-05 04:11, 04-05 08:26, 04-27 21:03, 08-07 17:27, 08-31 07:26, 11-29 03:33, 12-18 21:01 | — | — | 04-01 12:50, 08-02 19:57 | 01-16 15:58, 09-16 15:37 | 05-08 11:38, 10-09 16:09 | 04-01 13:25, 10-29 15:53 |
| 1913 | 03-18 04:09, 04-09 14:42, 07-20 17:53, 08-14 01:54, 11-12 23:41, 12-02 14:43 | 04-03 07:48, 05-14 05:26 | 11-27 12:16 | 05-05 21:00, 09-04 14:17 | 01-29 07:56, 09-30 23:52 | 05-12 21:13, 10-14 02:27 | 04-04 01:35, 11-01 02:17 |
| 1914 | 02-28 20:15, 03-23 01:27, 07-02 14:18, 07-27 05:12, 10-27 13:43, 11-16 08:41 | 11-07 09:09, 12-17 05:57 | 02-13 01:40 | 06-11 20:58, 10-09 13:33 | 02-12 04:14, 10-15 11:34 | 05-17 07:52, 10-18 13:17 | 04-06 11:16, 11-03 12:50 |
| 1915 | 02-12 03:52, 03-05 23:47, 06-14 04:35, 07-08 13:00, 10-10 20:08, 10-31 02:20 | — | — | 07-20 02:01, 11-15 07:55 | 02-26 04:54, 10-29 23:58 | 05-21 16:36, 10-22 22:27 | 04-09 00:04, 11-05 23:47 |
| 1916 | 01-26 21:36, 02-17 05:35, 05-25 08:54, 06-18 00:50, 09-22 18:05, 10-13 18:40 | 06-11 16:17, 07-25 10:53 | 01-02 01:54, 03-22 12:43 | 08-25 19:00, 12-21 13:33 | 03-11 11:46, 11-12 10:18 | 05-25 02:28, 10-26 08:06 | 04-10 09:57, 11-07 10:59 |
| 1917 | 01-09 21:15, 01-30 16:13, 05-06 03:18, 05-29 01:37, 09-05 08:09, 09-27 08:11, 12-24 23:22 | — | — | 09-30 17:07 | 03-25 23:26, 11-26 15:54 | 05-29 10:12, 10-30 15:55 | 04-12 22:01, 11-09 23:21 |
| 1918 | 01-14 06:02, 04-16 21:14, 05-09 10:28, 08-18 16:05, 09-10 16:48, 12-09 01:06, 12-28 22:06 | 01-18 05:11, 03-01 16:14 | 02-04 18:03, 04-27 03:22 | 01-26 18:48, 11-03 15:25 | 04-09 13:51, 12-10 15:06 | 06-02 19:36, 11-04 00:21 | 04-15 09:14, 11-12 10:46 |
| 1919 | 03-29 04:52, 04-20 16:38, 07-31 19:11, 08-24 17:26, 11-22 23:56, 12-12 15:32 | 08-20 15:05, 10-02 09:38 | — | 03-02 16:05, 12-05 18:48 | 04-24 02:49, 12-24 07:05 | 06-07 02:42, 11-08 06:58 | 04-17 23:03, 11-14 23:39 |
| 1920 | 03-10 09:30, 04-01 18:41, 07-12 17:55, 08-06 06:09, 11-05 17:37, 11-25 09:35 | — | 03-15 00:22, 06-02 01:00 | 04-04 03:51 | 05-07 12:19 | 06-10 11:52, 11-11 14:06 | 04-19 11:38, 11-16 10:58 |
| 1921 | 02-21 08:51, 03-15 10:44, 06-24 11:35, 07-19 01:54, 10-20 04:23, 11-09 03:30 | 03-31 21:02, 05-11 18:26 | — | 01-04 12:26, 05-06 11:58 | 01-05 13:16, 05-21 16:03 | 06-14 18:55, 11-15 20:04 | 04-22 00:23, 11-19 00:07 |
| 1922 | 02-04 21:31, 02-26 12:25, 06-05 22:04, 06-30 00:35, 10-03 07:11, 10-23 20:32 | 11-04 21:06, 12-14 15:58 | 05-08 02:29, 07-17 03:02 | 02-03 12:41, 06-06 19:42 | 01-18 09:04, 06-04 12:13 | 06-19 03:55, 11-20 01:38 | 04-24 14:00, 11-21 10:32 |
| 1923 | 01-19 18:21, 02-09 20:31, 05-17 22:24, 06-10 05:35, 09-16 01:56, 10-07 11:45 | — | — | 03-06 00:51, 07-07 20:12 | 01-30 20:05, 06-17 23:04 | 06-23 10:50, 11-24 07:20 | 04-27 01:15, 11-23 21:19 |
| 1924 | 01-03 19:22, 01-24 08:52, 04-27 14:39, 05-20 08:05, 08-28 13:15, 09-19 23:34, 12-17 21:30 | 06-09 11:19, 07-23 03:38 | 07-26 03:32, 09-24 12:58 | 04-06 01:42, 08-07 05:59 | 02-11 22:43, 06-30 01:33 | 06-26 20:07, 11-27 11:58 | 04-28 14:54, 11-25 07:56 |
| 1925 | 01-06 23:51, 04-08 12:34, 05-01 01:21, 08-10 18:36, 09-03 05:25, 12-01 22:12, 12-21 16:30 | — | — | 05-10 18:28, 09-09 06:31 | 02-22 20:46, 07-12 19:35 | 07-01 03:12, 12-01 17:15 | 05-01 01:20, 11-27 18:15 |
| 1926 | 03-21 05:13, 04-12 16:00, 07-23 19:46, 08-17 01:36, 11-15 19:09, 12-05 10:09 | 01-15 20:39, 02-27 07:54 | 09-28 17:25, 12-07 24:00 | 06-16 20:50, 10-14 09:05 | 03-06 15:39, 07-25 03:39 | 07-05 12:47, 12-05 21:57 | 05-03 13:49, 11-30 05:33 |
| 1927 | 03-03 18:28, 03-26 00:42, 07-05 16:58, 07-30 07:28, 10-30 10:18, 11-19 04:13 | 08-18 04:17, 09-30 02:38 | — | 07-25 04:54, 11-20 08:03 | 03-18 06:29, 08-06 07:08 | 07-09 20:03, 12-10 02:33 | 05-06 01:08, 12-02 16:06 |
| 1928 | 02-15 00:01, 03-07 21:39, 06-16 08:08, 07-10 18:30, 10-12 17:49, 11-01 21:58 | — | 11-12 09:55 | 08-30 17:25, 12-26 09:57 | 03-28 22:32, 08-17 07:03 | 07-13 05:43, 12-13 07:59 | 05-07 14:30, 12-04 04:42 |
| 1929 | 01-28 16:32, 02-19 02:24, 05-28 13:54, 06-21 08:58, 09-25 16:59, 10-16 14:33 | 03-29 10:24, 05-09 07:36 | 01-27 10:10 | 10-05 10:24 | 04-09 15:59, 08-29 02:55 | 07-17 13:09, 12-17 12:21 | 05-10 02:18, 12-06 16:03 |
| 1930 | 01-12 15:35, 02-02 12:22, 05-09 09:44, 06-01 10:05, 09-08 08:13, 09-30 04:30, 12-27 17:34 | 11-02 09:08, 12-12 02:33 | 12-19 14:55 | 01-31 13:58, 11-08 05:45 | 04-21 14:39, 09-09 22:37 | 07-21 22:23, 12-21 18:02 | 05-12 15:16, 12-09 05:36 |
| 1931 | 01-17 01:52, 04-20 02:59, 05-12 16:58, 08-21 17:02, 09-13 13:56, 12-11 19:31, 12-31 17:47 | — | 03-09 03:54 | 03-07 07:58, 12-10 03:41 | 05-03 16:55, 09-21 17:15 | 07-26 06:14, 12-25 22:56 | 05-15 05:09, 12-11 16:15 |
| 1932 | 03-31 07:44, 04-22 19:51, 08-02 20:42, 08-26 16:03, 11-24 18:52, 12-14 11:06 | 06-07 05:58, 07-20 20:16 | — | 04-08 17:22 | 05-14 23:25, 10-02 16:01 | 07-29 15:17, 12-29 04:11 | 05-16 17:17, 12-13 03:25 |
| 1933 | 03-13 09:12, 04-04 18:59, 07-15 19:52, 08-09 06:55, 11-08 13:25, 11-28 05:02 | — | 01-22 01:55, 04-13 10:07 | 01-08 17:33, 05-10 21:37 | 05-27 14:23, 10-14 18:30 | 08-03 00:09 | 05-19 07:02, 12-15 14:42 |
| 1934 | 02-24 06:09, 03-18 09:11, 06-27 14:31, 07-22 05:29, 10-23 01:21, 11-11 22:56 | 01-13 11:23, 02-24 23:03 | — | 02-07 18:44, 06-11 04:33 | 06-09 11:06, 10-26 23:19 | 01-02 09:45, 08-07 09:10 | 05-21 18:07, 12-18 00:10 |
| 1935 | 02-07 17:07, 03-01 09:42, 06-09 02:28, 07-03 07:15, 10-06 05:32, 10-26 16:11 | 08-15 18:03, 09-27 19:39 | 02-27 18:18, 05-19 06:12 | 03-10 07:41, 07-12 02:26 | 06-22 13:37, 11-08 09:40 | 01-06 14:49, 08-11 19:00 | 05-24 07:19, 12-20 10:15 |
| 1936 | 01-22 12:56, 02-12 17:08, 05-20 04:10, 06-12 14:27, 09-18 01:24, 10-09 07:49 | — | — | 04-10 17:50, 08-11 17:45 | 07-04 21:52, 11-20 00:28 | 01-10 21:01, 08-15 05:07 | 05-25 18:56, 12-21 19:17 |
| 1937 | 01-05 13:30, 01-26 04:56, 04-30 20:52, 05-23 16:05, 08-31 13:38, 09-22 20:20, 12-20 15:41 | 03-27 00:04, 05-06 21:29 | 04-14 04:04, 06-27 20:50 | 05-15 17:07, 09-13 22:37 | 07-18 09:39, 12-02 20:48 | 01-14 02:38, 08-19 15:47 | 05-28 07:40, 12-24 06:50 |
| 1938 | 01-09 19:35, 04-11 17:15, 05-04 06:08, 08-13 19:45, 09-06 03:11, 12-04 16:50, 12-24 12:02 | 10-30 20:59, 12-09 13:14 | — | 06-22 04:55, 10-19 11:25 | 08-01 01:44, 12-15 21:58 | 01-18 09:26, 08-24 03:34 | 05-30 19:15, 12-26 16:39 |
| 1939 | 03-24 06:48, 04-15 17:50, 07-26 21:35, 08-20 00:56, 11-18 14:31, 12-08 05:36 | — | 06-24 07:43, 08-24 15:10 | 07-30 12:20, 11-25 11:17 | 08-14 22:52, 12-29 01:54 | 01-22 15:58, 08-28 15:26 | 06-02 08:23, 12-29 04:52 |
| 1940 | 03-05 16:59, 03-28 00:17, 07-07 19:23, 08-01 09:13, 11-01 06:37, 11-20 23:43 | 06-05 00:18, 07-18 12:46 | — | 09-04 19:41, 12-31 13:42 | 08-27 23:48 | 01-26 23:48, 09-01 04:31 | 06-03 22:03, 12-30 15:04 |
| 1941 | 02-16 20:23, 03-10 19:38, 06-19 11:19, 07-13 23:27, 10-15 15:14, 11-04 17:34 | — | 09-06 16:33, 11-12 07:52 | 10-10 08:07 | 01-10 09:47, 09-11 03:10 | 01-30 07:44, 09-05 17:48 | 06-06 09:47 |
| 1942 | 01-31 11:39, 02-21 23:18, 05-31 18:47, 06-24 16:50, 09-28 15:40, 10-19 10:21 | 01-11 01:56, 02-22 13:36 | — | 02-05 13:29, 11-12 17:44 | 01-23 23:14, 09-25 09:25 | 02-03 17:04, 09-10 07:35 | 01-02 02:23, 06-08 23:20 |
| 1943 | 01-15 10:01, 02-05 08:36, 05-12 16:15, 06-04 18:53, 09-11 08:12, 10-03 00:44, 12-30 11:46 | 08-13 08:57, 09-25 13:21 | 10-28 00:58 | 03-12 01:30, 12-14 10:44 | 02-06 17:46, 10-09 18:39 | 02-08 02:31, 09-14 22:19 | 01-04 13:43, 06-11 10:28 |
| 1944 | 01-19 21:49, 04-22 08:55, 05-14 23:56, 08-23 17:55, 09-15 11:00, 12-13 13:48 | — | 01-10 04:42 | 04-13 06:30 | 02-20 16:54, 10-23 05:45 | 02-12 13:27, 09-18 13:07 | 01-06 23:09, 06-12 23:37 |
| 1945 | 01-02 13:29, 04-03 10:59, 04-25 23:27, 08-05 22:07, 08-29 14:30, 11-27 13:39, 12-17 06:38 | 03-24 13:57, 05-04 11:43 | 12-05 18:37 | 01-12 19:54, 05-15 05:31 | 03-05 21:43, 11-06 16:06 | 02-16 00:11, 09-23 05:30 | 01-08 09:28, 06-15 10:27 |
| 1946 | 03-16 09:19, 04-07 19:34, 07-18 21:46, 08-12 07:21, 11-11 09:05, 12-01 00:26 | 10-28 08:33, 12-06 23:53 | 02-22 03:19 | 02-11 20:00, 06-15 09:00 | 03-20 06:43, 11-20 23:49 | 02-20 12:40, 09-27 21:40 | 01-10 18:17, 06-17 22:27 |
| 1947 | 02-27 03:45, 03-21 07:51, 06-30 17:19, 07-25 08:30, 10-25 22:12, 11-14 18:22 | — | — | 03-14 15:26, 07-16 08:37 | 04-03 18:19, 12-05 02:27 | 02-25 00:41, 10-02 15:53 | 01-13 05:29, 06-20 09:12 |
| 1948 | 02-10 12:56, 03-03 07:14, 06-11 06:33, 07-05 13:26, 10-08 03:39, 10-28 11:51 | 06-02 18:05, 07-16 04:28 | 01-09 17:03, 03-30 14:51 | 04-15 08:33, 08-16 02:29 | 04-17 06:26, 12-17 21:26 | 02-29 14:25, 10-06 09:53 | 01-15 14:50, 06-21 22:15 |
| 1949 | 01-24 07:40, 02-14 13:53, 05-23 09:37, 06-15 23:10, 09-21 00:41, 10-12 03:53 | — | — | 05-20 20:51, 09-18 18:23 | 05-01 17:51, 12-31 05:38 | 03-05 04:08, 10-11 05:37 | 01-17 02:11, 06-24 11:19 |
| 1950 | 01-08 07:43, 01-29 01:04, 05-04 03:19, 05-27 00:22, 09-03 13:52, 09-25 16:56, 12-23 09:52 | 01-08 16:52, 02-20 03:51 | 02-12 20:24, 05-05 02:55 | 06-27 14:51, 10-24 13:39 | 05-16 01:08 | 03-09 19:26, 10-16 01:06 | 01-19 11:52, 06-26 22:47 |
| 1951 | 01-12 15:18, 04-14 22:23, 05-07 11:27, 08-16 20:50, 09-09 00:39, 12-07 11:21, 12-27 07:32 | 08-11 00:04, 09-23 07:24 | — | 08-04 21:18, 11-30 18:35 | 01-13 04:22, 05-30 00:59 | 03-14 10:51, 10-20 22:14 | 01-21 22:29, 06-29 12:56 |
| 1952 | 03-26 08:42, 04-17 20:04, 07-28 23:20, 08-21 23:56, 11-20 09:43, 12-10 01:06 | — | 03-25 04:08, 06-11 00:15 | 09-10 00:58 | 01-25 19:56, 06-11 14:27 | 03-18 04:36, 10-24 18:40 | 01-24 09:37, 07-01 00:52 |
| 1953 | 03-08 15:49, 03-31 00:09, 07-10 21:37, 08-04 10:38, 11-04 02:42, 11-23 19:13 | 03-22 03:59, 05-02 02:24 | — | 01-05 19:11, 10-15 02:54 | 02-06 01:52, 06-24 18:44 | 03-22 22:05, 10-29 16:48 | 01-25 18:00, 07-03 13:54 |
| 1954 | 02-19 17:04, 03-13 17:44, 06-22 14:21, 07-17 03:57, 10-18 12:32, 11-07 13:10 | 10-25 19:05, 12-04 09:54 | 05-23 20:52, 07-29 14:38 | 02-10 11:42, 11-17 07:25 | 02-18 00:40, 07-07 15:26 | 03-27 18:40, 11-03 14:07 | 01-28 03:52, 07-06 00:30 |
| 1955 | 02-03 07:00, 02-24 20:19, 06-03 23:30, 06-28 00:17, 10-01 14:16, 10-22 06:04 | — | — | 03-16 20:09, 12-18 16:42 | 03-01 19:25, 07-20 03:28 | 04-01 14:29, 11-08 13:15 | 01-30 12:10, 07-08 12:00 |
| 1956 | 01-18 04:33, 02-08 05:00, 05-14 22:33, 06-07 03:45, 09-13 08:04, 10-04 20:52 | 05-31 11:54, 07-13 19:42 | 08-11 18:17, 10-12 22:28 | 04-17 18:26 | 03-12 11:08, 07-31 09:08 | 04-05 13:34, 11-12 11:19 | 02-01 22:56, 07-09 22:34 |
| 1957 | 01-01 05:55, 01-21 17:48, 04-25 14:54, 05-18 07:20, 08-26 18:37, 09-18 07:56, 12-16 08:00 | — | — | 01-17 00:25, 05-19 15:23 | 03-24 04:04, 08-12 09:05 | 04-10 11:12, 11-17 11:33 | 02-03 07:24, 07-12 09:58 |
| 1958 | 01-05 09:11, 04-06 14:41, 04-29 03:25, 08-08 23:18, 09-01 12:43, 11-30 08:20, 12-20 02:06 | 01-06 08:16, 02-17 18:11 | 10-09 22:17, 12-20 17:35 | 02-16 01:21, 06-19 16:14 | 04-04 20:12, 08-24 04:24 | 04-15 12:00, 11-22 10:33 | 02-05 18:14, 07-14 21:19 |
| 1959 | 03-19 10:00, 04-10 20:30, 07-21 23:38, 08-15 07:22, 11-14 04:39, 12-03 19:50 | 08-08 15:22, 09-21 01:55 | — | 03-19 01:02, 07-20 16:46 | 04-16 15:19, 09-05 00:54 | 04-20 11:12, 11-27 11:04 | 02-08 03:58, 07-17 07:59 |
| 1960 | 03-01 01:43, 03-23 06:54, 07-02 20:04, 07-27 11:00, 10-27 18:56, 11-16 13:52 | — | 11-21 04:39 | 04-20 05:05, 08-20 17:36 | 04-27 15:16, 09-15 20:28 | 04-24 12:43, 12-01 11:10 | 02-10 14:20, 07-18 21:46 |
| 1961 | 02-12 08:58, 03-06 05:02, 06-14 10:21, 07-08 19:17, 10-11 01:34, 10-31 07:33 | 03-19 17:44, 04-29 17:13 | 02-06 02:51 | 05-26 01:18, 09-23 15:36 | 05-09 20:56, 09-27 17:09 | 04-29 13:28, 12-06 11:40 | 02-12 01:19, 07-21 09:18 |
| 1962 | 01-27 02:29, 02-17 10:39, 05-26 14:53, 06-19 07:42, 09-23 23:44, 10-14 23:52 | 10-23 05:14, 12-01 19:45 | 12-27 09:09 | 07-03 00:04, 10-29 18:54 | 05-22 09:02, 10-09 16:04 | 05-04 15:08, 12-11 12:49 | 02-14 09:29, 07-23 22:23 |
| 1963 | 01-11 01:58, 01-31 21:11, 05-07 09:49, 05-30 08:50, 09-06 13:56, 09-28 13:21, 12-26 04:02 | — | 03-17 12:16 | 08-10 04:57, 12-06 01:07 | 06-04 01:12, 10-21 20:05 | 05-09 17:08, 12-16 12:53 | 02-16 19:03, 07-26 09:13 |
| 1964 | 01-15 11:00, 04-17 03:49, 05-09 17:21, 08-18 21:55, 09-10 21:58, 12-09 05:49, 12-29 03:08 | 05-29 05:59, 07-11 10:32 | — | 09-14 23:03 | 06-16 00:24, 11-02 05:46 | 05-13 18:41, 12-20 14:36 | 02-19 02:57, 07-27 21:02 |
| 1965 | 03-29 11:02, 04-20 22:50, 08-01 01:01, 08-24 22:44, 11-23 04:46, 12-12 20:38 | — | 01-29 20:07, 04-21 07:53 | 01-10 19:33, 10-19 19:35 | 06-29 07:00, 11-14 18:17 | 05-18 22:24, 12-25 13:49 | 02-20 13:06, 07-30 07:21 |
| 1966 | 03-11 15:08, 04-03 00:17, 07-13 23:43, 08-07 11:48, 11-06 22:38, 11-26 14:44 | 01-04 00:02, 02-15 08:35 | — | 02-15 08:16, 11-21 15:54 | 07-12 17:03, 11-27 11:33 | 05-24 00:45, 12-30 15:06 | 02-22 21:22, 08-01 17:31 |
| 1967 | 02-22 14:07, 03-16 16:00, 06-25 17:22, 07-20 07:58, 10-21 09:40, 11-10 08:41 | 08-06 06:28, 09-18 20:18 | 03-08 18:39, 05-27 15:05 | 03-21 09:09, 12-22 23:03 | 07-26 07:38, 12-10 10:03 | 05-29 06:08 | 02-25 07:54, 08-04 03:24 |
| 1968 | 02-06 02:29, 02-27 17:29, 06-06 03:59, 06-30 07:10, 10-03 12:44, 10-24 01:43 | — | — | 04-22 06:02 | 08-08 02:35, 12-22 12:32 | 01-04 13:35, 06-02 09:12 | 02-27 17:58, 08-05 12:42 |
| 1969 | 01-19 23:06, 02-10 01:30, 05-18 04:31, 06-10 12:34, 09-16 07:43, 10-07 16:58 | 03-17 06:38, 04-27 07:19 | 04-27 03:07, 07-08 10:27 | 01-21 03:13, 05-23 22:01 | 08-22 00:53 | 01-08 14:29, 06-07 15:07 | 03-01 04:50, 08-08 01:31 |
| 1970 | 01-04 00:02, 01-24 13:51, 04-28 21:02, 05-21 15:05, 08-29 19:05, 09-21 04:46, 12-19 02:12 | 10-20 15:10, 11-29 05:39 | — | 02-20 07:21, 06-23 23:59 | 01-04 19:51, 09-05 02:21 | 01-13 12:52, 06-12 18:05 | 03-03 16:50, 08-10 12:01 |
| 1971 | 01-08 04:53, 04-09 19:00, 05-02 07:52, 08-12 00:26, 09-04 10:41, 12-03 02:59, 12-22 21:34 | — | 07-13 03:24, 09-11 02:35 | 03-23 13:32, 07-25 02:37 | 01-18 07:49, 09-19 08:17 | 01-18 13:05, 06-17 22:52 | 03-06 01:22, 08-13 00:13 |
| 1972 | 03-21 11:13, 04-12 21:57, 07-24 01:33, 08-17 06:58, 11-16 00:07, 12-05 15:16 | 05-27 00:17, 07-09 01:27 | — | 04-25 00:52, 08-25 08:13 | 01-31 23:17, 10-02 17:53 | 01-23 11:08, 06-22 01:10 | 03-07 12:06, 08-14 11:35 |
| 1973 | 03-03 23:59, 03-26 06:16, 07-05 22:39, 07-30 13:07, 10-30 15:25, 11-19 09:22 | — | 09-19 13:25, 11-27 07:55 | 05-31 06:14, 09-28 14:22 | 02-13 19:04, 10-17 05:39 | 01-27 10:30, 06-27 05:11 | 03-09 20:44, 08-17 00:05 |
| 1974 | 02-15 05:08, 03-09 02:53, 06-17 13:52, 07-12 00:46, 10-13 23:11, 11-03 03:11 | 01-01 15:58, 02-12 23:13 | — | 07-08 07:58, 11-03 22:02 | 02-27 21:54, 10-31 16:21 | 02-01 07:19, 07-02 07:06 | 03-12 06:48, 08-19 10:54 |
| 1975 | 01-29 21:23, 02-20 07:24, 05-29 19:57, 06-22 15:54, 09-26 22:33, 10-17 19:43 | 08-03 21:25, 09-16 14:36 | 11-06 13:38 | 08-15 07:55, 12-11 03:24 | 03-14 06:07, 11-15 01:21 | 02-06 05:23, 07-07 10:12 | 03-14 14:40, 08-21 21:34 |
| 1976 | 01-13 20:19, 02-03 17:19, 05-09 16:12, 06-01 17:18, 09-08 13:59, 09-30 09:40, 12-27 22:14 | — | 01-20 19:33 | 09-19 21:30 | 03-27 17:36, 11-28 06:51 | 02-11 01:07, 07-11 11:52 | 03-16 00:36, 08-23 07:59 |
| 1977 | 01-17 06:50, 04-20 09:27, 05-12 23:48, 08-21 22:59, 09-13 19:10, 12-12 00:14, 12-31 22:50 | 03-14 19:15, 04-24 21:13 | 12-13 18:44 | 01-15 19:38, 10-24 10:34 | 04-11 06:34, 12-12 06:35 | 02-14 22:03, 07-16 13:43 | 03-18 10:49, 08-25 17:20 |
| 1978 | 04-01 13:53, 04-24 02:07, 08-04 02:35, 08-27 21:25, 11-25 23:41, 12-15 16:12 | 10-18 01:14, 11-26 16:25 | 03-02 20:42 | 02-20 01:56, 11-26 03:10 | 04-25 18:47, 12-25 20:57 | 02-19 17:03, 07-21 14:33 | 03-20 21:25, 08-28 05:15 |
| 1979 | 03-14 14:56, 04-06 00:41, 07-17 01:38, 08-10 12:31, 11-09 18:24, 11-29 10:11 | — | — | 03-26 01:24, 12-27 04:48 | 05-10 04:00 | 02-24 12:59, 07-26 14:39 | 03-23 09:38, 08-30 14:47 |
| 1980 | 02-25 11:28, 03-18 14:28, 06-27 20:11, 07-22 11:20, 10-23 06:36, 11-12 04:07 | 05-24 18:39, 07-06 16:39 | 01-17 08:13, 04-07 14:20 | 04-26 16:34 | 01-08 01:18, 05-23 07:03 | 02-29 07:16, 07-30 14:43 | 03-24 19:15, 09-01 02:30 |
| 1981 | 02-07 22:08, 03-01 14:50, 06-09 08:14, 07-03 13:39, 10-06 11:02, 10-26 21:22 | 12-30 07:45 | — | 01-25 09:50, 05-28 08:42 | 01-19 19:57, 06-06 01:45 | 03-05 01:57, 08-04 13:09 | 03-27 07:13, 09-03 13:19 |
| 1982 | 01-22 17:44, 02-12 22:09, 05-21 10:18, 06-13 21:29, 09-19 07:08, 10-10 13:01 | 02-10 14:02 | 02-21 04:56, 05-13 04:39 | 02-24 13:54, 06-28 07:43 | 02-01 04:39, 06-19 12:05 | 03-09 19:35, 08-09 12:06 | 03-29 17:15, 09-06 01:12 |
| 1983 | 01-06 18:12, 01-27 09:57, 05-02 03:23, 05-24 23:11, 09-01 19:26, 09-24 01:31, 12-21 20:23 | 08-01 12:23, 09-14 08:21 | — | 03-28 01:12, 07-29 13:21 | 02-13 07:36, 07-02 13:19 | 03-14 12:45, 08-14 08:22 | 04-01 04:37, 09-08 11:58 |
| 1984 | 01-11 00:35, 04-11 23:43, 05-04 12:46, 08-14 01:34, 09-06 08:23, 12-04 21:35, 12-24 17:03 | — | 04-05 02:32, 06-20 09:35 | 04-29 19:44, 08-29 22:42 | 02-25 05:53, 07-14 04:09 | 03-18 05:49, 08-18 06:26 | 04-02 13:50, 09-09 22:36 |
| 1985 | 03-24 12:47, 04-15 23:51, 07-27 03:25, 08-20 06:16, 11-18 19:25, 12-08 10:43 | 03-12 08:06, 04-22 11:25 | — | 06-05 07:54, 10-03 10:07 | 03-07 22:27, 07-26 12:12 | 03-22 21:38, 08-23 00:44 | 04-05 00:51, 09-12 09:04 |
| 1986 | 03-06 22:32, 03-29 05:51, 07-09 01:06, 08-02 14:52, 11-02 11:41, 11-22 04:52 | 10-15 11:46, 11-24 03:50 | 06-09 23:58, 08-12 12:30 | 07-13 09:04, 11-08 20:28 | 03-19 14:25, 08-07 16:13 | 03-27 13:57, 08-27 21:26 | 04-07 12:00, 09-14 18:52 |
| 1987 | 02-18 01:33, 03-12 00:49, 06-20 17:05, 07-15 05:42, 10-16 20:34, 11-05 22:45 | — | — | 08-20 08:09, 12-16 02:51 | 03-31 06:12, 08-19 14:45 | 04-01 04:25, 09-01 14:25 | 04-09 23:09, 09-17 07:07 |
| 1988 | 02-01 16:33, 02-23 04:20, 06-01 00:45, 06-24 23:37, 09-28 21:16, 10-19 15:31 | 05-22 13:12, 07-04 08:18 | 08-26 22:56, 10-30 14:12 | 09-24 15:54 | 04-11 01:58, 08-30 11:24 | 04-04 19:30, 09-05 09:41 | 04-11 12:04, 09-18 16:41 |
| 1989 | 01-15 14:47, 02-05 13:36, 05-12 22:33, 06-05 01:58, 09-11 14:01, 10-03 05:55, 12-30 16:27 | 12-27 22:59 | — | 01-20 13:42, 10-29 00:52 | 04-22 23:56, 09-11 05:27 | 04-09 09:18, 09-10 01:16 | 04-13 22:14, 09-21 04:51 |
| 1990 | 01-20 02:48, 04-23 15:22, 05-16 06:52, 08-24 23:49, 09-16 16:14, 12-14 18:30 | 02-08 04:10 | 10-20 11:37 | 02-24 19:10, 11-30 12:58 | 05-05 01:42, 09-23 02:34 | 04-13 23:10, 09-14 18:39 | 04-16 11:25, 09-23 16:18 |
| 1991 | 01-03 18:31, 04-04 17:13, 04-27 05:47, 08-07 03:54, 08-30 19:48, 11-28 18:26, 12-18 11:42 | 07-30 04:10, 09-12 02:06 | 01-01 16:14 | 03-30 14:29, 12-31 11:53 | 05-17 11:27, 10-05 02:30 | 04-18 11:51, 09-19 09:01 | 04-18 22:38, 09-26 04:38 |
| 1992 | 03-16 15:11, 04-08 01:19, 07-19 03:29, 08-12 12:47, 11-11 14:02, 12-01 05:33 | — | 11-29 16:30 | 05-01 04:32 | 05-29 02:36, 10-16 04:00 | 04-22 01:08, 09-23 00:27 | 04-20 10:39, 09-27 15:47 |
| 1993 | 02-27 09:09, 03-21 13:15, 06-30 23:03, 07-25 14:17, 10-26 03:26, 11-14 23:33 | 03-09 21:01, 04-20 01:43 | 02-15 11:04 | 01-29 13:04, 06-01 15:41 | 06-11 00:16, 10-28 10:28 | 04-26 12:27, 09-27 13:35 | 04-22 21:00, 09-30 03:00 |
| 1994 | 02-10 17:58, 03-04 12:25, 06-12 12:22, 07-06 19:51, 10-09 09:09, 10-29 17:04 | 10-12 22:40, 11-21 15:48 | — | 02-28 21:05, 07-02 16:16 | 06-24 03:57, 11-09 21:10 | 05-01 01:16, 10-02 03:19 | 04-25 09:09, 10-02 14:25 |
| 1995 | 01-25 12:29, 02-15 18:55, 05-24 15:46, 06-17 06:14, 09-22 06:21, 10-13 09:05 | — | 01-04 01:06, 03-25 16:46 | 04-01 12:45, 08-02 21:43 | 07-07 11:16, 11-22 13:39 | 05-05 11:24, 10-06 15:01 | 04-27 21:05, 10-05 00:24 |
| 1996 | 01-09 12:26, 01-30 06:02, 05-04 09:44, 05-27 07:30, 09-03 19:40, 09-25 22:08, 12-23 14:34 | 05-20 07:04, 07-01 23:33 | — | 05-04 17:31, 09-03 13:57 | 07-20 00:18, 12-04 11:06 | 05-08 23:48, 10-10 03:30 | 04-29 09:02, 10-06 12:24 |
| 1997 | 01-12 20:16, 04-15 04:49, 05-07 18:10, 08-17 02:42, 09-09 05:51, 12-07 16:05, 12-27 12:34 | 12-25 13:51 | 02-06 18:15, 04-29 06:09 | 06-10 11:10, 10-08 07:29 | 08-02 18:35, 12-17 11:18 | 05-13 08:53, 10-14 13:58 | 05-01 22:53, 10-08 22:04 |
| 1998 | 03-27 14:47, 04-19 02:12, 07-30 05:12, 08-23 05:18, 11-21 14:34, 12-11 06:12 | 02-05 17:42 | — | 07-18 17:52, 11-14 01:11 | 08-16 16:28, 12-30 15:37 | 05-17 20:25, 10-19 01:10 | 05-04 10:32, 10-11 10:43 |
| 1999 | 03-09 21:27, 04-01 05:45, 07-12 03:22, 08-05 16:19, 11-05 07:46, 11-25 00:23 | 07-27 20:23, 09-09 19:53 | 03-18 09:44, 06-05 07:21 | 08-25 12:23, 12-21 04:51 | 08-30 16:30 | 05-22 04:19, 10-23 10:34 | 05-07 01:09, 10-13 22:31 |
| 2000 | 02-20 22:19, 03-13 23:00, 06-22 20:06, 07-17 10:05, 10-18 17:50, 11-07 18:20 | — | — | 09-29 14:00 | 01-13 01:41, 09-12 19:58 | 05-25 14:48, 10-26 20:19 | 05-08 13:13, 10-15 11:24 |
| 2001 | 02-03 11:56, 02-25 01:23, 06-04 05:24, 06-28 06:52, 10-01 19:52, 10-22 11:16 | 03-07 10:35, 04-17 16:35 | 05-11 15:23, 07-19 22:41 | 01-25 14:43, 11-02 17:04 | 01-25 15:43, 09-27 03:05 | 05-29 22:02, 10-31 04:27 | 05-11 02:24, 10-17 23:16 |
| 2002 | 01-18 09:19, 02-08 10:00, 05-16 04:47, 06-08 10:47, 09-14 13:49, 10-06 02:04 | 10-10 09:08, 11-19 03:47 | — | 03-01 14:44, 12-04 21:18 | 02-08 10:18, 10-11 13:07 | 06-03 07:26, 11-04 12:24 | 05-13 13:48, 10-20 11:30 |
| 2003 | 01-02 10:36, 01-22 22:48, 04-26 21:25, 05-19 14:21, 08-28 00:27, 09-19 13:08, 12-17 12:40 | — | 07-30 21:48, 09-29 14:06 | 04-04 05:07 | 02-22 10:20, 10-26 00:04 | 06-07 14:32, 11-08 19:17 | 05-16 03:02, 10-22 23:44 |
| 2004 | 01-06 14:10, 04-06 21:03, 04-29 09:51, 08-09 05:07, 09-01 17:57, 11-30 13:06, 12-20 07:09 | 05-18 00:26, 06-29 14:18 | — | 01-04 14:50, 05-05 13:09 | 03-07 15:17, 11-08 10:41 | 06-10 23:36, 11-12 02:02 | 05-17 15:02, 10-24 10:09 |
| 2005 | 03-19 15:56, 04-11 02:23, 07-22 05:24, 08-15 12:44, 11-14 09:35, 12-04 00:57 | 12-23 04:42 | 10-01 09:46, 12-10 22:48 | 02-02 15:41, 06-05 22:00 | 03-22 00:01, 11-22 18:26 | 06-15 06:39, 11-16 07:29 | 05-20 03:09, 10-26 22:00 |
| 2006 | 03-02 07:08, 03-24 12:19, 07-04 01:51, 07-28 16:49, 10-29 00:07, 11-17 19:03 | 02-03 06:46 | — | 03-05 00:11, 07-06 19:08 | 04-05 12:04, 12-06 20:06 | 06-19 15:45, 11-20 13:43 | 05-22 17:16, 10-29 07:03 |
| 2007 | 02-13 14:01, 03-07 10:11, 06-15 16:11, 07-10 01:40, 10-12 06:58, 11-01 12:44 | 07-25 13:17, 09-07 14:05 | 11-15 16:11 | 04-06 01:40, 08-07 05:59 | 04-20 01:21, 12-20 12:14 | 06-23 22:53, 11-24 18:07 | 05-25 06:05, 10-31 19:45 |
| 2008 | 01-28 07:20, 02-18 15:40, 05-26 20:53, 06-19 14:37, 09-24 05:21, 10-15 05:03 | — | 01-30 21:11 | 05-09 15:01, 09-08 03:27 | 05-03 13:23 | 06-27 08:05, 11-28 00:11 | 05-26 21:51, 11-02 06:59 |
| 2009 | 01-11 06:42, 02-01 02:07, 05-07 16:06, 05-30 15:51, 09-06 19:47, 09-28 18:33, 12-26 08:43 | 03-05 00:40, 04-15 08:06 | 12-21 15:39 | 06-15 19:54, 10-13 08:39 | 01-01 19:42, 05-17 19:00 | 07-01 15:37, 12-02 04:35 | 05-29 10:47, 11-04 19:09 |
| 2010 | 01-15 16:00, 04-18 10:17, 05-11 00:09, 08-20 03:49, 09-12 03:11, 12-10 10:33, 12-30 08:11 | 10-07 19:03, 11-16 15:40 | 03-11 08:46 | 07-24 03:54, 11-19 05:58 | 01-14 18:51, 05-31 16:19 | 07-06 00:32, 12-06 10:04 | 06-01 01:52, 11-07 07:42 |
| 2011 | 03-30 17:15, 04-22 05:06, 08-02 06:52, 08-26 04:06, 11-24 09:37, 12-14 01:45 | — | — | 08-30 17:31, 12-26 11:28 | 01-27 08:14, 06-14 04:38 | 07-10 08:03, 12-10 15:15 | 06-03 15:19, 11-09 21:10 |
| 2012 | 03-11 20:50, 04-03 05:57, 07-14 05:24, 08-07 17:22, 11-07 03:39, 11-26 19:52 | 05-15 17:23, 06-27 04:22 | 01-25 00:37, 04-15 12:24 | 10-04 13:51 | 02-08 12:26, 06-26 09:12 | 07-13 16:51, 12-13 20:06 | 06-05 05:43, 11-11 10:48 |
| 2013 | 02-22 19:25, 03-16 21:18, 06-25 23:02, 07-20 13:55, 10-21 14:54, 11-10 13:50 | 12-20 19:39 | — | 01-30 16:23, 11-07 07:22 | 02-19 10:41, 07-09 04:17 | 07-17 23:58, 12-18 01:35 | 06-07 17:49, 11-13 22:17 |
| 2014 | 02-06 07:27, 02-27 22:33, 06-07 09:55, 07-01 13:43, 10-04 18:16, 10-25 06:54 | 01-31 19:16 | 03-01 21:00, 05-21 09:19 | 03-06 09:59, 12-09 06:49 | 03-03 04:23, 07-21 15:26 | 07-22 08:56, 12-22 06:19 | 06-10 06:09, 11-16 11:24 |
| 2015 | 01-21 03:53, 02-11 06:31, 05-19 10:44, 06-11 19:40, 09-17 13:26, 10-08 22:09 | 07-23 06:25, 09-05 08:37 | — | 04-08 20:01 | 03-14 21:54, 08-02 19:47 | 07-26 16:12, 12-26 11:17 | 06-12 20:08, 11-18 21:30 |
| 2016 | 01-05 04:42, 01-25 18:49, 04-29 03:30, 05-21 22:11, 08-30 00:56, 09-21 09:58, 12-19 06:52 | — | 04-17 02:05, 06-30 08:22 | 01-08 19:36, 05-09 23:13 | 03-25 12:48, 08-13 17:55 | 07-30 02:02, 12-29 16:21 | 06-14 08:20, 11-20 10:26 |
| 2017 | 01-08 09:53, 04-10 01:20, 05-02 14:22, 08-12 06:18, 09-04 15:56, 12-03 07:46, 12-23 02:38 | 03-02 14:18, 04-12 23:40 | — | 02-06 19:23, 06-10 04:58 | 04-06 05:22, 08-25 15:10 | 08-03 09:53 | 06-16 23:21, 11-22 20:45 |
| 2018 | 03-22 17:09, 04-14 03:52, 07-25 07:23, 08-18 12:23, 11-17 05:03, 12-06 20:23 | 10-05 04:18, 11-14 03:13 | 06-28 13:47, 08-28 10:15 | 03-09 09:44, 07-11 03:50 | 04-18 01:36, 09-06 10:28 | 01-02 20:48, 08-07 20:33 | 06-19 12:09, 11-25 08:17 |
| 2019 | 03-05 05:28, 03-27 11:44, 07-07 04:26, 07-31 18:51, 10-31 20:33, 11-20 14:31 | — | — | 04-10 17:04, 08-11 16:28 | 04-30 02:29, 09-18 06:15 | 01-07 02:26, 08-12 05:33 | 06-22 04:01, 11-27 20:16 |
| 2020 | 02-16 10:16, 03-09 08:06, 06-17 19:32, 07-12 06:57, 10-14 04:32, 11-03 08:22 | 05-13 10:17, 06-24 18:09 | 09-09 17:48, 11-15 19:25 | 05-14 18:29, 09-12 23:56 | 05-11 09:28, 09-29 02:52 | 01-11 07:24, 08-15 16:55 | 06-23 18:25, 11-29 09:06 |
| 2021 | 01-30 02:19, 02-20 12:29, 05-30 01:50, 06-22 22:39, 09-27 04:09, 10-18 00:54 | 12-18 11:00 | — | 06-21 04:33, 10-18 10:58 | 05-23 19:55, 10-11 02:28 | 01-14 13:36, 08-20 03:32 | 06-26 09:52, 12-01 22:21 |
| 2022 | 01-14 01:04, 02-03 22:18, 05-10 22:38, 06-03 00:28, 09-09 19:49, 10-01 14:51, 12-29 02:55 | 01-29 08:00 | 10-30 10:55 | 07-29 11:48, 11-24 12:43 | 06-05 14:02, 10-23 08:33 | 01-18 19:53, 08-24 15:14 | 06-28 23:06, 12-04 10:04 |
| 2023 | 01-18 11:50, 04-21 16:02, 05-14 06:45, 08-23 04:49, 09-15 00:22, 12-13 04:56 | 07-20 23:31, 09-03 03:35 | 01-12 20:13 | 09-04 21:03, 12-31 15:11 | 06-18 15:14, 11-04 17:01 | 01-23 02:53, 08-29 03:28 | 07-01 13:26, 12-06 23:55 |
| 2024 | 01-02 03:52, 04-01 20:08, 04-24 08:26, 08-04 08:23, 08-28 02:42, 11-26 04:27, 12-15 21:15 | — | 12-07 21:01 | 10-09 07:14 | 06-30 21:16, 11-16 05:58 | 01-27 10:51, 09-01 15:45 | 07-03 03:09, 12-08 11:06 |
| 2025 | 03-14 20:40, 04-06 06:22, 07-17 07:24, 08-10 18:03, 11-09 23:23, 11-29 15:17 | 02-28 03:28, 04-10 15:00 | 02-24 09:36 | 02-04 13:08, 11-11 19:55 | 07-14 07:58, 11-29 00:36 | 01-30 19:05, 09-06 04:57 | 07-05 14:31, 12-11 00:22 |
| 2026 | 02-25 16:47, 03-19 19:48, 06-29 01:59, 07-23 17:15, 10-24 11:50, 11-13 09:16 | 10-02 13:41, 11-11 15:12 | — | 03-11 02:45, 12-13 12:04 | 07-27 23:10, 12-11 23:22 | 02-04 04:38, 09-10 18:20 | 07-08 04:03, 12-13 10:48 |
| 2027 | 02-09 03:08, 03-02 19:57, 06-10 14:09, 07-04 20:09, 10-07 16:32, 10-28 02:35 | — | 01-11 16:11, 04-02 17:34 | 04-13 06:19 | 08-10 17:54, 12-25 03:06 | 02-08 14:05, 09-15 08:51 | 07-10 16:07, 12-15 22:17 |
| 2028 | 01-23 22:32, 02-14 03:10, 05-21 16:22, 06-14 04:31, 09-19 12:53, 10-10 18:15 | 05-11 03:06, 06-22 07:34 | — | 01-12 23:58, 05-14 08:03 | 08-23 16:16 | 02-13 00:54, 09-18 23:39 | 07-12 06:20, 12-17 10:09 |
| 2029 | 01-06 22:54, 01-27 14:56, 05-02 09:46, 05-25 06:17, 09-02 01:16, 09-24 06:43, 12-22 01:04 | 12-16 02:47 | 02-14 21:32, 05-07 05:39 | 02-11 00:33, 06-14 11:51 | 01-06 11:11, 09-06 19:40 | 02-16 11:33, 09-23 15:58 | 07-14 19:11, 12-19 21:59 |
| 2030 | 01-11 05:35, 04-13 06:09, 05-05 19:19, 08-15 07:27, 09-07 13:38, 12-06 02:20, 12-25 22:05 | 01-26 21:21 | — | 03-13 18:28, 07-15 11:23 | 01-19 21:58, 09-21 02:37 | 02-20 23:46, 09-28 08:09 | 07-17 09:38, 12-22 10:15 |
| 2031 | 03-25 18:48, 04-17 05:50, 07-28 09:14, 08-21 11:37, 11-20 00:19, 12-09 15:49 | 07-18 16:16, 08-31 22:13 | 03-28 16:41, 06-14 07:28 | 04-15 12:04, 08-16 06:49 | 02-02 14:03, 10-05 11:51 | 02-25 11:33, 10-03 02:35 | 07-19 23:27, 12-24 21:47 |
| 2032 | 03-07 04:06, 03-29 11:29, 07-09 06:47, 08-02 20:31, 11-02 16:45, 11-22 10:01 | — | — | 05-19 20:00, 09-17 19:24 | 02-16 12:06, 10-18 22:16 | 03-01 01:36, 10-06 20:00 | 07-21 14:17, 12-26 11:31 |
| 2033 | 02-18 06:46, 03-12 06:07, 06-20 22:45, 07-15 11:49, 10-17 01:55, 11-06 03:59 | 02-25 16:32, 04-08 06:13 | 05-27 11:59, 08-01 14:23 | 06-26 12:05, 10-23 14:07 | 03-01 16:00, 11-02 09:01 | 03-05 14:41, 10-11 16:33 | 07-24 03:47, 12-28 22:22 |
| 2034 | 02-01 21:30, 02-23 09:24, 06-02 06:43, 06-26 06:21, 09-30 02:50, 10-20 20:43 | 09-29 23:18, 11-09 03:39 | — | 08-03 18:18, 11-29 16:56 | 03-15 23:46, 11-16 18:46 | 03-10 06:52, 10-16 11:11 | 07-26 16:12, 12-31 11:18 |
| 2035 | 01-16 19:34, 02-06 18:35, 05-14 04:59, 06-06 09:11, 09-12 19:47, 10-04 11:05, 12-31 21:07 | — | 08-16 07:54, 10-17 22:12 | 09-09 19:44 | 03-30 11:05, 12-01 00:11 | 03-14 21:44, 10-21 09:29 | 07-29 06:07 |
| 2036 | 01-21 07:46, 04-23 21:51, 05-16 13:51, 08-25 05:41, 09-16 21:25, 12-14 23:11 | 05-08 20:22, 06-19 21:35 | — | 01-05 15:16, 10-14 01:37 | 04-13 00:12, 12-13 22:23 | 03-18 15:58, 10-25 05:24 | 01-02 21:53, 07-30 17:38 |
| 2037 | 01-03 23:31, 04-04 23:28, 04-27 12:10, 08-07 09:44, 08-31 01:06, 11-28 23:11, 12-18 16:44 | 12-13 18:17 | 10-12 12:27, 12-23 15:12 | 02-09 10:04, 11-16 06:34 | 04-27 12:23, 12-27 11:47 | 03-23 09:15, 10-30 04:39 | 01-04 09:35, 08-02 06:42 |
| 2038 | 03-17 21:00, 04-09 07:04, 07-20 09:19, 08-13 18:20, 11-12 19:00, 12-02 10:41 | 01-24 10:28 | — | 03-15 17:18, 12-17 20:45 | 05-11 20:25 | 03-28 05:42, 11-04 01:19 | 01-06 20:59, 08-04 17:58 |
| 2039 | 02-28 14:32, 03-22 18:36, 07-02 04:49, 07-26 20:07, 10-27 08:39, 11-16 04:45 | 07-16 09:08, 08-29 16:27 | 11-24 10:27 | 04-17 20:07 | 01-09 14:55, 05-25 22:52 | 04-02 01:17, 11-09 01:04 | 01-09 08:10, 08-07 07:35 |
| 2040 | 02-11 23:04, 03-04 17:36, 06-12 18:10, 07-07 02:15, 10-09 14:37, 10-29 22:17 | — | 02-09 12:49 | 01-17 04:13, 05-18 16:46 | 01-22 07:07, 06-07 17:32 | 04-06 00:04, 11-12 22:32 | 01-11 19:41, 08-08 20:19 |
| 2041 | 01-25 17:18, 02-15 23:56, 05-24 21:46, 06-17 13:08, 09-22 12:03, 10-13 14:18 | 02-23 05:16, 04-05 20:57 | 12-29 09:22 | 02-15 06:53, 06-18 20:54 | 02-02 15:41, 06-21 02:41 | 04-10 22:04, 11-17 22:31 | 01-13 07:13, 08-11 10:17 |
| 2042 | 01-09 17:08, 01-30 11:01, 05-05 16:08, 05-28 14:30, 09-05 01:28, 09-27 03:18, 12-24 19:15 | 09-27 09:45, 11-06 16:55 | 03-19 16:14 | 03-18 05:41, 07-19 21:30 | 02-14 18:40, 07-04 00:14 | 04-15 22:36, 11-22 21:10 | 01-15 20:32, 08-13 23:02 |
| 2043 | 01-14 01:15, 04-16 11:19, 05-09 00:52, 08-18 08:35, 09-10 11:04, 12-08 20:50, 12-28 17:36 | — | — | 04-20 04:12, 08-20 19:33 | 02-26 14:07, 07-16 14:47 | 04-20 22:13, 11-27 22:01 | 01-18 07:01, 08-16 11:47 |
| 2044 | 03-27 20:53, 04-19 08:23, 07-30 11:00, 08-23 10:36, 11-21 19:27, 12-11 11:19 | 05-06 13:37, 06-17 11:56 | 02-01 19:43, 04-23 09:47 | 05-24 20:29, 09-22 14:56 | 03-09 07:19, 07-27 23:25 | 04-24 23:54, 12-01 21:45 | 01-20 19:34, 08-18 02:06 |
| 2045 | 03-10 03:08, 04-01 11:27, 07-12 09:03, 08-05 21:54, 11-05 12:47, 11-25 05:32 | 12-11 09:24 | — | 07-01 15:41, 10-28 12:46 | 03-20 22:32, 08-09 01:19 | 04-30 00:09, 12-06 23:19 | 01-22 06:04, 08-20 13:03 |
| 2046 | 02-21 03:34, 03-15 04:14, 06-24 01:53, 07-18 16:11, 10-19 23:07, 11-08 23:31 | 01-21 23:13 | 03-11 01:43, 05-29 19:34 | 08-08 17:59, 12-04 15:48 | 04-01 15:48, 08-21 00:10 | 05-05 02:13, 12-11 23:48 | 01-24 17:22, 08-23 01:39 |
| 2047 | 02-04 16:53, 02-26 06:26, 06-05 11:23, 06-29 13:34, 10-03 01:24, 10-23 16:25 | 07-14 01:57, 08-27 10:14 | — | 09-14 16:49 | 04-13 11:31, 09-01 19:08 | 05-10 03:06, 12-17 01:07 | 01-27 03:58, 08-25 12:49 |
| 2048 | 01-19 14:04, 02-09 14:58, 05-16 11:02, 06-08 17:55, 09-14 19:35, 10-06 07:14 | — | 04-30 10:29, 07-11 01:31 | 01-10 12:25, 10-18 16:01 | 04-24 08:30, 09-12 14:56 | 05-14 06:04, 12-21 01:33 | 01-29 13:55, 08-27 01:43 |
| 2049 | 01-02 15:15, 01-23 03:45, 04-27 03:47, 05-19 21:20, 08-28 06:19, 09-19 18:23, 12-17 17:21 | 02-20 18:29, 04-03 11:49 | — | 02-14 01:50, 11-20 18:02 | 05-06 12:44, 09-24 12:53 | 05-19 08:42, 12-26 01:54 | 01-31 01:09, 08-29 12:48 |
| 2050 | 01-06 19:11, 04-08 03:20, 04-30 16:17, 08-10 11:00, 09-02 23:17, 12-01 17:53, 12-21 12:14 | 09-24 20:41, 11-04 06:58 | 07-17 02:45, 09-15 04:32 | 03-20 08:55, 12-22 02:16 | 05-18 22:40, 10-06 11:37 | 05-24 12:28, 12-31 02:20 | 02-02 12:20, 09-01 01:21 |
| 2051 | 03-20 21:53, 04-12 08:15, 07-23 11:14, 08-16 18:12, 11-15 14:32, 12-05 06:05 | — | — | 04-22 06:33 | 05-31 15:08, 10-18 14:22 | 05-29 16:57 | 02-05 01:14, 09-03 13:39 |
| 2052 | 03-02 12:38, 03-24 17:48, 07-04 07:33, 07-28 22:32, 10-29 05:18, 11-18 00:14 | 05-04 06:44, 06-15 02:14 | 09-22 08:13, 11-30 10:40 | 01-21 09:49, 05-23 03:11 | 06-12 13:13, 10-29 20:53 | 01-05 01:42, 06-02 20:51 | 02-07 11:41, 09-05 01:55 |
| 2053 | 02-13 19:07, 03-07 15:24, 06-15 21:53, 07-10 07:56, 10-12 12:22, 11-01 17:55 | 12-09 00:10 | — | 02-19 11:18, 06-23 03:32 | 06-25 16:13, 11-11 09:27 | 01-09 02:07, 06-08 02:14 | 02-09 00:37, 09-07 15:27 |
| 2054 | 01-28 12:09, 02-18 20:42, 05-28 02:57, 06-20 21:31, 09-25 10:58, 10-16 10:14 | 01-19 11:30 | 11-08 22:22 | 03-22 14:56, 07-24 06:13 | 07-09 01:15, 11-24 02:57 | 01-14 00:30, 06-13 05:29 | 02-11 11:33, 09-10 01:55 |
| 2055 | 01-12 11:25, 02-02 07:05, 05-08 22:32, 05-31 22:58, 09-08 01:33, 09-29 23:43, 12-27 13:26 | 07-11 19:22, 08-25 03:51 | 01-23 08:09 | 04-24 22:15, 08-25 08:32 | 07-22 16:33, 12-06 23:02 | 01-19 00:36, 06-18 10:47 | 02-13 23:02, 09-12 14:33 |
| 2056 | 01-16 20:58, 04-18 16:47, 05-11 07:03, 08-20 09:42, 09-12 08:23, 12-10 15:17, 12-30 13:13 | — | 12-15 21:11 | 05-29 23:40, 09-27 10:33 | 08-04 10:50, 12-19 00:23 | 01-23 21:57, 06-22 13:13 | 02-16 09:22, 09-14 01:35 |
| 2057 | 03-30 23:26, 04-22 11:21, 08-02 12:45, 08-26 09:27, 11-24 14:26, 12-14 06:51 | 02-18 08:25, 04-01 03:11 | 03-05 01:54 | 07-06 21:10, 11-02 13:53 | 08-18 08:16 | 01-27 21:23, 06-27 17:14 | 02-17 18:49, 09-16 13:57 |
| 2058 | 03-13 02:33, 04-04 11:37, 07-15 11:13, 08-08 22:59, 11-08 08:40, 11-28 01:01 | 09-22 07:26, 11-01 21:19 | — | 08-14 00:33, 12-09 20:17 | 01-01 06:33, 09-01 09:26 | 02-01 18:22, 07-02 18:43 | 02-20 05:14, 09-19 00:53 |
| 2059 | 02-24 00:42, 03-18 02:35, 06-27 04:50, 07-21 19:58, 10-22 20:09, 11-11 18:58 | — | 01-19 07:39, 04-10 16:25 | 09-19 16:35 | 01-14 16:41, 09-15 13:57 | 02-06 16:37, 07-07 21:24 | 02-22 15:31, 09-21 13:20 |
| 2060 | 02-07 12:25, 02-29 03:38, 06-07 15:46, 07-01 20:15, 10-04 23:49, 10-25 12:06 | 05-01 23:13, 06-12 16:06 | — | 01-15 12:05, 10-23 09:51 | 01-28 07:56, 09-28 21:18 | 02-11 13:05, 07-11 22:27 | 02-25 03:42, 09-23 01:45 |
| 2061 | 01-21 08:41, 02-11 11:32, 05-19 16:53, 06-12 02:42, 09-17 19:11, 10-09 03:22 | 12-06 14:16 | 02-23 07:07, 05-15 06:52 | 02-18 23:49, 11-25 04:42 | 02-10 03:37, 10-13 07:41 | 02-15 10:11, 07-17 00:12 | 02-26 13:44, 09-25 14:18 |
| 2062 | 01-05 09:25, 01-25 23:50, 04-30 09:58, 05-23 05:14, 08-31 06:48, 09-22 15:14, 12-20 11:33 | 01-16 22:51 | — | 03-25 00:34, 12-26 08:06 | 02-24 03:44, 10-27 19:40 | 02-20 05:48, 07-22 01:12 | 03-01 03:06, 09-28 03:42 |
| 2063 | 01-09 14:53, 04-11 07:45, 05-03 20:52, 08-13 12:09, 09-05 21:10, 12-04 12:32, 12-24 07:41 | 07-09 13:16, 08-22 21:24 | 04-08 20:11, 06-23 17:55 | 04-26 18:52 | 03-10 08:17, 11-11 06:50 | 02-25 01:09, 07-27 01:47 | 03-03 15:02, 09-30 14:09 |
| 2064 | 03-22 23:10, 04-14 09:53, 07-25 13:09, 08-18 17:43, 11-17 09:56, 12-07 01:28 | — | — | 01-25 10:07, 05-27 08:28 | 03-23 18:48, 11-24 13:04 | 02-29 19:57, 07-31 02:09 | 03-05 03:05, 10-02 03:10 |
| 2065 | 03-05 10:57, 03-27 17:15, 07-07 10:10, 08-01 00:32, 11-01 01:41, 11-20 19:42 | 02-15 22:43, 03-29 19:03 | 06-14 01:47, 08-15 22:32 | 02-23 14:41, 06-27 08:54 | 04-07 08:31, 12-08 12:37 | 03-05 14:00, 08-05 00:53 | 03-07 14:37, 10-04 13:51 |
| 2066 | 02-16 15:22, 03-10 13:17, 06-19 01:19, 07-13 13:11, 10-15 09:53, 11-04 13:33 | 09-19 17:46, 10-30 11:40 | — | 03-26 22:52, 07-28 11:03 | 04-21 22:13, 12-22 04:21 | 03-10 07:50, 08-09 23:43 | 03-10 01:01, 10-07 01:10 |
| 2067 | 01-31 07:13, 02-21 17:31, 05-31 07:52, 06-24 05:31, 09-28 09:45, 10-19 06:07 | — | 08-31 04:58, 11-04 08:49 | 04-29 17:02, 08-29 20:14 | 05-06 08:08 | 03-15 00:50, 08-14 20:46 | 03-12 12:20, 10-09 11:02 |
| 2068 | 01-15 05:51, 02-05 03:16, 05-11 04:56, 06-03 07:35, 09-10 01:39, 10-01 20:04, 12-29 07:39 | 04-29 15:02, 06-10 05:45 | — | 06-04 02:53, 10-02 06:05 | 01-04 12:19, 05-19 12:00 | 03-18 17:50, 08-18 18:09 | 03-13 22:30, 10-10 22:38 |
| 2069 | 01-18 16:51, 04-21 22:31, 05-14 13:43, 08-23 10:45, 09-15 05:35, 12-13 09:37 | 12-04 04:14 | 10-22 23:52 | 07-12 08:19, 11-07 19:29 | 01-16 09:08, 06-02 08:57 | 03-23 09:40, 08-23 13:40 | 03-16 10:02, 10-13 10:21 |
| 2070 | 01-02 08:53, 04-03 02:23, 04-25 14:46, 08-05 14:15, 08-29 08:03, 11-27 09:15, 12-17 02:20 | 01-14 09:51 | 01-04 10:15 | 08-19 07:49, 12-15 01:05 | 01-28 20:23, 06-15 21:02 | 03-28 01:39, 08-28 09:48 | 03-18 19:48, 10-15 22:10 |
| 2071 | 03-16 02:26, 04-07 12:04, 07-18 13:07, 08-11 23:35, 11-11 04:21, 11-30 20:24 | 07-07 07:43, 08-20 15:35 | 12-02 20:12 | 09-24 17:24 | 02-09 23:52, 06-28 23:31 | 04-01 15:59, 09-02 03:19 | 03-21 08:49, 10-18 11:30 |
| 2072 | 02-26 22:10, 03-20 01:10, 06-29 07:42, 07-23 23:10, 10-24 17:03, 11-13 14:26 | — | 02-18 17:23 | 01-20 16:13, 10-28 04:21 | 02-21 20:42, 07-10 18:03 | 04-05 07:27, 09-05 22:06 | 03-22 20:22, 10-19 22:46 |
| 2073 | 02-09 08:11, 03-03 01:06, 06-10 20:04, 07-05 02:36, 10-07 22:03, 10-28 07:48 | 02-13 12:56, 03-27 11:10 | — | 02-23 21:41, 11-29 15:34 | 03-04 15:33, 07-23 03:37 | 04-09 20:28, 09-10 13:27 | 03-25 08:33, 10-22 12:25 |
| 2074 | 01-24 03:22, 02-14 08:14, 05-22 22:29, 06-15 11:30, 09-20 18:35, 10-11 23:29 | 09-17 04:00, 10-28 01:56 | 01-06 00:59, 03-27 18:53 | 03-29 17:27, 12-30 13:41 | 03-16 07:09, 08-04 05:16 | 04-14 11:36, 09-15 06:34 | 03-27 20:45, 10-24 23:30 |
| 2075 | 01-08 03:37, 01-28 19:55, 05-03 16:15, 05-26 13:25, 09-03 07:07, 09-25 11:56, 12-23 05:44 | — | — | 05-01 05:46 | 03-27 21:56, 08-16 05:06 | 04-18 23:36, 09-19 20:13 | 03-30 07:50, 10-27 11:14 |
| 2076 | 01-12 10:33, 04-13 12:35, 05-06 02:00, 08-15 13:19, 09-07 18:50, 12-06 07:05, 12-26 03:08 | 04-27 06:14, 06-07 18:32 | 02-09 18:43, 05-01 07:33 | 01-29 15:32, 05-31 17:32 | 04-07 15:18, 08-27 01:23 | 04-22 13:55, 09-23 12:21 | 03-31 20:10, 10-28 21:09 |
| 2077 | 03-26 00:50, 04-17 11:55, 07-28 15:03, 08-21 16:57, 11-20 05:12, 12-09 20:56 | 12-01 18:38 | — | 02-27 20:21, 07-01 14:56 | 04-19 12:13, 09-07 20:20 | 04-27 01:27, 09-28 00:33 | 04-03 06:44, 10-31 08:33 |
| 2078 | 03-08 09:38, 03-30 17:00, 07-10 12:36, 08-04 02:13, 11-03 21:50, 11-23 15:11 | 01-11 21:01 | 03-20 19:39, 06-07 12:01 | 03-31 13:23, 08-01 21:56 | 05-01 14:19, 09-19 15:17 | 05-01 14:20, 10-02 15:31 | 04-05 18:29, 11-02 19:14 |
| 2079 | 02-19 11:57, 03-13 11:21, 06-22 04:29, 07-16 17:59, 10-18 07:15, 11-07 09:10 | 07-05 02:04, 08-18 09:54 | — | 05-04 15:54, 09-03 11:45 | 05-13 19:35, 10-01 12:30 | 05-06 01:06, 10-07 02:54 | 04-08 04:44, 11-05 06:03 |
| 2080 | 02-03 02:29, 02-24 14:29, 06-02 12:38, 06-26 13:03, 09-30 08:26, 10-21 01:54 | — | 05-15 00:45, 07-22 16:34 | 06-09 11:59, 10-07 08:07 | 05-25 07:53, 10-12 14:51 | 05-09 12:49, 10-10 16:11 | 04-09 18:12, 11-06 18:38 |
| 2081 | 01-17 00:20, 02-06 23:34, 05-14 11:15, 06-06 16:15, 09-13 01:36, 10-04 16:17 | 02-11 03:02, 03-25 03:20 | — | 07-17 17:44, 11-13 00:36 | 06-07 03:42, 10-24 18:56 | 05-13 22:25, 10-15 02:38 | 04-12 05:55, 11-09 05:42 |
| 2082 | 01-01 01:48, 01-21 12:45, 04-25 04:20, 05-17 20:50, 08-26 11:32, 09-18 02:38, 12-16 03:51 | 09-14 14:05, 10-25 15:59 | 08-03 16:04, 10-03 14:20 | 08-24 12:12, 12-20 06:51 | 06-20 04:25, 11-06 04:04 | 05-18 08:45, 10-19 14:08 | 04-14 17:59, 11-11 19:45 |
| 2083 | 01-05 04:32, 04-06 05:49, 04-28 18:34, 08-08 15:33, 09-01 06:24, 11-30 03:58, 12-19 21:47 | — | — | 09-29 15:52 | 07-03 11:01, 11-18 18:20 | 05-22 17:10, 10-23 23:16 | 04-17 06:57, 11-14 07:01 |
| 2084 | 03-18 02:53, 04-09 12:54, 07-20 15:05, 08-13 23:48, 11-12 23:58, 12-02 15:48 | 04-24 21:36, 06-05 07:19 | 10-04 02:17, 12-13 23:31 | 01-25 16:15, 11-01 17:29 | 07-15 22:33, 11-30 12:42 | 05-26 02:48, 10-27 09:09 | 04-18 19:04, 11-15 19:25 |
| 2085 | 02-28 19:58, 03-23 00:03, 07-02 10:36, 07-27 01:55, 10-27 13:51, 11-16 09:55 | 11-29 09:07 | — | 02-28 15:16, 12-04 00:15 | 07-29 12:55, 12-13 13:12 | 05-30 10:19, 10-31 16:40 | 04-21 07:59, 11-18 06:32 |
| 2086 | 02-12 04:07, 03-05 22:47, 06-14 00:03, 07-08 08:40, 10-10 20:03, 10-31 03:30 | 01-09 08:27 | 11-18 00:04 | 04-03 06:26 | 08-12 08:21, 12-26 17:11 | 06-03 19:52, 11-05 01:03 | 04-23 18:55, 11-20 18:11 |
| 2087 | 01-26 22:07, 02-17 04:56, 05-26 03:49, 06-18 20:09, 09-23 17:42, 10-14 19:30 | 07-02 20:27, 08-16 04:18 | 02-02 08:16 | 01-03 18:10, 05-05 14:41 | 08-26 08:42 | 06-08 02:50, 11-09 07:27 | 04-26 07:26, 11-23 04:25 |
| 2088 | 01-10 21:50, 01-31 15:58, 05-05 22:32, 05-28 21:40, 09-05 07:16, 09-27 08:29, 12-24 23:55 | — | 12-23 17:17 | 02-02 19:01, 06-04 23:50 | 01-08 23:53, 09-08 12:49 | 06-11 12:29, 11-12 14:34 | 04-27 18:32, 11-24 14:26 |
| 2089 | 01-14 06:13, 04-16 17:44, 05-09 07:33, 08-18 14:31, 09-10 16:19, 12-09 01:35, 12-28 22:40 | 02-08 16:50, 03-22 19:13 | 03-13 12:50 | 03-04 05:29, 07-05 23:14 | 01-21 11:54, 09-22 18:42 | 06-15 19:19, 11-16 20:17 | 04-30 07:56, 11-27 02:23 |
| 2090 | 03-29 02:57, 04-20 14:30, 07-31 16:55, 08-24 15:59, 11-23 00:20, 12-12 16:27 | 09-12 00:44, 10-23 06:30 | — | 04-05 03:45, 08-06 07:57 | 02-04 05:54, 10-07 03:35 | 06-20 04:45, 11-21 02:17 | 05-02 19:34, 11-29 12:37 |
| 2091 | 03-11 08:48, 04-02 17:08, 07-13 14:49, 08-07 03:34, 11-06 17:51, 11-26 10:42 | — | 01-27 00:36, 04-18 13:37 | 05-09 17:17, 09-08 07:11 | 02-18 04:38, 10-21 14:46 | 06-24 11:39, 11-25 07:45 | 05-05 08:19, 12-02 01:46 |
| 2092 | 02-22 08:52, 03-15 09:34, 06-24 07:33, 07-18 22:11, 10-20 04:25, 11-09 04:43 | 04-22 13:04, 06-02 20:29 | — | 06-14 17:47, 10-12 08:30 | 03-03 08:13, 11-04 02:33 | 06-27 21:05, 11-28 13:13 | 05-06 22:00, 12-03 12:13 |
| 2093 | 02-04 21:53, 02-26 11:32, 06-05 17:15, 06-29 20:06, 10-03 06:56, 10-23 21:36 | 11-26 23:45 | 03-04 03:03, 05-23 12:19 | 07-23 00:40, 11-18 05:54 | 03-17 16:39, 11-18 11:53 | 07-02 03:55, 12-02 18:10 | 05-09 10:40, 12-06 00:39 |
| 2094 | 01-19 18:52, 02-09 19:59, 05-17 17:21, 06-10 01:04, 09-16 01:20, 10-07 12:26 | 01-06 20:04 | — | 08-29 15:23, 12-25 09:31 | 04-01 04:25, 12-02 16:25 | 07-06 13:16, 12-06 23:46 | 05-11 23:49, 12-08 11:56 |
| 2095 | 01-03 19:55, 01-24 08:44, 04-28 10:19, 05-21 04:25, 08-29 12:09, 09-20 23:34, 12-18 22:03 | 06-30 14:28, 08-13 22:22 | 04-21 03:50, 07-03 19:40 | 10-04 10:21 | 04-15 17:17, 12-16 13:55 | 07-10 19:57, 12-11 03:58 | 05-14 11:07, 12-10 23:42 |
| 2096 | 01-08 00:12, 04-08 09:43, 04-30 22:48, 08-10 16:49, 09-03 04:33, 12-01 22:39, 12-21 17:15 | — | — | 01-30 13:24, 11-06 08:10 | 04-29 04:49, 12-29 02:18 | 07-14 05:09, 12-14 09:46 | 05-15 23:41, 12-12 09:51 |
| 2097 | 03-21 03:47, 04-12 14:08, 07-23 17:07, 08-16 23:40, 11-15 19:29, 12-05 11:12 | 02-06 06:25, 03-20 10:27 | 07-02 17:29, 09-01 08:21 | 03-05 09:03, 12-08 07:45 | 05-13 12:56 | 07-18 12:11, 12-18 13:33 | 05-18 10:40, 12-14 19:37 |
| 2098 | 03-03 18:03, 03-25 23:15, 07-05 13:22, 07-30 04:18, 10-30 10:26, 11-19 05:24 | 09-09 12:20, 10-20 21:55 | — | 04-07 18:38 | 01-11 02:43, 05-27 15:41 | 07-22 21:08, 12-22 19:06 | 05-20 23:23, 12-17 07:23 |
| 2099 | 02-15 00:13, 03-08 20:34, 06-17 03:40, 07-11 14:16, 10-13 17:46, 11-02 23:08 | — | 09-13 16:29, 11-20 03:16 | 01-08 00:19, 05-10 01:19 | 01-23 18:58, 06-10 08:32 | 07-27 05:07, 12-26 23:25 | 05-23 10:02, 12-19 17:03 |
| 2100 | 01-29 17:00, 02-20 01:42, 05-29 08:53, 06-22 04:21, 09-26 16:37, 10-17 15:26 | 04-21 04:52, 06-01 09:56 | — | 02-07 01:07, 06-10 08:15 | 02-05 03:53, 06-23 14:36 | 07-31 14:24, 12-31 04:18 | 05-25 23:01, 12-22 05:17 |
| 2150 | 03-15 14:01, 04-06 23:04, 07-17 22:40, 08-11 10:08, 11-10 18:38, 11-30 11:16 | — | 12-06 00:57 | 04-29 19:08, 08-29 22:38 | 02-20 18:15, 10-24 06:26 | 03-11 21:18, 08-11 13:23 | 04-07 18:08, 09-15 00:23 |
| 2200 | 01-08 23:31, 01-29 14:46, 05-04 05:18, 05-27 02:34, 09-04 00:20, 09-26 06:54, 12-24 01:36 | — | 01-04 10:59, 03-25 20:13 | 08-03 12:41, 11-29 12:13 | 06-25 00:51, 11-10 22:15 | 03-04 02:01, 10-09 20:53 | 01-03 02:59, 07-31 22:06 |
| 2250 | 02-21 12:03, 03-15 10:13, 06-24 00:20, 07-18 14:02, 10-20 07:16, 11-09 10:24 | 07-27 15:03, 09-09 17:16 | — | 01-25 15:59, 11-03 00:26 | 03-11 14:43, 07-30 07:20 | 05-21 11:57, 10-22 18:09 | 04-25 01:01, 11-21 23:29 |
| 2300 | 01-08 09:58, 04-09 09:34, 05-01 22:38, 08-11 19:33, 09-04 10:40, 12-03 09:13, 12-23 03:42 | 02-21 10:27, 04-04 04:06 | 04-20 06:02, 07-03 19:57 | 04-22 18:55 | 04-02 17:35, 12-04 11:24 | 05-18 21:12, 12-25 18:26 | 03-08 21:39, 08-15 21:50 |
| 2350 | 01-31 08:21, 02-21 14:24, 05-30 10:55, 06-23 05:27, 09-28 04:36, 10-19 06:48 | — | — | 03-10 05:40, 07-11 23:43 | 08-02 03:14, 12-17 06:23 | 07-27 10:23, 12-27 10:49 | 06-30 04:09, 12-05 20:24 |
| 2400 | 03-16 01:03, 04-07 08:33, 07-18 05:00, 08-11 17:47, 11-11 09:06, 12-01 03:17 | 11-10 05:38, 12-20 08:14 | 10-18 18:39, 12-29 13:26 | 06-04 10:14, 10-02 19:36 | 04-12 20:34, 09-01 03:14 | 03-06 03:34, 08-05 06:38 | 03-24 10:23, 10-21 10:57 |
| 2450 | 01-09 15:21, 01-30 04:38, 05-04 07:49, 05-27 05:08, 09-04 10:37, 09-26 20:36, 12-24 17:21 | 06-02 09:55, 07-15 18:25 | 02-08 15:19 | 09-09 08:08 | 05-11 22:41 | 02-26 12:33, 10-03 22:09 | 02-06 15:07, 07-15 14:54 |
| 2500 | 02-22 02:07, 03-15 21:42, 06-24 04:14, 07-18 17:29, 10-20 20:35, 11-10 02:25 | 02-04 17:20 | — | 03-01 19:58, 12-05 17:02 | 01-08 18:11, 09-08 14:48 | 05-16 10:04, 10-17 14:40 | 05-28 08:03, 11-04 00:25 |
| 2550 | 01-09 00:55, 04-09 16:32, 05-02 05:26, 08-12 03:46, 09-04 21:37, 12-04 00:29, 12-23 19:16 | — | 02-27 04:48, 05-19 12:29 | 01-22 12:06, 05-25 01:18 | 05-16 21:52, 10-04 19:38 | 05-12 01:39, 12-18 23:25 | 02-22 00:06, 09-20 16:12 |
| 2600 | 01-31 23:51, 02-22 03:16, 05-30 12:50, 06-23 06:26, 09-28 16:26, 10-19 22:02 | 09-09 14:56, 10-21 09:29 | — | 04-11 04:38, 08-12 10:53 | 02-02 10:28, 06-19 20:00 | 07-22 11:27, 12-22 20:30 | 01-08 04:00, 06-14 19:24 |
| 2650 | 03-17 12:37, 04-08 18:20, 07-19 10:59, 08-13 00:57, 11-12 23:30, 12-02 19:21 | 04-07 05:49, 05-18 01:27 | 08-06 14:42, 10-06 04:00 | 07-12 23:18, 11-08 18:39 | 02-15 12:27, 10-18 10:48 | 02-28 23:33, 07-30 16:38 | 04-27 03:38, 10-04 08:19 |
| 2700 | 01-11 07:14, 01-31 18:41, 05-05 10:46, 05-28 08:11, 09-05 20:38, 09-28 10:05, 12-26 09:06 | — | — | 01-05 17:26, 10-15 21:01 | 06-21 11:11, 11-08 00:46 | 02-22 06:02, 09-29 07:52 | 01-22 11:10, 08-20 13:19 |
| 2750 | 02-23 16:27, 03-17 09:20, 06-25 07:43, 07-19 20:28, 10-22 09:44, 11-11 18:23 | 12-25 04:26 | 12-21 16:55 | 04-05 17:20 | 03-08 13:29, 07-26 08:06 | 05-12 03:44, 10-13 05:03 | 05-14 17:07, 12-11 13:00 |
| 2800 | 01-10 16:00, 04-10 00:07, 05-02 12:30, 08-12 11:44, 09-05 08:12, 12-04 15:42, 12-24 10:56 | 07-13 12:46, 08-26 23:48 | 01-19 14:23, 04-09 15:39 | 02-22 11:50, 06-25 01:20 | 03-26 16:42, 11-27 14:48 | 05-05 16:09, 12-12 16:50 | 03-26 22:30, 09-03 00:48 |
| 2850 | 02-01 15:27, 02-22 16:19, 05-30 14:45, 06-23 07:33, 09-29 04:07, 10-20 13:11 | 02-06 00:41, 03-20 05:56 | — | 05-14 21:00, 09-13 19:18 | 07-28 13:04, 12-13 10:22 | 07-17 15:50, 12-18 06:50 | 07-18 22:14, 12-24 06:50 |
| 2900 | 03-18 00:36, 04-09 04:17, 07-19 16:34, 08-13 07:39, 11-13 13:47, 12-03 11:28 | — | 05-07 07:59, 07-19 07:38 | 08-18 17:37, 12-14 16:37 | 04-10 21:48, 08-29 18:19 | 02-22 22:13, 07-24 06:14 | 04-12 18:41, 11-09 21:58 |
| 2950 | 01-11 23:06, 02-01 08:53, 05-05 14:12, 05-28 11:38, 09-06 06:25, 09-28 23:16, 12-27 00:52 | 10-25 23:36, 12-05 00:30 | — | 02-09 21:43, 11-18 04:13 | 05-07 15:14 | 02-17 06:20, 09-23 19:49 | 02-25 11:12, 08-03 21:03 |

</details>

## Reproduction and provenance

The [probe folder](../23-probes/D/) contains the serial downloader, C++ search,
parser and table generator. From the repository root at
`21337aac4d523573d39427ce4d64e463f5de81be` (library 3.3.0), with Python 3.12,
requests 2.32.5, lxml 6.1.1 and Apple clang 21, run

```sh
P=_analysis/23-probes/D
D="$TMPDIR/p23/D"  # Set TMPDIR to the same scratch root as in fetch.py.
python3 -B "$P/fetch.py"
bash -c '. tests/sources.sh; clang++ -std=c++17 -O2 -Isrc $MDC_SRCS "$1/events.cpp" -o "$2/events"' _ "$P" "$D"
python3 -B "$P/tables.py"
```

The downloader spaces requests at least 1.05 seconds apart, reuses cached bodies,
and records the URL, UTC timestamp, status, byte count and SHA-256 per response.
The final command runs offline. It produces `TT.tsv`, `UT.tsv` and `pluto.tsv` with every matched
instant and the Markdown tables under `$D`. The two [example requests](#reading-the-forms-and-clocks)
specify the exact yearly URLs. Replace only `year=2026` with the signed decimal year
in each row. SHA-256 covers the response body bytes before character decoding.
Series digests concatenate those bytes in increasing numeric year order without separators.

| Long-term series | Fetched (UTC) | Files | Bytes | SHA-256 of concatenation |
|:---|:---|---:|---:|:---|
| TT | 2026-12-17 | 296 | 7,163,917 | 3ab3e3c305bea9d494dbf2dfa5d6260ff171ff92387ef5521fc9189dd4d64b07 |
| UT | 2026-12-17 | 296 | 7,164,620 | e9e2b137f84628a1576e10fd933862e5d23f741007d1c5c2bf825dac0aa10f53 |

<details>
<summary>Glossaries, form checks and Pluto responses</summary>

| Page | Fetched (UTC) | Bytes | SHA-256 |
|:---|:---|---:|:---|
| [glossary](https://eco.mtk.nao.ac.jp/koyomi/faq/phenomena.html.en) | 2026-12-17 | 6449 | 0c819bab52dcf45e991e7b87d87b624b0bfb6c2919117fb500a426bd56d2fd70 |
| [phenomena-ja](https://eco.mtk.nao.ac.jp/koyomi/faq/phenomena.html) | 2026-12-17 | 7581 | 6c52c4625458ad67d9dc3b95834525da3b49bc7f13c7503aa8d892efb6db7e4a |
| [moon](https://eco.mtk.nao.ac.jp/koyomi/faq/moon.html.en) | 2026-12-17 | 2318 | fa1816399e71e503d0c1370392324ba221005d19ac9a5588adb929b3b146a769 |
| [time](https://eco.mtk.nao.ac.jp/koyomi/faq/time.html.en) | 2026-12-17 | 2180 | 22bde08f105b6cba6cf0a8a4bf871c00ee6ba459768a1a2d0b2087e01738a8d2 |
| [fy2026](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_fy_en.cgi?year=2026) | 2026-12-17 | 18548 | 408e6c4db67659e599ec496471aa54003cc2a8080995884c320e0161eaca72a5 |
| [py2026](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_py_en.cgi?year=2026) | 2026-12-17 | 15136 | 81f3d71f14f7d48a3a7e333bb4951c7ccb9ec04b8609350404663e585851cfee |
| [standard](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2026) | 2026-12-17 | 18225 | 44205f8e2a9bcbb3381c114ec2da491e41b5729e5e5cc916fb695e5a689982df |
| [pluto2009](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2009&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12276 | 19113dfbe7e7fe5ac48edc75617e0f73e4f460837815c50ab411a4aa6cbf5ab7 |
| [pluto2010](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2010&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12276 | 229328acf4db4041f21f067eb090925f94aa7c0c98f1c1b98b151420981f2ec3 |
| [pluto2011](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2011&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12276 | 3756043a7aa08584ae491251c59fd771ac7da11d3c08c8e644838527419289a2 |
| [pluto2012](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2012&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12276 | c4d745caaee469f97baddac4958a375e50a39588242bc3802f191794e3ad727f |
| [pluto2013](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2013&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12147 | 71fcb01ba009bff45836c8f582ea10723015f215b1af7e53220e46e553a02371 |
| [pluto2014](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2014&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12276 | dec806a0c2f8d75fb521c6fa0262b771b628e5fcbd6447162dfc9d9dfa3a7365 |
| [pluto2015](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2015&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12276 | b7390543dd7cf064b8abd6afc0678fe55ff0abdcb0f0afefa6469ef756544980 |
| [pluto2016](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2016&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12276 | 00b707ff4ad701baf6a05f00bee3f2767127016358de5fa1dff437cee205403d |
| [pluto2017](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2017&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12276 | 742212c81964bfaf426606a9473e96e33def6603ecc2bce48c1ad7041501cc84 |
| [pluto2018](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2018&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12276 | a895d0f7080d513e0d2449ea971f89305f3668599288b4cebe6f7a6abf5daf5c |
| [pluto2019](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2019&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12276 | 8964b17464204607a1a55eb91f04e252fb325fc500d5c5ec09587da7b13672d5 |
| [pluto2020](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2020&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12276 | d6dbe649645dcd99f2aea64d2f7af677ce3046d77ed1a74c4a3c84d6006e3916 |
| [pluto2021](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2021&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12276 | eb6587a18088593c40f53db77667fceec04997519fff96828e7c80f08ac755c8 |
| [pluto2022](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2022&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12276 | 3deeeee0a989dff437a8805a42a94d7229ec9b36bbf23c668f169bc3c8d999f0 |
| [pluto2023](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2023&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12276 | 0a3c2bdc0b71a594a983f43b41ab1e96403f28937ce72b25895e675f1a17419f |
| [pluto2024](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2024&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12276 | 35d54010c9f355aea44ce558b63b85b98e70af9b389e166b199c139618d0a261 |
| [pluto2025](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2025&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12276 | 0aeb2a9dde92c95cafb79d96c90146ff381afa958cbfc6f6e600ac46cdcced50 |
| [pluto2026](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2026&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12276 | a318887833f97b7bbc19bf1be5913282481e9c71a80d4fd40ebd8ced000b125e |
| [pluto2027](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2027&lst=0&coord=1&body=15&phenom=0&phenom=2) | 2026-12-17 | 12276 | 654686b2259bb569c6a4a78f8238bbb6af800986036d0ffcce86f0a35850e259 |

</details>

<details>
<summary>Byte counts and SHA-256 for each yearly TT and UT response</summary>

| Year | TT bytes | TT SHA-256 | UT bytes | UT SHA-256 |
|---:|---:|:---|---:|:---|
| -2000 | 23905 | 58bbd6a9819f5e30e58b9442ddd184fae8f4d4770717d57c1ec9e31e93919264 | 23909 | 1ad01e333d27cb23eaee7c6e10af514afb5484fb6f074e496764710b62382614 |
| -1950 | 24442 | eb13854eda257f4bd719c913b6c6d48945a1c82950f4e0e892232745bfd6fb2b | 24446 | 9dbe9febc225cfcb4fd62e8a9162ec87586bea84f31aa7b4d6a9ff29d0aa2567 |
| -1900 | 24431 | 899a08a89132cc1306244a6e773725d423d953b21d3de68763a82e20037217fc | 24435 | 4dfc229e1a26a964e3d1cc10dcd6b5d0aebe45acf16e992791c65dc5fe7fbdaf |
| -1850 | 23897 | 592cd4325f2e85366d45224df79364279084591a4591ff5a1907e91de29c1d0e | 23901 | 2f66f7b0187b80839a653914b4a52f03c973b4bb0fcc7e56d7483760c3809c1b |
| -1800 | 24577 | 88ddfb267bf38c797058cce85ba6e356a2678156cc4fefcec926c5b89bf6434c | 24712 | fb230d090774a554827f484af97858bb808f3300cf094f49eead9716b8ff8ae3 |
| -1750 | 24373 | b6cc165c0367084d6e68812ee78deed9bf801519b9aa7ddf37bb9db02145e677 | 24246 | 079b6a10ba00dadaa6243d285a7908c17b1b1f50cbbcd3df8ccba065206e2644 |
| -1700 | 24366 | b7c83cae3b5cf77d8f51bdf6701598c29c61afb88238fe7f94a33601964e7624 | 24370 | 64e01df490187c95e7c148b3e7d9e60db72416e54b8e342be4a5a614619cc5c2 |
| -1650 | 24056 | db405251d64c080c690edb735c28926484302694194729dc133aa777ac2f2523 | 24060 | 63fec522895c7c09eb643389f3f51003672fcc535bb8dc7b5a754bb0655df805 |
| -1600 | 24057 | 031764d25c3b0c41cb88145c7882fb1c8bd655ce264a226ea283cc4345cb6e7f | 24061 | 63e002288b23f2f3940ba3722b1bb08400a8fe56a4a1caf1222329759e59e6c8 |
| -1550 | 24732 | 7bfe84544856e13d41af695626ad8beb1c2a70995a90db87f1a8b452565b47cc | 24736 | 77a51cb402aabdb1426f34333e1f125bbee24e48fcbef389816a5fe0a37d3b6e |
| -1500 | 24293 | 9016e334304de9055410b0875bfe432ad6b50ee09c660af4e9d9d4c94389dc7c | 24297 | 526549667658ea4009531a7d10713b79ea0468bbc37480c088e78f214731acbc |
| -1450 | 24256 | 54cdf4d210813a752e476e561a9bcb379ad38e04950d0f051e8963901896f2af | 24260 | fe0a6d540a67d78f6699d6eabf3b3acff9b266d8789a6170e3aea0776d423dd3 |
| -1400 | 24366 | 3a3364993ce9053e81c44df7658435800abb34664fe633b7ea23cb128f727b54 | 24239 | 33cd1bec3df4ec94f27dfff93419ae7ef443333746604381f1bbd175312ca586 |
| -1350 | 24468 | 9e3146330c5cdc976bf3aacf9e9ac519262a1a8371d003d2a73843b9355ae989 | 24472 | 1a45a4cf894b20817b3e960ac1d9592d55abc61f36fae0388a45244e8bfdb83b |
| -1300 | 24262 | a65741ec61cfada752dd3852867faf0c85af71a1a5ee48c88f7d3e8466093ca5 | 24266 | f1c5c6469932311a021fc5642cf4cd5e03c30c0b7f1afb4225d87d77a602550f |
| -1250 | 24001 | 5d04374642d6478e8fef82451aecdca81e9bf6e9dfb9ed03cf20493996190fa0 | 24005 | 5b676b07c7abd732ed7ec49a23f1d0b3a8bd32aa8aee4a4494fee5bd9cf3479c |
| -1200 | 24659 | 1a096b7c5f0c9a63b7a459a24c17b129e407d0900be57514d03df853dda4e7e7 | 24663 | 95a5245d19ae0424739ae6f7763dc702bf3d4219b176f9961045a3f192fcf42b |
| -1150 | 24284 | d92fcc6e7b19a20df6d2c6bc0dc193bd1f6fdb2a3e0471b7be04fdef185e242a | 24288 | adaf8ace442390ae72887668103c2edc0e2683a76e4e857611777e5b29683dd7 |
| -1100 | 24135 | b0e572a32afeb8179340b79fd81e3eb0dc39a5b9c66585175251014f889c8d31 | 24139 | 3ca5fba81d4bc3c75e6de55bbcdd2010f5eed9f5da4baf917baaf8d53ad7004f |
| -1050 | 24851 | 7eb4994e31aa91ed99bedf41bc16bfc6ea364930fe9105d7b13e1a9479c03f51 | 24855 | 444c4ea18a5ba1407d77681596c10a81bd85652b67019ca2bc7f04afc7580d34 |
| -1000 | 24225 | 63ad253f5b6bcaab581181a0acd2e1fc46bae652d8c6e35e1ec767048c3315f3 | 24229 | e0771663968a77a44f73501a230ea850d013bc29f528a0ffd7977fd008565a90 |
| -950 | 24628 | 81feb7f46bde62ea229c367d5bf1130473f0c36cb4de20b9dc2143849653ee26 | 24632 | 2915698093027ae5209355c78ffee0c9a2927566a37ec6c4c051a5e86f8fbe14 |
| -900 | 23862 | 8f7db7b76d5c75424834d7dd6b760b7483cccbab29060e3bb31de4ad05794da5 | 23866 | db674a59554e9b81eb4b282f438f53151080431292ed00d9a1c713c07cefb612 |
| -850 | 24255 | e84563ee02cc7fd556f1441467d04dc736e34735e6278c9f735681d86c5f267d | 24259 | cdece0fbf119cb7ceeac367a495038d5a88d205ea2505764dc035f8a6e1f11eb |
| -800 | 24465 | 1728944f1208e1f893e23650cb853b56c2da3f39ec39748d74a970ad0a03913d | 24569 | e834685cee15efca4038c9573bacde33459d2ee7214c43247fae2220a7a759b2 |
| -750 | 24005 | 707c6ca46fdb4f5d78147c6f0c7c98480c14b311e4da916744dcc18ec6bf4880 | 24009 | 862f26b3387fd676647d1e43069311ba0f53c615af9536fd72bf04d7d8f85862 |
| -700 | 24466 | 3ddde9f4d6d0654b750c73709662fcb9cbaaea284ac451b835eea573a4457116 | 24470 | 77817183c5f5af4534af197b60d12711f81c750ec756f8189e5fc9124015d527 |
| -650 | 24045 | 5bef3cc3b1731ed82fa8f093bc6b48fa9ce6e8d2a70bf9f549355e0efb6feadb | 24049 | fa6b66b73b6756fc4fe047cf33495aded47541141bcaae1845fc09574c862d0d |
| -600 | 24536 | 19a520069e7bdb0908209ef3c18f99ab080953270ff9556e509e9f7560b62acd | 24410 | dd11322d118083f85a9f3abbc76be07a7b92d11dabaffa1210c7bd2135097bd7 |
| -550 | 23900 | a419c2c96f272f46419b5bec57f56214b7641c8b3036655d7feb9a4db0fef5e5 | 23904 | d99cee6973cf07a21a10338d51bbda6ef3c6105996184b3fcd45252c9bc8594a |
| -500 | 24383 | aab68a3a6beba0f730ae7db229d40e2b8eebbac439292865d5df5c6009219aaf | 24387 | 8aa56ea05868cf2cb755e6dc634784481e8a024076bcb7889475772cd47e98f9 |
| -450 | 24124 | 1771391fef671fcbbfb687af2a2ac9509301e87d37fb6b49e71e4154718480fd | 24128 | 9849623db193ed36ffebe2bfed24f5e993c6300f8c766fde732810345aca7b6e |
| -400 | 24236 | 57f257e72b284a3b17136d154cebb0947aee8c84afb1fe56727434a005d41508 | 24240 | 9dc5207431c26da7878364c5d5fd31f535ff5e21dd5d990ed994713d0637b6a2 |
| -350 | 24328 | a5f719d1b21e0357c46f43d11db24495a38b16137acd94c673e002f66b4e9316 | 24332 | 7230b4fc0469df5e8d2e1df488d5354344339208852fa75f751ed41fab3ba581 |
| -300 | 24294 | 48ba39136cf474832f5e402e8f2841bf45ae9f3e38b3c09d6005556b4e449729 | 24298 | 62dbd1079931a4251e63576b02f9591269975d401e7486cfa1626217628ad6f0 |
| -250 | 24485 | ffbc19872cdae26aefded8734f79ede0f5ad9dbca216b1d86842a21127a19607 | 24489 | b53e67c6bcae2b804c472f1df1637b15e10103f610842b451903a870fee85512 |
| -200 | 24271 | a4a88cb5bdbb51096f4982fcb844db374ff32e462d16f40066e19f228a08b55d | 24275 | 89323ec7df5e7300e307ceb11a1c11ee4ae037150350888d801f7c2f1e9ea0d1 |
| -150 | 24091 | b07a075b172f3e4312c2d07d51f8639cfa072025c2f10536e1b1bc1e0aa8040f | 24095 | 443619150fbd983a5625a8a56734edc76acfdc258a723f9b8fec9fee66bc8bc5 |
| -100 | 24167 | 6091c5313c44ff870f6803ecf5be5288c15d51d198e768acc3b58b160667463a | 24171 | 8c2fd13bea43d4422c27992a7d2ff382c747b0f6a31479d735a36f203b8506c0 |
| -50 | 24038 | 261a9ad9eaaaf20b49152877b61ae328a9c8482587c0d392bf51b0ef4562fb8c | 24042 | bd6dce975801015ae442b9d89dd6c0c3552a7174a89e054630f8ec8f2a28aa9d |
| 0 | 24462 | 7c81aaf2cda41f5a87def71c913edd57fd46a21872e4e7fecd455bb523a0ca16 | 24466 | 3d16e102b3be548149de7e643071194fa3462f17de5cb186d59c486cae887609 |
| 50 | 24374 | 21c621c3c4eaebd480cdf9200495ea123e6913efeefa6bc7ebadb73a60ed37a2 | 24377 | 2ac4c15fc62267af53826c314478216910a56ad632b38a68a61d9f2027b498ba |
| 100 | 24032 | cd98db350833c71eb8570971028ca1d243dd11fcec3dd1f18620f278788db3af | 24035 | 7de4432eb639b4cc1e19fef109c826280e4be59aca5e1bd920ab74bfe2c02283 |
| 150 | 24157 | 2502ca165b9c06017b94a5307016b797faf8de5328199a78e08fa096c914015c | 24160 | d100787d0d33384d93ebc9aef4a44c21d56d11279f9b49962ce4f9359c1cd05e |
| 200 | 24107 | d3ae587468b6eb645ee341c2dd9b52d7d02d706cfd8d0d9f99494f165e671bdc | 24110 | 150629bc7f74e69d4f67ea714c56feb36cf72bff2e22fee42d5928ebde713bc9 |
| 250 | 24466 | 1c8372416e35bdd00b3f94395d1cd5377064f10f9c7aa7724dee1d8f6d1f153b | 24469 | d429c86a6a3d0af13302ff56641f8fdf34195a09d63c603e73bc1aa38abb35b2 |
| 300 | 24010 | 2495401f6efc12cafab5676dfe0e6af3cd68e4c3ba1e33a0a2dc5ea85932c3cc | 24013 | 63bb3d31d1e2a06f9a97c4b197d61be0f5769f0430f7a28972259d6c278e5eb9 |
| 350 | 24085 | a603b215dfaf7adb7c8b13b1e73b02bb136a034533835cb61b2fffcdf8f6aa00 | 24088 | 962d57a85e934c889accdd204e40afe322d46116ed273f98baa094ce7f8a110b |
| 400 | 24115 | aedd895737f3e4f7adfa3975647f4f05fe427e2ed6c39fde7ad8821c4448027e | 24118 | 99c3d00708d12661d05f90d76bad382dc6949dab5fa126123a3f9b92c81704c4 |
| 450 | 24275 | d2d21bc31349cef0ec216177797750533e09df8fd988ae2bc10e785fa4ac919c | 24278 | 0e6b16dc5a45903e0321b1e546d1cf0b3b646db57c91b908555108c1c03d48c2 |
| 500 | 24647 | 3b548fd7d1ff5f6ec317f10fb9e2ffc541fa22babe24d931e44a2c2e0ce053c4 | 24650 | dfd6e4ea6a3d7d4ddf81987556ca525652486ee0bf112a61f67651ed0d004fc2 |
| 550 | 23805 | 31f70d47979c3b992b1d0076e1e8c46ab8ec4178ddcf836537314994b6ae1012 | 23808 | 67d0b4104fc39dbf7041240d12643e6609a097a513af68c92c7a585847319b6a |
| 600 | 24196 | 3bcb02a3add0e923a298388890ddea8ae01c11478e02e42eeee5c3bc3611c501 | 24199 | 8e085e9b0a1ae6c50e87c630565feeed9ed728b98b650d73d507f67d6e3be411 |
| 650 | 24012 | 83607e1cf2814e9bb2ac9b95419b1650cc24b3a917372d27c3c14f42b0794ba3 | 24015 | 6f0664d5ef66ad56c9395eb69cc0235d13f86076bd6ba398c09e8f9cdba991df |
| 700 | 23964 | 9be4500053558d1e3ee3cfc70c8d5a9a5e1c78670e6579facdbef615173e0766 | 23967 | 1305d6a2eef5db263a453b8803c6175bdd2c331bbf26b44abaab410411cf0c61 |
| 750 | 24464 | 91270044b1899327e2f06987336d5174a1fb34b5f75f77f98fb993af7ab84018 | 24467 | 7ea3d575e735262f21be24e77b352b050ce46f0b9a1cf649032b7174599f80de |
| 800 | 23927 | 7a91d054a85e1713240ad3d81b2fe958fb822c6ff84e689c0e18ff88a5324acb | 23930 | 29b1fa829c286580f35dbd15d471fdc0a7c88c554950fbb9cdbdb73ac5064e4b |
| 850 | 24498 | ecf26822203e8e2cf91facce2b2a2e0286a43d4b20b5863e6594cad6967076da | 24501 | 0851415cb9bc4d24b4805475a94b2f3e259165faf52078fd4c332eb8f4ac6cfd |
| 900 | 23852 | 485b23da1b9c7705b15d1a424df17e565827240ccad7cb3b99955db0e7697723 | 23855 | baef68decb0c4e86c178cde23c7969a4a4323d036b7cec518a726e54eb3d2db8 |
| 950 | 24333 | 652abb118ad819eb54347f706a8acc078140e47846f29aaac5a71b64e4574568 | 24336 | dfa71dc2a041fe84d7b6059968339b47d369a38e151e77c5b0fa50064735a056 |
| 1000 | 24546 | 9889d9a030209b5884c6df0f29e849d1f41f9c26d2b5e71aee3e2b0d2ac4315f | 24549 | b2643ca632bf16f2953381dda46ae38f7aeeb85bf48e20c174a8603241067c43 |
| 1050 | 24039 | 26f1544448e3cc645a48ffadabefe804406bb2eefcab42542d926562a2e9bada | 24042 | 36a8c144368eb11e9d4829c5a869e531c8b0dbebd792801cac923b80c59e0c0d |
| 1100 | 24195 | 66d2dd19f6cab61966df2c19dda52f3279b30635bd27ebb56d5d59fc259ee371 | 24198 | 0f59ff418b59f01d7457ff22da472eee00cf0cf48e6b847ea602c816fb0c733f |
| 1150 | 23992 | 7707bcfe209ef9e430c21fce6a8fa038d5770cf8ed7ae6629ec85214e02d4b4f | 23995 | f94da3dd780d8107c5683f1b64a049f0be833fc165c6602679a243dc1582cc30 |
| 1200 | 24686 | 05c8064895cb3954d3b7da6cd048bf98315aca1eec7619c06fabbcc925abb80a | 24688 | 2e853365e39c58e919ba0e2c13077b33e7501f4afcd1c320a555085c43cfbff7 |
| 1250 | 24001 | bd8ab7dfbd18969a97d889237b292d0779f282e7f3d456368aa43a1aa0fb051f | 24003 | 2ce15f84a36817febdad4201ccdd799b87af38997df2b358179ea405b7212d97 |
| 1300 | 24018 | ffca2831bc107e08832ae95df6174c9cc7bed6b2824f2c4e925e3fe0e577b4bf | 24020 | ba01e3715b1aabefcf8cb373dc696bc2440c0f1ab9e2a75f73d54200706c62ec |
| 1350 | 24126 | e5650469912a3c2d1a56ed3689cb12802ce2770d0cce591e99d23e757f5e6f5d | 24128 | 819c285147e886ab2e3b718c9742b07a068b7870758ef2090968a2cdb4e799ac |
| 1400 | 24051 | b4082ffae000947bcf79eccf5859f3f695d1a922b8e0f0a0b1a8e70e96ffc422 | 24053 | 6197507896deb9b63c0b2674637a3ba487f41ae50b6b68263d886bde8f00116e |
| 1450 | 24316 | 30ac07993f2c18d9ead5f3905b842c8e24c2b65c2dc44803b273cecf5e87a41e | 24318 | 14312817990e52702306c7c436c89473451addc23de7531d2d4b6db0b3e79189 |
| 1500 | 24467 | 528d99d9db824c084972b76e90851f1dd68e807cac5df83ecf971c8099236271 | 24469 | 077776c02629cf9454568660e2aa0c1dff8d0a1a7aa6629dd44c0c4fdf4e50e1 |
| 1550 | 24275 | 0b59f2002bb8d7f2562e76a685fe7ec939adf23488a52e61e494e9736624ba08 | 24277 | 5bdfcf2ec56e9398e2d735170ab34d430d717fdba7b89fb3eec7fe245534a1c9 |
| 1600 | 24132 | 713ada1f3b2f18586258eebf6ca0fa4f3fa02d17013c7237eb0775000eb6a511 | 24134 | 19102e38f544e4641944949bde6c0267f3080169a40dcec28d94dc0c3e3f3a59 |
| 1650 | 23862 | 7f5aea4f91e4bca32090a7d96ee574483164c4c99f888388cbb5e098d8d07f94 | 23863 | 94fad8a71c0839dbc1f69cfa6d8113fbc71137d3b929f39a6130cfdecd2ac1a2 |
| 1700 | 24452 | 4216f925d2e31960955b597c9726a4a99b1c9707752b2ed1b51b2e85703b9d6c | 24453 | f854cbe8c5fc4789a0ff76db8781735503d2b794ffe3993a35c20d809edc36b3 |
| 1750 | 24096 | 6693e68b9d9a31451745803bccd940b033840025666ca6650e16ee4f8b9e41af | 24097 | f146de03e5deff6df22b43dd2d9a52ad5d950a915246cdfacb5316b8da018e64 |
| 1800 | 24158 | 4785f40a21ebfedc10fc24d86e699b3e1c758118c300bfe0dfd062f32cd1a573 | 24159 | e4e4ca4ab9af503cb9056b9fc1e80bb10f063c5c645984b7be92c8dbf8cd5927 |
| 1850 | 23999 | 2dbd048cd2e0d1d829fc0784b1206ed9f48696a3fd43c635c756c1bca892a42a | 23999 | d4ba2e3b658f1c3cc8ea02620e7654dd54ee5633717728da13cf9cd89817ca16 |
| 1900 | 24191 | 516d9f485243c9b3a83eecfb16c7568bf52d06455cf4d43d31166f30b1c23720 | 24192 | 5e47510b752281c28bb8e1b69d18dbf4f79abaa7b22cc1691b2161ac157147b5 |
| 1901 | 23798 | c88276b5971efcf5ef0bb3632bb35d632c601dabd8a19cb364f1d58afba646bb | 23799 | 8e945ab9d7d3cf1e8d805f40d1c73aaa826597aaf0e72e604401d399382a8a06 |
| 1902 | 24547 | 219dd2a04e537e53677919a9eaa57f41088e82721778bb5fb0ca7df0d53f0d7b | 24547 | a744a38d25acd6e40b666604c7b54fbd9413f67296fac402dba27357dc4a0dda |
| 1903 | 24259 | 6b37f41bb574d476cae9b7aa6dbd0e7b891dbc8ad918ec4caa798caadd97cd3c | 24259 | 1e546721fd588a38e7eaf41e5461f08e2616b689fface83966465027871c4441 |
| 1904 | 24048 | e943f3e01b50a94bfc1b74b1a687526864254fe720da3b4f04e15e8ac97cbe7a | 24048 | 2083de7129c82aa4e7fad7fbfcc47f7e47ca0ff26df74162fb7ca22a28db392b |
| 1905 | 24389 | 6fe863858bea7f6014673fbc8a41f3f03b66aad9f0d66d1ba95c270c077eb66d | 24389 | 7a0b75f97196a0a29c3554cde618864541dd460538090e89c67b660e10660c39 |
| 1906 | 24144 | f4d2afa5083b71ecebbfac8f7615fd5750638d6b55d0f40714711c7fa0664f2e | 24144 | 8361e0cb9a3f76937917819358a964a39e1b59e95b96211376727ba781125149 |
| 1907 | 24013 | dad08f8509dec47658ad8edc175470a57d9711ab0e56f00e151be1259ac42719 | 24013 | 854d127b26920f920f10cfbb0bde7074b993efb9788ee44140cf26a85c61f4fd |
| 1908 | 24457 | db1d4187d1b7ec71339e3d1e9f541b39aba7b5dbd80ca60f267bccae6816365a | 24457 | b0f0f82a2f7251e649458521cb644656f6299e17e6f7189a196ac591763f7b06 |
| 1909 | 23677 | 2bcce918d6c716956a3226cd99489c38d6cd0eb6b03034a7a0316a8f89f6d065 | 23677 | 4673b77c816be8b1e440565a4c79013256c3fe80f36feb52105f46c9e4874708 |
| 1910 | 24222 | 21e5bbe8b9f70185049f67e03f4f2a2b1e00856e748ac591ff00d8b25e6da0be | 24223 | 3e38af50662d7ebe795afb5da08463fe95dc14404c42c8b38156ec9b927f6cc1 |
| 1911 | 24504 | 30fb4d17ba2d8c865214098dab31d2cf8318597b8caab012740d625c98ea5dde | 24505 | 9798194c4e73f2ce2cf7b9a9cf3057a33049a657cbfa1dc3ff287389fb797f56 |
| 1912 | 24098 | 3243042fa5bd7593cf54aa252ce92dc06f8bcb4f136f36354cfa81e34b1e706a | 24099 | 79f3cc0e4af47c05c372d30c0db492384b7f353adff06c62505dff76d7d48aba |
| 1913 | 23979 | 9c8e9e1f9c3776c41858691a2240fdabd6595875f5784c33513fb2420d6bc186 | 23980 | bc0c3a54beece3bedf2ce951fb1829ca5593aa842fc8bfc687d924db2f99d3b7 |
| 1914 | 24505 | 645858c4d39817d9f0a057a1b088288c283b761afb17a244a04f0bd47204f730 | 24506 | 5d2588ff504f90e066e00c450f89bce34a7c0e11c255af6e9a0293fd3fcb4cd1 |
| 1915 | 24050 | 4f5fff9ac2955c3a9f473e4c4c4a33f9b8013e6c437d8debf7c6a2237527f3dd | 24051 | 02f75a6bbb4e4bfb90fd1d8d5bd8dad72a0491a2089c88c0bacaef5e05e0ac96 |
| 1916 | 24329 | 16a046375833d0c504585bfa7905299224066f1893fb1d9837b2889a3623f103 | 24330 | b6ce8f3d7c353f6e92a6078b9e4c49b784034186e1f1e373f1c81d30b87320ec |
| 1917 | 24107 | c1a302c4643159184d9d36aa4881a778de7fcf94d9458f7192751a15f4646301 | 24108 | 151273fd2f44db5d5b91099063d5021a90f3c7ce2484a4f3aac2dbd368004967 |
| 1918 | 24509 | 0f5abb1d0bd45381c02ba71077327247f831b8f2df7aba82d44476b6946e5791 | 24510 | d877dd1d88f8f299ae0f282aecad96384d050fc369b80af8d9966614efe57a1d |
| 1919 | 24056 | 964c8a6be7dc5d08c8d50bb7a986dc9023369057dc314d217aa8798c0297c294 | 24057 | 46ae2000116edbb63a862cf89cacee64594729b2fa9089f333b984052c19732d |
| 1920 | 23989 | e7c38d93022d8c55a1b1d83f8ad88c609ce704333e44bc37da7f95a8d609d272 | 23990 | 1c9753c4ccf07a7b78720e57e891b3354bb09ef1e765559333b885139ec428ae |
| 1921 | 24053 | ce9fc606651c162e32f547c894cdcdbe1cced41692f36de66c080600aa64ae3f | 24054 | 8202913edf5eec0060a41525d55df990899153720c1845c0a6e9b5f4c417646f |
| 1922 | 24484 | 8bed9549ec56ed2fe2bd3e3b9438d5e95098689158ca93b568c11782b1eefde5 | 24485 | 09bb91229debd83555dbb9e83c56634cf0bf55457eaba6d0b6de64273dd2a88e |
| 1923 | 23856 | c634f265d52aebd3aec131b7cade6cfca25b25c6071bd197d13d64e07062d8e5 | 23857 | e7eb067bda99425cdd7df7e28c7a1fdcd7d0f0c3a5f28ac39048c045a613d87f |
| 1924 | 24789 | 2be00d4ba4b8a6f972370d6db04c0bc584b54d8fb1f720b122623998e332d195 | 24790 | dbc351310c888da0a559641b76fae9391cdc3394fc20c38fcc7c55fb09104c0e |
| 1925 | 23827 | d9489a09e18d45cafe0480eea5f3aa8e6a11936a22e9913ee7c4a64b12156387 | 23828 | 432ee75aff4a0dc4916546d846e9ea86b007754fd4633025849740d76d45287d |
| 1926 | 24570 | a138d73868ba8c24784a8394cc1f7e44adcdb812073c90fbaf34525cc3dfbe5f | 24571 | 152a630b32b844962e4022649e7d57bc0fab6be195841982aa3d16a108e05710 |
| 1927 | 24352 | a122a2cc9e8a7f0334095d7ea8bfeeb89fa58f393d31adf7df35e9ae20563fee | 24353 | 7cd46ff99bd924830782fa2a2a7829becb3393817d0a0075237697fe33bd1410 |
| 1928 | 24040 | c728c822f0fa6447591ac2fe5962646f46c0bc03ff420aae9f888efc7f4c96b7 | 24041 | 2c9a0a3be2c9f24126764209a3f9d5bb03150834d4584e045042401e8fb9ec0f |
| 1929 | 24189 | aace549d314b7890f626e04cd188ba8314ca082291e7800da0ee9b6952d925d1 | 24190 | 45179088663afd9ccf4e5ce39341f0733a2b4dd85303bc3f94722b07c49fd680 |
| 1930 | 23882 | d07261905d5f823900e5a274cca159b3b8b29ee4ed36fd6eb92f66f9214ec9b6 | 23883 | 580b9deff13be9d8b6d53a338d7f96454cea7c83d7fc76d28f49f17fa9fc2086 |
| 1931 | 24281 | d8bfd5787cc15c0d357a6ff3cb1b96df5093a3c2c7b3bf927628e04db2ea69ea | 24282 | 8bccc0e9e0a8f5e63979fb9184fc3cd51c75fa4bba4df3cc8928468083d4d826 |
| 1932 | 24087 | 6a5617c04b7cad8194307c2c8f8fe415b9c3d3bbd640afe22b63a3c9005308c5 | 24088 | a33cad64257f8a387d142d692497ebbbb2e38a9c3cd2ff478c581994a6c1998e |
| 1933 | 24125 | df26ad42895e8700045961a1f55412a9e8dd9d61fbf0487c7c60360f79adde2d | 24126 | 30087a5431525318ce8e3f3c723fb5c9a51432cf541021c21c5b771e8b6acf63 |
| 1934 | 24206 | 3a9e27eebfd28060eec2e9e4ef7fce51a9c1adf1ef16b8856353f5765c9b00c3 | 24207 | 15b43e794c88f1f29478be71ca53da665f9cf2462545d28a3aed23f9adeca9d4 |
| 1935 | 24636 | 9aa308760fc61840d10cf03eae64586ab26313d8f555e1c0b0f0eaf095f4319a | 24637 | edd706c3716cb22c1b893f6b78221d885363ec73f95707f5f6d4a88236623128 |
| 1936 | 23940 | cdb3ee84e71b11f0bef2e3f5d101c09c863fafa3e33604bcd463af4d266798f7 | 23941 | 8b8ca4ea85f3e5af847f9251a66936b8bbe1a4f917c2a37f374692afe6314a32 |
| 1937 | 24583 | f6e594c32e7b749d5943b68d8681070006fcf800ebd4c430411d6fb046ce7448 | 24584 | b7d60f388faf1fe1240d20259906af3d75f7e59b48e85d58841c4608d7ae3a10 |
| 1938 | 24152 | c0aafc9e376f351797fbe0655781a8776d3ace782974c4b0f7f5bc88a87b7174 | 24153 | 8375386b32eea42887e76c975d6e8e1e2fd8466bdbc3cb2952acd4142b710166 |
| 1939 | 24190 | fba3b6f770e6e862e4b08f3792d03aabc7a1e0b3e2ed3d8f4a227c3ec79c529e | 24191 | 5efb63d071bce25af661f4ee6cf223e4e7c96c58c005683b5535f25fc63a05d3 |
| 1940 | 23982 | 80ef8f5b06754b32f94f5bf7fc7c1e08e81c21e170d9a9697e4d9a0575c617b6 | 23983 | b1d99efc1d5e2d4c3cd23499fb95cdccd602676f86e71ef6fb535eda9e637e7d |
| 1941 | 23999 | ed20fcd554a3f30376ea7503056def81aeb0b7c0ef0f027b4b47f84188d43617 | 24000 | ca1882018eb873318a31ab33234e5216e888cb5197f076bccda2be65ab3fbd3c |
| 1942 | 24278 | 6c83d5484e35d3865c113154fb395aa56f935201208d0574ccc3b0c98148f71d | 24279 | 9277549759ed973de5c551bf93d6a9151726bf8a6c5a728a2085607f8d8cba9a |
| 1943 | 24257 | 21d337d0dfd2bf294fa8adf8628fae581071b02ceed28171f2d323d5c5adf63f | 24258 | 892a385d2b426bbc755fe08b6893b5bf433b3ad96541b8d1968f585fe1533107 |
| 1944 | 24303 | 1663cc98d9985ec107e2127ae3fce08d31f172606abc86463c430a0c10eda008 | 24304 | 7ae5fc330d0584af0a16fd3cc151cac0bfd5e716ecdaae4d1532aaf75a42014e |
| 1945 | 23865 | 7c28b401ec85ee4fc1e20c071cc2f2a6c920801894b51c2e4e36d2c0a08e63f9 | 23866 | e9d92fa067f8e5694d08e7abaea71e476ad29ac74aa8702a3cf1142257d0d1b5 |
| 1946 | 24450 | 1943dd949892b28280977f53dfade0eeb4b2d93acd67f39e471669baac06aa2c | 24451 | bee25a396a85ace8637c576f14309b14940cabdf90b89e95b56534a8cb7eb31c |
| 1947 | 23864 | fbd7f117759a1274250647ed579adfe610eff6ff84b017d49c6e13ba902f7f69 | 23865 | 42c637c6a610cab385e6b58e05179cadb2a40c9f1d71ab4fdba90057decb940a |
| 1948 | 24400 | 93baa80df3bb09b63ff696d443b3a0e86815c4130002b0c8037feb17a2310492 | 24401 | 8646e355771bdee12164d6c965aa74273789c173db3ac085e07e7fbbbf8a1bdd |
| 1949 | 23864 | 3acce89e95392ea7a9fd1c5f5a9514176099f094e5c69a73c6944dc4cb3722ed | 23865 | ab0145333223d4773d112add7e33258cb0a078484f6df1426dd82ea205307973 |
| 1950 | 24390 | 5c98208f391990e09d752d041656b845680b161c6ea457e471d7075179dbae9d | 24391 | e753d1e51ebd30a7edac40e01dd2085cdd8bd9fca5ba9c5793a2b20f349f6c3e |
| 1951 | 24204 | aab50f70e0224def42924082c9680a7335635c46fcc6fceb7cb2d77aaec8c416 | 24205 | 8c8f3346899a86e9e3aa3e6173e7bb41c1650b3eb98b42da6c4553116e0ddff6 |
| 1952 | 24083 | f908d8d4bbd3b032871f5db94678a0f8ca04058b7dcb22e74020bd71c4b788df | 24084 | 718437bb30c8c98e8f6b6c47cc2b0e95112c39dec3735c204abee30e5c6f8f0a |
| 1953 | 24087 | acc18cbe2bf7e6ec12addf1ff51063297fb8358201cc5457f12e751ed5299f96 | 24088 | a5d7e593bfb444a91de5ad8bffdcf8c1cfdf0dd8067866b2a4312377f1ea7b36 |
| 1954 | 24618 | 322b300fd642f692305582e6a1c89e00f1970e01ff4d56343594d230fdf45ebd | 24619 | c1dacae7dc55499d9e0580bb435f09809707a077f10edc711f890a902684a7b6 |
| 1955 | 23944 | 876e7085e660c74f795cfb8c1d31d2e4037d87f2d2456f1952119a366991d9cd | 23945 | cad38e124d18d269ba4da2dd97b96ca3f1d8f2db51db50e74d661bffcafe6d31 |
| 1956 | 24155 | 059a2e8af4389dc6f9ca66fcf837fa4019cca3f70222275a4a069f62474828f8 | 24156 | 821d8fabef7bd5ba9cfd5fbf4f8d7d24c6d89a63a87b41383f93ef4ec55b5352 |
| 1957 | 24168 | 098be2f26f35794c9837cbca3970af799fc87ff9e78e4ccb54e2692288c08b0f | 24169 | b5ff028101266aef1a5e5f8aa6c65c7f2f6faf88971ad81d6ab8636240ba6928 |
| 1958 | 24581 | 2434a4877605abe631ebd017cf40508f0bd285bfc5e070daf2c02847c9831bf4 | 24582 | 0f1b314b14303fdc416b5d4bf215021ef28f4df23bc06c62e6ba52e8d540b1f2 |
| 1959 | 24190 | 752943928a12d3e473ea35531c0621d414b077afd49630571aec20f98fb49180 | 24191 | 11624ec383d47e9b16a72364ae923cf4e4082261bacff0e05d8e1095fe5add03 |
| 1960 | 23778 | cec84db2f06deb4ef2bc3a0309c2944defb2d1448d340a72abf1bd9ebb122ab2 | 23783 | 6ee62cd47b16fe1893d248fca44e0e98635df33cd1f28dcd4b88993e01100915 |
| 1961 | 24427 | a568ec386544844c4fb005c7770f3a6ddfd592d49d6b22a8e037695c7e0ba9ce | 24432 | a58ca9964c2a8dde360159074a3a24986d1f78c2d650713aea0caf4d956eabf8 |
| 1962 | 24256 | f2323219bb6ada5fbf54764794d4e47e8e932b2208eab0383a8406cf9ae9fa93 | 24261 | 4e5ccb5c1fb7eeaca50bb3c822103f859069fc83b793babb9d4ecdf373e8285e |
| 1963 | 24135 | af28593d62e7a94a99695c5731dc68e7d8cbd0ad3334918bb7d9f0e6a607d4ad | 24140 | 1eee6933187d6083929a1b5b005e3253cd500b338ef72e03c3fc168d3d3871c0 |
| 1964 | 24367 | 577a12d56fb03c56234ef61fa2d5419d29f7c5a31281b19651643cd01fccab09 | 24372 | 9eeb630e8c30c8dd055427eddbf64a1bf70b98ec97251397d3fadde326d8c2a3 |
| 1965 | 24188 | 95f40cd5dce9ccd2c3a571802991df38d4f577dbfeedafba218927a4f12c93a6 | 24193 | fdac8e7e20757f7c6896d55b696a32a5235ed94403681e8960750681fc93f386 |
| 1966 | 23937 | 5041e193bdb8272f87952b80ab850f8b6023d617616e7c3409f5e67efc2fdc8c | 23942 | ee8d386a31b95ba36b9c9b827f5091a2fa8eb8b81d4369306bd3f46bc8189458 |
| 1967 | 24554 | 144e8c8102dccb66bf0ff6bb4f614831d8cf01cc809f2a3f412e3609643ebaae | 24559 | 14314108aadb8e9298804e5481e06917fa62eaca03e860c32ff7ab938a09b336 |
| 1968 | 23489 | a6f36026e9f863bd93f09eaf6fa9a87115c766036ec9cf03005b1d8f4daca9e5 | 23494 | f186baf884fa99205a198ca3d7e578d4e5f58a07a11bf315c6a7288894bc2041 |
| 1969 | 24372 | 45898895e9ca60ca395ea5fe0a0177d62311ded10de1115cb335a35652c4e8cc | 24377 | 22d6376b23ddf6764be320fb139b7f8af6ca19a8c961e744dda0cc0f31e803f8 |
| 1970 | 24244 | d7c6e7d014e54a7ae15321f160ed653c29d6d999160e9fd4933a9306ac798a6e | 24249 | 2db40023b61985f1bccf44e591cfba9ffa288b8c0cdce530aceea24b556e24b9 |
| 1971 | 24504 | 00a73accf14d40913ab78a67547c07cc4acd70d63b7c0245a454afff019f7311 | 24509 | 2310ad94a8ae281568777a1d7c87a76635b2927d994167d0e1a4373f652faf76 |
| 1972 | 23795 | 1f6c649cde04e114fa0f3a14a5a9998670a25d02b464625609492e5d685ad366 | 23800 | b686b686e839a780454113cf295702793787c4cc988e03d892338e0df37f55b0 |
| 1973 | 24389 | f1b39d4eecf8c75b95ef6eed8c29fff582b224fe781686b8512f05215b76c0e4 | 24394 | 4aeda39c6b1dcb8162c58ec4f5865a1f9949dd2a5b1a90f9164df006c03a3184 |
| 1974 | 24337 | db5bba5c471538c8be80124a6cd8dacc8f147d14a7ce3db4eeedbe2ac744f56c | 24342 | f8d3c840b58d3a84082c50b4dc14164720e0978527f7ba4ad95217917c790a38 |
| 1975 | 24020 | 3f03f9404acf2158944385725b8d737fa4cd70662efc45d9774bf672d83f0a07 | 24025 | ffb0c126129832dcce8119b6c9bd6553e1a3896629f16c5acad1d2118fd58de2 |
| 1976 | 24091 | b66a4ca37e296fd74b93b8971ecfe9975bb2559cfaffd4fe2badb94af1fd33e3 | 24096 | 785cbc5738f4c988ebf31be2c7f21da81eed176ae1b50dcbba38ae3bedbd981f |
| 1977 | 24273 | 3b13487648bdf6e249fbb4cec659c24c13d003a6caeea1e62810cb678252e105 | 24278 | eed794efc1a9832500288d2d7efb56f8bc3e49ff7033a01c26d527f11993abf3 |
| 1978 | 24291 | dbb092f6165bf36c28f52ea9b166b7cadfac7301e5e820194af0e6da5928cd35 | 24296 | 0864dbb58632cc48f5cf274495ff18b3af1607de87eecd9a256fcd24d53eba65 |
| 1979 | 23764 | 04793e8231915a5dd9ef4ac24116618f15d574297b776b7914166850780b7050 | 23769 | 4c5908d9d7514770e46f60f7ac9b9dbe30091195336d04fc49e2dda0cf467d5b |
| 1980 | 24512 | d16743416376523e4ae8e3646ade3468abbf19edc80c42d6cae1a82296cdffb7 | 24517 | f67add109bdcd57ee9714c311d0f6d0b5706208fb19e28fe7677c2e8289da5f3 |
| 1981 | 23687 | 254956654588d509779b30f48437b067683c85025089ad1174fcdc2d493504c3 | 23692 | 3e5d99b4f0ca7040ababec98104ed502aa555d27c8ad7eab7fe5985349dddb7a |
| 1982 | 24669 | 4e0bca5fb209ea1b9108942110dbabaef60f23be55ac1bd10f07fa567c4c8cab | 24674 | b46030ad4136e55139121f8e36914db3fc324be482507e826f8db5daa5bbd6f2 |
| 1983 | 24171 | 8b76242a8bb4523821473124d8213c083f0698876df2db13712443d833a9f923 | 24176 | 15d03521150d434fa49be61f33a67ab50ae0ac94e14858c644ce26b39c8474aa |
| 1984 | 24380 | 88b45c790b4b59fda359f5c9f989c70a308001f154441bb3ff8fc80c0374551a | 24385 | 31d14d8d5586cb752e42fb4fb30830504e325b681f09ee31b1cf53fc69dc2d30 |
| 1985 | 23921 | 535678f1d07d38bca379e3784597ba32177a9372aa3e45548bc7cb6c516b0314 | 23926 | 1a8ca8194961e980068bdaf630db5932052b6d0195d3e4882838622ff740f48a |
| 1986 | 24738 | ba3d8cdeed632136248db50ac1f4f31df7086f037c99660da4ca5145b97685c5 | 24743 | cad1cad74f63907732a65311048302c34a18c446685e606f5d3c8aec95f7d915 |
| 1987 | 23745 | 57f2f695698dfc80661ce9a96c20927390209ce8845c80cad96a79dd7e994229 | 23750 | 0c513b2319d716648fb109e0003e574f18999c5aeb0aff88baaa227d127c0866 |
| 1988 | 24283 | cb0673d7b5eaf007656aa0a1970be63b716ef8982f0b0aec91df5805f23b9dc4 | 24288 | a0d8ca8a9b04f7a9241c8f238aaf66e52473b538bc7c3c7fbab9a261c2883be4 |
| 1989 | 23798 | f08c67a2a331a4129fd86f0810eb4fb131363eae3275bc2754b60b9b86c6cfd9 | 23803 | 343c85a4dc6dca3228f0abfd5a4eb2640d23d2b9477c76bce8822bf86cf850c4 |
| 1990 | 24334 | 1db14192305989cddc834089861f23dbeacaef7c1f5b24d5960b103259429453 | 24339 | a314b52e33a6fae5f43c3f8c17368cb5994cceb9e1c795a51cffafbfff96535c |
| 1991 | 24304 | acc840819a503a8cb2f6e897c59a1e8e6de6fa1b403b7c7ae89d843b3801a367 | 24309 | 74f99e9b3196c8d374425592b56e1aaa836606b4f28a3466f6ea119b90c9a47d |
| 1992 | 23673 | d0155ca09404cb9a1e149a349fd130f920bbcc81095b75c8255a5a1c959372ec | 23678 | e99c5c4588d447a81bfd8192526c6cbdb4bc8a7497eb79852d581e6518a1fb1b |
| 1993 | 24491 | 2c6d3a0798f15bf0b6e3d1adc99863cd6b1d6085e1a04b19a4d71e9a8523fee6 | 24496 | 82af5d4439e623f929655686fd9d01af642238c4ef4d9e947cea6757796768fe |
| 1994 | 24215 | 92fbc176c56c2f282a6cfb2ceac96274cfb31fc4274286c06cf82f24ef297600 | 24220 | 6785b01c8b697dbde5ee10bbf39c6469b5a736691e36774515a152b688b9e8d0 |
| 1995 | 24188 | e28603343ebb638e52b5c779a86b900047e3ae11c18a8e46ac22f22ae20346bb | 24193 | 16dfa454feb14c88002f8899ea4b23a201451a5f92b7c9b25518ad323253507b |
| 1996 | 24028 | 0bbd2db13d95d672cab60820d3025788bba428378bcff34eabe30203b7a3b806 | 24033 | 8c94bb7f9c2038d33b827bb6f628c937d36fe88966dfc8f83532e2c1334a88e1 |
| 1997 | 24386 | 56ac6783e5bbdaab009f81b1dc47af89db44a29d5469d109e92b0abe55d34b7f | 24391 | 996b01791f77b64e8d434ffb442158e006dcf3ea9d5f98db48bbbf472418abfa |
| 1998 | 24057 | e456dfc5ec9739ce0d2ed320b1f9f35a08f21940f5f10a17ad1f3ae90e2b97e5 | 24062 | 7fe85a4a0604a620c6ad69236fd60667d3ee66bdad412fd69810e330256fe38b |
| 1999 | 24361 | e12e9edeb779f04262721014cd8742987ea7b365cb9ba80486243c9d492cc251 | 24366 | 9cd3b9ecb3086b292bfa48e2e1f3de7480fb1344ff49501c7953c8a93c35a12e |
| 2000 | 23929 | a32df44234b33078c7fca2d36b91416ae56857c66c107344f1ccf19098192271 | 23934 | 3e6cbb705fdf71eb3c5ed1a46123096fe951ae4fd6b841e1b063ba5e33c2bc11 |
| 2001 | 24473 | be7904258fccd881bbd760382386791678b6779f02a355b89ff3084d9a8e9ab3 | 24478 | d5cadb5caa413f532039679caf8c5de9e4a30d37739bf8cdddc30f1b7a1e905a |
| 2002 | 24155 | a0adea14271e2040bad45ee5520054b2899eb1d609044dcb3134ae2ca445d933 | 24160 | 1b5563805547c1a0086c4adb1e2e31d375e84bd2d054cf7fa8f8b1d0994a9a12 |
| 2003 | 24535 | 753ae28ab4bb6c28488504cdfc9efb380db9275464dfdf855de77d44823f053c | 24540 | c5514fa08effaa46ed14a6b6eded280c5a93707b126a6e2508548e5a9c334e05 |
| 2004 | 23833 | 71f9bdeb26197040f6594ece051ca016d5c7397e74d8cdfb049d4bfdc9bbb9a5 | 23838 | af564438ed345978f3a27a27ae753ded90f407d2e459cbc0fd444d55c2e8d947 |
| 2005 | 24294 | f954920630322973fc8432e50b5dbe8126658156762982e81b1b99c8954813b2 | 24299 | 9ea3bb023018a995dc995c63ba85d6c1f21a49a28232f8f2926112104982b9bf |
| 2006 | 24183 | 7efcc829dec02d6c8c2067dbb193c3894998e228de29509d00526b37bbb2270d | 24188 | 0281f0989ee4edb9d979a592bd433871fd869ae99c38ab61cbc6b47f46ff0c81 |
| 2007 | 24424 | 0295d1d975f6596d4ac03fbc5b5f4c8f1b055ef347e3e7d87a6aecf9a7699b16 | 24429 | 6d9608de4852cccc6b6c9711072bfcfe4b5ae983d79f917c1eff32dd78bc713a |
| 2008 | 23726 | f1c6a33254bf29e036a96194fd1d526e6aecbf97b1dd56af2fe0686de8b5947c | 23731 | 7576ecc0e51eed25bf8c0d836b4c82e20f669bc16f04ecf67d9dd41c9054635e |
| 2009 | 24433 | b0e20e0ff4fe0589ac382da3fc8f3e28855ce5202c0f9c33308e9b68d1aa4380 | 24438 | 56001a882f1c5a43dcf6349cc5b671f77d8fa3000f36dd7a68ad0fd3dac135c8 |
| 2010 | 24400 | b5dfb9e05a12b121beb798d729d1e4dd696de78c275b62e45ec78992ebf28985 | 24405 | af99689113d5c7b3f17dac049f402d3e16e7c844943980faa97bbf61fa3f6461 |
| 2011 | 23887 | b80b51d5562f3aa8918fa8943117866955e24dc9efabaaac76a4e019fae08c64 | 23892 | 2cfc0b4721516cef5e89a70a2f56439434e046373cf785a600717d01bf6a1d76 |
| 2012 | 24362 | 7eff52b22c0c30ab8444fd4081204c83ad30610510d45fe1914432934b6c8d5d | 24367 | 595d383aeef8139f01a09c85ab986899b1e5c8efe8f87577cd2af01362049788 |
| 2013 | 23934 | 6877418be589b80cca04bc679c03a28c78ed99bcff7e351fbd871b6457560807 | 23939 | f4f585745b5177b0abffd89214798dd79436748bc99ddb301f3bb63f3661b533 |
| 2014 | 24419 | aba96a0eb4429bbd716f2dc63fe92caaeeb950ee3b53c77ab44facf381de7a14 | 24424 | 172efff49b6b3f5f99c73064b5e3082da7c1400ffe63c017633d5377af6270c5 |
| 2015 | 23820 | a1b1f015d957ba41ceeb4d94258f0a2486c1ed90aaa1b3f6bebb413f6921ff0e | 23825 | deeece6482c996d57a85d2b4b3fc47278910cf3ac9841253f1239d4a33c1e07f |
| 2016 | 24590 | 1b1e2df869039304085799a37f3c4c489badc667b66574fa20acd29d1027be14 | 24595 | f5b238925400aadab357508dbb9295ed22c39276c84ea7d6d81ccd76ba3e5218 |
| 2017 | 23932 | 8f6c3a1b832fdf0fe92391a68042902e3a3c0d5e97185ddc990ca5bd241f22f7 | 23937 | 10dc286227f00f67b324502b7249d48f5c0fb3cdc43065849a29a3c326dc07da |
| 2018 | 24608 | e30c83f2e61eed62cb3add9eeb016d5fc5d6e5017299a0bb04c3478b14d1a525 | 24613 | 815a88123c1fedac0c029331c84358c769c84c296721d3e30f9121a5e4178bc9 |
| 2019 | 23885 | f54a94eefe4d19b042e6327d53567af64683e1c2a8c6bd9eb710c2463f6e973a | 23890 | 7f898e7c6270e1943c3aef8daf574467f2f44e8293e39b5c7f449cd41e52daf0 |
| 2020 | 24568 | 1cf398f0e40f109be435cf8ce1fb16c451de8c884ba8f25f4a2a78ef753653ce | 24573 | ae222a9028c47cad110607a12478012decc862dd7dd33746f28dd8d59e50dd8d |
| 2021 | 23962 | 224abfbc6a22ca91b1c187287b86e4f19a5713277fa705acef6d090dc6b2e8cd | 23967 | 341bf15493d8a7f5e50f7b0112b9c55cfe8d67f2a585dbd6e2572665c8ae0345 |
| 2022 | 24424 | a43e2af0879a7d03831b2ade28b60f7be7b42e0ca4fe48f4c0501b63618fe73d | 24429 | 298c97d629e70ca810e23d175fed3bc4692a81f41d562e8fb8ffe40b929167e8 |
| 2023 | 24170 | 3fcef58cef6eb81070b0c00f754b90d706cad8d834edde1446c6dbfa3987e682 | 24175 | 4a17e8366f08827318c05c70fc37c11c1f3cc7c8fd498ad89fe08ce9ea0dc601 |
| 2024 | 23962 | 1ce2415ffd95f177b14d835c0d850e57894ec36d9a1396652d69a1de1f2e3624 | 23967 | 39de465c97795342fe07624ca5fb34af839149b27dee9a0d15d777304f35df8d |
| 2025 | 24029 | bc783173d99f2bbae34c04138c3c5a76487abb29ee5916161ef8e0ee595971e3 | 24034 | 212394bafbb1d504a0549570c0271820cc6821d8893dd46da254b64068627b28 |
| 2026 | 24325 | ae2d2a126e8ee3b39bc4678dfdcbb534d07ad1f9e99e02ddbc401b9c022091bb | 24330 | e839427eabd5d7632ce3d98ae1e054064277c4e121962b63b25681f7455a0621 |
| 2027 | 24047 | 0605b7f56662e6f77f3b4345a9b3a0d148106c95990ff8cfd9bfc8bd389d8b43 | 24052 | 77da25f7a1d2be96b6c267a10a1c0ebf48631bcca21ba6c9c883212399bc8478 |
| 2028 | 24033 | 61c75514810e8d3cee0c00a7cbad6c2b1e91299556b79e78a6d60dc4a8fca6ea | 24038 | bf9adf3df96375f34f5cf1a99cf33e27ff958d2f70e6577c17e7a4c6daa543fe |
| 2029 | 24564 | 3d00a3f3a4195dd2661cdcecd72970c83dd3a86484fee12c223a1bb95a4cbb4f | 24569 | f76f614164e852fffaa13639c3c3bd39922173d9f15556a2e9b9786ebcfd65c7 |
| 2030 | 24058 | 60ac07ebc5a35022fbbaefaa45c197c2e09ccb7b856fdd994829042109b59247 | 24063 | 9f0e24cc03ad4d48b14f7b99172bf3c44200791304456fc5bcc31c04e8fe03e6 |
| 2031 | 24356 | 4a70e14a4997080ada7ff270e544f6de42396d33df0a4575d9fe25f0dc5dfea1 | 24361 | 086d77a6048a80a948628ac93f47db17e41176310a933db72e9ade0ccc6a07d0 |
| 2032 | 23806 | d3abef7f3511deb6715d6777d4695765a1b8f89f3e70f56b53832d3171aa1788 | 23811 | 4708c61ba233b029db2fd1da3d6b9c0da89ae2864d6be7abfd478a1a6f5b1035 |
| 2033 | 24526 | 651236b05e1a8a468051a3240c08916ac0022c21cb08b14b3139aad4c5cd7886 | 24531 | 8aaca1e0e58fb1408a2d50ac727eb2889c145cd8c71e9973a6f3686deafeedd7 |
| 2034 | 24065 | 91115ded9b7e31892f9006d2203d2f956f5d33f7d790a7e181ca16cd6a908819 | 24070 | 8359b1afac467625170a1dfab692acc4068ba2f0a6f485d25ac039fa3f25f011 |
| 2035 | 23819 | 2bf9ace21490e2f59c865387c493ac3814e42465f5db59c57ceca238f4381bad | 23824 | 61de989c8a95a9584eedea0bbce328c162a029afb6e64c787de784635b8d51e6 |
| 2036 | 24285 | bbb0b4e96696c5a496e7d85b709735bd20b8cff15947307f72a6a4a614efe6f9 | 24290 | 6a9cfa40c184e69efda53e02f2de5a32274f3c3b29a18ef9f232aec07e3a871b |
| 2037 | 24254 | 6552fcfc547b58960d4ffafea2b6f22f983bd3a79860d754923c710e58c45471 | 24259 | f3777e4c5e73e3563123440ebfdee65f262aa5c7a35e6917e517d15888688a09 |
| 2038 | 24255 | 9ab97e09d406eac0e84b0775756d45cb0475edbc824c8559e5a804773ec98743 | 24260 | 5bd371eb19d982d884bcf6e4d57581b776ce46bab44e9f75c1c3b04a9db6ed81 |
| 2039 | 24000 | 70aef4d028e6eb1a994ae319094deb2954557f0388e709f040086a0e7f0e8568 | 24005 | d02ecfb1fc37e462a464fdc769679b05dd8c1b0101221f5d38d4b1dbc06154de |
| 2040 | 24090 | efedc3c545b499a5db7e0bfc156baa06564473621d7040a4d9714afddc99556c | 24095 | da5d0746ee2bb4683c984f7dde3286d69e19d40fbb81d822e74675e299f53b69 |
| 2041 | 24159 | 5c5dfb2bcec54d55018fc0280ae17132a0a13759b0289eaac790efa9f6a0c96b | 24164 | f3288f388275e50e3c0ac40beb7a4f731a353414884799877b46120a833ab627 |
| 2042 | 24483 | 4f2071aeb16add0480e34423f8522f6abfb8c6f46b7b55480deedd4b35b7f294 | 24488 | 10c960d3c0be98ddebc5ad54ff787a45bed9ed70759a38c89c9a84d233b914f2 |
| 2043 | 24096 | f24329acab5edc0b1c94436e3d3f97fe89f6a0e2b86f847b39bd5eb14514645a | 24101 | 4c29b5456f023684306257adeda778361dd77fd020a77ef9c94abe5f6a7d192f |
| 2044 | 24255 | 46a4bea00b6dba522e2e8162e23c45133f700b2568c28cc0f38c93c8772b6257 | 24260 | c7132410ae4d87341648b995a010e794b113b70022091a055bf228ddf8050305 |
| 2045 | 23959 | 56f75479dd2da26a10a74dc08a22e3a61aa9479ffceb4dc3be7280afc688c89a | 23964 | 47ca263cfed7f65174699e65e8abb6966f143203d3d00df95418850ee15ba176 |
| 2046 | 24568 | d31a38371b73887a9c46f9a342909279ae9de69ab680ec97275929871ca6b9d4 | 24573 | 7dd42b31d13d324d3825c412663a32bd030ff6a5b1d147e2c78f0b4e8cc5230b |
| 2047 | 23854 | 74d6388d1c4e72cbc98abbd37af5933b35a4611658fb0cc2056c17f0bd5a7c93 | 23859 | 018d1dd9d4be809c779d33026afd8da779efbdb6ac65ee8119b0b64794417247 |
| 2048 | 24274 | 45dc64460214847a21b0031d517f7e61546acae0cfadf6a4ea30b2ff9b09bfff | 24279 | dde029aca332ce7644ca01c55e5b41c99bd0b073303ee0a8b958fc9ae4f39568 |
| 2049 | 24478 | 60a4d98c00abc388570ddc019f164edee84dde122c9a841349b62d6ecc9248bc | 24483 | 1ae33ff25056ab1a61730075e0fcccf88176db44c0a16de18e7ba685b8a42440 |
| 2050 | 24495 | bd7f02169ac61745e8cac4810179204da549dddd56386546d8ae43ea8522b4f7 | 24500 | 9aa8bd3bcc7d4396d8faea5820fe480914a394faffce89bb6e2cc2cd3eb9af0f |
| 2051 | 23527 | 849fea4491b97d85294134cd688724c7b521ed307d40c32b29803cb5e5ac166a | 23532 | 64d76cbed17c60026fbf3e35aedde3d8ae24c4eb393eeaa29a9a2236afe4fa4a |
| 2052 | 24326 | f339c650e9cc8d637098672772ffaf1b4b1a2673b9722ac692913ba8609cae99 | 24327 | 430d961e5fbb8fc870143629c409293f8199ff858b7ae7c2519a603a7de6d471 |
| 2053 | 24243 | 7e86a6c3e22802285c5899874eefb279c3ef5bdd57220f41f91792f0272e56ce | 24244 | 7c4c5b74f498fb4dc5269fdf951ffeac9d5d6bf4c6ea105354a74033c28b8816 |
| 2054 | 24130 | 38b5c6bad36eeeac963429a5676ebec113ad17fd93497f380968f419e07dc5c7 | 24131 | cbbd89e042f35a912be78df4d997ada98b7c83048e83313d39b7c3aa4096495f |
| 2055 | 24130 | f93ced507f94e1dacbc5d92a92f79b331cf16ced77600a8a24108b44266da145 | 24131 | c9fb6ab4eac3134b922a25f5220a0c718e5012afc44fa016f4784894a3b3c898 |
| 2056 | 24241 | f109c9109370a4a026946f8f1fcad750825e9c4da8b95be4bd27791dcbe7ce1e | 24242 | 86b54d8308dfe2417fffb954c387f17429fcee65330f274a0fe9691198b742fb |
| 2057 | 24275 | 68c68206f374b4b238be2d52873d2965bafc8849bdee42b19d2631e7c514a509 | 24276 | d18025130725e3bacd9d289837b9cbea743ed0ed1d1f4536b880f300d88e0a99 |
| 2058 | 24133 | dc4bf9fe7cb254ed17daaa59579dad72fc4e9cc0726f73c86ba4c1c88427b6f2 | 24134 | 0c06f9618ba0e069ac6cde053649fa98b6eef5e5cb38fffaf879cc0f277a55c0 |
| 2059 | 24099 | 67cb1361f88770d4c583e7a094e2125dcf61d6a776358a37143cdd2e87c3705d | 24100 | 36466d95f3017a4d7a82f84fffcd5d08e3070d6270dfcd89427bb3b82684e2b8 |
| 2060 | 24278 | 4096d0dcc7168962c4c458b360a37dda241db8e25a1d07450fff7123afbde949 | 24279 | 6848d73676aca20043d4069bfab6ae1a15f2f3665e301424878756d064341633 |
| 2061 | 24160 | 69ec72584105a1332d0c9613ccc0ac652135256b0bbb00cec27060eae738d11e | 24161 | f45dccc1e24a368abef21f36e2bcb88fa00d2ce3bee165eb07d3df48a44e4468 |
| 2062 | 24142 | e5e39cac02629fcf40fc256a5bcafcfde6ea68ce807ff6d236231ab2da63bc1e | 24143 | 0ca60348e24099788444c2b10d27fe06d2894fd75e51564b86fd5df36256e57e |
| 2063 | 24396 | cf1ceb38334d585b1833f024f47159bae82ffe6675a2fed3b0cdf83503a88aea | 24397 | 2fa7d825195e35abc23f0d075f8ec1ff2b4aac22c15e608ed1d79cc2b4b866a7 |
| 2064 | 23718 | 9f7886166d2951f758a1b578b8c8eec073bc7ff2f799d1f483dd1ba3b87b7db4 | 23719 | 0f0eec78917f71fa6478fd741a6e7c3e132aee4a6ef4c15c1f4fd35fa547624b |
| 2065 | 24769 | a5572dee9bff3309c568d0af8751350becbe8a29abcf8df8d01a8314bda437ce | 24770 | 3845df31f51cc716e67883b4e1f32fbba1d57f6c7b610fe3bc9411ad1bb513f2 |
| 2066 | 24278 | ff5a958dc54ef69320a8f743a2b576562a3ce7a9b39466e6db765d1753df002c | 24279 | 0a5830735adc2a6e90a33e02a28a08c2b9e056a66daa915df1dad643a884d42a |
| 2067 | 23926 | ebb10173d3d0189d6eb2041f65c043d5199c2f2d07903c589c78515c643162d7 | 23927 | 791c77bda8df3229d326feba9189c943929213976b547c6d193afb65f959e0d0 |
| 2068 | 24288 | ad7fdebebe7cfc473d3bd2cd1f2cc6f431364cc8b2e8ba51c7b52bf6cdfca75a | 24289 | 666c3a8217d38bd52afa4da9c3814772b781c0d87403fd905a22cee9eea89b53 |
| 2069 | 24280 | 26bf3e5156d714e209b3677a12fe84c18818360255a5d0f3d49a55f85d35bb23 | 24281 | 605d1bf4e6aca48c1fd655dffc4c40135af9415f0e4587c40fad628a0ec8b2a1 |
| 2070 | 23897 | 9ba0f286f47c8647045c36ec0eecbff531895e75c1781940f6d3a082504391f9 | 23898 | 9b0cdff5da8ba7f9aa57babf38a0d1d253f137a6bd65aef6e6cfc7da54d6e20a |
| 2071 | 24062 | 177c34485aa15fa124e10d8a5cfc57ab8858d7d8f04a7322f2d1a20755ede5af | 24063 | d45b959b89507d22b3387eb6172ef7e41db8a4357eca8d2a4809034bf4a459da |
| 2072 | 24083 | 7b3128446b1789d7d613e560ff2c6a5a2f2ec80d8db36bb332a513e727b0c7c1 | 24084 | 974c2bffe8faf227a7002b0804e23bb8e7452cda1e9c8651280b9505e18e1248 |
| 2073 | 24204 | 55f3d723889bfb960ffbd935431a2a4cb4eeb0d8d8d885353dc23b4fe3039ac8 | 24205 | b146c107c94c450fe9d69b094df57d1bb547e1ebb82b00a0b46f78cb384a5105 |
| 2074 | 24220 | d68fcf68238a049e62515a3dbd74518c73ec9d378e308a4d7be3c2799f52f21c | 24221 | 568fb65abf3d225d3e5612426132f12115d0ce335660733fc4f2a727291983b3 |
| 2075 | 23938 | 4b12b05513c1b35e532b89d052ad0a49e8db80b4d60d1fecbfd7627d0f14c2e4 | 23939 | bd6aa05386241191a0553c95e27a894f155fe43c17a44081797c1b37ab72e721 |
| 2076 | 24657 | 7407aabf462bb8352321bc28eef1650b8e57acf49b5e983e8becbbbbf37281de | 24658 | 4c676fb6470983ceb1a1167589c78563b7dbc96d77717b13e3e5577461e807e1 |
| 2077 | 23964 | 453ff0f0906aafeb714dc98fa148bb539ec295c7325e34836e9ee218cb922715 | 23965 | 644a7f5165f7d8997e9acc8952cee3835e646f3700a16b681dbbbba029914eef |
| 2078 | 24461 | fc03ce6d36ea7f18eeb9d72011218568566029943b6d303f0557f23782582730 | 24462 | c38341782e4d1b88440f5bf8a944097966aaf8ad8137f08e6fc271b977c16c84 |
| 2079 | 24061 | 38d3fc27e5df07bb02728fa6479b4006b1893b49281c3a7c3967daf31177c217 | 24062 | 98aa68b2de3f1caecedd7fe8c9673c271e1b1f938a3b0df8e84a0181d9ca24ce |
| 2080 | 24190 | bbb399190d79f99a7342d40d3306ee9064a301d3fe04f6015afe3e019694e1c4 | 24191 | a5a13263d8b6be117ea3f2a8f7ca522ab0c75c6beddd805e5468120a9016caff |
| 2081 | 24193 | 45235809f950b2fe96e42a06c0bf601880632b80481de018ef608ef31b332bc7 | 24194 | 5f4d8af1ee976852a3a83c8204844a1bceaa49644bc1a728651c83ec291b874a |
| 2082 | 24364 | 3c43efc7b760c8f9dca2761f61958312b574097f1df2ca45d1e601dcf2489fbc | 24365 | 04eae052416b961d1c3c858529fea4f3c2cad0f0ba7ea528ee73079692420fed |
| 2083 | 23943 | cd9214b6ad84d581735a94fb0309196fa84f834afc4ed23f5d79c282737c45d6 | 23944 | 5bd4e758e9552a5e7e026cad7de2f2a596f1165fd12a5e605d3de75d592d0567 |
| 2084 | 24464 | cbdfb7cd55c91583503d8f5f96641d79d3157989dd7746a289de33b2ea5bcab2 | 24465 | ff1fcbb5d05aecac6de4447d4eea4ab5c5aa3a7aa3af0997065e2ff99cfcd45b |
| 2085 | 24353 | b058f1b8cac8b33fc2d7ca648faabb73380c1d296aaec10089e25dfb7afe7f07 | 24354 | 2aa5f00aa1f1db79b5094d525503710bb6a37a7c1ad94ea6ee7801393f34a2d5 |
| 2086 | 23963 | 6ebff892680bb75d3759ae0706ccf155288d1ee3667f11d611f4d4e9cf4941ec | 23964 | c9b0982d3fb4eb9281113aea7662845317d51eb82bd18ceaa6910d37ec4639bc |
| 2087 | 24000 | c6c43dff985346bc5ef5d00a4202c1645ca03f4aaf6b42e6d3f6a58a79ba4cfd | 24001 | e12a92ddeca60a4d3f0cbc2c3071217f729a5b7dae9b4d698a2c88a8fb0348f8 |
| 2088 | 24063 | 61b4a0ea130a3bf5c74acc7c16ff962f59c72827df92a46069126cd3b68db675 | 24064 | 50c2095a75ee781f1850ff441bcffed5cad735e97b9fd076a84eb37332ee488d |
| 2089 | 24668 | e6d9dd1e6b2ea88c3f63b5f7ad46279c4632ead807661755eff41b6eee09d0a6 | 24669 | 38f4ccd0213d058ed138365501c1ee4a5635602adf2bd5194cc65a10f779cf36 |
| 2090 | 24060 | ed4aceb26f47a82e99d89020a712e8e13d54b02010d362ea085f7db39f45cef1 | 24061 | b2851eda7c4f6dbbdc39609ce2e5571a9725dbeac7cb1294d7864d30b4639f61 |
| 2091 | 23922 | 4500384a3934a5a09ab6ef15c56651231649c808e4bea8111a8a36aeb456c0d1 | 23923 | 9477a6c2fd55657ddc09ee0ef5efb216f92173a52225130e5c6231eada03ab60 |
| 2092 | 24155 | 277ce48cc3cbc0556ea493504129c189dc8478671df24bbb60e32005f2d89d74 | 24156 | 4bff5951c917f3d3f2523f69eab3387a2b2f122a66532b30f2bc2da142a344bf |
| 2093 | 24435 | 4be4ede1b21ae316f78119f490fffb75a12b0a08c91961213a303773ed71894a | 24436 | 74461c200a50ee5dd52e4b4c47e125d8f8fb568c4150d778536ab050672ef95c |
| 2094 | 24062 | 7368684e763a7cd45dd103425258d253f718af3aeb973231b18b984be6fc17ff | 24063 | bb84d3176a992b8c9b3c99a8d857af482f6efadea2dea76e7d09080756555cd7 |
| 2095 | 24607 | e3c70ba45b142c13c5eb3cfdad32543dc8f6cdbab44cb32ff62ce543b762be55 | 24608 | f80294318a4fa4d0b04fce2b9dc8575e5d7db1b5fdf0e8860927732cdd102a7d |
| 2096 | 24002 | 11d37cba7a6cbcf11850eae30556f997a6e0d844ce1bac48e9121e76e0c1e4ff | 24003 | 5b5f1290927ef39d5a9d306df51c8cab9ccde4bce72fc3fb803d5169a6143af0 |
| 2097 | 24429 | 13940c7e329a8d205f4f5bd24e386b219a3e6450bb67a4411e87c5689c5c3306 | 24430 | 8a9d1abf216a42bcf92dcbf8dd0c1c863e13ad1cb0f047c28bcb4b724a7ba09e |
| 2098 | 23838 | 99b06e264e4a67b69a2e08d249782dea9a43f9bef320f01af17d3fff5179720d | 23840 | bcfc7a4d6d4574b73bc26522e24453bd4dd1c525fad1fc89daab2f041a7a5949 |
| 2099 | 24061 | cd203d27d9805682787a113ee8f096491bec15d67e1e89d030df58a28038fa19 | 24063 | 424b84669ade842976f7aea30821fa7fed7f4e67317765a9e25accfe9e5f0b99 |
| 2100 | 24192 | 27c9c5a40dd16995a760ff567c8a501d0e063b04046030b7caeb60de2aed9cb3 | 24194 | ab0ce33fec67e0272eb01685d5714c5a02690a0174391ab577084605571ed6ec |
| 2150 | 23877 | 4f6c61ff94735c0845b53125f2d094d86bafdae5336d1ad85f43acb94f0ab33e | 23879 | 46a4a6b93963b9beca718b65e835e34d6713e7d05ffa73b96775bb6d18f22eca |
| 2200 | 24287 | 19803376ddc377d7c86d1cf6af7a23df5550b540e9cc32e2fca17af0bf860b08 | 24289 | daba972f1e1d09d47ffbeacd165225376ff67b8dd747bb896692f0ad7c1773d4 |
| 2250 | 24145 | dad9ba9e5c36a71f576d78a5cd8548bcd605b87d0e849889878327c04912b343 | 24147 | 8bbb671cabc458ae260760795c0d09fa1cc3eab09bba7090af4f59d7d0d89a39 |
| 2300 | 24609 | ad5f8423db9b5a99ad6d98cadbc2b22ebf279491c9534259c31c9578ed196f4d | 24611 | f5449dec02ee00a737247aae13ef43a660bc80ef6d5aa1f2bfce698df9c57a79 |
| 2350 | 23726 | 43bfb1e9ed77efbc6c456d161371cc1487a51e0df462b395de0b32c38c09121f | 23728 | e8f7962824802391458479001f0ad4cd9780161d4e80873743dd5615fb73db1a |
| 2400 | 24780 | 274ed2565c53d279753899dec06412e64542ba3db70cc0fbeaea61375664aaa9 | 24782 | a5311bbd398c2b763d9bd9bd687098f0d53cf6a0d70f1802cc732304a3691416 |
| 2450 | 24217 | fd6af4c2cb66536a885482a258f06faf4a6c60c31082550392b5de356d00f8a5 | 24220 | 704134be13b917c7fbde5ae58355f958cd1b457b331e523033412bdd29a2ec09 |
| 2500 | 24376 | 4ec967c8c23a1f410483fb76d93af0a5a5ffbace2f1de8b5bce01efcc83bf11f | 24379 | cf372c255f0e7ce99b102b058907ed955dafb29a1c33f7e00fa5ad7451a0e4ae |
| 2550 | 24400 | 32de69682529cb80de4a84b9e4652145cc220df85aca478f3fe48009c3c5be0b | 24403 | 27f09765c4504be510ef1fcbe6542e331853e9da246c7a300743032e5c3bc762 |
| 2600 | 23783 | b03ad8b5c68f2290a03684040d22b7867c71bd7ac41af5132542dbb835d6640b | 23786 | 64b59c8918cfb17fecf23ab34c224eff2e67a03043d059585c2a277114522e71 |
| 2650 | 24389 | 126601828dea2adadec6e358b3070b50801397570c9d4f837437c7e726b45c37 | 24392 | 0f16839e7a56ef54c63e70cc6f7ae5f739b7557cc4c0b225e7edc8efcb65bc8d |
| 2700 | 24218 | 857da73ebf1e9f32cf579a3ebfd3123521f31b16466e2d85a3c20524e3f72a0f | 24221 | 20af48d51d312eae8cbbde0b926d681c317b5234e1b5e28220a963a70140c5f8 |
| 2750 | 23974 | 1b111a6de942145963a100cdc8d5c2d1ca64f431c61e253e5d88186b86bb8472 | 23977 | 4642e5db5c3fea96c859acf85738a2df7f408d3ccbfe00e8149807ffc0a4a131 |
| 2800 | 24566 | c8ebd8695e4b593d5d99306a4e8c8ff68aacda9cd578f007d7935f02480a5295 | 24569 | a745b959b19db053ea53648757a43f3bf56f727dd9e8e4a1f993e2efa0b237b6 |
| 2850 | 23957 | 2138f30ff412a95198102989a002c0d2757823e52e0204f64324e802be6b2598 | 23960 | ca53df25bba0f6afd2aec77bf2f00d6e5dab24d167add8cbcf4235bd9e166681 |
| 2900 | 24132 | 8b05df8bae150d8d244f1d195990319e71c60ea14fa301502f385f859335837e | 24135 | bfdead51a8ca6561981482b1e56911f20437b44761ba264825a8e96c66277a52 |
| 2950 | 24236 | 975863c7fde99b3737861b7751fa2d653bcb405b5b113bbc1e16095416bb6ccb | 24239 | 91423844980e39c4d673ce9fa1b03e6d55aebe282325baa34237d2a8885e1d7a |

</details>
