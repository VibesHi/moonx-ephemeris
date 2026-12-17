# B · USNO event times, 1700–2100

## What this means

Across **all 19,839 primary phases**, the library gives times **3.04 s early on average**,
with **25.30 s RMS** against the printed UT1 minute. For **all 1,604 equinoxes and solstices**,
the corresponding figures are **2.74 s early** and **28.12 s RMS**. An exact prediction would
still show about **17.32 s RMS** against this reference.

- The earlier 2020–2030 result reproduces exactly at 507/545 phases in the same minute.
  Its RMS is 17.85 s. The full range gives 16,538/19,839 (83.36%).
- Through 2055 the phase RMS is 19.12 s. All 17,612 phases are within 60 s of the label,
  though 1,806 fall outside the rounding window. From 2056 through 2100 the RMS rises to 53.01 s.
  In 2100 the mean is −87.31 s in UT1, yet the phase times agree with an independent JPL-based
  calculation in TT to 2.98 s RMS. Changing the lunar theory alone would leave most of this gap.
- At seven sites on 81 sampled dates, the **2,118 rises and sets** have **17.62 s RMS**.
  Two Minsk events round across midnight. Tromsø has two sunrises and two moonsets on one UT1 day.
  The [site results](#site-results) describe calculations for a standard horizon. Weather and
  terrain can change the times an observer sees.
- **Lunar days** start at a new moon or a moonrise. Both boundary types are measured here.
  No separate lunar-day measurement is needed. This says nothing about numbering or date assignment.

## What USNO prints

USNO's [API documentation](https://aa.usno.navy.mil/data/api) gives **1700 through 2100 inclusive**
for each of the three services, including *Complete Sun and Moon Data for One Day*. The dates
are Gregorian. USNO calls its [phase times](https://aa.usno.navy.mil/data/MoonPhases) Universal
Time. The department's [definition of UT](https://aa.usno.navy.mil/faq/UT) identifies that as
**UT1**. The API defines the time zone as local time minus UT1 and explicitly labels the one-day
example UT1. One seasons example says UTC, but the [seasons service](https://aa.usno.navy.mil/data/Earth_Seasons)
explicitly offers “Universal Time (UT1)”. I used zone zero and no daylight saving throughout.

**Rounding.** In [Hohenkerk & Hilton, p. S197](https://aa.usno.navy.mil/downloads/reports/HohenkerkHilton2011.pdf#page=4),
the almanac offices explicitly group the vernal equinox, solar and lunar rises and sets, and
lunar phases as “given to the nearest minute”. USNO also says on its [rise/set table page](https://aa.usno.navy.mil/data/mrst)
that “rise/set times are printed only to the nearest minute”. These describe the publication
practice. Neither the [API specification](https://aa.usno.navy.mil/data/api) nor its
[change log](https://aa.usno.navy.mil/data/api_changelog) specifies the formatter or tie rule
for these JSON endpoints. I therefore checked the convention against the actual data.

For 1955–2004, the interval covered by the successive five-year observations in
[NASA Goddard's Table 2](https://eclipse.gsfc.nasa.gov/SEcat5/deltat.html), I converted the
independent TT roots below to UT1 by linear interpolation of those observations. With the USNO
label centred at the printed minute, **1,237 of 2,474** phase differences were negative. The mean was
+0.10 s and the RMS 17.69 s. Moving the centre 30 s later, as truncation would require, gives
34.74 s RMS.
For 200 seasons the mean was −2.42 s and the two RMS values were 17.14 and 36.59 s.
For the 2,118 sampled rises and sets across 1700–2100 the library's RMS against the printed
minute is 17.62 s, versus 34.51 s with a 30 s shift.
The data support nearest-minute rounding. The observation table serves only to distinguish
a 30 s shift, and does not specify the ΔT of the API.

### Reading the numbers

The residual in seconds is **unrounded library UT1 − USNO HH:MM:00** on an absolute timeline.
Positive means late. RMS includes the mean. Worst retains the sign of the largest absolute
difference. Dates and times in the last column are USNO's. Within 30 s counts absolute differences
≤30 s. Same minute rounds the library instant to the nearest absolute UT1 minute, carrying across
midnight. With no exact half-minute ties, these two tests necessarily agree. Both are shown.

For a library that exactly recovered the instants USNO rounded, **both shares would be 100%**
and the largest absolute difference at most 30 s. If the seconds within a minute are uniform,
the expected mean is zero, the mean absolute difference 15 s and the RMS
`60 / √12 = 17.32 s`. This is a statistical floor. A finite sample can fall below it.
Even a consistent 3 s offset gives about 5% different labels. For a single residual *r*, the difference
from USNO's unprinted instant lies between *r* − 30 and *r* + 30 s.

## Results by USNO year

The full-range table comes first. The next four use the 1700s, 1800s, 1900s and 2000s,
then 2100 stands alone so the end of the range is visible. Phase and season rows are complete.
Rise and set rows cover **81 dates × 7 sites** only, 20 dates per hundred years and one in 2100.
Each N counts timed matches. Bold rows pool their four subtypes.

### 1700–2100

| Event | N | Mean s | RMS s | Worst s | Within 30 s | Same minute | USNO time of worst and event or site |
|---|---:|---:|---:|---:|---:|---:|---|
| **Phases** | 19839 | -3.04 | 25.30 | -116.23 | 16538 (83.36%) | 83.36% | 2100-11-02 03:16 New Moon |
| New Moon | 4960 | -3.40 | 25.51 | -116.23 | 4120 (83.06%) | 83.06% | 2100-11-02 03:16 |
| First Quarter | 4959 | -2.38 | 25.30 | -109.44 | 4099 (82.66%) | 82.66% | 2096-09-24 18:16 |
| Full Moon | 4960 | -3.11 | 25.08 | -111.80 | 4144 (83.55%) | 83.55% | 2100-05-23 17:27 |
| Last Quarter | 4960 | -3.25 | 25.29 | -115.07 | 4175 (84.17%) | 84.17% | 2098-07-21 13:36 |
| **Seasons** | 1604 | -2.74 | 28.12 | -139.81 | 1192 (74.31%) | 74.31% | 2097-12-21 02:39 December solstice |
| March equinox | 401 | -7.87 | 30.16 | -130.76 | 287 (71.57%) | 71.57% | 2098-03-20 01:42 |
| June solstice | 401 | -6.49 | 27.53 | -112.73 | 309 (77.06%) | 77.06% | 2091-06-21 01:20 |
| September equinox | 401 | +1.87 | 27.51 | -112.34 | 298 (74.31%) | 74.31% | 2100-09-22 22:02 |
| December solstice | 401 | +1.55 | 27.18 | -139.81 | 298 (74.31%) | 74.31% | 2097-12-21 02:39 |
| Sunrise | 541 | -1.62 | 17.60 | +35.07 | 520 (96.12%) | 96.12% | 2071-12-12 09:58 65N |
| Sunset | 540 | +1.74 | 17.58 | +47.80 | 517 (95.74%) | 95.74% | 2069-06-28 22:55 65N |
| Moonrise | 519 | +2.78 | 17.60 | +37.25 | 501 (96.53%) | 96.53% | 1898-11-01 14:49 65N |
| Moonset | 518 | -1.55 | 17.70 | -36.41 | 496 (95.75%) | 95.75% | 1969-04-22 02:52 60N |
| All rises and sets | 2118 | +0.33 | 17.62 | +47.80 | 2034 (96.03%) | 96.03% | 2069-06-28 22:55 65N Sunset |

### 1700–1799

| Event | N | Mean s | RMS s | Worst s | Within 30 s | Same minute | USNO time of worst and event or site |
|---|---:|---:|---:|---:|---:|---:|---|
| **Phases** | 4947 | +5.03 | 20.61 | +53.98 | 4185 (84.60%) | 84.60% | 1701-08-04 09:26 New Moon |
| New Moon | 1237 | +4.90 | 20.62 | +53.98 | 1052 (85.04%) | 85.04% | 1701-08-04 09:26 |
| First Quarter | 1236 | +5.93 | 21.33 | +50.36 | 1024 (82.85%) | 82.85% | 1703-07-21 17:42 |
| Full Moon | 1237 | +4.35 | 20.36 | +51.26 | 1055 (85.29%) | 85.29% | 1701-03-24 09:10 |
| Last Quarter | 1237 | +4.96 | 20.12 | +48.45 | 1054 (85.21%) | 85.21% | 1712-03-29 18:20 |
| **Seasons** | 400 | +1.61 | 23.81 | +78.09 | 312 (78.00%) | 78.00% | 1718-12-22 02:26 December solstice |
| March equinox | 100 | -2.13 | 25.58 | +65.77 | 72 (72.00%) | 72.00% | 1704-03-20 13:49 |
| June solstice | 100 | -0.22 | 22.25 | -59.83 | 82 (82.00%) | 82.00% | 1784-06-20 20:52 |
| September equinox | 100 | +5.16 | 22.00 | -57.07 | 82 (82.00%) | 82.00% | 1792-09-22 09:01 |
| December solstice | 100 | +3.62 | 25.17 | +78.09 | 76 (76.00%) | 76.00% | 1718-12-22 02:26 |
| Sunrise | 133 | +1.39 | 16.70 | -32.95 | 130 (97.74%) | 97.74% | 1719-05-07 03:44 60N |
| Sunset | 133 | +1.69 | 17.78 | +42.90 | 128 (96.24%) | 96.24% | 1771-06-22 23:03 65N |
| Moonrise | 128 | +3.59 | 17.41 | +32.71 | 124 (96.88%) | 96.88% | 1713-12-24 11:02 65N |
| Moonset | 128 | -2.30 | 17.34 | -32.21 | 124 (96.88%) | 96.88% | 1748-02-20 04:13 Tromsø |

### 1800–1899

| Event | N | Mean s | RMS s | Worst s | Within 30 s | Same minute | USNO time of worst and event or site |
|---|---:|---:|---:|---:|---:|---:|---|
| **Phases** | 4947 | +0.35 | 19.24 | +48.67 | 4372 (88.38%) | 88.38% | 1899-10-18 22:04 Full Moon |
| New Moon | 1236 | +0.26 | 19.77 | +46.67 | 1075 (86.97%) | 86.97% | 1889-05-29 17:19 |
| First Quarter | 1237 | +1.32 | 18.89 | +47.47 | 1101 (89.01%) | 89.01% | 1895-11-24 07:18 |
| Full Moon | 1237 | -0.07 | 19.01 | +48.67 | 1091 (88.20%) | 88.20% | 1899-10-18 22:04 |
| Last Quarter | 1237 | -0.12 | 19.27 | +47.95 | 1105 (89.33%) | 89.33% | 1890-12-04 13:26 |
| **Seasons** | 400 | -1.56 | 23.53 | -61.36 | 314 (78.50%) | 78.50% | 1810-06-22 03:56 June solstice |
| March equinox | 100 | -10.59 | 24.84 | -52.08 | 76 (76.00%) | 76.00% | 1814-03-21 05:43 |
| June solstice | 100 | -5.28 | 22.60 | -61.36 | 81 (81.00%) | 81.00% | 1810-06-22 03:56 |
| September equinox | 100 | +4.99 | 22.86 | -59.37 | 83 (83.00%) | 83.00% | 1814-09-23 16:47 |
| December solstice | 100 | +4.65 | 23.76 | +52.81 | 74 (74.00%) | 74.00% | 1885-12-21 15:27 |
| Sunrise | 133 | -2.47 | 18.06 | -31.97 | 126 (94.74%) | 94.74% | 1819-07-13 03:57 Greenwich |
| Sunset | 133 | +1.28 | 17.43 | +35.34 | 127 (95.49%) | 95.49% | 1827-06-08 22:39 65N |
| Moonrise | 128 | +3.63 | 18.36 | +37.25 | 123 (96.09%) | 96.09% | 1898-11-01 14:49 65N |
| Moonset | 130 | -1.47 | 17.09 | -35.13 | 125 (96.15%) | 96.15% | 1871-08-28 23:04 Tromsø |

### 1900–1999

| Event | N | Mean s | RMS s | Worst s | Within 30 s | Same minute | USNO time of worst and event or site |
|---|---:|---:|---:|---:|---:|---:|---|
| **Phases** | 4948 | +0.95 | 18.15 | +48.52 | 4637 (93.71%) | 93.71% | 1901-09-28 05:35 Full Moon |
| New Moon | 1237 | +0.41 | 18.28 | +41.74 | 1163 (94.02%) | 94.02% | 1904-02-16 11:04 |
| First Quarter | 1237 | +1.27 | 18.36 | +41.95 | 1150 (92.97%) | 92.97% | 1903-10-28 08:32 |
| Full Moon | 1237 | +0.97 | 18.13 | +48.52 | 1152 (93.13%) | 93.13% | 1901-09-28 05:35 |
| Last Quarter | 1237 | +1.16 | 17.82 | +41.12 | 1172 (94.75%) | 94.75% | 1902-07-28 05:14 |
| **Seasons** | 400 | +1.76 | 23.10 | +62.21 | 313 (78.25%) | 78.25% | 1962-09-23 12:35 September equinox |
| March equinox | 100 | -2.82 | 25.21 | -59.48 | 71 (71.00%) | 71.00% | 1942-03-21 06:11 |
| June solstice | 100 | -2.60 | 21.10 | +55.91 | 83 (83.00%) | 83.00% | 1909-06-22 02:05 |
| September equinox | 100 | +6.34 | 24.34 | +62.21 | 76 (76.00%) | 76.00% | 1962-09-23 12:35 |
| December solstice | 100 | +6.15 | 21.47 | -54.36 | 83 (83.00%) | 83.00% | 1918-12-22 15:42 |
| Sunrise | 136 | -3.21 | 18.27 | +33.44 | 129 (94.85%) | 94.85% | 1942-01-21 09:33 Tromsø |
| Sunset | 135 | +1.36 | 16.69 | +35.79 | 131 (97.04%) | 97.04% | 1956-05-27 22:02 65N |
| Moonrise | 126 | +2.36 | 17.87 | +31.93 | 120 (95.24%) | 95.24% | 1900-05-13 20:15 65N |
| Moonset | 132 | -1.74 | 18.39 | -36.41 | 126 (95.45%) | 95.45% | 1969-04-22 02:52 60N |

### 2000–2099

| Event | N | Mean s | RMS s | Worst s | Within 30 s | Same minute | USNO time of worst and event or site |
|---|---:|---:|---:|---:|---:|---:|---|
| **Phases** | 4947 | -17.62 | 36.90 | -115.07 | 3344 (67.60%) | 67.60% | 2098-07-21 13:36 Last Quarter |
| New Moon | 1237 | -18.21 | 36.93 | -111.34 | 830 (67.10%) | 67.10% | 2098-03-03 04:04 |
| First Quarter | 1237 | -17.26 | 36.74 | -109.44 | 824 (66.61%) | 66.61% | 2096-09-24 18:16 |
| Full Moon | 1237 | -16.88 | 36.62 | -106.32 | 846 (68.39%) | 68.39% | 2099-12-27 13:00 |
| Last Quarter | 1236 | -18.14 | 37.32 | -115.07 | 844 (68.28%) | 68.28% | 2098-07-21 13:36 |
| **Seasons** | 400 | -11.87 | 37.81 | -139.81 | 253 (63.25%) | 63.25% | 2097-12-21 02:39 December solstice |
| March equinox | 100 | -14.91 | 40.25 | -130.76 | 68 (68.00%) | 68.00% | 2098-03-20 01:42 |
| June solstice | 100 | -17.18 | 39.16 | -112.73 | 63 (63.00%) | 63.00% | 2091-06-21 01:20 |
| September equinox | 100 | -7.87 | 36.20 | -106.94 | 57 (57.00%) | 57.00% | 2091-09-22 17:52 |
| December solstice | 100 | -7.51 | 35.43 | -139.81 | 65 (65.00%) | 65.00% | 2097-12-21 02:39 |
| Sunrise | 133 | -2.82 | 17.24 | +35.07 | 129 (96.99%) | 96.99% | 2071-12-12 09:58 65N |
| Sunset | 133 | +2.81 | 18.23 | +47.80 | 125 (93.98%) | 93.98% | 2069-06-28 22:55 65N |
| Moonrise | 132 | +1.27 | 16.57 | +32.98 | 130 (98.48%) | 98.48% | 2071-12-12 22:04 65N |
| Moonset | 124 | -0.99 | 17.79 | -34.30 | 118 (95.16%) | 95.16% | 2019-11-25 12:53 Tromsø |

### 2100

| Event | N | Mean s | RMS s | Worst s | Within 30 s | Same minute | USNO time of worst and event or site |
|---|---:|---:|---:|---:|---:|---:|---|
| **Phases** | 50 | -87.31 | 88.87 | -116.23 | 0 (0.00%) | 0.00% | 2100-11-02 03:16 New Moon |
| New Moon | 13 | -95.01 | 95.59 | -116.23 | 0 (0.00%) | 0.00% | 2100-11-02 03:16 |
| First Quarter | 12 | -82.21 | 83.85 | -108.93 | 0 (0.00%) | 0.00% | 2100-12-08 12:11 |
| Full Moon | 12 | -86.49 | 88.12 | -111.80 | 0 (0.00%) | 0.00% | 2100-05-23 17:27 |
| Last Quarter | 13 | -85.07 | 87.06 | -111.37 | 0 (0.00%) | 0.00% | 2100-05-01 05:03 |
| **Seasons** | 4 | -91.47 | 93.60 | -112.34 | 0 (0.00%) | 0.00% | 2100-09-22 22:02 September equinox |
| March equinox | 1 | -110.22 | 110.22 | -110.22 | 0 (0.00%) | 0.00% | 2100-03-20 13:05 |
| June solstice | 1 | -73.81 | 73.81 | -73.81 | 0 (0.00%) | 0.00% | 2100-06-21 05:33 |
| September equinox | 1 | -112.34 | 112.34 | -112.34 | 0 (0.00%) | 0.00% | 2100-09-22 22:02 |
| December solstice | 1 | -69.50 | 69.50 | -69.50 | 0 (0.00%) | 0.00% | 2100-12-21 19:52 |
| Sunrise | 6 | +12.83 | 19.13 | +27.90 | 6 (100.00%) | 100.00% | 2100-12-31 09:02 60N |
| Sunset | 6 | -2.60 | 21.04 | -28.89 | 6 (100.00%) | 100.00% | 2100-12-31 16:01 Greenwich |
| Moonrise | 5 | +10.12 | 21.65 | +33.29 | 4 (80.00%) | 80.00% | 2100-12-31 19:36 Sydney |
| Moonset | 4 | +9.26 | 21.68 | +35.40 | 3 (75.00%) | 75.00% | 2100-12-31 16:17 Greenwich |

### The earlier comparison and the ΔT boundary

The split follows [accuracy §5.1](../../docs/accuracy.md#51-the-δt-model--the-dominant-long-term-term).
It describes a gradual divergence. The 2020–2030 and final-decade rows overlap the other rows.

| Event | N | Mean s | RMS s | Worst s | Within 30 s | Same minute | USNO time of worst and event or site |
|---|---:|---:|---:|---:|---:|---:|---|
| Phases 1700–2055 | 17612 | +2.16 | 19.12 | +53.98 | 15806 (89.75%) | 89.75% | 1701-08-04 09:26 New Moon |
| Seasons 1700–2055 | 1424 | +1.73 | 23.70 | +80.93 | 1114 (78.23%) | 78.23% | 2035-03-20 19:02 March equinox |
| Phases 2020–2030 | 545 | +4.49 | 17.85 | +38.03 | 507 (93.03%) | 93.03% | 2021-11-04 21:14 New Moon |
| Seasons 2020–2030 | 44 | +7.51 | 25.04 | +65.76 | 35 (79.55%) | 79.55% | 2028-12-21 08:19 December solstice |
| Phases 2056–2100 | 2227 | -44.11 | 53.01 | -116.23 | 732 (32.87%) | 32.87% | 2100-11-02 03:16 New Moon |
| Seasons 2056–2100 | 180 | -38.07 | 51.05 | -139.81 | 78 (43.33%) | 43.33% | 2097-12-21 02:39 December solstice |
| Phases 2091–2100 | 495 | -76.70 | 78.92 | -116.23 | 0 (0.00%) | 0.00% | 2100-11-02 03:16 New Moon |
| Seasons 2091–2100 | 40 | -80.10 | 83.51 | -139.81 | 0 (0.00%) | 0.00% | 2097-12-21 02:39 December solstice |

The worst phase is the **2100-11-02 new moon**. The library gives 03:14:03.77 versus 03:16.
The worst season is the **2097-12-21 solstice**, 02:36:40.19 versus 02:39. Even allowing
the full rounding interval, these are at least 86.2 s and 109.8 s early respectively.
The largest rise/set difference in the sample is **sunset at 65° N, 0° on 2069-06-28**,
22:55:47.80 versus 22:55. The largest lunar one is **moonrise at the same site on 1898-11-01**,
14:49:37.25 versus 14:49.

## What ΔT contributes

The [library's convention](../../docs/conventions.md#3-conventions-this-library-fixes) uses
Espenak–Meeus internally. I mapped the UT1 calendar to the API's uniform seconds
using `t = (JD_UT1 − 2451545) × 86400 + 64`. This treats its civil input as UT1 for this
comparison. There is no leap-second count, DUT1 correction or pre-applied ΔT in the input.
I evaluated `mdc::DeltaTSeconds((t − 64)/86400)` at each returned event.

**USNO does not give a ΔT series for these endpoints** in the service notes, API specification
or responses reviewed. Its `deltaT` field belongs to local solar eclipse circumstances. The
constant annual prediction discussed in the 2011 paper concerns a printed almanac edition.
Neither supplies a conversion for these APIs. A direct USNO TT comparison would require it.

To separate the timing terms I solved the same geocentric angles in **TT** using JPL DE441 and
IAU SOFA independently of the library. Write *J* for that TT root, *U* for the printed USNO UT1
minute, *M* for the library UT1 event and *D* for its model ΔT. All quantities use the same origin.

- **TT difference** = (*M* + *D*) − *J*. This compares the library to the JPL-based calculation.
- **Implied** = *J* − *U*. It contains USNO's effective clock offset, minute rounding and any
  difference between USNO's event calculation and the independent one.
- **Difference** = implied − model. Added to the TT difference it recovers *M* − *U* exactly
  before display rounding. The first three numeric columns after N are event-weighted means.
  The final three statistics concern the TT difference. The date identifies the corresponding
  USNO event.

| Events | Years | N | Model s | Implied s | Difference s | TT mean s | TT RMS s | TT worst s | USNO date of TT worst |
|---|---|---:|---:|---:|---:|---:|---:|---:|---|
| Phases | 1700–2100 | 19839 | 40.72 | 37.37 | -3.36 | +0.32 | 3.02 | -16.93 | 2020-03-09 17:48 Full Moon |
| Phases | 1700–1799 | 4947 | 13.39 | 18.04 | +4.65 | +0.38 | 3.05 | -11.65 | 1768-03-18 16:00 New Moon |
| Phases | 1800–1899 | 4947 | 4.63 | 4.47 | -0.16 | +0.50 | 3.06 | -13.21 | 1879-04-06 22:25 Full Moon |
| Phases | 1900–1999 | 4948 | 32.17 | 32.88 | +0.71 | +0.24 | 2.99 | +12.23 | 1946-05-30 20:49 New Moon |
| Phases | 2000–2099 | 4947 | 111.06 | 93.27 | -17.79 | +0.17 | 2.96 | -16.93 | 2020-03-09 17:48 Full Moon |
| Phases | 2100 | 50 | 203.84 | 116.26 | -87.58 | +0.27 | 2.98 | -7.05 | 2100-12-01 13:02 New Moon |
| Phases | 1700–2055 | 17612 | 26.39 | 28.18 | +1.79 | +0.37 | 3.03 | -16.93 | 2020-03-09 17:48 Full Moon |
| Phases | 2056–2100 | 2227 | 154.05 | 110.00 | -44.05 | -0.06 | 2.94 | +12.16 | 2060-04-30 10:11 New Moon |
| Seasons | 1700–2100 | 1604 | 40.77 | 37.02 | -3.74 | +1.01 | 14.60 | +51.28 | 1962-09-23 12:35 September equinox |
| Seasons | 1700–1799 | 400 | 13.39 | 18.24 | +4.85 | -3.25 | 14.49 | +47.06 | 1704-03-20 13:49 March equinox |
| Seasons | 1800–1899 | 400 | 4.61 | 4.16 | -0.45 | -1.10 | 13.52 | +37.13 | 1868-09-22 18:31 September equinox |
| Seasons | 1900–1999 | 400 | 32.24 | 31.04 | -1.20 | +2.97 | 14.84 | +51.28 | 1962-09-23 12:35 September equinox |
| Seasons | 2000–2099 | 400 | 111.19 | 93.87 | -17.33 | +5.46 | 15.52 | +48.29 | 2035-03-20 19:02 March equinox |
| Seasons | 2100 | 4 | 204.05 | 115.54 | -88.52 | -2.95 | 11.29 | +14.80 | 2100-12-21 19:52 December solstice |
| Seasons | 1700–2055 | 1424 | 26.42 | 27.77 | +1.35 | +0.38 | 14.46 | +51.28 | 1962-09-23 12:35 September equinox |
| Seasons | 2056–2100 | 180 | 154.26 | 110.23 | -44.03 | +5.96 | 15.69 | -39.83 | 2083-06-21 02:44 June solstice |

For 2056–2100, the inferred offset relative to the model averages **−44.05 s from phases**
and **−44.03 s from seasons**. The TT means differ by about 6 s. The agreement in the inferred
offsets points to a common clock contribution. The individual implied values cannot identify
USNO's ΔT law. Even independent uniform rounding alone would put about 2.45 s of standard
error on a 50-phase annual mean and 8.66 s on a four-season mean.

### How the independent TT check works

[USNO defines the phases](https://aa.usno.navy.mil/faq/moon_phases) by apparent ecliptic longitude
differences of 0°, 90°, 180° and 270°. The diagnostic uses geocentric reception at TT converted
to TDB with SOFA `iauDtdb`, DE441 barycentric positions at iterated emission times, the receiving
Earth's velocity for `iauAb`, then `iauEcm06` for the mean ecliptic of date. Longitude nutation
cancels in Moon minus Sun. The solar crossings add `iauNut06a`'s Δψ. I solved from the label
as a starting estimate and checked the final angle divided by angular speed, below 0.001 s
in every case. This checks numerical convergence only. The calculation omits gravitational light
deflection and time delay. It also retains the library's own true-of-date Moon versus apparent
Moon convention difference in the measured TT residual.

## Rise and set

I used the five locations in [accuracy §3](../../docs/accuracy.md#3-riseset), taking the exact
coordinates from [the generator](../../tests/gen_usno_goldens.py), and chose the Greenwich
meridian for both added latitudes. Latitude and east longitude in degrees are Greenwich
(51.48, 0), Minsk (53.9006, 27.559), Sydney (−33.8688, 151.2093), Quito (−0.1807, −78.4678),
Tromsø (69.6496, 18.956), 60N (60, 0) and 65N (65, 0).

For each complete decade the [sampler](../23-probes/B/fetch.py) takes one day in each half,
cycling the month and day and covering all 12 months. It starts at 1700-01-01 and adds
2100-12-31. All sites use the same dates. These are 567 site-days, with four possible event
types each. A repeated date across sites does not give seven independent samples of lunar phase.

[USNO's technical definitions](https://aa.usno.navy.mil/faq/RST_defs) use the “upper limb”
at a level, unobstructed sea-level horizon. They specify the “average apparent radius of the Sun
(16 arcminutes)” and “atmospheric refraction at the horizon (34 arcminutes)”. Thus the solar
centre is at −50′. For the Moon the geocentric zenith distance is 90.5666° plus “Moon's apparent
angular radius” minus “Moon's horizontal parallax”. The whole disk counts even when the limb
is dark. The library uses the same fixed 34′, corrects the lunar altitude for parallax first,
and tests the topocentric centre at −(34′ + asin(1737.4 km / distance)). Its spherical
parallax correction is approximate. No additional limb or refraction correction was applied.

Across 567 site-days and four event types, USNO printed no event in 152 cases, one event in
2,114 cases and two events in 2 cases. A single midnight call gave a different count in
four cases. With overlapping windows and assignment by **rounded UT1 date**, all 2,268 counts matched.

- **Minsk, 1848-04-26.** The library's moonrise at 23:59:54.41 rounds to USNO's 00:00 on
  April 27. The timing falls outside the sampled printed day.
- **Minsk, 1871-08-28.** USNO lists moonset at 00:00. The library's crossing is at
  23:59:56.97 the previous evening. USNO lists no moonset on August 27. The −3.03 s residual is included.
- **Tromsø, 1900-05-13.** USNO lists sunrise at 00:06 and 23:57, and moonset at 00:05
  and 23:44. The midnight call returns only the first of each. A window starting at noon
  recovers the second sunrise (+14.52 s) and second moonset (+13.02 s). All four events
  appear in the timing scores.

### Site results

Rise and set pooled separately for each body at each site. Each row covers the same 81 sampled days.

| Event | N | Mean s | RMS s | Worst s | Within 30 s | Same minute | USNO time of worst and event or site |
|---|---:|---:|---:|---:|---:|---:|---|
| Greenwich Sun | 162 | -1.07 | 17.42 | -32.17 | 154 (95.06%) | 95.06% | 2013-06-14 03:43 Sunrise |
| Greenwich Moon | 156 | -0.94 | 17.44 | +35.40 | 152 (97.44%) | 97.44% | 2100-12-31 16:17 Moonset |
| Minsk Sun | 162 | -1.45 | 15.30 | -32.64 | 159 (98.15%) | 98.15% | 1956-05-27 01:51 Sunrise |
| Minsk Moon | 155 | +1.34 | 17.49 | -32.16 | 151 (97.42%) | 97.42% | 1948-06-04 14:53 Moonset |
| Sydney Sun | 162 | +1.28 | 17.19 | -31.34 | 161 (99.38%) | 99.38% | 1984-09-01 20:13 Sunrise |
| Sydney Moon | 157 | +1.71 | 18.37 | +33.29 | 152 (96.82%) | 96.82% | 2100-12-31 19:36 Moonrise |
| Quito Sun | 162 | -0.19 | 18.38 | -30.71 | 158 (97.53%) | 97.53% | 1984-09-01 11:11 Sunrise |
| Quito Moon | 153 | +1.44 | 16.75 | +31.14 | 151 (98.69%) | 98.69% | 2069-06-28 06:21 Moonset |
| Tromsø Sun | 109 | +2.12 | 17.67 | +33.44 | 102 (93.58%) | 93.58% | 1942-01-21 09:33 Sunrise |
| Tromsø Moon | 123 | -0.51 | 17.69 | -35.13 | 116 (94.31%) | 94.31% | 1871-08-28 23:04 Moonset |
| 60N Sun | 162 | +1.60 | 17.43 | +33.63 | 154 (95.06%) | 95.06% | 2013-06-14 21:24 Sunset |
| 60N Moon | 156 | +0.16 | 17.49 | -36.41 | 150 (96.15%) | 96.15% | 1969-04-22 02:52 Moonset |
| 65N Sun | 162 | -1.23 | 19.48 | +47.80 | 149 (91.98%) | 91.98% | 2069-06-28 22:55 Sunset |
| 65N Moon | 137 | +0.92 | 18.33 | +37.25 | 125 (91.24%) | 91.24% | 1898-11-01 14:49 Moonrise |

### How much the rise and set times depend on ΔT

A horizon crossing also depends on Earth rotation. Simply subtracting a clock offset from the
event would be wrong. To gauge sensitivity, I moved the position evaluation **90 s earlier**
at fixed UT1 rotation, roughly the size of the phase clock discrepancy at the end of the range.
I shifted the scan start back 90 s, advanced longitude by the corresponding change in
`mdcGmst`, then restored the 90 s to the output. The rotation correction at the resulting event
agreed with that at the start to within 0.001 sidereal second. These are changes from the
ordinary library results in a sensitivity test. They do not estimate USNO's actual corrections.

| Event | N | Mean s | RMS s | Worst s | USNO time and site |
|---|---:|---:|---:|---:|---|
| Sunrise | 541 | -0.24 | 0.29 | -1.15 | 1763-07-27 23:35 Tromsø |
| Sunset | 540 | -0.25 | 0.29 | -0.93 | 2063-01-17 11:48 Tromsø |
| Moonrise | 519 | -3.30 | 4.22 | -22.87 | 1984-09-01 14:59 Tromsø |
| Moonset | 518 | -3.48 | 4.40 | -20.39 | 1971-10-06 11:05 Tromsø |

## Measurement and reproducibility

- I built the unmodified public library at `21337aac4d523573d39427ce4d64e463f5de81be`
  (3.3.0, Apple clang 21, C++17, `-O2`). The small bridge only exposes the internal ΔT value.
- One `mdcPhasesInRange` call padded from 1699-12-01 to 2101-02-01 avoided endpoint seeding.
  The 1700–2100 sequence matched every USNO row in order, same kind and within a day.
  For seasons, `mdcNextSunLongitude` searched from ten days before each label for the appropriate
  multiple of 90°. Only equinoxes and solstices were used. No apsides were scored.
- `mdcSunRiseSet` and `mdcMoonRiseSet` used explicit midnight-to-midnight UT1 windows.
  The probe checked the returned date, coordinates, time zone and absence of DST. It retained
  these results first, then scanned again with starts 12 h earlier and later, merging same-kind
  crossings within 1 s. It recorded the event count in the single call and across the three
  windows. For timing, it kept unrounded events in [midnight − 30 s, next midnight − 30 s),
  matching in time order by USNO date, site, body and direction. It ignored transit and twilight.

### Input provenance

USNO API **4.0.1**. Sizes and SHA-256 below cover concatenated cache files, without delimiters,
in increasing year order or in date and site order as listed above. The seasons generator
re-serialized JSON. Its digest matches [the checked-in header](../../tests/goldens/usno_seasons.h).
The detailed `manifest.tsv` has the URL, fetch date from cache mtime, byte count and hash per file.
Its 1,371 rows plus header total 233,760 B, SHA-256
`f6fa696add41b1a6fa2d04f4ccd25e34af4e26765071b34c1bf47573ef185c2d`.

| USNO endpoint | Files and fetch dates in 2026 | Bytes | SHA-256 |
|---|---|---:|---|
| [Phases](https://aa.usno.navy.mil/api/moon/phases/year?year=1700) `?year=Y` | 12 on Sep 2, 4 on Sep 3, 385 on Dec 17 | 2,503,550 | `4aeffd37ff8dac91d7c226d4c604a76654b0311050971f55e3d478b0ec14fd96` |
| [Seasons](https://aa.usno.navy.mil/api/seasons?year=1700) `?year=Y` | 401 on Oct 20 | 215,606 | `285c9a8010428c9c832dcce37d1e16ea3d3257e6482f467927be7af93f64ad58` |
| [One day](https://aa.usno.navy.mil/api/rstt/oneday?date=1700-01-01&coords=51.48,0.0&tz=0) `?date=YYYY-MM-DD&coords=lat,lon&tz=0` | 567 on Dec 17 | 708,386 | `ead7c0a39b5ab89903dc37731c58b182377583705e17e6a8f72ce5d37a10621e` |

I also checked the adjacent Minsk dates [1848-04-27](https://aa.usno.navy.mil/api/rstt/oneday?date=1848-04-27&coords=53.9006,27.559&tz=0)
and [1871-08-27](https://aa.usno.navy.mil/api/rstt/oneday?date=1871-08-27&coords=53.9006,27.559&tz=0)
on 2026-12-17. These two responses, excluded from the sample, together have 2,458 B
and SHA-256 `9d39900c0a7292bf805f7b78d8fe19e1344308331597aaf72fdfddb69e1cf5c2` in that order.

I reused 417 cached responses. The 954 new API reads ran serially at most once per second.
The 16 cached phase years were 1997, 2020–2030, 2055, 2070, 2085 and 2100. As the snapshots
span several months, a future revision of USNO's predictions could give different results.

- [JPL DE441](https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/linux_m13000p17000.441)
  shared slice, 2026-12-16, bytes 1019848688–1490189119 inclusive, 470,340,432 B,
  SHA-256 `e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b`.
- [IAU SOFA C 2023-10-11, long-name ZIP](https://www.iausofa.org/2023-10-11c),
  2026-12-17, 3,686,708 B, SHA-256 `375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538`.
  The official `t_sofa_c` validation passed.
- [NASA Goddard ΔT](https://eclipse.gsfc.nasa.gov/SEcat5/deltat.html), Table 2,
  [text capture](../19-data-provenance/data-provenance-src/sources/astrology/nasa-SE-deltat.txt)
  dated 2026-12-03, 4,700 B, SHA-256 `98d1ae8e2de860bfe78b77c07978d842cceb0364e8fc29939f5ea12f6a9f0360`.

### Reproduce from the repository root

Python 3.12 with NumPy 2.4.2 was used. All results and cached downloads stay in B's scratch
directory. [Probe sources](../23-probes/B/) use the existing test cache read-only.

```bash
W="$TMPDIR"  # any scratch directory holding p23/ and de441/
B="$W/p23/B"
P=_analysis/23-probes/B
bash "$P/build.sh" "$B" "$W/p23/sofa_dl/sofa_c-20231011.zip"
python3 -B "$P/fetch.py" "$B"
python3 -B "$P/measure.py" "$B"
python3 -B "$P/clock_check.py" "$B" "$W/de441/de441_rec125225_182977.bin"
python3 -B "$P/tables.py" "$B"
```
