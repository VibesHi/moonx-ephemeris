# E — House definitions and a printed Placidus check

**All three definitions match the code.** At five latitudes and 24 sidereal times in
Dalton's printed tables, **578 of 600** latitude-dependent cusps agree within one
printed unit. All 120 Ascendants agree within 1′. Of the 480 intermediate cusps,
458 agree within 0.1° and 22 differ by more. The largest difference is 15.656′
(2.609 units), twice at 56° N. This is a sample from one historical table.

## Definitions and implementation

The comparison uses the systems' own literature. No astronomical authority supplies
these cusps. The public [header](../../src/mdc_astro.h#L44-L56) and
[conventions](../../docs/conventions.md#6-what-this-library-does-not-claim) specify three systems.
Longitudes increase in zodiacal order. The Ascendant is the eastern horizon
intersection, the Midheaven (MC) the upper meridian intersection, and the IC the
point opposite the MC.

- **Placidus.** Josep Casulleras and Jan P. Hogendijk, *Progressions, Rays and Houses in
  Medieval Islamic Astrology: A Mathematical Classification*, *Suhayl* **11** (2012),
  pp. 33–102, [§5.3, p. 83](https://diposit.ub.edu/server/api/core/bitstreams/2135774b-76f4-4530-b9a7-ce47ea715798/content#page=51),
  [§3.1.4, pp. 53–55](https://diposit.ub.edu/server/api/core/bitstreams/2135774b-76f4-4530-b9a7-ce47ea715798/content#page=21).
  The cusps are “the intersections of the ecliptic with the lines of the even seasonal hours”.
  For each ecliptic point, divide its day and night separately into twelve equal
  parts. Six seasonal hours span each semi-arc. Houses 11 and 12 are two and four
  seasonal hours before upper transit.
  Houses 2 and 3 are four and two after lower transit.
  [`HouseCusps`](../../src/astro/chart.cpp#L122-L145) solves for longitude.
  With right ascension α, declination δ, latitude φ and meridian right ascension θ,
  the semi-diurnal arc is `D = acos(−tan φ tan δ)`. On the eastern side above the
  horizon, `(α − θ)/D` is ⅓ and ⅔ for 11 and 12. Below it,
  `(θ + π − α)/(π − D)` is ⅔ and ⅓ for 2 and 3. The numerators use signed angular
  differences. These are exactly the stated hour lines.
- **Porphyry.** Deborah Houlding, *The Houses: Temples of the Sky*, Wessex Astrologer,
  [2006 edition](https://books.google.com/books?id=msIch6wq-38C),
  [ch. 8, p. 107](https://skyscript.co.uk/temples/Chapter8.pdf#page=14).
  Divide the ecliptic arc between each successive pair of angles into three equal
  arcs of longitude. The [implementation](../../src/astro/chart.cpp#L114-L156)
  trisects Ascendant to IC, then IC to Descendant using the length from MC to
  Ascendant. Opposites supply the other half. Both quadrant systems put 1, 4, 7
  and 10 at the Ascendant, IC, Descendant and MC.
- **Whole Sign.** Houlding, same 2006 edition,
  [ch. 8, p. 106, especially n. 15](https://skyscript.co.uk/temples/Chapter8.pdf#page=13).
  The full sign containing the Ascendant is house 1, the next full sign house 2,
  and so on. In her example 10° Cancer rising gives all of Cancer to house 1.
  [The code](../../src/astro/chart.cpp#L100-L112) takes the floor of the wrapped
  Ascendant relative to the sign origin in 30° units, then advances one sign at a
  time. The origin is 0 for tropical signs or the caller's sidereal offset. The
  first boundary is 0° Cancer in the example.

The library [switches to Porphyry](../../src/astro/chart.cpp#L119-L120) and reports
the system used when Placidus is requested at |φ| ≥ 90° − ε, where ε is the
obliquity. Some ecliptic points then graze the horizon or have no rise or set.
This fallback and the choice of
sign origin are library conventions. The printed comparison covers Placidus only.

## Which printed tables qualify?

Joseph G. Dalton, [*The Spherical Basis of Astrology*](https://iapsop.com/ssoc/1900__dalton___spherical_basis_of_astrology.pdf#page=1),
Boston, Arena Publishing Company, **second edition, 1900** (title page also bears
the original 1893 imprint). This is a public-domain US printing. The scan repeats
the opening material. For the continuous run of tables, printed pp. 2–67 correspond
to PDF pages 50–115. Add 48 to the printed page numbers below.

- **System.** [Page vi, left column and footnote](https://iapsop.com/ssoc/1900__dalton___spherical_basis_of_astrology.pdf#page=48)
  assigns ⅓ to 11 and 3, ⅔ to 12 and 2, and requires the pole to depend on
  the point sought. “The test of exactness in such point is, that ⅓ (or ⅔) its semi-arc
  should equal its meridian distance.” This identifies Placidus by construction.
  The attribution follows from the test, even without the name on the table.
  The approximate poles in auxiliary table D are for working without the main table.
- **Obliquity.** [Page iv](https://iapsop.com/ssoc/1900__dalton___spherical_basis_of_astrology.pdf#page=46) explicitly gives **23°27′15″**
  (23.454166…°), described as the mean for 1885. Page vi and the
  [table title leaf](https://iapsop.com/ssoc/1900__dalton___spherical_basis_of_astrology.pdf#page=49) repeat it. Page iv describes interpolation
  between calculated points. [Page v](https://iapsop.com/ssoc/1900__dalton___spherical_basis_of_astrology.pdf#page=47) explains the omitted
  digits, duplicate columns, exact right ascension used for calculation and
  correction from geographic to geocentric latitude before lookup.
- **Screened separately.** The Rosicrucian Fellowship's
  [*Simplified Scientific Tables of Houses*, copyright Mrs. Max Heindel, 1919](https://archive.org/download/Book1964LouisMacNeiceAstrology/Book_1919_%20Heindel_Simplified%20scientific%20tables%20of%20houses.pdf#page=1),
  covers 25°–60°. The [notice on p. 2](https://archive.org/download/Book1964LouisMacNeiceAstrology/Book_1919_%20Heindel_Simplified%20scientific%20tables%20of%20houses.pdf#page=2) explains a southern
  lookup. I excluded this scan because I found no specification of the system or ε.

## Sample and method

Dalton prints 35 integer latitudes from 22° to 56° N, with MC at each degree from
0° through 360° (360 distinct columns after removing repeats and the
[closing 24h](https://iapsop.com/ssoc/1900__dalton___spherical_basis_of_astrology.pdf#page=115)).
The southern instructions transform the northern entries. They supply no additional
independently printed values. To cover the printed range within the requested
sample size, I took both endpoints and three interior latitudes (**22°, 31°,
41°, 51° and 56° N**), and every fifteenth
MC degree from 0° to 345°. This spans the day at the actual printed times, from
00:00:00 through 23:04:46. The times are unevenly spaced. The sample covers
120 of 12,600 distinct latitude/time pairs.

1. I read the [scan](https://iapsop.com/ssoc/1900__dalton___spherical_basis_of_astrology.pdf#page=50) by latitude into the
   [transcription](../23-probes/E/dalton.csv). I checked every entry twice against
   the images, first re-entering by house in a different column order at higher
   magnification and comparing the two readings, then comparing the expanded
   values with the abbreviated type and sign changes in paired columns. Both
   readings initially encoded the same two sign headers incorrectly at 18h.
   Enlarged views of [p. 51, column 1](https://iapsop.com/ssoc/1900__dalton___spherical_basis_of_astrology.pdf#page=99) confirmed Capricorn
   for 11 and Aquarius for 12. I corrected and rechecked all ten affected entries
   against the images and revisited every discrepancy over one unit.
2. The CSV gives the printed page, one-based column, MC in degrees from Aries,
   local sidereal time (LST), north latitude and houses in print order. Sign codes
   in order are `Ar Ta Ge Cn Le Vi Li Sc Sg Cp Aq Pi`. For example, `Cn9:08` is
   9°08′ Cancer, and `Le3.2` is 3.2° Leo. A digit alone in a minor column inherits
   the last whole degree, with sign changes taken from the page.
3. I linked [`chart.cpp`](../../src/astro/chart.cpp) unchanged and called the same
   `mdc::astro::HouseCusps` as [`mdcHouseCusps`](../../src/astro/mdc_astro.cpp#L224-L238).
   I used θ = printed LST seconds × 15″, Dalton's ε, the row's numerical latitude
   directly and sign origin 0. Each result reported Placidus. Applying table B to
   the row label would correct it twice. This tests the spherical calculation at
   fixed inputs. It does not test the public wrapper's geography or time conversion.
   **No date or era split applies.** The single fixed obliquity is the only epoch
   parameter. No TT, UT, ΔT, nutation or ephemeris enters the comparison.
4. Subtract the printed longitude from the unrounded library longitude, wrapping
   to the shortest signed difference. One unit is 1′ for house 1 and 0.1° = 6′
   for 11, 12, 2 and 3. Half a unit is the nearest-rounding tolerance. Use a
   strict absolute difference **greater than** one unit for the list below.
   Count MC once per column as a separate check of the integer-degree grid.
   No opposite cusp was counted as another observation.

## Agreement at the printed LST

The signed mean, RMS and signed difference at the largest absolute deviation
are in arcminutes. The last two columns count entries within half a unit and
beyond one unit, respectively.

| House | N | Mean ′ | RMS ′ | Worst ′ | Latitude and LST of worst | ≤ ½ | > 1 |
|---|---:|---:|---:|---:|---|---:|---:|
| 11 | 120 | +0.198 | 2.491 | +7.061 | 56° 18:00:00 | 95 | 3 |
| 12 | 120 | +0.240 | 3.584 | −15.656 | 56° 21:09:52 | 84 | 8 |
| 1 (Ascendant) | 120 | 0.000 | 0.335 | ±0.986 | 31° 00:00:00 (+), 12:00:00 (−) | 106 | 0 |
| 2 | 120 | −0.240 | 3.584 | +15.656 | 56° 14:50:08 | 84 | 8 |
| 3 | 120 | −0.198 | 2.491 | −7.061 | 56° 18:00:00 | 95 | 3 |
| Intermediate only | 480 | 0.000 | 3.086 | ±15.656 | 56° houses 2 and 12 above | 358 | 22 |
| All five | 600 | 0.000 | 2.765 | ±15.656 | same pair | 464 | 22 |
| 10 (MC heading) | 24 | 0.000 | 0.062 | ±0.116 | all latitudes, see below | 24 | 0 |

The MC extremes occur at 00:55:14 and 12:55:14 (−), 11:04:46 and 23:04:46 (+).
The integer-degree MC is a column index. Its small residual measures the
round-trip through printed LST. The 600 body entries include symmetric pairs
whose residuals cancel in the mean. At the five latitudes in ascending order,
the counts over one unit are 0, 0, 6, 4 and 12 out of 120 each.

### Every difference larger than one printed unit

The printed values retain their signs. Library degrees run from 0° Aries.
All 22 use the 6′ unit. If the library is first rounded to the printed grid,
only the four rows exceeding 1.5 units still differ by more than one step.

| Page | LST | °N | House | Printed | Library ° | Difference ′ | Units |
|---:|---|---:|---:|---|---:|---:|---:|
| 2 | 00:00:00 | 41 | 2 | Le 8.7° | 128.59200 | -6.480 | -1.080 |
| 10 | 02:50:08 | 41 | 3 | Li 12.0° | 192.11523 | +6.914 | +1.152 |
| 12 | 03:51:16 | 56 | 3 | Li 24.9° | 204.79903 | -6.058 | -1.010 |
| 23 | 08:08:44 | 56 | 11 | Vi 5.1° | 155.20097 | +6.058 | +1.010 |
| 26 | 09:09:52 | 41 | 11 | Vi 18.0° | 167.88477 | -6.914 | -1.152 |
| 34 | 12:00:00 | 41 | 12 | Sc 21.3° | 231.40800 | +6.480 | +1.080 |
| 37 | 12:55:14 | 56 | 2 | Cp 17.2° | 287.34500 | +8.700 | +1.450 |
| 40 | 13:51:38 | 51 | 12 | Sg 9.6° | 249.70451 | +6.270 | +1.045 |
| 42 | 14:50:08 | 41 | 2 | Pi 4.9° | 335.00922 | +6.553 | +1.092 |
| 42 | 14:50:08 | 56 | 2 | Aq 27.6° | 327.86094 | +15.656 | +2.609 |
| 48 | 16:54:52 | 51 | 12 | Cp 22.3° | 292.42113 | +7.268 | +1.211 |
| 48 | 16:54:52 | 56 | 12 | Cp 17.0° | 287.24153 | +14.492 | +2.415 |
| 51 | 18:00:00 | 56 | 11 | Cp 15.9° | 286.01768 | +7.061 | +1.177 |
| 51 | 18:00:00 | 56 | 12 | Aq 7.9° | 308.04816 | +8.889 | +1.482 |
| 51 | 18:00:00 | 56 | 2 | Ta 22.1° | 51.95184 | -8.889 | -1.482 |
| 51 | 18:00:00 | 56 | 3 | Ge 14.1° | 73.98232 | -7.061 | -1.177 |
| 53 | 19:05:08 | 51 | 2 | Ge 7.7° | 67.57887 | -7.268 | -1.211 |
| 53 | 19:05:08 | 56 | 2 | Ge 13.0° | 72.75847 | -14.492 | -2.415 |
| 59 | 21:09:52 | 41 | 12 | Ar 25.1° | 24.99078 | -6.553 | -1.092 |
| 59 | 21:09:52 | 56 | 12 | Ta 2.4° | 32.13906 | -15.656 | -2.609 |
| 62 | 22:08:22 | 51 | 2 | Cn 20.4° | 110.29549 | -6.270 | -1.045 |
| 64 | 23:04:46 | 56 | 12 | Ge 12.8° | 72.65500 | -8.700 | -1.450 |

### Checks on the disagreements

- **Time rounding.** I also set θ to the right ascension of each exact MC grid
  longitude λ, `atan2(cos ε sin λ, cos λ)`. The largest LST change was 0.4294 s
  (e.g. at 11:04:46). The largest cusp change was 0.160′ (house 1 at 56° N, 19:05:08).
  The same 22 entries exceeded one unit.
- **Direct test of the definition.** I used the seasonal-hour formula on
  [p. 55](https://diposit.ub.edu/server/api/core/bitstreams/2135774b-76f4-4530-b9a7-ce47ea715798/content#page=23) in the reverse direction, without a cusp solver.
  At longitude λ compute α by the same right-ascension formula and
  `Δ = asin(tan φ tan ε sin α)`. In degrees the implied θ is
  `α − n(15° + Δ/6)` for houses 10, 11, 12, 1 with n = 0, 2, 4, 6,
  and `α − 180° + n(15° − Δ/6)` for 2, 3 with n = 4, 2.
  This function increases along each unwrapped branch here because
  `|tan φ tan ε| < 1` and `|dΔ/dα| ≤ |tan φ tan ε|`. Evaluating it one unit to
  either side of each printed value excluded the target meridian in exactly
  the same 22 cases. Substituting the computed cusps recovered the requested
  meridian within 0.000001″ in all 624 checks. This is an arithmetic check
  against the definition, separate from the independent historical evidence.

## What this means

The table supports the library's identification of Placidus. Every sampled
Ascendant lies within one printed minute. Some intermediate entries lie farther
from the definition than rounding the time and longitude can explain. The book
describes interpolation, but the scan alone cannot establish the cause of each
difference. Adjusting the solver to reproduce those entries would move it away
from the stated geometry. These figures measure agreement with Dalton's sample.
They give no accuracy bound for the rest of the table, polar fallback, Porphyry
or Whole Sign.

## Reproduction and provenance

From the repository root, with `$E` a scratch directory holding the inputs, run

```sh
E="$TMPDIR/p23/E"
clang++ -std=c++17 -Wall -Wextra -O2 -Isrc src/astro/chart.cpp _analysis/23-probes/E/probe.cpp -o "$E/probe"
python3 _analysis/23-probes/E/compare.py "$E/probe" "$E/residuals.csv"
```

[Probe](../23-probes/E/probe.cpp) and [comparison](../23-probes/E/compare.py)
use the C++ and Python standard libraries. Source revision
`21337aac4d523573d39427ce4d64e463f5de81be`. PDFs fetched **2026-12-17**.
The scan and raw results stay in task E's scratch directory.

| File | Bytes | SHA-256 |
|---|---:|---|
| [Dalton, IAPSOP scan](https://iapsop.com/ssoc/1900__dalton___spherical_basis_of_astrology.pdf) | 60,509,140 | `9c59b718daec69fea3429cce8d762d5fb7c3e6b9a2e02557886fbd01671b35c9` |
| [Casulleras & Hogendijk, Universitat de Barcelona](https://diposit.ub.edu/server/api/core/bitstreams/2135774b-76f4-4530-b9a7-ce47ea715798/content) | 1,414,519 | `40b800802a094031fe2bf71d850f265a62b9b3e1f0416250bc9e7fe4be5e46fa` |
| [Houlding, authorized chapter extract](https://skyscript.co.uk/temples/Chapter8.pdf) | 817,019 | `81ba0dd7f8b67c586aee08ecef40bad5506a206c748df6cac9009943cea8b798` |
| [Heindel, Internet Archive scan, excluded](https://archive.org/download/Book1964LouisMacNeiceAstrology/Book_1919_%20Heindel_Simplified%20scientific%20tables%20of%20houses.pdf) | 5,401,705 | `21e0d0095dab0af79b4dad3e6601306702c4eb1b93e63f0ab56e51a06eef8dd2` |
| [Transcription](../23-probes/E/dalton.csv) | 6,626 | `cf033d1e244404aef59f2b30f1598eeff300a49bf1529bbf049447be4d3de3be` |
| [House implementation](../../src/astro/chart.cpp) | 6,161 | `cc7aa883f757b6d866f58815942689e5fbb44ca319d974e2c9441cb757891233` |
