# A · Event times against JPL DE441 and IAU SOFA

17 December 2026 · MDC 3.3.0 at `21337aa` · [Probe](../23-probes/A/) · [Reference](R-chain.md#using-the-reference) · [Conventions](../../docs/conventions.md)

## What this means

- **From 1700 through 2100, every primary Moon phase was within 17 seconds and every equinox and solstice within 52 seconds** of the DE441 + SOFA crossing at the same Terrestrial Time (TT). For all twelve tropical signs, the corresponding limits were **57 s for the Sun and 7 s for the Moon**. For the thirteen constellation signs they were **62 s and 8 s**.
- **Over the whole supported interval**, the measured ceilings rounded up to whole seconds are **26 s for phases, 173 s for seasons, 189 s for the Sun and 16 s for the Moon at 30° signs**. For the thirteen signs the ceilings rise to **776 s and 74 s**. Both extremes occur at the ancient Scorpius boundary. Its longitude is unusually sensitive to how the ecliptic is carried back to 1875.
- **NAOJ’s minute is closer to JPL for 513 of D’s 541 planetary outliers**. For the two largest disagreements, Venus in 2016 and Neptune in 1920, JPL supports the library. Both planets were behind the Sun. They account for much of the apparent modern discrepancy.
- At three low and middle latitude sites, the rises and sets returned in the sampled years differed by **under 1 s RMS**. This measures timing when the API supplies an event. [W1](W1-local-events.md) checks which events it misses.

These are observed differences from a specified ephemeris and reduction. Ancient Earth rotation, future civil clocks and the accuracy of the underlying orbits impose separate limits. The millisecond target applies to locating the reference roots.

[Event results](#phase-and-sign-results) · [Minutes](#what-a-clock-shows) · [Method](#how-the-times-were-compared) · [Rates](#position-and-rate-checks) · [Planets](#which-planetary-times-does-jpl-support) · [Rise and set](#rise-and-set) · [Reproduction](#inputs-and-reproduction)

## Phase and sign results

I timed **2,043,437 distinct crossings** in a continuous sweep of the API domain, including every year between the requested samples. Seasons are already in the solar 30° count. “Full” spans −40 to +10 Julian centuries of engine time, JD TT 990545.539522 to 2816795.050597 (−2001-12-03 00:57 to 3000-01-08 13:13). “−2000…limit” begins on −2000-01-01. The API stops eight days into 3000. No result extrapolates through the rest of that year.

Errors are **library TT minus reference TT**, in seconds. Positive means late. The mean is signed, RMS includes bias, and worst is the signed error of greatest magnitude. Counts weight each event once within each row. Grouping and dates use the reference instant on the proleptic Gregorian calendar with astronomical years (0000 = 1 BC). Times at the extrema are shown to the nearest second. The planetary tables retain NAOJ’s own date labels. “Sun 13” and “Moon 13” refer to the sign of the point at the body’s longitude on the ecliptic, irrespective of latitude.

| Group | N | Mean s | RMS s | Worst s | Reference TT at worst | Same UT min | Same TT min |
|---|---:|---:|---:|---:|---|---:|---:|
| Full · Phases | 247,371 | -0.21 | 4.33 | -25.629 | -1060-12-31 17:11:00 First | 94.34% | 94.41% |
| Full · Sun 30° | 60,001 | -2.33 | 38.58 | -188.591 | -1938-05-23 17:36:38 60° | 56.69% | 56.79% |
| Full · Seasons | 20,001 | -2.24 | 38.52 | +172.001 | -1390-03-22 08:00:47 0° | 56.22% | 56.15% |
| Full · Moon 30° | 802,112 | -0.77 | 2.76 | -15.719 | -1865-07-17 01:37:04 150° | 96.52% | 96.49% |
| Full · Sun 13 | 64,999 | +5.49 | 68.83 | +775.158 | -1988-09-26 13:08:00 Scorpius | 55.93% | 55.74% |
| Full · Moon 13 | 868,954 | -0.17 | 5.23 | +73.710 | -1993-07-23 21:05:41 Scorpius | 95.48% | 95.54% |
| −2000…limit · Phases | 247,367 | -0.21 | 4.32 | -25.629 | -1060-12-31 17:11:00 First | 94.34% | 94.41% |
| −2000…limit · Sun 30° | 60,000 | -2.33 | 38.58 | -188.591 | -1938-05-23 17:36:38 60° | 56.69% | 56.79% |
| −2000…limit · Seasons | 20,000 | -2.23 | 38.52 | +172.001 | -1390-03-22 08:00:47 0° | 56.22% | 56.16% |
| −2000…limit · Moon 30° | 802,100 | -0.77 | 2.76 | -15.719 | -1865-07-17 01:37:04 150° | 96.52% | 96.49% |
| −2000…limit · Sun 13 | 64,998 | +5.49 | 68.83 | +775.158 | -1988-09-26 13:08:00 Scorpius | 55.93% | 55.74% |
| −2000…limit · Moon 13 | 868,940 | -0.17 | 5.23 | +73.710 | -1993-07-23 21:05:41 Scorpius | 95.48% | 95.54% |
| 1700…2100 · Phases | 19,839 | +0.32 | 3.02 | -16.929 | 2020-03-09 17:48:54 Full | 96.23% | 96.03% |
| 1700…2100 · Sun 30° | 4,812 | +1.25 | 14.48 | +56.289 | 2003-02-19 02:01:17 330° | 81.86% | 80.78% |
| 1700…2100 · Seasons | 1,604 | +1.01 | 14.60 | +51.284 | 1962-09-23 12:35:45 180° | 81.55% | 79.24% |
| 1700…2100 · Moon 30° | 64,328 | +0.09 | 1.41 | -6.831 | 1984-02-17 04:32:48 150° | 98.20% | 98.16% |
| 1700…2100 · Sun 13 | 5,213 | +1.24 | 14.53 | +61.207 | 2003-02-16 15:11:43 Aquarius | 81.39% | 80.16% |
| 1700…2100 · Moon 13 | 69,689 | +0.09 | 1.41 | -7.433 | 1984-02-16 09:27:38 Leo | 98.12% | 98.20% |
| 1900…2100 · Phases | 9,945 | +0.20 | 2.98 | -16.929 | 2020-03-09 17:48:54 Full | 96.43% | 96.08% |
| 1900…2100 · Sun 30° | 2,412 | +4.42 | 14.88 | +56.289 | 2003-02-19 02:01:17 330° | 81.63% | 80.14% |
| 1900…2100 · Seasons | 804 | +4.18 | 15.16 | +51.284 | 1962-09-23 12:35:45 180° | 80.60% | 78.61% |
| 1900…2100 · Moon 30° | 32,244 | +0.23 | 1.43 | -6.831 | 1984-02-17 04:32:48 150° | 98.09% | 98.09% |
| 1900…2100 · Sun 13 | 2,613 | +4.55 | 14.85 | +61.207 | 2003-02-16 15:11:43 Aquarius | 81.13% | 79.56% |
| 1900…2100 · Moon 13 | 34,931 | +0.23 | 1.43 | -7.433 | 1984-02-16 09:27:38 Leo | 98.11% | 98.13% |

### What a clock shows

Round both instants independently to the nearest minute, with 30 seconds rounding up. Compare the whole date and minute. “Same UT min” inverts the **same library ΔT** for the reference and compares it with the original library UT. “Same TT min” rounds on TT directly. The position of the rounding threshold changes between clocks. A fixed whole-minute time-zone shift preserves the match.

For 1700–2100 the shared UT clock shows **19,091 of 19,839 phases** and **1,308 of 1,604 seasons** in the reference minute. Every one of the 748 phase flips occurred with a gap under 30 s. On 2020-03-09 the full Moon came at **17:47:25.18** by the library and **17:47:42.11** by the reference on that clock. They print as 17:47 and 17:48. On TT, 17:48:36.87 and 17:48:53.79 both print as 17:49. An error of 5 s can likewise cross a rounding threshold. Over the full domain even the rounded UT date changed for 9 phases.

These percentages answer a different question from [B’s USNO comparison](B-usno.md). B found 83.36% of phases in USNO’s printed UT minute with the publishers’ different clocks. Its independent 1700–2100 TT rows reproduce the 3.02 s phase and 14.60 s season RMS here. Differences in adopted ΔT, especially after 2055, can move a UT label even if the two TT instants agree.

### Results by era

<details>
<summary>Phases by era</summary>

| Group | N | Mean s | RMS s | Worst s | Reference TT at worst | Same UT min | Same TT min |
|---|---:|---:|---:|---:|---|---:|---:|
| -2001…-1001 | 49,477 | -1.73 | 5.86 | -25.629 | -1060-12-31 17:11:00 First | 91.94% | 92.23% |
| -1000…-1 | 49,473 | +0.53 | 4.39 | -18.530 | -0996-12-07 14:53:07 New | 94.16% | 94.21% |
| 0…999 | 49,474 | -1.94 | 4.04 | -19.229 | 0489-03-04 11:20:43 Full | 94.62% | 94.65% |
| 1000…1699 | 34,631 | +1.89 | 3.73 | +16.889 | 1154-05-21 06:54:30 New | 95.11% | 95.00% |
| 1700…1899 | 9,894 | +0.44 | 3.06 | -13.206 | 1879-04-06 22:24:41 Full | 96.03% | 95.98% |
| 1900…1999 | 4,948 | +0.24 | 2.99 | +12.230 | 1946-05-30 20:49:47 New | 96.12% | 96.38% |
| 2000…2100 | 4,997 | +0.17 | 2.96 | -16.929 | 2020-03-09 17:48:54 Full | 96.74% | 95.78% |
| 2101…2499 | 19,739 | +0.90 | 3.20 | +15.271 | 2238-11-22 18:10:44 Full | 95.80% | 95.96% |
| 2500…3000 | 24,738 | +0.54 | 3.51 | -18.088 | 2993-02-27 19:00:36 Full | 95.18% | 95.28% |

</details>

<details>
<summary>Sun 30° by era</summary>

| Group | N | Mean s | RMS s | Worst s | Reference TT at worst | Same UT min | Same TT min |
|---|---:|---:|---:|---:|---|---:|---:|
| -2001…-1001 | 12,001 | +12.60 | 60.15 | -188.591 | -1938-05-23 17:36:38 60° | 30.96% | 31.39% |
| -1000…-1 | 12,000 | -26.55 | 47.85 | -142.249 | -0432-05-22 19:58:22 60° | 39.46% | 38.98% |
| 0…999 | 12,000 | +11.65 | 29.32 | -97.902 | 0054-05-22 07:18:59 60° | 61.58% | 61.41% |
| 1000…1699 | 8,400 | -6.89 | 19.50 | -69.762 | 1205-06-21 23:15:19 90° | 73.75% | 74.45% |
| 1700…1899 | 2,400 | -1.95 | 14.07 | +47.058 | 1704-03-20 13:49:28 0° | 82.08% | 81.42% |
| 1900…1999 | 1,200 | +3.20 | 14.08 | +51.284 | 1962-09-23 12:35:45 180° | 82.33% | 80.75% |
| 2000…2100 | 1,212 | +5.64 | 15.64 | +56.289 | 2003-02-19 02:01:17 330° | 80.94% | 79.54% |
| 2101…2499 | 4,788 | +1.81 | 15.84 | +63.010 | 2240-02-19 14:02:26 330° | 78.38% | 78.59% |
| 2500…3000 | 6,000 | -11.47 | 21.12 | -73.408 | 2665-12-21 22:53:45 270° | 71.47% | 72.60% |

</details>

<details>
<summary>Seasons by era</summary>

| Group | N | Mean s | RMS s | Worst s | Reference TT at worst | Same UT min | Same TT min |
|---|---:|---:|---:|---:|---|---:|---:|
| -2001…-1001 | 4,001 | +13.54 | 59.44 | +172.001 | -1390-03-22 08:00:47 0° | 31.89% | 31.14% |
| -1000…-1 | 4,000 | -26.26 | 47.52 | +122.669 | -0996-12-20 23:44:50 270° | 39.58% | 39.65% |
| 0…999 | 4,000 | +11.54 | 30.21 | +96.737 | 0486-12-20 22:19:32 270° | 60.08% | 60.25% |
| 1000…1699 | 2,800 | -7.14 | 20.59 | -69.762 | 1205-06-21 23:15:19 90° | 71.71% | 72.50% |
| 1700…1899 | 800 | -2.17 | 14.01 | +47.058 | 1704-03-20 13:49:28 0° | 82.50% | 79.88% |
| 1900…1999 | 400 | +2.97 | 14.84 | +51.284 | 1962-09-23 12:35:45 180° | 80.25% | 78.00% |
| 2000…2100 | 404 | +5.37 | 15.48 | +48.290 | 2035-03-20 19:03:54 0° | 80.94% | 79.21% |
| 2101…2499 | 1,596 | +1.41 | 15.83 | -52.502 | 2460-12-21 04:59:54 270° | 79.26% | 78.45% |
| 2500…3000 | 2,000 | -11.95 | 21.56 | -73.408 | 2665-12-21 22:53:45 270° | 70.05% | 71.80% |

</details>

<details>
<summary>Moon 30° by era</summary>

| Group | N | Mean s | RMS s | Worst s | Reference TT at worst | Same UT min | Same TT min |
|---|---:|---:|---:|---:|---|---:|---:|
| -2001…-1001 | 160,432 | -1.23 | 4.06 | -15.719 | -1865-07-17 01:37:04 150° | 94.45% | 94.45% |
| -1000…-1 | 160,419 | -1.96 | 3.24 | -11.977 | -0211-01-27 11:04:25 120° | 95.66% | 95.44% |
| 0…999 | 160,420 | -1.27 | 2.37 | -10.257 | 0063-07-13 06:12:33 120° | 96.93% | 96.93% |
| 1000…1699 | 112,293 | +0.92 | 1.74 | +7.942 | 1174-02-07 07:31:40 270° | 97.66% | 97.66% |
| 1700…1899 | 32,084 | -0.05 | 1.39 | +6.591 | 1839-04-12 10:21:34 0° | 98.32% | 98.23% |
| 1900…1999 | 16,042 | +0.14 | 1.41 | -6.831 | 1984-02-17 04:32:48 150° | 97.96% | 98.13% |
| 2000…2100 | 16,202 | +0.32 | 1.45 | -5.979 | 2020-04-06 21:17:26 180° | 98.22% | 98.06% |
| 2101…2499 | 64,008 | +0.66 | 1.57 | +7.525 | 2325-04-10 14:08:33 330° | 97.82% | 97.98% |
| 2500…3000 | 80,212 | -0.69 | 1.81 | -8.335 | 2992-02-08 08:24:49 120° | 97.53% | 97.60% |

</details>

<details>
<summary>Sun 13 by era</summary>

| Group | N | Mean s | RMS s | Worst s | Reference TT at worst | Same UT min | Same TT min |
|---|---:|---:|---:|---:|---|---:|---:|
| -2001…-1001 | 13,000 | +45.29 | 140.35 | +775.158 | -1988-09-26 13:08:00 Scorpius | 26.56% | 27.15% |
| -1000…-1 | 13,000 | -21.50 | 49.90 | +215.370 | -0996-10-11 08:18:09 Scorpius | 39.45% | 39.06% |
| 0…999 | 12,999 | +11.94 | 28.96 | +104.977 | 0439-12-29 06:35:05 Capricornus | 61.87% | 61.44% |
| 1000…1699 | 9,100 | -6.35 | 19.21 | +70.139 | 1151-01-08 15:31:46 Capricornus | 74.04% | 73.40% |
| 1700…1899 | 2,600 | -2.07 | 14.20 | -45.151 | 1893-02-14 10:07:07 Aquarius | 81.65% | 80.77% |
| 1900…1999 | 1,300 | +3.19 | 13.95 | +43.287 | 1909-03-11 14:14:12 Pisces | 82.46% | 81.00% |
| 2000…2100 | 1,313 | +5.89 | 15.68 | +61.207 | 2003-02-16 15:11:43 Aquarius | 79.82% | 78.14% |
| 2101…2499 | 5,187 | +2.18 | 15.91 | +61.334 | 2240-02-20 10:10:18 Aquarius | 78.70% | 79.29% |
| 2500…3000 | 6,500 | -10.40 | 20.77 | -67.662 | 2665-12-09 01:42:58 Ophiuchus | 71.82% | 71.77% |

</details>

<details>
<summary>Moon 13 by era</summary>

| Group | N | Mean s | RMS s | Worst s | Reference TT at worst | Same UT min | Same TT min |
|---|---:|---:|---:|---:|---|---:|---:|
| -2001…-1001 | 173,802 | +1.41 | 10.66 | +73.710 | -1993-07-23 21:05:41 Scorpius | 89.74% | 89.75% |
| -1000…-1 | 173,787 | -1.60 | 3.45 | +16.819 | -0975-10-16 23:23:44 Scorpius | 95.23% | 95.41% |
| 0…999 | 173,787 | -1.25 | 2.35 | -10.189 | 0063-07-15 01:09:25 Virgo | 96.84% | 96.92% |
| 1000…1699 | 121,651 | +0.92 | 1.74 | +8.264 | 1281-03-27 00:01:56 Pisces | 97.64% | 97.70% |
| 1700…1899 | 34,758 | -0.05 | 1.40 | +6.502 | 1839-04-11 17:17:57 Pisces | 98.14% | 98.27% |
| 1900…1999 | 17,377 | +0.14 | 1.42 | -7.433 | 1984-02-16 09:27:38 Leo | 98.01% | 98.11% |
| 2000…2100 | 17,554 | +0.32 | 1.45 | -6.262 | 2020-03-10 00:52:42 Virgo | 98.21% | 98.15% |
| 2101…2499 | 69,341 | +0.66 | 1.57 | +7.762 | 2325-04-10 17:30:24 Aquarius | 97.90% | 97.83% |
| 2500…3000 | 86,897 | -0.68 | 1.81 | -8.164 | 2991-01-20 11:01:33 Gemini | 97.64% | 97.67% |

</details>

## How the times were compared

**Public calls.** [timing.cpp](../23-probes/A/timing.cpp) walks ten adjoining 500-Julian-year intervals. It takes the unmodified answers from `mdcPhasesInRange` in batches of 1,024, `mdcNextSunLongitude` at successive 30° targets, `mdcNextZodiacIngress`, `mdcNextSunZodiacConstellation` and `mdcNextMoonZodiacConstellation`. Continuing 60 s after a result avoids rediscovering it. Each lunar 30° target was also passed to `mdcNextMoonLongitude` from the same start. The two public solvers differed by at most 0.02070 s. The tables use the dedicated ingress call. Return codes, finite roots, angular order, time order, gaps and the reference sign at both ends of each interval were checked. The sequence check spans interval joins. No interval or large residual was discarded.

**Clock.** The API counts engine seconds. With the [64 s epoch bridge](../../src/math/utils.h) and [the library’s own polynomial](../../src/math/deltat.cpp), the conversion used for each answer is

```text
u = t_engine − 64                                      (s from J2000 noon UT)
s = u + mdc::DeltaTSeconds(u / 86400)                   (s from J2000 noon TT)
JD_TT = 2451545 + s / 86400
error_s = s − (JD_reference − 2451545) × 86400
```

This aligns the time argument of the positions. The solar routine’s internal shift stays in the test. For a public position at reference TT, four fixed-point corrections invert this bridge and the forward error must be under 0.00004 s. The first part of the domain precedes the nominal −1999 start of the ΔT fit. Its use there is a shared clock convention.

**Hand check.** For the 2000-01-06 new Moon, `t_engine = 454474.743409`, so `u = 454410.743409`. The polynomial argument `(u/86400 − 14)/365.24217` is −0.0239310165 years from 2000. Substituting it into the 1986–2005 piece gives ΔT = 63.851960 s. Adding gives 454474.595369 s TT, JD 2451550.260122632. The reference gives JD 2451550.260211774, or 454482.297286 s TT, inside [R’s independent bisection bracket](R-chain.md#using-the-reference). Subtraction gives **−7.701917 s**.

**Reference directions.** All solves use R’s unchanged `Chain::at(JD_TT)` and `Epoch::apparent` in the true ecliptic and equinox of date. R uses DE441 for the light-time vectors and observer velocity, SOFA for the time argument, light corrections and IAU 2006/2000A frame. The default `Disk::Horizons` is used throughout. It suppresses solar bending on blocked rays, as [R verified](R-chain.md#what-horizons-supplies-and-how-it-was-checked). It makes no disk choice relevant to the Sun or foreground Moon. The shipped planet calculation keeps bending across the disk. Its answers enter unchanged on the library side. No reference solve here uses `KeepBending`.

**Event equations.** The wrapped local residual is body longitude minus target longitude, taken on the branch near zero. The phase targets are apparent solar longitude plus 0°, 90°, 180° and 270°. The tropical targets are 0°, 30°, …, 330°. Seasons are the four multiples of 90° in the latter solar set. The library uses the instantaneous geometric Moon in its true-of-date frame. The reference uses the apparent Moon throughout, including phases.

**Moving boundaries.** The inputs are the [Delporte lines in study 22, R1](../22-constellations.md#9-results-2026-12-16) under the [published latitude-zero convention](../../docs/conventions.md). For Aries through Pisces the B1875 lines, in order, are

| Aries | Taurus | Gemini | Cancer | Leo | Virgo | Libra | Scorpius | Ophiuchus | Sagittarius | Capricornus | Aquarius | Pisces |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1h40m | 3h17m | 5h53m | 7h53m | 9h15m | 11h31m | 14h15m | −20° southbound | 16h16m | 17h36m | 20h00m | 21h52m | −4° northbound |

At each trial date, map a point `(cos L, sin L, 0)` from the mean ecliptic of date to the B1875 mean equator with `iauPmat06(B1875) × transpose(iauEcm06(date))`. SOFA `iauEpb2jd` sets B1875. Iterate L on the transformed RA or declination, differentiating the point along the ecliptic, checking the crossing direction and requiring a coordinate residual below 3×10⁻¹⁵ rad. Add R’s longitude nutation to express the moving start in the same frame as the body. The approximate J2000 starts in study 22, advanced by 1.4° per century, only seed this iteration. No library boundary or precession code enters it. The library starts are read separately to diagnose their errors. [W5](W5-rates-cycles-constellations.md#sign-changes) finds the same event counts. Its alternative end-to-end comparison includes an FK4 transformation and a geometric Moon.

**Numerical check.** Each public time seeds a separate two-sided reference bracket, initially ±32 s for the Moon and ±256 s for the Sun. A moving-boundary bracket can expand fivefold. A secant estimate is checked by fresh evaluations either side, repeating if necessary. Every final bracket changed sign across less than 0.8 ms. Interpolating inside and re-evaluating the reference gave an angular miss equivalent to under 0.021 ms. The interval-end tests and cyclic counts rely on monotone motion for these five families. The planetary pairs use D’s event inventory.

### Position and rate checks

For a body moving at **v degrees/day** relative to the target, an arcsecond corresponds to **24/v seconds**. The first-order prediction is `24 × (target error − body error) / v`, using signed longitude errors in arcseconds at the reference root. Rates are secants across the initial successful reference bracket. For phases the target error is the Sun’s, for the thirteen signs it is the moving start’s, and for fixed targets it is zero.

All columns below give RMS except “Max solver”. The first two columns are position errors. The next two convert each term to seconds separately. “Combined” uses their signed difference for each event before pooling. “Solver” is the library’s angular miss at its own answer divided by the reference rate. “Unexplained” is the remaining time error after subtracting both prediction and solver term. It includes curvature, rate differences and numerical resolution. The RMS components are correlated.

| Group | Body ″ | Target ″ | Body s | Target s | Combined s | Solver s | Max solver s | Unexplained s |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Full · Phases | 1.533 | 1.582 | 2.973 | 3.126 | 3.690 | 2.50678 | 9.16539 | 0.00004 |
| Full · Sun 30° | 1.584 | 0.000 | 38.577 | 0.000 | 38.577 | 0.00001 | 0.00015 | 0.00087 |
| Full · Moon 30° | 1.534 | 0.000 | 2.760 | 0.000 | 2.760 | 0.00007 | 0.02068 | 0.00003 |
| Full · Sun 13 | 1.582 | 2.578 | 38.423 | 61.095 | 68.829 | 0.00001 | 0.00015 | 0.00150 |
| Full · Moon 13 | 1.536 | 2.577 | 2.764 | 4.708 | 5.228 | 0.00002 | 0.00224 | 0.00005 |
| 1900…2100 · Phases | 0.813 | 0.607 | 1.554 | 1.200 | 1.949 | 2.36839 | 9.05256 | 0.00003 |
| 1900…2100 · Sun 30° | 0.614 | 0.000 | 14.884 | 0.000 | 14.884 | 0.00000 | 0.00000 | 0.00027 |
| 1900…2100 · Moon 30° | 0.802 | 0.000 | 1.429 | 0.000 | 1.429 | 0.00005 | 0.00738 | 0.00002 |
| 1900…2100 · Sun 13 | 0.614 | 0.001 | 14.849 | 0.016 | 14.848 | 0.00000 | 0.00001 | 0.00028 |
| 1900…2100 · Moon 13 | 0.804 | 0.001 | 1.434 | 0.001 | 1.434 | 0.00002 | 0.00181 | 0.00002 |
| Scorpius · Sun 13 | 1.525 | 8.612 | 36.050 | 203.302 | 197.543 | 0.00001 | 0.00008 | 0.00402 |
| Scorpius · Moon 13 | 1.535 | 8.603 | 2.761 | 15.715 | 15.175 | 0.00002 | 0.00088 | 0.00015 |
| Pisces · Sun 13 | 1.624 | 3.143 | 39.208 | 76.046 | 76.231 | 0.00001 | 0.00007 | 0.00215 |
| Pisces · Moon 13 | 1.518 | 3.147 | 2.735 | 5.754 | 5.580 | 0.00002 | 0.00098 | 0.00005 |

- **Fixed targets agree with [R’s position errors](R-chain.md#all-50-julian-centuries).** R’s six-hour grid gives 1.584″ RMS for the Sun and 1.522″ for the apparent Moon. At typical speeds of 0.986° and 13.18° per day these imply about 38.6 s and 2.8 s. The crossing distributions and the varying speeds explain the small differences. The Moon’s geometric-to-apparent shift averages +0.703″ in R’s geometric minus apparent comparison. This can partly cancel the library’s lunar bias near 2000.
- **Phases include a solver error.** Both bodies move. At the worst first quarter the Moon was +3.977″ off and the Sun −4.877″ off. At 10.956°/day that predicts −19.395 s. The public solver left another −6.234 s. [NextPhaseAfter](../../src/core.cpp) uses the mean synodic rate and exits after applying a correction below 60 s, or at its iteration cap. This leaves 2.51 s RMS across the domain and as much as 9.17 s. It matters even in the modern era.
- **The largest thirteen-sign errors come from the reference plane.** At the worst solar entry the Sun differed by +0.771″ and the Scorpius start by +33.618″. At 1.017°/day the prediction is +775.18 s. At the worst lunar entry the same calculation uses −1.350″, +35.197″ and 11.900°/day, giving +73.71 s. Both agree with the measured errors to 0.02 s. Declination varies slowly along the ecliptic there, so a modest tilt difference moves the longitude of intersection much farther.
- **Isolating the cause.** Subtracting each side’s own nutation from the starts leaves up to 35.113″ at Scorpius and 11.742″ at Pisces. The library’s classical P03 angles and SOFA’s Fukushima–Williams angles separate in antiquity, as [W5’s frame check](W5-rates-cycles-constellations.md#start-longitudes) also shows. Over 1900–2100 every mean start agrees within 0.000001″. The remaining small true-start differences include full 2000B versus 2006/2000A nutation. The core Sun and Moon use a shorter nutation series. A tighter crossing solver by itself would scarcely change the ingress results.

### By individual phase, longitude and sign

<details>
<summary>Phases by individual crossing and era</summary>

| Group | N | Mean s | RMS s | Worst s | Reference TT at worst | Same UT min | Same TT min |
|---|---:|---:|---:|---:|---|---:|---:|
| Full · New | 61,843 | -0.27 | 4.60 | +23.441 | -1986-06-01 07:35:10 | 94.08% | 93.95% |
| Full · First | 61,843 | +0.36 | 4.08 | -25.629 | -1060-12-31 17:11:00 | 94.57% | 94.77% |
| Full · Full | 61,842 | -0.70 | 4.64 | -21.896 | -1327-12-19 08:59:16 | 93.94% | 93.93% |
| Full · Last | 61,843 | -0.24 | 3.94 | -19.740 | -1593-03-06 03:24:15 | 94.77% | 94.98% |
| 1700…2100 · New | 4,960 | +0.11 | 3.38 | +13.795 | 2042-04-20 02:20:32 | 95.91% | 95.50% |
| 1700…2100 · First | 4,959 | +0.84 | 2.73 | +11.828 | 1860-12-20 06:10:06 | 96.53% | 96.31% |
| 1700…2100 · Full | 4,960 | +0.10 | 3.32 | -16.929 | 2020-03-09 17:48:54 | 95.65% | 95.75% |
| 1700…2100 · Last | 4,960 | +0.24 | 2.54 | +11.461 | 1771-05-06 19:16:52 | 96.83% | 96.55% |
| 1900…2100 · New | 2,487 | -0.05 | 3.37 | +13.795 | 2042-04-20 02:20:32 | 95.94% | 95.66% |
| 1900…2100 · First | 2,486 | +0.73 | 2.69 | +10.149 | 1925-04-01 08:12:10 | 97.10% | 95.82% |
| 1900…2100 · Full | 2,486 | -0.00 | 3.27 | -16.929 | 2020-03-09 17:48:54 | 95.62% | 96.30% |
| 1900…2100 · Last | 2,486 | +0.14 | 2.49 | -9.778 | 2062-04-01 23:56:35 | 97.06% | 96.54% |
| -2001…-1001 · New | 12,369 | -1.53 | 6.12 | +23.441 | -1986-06-01 07:35:10 | 91.84% | 91.72% |
| -2001…-1001 · First | 12,369 | -1.07 | 5.43 | -25.629 | -1060-12-31 17:11:00 | 92.33% | 93.01% |
| -2001…-1001 · Full | 12,369 | -2.67 | 6.30 | -21.896 | -1327-12-19 08:59:16 | 91.46% | 91.73% |
| -2001…-1001 · Last | 12,370 | -1.65 | 5.54 | -19.740 | -1593-03-06 03:24:15 | 92.13% | 92.46% |
| -1000…-1 · New | 12,369 | +0.56 | 4.66 | -18.530 | -0996-12-07 14:53:07 | 94.05% | 93.69% |
| -1000…-1 · First | 12,368 | +1.12 | 4.31 | +17.451 | -0354-09-03 21:50:32 | 94.20% | 94.70% |
| -1000…-1 · Full | 12,368 | -0.07 | 4.56 | -17.879 | -0996-03-31 22:00:37 | 93.86% | 94.14% |
| -1000…-1 · Last | 12,368 | +0.52 | 3.98 | -17.576 | -0746-12-27 16:35:22 | 94.53% | 94.32% |
| 0…999 · New | 12,368 | -2.07 | 4.34 | -16.784 | 0521-03-26 12:05:59 | 94.18% | 94.24% |
| 0…999 · First | 12,369 | -1.38 | 3.53 | -16.793 | 0295-01-11 05:57:55 | 95.22% | 95.46% |
| 0…999 · Full | 12,369 | -2.30 | 4.50 | -19.229 | 0489-03-04 11:20:43 | 94.11% | 93.65% |
| 0…999 · Last | 12,368 | -1.99 | 3.70 | -16.850 | 0308-01-03 21:43:44 | 94.98% | 95.25% |
| 1000…1699 · New | 8,658 | +1.70 | 3.96 | +16.889 | 1154-05-21 06:54:30 | 94.76% | 94.88% |
| 1000…1699 · First | 8,658 | +2.43 | 3.80 | +13.802 | 1581-05-20 16:43:38 | 94.95% | 94.47% |
| 1000…1699 · Full | 8,657 | +1.60 | 3.92 | +14.873 | 1282-10-25 13:17:02 | 95.08% | 94.52% |
| 1000…1699 · Last | 8,658 | +1.84 | 3.21 | +14.921 | 1284-04-16 13:22:16 | 95.67% | 96.14% |
| 1700…1899 · New | 2,473 | +0.27 | 3.40 | +12.699 | 1858-06-11 14:46:43 | 95.88% | 95.35% |
| 1700…1899 · First | 2,473 | +0.96 | 2.78 | +11.828 | 1860-12-20 06:10:06 | 95.96% | 96.81% |
| 1700…1899 · Full | 2,474 | +0.20 | 3.37 | -13.206 | 1879-04-06 22:24:41 | 95.68% | 95.19% |
| 1700…1899 · Last | 2,474 | +0.34 | 2.58 | +11.461 | 1771-05-06 19:16:52 | 96.60% | 96.56% |
| 1900…1999 · New | 1,237 | +0.04 | 3.37 | +12.230 | 1946-05-30 20:49:47 | 95.55% | 96.12% |
| 1900…1999 · First | 1,237 | +0.77 | 2.67 | +10.149 | 1925-04-01 08:12:10 | 96.69% | 96.04% |
| 1900…1999 · Full | 1,237 | +0.01 | 3.37 | -11.649 | 1987-06-11 20:49:44 | 95.31% | 96.60% |
| 1900…1999 · Last | 1,237 | +0.15 | 2.45 | +8.989 | 1912-04-09 15:23:43 | 96.93% | 96.77% |
| 2000…2100 · New | 1,250 | -0.14 | 3.37 | +13.795 | 2042-04-20 02:20:32 | 96.32% | 95.20% |
| 2000…2100 · First | 1,249 | +0.69 | 2.71 | +9.353 | 2066-03-04 02:50:07 | 97.52% | 95.60% |
| 2000…2100 · Full | 1,249 | -0.02 | 3.18 | -16.929 | 2020-03-09 17:48:54 | 95.92% | 96.00% |
| 2000…2100 · Last | 1,249 | +0.14 | 2.53 | -9.778 | 2062-04-01 23:56:35 | 97.20% | 96.32% |
| 2101…2499 · New | 4,934 | +0.67 | 3.48 | +14.404 | 2446-05-26 02:00:45 | 95.50% | 95.74% |
| 2101…2499 · First | 4,935 | +1.41 | 3.11 | +12.363 | 2443-10-31 01:30:39 | 95.93% | 95.62% |
| 2101…2499 · Full | 4,935 | +0.70 | 3.44 | +15.271 | 2238-11-22 18:10:44 | 95.14% | 95.48% |
| 2101…2499 · Last | 4,935 | +0.81 | 2.72 | +11.413 | 2399-04-28 21:54:51 | 96.64% | 97.00% |
| 2500…3000 · New | 6,185 | +0.37 | 3.80 | +14.208 | 2791-05-25 03:15:07 | 94.91% | 94.37% |
| 2500…3000 · First | 6,185 | +1.07 | 3.38 | +14.928 | 2651-04-19 23:55:40 | 95.31% | 95.57% |
| 2500…3000 · Full | 6,184 | +0.23 | 3.77 | -18.088 | 2993-02-27 19:00:36 | 94.81% | 94.94% |
| 2500…3000 · Last | 6,184 | +0.46 | 3.03 | +15.404 | 2540-03-31 17:23:05 | 95.68% | 96.25% |

</details>

<details>
<summary>Sun 30° by individual crossing and era</summary>

| Group | N | Mean s | RMS s | Worst s | Reference TT at worst | Same UT min | Same TT min |
|---|---:|---:|---:|---:|---|---:|---:|
| Full · 0° | 5,000 | -3.95 | 39.47 | +172.001 | -1390-03-22 08:00:47 | 55.88% | 56.08% |
| Full · 30° | 5,000 | -7.76 | 39.87 | +171.520 | -1390-04-22 17:07:43 | 56.14% | 55.24% |
| Full · 60° | 5,000 | -15.45 | 42.58 | -188.591 | -1938-05-23 17:36:38 | 54.54% | 55.00% |
| Full · 90° | 5,000 | -10.96 | 39.06 | +148.580 | -1390-06-24 15:06:16 | 55.14% | 55.78% |
| Full · 120° | 5,000 | -0.69 | 37.70 | +166.793 | -1390-07-25 14:27:03 | 56.94% | 57.22% |
| Full · 150° | 5,000 | -1.15 | 36.49 | -150.237 | -1883-08-24 10:41:50 | 58.84% | 58.06% |
| Full · 180° | 5,000 | -5.68 | 36.92 | -171.898 | -1883-09-23 04:54:15 | 57.70% | 57.28% |
| Full · 210° | 5,000 | +1.00 | 36.32 | -141.716 | -1883-10-22 15:17:15 | 58.38% | 58.98% |
| Full · 240° | 5,000 | +12.71 | 39.58 | +154.804 | -1186-11-21 08:44:27 | 57.82% | 57.50% |
| Full · 270° | 5,001 | +11.64 | 38.58 | -158.230 | -1811-12-20 01:43:04 | 56.15% | 55.47% |
| Full · 300° | 5,000 | -0.90 | 36.92 | -162.472 | -1810-01-19 01:39:31 | 56.72% | 57.52% |
| Full · 330° | 5,000 | -6.75 | 38.96 | +142.875 | -1391-02-19 02:58:07 | 56.04% | 57.32% |
| 1700…2100 · 0° | 401 | -3.30 | 15.00 | +48.290 | 2035-03-20 19:03:54 | 79.55% | 77.06% |
| 1700…2100 · 30° | 401 | -2.16 | 14.29 | +46.472 | 1704-04-20 03:01:19 | 81.80% | 82.29% |
| 1700…2100 · 60° | 401 | -1.04 | 14.28 | -42.510 | 2091-05-20 17:45:30 | 80.05% | 78.80% |
| 1700…2100 · 90° | 401 | -1.87 | 13.34 | -45.116 | 1739-06-22 00:06:30 | 85.29% | 81.55% |
| 1700…2100 · 120° | 401 | -1.01 | 12.40 | -36.418 | 1739-07-23 10:59:45 | 83.79% | 84.04% |
| 1700…2100 · 150° | 401 | +2.13 | 12.89 | +37.540 | 1821-08-23 12:59:02 | 87.78% | 81.30% |
| 1700…2100 · 180° | 401 | +5.15 | 15.50 | +51.284 | 1962-09-23 12:35:45 | 80.30% | 78.80% |
| 1700…2100 · 210° | 401 | +4.98 | 15.77 | +42.616 | 1962-10-23 21:40:33 | 79.80% | 82.29% |
| 1700…2100 · 240° | 401 | +3.20 | 14.73 | +41.088 | 2085-11-21 14:49:46 | 80.55% | 81.05% |
| 1700…2100 · 270° | 401 | +4.06 | 14.49 | +41.222 | 1718-12-22 02:26:47 | 81.05% | 79.55% |
| 1700…2100 · 300° | 401 | +4.43 | 15.16 | +45.093 | 2003-01-20 11:53:39 | 81.55% | 81.80% |
| 1700…2100 · 330° | 401 | +0.40 | 15.53 | +56.289 | 2003-02-19 02:01:17 | 80.80% | 80.80% |
| 1900…2100 · 0° | 201 | +0.09 | 14.92 | +48.290 | 2035-03-20 19:03:54 | 80.60% | 76.62% |
| 1900…2100 · 30° | 201 | -0.26 | 13.75 | +39.029 | 2082-04-19 14:57:46 | 83.58% | 85.07% |
| 1900…2100 · 60° | 201 | +0.54 | 14.26 | -42.510 | 2091-05-20 17:45:30 | 80.10% | 80.10% |
| 1900…2100 · 90° | 201 | +0.35 | 13.19 | -39.834 | 2083-06-21 02:46:20 | 85.57% | 83.08% |
| 1900…2100 · 120° | 201 | +1.64 | 11.38 | +32.677 | 2088-07-21 18:50:53 | 86.07% | 83.58% |
| 1900…2100 · 150° | 201 | +5.02 | 12.97 | +32.426 | 1962-08-23 15:13:01 | 89.05% | 80.10% |
| 1900…2100 · 180° | 201 | +8.39 | 16.38 | +51.284 | 1962-09-23 12:35:45 | 76.12% | 76.62% |
| 1900…2100 · 210° | 201 | +9.56 | 17.27 | +42.616 | 1962-10-23 21:40:33 | 79.60% | 81.59% |
| 1900…2100 · 240° | 201 | +7.98 | 15.40 | +41.088 | 2085-11-21 14:49:46 | 80.10% | 80.10% |
| 1900…2100 · 270° | 201 | +7.88 | 15.97 | +35.195 | 1955-12-22 15:11:23 | 80.10% | 78.11% |
| 1900…2100 · 300° | 201 | +7.81 | 16.26 | +45.093 | 2003-01-20 11:53:39 | 80.10% | 77.11% |
| 1900…2100 · 330° | 201 | +4.10 | 15.76 | +56.289 | 2003-02-19 02:01:17 | 78.61% | 79.60% |
| -2001…-1001 · 0° | 1,000 | +27.27 | 60.03 | +172.001 | -1390-03-22 08:00:47 | 30.60% | 30.50% |
| -2001…-1001 · 30° | 1,000 | +1.56 | 62.41 | +171.520 | -1390-04-22 17:07:43 | 30.90% | 30.40% |
| -2001…-1001 · 60° | 1,000 | -16.13 | 63.09 | -188.591 | -1938-05-23 17:36:38 | 35.00% | 37.10% |
| -2001…-1001 · 90° | 1,000 | +8.56 | 54.72 | +148.580 | -1390-06-24 15:06:16 | 36.40% | 36.70% |
| -2001…-1001 · 120° | 1,000 | +29.27 | 61.31 | +166.793 | -1390-07-25 14:27:03 | 25.90% | 27.80% |
| -2001…-1001 · 150° | 1,000 | +13.30 | 59.24 | -150.237 | -1883-08-24 10:41:50 | 29.70% | 30.70% |
| -2001…-1001 · 180° | 1,000 | -0.68 | 58.10 | -171.898 | -1883-09-23 04:54:15 | 33.80% | 33.20% |
| -2001…-1001 · 210° | 1,000 | +17.64 | 60.10 | -141.716 | -1883-10-22 15:17:15 | 27.00% | 28.40% |
| -2001…-1001 · 240° | 1,000 | +35.07 | 69.80 | +154.804 | -1186-11-21 08:44:27 | 22.90% | 23.30% |
| -2001…-1001 · 270° | 1,001 | +19.01 | 64.51 | -158.230 | -1811-12-20 01:43:04 | 26.77% | 24.18% |
| -2001…-1001 · 300° | 1,000 | +0.81 | 54.92 | -162.472 | -1810-01-19 01:39:31 | 35.70% | 36.20% |
| -2001…-1001 · 330° | 1,000 | +15.50 | 51.29 | +142.875 | -1391-02-19 02:58:07 | 36.90% | 38.20% |
| -1000…-1 · 0° | 1,000 | -36.27 | 52.67 | -121.371 | -0149-03-21 16:59:07 | 32.80% | 32.80% |
| -1000…-1 · 30° | 1,000 | -34.34 | 50.02 | -121.135 | -0432-04-21 08:49:08 | 34.90% | 34.50% |
| -1000…-1 · 60° | 1,000 | -46.36 | 58.62 | -142.249 | -0432-05-22 19:58:22 | 26.60% | 27.30% |
| -1000…-1 · 90° | 1,000 | -40.17 | 55.45 | -121.204 | -0408-06-23 02:38:34 | 29.10% | 30.90% |
| -1000…-1 · 120° | 1,000 | -20.56 | 44.82 | +114.561 | -0980-07-24 21:12:02 | 41.60% | 41.10% |
| -1000…-1 · 150° | 1,000 | -18.62 | 42.14 | -115.359 | -0401-08-24 18:27:01 | 44.30% | 44.00% |
| -1000…-1 · 180° | 1,000 | -27.39 | 45.58 | -120.976 | -0401-09-23 22:51:38 | 40.50% | 39.50% |
| -1000…-1 · 210° | 1,000 | -17.22 | 41.37 | +102.827 | -0949-10-23 13:22:42 | 46.70% | 43.80% |
| -1000…-1 · 240° | 1,000 | +3.87 | 37.27 | +137.110 | -0949-11-21 22:38:03 | 53.30% | 50.40% |
| -1000…-1 · 270° | 1,000 | -1.23 | 33.26 | +122.669 | -0996-12-20 23:44:50 | 55.90% | 55.40% |
| -1000…-1 · 300° | 1,000 | -32.55 | 45.64 | -120.578 | -0149-01-20 01:56:43 | 41.70% | 41.00% |
| -1000…-1 · 330° | 1,000 | -47.73 | 59.51 | -139.172 | -0149-02-19 02:58:49 | 26.10% | 27.00% |
| 0…999 · 0° | 1,000 | +1.01 | 27.45 | +88.214 | 0471-03-20 20:29:48 | 65.10% | 64.30% |
| 0…999 · 30° | 1,000 | +10.14 | 28.95 | +88.942 | 0471-04-20 18:41:12 | 63.20% | 60.80% |
| 0…999 · 60° | 1,000 | +6.76 | 27.79 | -97.902 | 0054-05-22 07:18:59 | 66.10% | 63.80% |
| 0…999 · 90° | 1,000 | +2.71 | 24.54 | +81.812 | 0425-06-22 11:25:44 | 68.70% | 67.30% |
| 0…999 · 120° | 1,000 | +10.40 | 24.48 | +83.620 | 0425-07-23 19:58:08 | 67.00% | 68.00% |
| 0…999 · 150° | 1,000 | +16.49 | 28.01 | +81.893 | 0425-08-23 19:11:59 | 63.60% | 61.80% |
| 0…999 · 180° | 1,000 | +11.66 | 26.82 | +81.931 | 0378-09-23 20:27:03 | 62.60% | 64.50% |
| 0…999 · 210° | 1,000 | +10.38 | 25.96 | +84.845 | 0378-10-23 18:19:36 | 65.10% | 65.50% |
| 0…999 · 240° | 1,000 | +22.65 | 32.30 | +94.066 | 0469-11-21 09:35:45 | 56.20% | 56.50% |
| 0…999 · 270° | 1,000 | +30.80 | 39.69 | +96.737 | 0486-12-20 22:19:32 | 43.90% | 44.90% |
| 0…999 · 300° | 1,000 | +17.40 | 33.29 | +88.993 | 0583-01-19 18:21:31 | 53.80% | 56.50% |
| 0…999 · 330° | 1,000 | -0.56 | 29.07 | -96.351 | 0054-02-18 08:22:26 | 63.60% | 63.00% |
| 1000…1699 · 0° | 700 | -11.65 | 20.04 | -57.815 | 1097-03-20 11:41:08 | 72.86% | 73.29% |
| 1000…1699 · 30° | 700 | -11.67 | 20.19 | -57.353 | 1097-04-20 05:21:06 | 73.57% | 73.43% |
| 1000…1699 · 60° | 700 | -15.19 | 22.82 | -57.664 | 1252-05-20 21:22:08 | 69.43% | 71.57% |
| 1000…1699 · 90° | 700 | -21.38 | 26.70 | -69.762 | 1205-06-21 23:15:19 | 62.29% | 62.43% |
| 1000…1699 · 120° | 700 | -19.45 | 23.64 | -62.431 | 1301-07-23 14:22:32 | 65.43% | 66.43% |
| 1000…1699 · 150° | 700 | -11.10 | 17.75 | -56.587 | 1296-08-22 13:43:40 | 76.29% | 75.86% |
| 1000…1699 · 180° | 700 | -5.41 | 15.99 | -50.509 | 1296-09-22 06:41:37 | 76.14% | 77.57% |
| 1000…1699 · 210° | 700 | -3.53 | 15.92 | -43.786 | 1698-10-22 22:01:32 | 79.57% | 80.00% |
| 1000…1699 · 240° | 700 | +1.85 | 15.05 | +50.190 | 1232-11-21 15:16:11 | 80.29% | 79.43% |
| 1000…1699 · 270° | 700 | +9.87 | 18.03 | +63.530 | 1118-12-22 09:53:41 | 75.57% | 76.71% |
| 1000…1699 · 300° | 700 | +8.52 | 17.85 | +63.630 | 1119-01-20 20:59:59 | 77.29% | 74.71% |
| 1000…1699 · 330° | 700 | -3.59 | 16.33 | -64.571 | 1293-02-17 20:00:34 | 76.29% | 82.00% |
| 1700…1899 · 0° | 200 | -6.70 | 15.07 | +47.058 | 1704-03-20 13:49:28 | 78.50% | 77.50% |
| 1700…1899 · 30° | 200 | -4.08 | 14.82 | +46.472 | 1704-04-20 03:01:19 | 80.00% | 79.50% |
| 1700…1899 · 60° | 200 | -2.63 | 14.29 | -35.258 | 1786-05-20 23:50:54 | 80.00% | 77.50% |
| 1700…1899 · 90° | 200 | -4.11 | 13.48 | -45.116 | 1739-06-22 00:06:30 | 85.00% | 80.00% |
| 1700…1899 · 120° | 200 | -3.66 | 13.35 | -36.418 | 1739-07-23 10:59:45 | 81.50% | 84.50% |
| 1700…1899 · 150° | 200 | -0.77 | 12.80 | +37.540 | 1821-08-23 12:59:02 | 86.50% | 82.50% |
| 1700…1899 · 180° | 200 | +1.90 | 14.57 | -39.616 | 1738-09-23 07:16:44 | 84.50% | 81.00% |
| 1700…1899 · 210° | 200 | +0.38 | 14.12 | -41.199 | 1839-10-24 02:08:06 | 80.00% | 83.00% |
| 1700…1899 · 240° | 200 | -1.61 | 14.03 | +39.777 | 1718-11-22 14:04:57 | 81.00% | 82.00% |
| 1700…1899 · 270° | 200 | +0.21 | 12.83 | +41.222 | 1718-12-22 02:26:47 | 82.00% | 81.00% |
| 1700…1899 · 300° | 200 | +1.03 | 13.97 | -41.005 | 1893-01-19 18:57:23 | 83.00% | 86.50% |
| 1700…1899 · 330° | 200 | -3.32 | 15.28 | -45.966 | 1803-02-19 13:21:14 | 83.00% | 82.00% |
| 1900…1999 · 0° | 100 | -0.99 | 15.82 | +41.953 | 1956-03-20 15:20:46 | 72.00% | 72.00% |
| 1900…1999 · 30° | 100 | -0.78 | 14.01 | -37.768 | 1936-04-20 06:31:27 | 85.00% | 89.00% |
| 1900…1999 · 60° | 100 | +0.15 | 13.49 | +35.626 | 1994-05-21 06:49:28 | 79.00% | 80.00% |
| 1900…1999 · 90° | 100 | +0.01 | 11.98 | +34.100 | 1994-06-21 14:48:32 | 84.00% | 87.00% |
| 1900…1999 · 120° | 100 | +0.77 | 11.54 | +29.152 | 1915-07-23 23:26:39 | 83.00% | 83.00% |
| 1900…1999 · 150° | 100 | +4.40 | 11.96 | +32.426 | 1962-08-23 15:13:01 | 90.00% | 82.00% |
| 1900…1999 · 180° | 100 | +7.03 | 15.97 | +51.284 | 1962-09-23 12:35:45 | 79.00% | 72.00% |
| 1900…1999 · 210° | 100 | +7.66 | 16.31 | +42.616 | 1962-10-23 21:40:33 | 86.00% | 84.00% |
| 1900…1999 · 240° | 100 | +5.55 | 12.59 | +30.917 | 1968-11-22 05:49:10 | 86.00% | 83.00% |
| 1900…1999 · 270° | 100 | +5.81 | 15.23 | +35.195 | 1955-12-22 15:11:23 | 86.00% | 81.00% |
| 1900…1999 · 300° | 100 | +6.42 | 14.43 | +42.871 | 1956-01-21 01:48:48 | 80.00% | 77.00% |
| 1900…1999 · 330° | 100 | +2.33 | 14.53 | +46.365 | 1956-02-19 16:05:09 | 78.00% | 79.00% |
| 2000…2100 · 0° | 101 | +1.15 | 13.98 | +48.290 | 2035-03-20 19:03:54 | 89.11% | 81.19% |
| 2000…2100 · 30° | 101 | +0.26 | 13.48 | +39.029 | 2082-04-19 14:57:46 | 82.18% | 81.19% |
| 2000…2100 · 60° | 101 | +0.94 | 14.99 | -42.510 | 2091-05-20 17:45:30 | 81.19% | 80.20% |
| 2000…2100 · 90° | 101 | +0.68 | 14.28 | -39.834 | 2083-06-21 02:46:20 | 87.13% | 79.21% |
| 2000…2100 · 120° | 101 | +2.49 | 11.22 | +32.677 | 2088-07-21 18:50:53 | 89.11% | 84.16% |
| 2000…2100 · 150° | 101 | +5.64 | 13.89 | +29.473 | 2068-08-22 06:05:49 | 88.12% | 78.22% |
| 2000…2100 · 180° | 101 | +9.73 | 16.78 | +37.490 | 2036-09-22 10:24:30 | 73.27% | 81.19% |
| 2000…2100 · 210° | 101 | +11.44 | 18.16 | +34.380 | 2026-10-23 09:39:05 | 73.27% | 79.21% |
| 2000…2100 · 240° | 101 | +10.38 | 17.75 | +41.088 | 2085-11-21 14:49:46 | 74.26% | 77.23% |
| 2000…2100 · 270° | 101 | +9.94 | 16.67 | +33.664 | 2028-12-21 08:20:49 | 74.26% | 75.25% |
| 2000…2100 · 300° | 101 | +9.19 | 17.89 | +45.093 | 2003-01-20 11:53:39 | 80.20% | 77.23% |
| 2000…2100 · 330° | 101 | +5.85 | 16.90 | +56.289 | 2003-02-19 02:01:17 | 79.21% | 80.20% |
| 2101…2499 · 0° | 399 | +5.08 | 16.19 | -52.118 | 2382-03-20 21:33:20 | 79.45% | 78.45% |
| 2101…2499 · 30° | 399 | +1.90 | 14.75 | -48.971 | 2414-04-19 23:58:53 | 78.70% | 80.95% |
| 2101…2499 · 60° | 399 | -0.80 | 14.46 | -43.042 | 2414-05-20 20:17:56 | 82.21% | 81.95% |
| 2101…2499 · 90° | 399 | -2.55 | 14.76 | +45.554 | 2204-06-21 08:54:51 | 79.45% | 83.21% |
| 2101…2499 · 120° | 399 | -3.40 | 14.14 | -44.074 | 2428-07-21 22:11:57 | 80.95% | 80.95% |
| 2101…2499 · 150° | 399 | -4.46 | 13.89 | -45.181 | 2499-08-22 10:24:19 | 82.21% | 78.45% |
| 2101…2499 · 180° | 399 | -2.76 | 15.52 | -49.332 | 2491-09-22 12:35:10 | 80.70% | 76.69% |
| 2101…2499 · 210° | 399 | +1.63 | 16.61 | -48.303 | 2349-10-23 15:50:25 | 75.69% | 77.19% |
| 2101…2499 · 240° | 399 | +4.12 | 16.62 | +46.092 | 2193-11-21 19:38:04 | 76.69% | 77.69% |
| 2101…2499 · 270° | 399 | +5.88 | 16.78 | -52.502 | 2460-12-21 04:59:54 | 77.44% | 75.44% |
| 2101…2499 · 300° | 399 | +8.65 | 17.86 | +57.410 | 2208-01-21 06:03:26 | 73.43% | 76.69% |
| 2101…2499 · 330° | 399 | +8.39 | 17.80 | +63.010 | 2240-02-19 14:02:26 | 73.68% | 75.44% |
| 2500…3000 · 0° | 500 | -8.67 | 19.19 | -63.876 | 2619-03-21 08:42:10 | 72.60% | 78.60% |
| 2500…3000 · 30° | 500 | -15.74 | 22.72 | -70.239 | 2824-04-19 06:41:34 | 72.00% | 67.60% |
| 2500…3000 · 60° | 500 | -20.29 | 26.36 | -65.432 | 2569-05-20 07:47:38 | 63.00% | 64.80% |
| 2500…3000 · 90° | 500 | -18.34 | 24.50 | -60.649 | 2617-06-21 03:47:45 | 64.00% | 68.80% |
| 2500…3000 · 120° | 500 | -14.37 | 20.26 | -57.190 | 2665-07-22 04:10:10 | 77.00% | 73.40% |
| 2500…3000 · 150° | 500 | -16.43 | 21.09 | -51.976 | 2823-08-22 17:29:36 | 70.40% | 73.60% |
| 2500…3000 · 180° | 500 | -18.29 | 23.35 | -59.740 | 2680-09-22 05:31:53 | 67.80% | 65.40% |
| 2500…3000 · 210° | 500 | -11.90 | 20.60 | -59.422 | 2622-10-23 18:45:48 | 70.40% | 74.80% |
| 2500…3000 · 240° | 500 | -4.51 | 18.63 | -63.435 | 2665-11-22 06:42:13 | 75.20% | 76.40% |
| 2500…3000 · 270° | 500 | -2.50 | 18.57 | -73.408 | 2665-12-21 22:53:45 | 75.80% | 74.40% |
| 2500…3000 · 300° | 500 | -2.72 | 18.26 | -62.893 | 2666-01-20 10:12:53 | 72.60% | 76.40% |
| 2500…3000 · 330° | 500 | -3.96 | 18.00 | -52.877 | 2821-02-18 13:27:49 | 76.80% | 77.00% |

</details>

<details>
<summary>Moon 30° by individual crossing and era</summary>

| Group | N | Mean s | RMS s | Worst s | Reference TT at worst | Same UT min | Same TT min |
|---|---:|---:|---:|---:|---|---:|---:|
| Full · 0° | 66,843 | -0.79 | 2.75 | -14.277 | -1905-07-24 16:24:50 | 96.56% | 96.44% |
| Full · 30° | 66,843 | -0.80 | 2.78 | -15.541 | -1887-09-02 17:34:19 | 96.46% | 96.56% |
| Full · 60° | 66,842 | -0.79 | 2.80 | -14.311 | -1863-03-30 01:49:07 | 96.48% | 96.47% |
| Full · 90° | 66,842 | -0.77 | 2.78 | -14.633 | -1849-12-26 12:43:32 | 96.45% | 96.50% |
| Full · 120° | 66,842 | -0.74 | 2.74 | -13.887 | -1865-07-15 01:31:10 | 96.58% | 96.53% |
| Full · 150° | 66,842 | -0.72 | 2.71 | -15.719 | -1865-07-17 01:37:04 | 96.45% | 96.40% |
| Full · 180° | 66,843 | -0.73 | 2.72 | -13.890 | -1865-08-15 11:48:14 | 96.62% | 96.57% |
| Full · 210° | 66,843 | -0.76 | 2.76 | -15.109 | -1845-04-20 19:52:37 | 96.56% | 96.46% |
| Full · 240° | 66,843 | -0.78 | 2.79 | -13.874 | -1867-11-29 20:46:10 | 96.49% | 96.37% |
| Full · 270° | 66,843 | -0.79 | 2.79 | -13.350 | -1868-03-14 11:17:29 | 96.48% | 96.50% |
| Full · 300° | 66,843 | -0.79 | 2.76 | -12.750 | -1865-03-13 20:43:20 | 96.47% | 96.56% |
| Full · 330° | 66,843 | -0.79 | 2.74 | -12.854 | -1883-07-20 13:32:44 | 96.61% | 96.46% |
| 1700…2100 · 0° | 5,360 | +0.05 | 1.33 | +6.591 | 1839-04-12 10:21:34 | 98.21% | 98.28% |
| 1700…2100 · 30° | 5,360 | +0.04 | 1.35 | +6.186 | 1936-10-29 19:34:27 | 98.45% | 98.15% |
| 1700…2100 · 60° | 5,361 | +0.05 | 1.43 | +5.783 | 1954-05-04 01:06:53 | 98.12% | 98.08% |
| 1700…2100 · 90° | 5,361 | +0.08 | 1.48 | -5.285 | 1963-11-05 00:08:44 | 98.27% | 98.04% |
| 1700…2100 · 120° | 5,361 | +0.11 | 1.47 | -5.537 | 1877-01-28 17:33:24 | 98.12% | 97.97% |
| 1700…2100 · 150° | 5,361 | +0.14 | 1.43 | -6.831 | 1984-02-17 04:32:48 | 97.99% | 98.00% |
| 1700…2100 · 180° | 5,361 | +0.12 | 1.36 | -5.979 | 2020-04-06 21:17:26 | 98.21% | 98.41% |
| 1700…2100 · 210° | 5,361 | +0.11 | 1.37 | -5.794 | 1798-09-13 02:09:04 | 98.15% | 98.21% |
| 1700…2100 · 240° | 5,361 | +0.10 | 1.43 | -5.831 | 1987-06-10 11:53:56 | 98.27% | 98.25% |
| 1700…2100 · 270° | 5,361 | +0.10 | 1.44 | -5.153 | 1819-07-06 16:23:14 | 98.38% | 98.19% |
| 1700…2100 · 300° | 5,360 | +0.09 | 1.44 | -5.787 | 1864-02-06 13:32:42 | 97.91% | 98.19% |
| 1700…2100 · 330° | 5,360 | +0.08 | 1.37 | -5.584 | 2068-03-03 01:25:17 | 98.40% | 98.15% |
| 1900…2100 · 0° | 2,687 | +0.20 | 1.35 | +5.211 | 2025-04-25 07:25:07 | 98.03% | 98.21% |
| 1900…2100 · 30° | 2,687 | +0.18 | 1.36 | +6.186 | 1936-10-29 19:34:27 | 98.29% | 98.10% |
| 1900…2100 · 60° | 2,687 | +0.19 | 1.44 | +5.783 | 1954-05-04 01:06:53 | 98.29% | 98.06% |
| 1900…2100 · 90° | 2,687 | +0.21 | 1.50 | -5.285 | 1963-11-05 00:08:44 | 98.21% | 97.95% |
| 1900…2100 · 120° | 2,687 | +0.25 | 1.49 | -5.224 | 1912-02-02 03:47:19 | 97.88% | 97.99% |
| 1900…2100 · 150° | 2,687 | +0.27 | 1.46 | -6.831 | 1984-02-17 04:32:48 | 97.95% | 98.25% |
| 1900…2100 · 180° | 2,687 | +0.26 | 1.40 | -5.979 | 2020-04-06 21:17:26 | 98.06% | 98.36% |
| 1900…2100 · 210° | 2,687 | +0.26 | 1.39 | -4.997 | 1975-09-08 22:46:25 | 97.95% | 98.25% |
| 1900…2100 · 240° | 2,687 | +0.24 | 1.45 | -5.831 | 1987-06-10 11:53:56 | 98.25% | 98.03% |
| 1900…2100 · 270° | 2,687 | +0.25 | 1.45 | +5.039 | 1933-06-09 01:33:03 | 97.99% | 97.88% |
| 1900…2100 · 300° | 2,687 | +0.23 | 1.45 | -5.603 | 2032-02-09 19:50:52 | 97.92% | 98.10% |
| 1900…2100 · 330° | 2,687 | +0.22 | 1.38 | -5.584 | 2068-03-03 01:25:17 | 98.29% | 97.92% |
| -2001…-1001 · 0° | 13,369 | -1.21 | 4.07 | -14.277 | -1905-07-24 16:24:50 | 94.61% | 94.43% |
| -2001…-1001 · 30° | 13,369 | -1.22 | 4.10 | -15.541 | -1887-09-02 17:34:19 | 94.49% | 94.49% |
| -2001…-1001 · 60° | 13,369 | -1.22 | 4.09 | -14.311 | -1863-03-30 01:49:07 | 94.23% | 94.17% |
| -2001…-1001 · 90° | 13,369 | -1.22 | 4.05 | -14.633 | -1849-12-26 12:43:32 | 94.47% | 94.77% |
| -2001…-1001 · 120° | 13,369 | -1.19 | 4.00 | -13.887 | -1865-07-15 01:31:10 | 94.62% | 94.34% |
| -2001…-1001 · 150° | 13,369 | -1.18 | 3.99 | -15.719 | -1865-07-17 01:37:04 | 94.17% | 94.51% |
| -2001…-1001 · 180° | 13,370 | -1.19 | 4.03 | -13.890 | -1865-08-15 11:48:14 | 94.55% | 94.53% |
| -2001…-1001 · 210° | 13,370 | -1.24 | 4.07 | -15.109 | -1845-04-20 19:52:37 | 94.29% | 94.29% |
| -2001…-1001 · 240° | 13,370 | -1.28 | 4.09 | -13.874 | -1867-11-29 20:46:10 | 94.29% | 94.17% |
| -2001…-1001 · 270° | 13,370 | -1.29 | 4.08 | -13.350 | -1868-03-14 11:17:29 | 94.39% | 94.61% |
| -2001…-1001 · 300° | 13,369 | -1.27 | 4.05 | -12.750 | -1865-03-13 20:43:20 | 94.64% | 94.69% |
| -2001…-1001 · 330° | 13,369 | -1.23 | 4.04 | -12.854 | -1883-07-20 13:32:44 | 94.67% | 94.38% |
| -1000…-1 · 0° | 13,369 | -1.98 | 3.26 | -9.497 | -0269-08-07 19:45:42 | 95.59% | 95.40% |
| -1000…-1 · 30° | 13,368 | -1.98 | 3.30 | -11.603 | -0268-08-26 14:42:14 | 95.37% | 95.44% |
| -1000…-1 · 60° | 13,368 | -1.97 | 3.29 | -11.064 | -0232-09-17 20:56:04 | 95.44% | 95.60% |
| -1000…-1 · 90° | 13,368 | -1.95 | 3.24 | -10.120 | -0212-12-29 00:30:17 | 95.51% | 95.48% |
| -1000…-1 · 120° | 13,368 | -1.92 | 3.17 | -11.977 | -0211-01-27 11:04:25 | 95.85% | 95.80% |
| -1000…-1 · 150° | 13,368 | -1.90 | 3.14 | -11.076 | -0175-02-19 16:28:17 | 95.83% | 95.26% |
| -1000…-1 · 180° | 13,368 | -1.92 | 3.19 | -10.878 | -0220-08-19 04:53:46 | 95.77% | 95.52% |
| -1000…-1 · 210° | 13,368 | -1.96 | 3.25 | -10.742 | -0208-04-23 07:53:19 | 95.98% | 95.28% |
| -1000…-1 · 240° | 13,368 | -1.99 | 3.28 | -9.762 | -0208-05-22 18:09:08 | 95.71% | 95.26% |
| -1000…-1 · 270° | 13,368 | -2.00 | 3.28 | -10.184 | -0229-01-01 21:16:46 | 95.71% | 95.41% |
| -1000…-1 · 300° | 13,369 | -2.00 | 3.25 | -9.347 | -0506-03-27 22:36:35 | 95.59% | 95.38% |
| -1000…-1 · 330° | 13,369 | -1.99 | 3.23 | -8.706 | -0006-04-22 01:43:57 | 95.61% | 95.38% |
| 0…999 · 0° | 13,368 | -1.29 | 2.35 | -8.471 | 0051-02-28 22:22:40 | 96.99% | 96.59% |
| 0…999 · 30° | 13,369 | -1.30 | 2.39 | -8.966 | 0047-03-16 14:48:44 | 96.89% | 96.88% |
| 0…999 · 60° | 13,369 | -1.29 | 2.42 | -8.997 | 0047-04-15 08:17:59 | 96.90% | 96.90% |
| 0…999 · 90° | 13,369 | -1.26 | 2.40 | -9.348 | 0013-06-25 00:22:05 | 97.00% | 96.96% |
| 0…999 · 120° | 13,369 | -1.23 | 2.35 | -10.257 | 0063-07-13 06:12:33 | 96.82% | 97.18% |
| 0…999 · 150° | 13,368 | -1.22 | 2.30 | -9.526 | 0063-07-15 06:10:47 | 97.15% | 96.78% |
| 0…999 · 180° | 13,368 | -1.23 | 2.31 | -9.329 | 0064-03-19 14:25:26 | 97.24% | 97.13% |
| 0…999 · 210° | 13,368 | -1.26 | 2.36 | -9.010 | 0064-03-21 14:43:58 | 96.91% | 97.04% |
| 0…999 · 240° | 13,368 | -1.28 | 2.41 | -9.192 | 0044-02-08 19:35:29 | 96.71% | 96.73% |
| 0…999 · 270° | 13,368 | -1.28 | 2.41 | -9.229 | 0065-10-20 19:21:24 | 96.77% | 96.95% |
| 0…999 · 300° | 13,368 | -1.28 | 2.38 | -8.951 | 0064-10-05 14:23:48 | 96.68% | 97.07% |
| 0…999 · 330° | 13,368 | -1.29 | 2.34 | -9.032 | 0051-02-26 23:05:09 | 97.12% | 96.92% |
| 1000…1699 · 0° | 9,358 | +0.88 | 1.65 | +7.771 | 1281-03-28 05:08:57 | 97.81% | 97.65% |
| 1000…1699 · 30° | 9,358 | +0.87 | 1.68 | +7.170 | 1414-10-09 09:16:30 | 97.71% | 97.95% |
| 1000…1699 · 60° | 9,357 | +0.89 | 1.76 | +7.054 | 1450-10-31 14:49:27 | 97.93% | 97.82% |
| 1000…1699 · 90° | 9,357 | +0.92 | 1.80 | +6.697 | 1132-12-03 03:46:12 | 97.20% | 97.53% |
| 1000…1699 · 120° | 9,357 | +0.95 | 1.80 | +7.277 | 1126-03-14 03:16:16 | 97.64% | 97.53% |
| 1000…1699 · 150° | 9,358 | +0.96 | 1.75 | +6.325 | 1282-03-29 07:51:45 | 97.64% | 97.53% |
| 1000…1699 · 180° | 9,358 | +0.96 | 1.71 | -7.106 | 1595-09-05 10:00:35 | 97.71% | 97.83% |
| 1000…1699 · 210° | 9,358 | +0.94 | 1.73 | +6.474 | 1195-09-15 17:34:30 | 97.69% | 97.70% |
| 1000…1699 · 240° | 9,358 | +0.93 | 1.76 | +6.525 | 1267-09-03 06:35:47 | 97.52% | 97.77% |
| 1000…1699 · 270° | 9,358 | +0.92 | 1.78 | +7.942 | 1174-02-07 07:31:40 | 97.61% | 97.38% |
| 1000…1699 · 300° | 9,358 | +0.91 | 1.74 | +7.673 | 1174-03-08 18:17:24 | 97.67% | 97.66% |
| 1000…1699 · 330° | 9,358 | +0.90 | 1.69 | +7.672 | 1281-03-26 05:18:06 | 97.83% | 97.56% |
| 1700…1899 · 0° | 2,673 | -0.09 | 1.31 | +6.591 | 1839-04-12 10:21:34 | 98.39% | 98.35% |
| 1700…1899 · 30° | 2,673 | -0.10 | 1.33 | +5.154 | 1839-05-11 20:37:44 | 98.62% | 98.20% |
| 1700…1899 · 60° | 2,674 | -0.09 | 1.42 | +5.274 | 1813-11-09 08:41:17 | 97.94% | 98.09% |
| 1700…1899 · 90° | 2,674 | -0.05 | 1.47 | +4.741 | 1858-06-12 05:56:59 | 98.32% | 98.13% |
| 1700…1899 · 120° | 2,674 | -0.02 | 1.45 | -5.537 | 1877-01-28 17:33:24 | 98.35% | 97.94% |
| 1700…1899 · 150° | 2,674 | +0.00 | 1.40 | -6.308 | 1736-02-26 02:49:44 | 98.02% | 97.76% |
| 1700…1899 · 180° | 2,674 | -0.01 | 1.32 | -5.346 | 1701-03-24 03:39:28 | 98.35% | 98.47% |
| 1700…1899 · 210° | 2,674 | -0.03 | 1.35 | -5.794 | 1798-09-13 02:09:04 | 98.35% | 98.17% |
| 1700…1899 · 240° | 2,674 | -0.05 | 1.41 | +4.968 | 1843-11-21 19:28:56 | 98.28% | 98.47% |
| 1700…1899 · 270° | 2,674 | -0.06 | 1.43 | -5.153 | 1819-07-06 16:23:14 | 98.77% | 98.50% |
| 1700…1899 · 300° | 2,673 | -0.06 | 1.42 | -5.787 | 1864-02-06 13:32:42 | 97.90% | 98.28% |
| 1700…1899 · 330° | 2,673 | -0.07 | 1.35 | +4.820 | 1767-03-27 09:14:08 | 98.50% | 98.39% |
| 1900…1999 · 0° | 1,337 | +0.09 | 1.33 | +5.031 | 1936-09-30 09:10:05 | 97.98% | 98.65% |
| 1900…1999 · 30° | 1,337 | +0.09 | 1.37 | +6.186 | 1936-10-29 19:34:27 | 97.98% | 97.98% |
| 1900…1999 · 60° | 1,337 | +0.11 | 1.45 | +5.783 | 1954-05-04 01:06:53 | 98.20% | 97.91% |
| 1900…1999 · 90° | 1,337 | +0.13 | 1.47 | -5.285 | 1963-11-05 00:08:44 | 97.68% | 97.83% |
| 1900…1999 · 120° | 1,337 | +0.15 | 1.47 | -5.224 | 1912-02-02 03:47:19 | 98.35% | 97.76% |
| 1900…1999 · 150° | 1,337 | +0.18 | 1.42 | -6.831 | 1984-02-17 04:32:48 | 97.53% | 98.58% |
| 1900…1999 · 180° | 1,337 | +0.18 | 1.36 | -4.911 | 1958-09-14 03:44:51 | 97.98% | 98.43% |
| 1900…1999 · 210° | 1,337 | +0.18 | 1.39 | -4.997 | 1975-09-08 22:46:25 | 97.76% | 98.50% |
| 1900…1999 · 240° | 1,336 | +0.16 | 1.43 | -5.831 | 1987-06-10 11:53:56 | 98.05% | 97.83% |
| 1900…1999 · 270° | 1,336 | +0.17 | 1.41 | +5.039 | 1933-06-09 01:33:03 | 97.53% | 97.98% |
| 1900…1999 · 300° | 1,337 | +0.14 | 1.44 | +5.043 | 1933-07-08 12:05:23 | 98.28% | 98.50% |
| 1900…1999 · 330° | 1,337 | +0.11 | 1.38 | +4.852 | 1945-04-09 01:10:39 | 98.20% | 97.61% |
| 2000…2100 · 0° | 1,350 | +0.30 | 1.37 | +5.211 | 2025-04-25 07:25:07 | 98.07% | 97.78% |
| 2000…2100 · 30° | 1,350 | +0.27 | 1.35 | +5.543 | 2061-05-17 13:01:18 | 98.59% | 98.22% |
| 2000…2100 · 60° | 1,350 | +0.26 | 1.44 | +5.263 | 2061-05-19 12:38:29 | 98.37% | 98.22% |
| 2000…2100 · 90° | 1,350 | +0.30 | 1.52 | +4.923 | 2061-06-17 22:42:41 | 98.74% | 98.07% |
| 2000…2100 · 120° | 1,350 | +0.35 | 1.51 | +5.059 | 2080-12-28 07:48:57 | 97.41% | 98.22% |
| 2000…2100 · 150° | 1,350 | +0.35 | 1.49 | -5.627 | 2020-03-08 10:48:26 | 98.37% | 97.93% |
| 2000…2100 · 180° | 1,350 | +0.34 | 1.44 | -5.979 | 2020-04-06 21:17:26 | 98.15% | 98.30% |
| 2000…2100 · 210° | 1,350 | +0.34 | 1.39 | +4.404 | 2090-08-01 21:40:30 | 98.15% | 98.00% |
| 2000…2100 · 240° | 1,351 | +0.32 | 1.47 | -4.847 | 2076-12-23 12:10:29 | 98.45% | 98.22% |
| 2000…2100 · 270° | 1,351 | +0.33 | 1.49 | -4.759 | 2022-07-12 09:02:20 | 98.45% | 97.78% |
| 2000…2100 · 300° | 1,350 | +0.32 | 1.47 | -5.603 | 2032-02-09 19:50:52 | 97.56% | 97.70% |
| 2000…2100 · 330° | 1,350 | +0.33 | 1.39 | -5.584 | 2068-03-03 01:25:17 | 98.37% | 98.22% |
| 2101…2499 · 0° | 5,334 | +0.62 | 1.47 | +6.503 | 2325-04-12 14:31:43 | 97.88% | 98.26% |
| 2101…2499 · 30° | 5,334 | +0.60 | 1.49 | +6.247 | 2405-04-28 19:56:51 | 97.71% | 98.13% |
| 2101…2499 · 60° | 5,334 | +0.61 | 1.55 | +5.881 | 2122-05-07 07:37:28 | 98.33% | 97.94% |
| 2101…2499 · 90° | 5,334 | +0.64 | 1.63 | +5.801 | 2238-11-24 17:24:42 | 97.60% | 98.05% |
| 2101…2499 · 120° | 5,334 | +0.67 | 1.65 | +6.679 | 2460-12-29 20:33:02 | 98.14% | 97.92% |
| 2101…2499 · 150° | 5,334 | +0.69 | 1.61 | +5.765 | 2427-04-08 15:04:25 | 97.51% | 97.90% |
| 2101…2499 · 180° | 5,334 | +0.70 | 1.56 | +5.810 | 2160-09-02 00:37:30 | 97.90% | 97.99% |
| 2101…2499 · 210° | 5,334 | +0.68 | 1.54 | +5.817 | 2124-08-15 01:12:57 | 97.60% | 97.96% |
| 2101…2499 · 240° | 5,334 | +0.68 | 1.58 | +6.494 | 2125-09-03 19:38:09 | 97.81% | 97.79% |
| 2101…2499 · 270° | 5,334 | +0.67 | 1.59 | +7.168 | 2127-12-05 02:33:14 | 97.94% | 98.03% |
| 2101…2499 · 300° | 5,334 | +0.66 | 1.58 | +5.733 | 2325-03-12 02:53:14 | 97.49% | 98.01% |
| 2101…2499 · 330° | 5,334 | +0.64 | 1.53 | +7.525 | 2325-04-10 14:08:33 | 97.92% | 97.75% |
| 2500…3000 · 0° | 6,685 | -0.72 | 1.77 | -6.505 | 2976-03-21 18:21:00 | 97.43% | 97.65% |
| 2500…3000 · 30° | 6,685 | -0.74 | 1.78 | -5.991 | 2988-07-26 19:53:59 | 97.35% | 97.79% |
| 2500…3000 · 60° | 6,684 | -0.74 | 1.84 | -6.940 | 2989-10-09 08:06:24 | 97.37% | 97.61% |
| 2500…3000 · 90° | 6,684 | -0.71 | 1.87 | -7.499 | 2991-01-19 12:46:50 | 97.77% | 97.14% |
| 2500…3000 · 120° | 6,684 | -0.68 | 1.87 | -8.335 | 2992-02-08 08:24:49 | 97.50% | 97.44% |
| 2500…3000 · 150° | 6,684 | -0.65 | 1.84 | -7.069 | 2993-02-27 03:47:14 | 97.13% | 97.62% |
| 2500…3000 · 180° | 6,684 | -0.65 | 1.79 | -7.132 | 2842-08-29 01:01:19 | 97.41% | 97.26% |
| 2500…3000 · 210° | 6,684 | -0.66 | 1.76 | -6.983 | 2988-11-27 08:55:50 | 97.83% | 97.73% |
| 2500…3000 · 240° | 6,684 | -0.67 | 1.79 | -7.128 | 2991-12-24 06:08:24 | 98.08% | 97.68% |
| 2500…3000 · 270° | 6,684 | -0.67 | 1.81 | -7.372 | 2992-01-22 22:46:09 | 97.35% | 97.71% |
| 2500…3000 · 300° | 6,685 | -0.67 | 1.79 | -7.559 | 2970-08-07 12:31:01 | 97.80% | 97.68% |
| 2500…3000 · 330° | 6,685 | -0.69 | 1.79 | -7.361 | 2980-03-06 23:20:30 | 97.34% | 97.91% |

</details>

<details>
<summary>Sun 13 by individual crossing and era</summary>

| Group | N | Mean s | RMS s | Worst s | Reference TT at worst | Same UT min | Same TT min |
|---|---:|---:|---:|---:|---|---:|---:|
| Full · Aries | 5,000 | -14.23 | 41.66 | -166.434 | -1857-02-24 17:37:41 | 54.74% | 54.94% |
| Full · Taurus | 5,000 | -8.28 | 39.62 | -164.383 | -1998-03-20 07:17:42 | 54.80% | 54.90% |
| Full · Gemini | 5,000 | -14.08 | 40.60 | -162.236 | -1986-04-27 19:17:39 | 55.28% | 54.66% |
| Full · Cancer | 5,000 | -13.76 | 39.14 | -151.854 | -1986-05-26 22:48:52 | 56.62% | 57.30% |
| Full · Leo | 5,000 | -7.62 | 36.63 | -137.648 | -1986-06-16 20:21:34 | 56.72% | 56.56% |
| Full · Virgo | 5,000 | -3.09 | 37.19 | -159.751 | -1998-07-23 17:15:59 | 57.82% | 57.40% |
| Full · Libra | 5,000 | -11.29 | 42.63 | -206.019 | -1998-09-06 00:41:58 | 58.88% | 58.96% |
| Full · Scorpius | 5,000 | +91.58 | 197.54 | +775.158 | -1988-09-26 13:08:00 | 50.54% | 51.44% |
| Full · Ophiuchus | 5,000 | -0.38 | 37.08 | -167.118 | -1870-10-07 05:42:11 | 59.48% | 58.32% |
| Full · Sagittarius | 5,000 | +11.43 | 37.64 | +147.696 | -1247-11-03 04:00:29 | 57.38% | 56.08% |
| Full · Capricornus | 4,999 | +17.06 | 40.17 | +156.646 | -1423-12-02 16:03:29 | 56.29% | 55.87% |
| Full · Aquarius | 5,000 | -1.24 | 36.33 | -155.226 | -1859-12-24 07:35:08 | 58.32% | 57.58% |
| Full · Pisces | 5,000 | +25.29 | 76.23 | +274.151 | -1991-01-15 18:45:51 | 50.26% | 50.58% |
| 1700…2100 · Aries | 401 | -2.51 | 14.61 | -43.298 | 1896-04-16 18:27:15 | 82.54% | 82.29% |
| 1700…2100 · Taurus | 401 | -0.94 | 14.69 | -39.118 | 1810-05-12 05:09:18 | 80.80% | 78.80% |
| 1700…2100 · Gemini | 401 | -1.88 | 13.18 | -40.996 | 1739-06-18 07:58:43 | 86.28% | 82.04% |
| 1700…2100 · Cancer | 401 | -1.28 | 12.35 | -36.853 | 1739-07-17 12:45:06 | 85.54% | 81.55% |
| 1700…2100 · Leo | 401 | +0.64 | 12.36 | +30.526 | 1915-08-10 14:21:32 | 83.79% | 82.54% |
| 1700…2100 · Virgo | 401 | +4.65 | 15.16 | +41.962 | 1998-09-16 22:07:11 | 79.05% | 79.30% |
| 1700…2100 · Libra | 401 | +4.63 | 16.08 | +47.996 | 2038-10-31 16:25:15 | 78.05% | 79.55% |
| 1700…2100 · Scorpius | 401 | +3.14 | 14.42 | +40.652 | 2085-11-23 21:25:36 | 80.05% | 80.80% |
| 1700…2100 · Ophiuchus | 401 | +3.12 | 15.23 | -43.742 | 1781-11-26 09:56:58 | 77.31% | 77.31% |
| 1700…2100 · Sagittarius | 401 | +3.70 | 14.72 | +39.383 | 2028-12-18 01:19:02 | 81.30% | 80.05% |
| 1700…2100 · Capricornus | 401 | +4.44 | 14.94 | +45.246 | 2003-01-20 04:41:39 | 81.80% | 81.05% |
| 1700…2100 · Aquarius | 401 | +1.06 | 15.51 | +61.207 | 2003-02-16 15:11:43 | 82.79% | 76.81% |
| 1700…2100 · Pisces | 401 | -2.62 | 15.05 | +47.219 | 2003-03-12 16:40:29 | 78.80% | 80.05% |
| 1900…2100 · Aries | 201 | -0.19 | 13.96 | -39.752 | 1912-04-17 20:50:40 | 86.07% | 82.09% |
| 1900…2100 · Taurus | 201 | +0.67 | 14.15 | -34.396 | 1904-05-13 07:14:28 | 78.11% | 78.61% |
| 1900…2100 · Gemini | 201 | +0.38 | 13.00 | -36.761 | 2083-06-22 11:42:10 | 89.55% | 83.08% |
| 1900…2100 · Cancer | 201 | +1.48 | 11.46 | +33.539 | 2088-07-20 23:29:29 | 87.56% | 82.59% |
| 1900…2100 · Leo | 201 | +3.40 | 12.02 | +30.526 | 1915-08-10 14:21:32 | 83.08% | 81.59% |
| 1900…2100 · Virgo | 201 | +7.74 | 15.83 | +41.962 | 1998-09-16 22:07:11 | 76.12% | 79.10% |
| 1900…2100 · Libra | 201 | +9.11 | 17.39 | +47.996 | 2038-10-31 16:25:15 | 77.11% | 76.62% |
| 1900…2100 · Scorpius | 201 | +7.93 | 15.21 | +40.652 | 2085-11-23 21:25:36 | 79.10% | 82.09% |
| 1900…2100 · Ophiuchus | 201 | +7.66 | 16.12 | -40.359 | 2018-11-30 04:25:07 | 78.11% | 77.11% |
| 1900…2100 · Sagittarius | 201 | +7.77 | 15.99 | +39.383 | 2028-12-18 01:19:02 | 78.61% | 79.10% |
| 1900…2100 · Capricornus | 201 | +7.82 | 16.29 | +45.246 | 2003-01-20 04:41:39 | 76.62% | 77.11% |
| 1900…2100 · Aquarius | 201 | +4.44 | 15.48 | +61.207 | 2003-02-16 15:11:43 | 83.58% | 74.63% |
| 1900…2100 · Pisces | 201 | +0.89 | 14.87 | +47.219 | 2003-03-12 16:40:29 | 81.09% | 80.60% |
| -2001…-1001 · Aries | 1,000 | -12.43 | 63.54 | -166.434 | -1857-02-24 17:37:41 | 33.40% | 34.40% |
| -2001…-1001 · Taurus | 1,000 | +2.89 | 60.99 | -164.383 | -1998-03-20 07:17:42 | 29.50% | 31.10% |
| -2001…-1001 · Gemini | 1,000 | -6.00 | 58.03 | -162.236 | -1986-04-27 19:17:39 | 34.90% | 36.70% |
| -2001…-1001 · Cancer | 1,000 | -3.67 | 54.99 | -151.854 | -1986-05-26 22:48:52 | 37.10% | 39.80% |
| -2001…-1001 · Leo | 1,000 | +7.54 | 54.93 | -137.648 | -1986-06-16 20:21:34 | 33.20% | 34.40% |
| -2001…-1001 · Virgo | 1,000 | +2.89 | 61.06 | -159.751 | -1998-07-23 17:15:59 | 30.70% | 29.00% |
| -2001…-1001 · Libra | 1,000 | -30.48 | 75.30 | -206.019 | -1998-09-06 00:41:58 | 35.70% | 35.90% |
| -2001…-1001 · Scorpius | 1,000 | +406.93 | 433.77 | +775.158 | -1988-09-26 13:08:00 | 0.00% | 0.00% |
| -2001…-1001 · Ophiuchus | 1,000 | -3.47 | 63.83 | -167.118 | -1870-10-07 05:42:11 | 28.90% | 29.80% |
| -2001…-1001 · Sagittarius | 1,000 | +25.59 | 64.08 | +147.696 | -1247-11-03 04:00:29 | 24.40% | 24.20% |
| -2001…-1001 · Capricornus | 1,000 | +41.02 | 68.31 | +156.646 | -1423-12-02 16:03:29 | 25.20% | 24.70% |
| -2001…-1001 · Aquarius | 1,000 | +4.55 | 57.62 | -155.226 | -1859-12-24 07:35:08 | 31.80% | 32.50% |
| -2001…-1001 · Pisces | 1,000 | +153.43 | 158.72 | +274.151 | -1991-01-15 18:45:51 | 0.50% | 0.40% |
| -1000…-1 · Aries | 1,000 | -44.33 | 55.59 | -122.223 | -0149-03-20 13:05:05 | 27.00% | 29.20% |
| -1000…-1 · Taurus | 1,000 | -34.88 | 49.59 | -114.523 | -0528-04-09 00:18:29 | 35.60% | 35.30% |
| -1000…-1 · Gemini | 1,000 | -44.69 | 57.31 | -129.295 | -0361-05-20 04:48:52 | 29.20% | 28.10% |
| -1000…-1 · Cancer | 1,000 | -44.09 | 56.93 | -126.571 | -0408-06-17 08:00:12 | 29.80% | 29.30% |
| -1000…-1 · Leo | 1,000 | -32.74 | 49.10 | -110.745 | -0373-07-09 05:42:07 | 36.30% | 33.70% |
| -1000…-1 · Virgo | 1,000 | -21.13 | 42.03 | -114.049 | -0401-08-15 01:36:36 | 43.10% | 42.90% |
| -1000…-1 · Libra | 1,000 | -32.10 | 46.70 | -116.114 | -0401-09-28 10:56:04 | 38.70% | 39.10% |
| -1000…-1 · Scorpius | 1,000 | +33.99 | 75.33 | +215.370 | -0996-10-11 08:18:09 | 36.90% | 37.40% |
| -1000…-1 · Ophiuchus | 1,000 | -16.79 | 38.24 | -93.719 | -0352-10-27 11:49:43 | 49.60% | 49.10% |
| -1000…-1 · Sagittarius | 1,000 | -0.74 | 35.33 | +129.893 | -0949-11-07 14:05:03 | 54.70% | 51.60% |
| -1000…-1 · Capricornus | 1,000 | +3.31 | 35.51 | +140.830 | -0949-12-10 05:53:17 | 53.60% | 54.40% |
| -1000…-1 · Aquarius | 1,000 | -26.40 | 42.33 | -114.446 | -0328-01-14 17:49:28 | 43.40% | 43.40% |
| -1000…-1 · Pisces | 1,000 | -18.97 | 49.93 | +132.475 | -0995-01-30 01:36:08 | 35.00% | 34.30% |
| 0…999 · Aries | 1,000 | +3.19 | 28.20 | -88.677 | 0054-03-22 14:05:33 | 63.80% | 63.40% |
| 0…999 · Taurus | 1,000 | +10.16 | 29.12 | +97.022 | 0709-04-27 00:46:19 | 61.00% | 63.10% |
| 0…999 · Gemini | 1,000 | +4.40 | 26.46 | +92.663 | 0709-06-04 09:21:59 | 66.80% | 65.00% |
| 0…999 · Cancer | 1,000 | +3.17 | 24.21 | +73.893 | 0425-06-28 19:20:36 | 69.20% | 68.20% |
| 0…999 · Leo | 1,000 | +9.01 | 24.29 | +86.618 | 0425-07-19 18:02:44 | 67.30% | 65.70% |
| 0…999 · Virgo | 1,000 | +16.41 | 27.96 | +86.289 | 0425-08-25 18:34:45 | 61.90% | 62.80% |
| 0…999 · Libra | 1,000 | +9.02 | 25.76 | +85.733 | 0378-10-09 03:42:46 | 65.20% | 65.90% |
| 0…999 · Scorpius | 1,000 | +15.70 | 27.39 | +87.502 | 0378-10-31 07:37:16 | 63.20% | 63.70% |
| 0…999 · Ophiuchus | 1,000 | +15.67 | 28.44 | +83.047 | 0378-11-07 16:07:01 | 63.40% | 60.30% |
| 0…999 · Sagittarius | 1,000 | +24.98 | 34.36 | +88.931 | 0439-11-26 13:14:38 | 53.50% | 51.80% |
| 0…999 · Capricornus | 999 | +29.58 | 38.88 | +104.977 | 0439-12-29 06:35:05 | 46.85% | 46.25% |
| 0…999 · Aquarius | 1,000 | +13.00 | 30.46 | +88.967 | 0709-01-29 17:25:35 | 58.70% | 57.00% |
| 0…999 · Pisces | 1,000 | +0.95 | 27.57 | -101.109 | 0006-02-12 16:13:22 | 63.50% | 65.50% |
| 1000…1699 · Aries | 700 | -11.82 | 20.17 | -59.538 | 1058-04-05 22:41:06 | 72.86% | 71.57% |
| 1000…1699 · Taurus | 700 | -12.45 | 20.67 | -56.982 | 1169-05-02 22:15:28 | 71.14% | 71.00% |
| 1000…1699 · Gemini | 700 | -20.03 | 26.01 | -67.386 | 1237-06-10 16:30:06 | 64.57% | 62.71% |
| 1000…1699 · Cancer | 700 | -21.61 | 25.92 | -68.052 | 1301-07-11 06:57:24 | 62.00% | 64.71% |
| 1000…1699 · Leo | 700 | -17.58 | 21.95 | -51.300 | 1284-07-30 21:25:50 | 66.71% | 66.57% |
| 1000…1699 · Virgo | 700 | -7.71 | 16.23 | -49.114 | 1292-09-05 23:35:32 | 76.86% | 78.43% |
| 1000…1699 · Libra | 700 | -3.76 | 15.79 | +46.300 | 1183-10-20 12:21:51 | 79.71% | 78.57% |
| 1000…1699 · Scorpius | 700 | -0.38 | 15.15 | -37.088 | 1570-11-17 13:40:30 | 78.71% | 77.14% |
| 1000…1699 · Ophiuchus | 700 | +1.26 | 14.59 | +39.743 | 1197-11-18 16:01:48 | 79.43% | 77.71% |
| 1000…1699 · Sagittarius | 700 | +6.77 | 16.03 | +51.304 | 1150-12-06 21:19:52 | 78.86% | 77.00% |
| 1000…1699 · Capricornus | 700 | +10.86 | 18.89 | +70.139 | 1151-01-08 15:31:46 | 75.29% | 73.14% |
| 1000…1699 · Aquarius | 700 | +1.92 | 15.70 | +56.737 | 1119-02-04 21:12:35 | 79.43% | 80.14% |
| 1000…1699 · Pisces | 700 | -7.98 | 17.90 | -63.091 | 1050-02-27 08:02:26 | 77.00% | 75.43% |
| 1700…1899 · Aries | 200 | -4.83 | 15.23 | -43.298 | 1896-04-16 18:27:15 | 79.00% | 82.50% |
| 1700…1899 · Taurus | 200 | -2.56 | 15.22 | -39.118 | 1810-05-12 05:09:18 | 83.50% | 79.00% |
| 1700…1899 · Gemini | 200 | -4.15 | 13.37 | -40.996 | 1739-06-18 07:58:43 | 83.00% | 81.00% |
| 1700…1899 · Cancer | 200 | -4.04 | 13.19 | -36.853 | 1739-07-17 12:45:06 | 83.50% | 80.50% |
| 1700…1899 · Leo | 200 | -2.13 | 12.69 | +30.360 | 1757-08-07 02:46:40 | 84.50% | 83.50% |
| 1700…1899 · Virgo | 200 | +1.54 | 14.45 | -34.830 | 1802-09-14 16:35:54 | 82.00% | 79.50% |
| 1700…1899 · Libra | 200 | +0.13 | 14.65 | +33.845 | 1868-10-29 02:35:57 | 79.00% | 82.50% |
| 1700…1899 · Scorpius | 200 | -1.67 | 13.59 | -34.600 | 1807-11-21 11:13:44 | 81.00% | 79.50% |
| 1700…1899 · Ophiuchus | 200 | -1.44 | 14.28 | -43.742 | 1781-11-26 09:56:58 | 76.50% | 77.50% |
| 1700…1899 · Sagittarius | 200 | -0.39 | 13.32 | -35.141 | 1781-12-14 17:12:00 | 84.00% | 81.00% |
| 1700…1899 · Capricornus | 200 | +1.05 | 13.45 | -42.693 | 1893-01-17 23:31:47 | 87.00% | 85.00% |
| 1700…1899 · Aquarius | 200 | -2.33 | 15.54 | -45.151 | 1893-02-14 10:07:07 | 82.00% | 79.00% |
| 1700…1899 · Pisces | 200 | -6.14 | 15.23 | +39.853 | 1830-03-10 07:59:45 | 76.50% | 79.50% |
| 1900…1999 · Aries | 100 | -0.61 | 14.27 | -39.752 | 1912-04-17 20:50:40 | 88.00% | 81.00% |
| 1900…1999 · Taurus | 100 | +0.17 | 13.93 | -34.396 | 1904-05-13 07:14:28 | 77.00% | 80.00% |
| 1900…1999 · Gemini | 100 | +0.17 | 11.96 | +34.083 | 1994-06-21 16:28:55 | 91.00% | 85.00% |
| 1900…1999 · Cancer | 100 | +0.81 | 11.73 | +29.087 | 1947-07-20 20:08:08 | 90.00% | 80.00% |
| 1900…1999 · Leo | 100 | +2.52 | 11.81 | +30.526 | 1915-08-10 14:21:32 | 86.00% | 85.00% |
| 1900…1999 · Virgo | 100 | +6.17 | 15.68 | +41.962 | 1998-09-16 22:07:11 | 74.00% | 80.00% |
| 1900…1999 · Libra | 100 | +7.07 | 15.52 | +41.698 | 1998-10-31 10:22:19 | 78.00% | 76.00% |
| 1900…1999 · Scorpius | 100 | +5.67 | 12.72 | +32.790 | 1968-11-22 19:56:35 | 82.00% | 86.00% |
| 1900…1999 · Ophiuchus | 100 | +4.93 | 14.38 | +37.267 | 1921-11-29 07:21:11 | 76.00% | 80.00% |
| 1900…1999 · Sagittarius | 100 | +5.26 | 14.85 | +34.718 | 1996-12-17 20:25:27 | 83.00% | 79.00% |
| 1900…1999 · Capricornus | 100 | +6.55 | 14.48 | +40.435 | 1956-01-20 03:19:12 | 81.00% | 78.00% |
| 1900…1999 · Aquarius | 100 | +2.98 | 13.75 | +40.131 | 1971-02-16 10:09:55 | 84.00% | 79.00% |
| 1900…1999 · Pisces | 100 | -0.26 | 15.46 | +43.287 | 1909-03-11 14:14:12 | 82.00% | 84.00% |
| 2000…2100 · Aries | 101 | +0.21 | 13.66 | +38.999 | 2082-04-19 10:56:25 | 84.16% | 83.17% |
| 2000…2100 · Taurus | 101 | +1.17 | 14.36 | +33.706 | 2041-05-14 10:05:59 | 79.21% | 77.23% |
| 2000…2100 · Gemini | 101 | +0.58 | 13.95 | -36.761 | 2083-06-22 11:42:10 | 88.12% | 81.19% |
| 2000…2100 · Cancer | 101 | +2.14 | 11.18 | +33.539 | 2088-07-20 23:29:29 | 85.15% | 85.15% |
| 2000…2100 · Leo | 101 | +4.27 | 12.23 | +29.213 | 2078-08-11 08:56:49 | 80.20% | 78.22% |
| 2000…2100 · Virgo | 101 | +9.30 | 15.98 | +33.607 | 2026-09-17 02:14:37 | 78.22% | 78.22% |
| 2000…2100 · Libra | 101 | +11.13 | 19.05 | +47.996 | 2038-10-31 16:25:15 | 76.24% | 77.23% |
| 2000…2100 · Scorpius | 101 | +10.16 | 17.33 | +40.652 | 2085-11-23 21:25:36 | 76.24% | 78.22% |
| 2000…2100 · Ophiuchus | 101 | +10.36 | 17.68 | -40.359 | 2018-11-30 04:25:07 | 80.20% | 74.26% |
| 2000…2100 · Sagittarius | 101 | +10.26 | 17.04 | +39.383 | 2028-12-18 01:19:02 | 74.26% | 79.21% |
| 2000…2100 · Capricornus | 101 | +9.07 | 17.90 | +45.246 | 2003-01-20 04:41:39 | 72.28% | 76.24% |
| 2000…2100 · Aquarius | 101 | +5.89 | 17.02 | +61.207 | 2003-02-16 15:11:43 | 83.17% | 70.30% |
| 2000…2100 · Pisces | 101 | +2.02 | 14.27 | +47.219 | 2003-03-12 16:40:29 | 80.20% | 77.23% |
| 2101…2499 · Aries | 399 | +1.52 | 14.70 | -41.164 | 2256-04-22 01:26:45 | 79.95% | 81.45% |
| 2101…2499 · Taurus | 399 | -0.71 | 14.16 | -45.381 | 2414-05-20 00:18:24 | 84.96% | 81.45% |
| 2101…2499 · Gemini | 399 | -2.74 | 15.22 | -40.766 | 2460-06-27 02:21:57 | 77.94% | 80.95% |
| 2101…2499 · Cancer | 399 | -3.55 | 14.25 | -47.283 | 2428-07-26 02:25:34 | 79.70% | 83.71% |
| 2101…2499 · Leo | 399 | -4.30 | 13.61 | -41.425 | 2381-08-16 00:30:53 | 81.95% | 82.46% |
| 2101…2499 · Virgo | 399 | -3.03 | 15.16 | -46.823 | 2491-09-23 06:32:09 | 81.20% | 80.45% |
| 2101…2499 · Libra | 399 | +3.15 | 16.38 | +50.652 | 2117-11-01 22:23:48 | 76.94% | 73.68% |
| 2101…2499 · Scorpius | 399 | +4.41 | 16.94 | +51.321 | 2117-11-25 02:47:26 | 73.93% | 80.45% |
| 2101…2499 · Ophiuchus | 399 | +4.72 | 16.39 | -54.835 | 2460-12-05 12:23:26 | 79.95% | 78.20% |
| 2101…2499 · Sagittarius | 399 | +5.90 | 17.03 | -48.525 | 2460-12-23 20:19:46 | 71.93% | 75.44% |
| 2101…2499 · Capricornus | 399 | +8.94 | 17.90 | +56.850 | 2208-01-23 18:29:53 | 79.95% | 78.95% |
| 2101…2499 · Aquarius | 399 | +8.42 | 17.83 | +61.334 | 2240-02-20 10:10:18 | 75.94% | 78.45% |
| 2101…2499 · Pisces | 399 | +5.62 | 16.55 | +56.792 | 2240-03-15 11:24:15 | 78.70% | 75.19% |
| 2500…3000 · Aries | 500 | -17.81 | 24.38 | -59.780 | 2826-04-30 04:16:19 | 67.00% | 64.20% |
| 2500…3000 · Taurus | 500 | -20.42 | 26.66 | -65.497 | 2601-05-22 22:36:12 | 63.60% | 62.40% |
| 2500…3000 · Gemini | 500 | -16.45 | 22.48 | -62.192 | 2617-06-30 08:00:35 | 69.20% | 68.80% |
| 2500…3000 · Cancer | 500 | -14.27 | 19.71 | -59.483 | 2665-07-29 20:08:51 | 75.00% | 75.60% |
| 2500…3000 · Leo | 500 | -16.27 | 20.94 | -51.424 | 2823-08-22 07:00:16 | 67.60% | 72.80% |
| 2500…3000 · Virgo | 500 | -17.78 | 23.22 | -60.504 | 2680-09-25 16:49:13 | 71.00% | 67.00% |
| 2500…3000 · Libra | 500 | -6.73 | 19.26 | -62.653 | 2622-11-09 09:08:08 | 74.00% | 75.20% |
| 2500…3000 · Scorpius | 500 | -2.97 | 18.69 | -56.783 | 2665-12-02 22:15:01 | 71.80% | 75.20% |
| 2500…3000 · Ophiuchus | 500 | -2.69 | 18.87 | -67.662 | 2665-12-09 01:42:58 | 74.00% | 71.60% |
| 2500…3000 · Sagittarius | 500 | -2.50 | 18.23 | -65.799 | 2697-12-27 15:00:15 | 75.60% | 73.40% |
| 2500…3000 · Capricornus | 500 | -3.08 | 17.91 | -63.914 | 2540-01-27 22:25:29 | 76.80% | 77.60% |
| 2500…3000 · Aquarius | 500 | -5.00 | 18.14 | -62.525 | 2777-02-27 03:46:34 | 77.20% | 73.60% |
| 2500…3000 · Pisces | 500 | -9.17 | 19.38 | -65.902 | 2824-03-23 05:39:49 | 70.80% | 75.60% |

</details>

<details>
<summary>Moon 13 by individual crossing and era</summary>

| Group | N | Mean s | RMS s | Worst s | Reference TT at worst | Same UT min | Same TT min |
|---|---:|---:|---:|---:|---|---:|---:|
| Full · Aries | 66,843 | -1.42 | 3.35 | -17.928 | -1856-07-21 22:51:43 | 95.95% | 96.08% |
| Full · Taurus | 66,842 | -1.21 | 3.12 | -16.939 | -1856-08-20 07:38:54 | 96.12% | 96.34% |
| Full · Gemini | 66,842 | -0.72 | 2.74 | -13.718 | -1887-09-03 04:15:41 | 96.41% | 96.48% |
| Full · Cancer | 66,842 | -0.60 | 2.68 | -13.316 | -1893-05-25 21:38:39 | 96.52% | 96.54% |
| Full · Leo | 66,842 | -0.74 | 2.71 | -12.897 | -1893-05-27 05:11:12 | 96.39% | 96.50% |
| Full · Virgo | 66,842 | -1.19 | 3.08 | -16.729 | -1860-05-24 13:28:30 | 96.13% | 96.31% |
| Full · Libra | 66,843 | -1.31 | 3.26 | -18.448 | -1857-07-19 06:11:11 | 96.22% | 96.17% |
| Full · Scorpius | 66,843 | +6.35 | 15.18 | +73.710 | -1993-07-23 21:05:41 | 87.52% | 87.34% |
| Full · Ophiuchus | 66,843 | -0.99 | 2.90 | -15.148 | -1845-04-19 19:09:02 | 96.42% | 96.34% |
| Full · Sagittarius | 66,843 | -0.76 | 2.74 | -13.736 | -1845-04-21 00:36:23 | 96.45% | 96.56% |
| Full · Capricornus | 66,843 | -0.65 | 2.67 | -12.086 | -1860-02-15 18:03:07 | 96.53% | 96.54% |
| Full · Aquarius | 66,843 | -0.91 | 2.80 | -13.230 | -1856-08-13 02:45:00 | 96.45% | 96.55% |
| Full · Pisces | 66,843 | +1.95 | 5.58 | +28.842 | -1990-09-21 17:28:00 | 94.11% | 94.32% |
| 1700…2100 · Aries | 5,360 | +0.04 | 1.34 | +6.020 | 1936-10-29 16:08:47 | 98.32% | 98.28% |
| 1700…2100 · Taurus | 5,361 | +0.04 | 1.41 | +6.070 | 1954-05-03 13:36:36 | 98.40% | 98.34% |
| 1700…2100 · Gemini | 5,361 | +0.08 | 1.48 | -5.276 | 1963-11-04 23:32:03 | 97.87% | 98.25% |
| 1700…2100 · Cancer | 5,361 | +0.11 | 1.48 | -5.628 | 1744-01-28 12:44:01 | 97.67% | 98.00% |
| 1700…2100 · Leo | 5,361 | +0.13 | 1.45 | -7.433 | 1984-02-16 09:27:38 | 98.19% | 97.95% |
| 1700…2100 · Virgo | 5,361 | +0.13 | 1.38 | -6.262 | 2020-03-10 00:52:42 | 97.91% | 98.38% |
| 1700…2100 · Libra | 5,361 | +0.11 | 1.39 | -5.524 | 1798-09-13 10:22:25 | 98.06% | 98.30% |
| 1700…2100 · Scorpius | 5,361 | +0.10 | 1.43 | -5.880 | 1987-06-10 13:18:51 | 98.10% | 98.32% |
| 1700…2100 · Ophiuchus | 5,361 | +0.10 | 1.43 | -6.126 | 1987-06-11 00:03:11 | 98.15% | 97.93% |
| 1700…2100 · Sagittarius | 5,361 | +0.10 | 1.44 | +5.371 | 1764-11-24 21:39:12 | 98.21% | 98.02% |
| 1700…2100 · Capricornus | 5,360 | +0.09 | 1.44 | -5.635 | 1864-02-06 10:00:59 | 98.06% | 98.15% |
| 1700…2100 · Aquarius | 5,360 | +0.08 | 1.38 | -5.599 | 2068-03-02 22:59:06 | 98.25% | 98.28% |
| 1700…2100 · Pisces | 5,360 | +0.06 | 1.34 | +6.502 | 1839-04-11 17:17:57 | 98.41% | 98.40% |
| 1900…2100 · Aries | 2,687 | +0.18 | 1.36 | +6.020 | 1936-10-29 16:08:47 | 98.40% | 98.21% |
| 1900…2100 · Taurus | 2,687 | +0.19 | 1.42 | +6.070 | 1954-05-03 13:36:36 | 98.70% | 98.25% |
| 1900…2100 · Gemini | 2,687 | +0.21 | 1.50 | -5.276 | 1963-11-04 23:32:03 | 97.80% | 98.36% |
| 1900…2100 · Cancer | 2,687 | +0.25 | 1.50 | -5.418 | 1912-02-01 22:41:12 | 97.84% | 97.69% |
| 1900…2100 · Leo | 2,687 | +0.26 | 1.47 | -7.433 | 1984-02-16 09:27:38 | 98.14% | 98.03% |
| 1900…2100 · Virgo | 2,687 | +0.26 | 1.42 | -6.262 | 2020-03-10 00:52:42 | 97.77% | 98.33% |
| 1900…2100 · Libra | 2,687 | +0.26 | 1.41 | -4.900 | 1993-09-19 01:46:22 | 97.92% | 98.10% |
| 1900…2100 · Scorpius | 2,687 | +0.24 | 1.45 | -5.880 | 1987-06-10 13:18:51 | 97.84% | 98.40% |
| 1900…2100 · Ophiuchus | 2,687 | +0.24 | 1.45 | -6.126 | 1987-06-11 00:03:11 | 98.18% | 97.62% |
| 1900…2100 · Sagittarius | 2,687 | +0.25 | 1.45 | -5.228 | 1987-06-12 05:50:32 | 97.92% | 97.99% |
| 1900…2100 · Capricornus | 2,687 | +0.23 | 1.45 | -5.612 | 2032-02-09 20:01:10 | 98.06% | 98.21% |
| 1900…2100 · Aquarius | 2,687 | +0.22 | 1.39 | -5.599 | 2068-03-02 22:59:06 | 98.40% | 98.25% |
| 1900…2100 · Pisces | 2,687 | +0.21 | 1.36 | +4.714 | 2013-08-22 17:12:41 | 98.47% | 98.21% |
| -2001…-1001 · Aries | 13,369 | -3.89 | 5.81 | -17.928 | -1856-07-21 22:51:43 | 92.00% | 92.59% |
| -2001…-1001 · Taurus | 13,369 | -3.00 | 5.11 | -16.939 | -1856-08-20 07:38:54 | 93.02% | 93.19% |
| -2001…-1001 · Gemini | 13,369 | -0.98 | 3.90 | -13.718 | -1887-09-03 04:15:41 | 94.62% | 94.49% |
| -2001…-1001 · Cancer | 13,369 | -0.52 | 3.73 | -13.316 | -1893-05-25 21:38:39 | 94.88% | 94.70% |
| -2001…-1001 · Leo | 13,369 | -1.12 | 3.88 | -12.897 | -1893-05-27 05:11:12 | 94.52% | 94.78% |
| -2001…-1001 · Virgo | 13,369 | -3.12 | 5.09 | -16.729 | -1860-05-24 13:28:30 | 93.22% | 93.30% |
| -2001…-1001 · Libra | 13,370 | -3.65 | 5.58 | -18.448 | -1857-07-19 06:11:11 | 92.89% | 92.80% |
| -2001…-1001 · Scorpius | 13,370 | +29.92 | 33.39 | +73.710 | -1993-07-23 21:05:41 | 51.58% | 50.19% |
| -2001…-1001 · Ophiuchus | 13,370 | -2.19 | 4.50 | -15.148 | -1845-04-19 19:09:02 | 93.92% | 93.77% |
| -2001…-1001 · Sagittarius | 13,370 | -1.18 | 3.94 | -13.736 | -1845-04-21 00:36:23 | 94.67% | 94.42% |
| -2001…-1001 · Capricornus | 13,370 | -0.61 | 3.73 | -12.086 | -1860-02-15 18:03:07 | 94.70% | 94.93% |
| -2001…-1001 · Aquarius | 13,369 | -1.69 | 4.15 | -13.230 | -1856-08-13 02:45:00 | 94.33% | 94.70% |
| -2001…-1001 · Pisces | 13,369 | +10.33 | 11.62 | +28.842 | -1990-09-21 17:28:00 | 82.28% | 82.91% |
| -1000…-1 · Aries | 13,369 | -2.39 | 3.41 | -9.534 | -0269-08-07 15:04:36 | 95.34% | 95.34% |
| -1000…-1 · Taurus | 13,368 | -2.24 | 3.35 | -11.426 | -0268-08-26 01:16:37 | 95.25% | 95.64% |
| -1000…-1 · Gemini | 13,368 | -1.94 | 3.24 | -11.083 | -0232-09-17 19:26:10 | 95.50% | 95.50% |
| -1000…-1 · Cancer | 13,368 | -1.89 | 3.20 | -9.500 | -0212-12-28 20:03:54 | 95.44% | 95.86% |
| -1000…-1 · Leo | 13,368 | -1.99 | 3.21 | -10.208 | -0211-01-26 15:03:10 | 95.44% | 95.34% |
| -1000…-1 · Virgo | 13,368 | -2.25 | 3.28 | -11.382 | -0175-02-19 06:28:10 | 95.04% | 95.78% |
| -1000…-1 · Libra | 13,368 | -2.29 | 3.32 | -11.397 | -0220-08-19 16:31:02 | 95.44% | 95.46% |
| -1000…-1 · Scorpius | 13,368 | +2.25 | 5.12 | +16.819 | -0975-10-16 23:23:44 | 93.33% | 93.65% |
| -1000…-1 · Ophiuchus | 13,368 | -2.09 | 3.26 | -10.482 | -0208-04-23 19:08:08 | 95.50% | 95.66% |
| -1000…-1 · Sagittarius | 13,368 | -1.97 | 3.23 | -9.790 | -0208-05-22 11:10:58 | 95.13% | 95.62% |
| -1000…-1 · Capricornus | 13,368 | -1.94 | 3.24 | -9.835 | -0235-12-28 07:11:03 | 95.59% | 95.47% |
| -1000…-1 · Aquarius | 13,369 | -2.13 | 3.30 | -9.101 | -0235-04-27 23:52:25 | 95.44% | 95.53% |
| -1000…-1 · Pisces | 13,369 | +0.02 | 3.28 | +12.700 | -0928-10-16 11:48:41 | 95.56% | 95.47% |
| 0…999 · Aries | 13,368 | -1.33 | 2.38 | -8.179 | 0051-03-01 00:58:04 | 96.65% | 96.54% |
| 0…999 · Taurus | 13,369 | -1.32 | 2.40 | -8.846 | 0047-03-16 07:22:10 | 96.57% | 97.06% |
| 0…999 · Gemini | 13,369 | -1.28 | 2.41 | -8.969 | 0047-04-15 14:08:12 | 96.63% | 96.75% |
| 0…999 · Cancer | 13,369 | -1.25 | 2.39 | -9.362 | 0025-10-27 10:22:59 | 96.91% | 96.80% |
| 0…999 · Leo | 13,368 | -1.24 | 2.36 | -9.965 | 0063-07-12 16:02:11 | 96.82% | 96.96% |
| 0…999 · Virgo | 13,368 | -1.25 | 2.32 | -10.189 | 0063-07-15 01:09:25 | 96.99% | 96.92% |
| 0…999 · Libra | 13,368 | -1.27 | 2.35 | -9.820 | 0064-03-20 07:50:11 | 97.11% | 97.04% |
| 0…999 · Scorpius | 13,368 | -1.04 | 2.14 | -8.601 | 0314-05-16 04:12:44 | 97.13% | 97.37% |
| 0…999 · Ophiuchus | 13,368 | -1.28 | 2.39 | -8.991 | 0064-09-02 06:18:56 | 97.02% | 96.72% |
| 0…999 · Sagittarius | 13,368 | -1.28 | 2.40 | -9.537 | 0044-02-08 17:39:21 | 96.81% | 97.09% |
| 0…999 · Capricornus | 13,368 | -1.28 | 2.40 | -8.922 | 0050-01-08 21:27:21 | 96.72% | 96.66% |
| 0…999 · Aquarius | 13,368 | -1.30 | 2.39 | -9.181 | 0064-10-05 15:24:39 | 96.75% | 96.80% |
| 0…999 · Pisces | 13,368 | -1.15 | 2.19 | -8.278 | 0051-02-26 14:36:42 | 96.87% | 97.31% |
| 1000…1699 · Aries | 9,358 | +0.87 | 1.65 | +7.476 | 1281-04-25 21:23:48 | 97.68% | 97.83% |
| 1000…1699 · Taurus | 9,357 | +0.88 | 1.72 | +7.812 | 1450-10-30 16:28:02 | 97.70% | 97.85% |
| 1000…1699 · Gemini | 9,357 | +0.91 | 1.79 | +7.562 | 1309-11-27 09:11:24 | 97.73% | 97.61% |
| 1000…1699 · Cancer | 9,357 | +0.94 | 1.81 | +6.491 | 1276-03-04 23:16:20 | 97.48% | 97.64% |
| 1000…1699 · Leo | 9,358 | +0.96 | 1.79 | +7.644 | 1126-03-14 12:59:22 | 97.50% | 97.67% |
| 1000…1699 · Virgo | 9,358 | +0.96 | 1.72 | -6.190 | 1595-09-04 15:13:25 | 97.60% | 97.69% |
| 1000…1699 · Libra | 9,358 | +0.94 | 1.73 | -6.426 | 1595-10-04 23:47:22 | 97.50% | 97.66% |
| 1000…1699 · Scorpius | 9,358 | +0.93 | 1.75 | +6.073 | 1195-10-14 14:32:14 | 97.71% | 97.33% |
| 1000…1699 · Ophiuchus | 9,358 | +0.93 | 1.76 | +6.281 | 1267-09-03 02:01:56 | 97.82% | 97.65% |
| 1000…1699 · Sagittarius | 9,358 | +0.92 | 1.78 | +6.764 | 1260-11-13 15:37:30 | 97.60% | 97.77% |
| 1000…1699 · Capricornus | 9,358 | +0.92 | 1.76 | +7.174 | 1174-03-07 22:42:25 | 97.67% | 97.63% |
| 1000…1699 · Aquarius | 9,358 | +0.90 | 1.71 | +6.244 | 1174-03-09 20:02:47 | 97.64% | 97.92% |
| 1000…1699 · Pisces | 9,358 | +0.89 | 1.67 | +8.264 | 1281-03-27 00:01:56 | 97.71% | 97.84% |
| 1700…1899 · Aries | 2,673 | -0.10 | 1.33 | +5.377 | 1839-05-11 14:58:56 | 98.24% | 98.35% |
| 1700…1899 · Taurus | 2,674 | -0.10 | 1.39 | +5.133 | 1813-11-08 18:15:12 | 98.09% | 98.43% |
| 1700…1899 · Gemini | 2,674 | -0.05 | 1.47 | -4.780 | 1853-08-28 18:00:50 | 97.94% | 98.13% |
| 1700…1899 · Cancer | 2,674 | -0.03 | 1.46 | -5.628 | 1744-01-28 12:44:01 | 97.49% | 98.32% |
| 1700…1899 · Leo | 2,674 | -0.00 | 1.43 | -5.928 | 1736-02-25 02:11:54 | 98.24% | 97.87% |
| 1700…1899 · Virgo | 2,674 | -0.01 | 1.34 | -5.672 | 1736-08-09 09:21:19 | 98.06% | 98.43% |
| 1700…1899 · Libra | 2,674 | -0.04 | 1.37 | -5.524 | 1798-09-13 10:22:25 | 98.20% | 98.50% |
| 1700…1899 · Scorpius | 2,674 | -0.05 | 1.41 | +4.962 | 1843-11-21 17:32:50 | 98.35% | 98.24% |
| 1700…1899 · Ophiuchus | 2,674 | -0.05 | 1.41 | +4.922 | 1843-11-22 04:13:54 | 98.13% | 98.24% |
| 1700…1899 · Sagittarius | 2,674 | -0.05 | 1.43 | +5.371 | 1764-11-24 21:39:12 | 98.50% | 98.06% |
| 1700…1899 · Capricornus | 2,673 | -0.06 | 1.42 | -5.635 | 1864-02-06 10:00:59 | 98.05% | 98.09% |
| 1700…1899 · Aquarius | 2,673 | -0.07 | 1.36 | +4.635 | 1767-03-26 23:54:05 | 98.09% | 98.32% |
| 1700…1899 · Pisces | 2,673 | -0.09 | 1.32 | +6.502 | 1839-04-11 17:17:57 | 98.35% | 98.58% |
| 1900…1999 · Aries | 1,337 | +0.09 | 1.36 | +6.020 | 1936-10-29 16:08:47 | 97.91% | 97.98% |
| 1900…1999 · Taurus | 1,337 | +0.10 | 1.44 | +6.070 | 1954-05-03 13:36:36 | 98.65% | 98.13% |
| 1900…1999 · Gemini | 1,337 | +0.13 | 1.47 | -5.276 | 1963-11-04 23:32:03 | 97.61% | 98.50% |
| 1900…1999 · Cancer | 1,337 | +0.14 | 1.48 | -5.418 | 1912-02-01 22:41:12 | 97.61% | 97.23% |
| 1900…1999 · Leo | 1,337 | +0.17 | 1.45 | -7.433 | 1984-02-16 09:27:38 | 97.98% | 97.98% |
| 1900…1999 · Virgo | 1,337 | +0.18 | 1.38 | -5.459 | 1984-03-17 04:52:25 | 98.06% | 98.65% |
| 1900…1999 · Libra | 1,336 | +0.18 | 1.41 | -4.900 | 1993-09-19 01:46:22 | 98.13% | 98.13% |
| 1900…1999 · Scorpius | 1,336 | +0.16 | 1.43 | -5.880 | 1987-06-10 13:18:51 | 97.68% | 98.65% |
| 1900…1999 · Ophiuchus | 1,336 | +0.16 | 1.42 | -6.126 | 1987-06-11 00:03:11 | 97.83% | 97.53% |
| 1900…1999 · Sagittarius | 1,336 | +0.16 | 1.41 | -5.228 | 1987-06-12 05:50:32 | 97.75% | 97.75% |
| 1900…1999 · Capricornus | 1,337 | +0.14 | 1.44 | +5.100 | 1933-07-08 10:01:58 | 97.83% | 98.43% |
| 1900…1999 · Aquarius | 1,337 | +0.12 | 1.39 | +4.712 | 1945-04-08 19:42:06 | 98.35% | 98.43% |
| 1900…1999 · Pisces | 1,337 | +0.10 | 1.34 | +4.298 | 1900-09-09 11:43:47 | 98.73% | 97.98% |
| 2000…2100 · Aries | 1,350 | +0.27 | 1.35 | +5.522 | 2061-05-17 12:16:50 | 98.89% | 98.44% |
| 2000…2100 · Taurus | 1,350 | +0.26 | 1.41 | +5.377 | 2061-05-19 03:37:36 | 98.74% | 98.37% |
| 2000…2100 · Gemini | 1,350 | +0.30 | 1.52 | +4.968 | 2061-06-18 00:17:33 | 98.00% | 98.22% |
| 2000…2100 · Cancer | 1,350 | +0.35 | 1.51 | +5.102 | 2080-12-28 06:24:39 | 98.07% | 98.15% |
| 2000…2100 · Leo | 1,350 | +0.35 | 1.50 | +5.537 | 2029-03-26 16:24:39 | 98.30% | 98.07% |
| 2000…2100 · Virgo | 1,350 | +0.35 | 1.46 | -6.262 | 2020-03-10 00:52:42 | 97.48% | 98.00% |
| 2000…2100 · Libra | 1,351 | +0.34 | 1.41 | +4.236 | 2013-05-23 10:12:00 | 97.71% | 98.08% |
| 2000…2100 · Scorpius | 1,351 | +0.32 | 1.47 | -4.892 | 2076-12-23 16:02:00 | 98.00% | 98.15% |
| 2000…2100 · Ophiuchus | 1,351 | +0.32 | 1.48 | -4.826 | 2076-12-24 03:37:22 | 98.52% | 97.71% |
| 2000…2100 · Sagittarius | 1,351 | +0.33 | 1.50 | -4.686 | 2097-03-07 01:42:51 | 98.08% | 98.22% |
| 2000…2100 · Capricornus | 1,350 | +0.32 | 1.47 | -5.612 | 2032-02-09 20:01:10 | 98.30% | 98.00% |
| 2000…2100 · Aquarius | 1,350 | +0.33 | 1.39 | -5.599 | 2068-03-02 22:59:06 | 98.44% | 98.07% |
| 2000…2100 · Pisces | 1,350 | +0.31 | 1.37 | +4.714 | 2013-08-22 17:12:41 | 98.22% | 98.44% |
| 2101…2499 · Aries | 5,334 | +0.60 | 1.50 | +6.243 | 2237-04-25 16:38:17 | 97.62% | 97.83% |
| 2101…2499 · Taurus | 5,334 | +0.61 | 1.54 | +6.084 | 2122-05-06 23:48:12 | 98.11% | 97.90% |
| 2101…2499 · Gemini | 5,334 | +0.64 | 1.64 | +5.619 | 2229-05-25 23:46:32 | 97.71% | 98.05% |
| 2101…2499 · Cancer | 5,334 | +0.67 | 1.65 | +6.525 | 2460-12-30 03:33:40 | 97.92% | 97.53% |
| 2101…2499 · Leo | 5,334 | +0.69 | 1.62 | +5.728 | 2124-07-13 16:23:23 | 97.68% | 97.73% |
| 2101…2499 · Virgo | 5,334 | +0.70 | 1.57 | +5.906 | 2160-09-01 18:22:27 | 97.86% | 97.75% |
| 2101…2499 · Libra | 5,334 | +0.68 | 1.55 | +6.015 | 2125-08-05 23:51:59 | 97.81% | 97.86% |
| 2101…2499 · Scorpius | 5,334 | +0.68 | 1.59 | +6.209 | 2125-09-04 00:51:28 | 97.99% | 98.05% |
| 2101…2499 · Ophiuchus | 5,334 | +0.68 | 1.59 | +6.293 | 2143-09-15 01:16:11 | 97.62% | 97.71% |
| 2101…2499 · Sagittarius | 5,333 | +0.67 | 1.59 | +7.160 | 2127-12-04 23:26:21 | 97.90% | 97.92% |
| 2101…2499 · Capricornus | 5,334 | +0.66 | 1.58 | +6.396 | 2325-03-12 09:58:30 | 98.16% | 97.86% |
| 2101…2499 · Aquarius | 5,334 | +0.64 | 1.53 | +7.762 | 2325-04-10 17:30:24 | 98.14% | 97.60% |
| 2101…2499 · Pisces | 5,334 | +0.62 | 1.47 | +6.946 | 2325-04-12 08:29:06 | 98.18% | 97.99% |
| 2500…3000 · Aries | 6,685 | -0.74 | 1.80 | -6.512 | 2988-07-27 17:37:50 | 97.98% | 98.04% |
| 2500…3000 · Taurus | 6,684 | -0.73 | 1.84 | -7.081 | 2989-11-06 06:07:42 | 97.52% | 97.68% |
| 2500…3000 · Gemini | 6,684 | -0.69 | 1.87 | -8.164 | 2991-01-20 11:01:33 | 97.32% | 97.62% |
| 2500…3000 · Cancer | 6,684 | -0.67 | 1.87 | -7.412 | 2992-02-09 03:02:55 | 97.76% | 97.55% |
| 2500…3000 · Leo | 6,684 | -0.65 | 1.84 | -7.027 | 2993-02-27 06:54:03 | 97.17% | 97.61% |
| 2500…3000 · Virgo | 6,684 | -0.65 | 1.78 | -7.037 | 2842-08-29 10:01:39 | 97.59% | 97.41% |
| 2500…3000 · Libra | 6,684 | -0.66 | 1.77 | -6.940 | 2746-10-09 11:12:29 | 98.07% | 97.47% |
| 2500…3000 · Scorpius | 6,684 | -0.66 | 1.80 | -7.485 | 2746-11-07 11:15:15 | 97.50% | 97.59% |
| 2500…3000 · Ophiuchus | 6,684 | -0.66 | 1.81 | -7.584 | 2746-11-07 21:10:09 | 97.79% | 97.92% |
| 2500…3000 · Sagittarius | 6,685 | -0.67 | 1.81 | -7.792 | 2992-01-23 19:00:51 | 97.76% | 97.73% |
| 2500…3000 · Capricornus | 6,685 | -0.68 | 1.79 | -7.433 | 2944-02-14 14:11:26 | 97.56% | 97.76% |
| 2500…3000 · Aquarius | 6,685 | -0.70 | 1.79 | -7.291 | 2980-03-07 17:09:01 | 97.67% | 97.62% |
| 2500…3000 · Pisces | 6,685 | -0.72 | 1.76 | -6.471 | 2976-03-22 05:02:36 | 97.62% | 97.71% |

</details>

## Which planetary times does JPL support?

**For large disagreements outside the solar disk, the answer is overwhelmingly NAOJ.** Its printed centre is closer to the reference on 481 of 482 clear outliers. The exception is Uranus on −550-09-08 at 08:48 TT. The library is 29.99 s early and NAOJ’s centre 30.87 s late. Of all 541 outliers, the reference lies inside NAOJ’s ±30 s rounding window for 499, within 30 s of the library alone for 19, and farther than 30 s from both for 23. The two windows cannot overlap for this selection.

**By era.** On D’s two earliest grids, all planetary events give library RMS 80.49 and 68.24 s versus 18.01 and 19.87 s for NAOJ. JPL supports NAOJ on 321 of 326 pre-year-zero outliers by distance to centre. In 1900–2100 the library has the lower overall RMS (19.43 versus 22.59 s), yet NAOJ is closer on 103 of 125 outliers. The difference is concentrated in a few exceptionally large hidden cases. In the 300 controls the library is closer on 163, and **both** are within 30 s on 267. A centre-to-centre win can be smaller than ordinary rounding noise.

**By event.** JPL is within NAOJ’s printed minute on every outlying eastern quadrature (98), opposition (47), western quadrature (89) and inferior conjunction (9). Across the entire long-term inventory those four types also have every NAOJ centre within 30 s. The library is closer on 21 of 142 outlying outer conjunctions and 7 of 156 superior conjunctions. The tables below separate event type, body, era, disk status and individual cases.

### Hidden conjunctions

R flags 59 outliers with a blocked ray at the solved instant. JPL is closer to the library for 27, including **22 of 26** in 1900–2100. Eighteen are over 30 s from both. The disk convention matters for interpreting a direction that cannot be observed. [D2’s model tests](D-naoj.md#outliers-explained) found that changing the library’s bending prescription moved the two extreme timings by under a second. I used the default R reduction for adjudication and did not repeat those variants. These results do not identify NAOJ’s internal algorithm.

| NAOJ TT | Event | Reference TT time | Library − R (s) | NAOJ − R (s) |
|---|---|---|---:|---:|
| 2016-06-06 21:40 | Venus superior | 21:50:34.38 | −0.17 | −634.38 |
| 1920-08-03 23:24 | Neptune conjunction | 23:31:52.32 | +16.23 | −472.32 |
| 1919-05-09 18:08 | Mars conjunction | 18:13:33.41 | +46.05 | −333.41 |
| 1998-05-12 19:43 | Mars conjunction | 19:47:20.74 | +38.54 | −260.74 |

### Planetary method and rate check

I scored **all 7,365 planetary events** in [D’s long-term inventory](D-naoj.md#coverage-and-definitions). These cover 1900–2100 annually and every multiple of 50 from −2000 to 2950, 296 distinct years within the −2999…2999 offered by NAOJ. The task is to decide D’s cases, so the years and event types come from its cached pairs. [planets.py](../23-probes/A/planets.py) flags every unrounded absolute gap over 60 s and takes a simple random sample without replacement from the other 6,824 in D’s file order (`random.Random(230041).sample`, 300 distinct controls). The control rows are a subset of “All remaining”. D2’s matched pairs serve a different test.

D solved the public `mdcPlanetEcliptic` minus `mdcSunEcliptic` longitude and supplied each unrounded UT instant. I converted those instants back to TT, checked the public angular miss at every answer to under 1 ms of time, and solved R’s two apparent geocentric longitudes in a ±1,200 s bracket around each. The two residuals must reproduce D’s original difference to under 0.00006 s. Mercury and Venus are IDs 1 and 2, the outer targets are the DE441 system barycentres 4–9 as in R. No station or elongation enters this test.

- `Inf` and `Sup` are 0° crossings of Mercury and Venus, distinguished by distance relative to the Sun at the reference root. `Conj`, `East`, `Opp` and `West` are 0°, 90°, 180° and 270° of **planet minus Sun**. “Clear” includes foreground transits. “Hidden” requires `behindSun` at the root.
- A slowly changing difference amplifies a small solar error. For the clear Venus superior conjunction on −2000-06-23, the planet error was +0.580″ and the Sun’s +5.255″. Their relative speed was only +0.27784°/day. The prediction is +403.81 s versus +403.74 s measured. Across all clear outliers the solar term alone gives 104.17 s RMS, close to the observed 103.36 s.
- Across all long-term events, the signed two-body prediction misses by 0.046 s RMS. Its worst miss of 2.15 s is the hidden Mars on −400-05-02. The library keeps bending and R suppresses it there, so their local slopes can differ. Substituting the derivative of the public longitude difference at reference TT (±60 s) reduces the worst prediction error to 0.0031 s across all 7,365. The reference roots themselves are unchanged.
- ¹ [Pluto](D-naoj.md#pluto) is separate. All 37 standard-edition conjunctions and oppositions in 2009–2027 were checked. D added NAOJ’s published ΔT to the UT centre. No Pluto difference exceeded 60 s, and all 37 converted centres are within 30 s of R.

Each residual cell is **signed mean / RMS / signed worst @ NAOJ date and event**, in seconds. L means library, N means NAOJ and R means DE441 + SOFA. “Closer” counts the smaller absolute residual to the printed centre or unrounded library instant. “Within 30 s” counts each independently. NAOJ labels use its Julian/Gregorian switch in October 1582 and its own year numbering, with 24:00 carried to the following midnight in the arithmetic. Empty groups are omitted.

| Group | N | Library − R (s) | NAOJ − R (s) | Closer L / N | Within 30 s L / N |
|---|---:|---|---|---:|---:|
| Over 60 s | 541 | -2.86 / 104.61 / +403.74 @ -2000-06-23 Venus Sup | -3.11 / 48.90 / -634.38 @ 2016-06-06 Venus Sup | 28 / 513 | 19 / 499 |
| Random controls | 300 | +1.71 / 18.58 / -69.28 @ -550-04-19 Jupiter Conj | +1.04 / 16.96 / -42.58 @ 1943-05-26 Uranus Conj | 163 / 137 | 268 / 297 |
| All remaining | 6824 | +1.57 / 19.53 / +91.70 @ 2023-11-18 Mars Conj | +0.01 / 17.58 / +101.10 @ -950-12-04 Uranus Conj | 3863 / 2961 | 6028 / 6752 |
| All long-term | 7365 | +1.24 / 34.02 / +403.74 @ -2000-06-23 Venus Sup | -0.22 / 21.49 / -634.38 @ 2016-06-06 Venus Sup | 3891 / 3474 | 6047 / 7251 |
| 1900…2100 | 5000 | +2.76 / 19.43 / -159.85 @ 1998-10-30 Venus Sup | -0.14 / 22.59 / -634.38 @ 2016-06-06 Venus Sup | 3035 / 1965 | 4577 / 4921 |
| Pluto¹ | 37 | +2.40 / 14.04 / +33.67 @ 2021-01-14 Pluto Conj | -1.64 / 19.44 / -29.94 @ 2012-12-30 Pluto Conj | 27 / 10 | 36 / 37 |
| Outliers · hidden | 59 | -14.59 / 114.37 / -400.31 @ -400-05-02 Mars Conj | -36.83 / 137.92 / -634.38 @ 2016-06-06 Venus Sup | 27 / 32 | 18 / 23 |
| Outliers · clear | 482 | -1.42 / 103.36 / +403.74 @ -2000-06-23 Venus Sup | +1.02 / 18.86 / -31.62 @ -1350-11-14 Jupiter Conj | 1 / 481 | 1 / 476 |
| All long-term · hidden | 290 | -0.81 / 55.68 / -400.31 @ -400-05-02 Mars Conj | -5.54 / 66.78 / -634.38 @ 2016-06-06 Venus Sup | 172 / 118 | 210 / 198 |
| All long-term · clear | 7075 | +1.33 / 32.83 / +403.74 @ -2000-06-23 Venus Sup | +0.00 / 17.27 / -38.13 @ 2034-06-27 Uranus Conj | 3719 / 3356 | 5837 / 7053 |

<details>
<summary>Outliers by era and type</summary>

| Group | N | Library − R (s) | NAOJ − R (s) | Closer L / N | Within 30 s L / N |
|---|---:|---|---|---:|---:|
| -2000…-1050 | 187 | +17.14 / 124.47 / +403.74 @ -2000-06-23 Venus Sup | -0.51 / 20.05 / +97.90 @ -1700-07-10 Neptune Conj | 3 / 184 | 3 / 179 |
| -1000…-50 | 139 | -31.73 / 115.36 / -400.31 @ -400-05-02 Mars Conj | +6.66 / 23.22 / +129.63 @ -900-05-20 Venus Sup | 2 / 137 | 1 / 134 |
| 0…950 | 55 | +8.26 / 73.50 / -153.94 @ 700-08-28 Venus Sup | -2.63 / 24.60 / +101.42 @ 550-05-25 Venus Sup | 0 / 55 | 0 / 53 |
| 1000…1850 | 18 | -12.64 / 93.22 / -240.42 @ 1050-03-18 Mars Conj | +6.53 / 17.87 / +29.89 @ 1050-04-26 Saturn West | 0 / 18 | 0 / 18 |
| 1900…1949 | 26 | -10.60 / 66.50 / -130.05 @ 1909-04-28 Venus Sup | -41.85 / 120.47 / -472.32 @ 1920-08-03 Neptune Conj | 6 / 20 | 4 / 19 |
| 1950…1999 | 34 | -5.38 / 66.74 / -159.85 @ 1998-10-30 Venus Sup | -12.76 / 52.29 / -260.74 @ 1998-05-12 Mars Conj | 4 / 30 | 3 / 30 |
| 2000…2049 | 35 | -3.87 / 73.20 / +150.29 @ 2038-11-01 Mars Conj | -23.76 / 118.56 / -634.38 @ 2016-06-06 Venus Sup | 9 / 26 | 6 / 26 |
| 2050…2100 | 30 | +8.13 / 79.12 / -134.04 @ 2070-10-08 Venus Sup | -1.90 / 53.07 / -197.86 @ 2070-11-10 Mars Conj | 3 / 27 | 2 / 25 |
| 2150…2950 | 17 | -12.83 / 68.03 / +97.51 @ 2700-09-03 Venus Sup | -4.27 / 58.33 / -225.96 @ 2850-05-18 Mars Conj | 1 / 16 | 0 / 15 |
| Conj | 142 | +4.72 / 114.26 / -400.31 @ -400-05-02 Mars Conj | -13.31 / 68.98 / -472.32 @ 1920-08-03 Neptune Conj | 21 / 121 | 14 / 112 |
| East | 98 | -5.06 / 85.32 / +303.10 @ -1200-12-11 Mars East | -0.55 / 19.01 / -29.57 @ 1952-08-16 Mars East | 0 / 98 | 0 / 98 |
| Opp | 47 | +2.82 / 72.05 / +109.11 @ -1150-01-01 Uranus Opp | -3.39 / 18.59 / -28.73 @ -1200-02-27 Saturn Opp | 0 / 47 | 0 / 47 |
| West | 89 | +11.96 / 94.50 / +373.37 @ -1200-04-12 Mars West | -0.43 / 19.21 / +29.89 @ 1050-04-26 Saturn West | 0 / 89 | 0 / 89 |
| Inf | 9 | +10.14 / 58.97 / +74.09 @ -1200-08-14 Venus Inf | +4.37 / 21.53 / +29.98 @ -500-02-28 Mercury Inf | 0 / 9 | 0 / 9 |
| Sup | 156 | -19.29 / 120.99 / +403.74 @ -2000-06-23 Venus Sup | +2.70 / 58.26 / -634.38 @ 2016-06-06 Venus Sup | 7 / 149 | 5 / 144 |
| Mercury | 76 | -18.10 / 80.95 / -214.90 @ -1200-10-11 Mercury Sup | +6.29 / 23.36 / +86.75 @ 2035-11-12 Mercury Sup | 3 / 73 | 2 / 70 |
| Venus | 89 | -17.33 / 142.87 / +403.74 @ -2000-06-23 Venus Sup | -0.20 / 74.37 / -634.38 @ 2016-06-06 Venus Sup | 4 / 85 | 3 / 83 |
| Mars | 101 | +10.17 / 142.23 / -400.31 @ -400-05-02 Mars Conj | -14.69 / 57.04 / -333.41 @ 1919-05-09 Mars Conj | 5 / 96 | 0 / 94 |
| Jupiter | 75 | -0.01 / 77.20 / +146.22 @ -1200-10-26 Jupiter West | -1.51 / 21.96 / -67.81 @ 1954-06-30 Jupiter Conj | 4 / 71 | 3 / 69 |
| Saturn | 64 | -2.28 / 75.77 / +155.51 @ -1250-12-15 Saturn Conj | +6.04 / 30.90 / +177.28 @ 2079-01-15 Saturn Conj | 2 / 62 | 2 / 61 |
| Uranus | 74 | +0.41 / 73.56 / +153.59 @ -1200-12-10 Uranus Conj | -2.63 / 27.05 / -93.86 @ 2028-05-30 Uranus Conj | 6 / 68 | 6 / 64 |
| Neptune | 62 | +7.43 / 74.93 / +135.96 @ -1200-10-26 Neptune West | -11.87 / 67.22 / -472.32 @ 1920-08-03 Neptune Conj | 4 / 58 | 3 / 58 |

</details>

<details>
<summary>Random controls by era and type</summary>

| Group | N | Library − R (s) | NAOJ − R (s) | Closer L / N | Within 30 s L / N |
|---|---:|---|---|---:|---:|
| -2000…-1050 | 10 | +12.81 / 28.99 / -48.16 @ -1550-07-09 Mercury Sup | +1.65 / 14.53 / +27.56 @ -1400-10-18 Uranus West | 1 / 9 | 6 / 10 |
| -1000…-50 | 10 | -4.06 / 45.67 / -69.28 @ -550-04-19 Jupiter Conj | -0.08 / 18.78 / +29.63 @ -300-12-26 Mercury Inf | 1 / 9 | 3 / 10 |
| 0…950 | 23 | +10.52 / 23.46 / +58.77 @ 650-10-25 Mars Conj | -1.59 / 17.97 / -31.78 @ 150-01-06 Uranus Conj | 10 / 13 | 18 / 22 |
| 1000…1850 | 25 | -5.71 / 17.57 / -39.08 @ 1050-07-06 Jupiter West | +1.11 / 16.05 / +29.50 @ 1500-12-02 Jupiter East | 14 / 11 | 22 / 25 |
| 1900…1949 | 59 | +0.68 / 12.89 / -30.56 @ 1917-04-26 Venus Sup | +0.75 / 17.60 / -42.58 @ 1943-05-26 Uranus Conj | 38 / 21 | 58 / 58 |
| 1950…1999 | 47 | +0.53 / 15.33 / +34.25 @ 1962-10-28 Saturn East | +2.18 / 16.82 / +28.58 @ 1986-03-26 Neptune West | 29 / 18 | 44 / 47 |
| 2000…2049 | 63 | +2.51 / 15.20 / +50.21 @ 2006-10-23 Mars Conj | +3.60 / 15.70 / +28.14 @ 2041-10-20 Saturn Conj | 38 / 25 | 59 / 63 |
| 2050…2100 | 46 | +3.78 / 17.88 / +41.46 @ 2090-12-22 Jupiter Conj | -2.13 / 18.37 / +35.31 @ 2073-07-14 Jupiter Conj | 24 / 22 | 41 / 45 |
| 2150…2950 | 17 | -4.15 / 14.91 / -27.14 @ 2550-05-29 Venus Sup | +1.83 / 15.69 / +25.19 @ 2950-11-17 Neptune Conj | 8 / 9 | 17 / 17 |
| Conj | 59 | +3.74 / 25.76 / -69.28 @ -550-04-19 Jupiter Conj | +2.36 / 17.49 / -42.58 @ 1943-05-26 Uranus Conj | 22 / 37 | 46 / 56 |
| East | 47 | +0.83 / 17.45 / -35.53 @ 2051-05-17 Jupiter East | +1.06 / 17.87 / +29.50 @ 1500-12-02 Jupiter East | 29 / 18 | 42 / 47 |
| Opp | 51 | +3.55 / 16.64 / +54.59 @ 550-08-02 Saturn Opp | +0.37 / 16.97 / -29.52 @ 2066-05-24 Uranus Opp | 32 / 19 | 47 / 51 |
| West | 58 | +2.55 / 15.96 / -39.08 @ 1050-07-06 Jupiter West | +0.42 / 15.70 / +29.73 @ 1943-09-20 Saturn West | 29 / 29 | 55 / 58 |
| Inf | 46 | +4.26 / 10.07 / +42.71 @ -1150-03-10 Venus Inf | -0.16 / 16.78 / +29.63 @ -300-12-26 Mercury Inf | 32 / 14 | 45 / 46 |
| Sup | 39 | -6.93 / 20.58 / +55.13 @ -200-02-29 Mercury Sup | +2.25 / 17.03 / +29.86 @ 1941-05-06 Mercury Sup | 19 / 20 | 33 / 39 |

</details>

<details>
<summary>Hidden outliers by era and type</summary>

| Group | N | Library − R (s) | NAOJ − R (s) | Closer L / N | Within 30 s L / N |
|---|---:|---|---|---:|---:|
| -2000…-1050 | 13 | -56.21 / 164.87 / -325.46 @ -2000-11-09 Mars Conj | +13.02 / 42.88 / +97.90 @ -1700-07-10 Neptune Conj | 3 / 10 | 3 / 7 |
| -1000…-50 | 10 | -29.60 / 170.84 / -400.31 @ -400-05-02 Mars Conj | +11.25 / 50.68 / +129.63 @ -900-05-20 Venus Sup | 1 / 9 | 0 / 6 |
| 0…950 | 5 | -34.85 / 77.98 / -115.71 @ 550-05-25 Venus Sup | +13.89 / 49.10 / +101.42 @ 550-05-25 Venus Sup | 0 / 5 | 0 / 4 |
| 1000…1850 | 3 | -40.74 / 84.86 / -106.71 @ 1400-11-20 Venus Sup | -6.08 / 12.23 / -19.28 @ 1150-12-14 Uranus Conj | 0 / 3 | 0 / 3 |
| 1900…1949 | 6 | +18.91 / 29.75 / +46.05 @ 1919-05-09 Mars Conj | -169.50 / 247.88 / -472.32 @ 1920-08-03 Neptune Conj | 6 / 0 | 4 / 0 |
| 1950…1999 | 5 | +30.86 / 45.87 / +91.35 @ 1991-11-08 Mars Conj | -87.42 / 126.82 / -260.74 @ 1998-05-12 Mars Conj | 4 / 1 | 3 / 1 |
| 2000…2049 | 11 | +22.39 / 53.91 / +150.29 @ 2038-11-01 Mars Conj | -73.61 / 209.41 / -634.38 @ 2016-06-06 Venus Sup | 9 / 2 | 6 / 2 |
| 2050…2100 | 4 | +26.32 / 59.42 / +104.89 @ 2070-11-10 Mars Conj | -14.10 / 137.97 / -197.86 @ 2070-11-10 Mars Conj | 3 / 1 | 2 / 0 |
| 2150…2950 | 2 | -78.41 / 79.44 / -91.17 @ 2850-05-18 Mars Conj | -92.93 / 162.27 / -225.96 @ 2850-05-18 Mars Conj | 1 / 1 | 0 / 0 |
| Conj | 40 | -0.08 / 115.07 / -400.31 @ -400-05-02 Mars Conj | -45.86 / 126.84 / -472.32 @ 1920-08-03 Neptune Conj | 20 / 20 | 13 / 13 |
| Sup | 19 | -45.13 / 112.89 / -302.58 @ -1500-11-13 Venus Sup | -17.82 / 158.76 / -634.38 @ 2016-06-06 Venus Sup | 7 / 12 | 5 / 10 |

</details>

<details>
<summary>Clear outliers by era and type</summary>

| Group | N | Library − R (s) | NAOJ − R (s) | Closer L / N | Within 30 s L / N |
|---|---:|---|---|---:|---:|
| -2000…-1050 | 174 | +22.62 / 120.91 / +403.74 @ -2000-06-23 Venus Sup | -1.52 / 17.16 / -31.62 @ -1350-11-14 Jupiter Conj | 0 / 174 | 0 / 172 |
| -1000…-50 | 129 | -31.89 / 109.89 / +398.69 @ -150-03-06 Venus Sup | +6.31 / 19.55 / +30.87 @ -550-09-08 Uranus Conj | 1 / 128 | 1 / 128 |
| 0…950 | 50 | +12.57 / 73.04 / -153.94 @ 700-08-28 Venus Sup | -4.29 / 20.61 / +31.37 @ 200-10-30 Mercury Sup | 0 / 50 | 0 / 49 |
| 1000…1850 | 15 | -7.02 / 94.81 / -240.42 @ 1050-03-18 Mars Conj | +9.06 / 18.80 / +29.89 @ 1050-04-26 Saturn West | 0 / 15 | 0 / 15 |
| 1900…1949 | 20 | -19.45 / 74.05 / -130.05 @ 1909-04-28 Venus Sup | -3.55 / 20.87 / -30.58 @ 1947-08-05 Saturn Conj | 0 / 20 | 0 / 19 |
| 1950…1999 | 29 | -11.63 / 69.71 / -159.85 @ 1998-10-30 Venus Sup | +0.12 / 20.79 / -29.57 @ 1952-08-16 Mars East | 0 / 29 | 0 / 29 |
| 2000…2049 | 24 | -15.91 / 80.51 / -134.38 @ 2038-10-18 Venus Sup | -0.91 / 20.01 / +29.63 @ 2024-09-30 Mercury Sup | 0 / 24 | 0 / 24 |
| 2050…2100 | 26 | +5.33 / 81.73 / -134.04 @ 2070-10-08 Venus Sup | -0.03 / 17.93 / +30.64 @ 2081-12-19 Venus Sup | 0 / 26 | 0 / 25 |
| 2150…2950 | 15 | -4.08 / 66.36 / +97.51 @ 2700-09-03 Venus Sup | +7.55 / 18.56 / +29.45 @ 2750-04-27 Uranus West | 0 / 15 | 0 / 15 |
| Conj | 102 | +6.61 / 113.94 / -393.05 @ -150-02-17 Mars Conj | -0.54 / 17.76 / -31.62 @ -1350-11-14 Jupiter Conj | 1 / 101 | 1 / 99 |
| East | 98 | -5.06 / 85.32 / +303.10 @ -1200-12-11 Mars East | -0.55 / 19.01 / -29.57 @ 1952-08-16 Mars East | 0 / 98 | 0 / 98 |
| Opp | 47 | +2.82 / 72.05 / +109.11 @ -1150-01-01 Uranus Opp | -3.39 / 18.59 / -28.73 @ -1200-02-27 Saturn Opp | 0 / 47 | 0 / 47 |
| West | 89 | +11.96 / 94.50 / +373.37 @ -1200-04-12 Mars West | -0.43 / 19.21 / +29.89 @ 1050-04-26 Saturn West | 0 / 89 | 0 / 89 |
| Inf | 9 | +10.14 / 58.97 / +74.09 @ -1200-08-14 Venus Inf | +4.37 / 21.53 / +29.98 @ -500-02-28 Mercury Inf | 0 / 9 | 0 / 9 |
| Sup | 137 | -15.71 / 122.07 / +403.74 @ -2000-06-23 Venus Sup | +5.55 / 19.23 / +31.37 @ 200-10-30 Mercury Sup | 0 / 137 | 0 / 134 |

</details>

<details>
<summary>All long-term events by era, type and planet</summary>

| Group | N | Library − R (s) | NAOJ − R (s) | Closer L / N | Within 30 s L / N |
|---|---:|---|---|---:|---:|
| -2000…-1050 | 498 | +10.38 / 80.49 / +403.74 @ -2000-06-23 Venus Sup | -0.16 / 18.01 / +97.90 @ -1700-07-10 Neptune Conj | 101 / 397 | 193 / 489 |
| -1000…-50 | 501 | -16.72 / 68.24 / -400.31 @ -400-05-02 Mars Conj | -0.49 / 19.87 / +129.63 @ -900-05-20 Venus Sup | 95 / 406 | 190 / 493 |
| 0…950 | 499 | +5.98 / 34.30 / -153.94 @ 700-08-28 Venus Sup | -0.31 / 18.12 / +101.42 @ 550-05-25 Venus Sup | 184 / 315 | 330 / 494 |
| 1000…1850 | 447 | -4.32 / 25.32 / -240.42 @ 1050-03-18 Mars Conj | +0.48 / 17.64 / +50.82 @ 1100-06-13 Jupiter Conj | 252 / 195 | 393 / 443 |
| 1900…1949 | 1243 | +1.63 / 18.01 / -130.05 @ 1909-04-28 Venus Sup | -0.56 / 24.55 / -472.32 @ 1920-08-03 Neptune Conj | 780 / 463 | 1149 / 1224 |
| 1950…1999 | 1244 | +2.42 / 18.92 / -159.85 @ 1998-10-30 Venus Sup | -0.17 / 19.13 / -260.74 @ 1998-05-12 Mars Conj | 758 / 486 | 1145 / 1231 |
| 2000…2049 | 1245 | +3.73 / 20.06 / +150.29 @ 2038-11-01 Mars Conj | -0.01 / 26.39 / -634.38 @ 2016-06-06 Venus Sup | 750 / 495 | 1144 / 1220 |
| 2050…2100 | 1268 | +3.26 / 20.60 / -134.04 @ 2070-10-08 Venus Sup | +0.16 / 19.45 / -197.86 @ 2070-11-10 Mars Conj | 747 / 521 | 1139 / 1246 |
| 2150…2950 | 420 | -5.92 / 22.04 / +97.51 @ 2700-09-03 Venus Sup | -1.48 / 21.24 / -225.96 @ 2850-05-18 Mars Conj | 224 / 196 | 364 / 411 |
| Conj | 1284 | +3.24 / 43.50 / -400.31 @ -400-05-02 Mars Conj | -0.95 / 29.21 / -472.32 @ 1920-08-03 Neptune Conj | 608 / 676 | 975 / 1199 |
| East | 1277 | +1.30 / 30.38 / +303.10 @ -1200-12-11 Mars East | -0.10 / 17.73 / -29.97 @ 2020-10-11 Jupiter East | 654 / 623 | 1046 / 1277 |
| Opp | 1282 | +1.88 / 22.44 / +109.11 @ -1150-01-01 Uranus Opp | -0.62 / 16.92 / +29.99 @ 2044-11-05 Neptune Opp | 709 / 573 | 1118 / 1282 |
| West | 1283 | +4.23 / 31.50 / +373.37 @ -1200-04-12 Mars West | +0.46 / 17.18 / +29.89 @ 1050-04-26 Saturn West | 613 / 670 | 1047 / 1283 |
| Inf | 1117 | +1.08 / 13.28 / +74.09 @ -1200-08-14 Venus Inf | -0.22 / 17.11 / +29.98 @ -500-02-28 Mercury Inf | 812 / 305 | 1071 / 1117 |
| Sup | 1122 | -5.09 / 49.97 / +403.74 @ -2000-06-23 Venus Sup | +0.18 / 27.25 / -634.38 @ 2016-06-06 Venus Sup | 495 / 627 | 790 / 1093 |
| Mercury | 1868 | -1.72 / 23.45 / -214.90 @ -1200-10-11 Mercury Sup | -0.10 / 17.59 / +86.75 @ 2035-11-12 Mercury Sup | 1146 / 722 | 1626 / 1847 |
| Venus | 371 | -3.45 / 72.90 / +403.74 @ -2000-06-23 Venus Sup | +0.37 / 39.60 / -634.38 @ 2016-06-06 Venus Sup | 161 / 210 | 235 / 363 |
| Mars | 556 | +4.75 / 64.98 / -400.31 @ -400-05-02 Mars Conj | -2.64 / 29.08 / -333.41 @ 1919-05-09 Mars Conj | 224 / 332 | 353 / 545 |
| Jupiter | 1080 | +2.74 / 27.64 / +146.22 @ -1200-10-26 Jupiter West | -0.38 / 18.04 / +77.71 @ 1949-01-01 Jupiter Conj | 554 / 526 | 891 / 1064 |
| Saturn | 1144 | +2.57 / 26.27 / +155.51 @ -1250-12-15 Saturn Conj | -0.23 / 18.22 / +177.28 @ 2079-01-15 Saturn Conj | 574 / 570 | 951 / 1135 |
| Uranus | 1168 | +2.24 / 26.15 / +153.59 @ -1200-12-10 Uranus Conj | +0.37 / 18.91 / +101.10 @ -950-12-04 Uranus Conj | 609 / 559 | 997 / 1134 |
| Neptune | 1178 | +2.12 / 25.49 / +135.96 @ -1200-10-26 Neptune West | +0.13 / 23.01 / -472.32 @ 1920-08-03 Neptune Conj | 623 / 555 | 994 / 1163 |

</details>

<details>
<summary>Outliers by era × type</summary>

| Group | N | Library − R (s) | NAOJ − R (s) | Closer L / N | Within 30 s L / N |
|---|---:|---|---|---:|---:|
| -2000…-1050 · Conj | 38 | +23.99 / 148.62 / -342.70 @ -1850-06-01 Mars Conj | +5.28 / 28.50 / +97.90 @ -1700-07-10 Neptune Conj | 3 / 35 | 3 / 31 |
| -2000…-1050 · East | 39 | +31.25 / 101.60 / +303.10 @ -1200-12-11 Mars East | -2.38 / 15.19 / +26.92 @ -2000-03-21 Saturn East | 0 / 39 | 0 / 39 |
| -2000…-1050 · Opp | 29 | +18.97 / 75.19 / +109.11 @ -1150-01-01 Uranus Opp | -3.92 / 17.13 / -28.73 @ -1200-02-27 Saturn Opp | 0 / 29 | 0 / 29 |
| -2000…-1050 · West | 39 | +37.19 / 108.07 / +373.37 @ -1200-04-12 Mars West | -4.25 / 18.09 / +29.51 @ -1450-07-18 Mars West | 0 / 39 | 0 / 39 |
| -2000…-1050 · Inf | 5 | +60.77 / 61.83 / +74.09 @ -1200-08-14 Venus Inf | -13.29 / 16.31 / -25.30 @ -1700-03-28 Venus Inf | 0 / 5 | 0 / 5 |
| -2000…-1050 · Sup | 37 | -33.24 / 165.76 / +403.74 @ -2000-06-23 Venus Sup | +3.86 / 18.51 / +30.72 @ -1250-05-06 Mercury Sup | 0 / 37 | 0 / 36 |
| -1000…-50 · Conj | 36 | -45.36 / 134.92 / -400.31 @ -400-05-02 Mars Conj | +1.79 / 22.43 / -53.59 @ -1000-04-19 Mars Conj | 1 / 35 | 1 / 32 |
| -1000…-50 · East | 30 | -65.02 / 84.97 / -166.48 @ -350-10-07 Mars East | +10.36 / 20.82 / +29.26 @ -350-12-06 Jupiter East | 0 / 30 | 0 / 30 |
| -1000…-50 · Opp | 14 | -43.80 / 70.78 / -103.54 @ -400-04-28 Saturn Opp | +3.56 / 19.67 / +28.56 @ -200-02-14 Saturn Opp | 0 / 14 | 0 / 14 |
| -1000…-50 · West | 28 | -50.78 / 91.40 / -186.13 @ -600-04-29 Mars West | +9.02 / 19.04 / +29.85 @ -300-09-15 Jupiter West | 0 / 28 | 0 / 28 |
| -1000…-50 · Inf | 4 | -53.14 / 55.18 / -70.28 @ -400-06-11 Mercury Inf | +26.44 / 26.65 / +29.98 @ -500-02-28 Mercury Inf | 0 / 4 | 0 / 4 |
| -1000…-50 · Sup | 27 | +52.64 / 156.54 / +398.69 @ -150-03-06 Venus Sup | +5.28 / 30.70 / +129.63 @ -900-05-20 Venus Sup | 1 / 26 | 0 / 26 |
| 0…950 · Conj | 13 | +49.08 / 77.79 / +134.53 @ 450-03-04 Mars Conj | -8.46 / 18.28 / -26.79 @ 750-12-13 Jupiter Conj | 0 / 13 | 0 / 13 |
| 0…950 · East | 13 | +22.84 / 56.83 / -121.99 @ 50-02-08 Mars East | -15.80 / 22.85 / -28.68 @ 200-12-08 Saturn East | 0 / 13 | 0 / 13 |
| 0…950 · Opp | 3 | +43.65 / 43.77 / +46.80 @ 700-08-16 Neptune Opp | -22.14 / 22.30 / -24.14 @ 550-04-15 Uranus Opp | 0 / 3 | 0 / 3 |
| 0…950 · West | 8 | +43.31 / 74.23 / +126.25 @ 450-11-27 Mars West | -1.20 / 20.01 / +26.77 @ 50-05-08 Saturn West | 0 / 8 | 0 / 8 |
| 0…950 · Sup | 18 | -53.23 / 83.88 / -153.94 @ 700-08-28 Venus Sup | +13.69 / 31.15 / +101.42 @ 550-05-25 Venus Sup | 0 / 18 | 0 / 16 |
| 1000…1850 · Conj | 8 | -49.61 / 102.34 / -240.42 @ 1050-03-18 Mars Conj | +8.06 / 19.68 / +29.65 @ 1650-11-12 Jupiter Conj | 0 / 8 | 0 / 8 |
| 1000…1850 · East | 1 | -44.94 / 44.94 / -44.94 @ 1050-06-29 Uranus East | +21.13 / 21.13 / +21.13 @ 1050-06-29 Uranus East | 0 / 1 | 0 / 1 |
| 1000…1850 · Opp | 1 | +64.69 / 64.69 / +64.69 @ 1150-12-31 Saturn Opp | -28.70 / 28.70 / -28.70 @ 1150-12-31 Saturn Opp | 0 / 1 | 0 / 1 |
| 1000…1850 · West | 2 | +6.27 / 60.40 / +66.34 @ 1150-12-22 Jupiter West | +14.84 / 21.14 / +29.89 @ 1050-04-26 Saturn West | 0 / 2 | 0 / 2 |
| 1000…1850 · Sup | 6 | +22.85 / 99.27 / +156.65 @ 1450-06-16 Venus Sup | +5.17 / 9.01 / +14.28 @ 1750-12-25 Mercury Sup | 0 / 6 | 0 / 6 |
| 1900…1949 · Conj | 13 | +8.09 / 48.75 / -82.60 @ 1904-05-30 Mars Conj | -78.87 / 169.03 / -472.32 @ 1920-08-03 Neptune Conj | 6 / 7 | 4 / 6 |
| 1900…1949 · East | 1 | -53.62 / 53.62 / -53.62 @ 1939-11-29 Mars East | +26.61 / 26.61 / +26.61 @ 1939-11-29 Mars East | 0 / 1 | 0 / 1 |
| 1900…1949 · West | 2 | +66.24 / 71.40 / +92.89 @ 1909-05-13 Mars West | -26.76 / 26.82 / -28.61 @ 1932-11-29 Mars West | 0 / 2 | 0 / 2 |
| 1900…1949 · Sup | 10 | -45.96 / 84.26 / -130.05 @ 1909-04-28 Venus Sup | -3.59 / 19.52 / -27.66 @ 1910-11-26 Venus Sup | 0 / 10 | 0 / 10 |
| 1950…1999 · Conj | 11 | +42.44 / 55.90 / +91.35 @ 1991-11-08 Mars Conj | -39.01 / 84.32 / -260.74 @ 1998-05-12 Mars Conj | 3 / 8 | 2 / 8 |
| 1950…1999 · East | 5 | +30.45 / 63.95 / +81.49 @ 1952-08-16 Mars East | -15.48 / 19.67 / -29.57 @ 1952-08-16 Mars East | 0 / 5 | 0 / 5 |
| 1950…1999 · West | 1 | +98.39 / 98.39 / +98.39 @ 1956-04-29 Mars West | +13.91 / 13.91 / +13.91 @ 1956-04-29 Mars West | 0 / 1 | 0 / 1 |
| 1950…1999 · Sup | 17 | -52.96 / 71.51 / -159.85 @ 1998-10-30 Venus Sup | +3.46 / 27.24 / -71.87 @ 1954-05-08 Mercury Sup | 1 / 16 | 1 / 16 |
| 2000…2049 · Conj | 10 | +51.72 / 76.34 / +150.29 @ 2038-11-01 Mars Conj | -36.27 / 62.71 / -149.10 @ 2003-01-30 Neptune Conj | 4 / 6 | 2 / 6 |
| 2000…2049 · East | 4 | +10.13 / 61.12 / -93.64 @ 2018-12-03 Mars East | -20.98 / 21.72 / -27.84 @ 2028-12-27 Neptune East | 0 / 4 | 0 / 4 |
| 2000…2049 · West | 3 | +56.40 / 59.10 / +77.20 @ 2033-03-04 Mars West | -26.14 / 26.19 / -27.35 @ 2033-03-04 Mars West | 0 / 3 | 0 / 3 |
| 2000…2049 · Sup | 18 | -47.91 / 75.95 / -134.38 @ 2038-10-18 Venus Sup | -17.03 / 157.89 / -634.38 @ 2016-06-06 Venus Sup | 5 / 13 | 4 / 13 |
| 2050…2100 · Conj | 8 | +53.39 / 75.78 / +118.62 @ 2085-10-25 Mars Conj | -18.35 / 97.99 / -197.86 @ 2070-11-10 Mars Conj | 3 / 5 | 2 / 5 |
| 2050…2100 · East | 2 | -9.50 / 52.18 / -60.81 @ 2059-06-03 Mars East | -1.35 / 16.94 / -18.23 @ 2085-11-13 Uranus East | 0 / 2 | 0 / 2 |
| 2050…2100 · West | 4 | +68.30 / 71.35 / +103.85 @ 2082-04-21 Mars West | -8.42 / 13.82 / -21.13 @ 2073-11-14 Mars West | 0 / 4 | 0 / 4 |
| 2050…2100 · Sup | 16 | -27.34 / 85.17 / -134.04 @ 2070-10-08 Venus Sup | +7.88 / 19.92 / +31.74 @ 2081-11-12 Mercury Sup | 0 / 16 | 0 / 14 |
| 2150…2950 · Conj | 5 | -73.04 / 73.99 / -91.17 @ 2850-05-18 Mars Conj | -29.10 / 103.43 / -225.96 @ 2850-05-18 Mars Conj | 1 / 4 | 0 / 3 |
| 2150…2950 · East | 3 | -45.47 / 46.26 / -54.10 @ 2900-10-04 Mars East | +16.63 / 18.74 / +28.29 @ 2650-12-06 Jupiter East | 0 / 3 | 0 / 3 |
| 2150…2950 · West | 2 | +1.75 / 40.09 / +41.79 @ 2300-02-10 Mars West | +3.44 / 26.24 / +29.45 @ 2750-04-27 Uranus West | 0 / 2 | 0 / 2 |
| 2150…2950 · Sup | 7 | +40.01 / 77.16 / +97.51 @ 2700-09-03 Venus Sup | +2.31 / 16.55 / -23.36 @ 2350-07-23 Venus Sup | 0 / 7 | 0 / 7 |

</details>

<details>
<summary>All long-term events by era × type</summary>

| Group | N | Library − R (s) | NAOJ − R (s) | Closer L / N | Within 30 s L / N |
|---|---:|---|---|---:|---:|
| -2000…-1050 · Conj | 88 | +16.31 / 101.64 / -342.70 @ -1850-06-01 Mars Conj | +4.24 / 22.78 / +97.90 @ -1700-07-10 Neptune Conj | 15 / 73 | 29 / 80 |
| -2000…-1050 · East | 88 | +19.22 / 71.56 / +303.10 @ -1200-12-11 Mars East | -0.81 / 15.22 / -28.89 @ -1900-01-14 Neptune East | 16 / 72 | 32 / 88 |
| -2000…-1050 · Opp | 87 | +13.55 / 51.69 / +109.11 @ -1150-01-01 Uranus Opp | -1.36 / 16.35 / -29.80 @ -1700-06-23 Uranus Opp | 18 / 69 | 31 / 87 |
| -2000…-1050 · West | 85 | +21.78 / 76.26 / +373.37 @ -1200-04-12 Mars West | -2.06 / 17.49 / -29.73 @ -1800-02-21 Jupiter West | 13 / 72 | 30 / 85 |
| -2000…-1050 · Inf | 76 | +8.61 / 30.85 / +74.09 @ -1200-08-14 Venus Inf | -1.50 / 16.37 / -29.81 @ -1750-09-02 Venus Inf | 27 / 49 | 51 / 76 |
| -2000…-1050 · Sup | 74 | -22.19 / 120.09 / +403.74 @ -2000-06-23 Venus Sup | +0.32 / 18.72 / +30.72 @ -1250-05-06 Mercury Sup | 12 / 62 | 20 / 73 |
| -1000…-50 · Conj | 88 | -31.68 / 92.50 / -400.31 @ -400-05-02 Mars Conj | -1.51 / 22.92 / +101.10 @ -950-12-04 Uranus Conj | 12 / 76 | 23 / 82 |
| -1000…-50 · East | 86 | -31.58 / 59.68 / -166.48 @ -350-10-07 Mars East | +2.05 / 18.70 / -29.95 @ -600-12-23 Mars East | 13 / 73 | 28 / 86 |
| -1000…-50 · Opp | 87 | -21.65 / 43.40 / -103.54 @ -400-04-28 Saturn Opp | -2.79 / 17.01 / -29.65 @ -300-09-20 Saturn Opp | 11 / 76 | 34 / 87 |
| -1000…-50 · West | 87 | -27.38 / 60.05 / -186.13 @ -600-04-29 Mars West | -1.11 / 17.96 / +29.85 @ -300-09-15 Jupiter West | 16 / 71 | 27 / 87 |
| -1000…-50 · Inf | 77 | -15.04 / 26.36 / -70.28 @ -400-06-11 Mercury Inf | -0.67 / 17.65 / +29.98 @ -500-02-28 Mercury Inf | 29 / 48 | 58 / 77 |
| -1000…-50 · Sup | 76 | +33.56 / 98.85 / +398.69 @ -150-03-06 Venus Sup | +1.31 / 24.12 / +129.63 @ -900-05-20 Venus Sup | 14 / 62 | 20 / 74 |
| 0…950 · Conj | 85 | +16.27 / 41.14 / +134.53 @ 450-03-04 Mars Conj | -2.09 / 16.06 / -31.78 @ 150-01-06 Uranus Conj | 21 / 64 | 43 / 84 |
| 0…950 · East | 86 | +10.24 / 33.33 / -121.99 @ 50-02-08 Mars East | -1.70 / 18.59 / +29.16 @ 500-12-05 Uranus East | 28 / 58 | 51 / 86 |
| 0…950 · Opp | 87 | +8.26 / 24.08 / +54.59 @ 550-08-02 Saturn Opp | -0.84 / 17.56 / -29.93 @ 300-03-07 Neptune Opp | 42 / 45 | 65 / 87 |
| 0…950 · West | 87 | +11.27 / 34.80 / +126.25 @ 450-11-27 Mars West | +0.69 / 17.56 / -29.86 @ 150-01-09 Neptune West | 27 / 60 | 56 / 87 |
| 0…950 · Inf | 76 | +5.95 / 14.93 / +37.74 @ 700-05-08 Mercury Inf | +0.14 / 17.18 / +29.65 @ 500-02-23 Mercury Inf | 45 / 31 | 74 / 76 |
| 0…950 · Sup | 78 | -18.36 / 47.36 / -153.94 @ 700-08-28 Venus Sup | +2.19 / 21.51 / +101.42 @ 550-05-25 Venus Sup | 21 / 57 | 41 / 74 |
| 1000…1850 · Conj | 78 | -9.73 / 37.72 / -240.42 @ 1050-03-18 Mars Conj | +4.23 / 18.67 / +50.82 @ 1100-06-13 Jupiter Conj | 39 / 39 | 62 / 75 |
| 1000…1850 · East | 77 | -7.24 / 18.24 / -47.53 @ 1450-11-21 Mars East | +0.89 / 18.25 / +29.72 @ 1050-12-26 Jupiter East | 45 / 32 | 69 / 77 |
| 1000…1850 · Opp | 77 | -6.10 / 17.49 / +64.69 @ 1150-12-31 Saturn Opp | -4.83 / 17.82 / +29.91 @ 1700-09-03 Saturn Opp | 47 / 30 | 72 / 77 |
| 1000…1850 · West | 78 | -6.86 / 20.01 / +66.34 @ 1150-12-22 Jupiter West | -1.03 / 17.08 / +29.89 @ 1050-04-26 Saturn West | 43 / 35 | 69 / 78 |
| 1000…1850 · Inf | 68 | -2.14 / 9.12 / -24.53 @ 1050-04-10 Mercury Inf | +2.27 / 16.24 / +29.56 @ 1850-06-10 Mercury Inf | 51 / 17 | 68 / 68 |
| 1000…1850 · Sup | 69 | +7.74 / 36.01 / +156.65 @ 1450-06-16 Venus Sup | +1.64 / 17.52 / -36.57 @ 1200-10-23 Mercury Sup | 27 / 42 | 53 / 68 |
| 1900…1949 · Conj | 216 | +3.53 / 21.25 / -82.60 @ 1904-05-30 Mars Conj | -3.88 / 45.65 / -472.32 @ 1920-08-03 Neptune Conj | 118 / 98 | 191 / 197 |
| 1900…1949 · East | 216 | +1.94 / 16.42 / +60.37 @ 1910-01-18 Mars East | +0.98 / 17.70 / -29.95 @ 1911-04-09 Neptune East | 134 / 82 | 202 / 216 |
| 1900…1949 · Opp | 216 | +2.46 / 12.92 / +36.13 @ 1924-02-09 Neptune Opp | -0.64 / 17.34 / +29.72 @ 1946-04-13 Jupiter Opp | 144 / 72 | 209 / 216 |
| 1900…1949 · West | 218 | +4.78 / 16.91 / +92.89 @ 1909-05-13 Mars West | +3.18 / 15.86 / +29.73 @ 1943-09-20 Saturn West | 125 / 93 | 201 / 218 |
| 1900…1949 · Inf | 188 | +1.03 / 7.25 / -21.63 @ 1904-05-13 Mercury Inf | -2.73 / 17.43 / +29.52 @ 1937-04-18 Venus Inf | 158 / 30 | 188 / 188 |
| 1900…1949 · Sup | 189 | -4.90 / 27.13 / -130.05 @ 1909-04-28 Venus Sup | -0.57 / 16.99 / +29.86 @ 1941-05-06 Mercury Sup | 101 / 88 | 158 / 189 |
| 1950…1999 · Conj | 215 | +7.19 / 21.75 / +91.35 @ 1991-11-08 Mars Conj | -1.88 / 26.32 / -260.74 @ 1998-05-12 Mars Conj | 109 / 106 | 190 / 205 |
| 1950…1999 · East | 217 | +3.79 / 18.86 / +81.49 @ 1952-08-16 Mars East | -1.15 / 17.81 / +29.88 @ 1994-10-16 Uranus East | 131 / 86 | 198 / 217 |
| 1950…1999 · Opp | 218 | +1.39 / 13.06 / +42.00 @ 1956-01-21 Uranus Opp | +0.14 / 15.82 / -29.79 @ 1978-02-16 Saturn Opp | 148 / 70 | 210 / 218 |
| 1950…1999 · West | 216 | +5.93 / 18.65 / +98.39 @ 1956-04-29 Mars West | +1.87 / 17.38 / +29.81 @ 1979-03-11 Neptune West | 125 / 91 | 200 / 216 |
| 1950…1999 · Inf | 190 | +2.18 / 7.71 / +20.81 @ 1956-05-26 Mercury Inf | -0.70 / 17.08 / -29.91 @ 1999-11-15 Mercury Inf | 152 / 38 | 190 / 190 |
| 1950…1999 · Sup | 188 | -7.23 / 27.57 / -159.85 @ 1998-10-30 Venus Sup | +0.75 / 18.23 / -71.87 @ 1954-05-08 Mercury Sup | 93 / 95 | 157 / 185 |
| 2000…2049 · Conj | 218 | +7.50 / 25.06 / +150.29 @ 2038-11-01 Mars Conj | -0.80 / 22.51 / -149.10 @ 2003-01-30 Neptune Conj | 130 / 88 | 190 / 204 |
| 2000…2049 · East | 216 | +5.70 / 17.58 / -93.64 @ 2018-12-03 Mars East | -1.15 / 17.56 / -29.97 @ 2020-10-11 Jupiter East | 119 / 97 | 203 / 216 |
| 2000…2049 · Opp | 215 | +5.92 / 13.85 / +45.87 @ 2003-02-02 Jupiter Opp | +2.07 / 17.23 / +29.99 @ 2044-11-05 Neptune Opp | 132 / 83 | 209 / 215 |
| 2000…2049 · West | 217 | +8.47 / 18.80 / +77.20 @ 2033-03-04 Mars West | -0.57 / 17.94 / -29.87 @ 2024-06-20 Neptune West | 118 / 99 | 198 / 217 |
| 2000…2049 · Inf | 189 | +3.16 / 7.92 / +22.09 @ 2002-05-27 Mercury Inf | +0.48 / 16.48 / +29.67 @ 2006-11-08 Mercury Inf | 147 / 42 | 189 / 189 |
| 2000…2049 · Sup | 190 | -10.17 / 29.71 / -134.38 @ 2038-10-18 Venus Sup | +0.01 / 51.55 / -634.38 @ 2016-06-06 Venus Sup | 104 / 86 | 155 / 179 |
| 2050…2100 · Conj | 222 | +7.99 / 23.48 / +118.62 @ 2085-10-25 Mars Conj | +0.44 / 27.08 / -197.86 @ 2070-11-10 Mars Conj | 126 / 96 | 187 / 206 |
| 2050…2100 · East | 221 | +2.70 / 17.39 / +68.98 @ 2078-08-10 Mars East | +0.24 / 18.08 / +29.87 @ 2070-07-04 Saturn East | 135 / 86 | 206 / 221 |
| 2050…2100 · Opp | 221 | +5.39 / 14.02 / -38.93 @ 2098-02-05 Jupiter Opp | -1.13 / 17.08 / -29.90 @ 2056-04-06 Uranus Opp | 126 / 95 | 216 / 221 |
| 2050…2100 · West | 220 | +8.02 / 20.01 / +103.85 @ 2082-04-21 Mars West | +0.07 / 17.11 / -29.78 @ 2080-04-24 Uranus West | 110 / 110 | 198 / 220 |
| 2050…2100 · Inf | 192 | +2.40 / 7.66 / +22.38 @ 2073-06-23 Mercury Inf | +1.34 / 17.37 / +29.86 @ 2079-03-01 Mercury Inf | 154 / 38 | 192 / 192 |
| 2050…2100 · Sup | 192 | -8.64 / 32.77 / -134.04 @ 2070-10-08 Venus Sup | +0.17 / 17.32 / -34.08 @ 2079-05-08 Mercury Sup | 96 / 96 | 140 / 186 |
| 2150…2950 · Conj | 74 | -11.11 / 26.97 / -91.17 @ 2850-05-18 Mars Conj | -4.02 / 33.34 / -225.96 @ 2850-05-18 Mars Conj | 38 / 36 | 60 / 66 |
| 2150…2950 · East | 70 | -10.18 / 21.30 / -54.10 @ 2900-10-04 Mars East | +1.22 / 17.03 / -29.81 @ 2950-03-01 Uranus East | 33 / 37 | 57 / 70 |
| 2150…2950 · Opp | 74 | -5.90 / 15.25 / -35.76 @ 2900-05-08 Uranus Opp | -1.06 / 16.29 / -29.90 @ 2200-10-19 Neptune Opp | 41 / 33 | 72 / 74 |
| 2150…2950 · West | 75 | -5.52 / 18.50 / -46.94 @ 2700-05-31 Saturn West | -1.47 / 16.59 / -29.66 @ 2800-01-28 Jupiter West | 36 / 39 | 68 / 75 |
| 2150…2950 · Inf | 61 | -4.29 / 8.36 / -25.52 @ 2700-05-15 Mercury Inf | +0.83 / 18.23 / +29.68 @ 2250-08-20 Venus Inf | 49 / 12 | 61 / 61 |
| 2150…2950 · Sup | 66 | +2.42 / 32.86 / +97.51 @ 2700-09-03 Venus Sup | -4.13 / 19.96 / -93.36 @ 2850-12-13 Venus Sup | 27 / 39 | 46 / 65 |

</details>

<details>
<summary>Outliers individually, in D’s order</summary>

| NAOJ TT | Event | Hidden | L − R (s) | N − R (s) | Closer |
|---|---|:---:|---:|---:|:---:|
| -2000-01-22 11:07 | Mercury Sup |  | +98.33 | +18.06 | N |
| -2000-02-07 10:11 | Uranus East |  | -75.70 | +15.89 | N |
| -2000-02-20 04:53 | Mars East |  | -132.64 | +22.72 | N |
| -2000-03-21 00:35 | Saturn East |  | -67.11 | +26.92 | N |
| -2000-04-20 00:43 | Jupiter West |  | -98.07 | +3.56 | N |
| -2000-05-07 20:49 | Mercury Sup |  | +80.47 | -29.45 | N |
| -2000-05-15 03:03 | Uranus Conj | yes | -124.78 | -7.58 | N |
| -2000-06-08 23:45 | Neptune East |  | -121.66 | +20.17 | N |
| -2000-06-23 00:41 | Venus Sup |  | +403.74 | +26.10 | N |
| -2000-07-03 18:53 | Saturn Conj | yes | -113.76 | +4.20 | N |
| -2000-07-19 10:18 | Jupiter Opp |  | -65.16 | +17.43 | N |
| -2000-08-20 18:54 | Uranus West |  | -55.52 | +18.66 | N |
| -2000-08-25 06:23 | Mercury Sup |  | +76.56 | +1.63 | N |
| -2000-09-11 19:24 | Neptune Conj |  | -85.67 | +6.24 | N |
| -2000-10-12 10:25 | Saturn West |  | -102.50 | +29.15 | N |
| -2000-10-14 06:36 | Jupiter East |  | -102.99 | +16.55 | N |
| -2000-11-09 04:07 | Mars Conj | yes | -325.46 | +14.39 | N |
| -2000-11-15 21:31 | Uranus Opp |  | -75.11 | +20.00 | N |
| -2000-12-11 15:57 | Neptune West |  | -63.91 | +16.43 | N |
| -1950-01-04 07:20 | Mars Conj |  | -239.24 | +18.40 | N |
| -1950-01-19 12:47 | Venus Sup |  | +268.10 | +23.32 | N |
| -1950-06-06 15:35 | Saturn West |  | -128.75 | +9.77 | N |
| -1950-06-19 02:24 | Mercury Sup |  | +99.86 | +5.51 | N |
| -1950-06-30 12:51 | Uranus Opp |  | -101.50 | -8.90 | N |
| -1950-06-30 17:57 | Neptune Opp |  | -104.70 | -14.62 | N |
| -1950-07-26 01:04 | Jupiter West |  | -82.62 | +5.74 | N |
| -1950-09-04 00:30 | Saturn Opp |  | -69.83 | -0.92 | N |
| -1950-09-28 00:24 | Uranus East |  | -90.30 | -7.54 | N |
| -1950-09-28 17:39 | Neptune East |  | -92.05 | -2.05 | N |
| -1950-10-17 01:01 | Mercury Sup | yes | +156.21 | -13.74 | N |
| -1950-10-18 06:28 | Mars West |  | -139.66 | -20.53 | N |
| -1950-11-28 16:31 | Saturn East |  | -86.43 | +15.26 | N |
| -1950-12-28 11:41 | Neptune Conj |  | -95.32 | +0.57 | N |
| -1950-12-29 03:50 | Uranus Conj |  | -98.07 | -5.22 | N |
| -1900-06-01 16:12 | Mars East |  | -75.48 | -10.34 | N |
| -1900-10-17 12:11 | Jupiter West |  | -64.66 | +12.27 | N |
| -1900-11-18 13:16 | Saturn Conj |  | -61.22 | +9.71 | N |
| -1900-12-09 19:13 | Mercury Sup |  | +34.66 | -27.18 | N |
| -1850-01-29 05:05 | Saturn Opp |  | -95.62 | -19.60 | N |
| -1850-02-04 23:54 | Neptune Opp |  | -94.46 | +15.36 | N |
| -1850-02-12 17:00 | Mercury Sup |  | +107.20 | -20.50 | N |
| -1850-04-28 18:56 | Saturn East |  | -77.38 | +15.54 | N |
| -1850-05-07 16:25 | Neptune East |  | -90.53 | +8.39 | N |
| -1850-05-27 23:00 | Jupiter East |  | -127.40 | +1.57 | N |
| -1850-05-28 17:41 | Mercury Sup |  | +91.14 | +4.77 | N |
| -1850-06-01 03:07 | Mars Conj |  | -342.70 | +3.47 | N |
| -1850-06-05 05:49 | Uranus West |  | -114.65 | +22.16 | N |
| -1850-09-03 21:44 | Uranus Opp |  | -49.37 | +24.62 | N |
| -1850-09-17 10:00 | Jupiter Conj |  | -76.34 | +16.43 | N |
| -1850-09-19 06:11 | Mercury Sup |  | +94.66 | -1.02 | N |
| -1850-09-30 12:12 | Venus Sup |  | +278.46 | -28.59 | N |
| -1800-04-28 10:46 | Venus Sup |  | +84.42 | +0.92 | N |
| -1800-05-28 04:24 | Neptune Opp |  | -42.03 | +18.77 | N |
| -1800-12-06 06:48 | Jupiter Conj | yes | -15.79 | +58.78 | L |
| -1750-01-06 15:17 | Mars East |  | -57.19 | +20.54 | N |
| -1750-01-29 19:43 | Jupiter Conj |  | -84.54 | +13.62 | N |
| -1750-03-18 15:38 | Saturn West |  | -50.27 | +11.43 | N |
| -1750-05-07 22:26 | Uranus Conj |  | -83.69 | +19.65 | N |
| -1750-05-26 01:29 | Jupiter West |  | -111.03 | -6.65 | N |
| -1750-06-17 17:53 | Saturn Opp |  | -87.96 | +25.62 | N |
| -1750-06-21 00:01 | Neptune West |  | -85.90 | -25.77 | N |
| -1750-09-10 13:39 | Mars Conj |  | -91.75 | -5.72 | N |
| -1700-03-23 03:49 | Uranus West |  | +89.33 | +18.61 | N |
| -1700-03-28 01:41 | Venus Inf |  | +55.56 | -25.30 | N |
| -1700-04-04 06:24 | Neptune East |  | +59.21 | -12.38 | N |
| -1700-07-10 03:56 | Neptune Conj | yes | -3.05 | +97.90 | L |
| -1650-08-01 17:46 | Venus Sup |  | -97.68 | +14.13 | N |
| -1650-12-08 21:24 | Mercury Sup |  | -65.41 | +14.43 | N |
| -1600-09-17 07:49 | Mercury Sup |  | +58.53 | -10.47 | N |
| -1550-07-08 05:33 | Saturn East |  | +47.87 | -12.44 | N |
| -1550-09-06 14:00 | Mars East |  | +141.14 | -6.23 | N |
| -1550-09-10 15:10 | Neptune West |  | +35.64 | -26.53 | N |
| -1550-12-06 21:52 | Neptune Opp |  | +62.75 | -19.42 | N |
| -1500-06-28 02:55 | Saturn Conj | yes | +10.55 | +70.64 | L |
| -1500-07-25 22:00 | Mars Conj |  | +143.36 | -0.23 | N |
| -1500-08-06 02:48 | Uranus West |  | +59.98 | -3.66 | N |
| -1500-08-22 21:52 | Mercury Sup |  | -75.15 | +9.73 | N |
| -1500-09-25 16:51 | Jupiter Opp |  | +41.49 | -22.15 | N |
| -1500-09-26 20:21 | Neptune Conj |  | +49.12 | -28.71 | N |
| -1500-11-13 00:15 | Venus Sup | yes | -302.58 | +10.96 | N |
| -1500-12-19 10:24 | Jupiter East |  | +71.48 | -19.38 | N |
| -1500-12-26 15:04 | Neptune West |  | +64.50 | +4.03 | N |
| -1450-02-16 18:04 | Saturn Conj |  | +72.23 | +6.93 | N |
| -1450-03-16 22:44 | Uranus West |  | +86.59 | -17.90 | N |
| -1450-04-14 12:46 | Neptune West |  | +91.09 | +0.61 | N |
| -1450-06-06 14:33 | Venus Sup |  | -107.12 | +26.92 | N |
| -1450-07-16 08:28 | Neptune Opp |  | +52.06 | -8.97 | N |
| -1450-07-18 06:07 | Mars West |  | +126.75 | +29.51 | N |
| -1450-08-29 13:00 | Saturn Opp |  | +71.65 | +4.73 | N |
| -1450-09-15 11:15 | Uranus East |  | +75.78 | -6.02 | N |
| -1450-09-27 02:08 | Jupiter West |  | +70.58 | -25.10 | N |
| -1450-10-13 17:45 | Mercury Sup | yes | -129.70 | -15.10 | N |
| -1450-10-13 19:27 | Neptune East |  | +73.46 | +7.62 | N |
| -1450-11-23 12:14 | Saturn East |  | +86.83 | +15.33 | N |
| -1450-12-16 20:25 | Uranus Conj | yes | +89.48 | -33.27 | N |
| -1450-12-20 13:13 | Jupiter Opp |  | +69.45 | -10.12 | N |
| -1400-01-09 11:08 | Uranus Opp |  | +51.49 | -10.36 | N |
| -1400-03-01 17:01 | Mars East |  | +86.98 | -24.57 | N |
| -1400-04-07 23:58 | Uranus East |  | +74.23 | -0.28 | N |
| -1400-07-30 07:18 | Mercury Sup |  | -41.22 | +28.37 | N |
| -1400-11-14 21:32 | Saturn Conj |  | +56.55 | -25.34 | N |
| -1400-11-22 05:31 | Mars Conj |  | +321.09 | +21.42 | N |
| -1400-12-06 22:49 | Mercury Sup |  | -129.67 | -8.48 | N |
| -1400-12-12 17:27 | Jupiter West |  | +75.10 | +10.42 | N |
| -1350-01-18 22:01 | Mars Conj |  | +340.93 | -4.80 | N |
| -1350-01-24 05:32 | Saturn Opp |  | +74.49 | -5.96 | N |
| -1350-01-29 22:22 | Jupiter West |  | +73.23 | +6.60 | N |
| -1350-02-20 08:04 | Neptune Opp |  | +71.15 | -16.10 | N |
| -1350-04-23 08:06 | Saturn East |  | +101.64 | -23.71 | N |
| -1350-04-28 17:24 | Jupiter Opp |  | +72.45 | -0.31 | N |
| -1350-05-07 12:25 | Venus Inf |  | +41.27 | -22.12 | N |
| -1350-05-23 02:16 | Uranus West |  | +60.26 | -26.47 | N |
| -1350-07-27 21:23 | Jupiter East |  | +91.93 | -15.73 | N |
| -1350-08-22 11:28 | Uranus Opp |  | +67.90 | -17.17 | N |
| -1350-08-27 06:04 | Neptune Conj |  | +72.52 | +11.46 | N |
| -1350-10-28 08:42 | Mars West |  | +66.03 | -23.18 | N |
| -1350-11-12 07:52 | Saturn West |  | +66.38 | -28.70 | N |
| -1350-11-14 17:36 | Jupiter Conj |  | +85.26 | -31.62 | N |
| -1350-11-17 20:42 | Uranus East |  | +73.12 | -13.77 | N |
| -1350-11-26 15:53 | Neptune West |  | +62.90 | -4.60 | N |
| -1300-06-13 19:39 | Mars East |  | +71.23 | -3.52 | N |
| -1300-06-27 14:32 | Uranus East |  | +40.98 | -21.88 | N |
| -1300-07-10 03:35 | Saturn West |  | +60.34 | -16.38 | N |
| -1300-07-28 20:15 | Jupiter Opp |  | +67.57 | +1.02 | N |
| -1300-09-10 21:25 | Venus Sup |  | -227.67 | -18.34 | N |
| -1300-11-09 03:19 | Mercury Sup |  | -75.85 | +2.36 | N |
| -1300-12-11 23:13 | Neptune Conj |  | +58.77 | -18.60 | N |
| -1250-01-17 01:41 | Uranus East |  | +91.56 | +10.38 | N |
| -1250-01-18 20:50 | Mercury Sup |  | -111.80 | +26.89 | N |
| -1250-03-03 09:27 | Mercury Inf |  | +65.77 | -2.96 | N |
| -1250-03-13 00:51 | Saturn West |  | +101.33 | -8.67 | N |
| -1250-03-31 22:59 | Neptune Conj |  | +131.70 | +26.44 | N |
| -1250-04-09 21:28 | Jupiter Conj |  | +129.43 | -16.10 | N |
| -1250-04-11 15:53 | Venus Sup |  | -342.56 | +20.00 | N |
| -1250-04-23 06:17 | Uranus Conj |  | +99.66 | +16.73 | N |
| -1250-05-06 04:38 | Mercury Sup |  | -57.82 | +30.72 | N |
| -1250-06-12 03:02 | Mars Conj |  | +201.63 | +20.56 | N |
| -1250-07-06 21:31 | Neptune West |  | +94.77 | +25.81 | N |
| -1250-07-30 15:37 | Uranus West |  | +108.18 | -5.44 | N |
| -1250-08-04 13:49 | Jupiter West |  | +127.81 | -27.14 | N |
| -1250-08-22 06:34 | Mercury Sup |  | -129.40 | +3.21 | N |
| -1250-09-09 11:38 | Saturn East |  | +76.28 | -15.86 | N |
| -1250-10-29 16:30 | Jupiter Opp |  | +70.95 | -12.14 | N |
| -1250-12-15 16:27 | Saturn Conj |  | +155.51 | -10.09 | N |
| -1250-12-30 21:43 | Neptune East |  | +111.55 | -24.97 | N |
| -1250-12-31 23:43 | Mercury Sup |  | -145.12 | +25.30 | N |
| -1200-01-20 09:12 | Neptune Opp |  | +79.86 | +14.28 | N |
| -1200-02-27 13:48 | Saturn Opp |  | +72.30 | -28.73 | N |
| -1200-03-03 16:04 | Mercury Sup |  | -66.18 | -5.92 | N |
| -1200-03-09 16:08 | Uranus West |  | +87.85 | -9.48 | N |
| -1200-03-15 08:08 | Jupiter East |  | +119.10 | -1.57 | N |
| -1200-04-12 17:00 | Mars West |  | +373.37 | -8.95 | N |
| -1200-04-20 00:34 | Neptune East |  | +108.00 | +10.57 | N |
| -1200-04-23 14:41 | Mercury Inf |  | +67.17 | -2.42 | N |
| -1200-05-28 00:30 | Saturn East |  | +82.37 | -15.72 | N |
| -1200-06-09 15:57 | Uranus Opp |  | +83.82 | +21.55 | N |
| -1200-06-16 06:01 | Mercury Sup |  | -74.50 | -14.05 | N |
| -1200-07-08 08:35 | Jupiter Conj |  | +140.25 | -15.16 | N |
| -1200-07-25 18:54 | Neptune Conj |  | +121.54 | -2.25 | N |
| -1200-08-14 10:50 | Venus Inf |  | +74.09 | -13.62 | N |
| -1200-08-21 17:01 | Mars Opp |  | +91.93 | -25.16 | N |
| -1200-09-07 10:31 | Saturn Conj |  | +129.27 | +3.36 | N |
| -1200-09-08 09:45 | Uranus East |  | +114.21 | -8.79 | N |
| -1200-10-11 14:58 | Mercury Sup | yes | -214.90 | -8.51 | N |
| -1200-10-26 13:14 | Jupiter West |  | +146.22 | -5.73 | N |
| -1200-10-26 14:21 | Neptune West |  | +135.96 | -12.13 | N |
| -1200-12-10 00:32 | Uranus Conj | yes | +153.59 | +39.01 | N |
| -1200-12-11 09:38 | Mars East |  | +303.10 | -21.27 | N |
| -1200-12-13 19:46 | Saturn West |  | +138.04 | -19.75 | N |
| -1150-01-01 10:17 | Uranus Opp |  | +109.11 | -20.78 | N |
| -1150-01-17 17:41 | Mars East |  | +128.46 | +5.63 | N |
| -1150-01-23 22:40 | Saturn East |  | +65.57 | -3.31 | N |
| -1150-02-08 18:50 | Neptune West |  | +65.29 | -17.29 | N |
| -1150-03-08 10:18 | Jupiter Opp |  | +63.33 | -8.93 | N |
| -1150-03-31 11:03 | Uranus East |  | +71.40 | -21.48 | N |
| -1150-09-21 14:20 | Mars Conj |  | +40.11 | -26.50 | N |
| -1150-11-13 22:26 | Saturn Opp |  | +62.12 | -26.83 | N |
| -1150-12-05 23:27 | Mercury Sup |  | -141.86 | +17.99 | N |
| -1150-12-28 06:22 | Venus Sup |  | -314.36 | -23.18 | N |
| -1100-02-10 11:59 | Mercury Sup |  | -56.41 | +8.42 | N |
| -1100-02-27 05:14 | Neptune Conj |  | +60.88 | +0.24 | N |
| -1100-05-16 01:55 | Uranus West |  | +44.99 | -22.19 | N |
| -1100-07-14 20:56 | Venus Sup |  | -198.59 | +28.68 | N |
| -1100-08-28 17:43 | Jupiter East |  | +48.30 | -13.01 | N |
| -1100-09-18 17:59 | Mars West |  | +35.61 | -28.33 | N |
| -1100-12-15 21:08 | Jupiter Conj | yes | +89.48 | -48.47 | N |
| -1050-11-07 23:11 | Mercury Sup |  | -56.63 | +18.95 | N |
| -1000-04-08 08:08 | Neptune Opp |  | +65.86 | -26.10 | N |
| -1000-04-15 15:20 | Uranus Conj |  | +88.12 | +12.92 | N |
| -1000-04-19 16:59 | Mars Conj | yes | +293.19 | -53.59 | N |
| -1000-05-14 11:48 | Jupiter Conj |  | +85.78 | +14.06 | N |
| -1000-07-23 02:32 | Uranus West |  | +80.57 | +14.55 | N |
| -1000-08-20 16:00 | Mercury Sup |  | -112.15 | -21.89 | N |
| -1000-09-06 06:24 | Jupiter West |  | +94.23 | -6.62 | N |
| -1000-10-11 21:20 | Neptune Conj |  | +49.42 | -28.31 | N |
| -1000-10-19 20:01 | Uranus Opp |  | +44.50 | -18.22 | N |
| -1000-12-17 01:07 | Mars West |  | +122.41 | +12.12 | N |
| -1000-12-30 06:00 | Mercury Sup |  | -63.57 | +21.91 | N |
| -950-09-21 23:26 | Mars East |  | +145.96 | -18.78 | N |
| -950-10-10 12:48 | Mercury Sup | yes | -89.43 | -6.13 | N |
| -950-10-24 04:27 | Venus Sup |  | -212.75 | +26.21 | N |
| -950-11-15 02:07 | Saturn East |  | +58.09 | -9.54 | N |
| -950-11-24 19:17 | Jupiter West |  | +72.43 | -8.74 | N |
| -900-05-20 04:11 | Venus Sup | yes | -34.74 | +129.63 | L |
| -900-07-28 09:57 | Mercury Sup |  | -56.99 | +4.57 | N |
| -900-08-05 11:31 | Mars Conj |  | +155.41 | -21.56 | N |
| -900-08-24 09:18 | Neptune West |  | +52.01 | -20.98 | N |
| -900-10-25 06:18 | Jupiter Conj |  | +49.79 | -15.15 | N |
| -900-11-09 00:20 | Saturn Conj |  | +62.44 | -27.97 | N |
| -900-11-20 08:02 | Neptune Opp |  | +62.49 | -28.14 | N |
| -900-12-03 23:15 | Mercury Sup |  | -103.49 | +19.13 | N |
| -850-02-02 04:56 | Uranus Conj |  | -69.38 | +28.89 | N |
| -850-05-09 22:00 | Uranus West |  | -48.94 | +28.82 | N |
| -800-06-10 17:24 | Uranus East |  | -34.39 | +26.75 | N |
| -800-12-05 14:55 | Mars Conj |  | +140.75 | +10.86 | N |
| -750-02-02 15:25 | Mars Conj |  | -110.90 | +5.53 | N |
| -750-04-17 00:12 | Neptune Conj |  | +37.91 | -25.16 | N |
| -750-08-24 01:57 | Venus Sup |  | -180.99 | +2.51 | N |
| -750-11-07 08:52 | Mars West |  | +54.14 | -9.32 | N |
| -750-12-11 02:20 | Saturn Conj |  | +57.01 | -10.75 | N |
| -750-12-29 11:26 | Mercury Sup |  | -52.03 | +25.29 | N |
| -650-02-08 10:36 | Jupiter West |  | -59.63 | +18.33 | N |
| -650-03-15 08:36 | Uranus East |  | -65.76 | +10.35 | N |
| -650-04-13 16:18 | Mercury Sup | yes | +53.80 | -19.73 | N |
| -650-04-30 03:08 | Saturn Conj |  | -73.97 | +29.68 | N |
| -650-05-08 08:21 | Jupiter Opp |  | -60.58 | +11.82 | N |
| -650-06-23 00:41 | Mars Conj |  | -153.52 | +10.38 | N |
| -650-11-24 05:29 | Jupiter Conj |  | +60.41 | -16.97 | N |
| -650-12-02 22:16 | Mercury Sup |  | -83.34 | +29.59 | N |
| -600-04-10 07:08 | Saturn West |  | -38.38 | +29.22 | N |
| -600-04-29 10:47 | Mars West |  | -186.13 | -25.38 | N |
| -550-06-02 16:55 | Uranus East |  | -93.11 | -21.87 | N |
| -550-06-26 20:41 | Saturn East |  | -88.83 | +17.01 | N |
| -550-06-28 07:44 | Venus Sup |  | +288.22 | +7.79 | N |
| -550-09-08 08:48 | Uranus Conj |  | -29.99 | +30.87 | L |
| -550-10-02 17:32 | Mars Conj |  | -94.63 | -24.72 | N |
| -500-01-23 15:05 | Venus Sup |  | +130.92 | -27.75 | N |
| -500-02-28 06:34 | Mercury Inf |  | -35.73 | +29.98 | N |
| -450-05-16 15:11 | Neptune West |  | -49.14 | +28.00 | N |
| -450-05-18 15:45 | Uranus Opp |  | -49.62 | +19.74 | N |
| -450-06-15 04:06 | Jupiter East |  | -80.20 | +1.43 | N |
| -450-08-18 09:45 | Uranus East |  | -35.15 | +27.53 | N |
| -450-10-05 08:04 | Jupiter Conj |  | -77.68 | -11.97 | N |
| -450-10-07 10:33 | Mercury Sup |  | +99.22 | +17.22 | N |
| -400-01-30 20:40 | Saturn West |  | -119.31 | +21.26 | N |
| -400-02-04 11:02 | Mercury Inf |  | -65.22 | +21.30 | N |
| -400-03-01 11:07 | Neptune East |  | -128.97 | +20.55 | N |
| -400-03-06 20:26 | Uranus East |  | -125.38 | -29.23 | N |
| -400-03-11 16:10 | Jupiter West |  | -122.35 | +11.55 | N |
| -400-04-12 10:32 | Mercury Sup | yes | +82.07 | -0.80 | N |
| -400-04-28 23:23 | Saturn Opp |  | -103.54 | +21.80 | N |
| -400-05-02 01:14 | Mars Conj | yes | -400.31 | +51.98 | N |
| -400-06-05 14:14 | Neptune Conj |  | -115.17 | -14.99 | N |
| -400-06-09 16:57 | Jupiter Opp |  | -102.17 | -25.21 | N |
| -400-06-11 00:21 | Mercury Inf |  | -70.28 | +28.69 | N |
| -400-06-12 23:57 | Uranus Conj | yes | -120.53 | -28.68 | N |
| -400-07-26 14:16 | Mercury Sup |  | +63.45 | -6.92 | N |
| -400-07-28 23:33 | Saturn East |  | -62.77 | +11.24 | N |
| -400-09-06 23:26 | Jupiter East |  | -75.47 | -7.37 | N |
| -400-09-09 05:18 | Neptune West |  | -68.63 | +9.08 | N |
| -400-10-04 00:57 | Venus Sup |  | +307.95 | +12.45 | N |
| -400-11-30 20:28 | Mercury Sup |  | +78.87 | +14.92 | N |
| -400-12-25 04:02 | Jupiter Conj |  | -61.09 | +6.40 | N |
| -400-12-27 17:15 | Mars West |  | -98.60 | +10.58 | N |
| -350-01-20 06:35 | Uranus Conj |  | -61.05 | +0.27 | N |
| -350-02-02 01:49 | Mars West |  | -135.13 | -23.29 | N |
| -350-02-18 21:45 | Jupiter Conj |  | -111.94 | -2.24 | N |
| -350-03-23 14:29 | Neptune Opp |  | -89.49 | +2.37 | N |
| -350-04-06 23:22 | Saturn East |  | -78.36 | +15.59 | N |
| -350-04-26 02:14 | Uranus West |  | -96.60 | -13.13 | N |
| -350-05-03 13:10 | Venus Sup |  | +278.46 | -26.78 | N |
| -350-06-15 12:53 | Jupiter West |  | -71.91 | +29.02 | N |
| -350-09-11 04:58 | Mercury Sup |  | +61.31 | -2.29 | N |
| -350-09-27 01:02 | Neptune Conj |  | -58.80 | +20.83 | N |
| -350-10-07 12:19 | Mars East |  | -166.48 | -23.69 | N |
| -350-10-24 05:31 | Uranus East |  | -58.30 | +25.09 | N |
| -350-12-06 21:16 | Jupiter East |  | -50.46 | +29.26 | N |
| -300-01-10 07:13 | Neptune Conj | yes | -55.06 | +22.00 | N |
| -300-01-31 03:56 | Jupiter East |  | -76.90 | +20.80 | N |
| -300-03-10 11:50 | Saturn Conj |  | -75.50 | +3.61 | N |
| -300-05-24 06:24 | Jupiter Conj |  | -71.94 | +3.98 | N |
| -300-06-22 19:28 | Saturn West |  | -72.12 | +26.79 | N |
| -300-09-15 17:35 | Jupiter West |  | -38.93 | +29.85 | N |
| -300-10-12 21:02 | Neptune East |  | -41.42 | +26.74 | N |
| -250-08-12 03:12 | Mars West |  | -135.89 | -2.49 | N |
| -250-08-17 18:19 | Jupiter Conj |  | -70.61 | -3.78 | N |
| -200-01-19 18:49 | Jupiter West |  | -58.42 | +13.70 | N |
| -200-02-14 08:43 | Saturn Opp |  | -65.86 | +28.56 | N |
| -200-03-22 14:25 | Mars East |  | -121.20 | -13.20 | N |
| -200-04-16 10:31 | Jupiter Opp |  | -56.36 | +24.73 | N |
| -200-05-09 21:14 | Uranus Opp |  | -50.37 | +15.34 | N |
| -200-05-13 21:23 | Saturn East |  | -64.91 | +21.55 | N |
| -200-05-22 01:48 | Neptune East |  | -60.61 | +28.13 | N |
| -200-06-13 04:57 | Mercury Sup |  | +59.40 | -21.19 | N |
| -200-07-15 15:36 | Jupiter East |  | -69.31 | +27.46 | N |
| -200-08-05 21:06 | Venus Sup |  | +184.85 | +20.42 | N |
| -200-08-09 20:40 | Uranus East |  | -58.43 | +2.58 | N |
| -200-08-25 13:12 | Saturn Conj |  | -74.26 | -8.10 | N |
| -200-08-26 06:45 | Neptune Conj |  | -66.65 | -1.97 | N |
| -200-10-05 10:33 | Mercury Sup |  | +125.32 | +10.94 | N |
| -150-01-07 18:29 | Saturn East |  | -60.81 | +25.24 | N |
| -150-02-17 09:12 | Mars Conj |  | -393.05 | +20.96 | N |
| -150-02-27 14:51 | Uranus East |  | -100.00 | +3.81 | N |
| -150-03-06 12:41 | Venus Sup |  | +398.69 | -3.61 | N |
| -150-03-12 06:02 | Neptune West |  | -85.33 | +25.70 | N |
| -150-04-12 04:36 | Mercury Sup | yes | +54.43 | -17.68 | N |
| -150-04-15 08:35 | Jupiter West |  | -77.63 | +25.81 | N |
| -150-04-19 05:16 | Saturn Conj |  | -73.82 | +24.74 | N |
| -150-06-05 08:53 | Uranus Conj | yes | -79.44 | +35.53 | N |
| -150-06-12 13:58 | Neptune Opp |  | -78.86 | +0.24 | N |
| -150-07-14 20:55 | Jupiter Opp |  | -61.89 | +16.07 | N |
| -150-08-02 05:14 | Saturn West |  | -66.54 | +9.43 | N |
| -150-09-10 20:09 | Uranus West |  | -88.27 | +8.93 | N |
| -150-09-12 03:43 | Neptune East |  | -87.94 | +16.06 | N |
| -150-10-10 19:05 | Jupiter East |  | -102.56 | +24.64 | N |
| -150-11-17 11:20 | Mars West |  | -117.62 | +7.08 | N |
| -150-11-29 18:05 | Mercury Sup |  | +106.86 | -17.55 | N |
| -150-12-20 11:55 | Venus Inf |  | -41.34 | +25.79 | N |
| -100-03-26 01:41 | Jupiter Conj |  | -78.91 | +27.22 | N |
| -100-04-18 08:43 | Uranus West |  | -62.07 | +2.58 | N |
| -100-07-08 17:44 | Mars East |  | -75.97 | -3.82 | N |
| -100-09-30 02:45 | Saturn East |  | -53.08 | +28.39 | N |
| -50-02-14 08:15 | Uranus Opp |  | -67.27 | +6.80 | N |
| -50-03-21 19:27 | Mercury Sup |  | +36.88 | -27.73 | N |
| -50-06-18 18:26 | Saturn East |  | -38.00 | +28.15 | N |
| -50-07-03 21:51 | Mars Conj |  | -135.04 | -0.27 | N |
| 0-06-10 20:48 | Venus Sup |  | +87.57 | +9.79 | N |
| 50-02-08 16:47 | Mars East |  | -121.99 | +16.70 | N |
| 50-02-18 07:31 | Jupiter West |  | -64.12 | +12.54 | N |
| 50-02-27 21:44 | Mercury Sup |  | +48.82 | -21.03 | N |
| 50-05-08 23:59 | Saturn West |  | -45.45 | +26.77 | N |
| 50-06-12 22:59 | Mercury Sup |  | +48.44 | -13.10 | N |
| 50-10-14 01:10 | Mars Conj |  | -111.97 | -21.76 | N |
| 50-12-04 00:38 | Jupiter Conj | yes | -41.98 | +24.39 | N |
| 150-02-05 03:04 | Mercury Sup |  | +44.88 | -24.56 | N |
| 150-05-15 00:27 | Mars East |  | -70.59 | +23.39 | N |
| 200-04-15 13:13 | Venus Sup |  | -47.54 | +26.10 | N |
| 200-05-14 07:10 | Mars Conj |  | +83.46 | -15.67 | N |
| 200-07-27 07:54 | Jupiter Conj |  | +59.49 | -22.68 | N |
| 200-10-30 02:21 | Mercury Sup |  | -49.28 | +31.37 | N |
| 200-12-08 17:21 | Saturn East |  | +40.70 | -28.68 | N |
| 250-01-11 23:42 | Mercury Sup |  | -53.07 | +28.37 | N |
| 250-12-24 01:18 | Mercury Sup |  | -71.37 | +2.18 | N |
| 300-08-26 14:40 | Mars Conj |  | +49.11 | -14.50 | N |
| 300-12-31 05:04 | Venus Sup |  | -95.99 | +15.59 | N |
| 350-01-02 14:35 | Saturn East |  | +47.42 | -28.51 | N |
| 350-11-21 23:31 | Uranus Opp |  | +44.90 | -23.91 | N |
| 350-12-16 07:58 | Jupiter East |  | +43.21 | -19.06 | N |
| 450-03-04 01:50 | Mars Conj |  | +134.53 | +12.74 | N |
| 450-04-28 05:00 | Uranus East |  | +42.68 | -27.05 | N |
| 450-05-04 10:21 | Jupiter East |  | +49.23 | -24.71 | N |
| 450-05-06 07:53 | Neptune East |  | +42.20 | -22.79 | N |
| 450-06-14 01:45 | Saturn East |  | +52.26 | -7.80 | N |
| 450-08-26 14:39 | Jupiter Conj |  | +81.24 | -17.72 | N |
| 450-09-24 10:21 | Saturn Conj |  | +71.68 | +7.23 | N |
| 450-10-28 23:05 | Mercury Sup | yes | -106.04 | -11.64 | N |
| 450-11-07 21:55 | Uranus West |  | +62.04 | -17.35 | N |
| 450-11-11 20:19 | Neptune West |  | +64.71 | -25.24 | N |
| 450-11-27 13:02 | Mars West |  | +126.25 | +19.05 | N |
| 450-12-12 16:13 | Jupiter West |  | +78.26 | +14.36 | N |
| 500-10-27 12:38 | Venus Sup |  | -84.55 | +13.14 | N |
| 500-12-22 02:40 | Mercury Sup |  | -81.89 | +28.07 | N |
| 550-04-15 11:51 | Uranus Opp |  | +39.25 | -24.14 | N |
| 550-05-25 08:12 | Venus Sup | yes | -115.71 | +101.42 | N |
| 550-07-14 16:42 | Mars Conj |  | +100.17 | +12.26 | N |
| 550-10-01 15:50 | Mercury Sup |  | -72.97 | -2.74 | N |
| 600-04-03 05:38 | Neptune East |  | +36.17 | -25.10 | N |
| 600-11-24 07:57 | Mercury Sup |  | -100.57 | +20.63 | N |
| 650-07-26 18:44 | Neptune East |  | +35.58 | -28.61 | N |
| 700-05-16 07:07 | Neptune West |  | +59.28 | -15.71 | N |
| 700-06-03 16:14 | Jupiter East |  | +47.83 | -21.13 | N |
| 700-07-26 15:14 | Uranus Conj |  | +57.63 | -6.01 | N |
| 700-08-16 19:57 | Neptune Opp |  | +46.80 | -18.38 | N |
| 700-08-28 02:43 | Venus Sup |  | -153.94 | -11.49 | N |
| 700-10-19 20:47 | Mars West |  | +65.53 | -23.99 | N |
| 700-12-01 01:45 | Saturn East |  | +52.24 | -12.05 | N |
| 750-01-09 11:07 | Mercury Sup |  | -57.70 | +25.84 | N |
| 750-03-29 01:19 | Venus Sup |  | -97.29 | +28.56 | N |
| 750-12-13 15:10 | Jupiter Conj | yes | +46.28 | -26.79 | N |
| 850-01-10 18:24 | Neptune Conj | yes | +43.22 | -17.94 | N |
| 900-09-06 02:25 | Mars Conj |  | +65.20 | -23.52 | N |
| 1050-01-16 11:31 | Saturn Conj |  | -42.45 | +24.60 | N |
| 1050-03-18 12:21 | Mars Conj |  | -240.42 | +2.51 | N |
| 1050-04-26 15:49 | Saturn West |  | -53.81 | +29.89 | N |
| 1050-06-29 05:13 | Uranus East |  | -44.94 | +21.13 | N |
| 1150-12-14 00:20 | Uranus Conj | yes | +63.30 | -19.28 | N |
| 1150-12-22 01:49 | Jupiter West |  | +66.34 | -0.20 | N |
| 1150-12-31 14:03 | Saturn Opp |  | +64.69 | -28.70 | N |
| 1250-08-11 01:38 | Venus Sup |  | +97.76 | +8.72 | N |
| 1250-11-05 21:58 | Mars Conj | yes | -78.80 | -5.68 | N |
| 1400-06-07 00:03 | Mars Conj |  | -77.88 | +18.73 | N |
| 1400-11-20 07:37 | Venus Sup | yes | -106.71 | +6.72 | N |
| 1450-06-16 02:16 | Venus Sup |  | +156.65 | -7.39 | N |
| 1450-07-01 00:50 | Uranus Conj |  | -42.38 | +26.40 | N |
| 1500-01-06 21:03 | Venus Sup |  | -51.86 | +10.23 | N |
| 1650-11-12 08:33 | Jupiter Conj |  | -43.33 | +29.65 | N |
| 1750-12-25 22:14 | Mercury Sup |  | -50.45 | +14.28 | N |
| 1850-03-03 02:04 | Venus Sup |  | +91.72 | -1.58 | N |
| 1850-11-29 15:36 | Mars Conj |  | +65.05 | -12.43 | N |
| 1900-01-16 04:49 | Mars Conj |  | +47.20 | -15.29 | N |
| 1901-12-09 20:42 | Uranus Conj | yes | -5.77 | -77.03 | L |
| 1904-05-30 17:06 | Mars Conj |  | -82.60 | +20.77 | N |
| 1906-02-14 09:38 | Venus Sup |  | +47.50 | -25.64 | N |
| 1909-04-03 11:10 | Saturn Conj |  | +50.81 | -16.54 | N |
| 1909-04-28 17:50 | Venus Sup |  | -130.05 | +12.67 | N |
| 1909-05-13 15:09 | Mars West |  | +92.89 | -24.91 | N |
| 1909-12-03 06:49 | Mercury Sup |  | -44.84 | +16.47 | N |
| 1910-11-26 13:53 | Venus Sup |  | -93.10 | -27.66 | N |
| 1915-09-12 18:19 | Venus Sup |  | -128.32 | -8.50 | N |
| 1917-02-28 21:09 | Mars Conj |  | +70.60 | -3.88 | N |
| 1919-05-09 18:08 | Mars Conj | yes | +46.05 | -333.41 | L |
| 1920-08-03 23:24 | Neptune Conj | yes | +16.23 | -472.32 | L |
| 1930-06-20 15:34 | Jupiter Conj | yes | +29.06 | -38.54 | L |
| 1932-11-29 15:10 | Mars West |  | +39.58 | -28.61 | N |
| 1934-04-14 13:55 | Mars Conj |  | -59.33 | +9.21 | N |
| 1936-06-11 00:02 | Mars Conj |  | -66.69 | +28.01 | N |
| 1939-11-29 08:12 | Mars East |  | -53.62 | +26.61 | N |
| 1940-01-31 18:54 | Mercury Sup |  | +45.97 | -26.01 | N |
| 1941-04-19 07:34 | Venus Sup |  | -92.76 | -14.61 | N |
| 1941-12-22 00:36 | Mercury Sup |  | -49.84 | +24.59 | N |
| 1942-05-22 03:19 | Uranus Conj | yes | -14.86 | +57.99 | L |
| 1944-06-27 03:57 | Venus Sup |  | +68.41 | -5.93 | N |
| 1944-11-14 18:26 | Mars Conj | yes | +42.75 | -153.70 | L |
| 1947-08-05 17:24 | Saturn Conj |  | +31.70 | -30.58 | N |
| 1947-09-03 14:24 | Venus Sup |  | -82.51 | +18.76 | N |
| 1950-11-13 24:00 | Venus Sup |  | -64.08 | +25.50 | N |
| 1952-08-16 09:29 | Mars East |  | +81.49 | -29.57 | N |
| 1954-01-14 18:34 | Mercury Sup |  | -42.24 | +25.00 | N |
| 1954-05-08 23:02 | Mercury Sup | yes | -9.62 | -71.87 | L |
| 1954-06-30 17:38 | Jupiter Conj | yes | +14.17 | -67.81 | L |
| 1956-04-29 15:57 | Mars West |  | +98.39 | +13.91 | N |
| 1956-09-04 16:18 | Jupiter Conj |  | +34.75 | -29.06 | N |
| 1957-01-08 14:23 | Mars East |  | +48.92 | -23.37 | N |
| 1958-11-11 12:21 | Venus Sup |  | -60.74 | +5.21 | N |
| 1961-12-14 18:29 | Mars Conj |  | +71.60 | -9.71 | N |
| 1962-01-27 10:20 | Venus Sup |  | -72.79 | +29.09 | N |
| 1962-08-24 13:40 | Uranus Conj |  | +38.00 | -23.64 | N |
| 1965-04-12 04:22 | Venus Sup |  | -60.96 | +25.07 | N |
| 1966-11-09 00:40 | Venus Sup |  | -92.92 | -25.95 | N |
| 1970-01-24 20:28 | Venus Sup |  | -47.24 | +25.58 | N |
| 1971-03-06 19:04 | Mercury Sup |  | -36.10 | +24.82 | N |
| 1973-04-09 19:14 | Venus Sup |  | -61.02 | +6.48 | N |
| 1974-10-14 12:57 | Mars Conj |  | +88.36 | +8.65 | N |
| 1978-01-22 06:16 | Venus Sup |  | +50.01 | -14.12 | N |
| 1984-08-29 22:03 | Mars East |  | +57.00 | -4.60 | N |
| 1986-01-19 16:06 | Venus Sup |  | -115.87 | +16.07 | N |
| 1986-11-15 18:43 | Mars East |  | -79.02 | +2.23 | N |
| 1986-12-27 14:05 | Neptune Conj |  | -42.69 | +26.55 | N |
| 1987-12-23 07:53 | Mercury Sup |  | -49.70 | +20.30 | N |
| 1988-12-22 19:47 | Uranus Conj | yes | +19.88 | -49.89 | L |
| 1989-04-04 23:30 | Venus Sup |  | +37.89 | -24.62 | N |
| 1990-11-01 15:16 | Venus Sup |  | -70.62 | +3.40 | N |
| 1991-11-08 09:17 | Mars Conj | yes | +91.35 | +13.20 | N |
| 1993-12-27 02:29 | Mars Conj |  | +65.55 | -15.94 | N |
| 1994-01-17 02:05 | Venus Sup |  | -44.51 | +18.27 | N |
| 1997-01-19 13:08 | Jupiter Conj |  | +47.36 | -20.68 | N |
| 1998-05-12 19:43 | Mars Conj | yes | +38.54 | -260.74 | L |
| 1998-10-30 04:23 | Venus Sup |  | -159.85 | -29.45 | N |
| 1999-08-07 20:57 | Mars East |  | +43.85 | -22.08 | N |
| 2002-11-14 04:41 | Mercury Sup | yes | -24.09 | +36.15 | L |
| 2003-01-30 23:33 | Neptune Conj | yes | +52.80 | -149.10 | L |
| 2003-03-13 11:39 | Saturn East |  | +50.90 | -12.88 | N |
| 2005-02-03 19:29 | Neptune Conj | yes | +7.54 | -63.76 | L |
| 2008-06-09 04:22 | Venus Sup | yes | +29.42 | +153.59 | L |
| 2010-10-17 01:06 | Mercury Sup |  | -40.58 | +21.11 | N |
| 2014-10-25 07:32 | Venus Sup |  | -75.85 | +4.79 | N |
| 2016-06-06 21:40 | Venus Sup | yes | -0.17 | -634.38 | L |
| 2018-01-09 07:03 | Venus Sup |  | -118.44 | +10.03 | N |
| 2018-12-03 00:35 | Mars East |  | -93.64 | -24.20 | N |
| 2022-10-22 21:19 | Venus Sup |  | -113.08 | +25.46 | N |
| 2024-06-04 15:33 | Venus Sup | yes | -15.41 | -96.00 | L |
| 2024-09-30 21:11 | Mercury Sup |  | -41.91 | +29.63 | N |
| 2026-05-22 14:27 | Uranus Conj | yes | +40.27 | -25.36 | N |
| 2027-08-12 00:22 | Venus Sup |  | +75.85 | -2.23 | N |
| 2028-05-30 22:47 | Uranus Conj | yes | +3.27 | -93.86 | L |
| 2028-12-21 08:01 | Mars West |  | +57.97 | -24.07 | N |
| 2028-12-27 08:37 | Neptune East |  | +33.98 | -27.84 | N |
| 2030-10-20 11:14 | Venus Sup |  | -93.91 | +23.61 | N |
| 2033-01-12 23:58 | Mercury Sup |  | -59.76 | +17.29 | N |
| 2033-03-04 14:29 | Mars West |  | +77.20 | -27.35 | N |
| 2034-01-04 02:11 | Venus Sup |  | +60.47 | -26.54 | N |
| 2034-08-19 05:23 | Mars Conj |  | +52.02 | -18.91 | N |
| 2035-03-27 09:45 | Uranus East |  | +49.27 | -19.00 | N |
| 2035-11-12 01:59 | Mercury Sup | yes | -38.89 | +86.75 | L |
| 2036-09-23 15:46 | Mars Conj |  | +106.38 | -15.71 | N |
| 2038-10-18 01:42 | Venus Sup |  | -134.38 | +12.22 | N |
| 2038-10-22 00:41 | Uranus West |  | +34.05 | -27.02 | N |
| 2038-11-01 07:02 | Mars Conj | yes | +150.29 | +22.00 | N |
| 2042-01-01 12:18 | Venus Sup |  | -79.16 | +5.51 | N |
| 2043-02-20 17:48 | Mars Conj |  | +113.76 | +16.25 | N |
| 2044-01-05 19:39 | Jupiter Conj | yes | +41.29 | -45.69 | L |
| 2046-10-15 16:03 | Venus Sup |  | -92.99 | -2.11 | N |
| 2047-06-25 02:58 | Mars Conj |  | -50.42 | +11.45 | N |
| 2049-12-29 21:55 | Venus Sup |  | -99.45 | +28.60 | N |
| 2050-04-06 18:51 | Mars West |  | +56.48 | -8.60 | N |
| 2053-03-16 11:06 | Venus Sup |  | +110.32 | -10.09 | N |
| 2055-11-28 13:53 | Mars Conj |  | +75.24 | -17.00 | N |
| 2059-06-03 00:06 | Mars East |  | -60.81 | +15.54 | N |
| 2062-10-10 21:47 | Venus Sup |  | -95.16 | +25.14 | N |
| 2065-01-30 09:12 | Mercury Sup |  | -43.91 | +29.57 | N |
| 2065-12-24 17:34 | Venus Sup |  | +115.30 | -26.31 | N |
| 2068-10-01 21:52 | Mars Conj |  | +49.39 | -27.07 | N |
| 2069-03-11 12:15 | Venus Sup |  | -57.03 | +3.60 | N |
| 2069-12-10 20:06 | Uranus Conj | yes | +21.77 | -67.56 | L |
| 2070-10-08 12:47 | Venus Sup |  | -134.04 | +15.53 | N |
| 2070-11-10 18:24 | Mars Conj | yes | +104.89 | -197.86 | L |
| 2073-11-04 09:56 | Jupiter West |  | +53.47 | -12.84 | N |
| 2073-11-14 03:26 | Mars West |  | +59.40 | -21.13 | N |
| 2078-10-06 03:45 | Venus Sup |  | -124.28 | +27.90 | N |
| 2079-01-15 00:21 | Saturn Conj | yes | +24.09 | +177.28 | L |
| 2080-12-03 00:07 | Mercury Sup |  | +57.94 | -3.12 | N |
| 2081-11-12 09:04 | Mercury Sup | yes | -45.47 | +31.74 | N |
| 2081-12-19 13:18 | Venus Sup |  | -45.22 | +30.64 | N |
| 2082-04-21 14:54 | Mars West |  | +103.85 | +8.90 | N |
| 2085-03-06 12:37 | Venus Sup |  | +59.77 | -11.67 | N |
| 2085-10-25 11:06 | Mars Conj |  | +118.62 | +2.49 | N |
| 2085-11-13 19:56 | Uranus East |  | +41.82 | -18.23 | N |
| 2086-10-03 19:25 | Venus Sup |  | -87.32 | +20.28 | N |
| 2087-12-09 13:25 | Mars Conj |  | +91.26 | -24.37 | N |
| 2088-05-17 09:03 | Venus Sup |  | -61.33 | +0.69 | N |
| 2091-07-25 02:59 | Venus Sup |  | +79.23 | -15.39 | N |
| 2094-06-17 05:48 | Mars Conj |  | -58.13 | +7.30 | N |
| 2094-10-01 10:54 | Venus Sup |  | -97.80 | +14.88 | N |
| 2096-05-15 01:43 | Venus Sup |  | -68.44 | -7.36 | N |
| 2200-04-16 14:14 | Venus Sup |  | -45.50 | +20.83 | N |
| 2300-02-10 13:04 | Mars West |  | +41.79 | -22.57 | N |
| 2350-07-23 19:44 | Venus Sup |  | +56.99 | -23.36 | N |
| 2500-02-03 02:05 | Mars Conj |  | -66.09 | +12.73 | N |
| 2500-10-29 10:29 | Venus Sup |  | -77.61 | +0.75 | N |
| 2550-10-24 05:49 | Saturn East |  | -48.42 | +13.93 | N |
| 2650-12-06 21:27 | Jupiter East |  | -33.89 | +28.29 | N |
| 2700-05-24 21:25 | Jupiter Conj |  | -59.75 | +2.00 | N |
| 2700-06-10 04:20 | Uranus Conj | yes | -65.65 | +40.10 | N |
| 2700-09-03 06:20 | Venus Sup |  | +97.51 | +10.46 | N |
| 2700-10-26 20:18 | Mars Conj |  | -82.54 | +25.61 | N |
| 2750-04-02 04:50 | Venus Sup |  | +75.17 | -20.35 | N |
| 2750-04-27 15:12 | Uranus West |  | -38.30 | +29.45 | N |
| 2850-05-18 19:12 | Mars Conj | yes | -91.17 | -225.96 | L |
| 2900-07-10 06:05 | Venus Sup |  | +78.89 | +10.20 | N |
| 2900-10-04 10:59 | Mars East |  | -54.10 | +7.66 | N |
| 2950-01-29 20:54 | Venus Sup |  | +94.63 | +17.61 | N |

</details>

<details>
<summary>Random controls individually, in D’s order</summary>

| NAOJ TT | Event | Hidden | L − R (s) | N − R (s) | Closer |
|---|---|:---:|---:|---:|:---:|
| -1950-03-29 20:19 | Neptune West |  | -19.42 | -21.21 | L |
| -1650-07-24 20:58 | Uranus Conj |  | +12.73 | -8.43 | N |
| -1600-05-27 11:48 | Mercury Sup |  | +14.38 | +5.27 | N |
| -1550-03-25 17:54 | Jupiter West |  | +26.25 | +19.18 | N |
| -1550-07-09 06:10 | Mercury Sup |  | -48.16 | +9.15 | N |
| -1500-06-29 22:43 | Jupiter West |  | +10.40 | -4.90 | N |
| -1400-02-06 23:11 | Jupiter Opp |  | +35.12 | +1.24 | N |
| -1400-10-18 22:20 | Uranus West |  | +30.32 | +27.56 | N |
| -1150-03-10 19:19 | Venus Inf |  | +42.71 | -17.09 | N |
| -1150-08-11 18:12 | Neptune East |  | +23.81 | +5.73 | N |
| -950-03-03 05:49 | Uranus West |  | -7.70 | -0.60 | N |
| -950-08-08 11:59 | Jupiter Conj |  | +68.25 | +8.54 | N |
| -800-09-13 09:39 | Mercury Inf |  | -6.19 | +1.94 | N |
| -700-09-05 22:43 | Jupiter Conj |  | -39.10 | +5.89 | N |
| -650-12-22 01:03 | Uranus Opp |  | +47.78 | +14.97 | N |
| -550-04-19 17:07 | Jupiter Conj |  | -69.28 | -29.46 | N |
| -300-08-30 06:02 | Uranus Conj |  | -30.18 | -28.49 | N |
| -300-12-26 13:23 | Mercury Inf |  | +0.23 | +29.63 | L |
| -200-02-29 06:51 | Mercury Sup |  | +55.13 | +16.13 | N |
| -100-03-30 13:45 | Neptune Conj |  | -59.48 | -19.36 | N |
| 0-09-23 02:28 | Uranus Opp |  | -5.98 | -15.33 | L |
| 100-08-17 22:29 | Jupiter Opp |  | +12.85 | -11.41 | N |
| 100-10-01 20:39 | Mercury Inf |  | -6.20 | +3.77 | N |
| 150-01-06 17:28 | Uranus Conj |  | -37.99 | -31.78 | N |
| 200-04-29 13:33 | Neptune West |  | +12.27 | -11.84 | N |
| 200-12-24 21:54 | Mercury Inf |  | +12.89 | +18.49 | L |
| 250-03-26 17:54 | Jupiter Opp |  | -2.45 | -23.51 | L |
| 250-08-19 03:07 | Venus Inf |  | +11.91 | -11.42 | N |
| 400-03-29 22:17 | Saturn West |  | +23.88 | -5.37 | N |
| 400-07-22 03:43 | Neptune West |  | -1.39 | -17.54 | L |
| 400-11-30 12:18 | Venus Inf |  | +11.14 | +14.29 | L |
| 550-01-22 04:16 | Saturn Conj |  | +43.80 | +8.95 | N |
| 550-08-02 00:56 | Saturn Opp |  | +54.59 | +0.50 | N |
| 650-10-25 09:17 | Mars Conj | yes | +58.77 | +28.14 | N |
| 700-01-09 07:41 | Mercury Inf |  | +15.88 | -15.68 | N |
| 750-05-25 20:58 | Mars East |  | +32.18 | -27.36 | N |
| 800-01-30 19:23 | Saturn Opp |  | -4.14 | +19.74 | L |
| 800-08-10 14:12 | Saturn Conj |  | +8.34 | +29.50 | L |
| 950-01-26 16:14 | Venus Sup |  | +1.03 | -23.29 | L |
| 950-07-01 04:45 | Mercury Sup |  | +4.84 | -3.82 | N |
| 950-10-24 07:21 | Jupiter Conj |  | -4.52 | +2.69 | N |
| 950-11-27 15:05 | Neptune West |  | -4.58 | +19.48 | L |
| 950-12-23 15:36 | Saturn West |  | +4.94 | +16.30 | L |
| 1000-01-08 15:33 | Mercury Sup |  | -19.42 | -15.86 | N |
| 1000-09-26 12:08 | Jupiter East |  | -8.72 | -16.81 | L |
| 1050-07-06 02:22 | Jupiter West |  | -39.08 | -12.96 | N |
| 1150-03-12 21:51 | Uranus West |  | +11.83 | -1.12 | N |
| 1150-03-16 03:02 | Mercury Inf |  | +7.35 | -24.18 | L |
| 1200-01-04 16:02 | Uranus Opp |  | +17.56 | +10.68 | N |
| 1200-06-29 22:28 | Mercury Sup |  | +10.91 | +13.00 | L |
| 1200-11-29 18:40 | Neptune East |  | +31.66 | -15.97 | N |
| 1250-08-14 16:46 | Saturn East |  | -27.70 | +19.26 | N |
| 1250-10-29 13:33 | Jupiter East |  | -8.20 | -15.56 | L |
| 1300-10-30 01:23 | Mars West |  | -25.72 | -7.47 | N |
| 1300-11-13 12:34 | Saturn West |  | +3.21 | -13.63 | L |
| 1350-06-01 08:04 | Mercury Inf |  | +7.53 | -5.70 | N |
| 1450-03-16 20:26 | Mercury Sup |  | +12.85 | +21.69 | L |
| 1450-12-13 05:38 | Neptune West |  | -7.44 | +10.22 | L |
| 1500-12-02 04:49 | Jupiter East |  | -13.59 | +29.50 | L |
| 1550-05-20 16:18 | Jupiter Conj |  | +0.44 | -3.32 | L |
| 1550-07-20 20:52 | Saturn Opp |  | -12.95 | -18.84 | L |
| 1550-12-08 02:36 | Jupiter Opp |  | -4.63 | +17.22 | L |
| 1600-07-14 15:26 | Saturn East |  | -9.87 | +9.86 | N |
| 1600-08-25 15:05 | Jupiter Conj |  | -8.63 | +20.94 | L |
| 1700-05-13 18:20 | Mercury Inf |  | -4.68 | +23.92 | L |
| 1850-03-25 02:30 | Mars East |  | -35.37 | -16.77 | N |
| 1850-03-31 22:33 | Saturn Conj |  | -22.53 | +13.91 | N |
| 1850-10-08 15:24 | Mercury Inf |  | +2.40 | +5.71 | L |
| 1900-07-08 11:04 | Venus Inf |  | +7.22 | -28.20 | L |
| 1901-07-13 11:58 | Mercury Inf |  | -2.11 | +21.08 | L |
| 1901-09-06 07:01 | Uranus East |  | -12.52 | -24.79 | L |
| 1903-04-13 02:52 | Mercury Sup |  | -15.28 | +14.13 | N |
| 1904-03-24 05:32 | Neptune East |  | -21.98 | +24.02 | L |
| 1904-03-26 21:20 | Mercury Sup |  | +16.20 | -4.27 | N |
| 1905-03-10 04:46 | Mercury Sup |  | +7.91 | -15.79 | L |
| 1905-04-27 09:50 | Venus Inf |  | +3.29 | -2.99 | N |
| 1906-11-30 05:51 | Mercury Inf |  | +1.23 | -21.66 | L |
| 1907-10-09 07:34 | Neptune West |  | +8.59 | +11.40 | L |
| 1909-09-18 13:25 | Jupiter Conj |  | +11.02 | -6.17 | N |
| 1909-10-11 04:03 | Uranus East |  | +20.19 | -24.01 | L |
| 1910-10-15 14:23 | Uranus East |  | +15.43 | +11.59 | N |
| 1911-01-11 12:17 | Neptune Opp |  | +18.38 | -14.70 | N |
| 1911-02-03 11:08 | Jupiter West |  | +9.13 | +7.67 | N |
| 1911-08-09 04:54 | Mars West |  | +5.77 | +15.14 | L |
| 1911-09-09 15:08 | Mercury Inf |  | -0.92 | -21.01 | L |
| 1911-10-18 06:46 | Neptune West |  | -1.39 | +19.38 | L |
| 1911-11-10 06:11 | Saturn Opp |  | -7.49 | -0.35 | N |
| 1912-08-22 09:26 | Mercury Inf |  | -2.03 | +13.26 | L |
| 1913-07-05 14:58 | Jupiter Opp |  | +11.07 | -1.97 | N |
| 1914-09-25 22:05 | Saturn West |  | +29.60 | -20.70 | N |
| 1915-04-18 19:21 | Neptune East |  | +7.94 | +16.38 | L |
| 1916-02-05 08:16 | Mercury Inf |  | +3.30 | +8.90 | L |
| 1916-10-28 14:54 | Neptune West |  | +12.23 | +4.39 | N |
| 1917-03-29 17:17 | Mercury Sup |  | -14.66 | -11.62 | N |
| 1917-04-26 09:27 | Venus Sup |  | -30.56 | -6.69 | N |
| 1918-02-10 01:45 | Venus Inf |  | -2.81 | +1.82 | N |
| 1918-04-25 08:52 | Neptune East |  | +22.98 | +12.89 | N |
| 1918-10-08 20:54 | Jupiter West |  | +11.96 | +17.58 | L |
| 1924-03-08 08:12 | Uranus Conj |  | +23.32 | +9.96 | N |
| 1924-12-09 23:49 | Uranus East |  | -2.88 | +16.90 | L |
| 1925-05-01 22:26 | Saturn Opp |  | -17.76 | -16.64 | N |
| 1925-07-10 10:24 | Jupiter Opp |  | +2.04 | -13.85 | L |
| 1927-02-26 23:06 | Saturn West |  | -4.52 | -15.57 | L |
| 1927-05-16 01:58 | Neptune East |  | -6.65 | -20.19 | L |
| 1928-03-24 06:07 | Uranus Conj |  | -16.49 | -21.34 | L |
| 1928-08-01 15:24 | Jupiter West |  | -1.65 | -8.91 | L |
| 1929-02-07 03:42 | Mercury Inf |  | -4.46 | -8.95 | L |
| 1929-11-27 14:03 | Mercury Sup |  | -19.50 | +28.52 | L |
| 1930-07-08 04:58 | Uranus West |  | +7.92 | -18.91 | L |
| 1934-02-08 06:22 | Saturn Conj |  | -26.31 | +25.39 | N |
| 1934-03-02 06:59 | Neptune Opp |  | -20.30 | -3.69 | N |
| 1935-05-10 00:20 | Jupiter Opp |  | +1.33 | +2.73 | L |
| 1936-07-24 03:29 | Mercury Sup |  | +7.75 | +23.48 | L |
| 1937-03-25 06:16 | Mercury Sup |  | -1.87 | +5.92 | L |
| 1937-09-11 21:19 | Neptune Conj |  | -0.87 | +6.24 | L |
| 1938-08-21 00:21 | Jupiter Opp |  | +1.81 | -22.40 | L |
| 1940-06-13 23:25 | Neptune East |  | -7.74 | +11.15 | L |
| 1940-11-03 21:01 | Saturn Opp |  | +13.66 | -10.11 | N |
| 1940-11-11 23:31 | Mercury Inf |  | +0.09 | +21.28 | L |
| 1941-05-06 05:37 | Mercury Sup | yes | -19.26 | +29.86 | L |
| 1943-03-22 04:52 | Neptune Opp |  | +8.45 | +28.39 | L |
| 1943-05-26 19:18 | Uranus Conj | yes | +0.73 | -42.58 | L |
| 1943-09-20 02:53 | Saturn West |  | -17.80 | +29.73 | L |
| 1943-12-05 18:32 | Mars Opp |  | +11.14 | +25.62 | L |
| 1944-09-27 05:37 | Neptune Conj |  | +2.88 | -10.98 | L |
| 1945-12-30 15:22 | Neptune West |  | +11.42 | -8.57 | N |
| 1948-11-28 04:55 | Saturn West |  | +4.21 | +7.17 | L |
| 1954-10-21 13:52 | Uranus West |  | +28.28 | +24.36 | N |
| 1955-09-01 07:57 | Venus Sup |  | -9.77 | -26.93 | L |
| 1957-03-20 18:20 | Mercury Sup |  | -1.84 | +15.06 | L |
| 1957-06-14 04:12 | Jupiter East |  | +1.09 | +27.28 | L |
| 1959-10-30 21:11 | Neptune Conj |  | +6.16 | +14.81 | L |
| 1959-11-24 10:56 | Mercury Inf |  | +1.91 | -20.44 | L |
| 1960-03-23 00:47 | Jupiter West |  | -10.02 | -15.28 | L |
| 1960-04-07 22:44 | Saturn West |  | -5.02 | -3.77 | N |
| 1960-09-25 01:09 | Mars West |  | +17.79 | -6.50 | N |
| 1961-12-16 08:05 | Mercury Sup |  | -31.88 | +19.32 | N |
| 1962-10-28 23:41 | Saturn East |  | +34.25 | -25.45 | N |
| 1965-04-08 13:26 | Mercury Inf |  | +7.12 | -18.87 | L |
| 1966-02-11 08:00 | Neptune West |  | -29.85 | -28.57 | N |
| 1966-06-06 18:10 | Uranus East |  | +9.93 | -11.30 | L |
| 1966-06-21 04:00 | Saturn West |  | -5.25 | +8.92 | L |
| 1966-09-13 06:32 | Uranus Conj |  | +17.50 | +20.84 | L |
| 1966-11-14 17:44 | Neptune Conj |  | +32.22 | +5.97 | N |
| 1968-04-05 02:09 | Saturn Conj |  | -27.89 | -5.28 | N |
| 1968-06-16 06:39 | Uranus East |  | -6.06 | +7.76 | L |
| 1968-12-25 15:20 | Uranus West |  | +23.52 | -14.54 | N |
| 1969-06-18 13:12 | Jupiter East |  | -4.03 | +20.57 | L |
| 1971-12-10 04:11 | Jupiter Conj |  | -18.99 | +11.49 | N |
| 1972-01-09 09:50 | Uranus West |  | -13.35 | +16.73 | L |
| 1972-06-04 21:22 | Mercury Sup |  | +13.21 | -7.02 | N |
| 1973-03-13 20:17 | Mercury Inf |  | +13.22 | -4.04 | N |
| 1974-02-13 15:54 | Jupiter Conj |  | -6.72 | -7.61 | L |
| 1976-04-25 05:06 | Uranus Opp |  | -15.83 | +2.91 | N |
| 1977-01-31 16:23 | Uranus West |  | +7.35 | +10.81 | L |
| 1977-04-30 16:45 | Mercury Inf |  | +16.65 | +27.50 | L |
| 1979-11-20 04:37 | Mercury Inf |  | +8.01 | +18.53 | L |
| 1980-09-12 13:49 | Neptune East |  | -12.13 | +18.48 | L |
| 1983-07-21 08:58 | Saturn East |  | -3.46 | +10.57 | L |
| 1984-06-01 22:07 | Uranus Opp |  | -16.91 | +21.04 | L |
| 1984-09-27 07:30 | Jupiter East |  | +21.64 | -26.46 | L |
| 1986-03-26 17:47 | Neptune West |  | +1.25 | +28.58 | L |
| 1986-06-11 14:42 | Uranus Opp |  | -11.29 | -4.72 | N |
| 1986-07-10 05:29 | Mars Opp |  | -11.17 | +22.63 | L |
| 1988-06-30 09:47 | Neptune Opp |  | -0.07 | +13.33 | L |
| 1992-11-21 22:10 | Mercury Inf |  | +0.82 | -18.07 | L |
| 1993-01-23 15:43 | Mercury Sup |  | -4.36 | +21.80 | L |
| 1994-01-12 17:00 | Uranus Conj |  | +17.68 | -4.22 | N |
| 1995-10-20 11:45 | Uranus East |  | +5.13 | -22.93 | L |
| 1995-12-18 21:44 | Jupiter Conj | yes | +5.92 | -3.46 | N |
| 1997-03-11 15:35 | Mercury Sup |  | -21.43 | -11.30 | N |
| 1997-05-11 05:17 | Jupiter West |  | +3.71 | +8.72 | L |
| 1998-01-19 22:35 | Neptune Conj |  | +4.40 | -5.17 | L |
| 1998-01-28 20:09 | Uranus Conj |  | -6.60 | -3.67 | N |
| 2000-01-24 18:09 | Neptune Conj | yes | +3.54 | -24.21 | L |
| 2000-05-10 19:46 | Saturn Conj |  | -3.83 | +2.14 | N |
| 2001-05-15 13:07 | Uranus West |  | +13.91 | +13.89 | N |
| 2001-05-25 12:34 | Saturn Conj |  | +5.17 | -19.09 | L |
| 2001-06-14 12:39 | Jupiter Conj |  | +19.62 | +0.63 | N |
| 2003-02-02 09:13 | Jupiter Opp |  | +45.87 | +13.63 | N |
| 2003-08-24 10:03 | Uranus Opp |  | +2.69 | -23.31 | L |
| 2003-08-28 18:00 | Mars Opp |  | +4.23 | +8.31 | L |
| 2003-12-27 01:12 | Mercury Inf |  | +6.15 | -5.83 | N |
| 2005-02-14 10:51 | Mercury Sup |  | -26.96 | +18.41 | N |
| 2005-06-01 01:59 | Uranus West |  | +11.05 | +18.20 | L |
| 2006-01-27 22:49 | Saturn Opp |  | -10.41 | -25.10 | L |
| 2006-10-23 06:47 | Mars Conj |  | +50.21 | -1.87 | N |
| 2008-02-06 18:20 | Mercury Inf |  | -5.24 | +4.52 | N |
| 2008-04-16 07:25 | Mercury Sup |  | +6.19 | -7.55 | L |
| 2008-10-06 20:54 | Mercury Inf |  | +4.59 | -3.20 | N |
| 2010-01-04 19:07 | Mercury Inf |  | -4.02 | -8.92 | L |
| 2010-06-22 00:28 | Uranus West |  | +3.11 | -14.31 | L |
| 2010-09-03 12:36 | Mercury Inf |  | +4.14 | +5.14 | L |
| 2010-09-21 11:37 | Jupiter Opp |  | +16.81 | +8.51 | N |
| 2010-12-16 21:48 | Jupiter East |  | -3.56 | -1.05 | N |
| 2012-02-07 09:04 | Mercury Sup |  | -3.57 | +24.43 | L |
| 2012-11-22 07:12 | Neptune East |  | -12.71 | -17.56 | L |
| 2012-12-03 01:46 | Jupiter Opp |  | -5.19 | -14.52 | L |
| 2013-03-29 00:39 | Uranus Conj |  | -8.69 | +11.77 | L |
| 2013-08-27 01:44 | Neptune Opp |  | -11.60 | +2.14 | N |
| 2014-01-03 00:15 | Mars West |  | +14.86 | -13.76 | N |
| 2016-07-16 13:33 | Uranus West |  | +5.14 | +13.56 | L |
| 2018-08-06 23:29 | Jupiter East |  | -7.87 | +26.68 | L |
| 2020-01-13 15:17 | Saturn Conj | yes | +15.42 | +6.89 | N |
| 2020-06-06 19:12 | Mars West |  | +19.06 | -7.46 | N |
| 2022-03-05 14:08 | Jupiter Conj |  | -9.63 | +24.02 | L |
| 2024-02-28 08:44 | Mercury Sup |  | -2.38 | -1.55 | N |
| 2025-01-16 02:40 | Mars Opp |  | -0.36 | +15.54 | L |
| 2027-12-11 22:18 | Mercury Sup |  | -35.94 | +6.80 | N |
| 2028-03-21 02:37 | Mars Conj |  | -6.51 | +6.53 | L |
| 2029-04-12 04:06 | Jupiter Opp |  | -5.03 | -5.27 | L |
| 2029-09-10 22:14 | Uranus West |  | -16.23 | -3.56 | N |
| 2029-12-31 12:29 | Mercury Inf |  | +1.24 | -14.54 | L |
| 2031-01-01 05:54 | Neptune East |  | +17.52 | +2.42 | N |
| 2032-04-20 08:30 | Jupiter West |  | -2.48 | -0.65 | N |
| 2032-09-05 22:49 | Mercury Sup |  | -27.17 | +12.98 | N |
| 2033-10-11 17:08 | Neptune Opp |  | -3.94 | +7.51 | L |
| 2037-01-07 13:15 | Uranus Opp |  | +8.14 | -9.63 | L |
| 2037-04-05 01:09 | Uranus East |  | +5.70 | +10.06 | L |
| 2038-03-27 20:42 | Mercury Inf |  | -4.62 | -20.76 | L |
| 2038-11-23 02:59 | Mercury Inf |  | +10.29 | +22.00 | L |
| 2039-01-17 01:04 | Uranus Opp |  | +1.83 | -20.97 | L |
| 2040-06-13 06:47 | Jupiter East |  | -0.61 | +20.57 | L |
| 2041-02-04 04:01 | Mercury Inf |  | +13.56 | +19.27 | L |
| 2041-10-05 06:26 | Mercury Inf |  | +8.54 | +22.95 | L |
| 2041-10-20 09:09 | Saturn Conj |  | +31.55 | +28.14 | N |
| 2042-03-29 12:44 | Mercury Sup |  | +6.93 | +23.55 | L |
| 2042-04-23 07:30 | Saturn Opp |  | -0.53 | +20.96 | L |
| 2043-05-03 22:26 | Uranus East |  | -22.65 | +5.66 | N |
| 2044-02-09 05:52 | Uranus Opp |  | +24.55 | +24.16 | N |
| 2044-02-23 14:17 | Mercury Sup |  | -13.61 | -23.47 | L |
| 2044-08-06 15:55 | Neptune West |  | -3.56 | -17.95 | L |
| 2047-02-05 11:48 | Neptune East |  | +10.51 | +19.52 | L |
| 2047-05-09 17:49 | Neptune Conj |  | -10.26 | +24.78 | L |
| 2047-12-28 20:04 | Saturn Conj |  | +24.41 | -3.40 | N |
| 2048-02-07 22:59 | Neptune East |  | +1.54 | +19.61 | L |
| 2049-12-27 06:00 | Mercury Inf |  | +9.46 | +20.13 | L |
| 2050-02-11 21:31 | Neptune East |  | +24.06 | -2.37 | N |
| 2050-03-05 07:15 | Mercury Sup |  | -22.20 | +22.42 | L |
| 2051-05-17 18:59 | Jupiter East |  | -35.53 | -13.15 | N |
| 2052-05-20 15:10 | Neptune Conj |  | +16.72 | -1.40 | N |
| 2052-11-23 01:24 | Neptune Opp |  | +11.23 | +24.19 | L |
| 2057-04-11 13:11 | Uranus Opp |  | -14.73 | +12.73 | N |
| 2057-07-28 04:30 | Saturn West |  | -0.64 | +12.39 | L |
| 2057-10-17 10:21 | Uranus Conj |  | +25.47 | -6.74 | N |
| 2058-03-20 17:44 | Jupiter Conj |  | -6.89 | -29.72 | L |
| 2059-01-19 15:34 | Mercury Sup |  | -36.23 | -23.27 | N |
| 2061-06-11 07:54 | Saturn Conj |  | +18.99 | +18.27 | N |
| 2064-11-27 14:02 | Mercury Inf |  | +0.42 | -20.36 | L |
| 2065-03-15 07:21 | Mercury Inf |  | +2.56 | +16.23 | L |
| 2065-05-19 16:15 | Uranus Opp |  | +4.81 | -23.32 | L |
| 2066-05-24 14:48 | Uranus Opp |  | +8.12 | -29.52 | L |
| 2067-04-20 06:47 | Mercury Sup |  | -12.18 | -21.29 | L |
| 2068-06-07 12:32 | Saturn East |  | -20.75 | +22.71 | L |
| 2070-04-13 05:17 | Mercury Inf |  | -1.00 | +3.40 | L |
| 2070-06-12 02:30 | Uranus Opp |  | -3.95 | +21.97 | L |
| 2070-07-02 04:18 | Neptune Conj |  | -4.43 | +4.25 | N |
| 2071-09-16 16:56 | Uranus East |  | +9.58 | +8.76 | N |
| 2073-07-14 06:37 | Jupiter Conj | yes | +30.17 | +35.31 | L |
| 2075-01-01 04:11 | Uranus Conj |  | +24.74 | -7.95 | N |
| 2075-05-26 16:36 | Jupiter East |  | -10.83 | +23.07 | L |
| 2076-01-04 04:35 | Jupiter West |  | +19.19 | -13.82 | N |
| 2076-09-15 13:17 | Saturn East |  | -20.24 | -20.01 | N |
| 2078-08-29 11:49 | Jupiter East |  | +26.59 | -16.45 | N |
| 2078-12-17 22:49 | Jupiter Conj |  | +12.72 | -9.74 | N |
| 2081-03-06 07:13 | Venus Inf |  | +15.94 | -28.59 | L |
| 2081-10-30 09:32 | Neptune West |  | +36.68 | -14.52 | N |
| 2083-03-03 13:45 | Mercury Sup |  | +11.14 | -13.57 | L |
| 2084-01-30 16:25 | Neptune Opp |  | -12.69 | +23.88 | L |
| 2085-05-16 01:24 | Uranus West |  | -7.35 | +25.04 | L |
| 2086-08-14 10:57 | Mercury Sup |  | -5.96 | -3.62 | N |
| 2086-12-27 02:39 | Mars Opp |  | +6.68 | -20.80 | L |
| 2090-12-22 10:24 | Jupiter Conj | yes | +41.46 | -11.33 | N |
| 2091-06-10 08:43 | Uranus West |  | -26.74 | -22.83 | N |
| 2093-04-24 19:11 | Mercury Sup |  | +6.36 | -3.37 | N |
| 2093-06-18 03:45 | Uranus West |  | +15.53 | -1.77 | N |
| 2095-01-13 05:42 | Mercury Inf |  | +4.20 | -0.75 | N |
| 2096-08-30 14:32 | Neptune Conj |  | +4.02 | +22.43 | L |
| 2097-05-28 11:57 | Neptune East |  | +12.67 | -8.85 | N |
| 2097-06-01 17:07 | Saturn East |  | +12.10 | -18.75 | L |
| 2099-03-08 14:18 | Jupiter Opp |  | +5.67 | -19.63 | L |
| 2100-01-08 01:20 | Uranus East |  | +12.62 | -13.40 | L |
| 2100-07-18 02:00 | Uranus West |  | -4.41 | +25.89 | L |
| 2150-11-21 06:13 | Mercury Inf |  | +3.25 | +7.41 | L |
| 2250-10-08 00:55 | Jupiter West |  | -6.97 | -3.73 | N |
| 2250-11-26 20:20 | Saturn Conj |  | +23.69 | +11.82 | N |
| 2300-01-25 11:58 | Saturn Opp |  | +12.52 | +19.51 | L |
| 2350-07-11 16:08 | Saturn West |  | -18.05 | -20.77 | L |
| 2500-08-24 08:06 | Mercury Sup |  | +6.07 | -23.20 | L |
| 2550-01-18 11:25 | Saturn Conj | yes | +2.79 | +23.39 | L |
| 2550-05-29 11:09 | Venus Sup |  | -27.14 | +3.44 | N |
| 2550-07-14 22:09 | Mars East |  | -4.62 | +7.98 | L |
| 2650-04-25 10:49 | Mars West |  | -15.97 | -14.83 | N |
| 2750-02-04 09:24 | Jupiter Opp |  | +5.88 | +5.05 | N |
| 2750-08-23 22:44 | Jupiter Conj |  | -11.17 | +4.06 | N |
| 2750-11-23 18:33 | Saturn Conj |  | +14.83 | +4.05 | N |
| 2800-07-28 00:07 | Saturn Conj | yes | -25.51 | +19.34 | N |
| 2850-06-11 02:21 | Mercury Inf |  | -19.22 | -17.16 | N |
| 2850-10-05 12:46 | Saturn Opp |  | -14.33 | -20.51 | L |
| 2950-11-17 09:33 | Neptune Conj |  | +3.49 | +25.19 | L |

</details>

## Rise and set

I matched the [published horizon rule](../../docs/conventions.md) and the [actual spherical parallax approximation](../../src/core.cpp) at three test coordinates, with no terrain, polar motion or varying weather. These are **2,524,499 returned events** over 641,997 site-days. Each site covers every local mean day in 586 years, comprising 1700–2100, years 0 and 1 of every 50-year block from −2000 through 2951, and 2998–2999, the last two complete years. Overlaps count once. Sites are (latitude, east longitude) = (0°, 0°), (45°, 90°) and (−35°, −120°). Local mean midnight starts each 86,400 s window. Rows group by the window’s local year and extrema show the reference TT instant.

[horizon.cpp](../23-probes/A/horizon.cpp) takes every finite `mdcSunRiseSet` and `mdcMoonRiseSet` result. For trial UT u, form TT with the same ΔT bridge and use u as UT1. R supplies apparent geocentric RA, declination and distance, SOFA `iauGst06a` supplies GAST and `iauHd2ae` gives unrefracted altitude h. The zero conditions are

- Sun, `h + 50′`, with the fixed 16′ solar radius and 34′ refraction.
- Moon, `h − asin(6378/d) cos(h) + 34′ + asin(1737.4/d)`, with d in km.

Require the correct crossing direction inside ±90 s, refine the zero and recheck opposite signs within ±0.38 ms. Convert each solved UT to TT before subtraction. This compares the specified model at a common Earth rotation time. Actual observations depend on ΔT, refraction and the horizon.

The second table gives a first-order check in **seconds RMS**. [altitude.cpp](../23-probes/A/altitude.cpp) divides the library’s negative limb height at the reference time by the public local slope measured over ±10 s. “Solver” uses the residual height at the returned time, with positive sign. “Unexplained” is the remainder after subtracting both. “Sidereal time” measures the effect of advancing the library’s local hour angle from its mean sidereal time to SOFA GAST with all positions held fixed. “With GAST” subtracts this contribution from the observed error. This diagnostic lowers the sample RMS to **0.286–0.295 s** before changing the orbits. A longitude-only estimate misses Earth rotation, declination and the angle at which the body crosses the horizon.

| Group | N | Mean s | RMS s | Worst s | Reference TT at worst | Same UT min | Same TT min |
|---|---:|---:|---:|---:|---|---:|---:|
| All sampled · Sunrise | 641,997 | +0.08 | 0.95 | +6.107 | -1950-01-01 14:27:44 45°N | 98.70% | 98.70% |
| All sampled · Sunset | 641,997 | +0.08 | 0.95 | +6.120 | -1950-06-26 02:23:43 45°N | 98.71% | 98.71% |
| All sampled · Moonrise | 620,249 | +0.10 | 0.97 | +5.908 | -1950-07-07 01:14:28 45°N | 98.67% | 98.67% |
| All sampled · Moonset | 620,256 | +0.09 | 0.97 | +5.885 | -1950-01-10 13:01:39 45°N | 98.68% | 98.68% |
| 1700…2100 · Sunrise | 439,386 | -0.00 | 0.79 | -1.585 | 2073-06-03 22:17:29 45°N | 98.80% | 98.80% |
| 1700…2100 · Sunset | 439,386 | +0.00 | 0.79 | -1.731 | 2001-08-22 12:56:26 45°N | 98.81% | 98.82% |
| 1700…2100 · Moonrise | 424,506 | +0.01 | 0.81 | -2.006 | 2005-01-12 03:21:56 45°N | 98.80% | 98.79% |
| 1700…2100 · Moonset | 424,509 | -0.01 | 0.81 | +1.834 | 1785-03-05 04:46:27 45°N | 98.81% | 98.79% |

| Event | Total | From height | Solver | Unexplained | Sidereal time | With GAST |
|---|---:|---:|---:|---:|---:|---:|
| All sampled · Sunrise | 0.94995 | 0.94994 | 0.00000 | 0.00002 | 0.89830 | 0.28614 |
| All sampled · Sunset | 0.95096 | 0.95095 | 0.00144 | 0.00002 | 0.89829 | 0.28673 |
| All sampled · Moonrise | 0.97193 | 0.97193 | 0.00146 | 0.00002 | 0.92980 | 0.29415 |
| All sampled · Moonset | 0.97104 | 0.97104 | 0.00083 | 0.00002 | 0.92978 | 0.29487 |
| 1700…2100 · Sunrise | 0.79246 | 0.79246 | 0.00000 | 0.00001 | 0.74512 | 0.27049 |
| 1700…2100 · Sunset | 0.79252 | 0.79252 | 0.00174 | 0.00001 | 0.74512 | 0.27075 |
| 1700…2100 · Moonrise | 0.81115 | 0.81114 | 0.00177 | 0.00001 | 0.77127 | 0.28538 |
| 1700…2100 · Moonset | 0.81133 | 0.81134 | 0.00100 | 0.00001 | 0.77126 | 0.28642 |
| −2000…−1049 · Sunrise | 2.14117 | 2.14116 | 0.00001 | 0.00007 | 2.04783 | 0.40397 |
| −2000…−1049 · Sunset | 2.14750 | 2.14749 | 0.00001 | 0.00007 | 2.04780 | 0.40588 |
| −2000…−1049 · Moonrise | 2.19661 | 2.19660 | 0.00001 | 0.00007 | 2.11959 | 0.37095 |
| −2000…−1049 · Moonset | 2.18928 | 2.18927 | 0.00001 | 0.00007 | 2.11943 | 0.37152 |

<details>
<summary>Sunrise by era and site</summary>

| Group | N | Mean s | RMS s | Worst s | Reference TT at worst | Same UT min | Same TT min |
|---|---:|---:|---:|---:|---|---:|---:|
| -2000…2999 · pooled | 641,997 | +0.08 | 0.95 | +6.107 | -1950-01-01 14:27:44 45°N | 98.70% | 98.70% |
| -2000…2999 · 0° | 213,999 | +0.08 | 0.91 | +4.870 | -1950-01-24 18:53:46 | 98.73% | 98.75% |
| -2000…2999 · 45°N | 213,999 | +0.08 | 0.99 | +6.107 | -1950-01-01 14:27:44 | 98.65% | 98.68% |
| -2000…2999 · 35°S | 213,999 | +0.09 | 0.95 | +5.533 | -1950-06-26 03:40:22 | 98.72% | 98.67% |
| 1700…2100 · pooled | 439,386 | -0.00 | 0.79 | -1.585 | 2073-06-03 22:17:29 45°N | 98.80% | 98.80% |
| 1700…2100 · 0° | 146,462 | -0.00 | 0.75 | -1.289 | 2038-10-30 05:41:38 | 98.84% | 98.85% |
| 1700…2100 · 45°N | 146,462 | -0.00 | 0.84 | -1.585 | 2073-06-03 22:17:29 | 98.74% | 98.78% |
| 1700…2100 · 35°S | 146,462 | +0.00 | 0.79 | -1.460 | 1999-12-05 12:40:00 | 98.82% | 98.76% |
| 1900…2100 · pooled | 220,242 | -0.03 | 0.79 | -1.585 | 2073-06-03 22:17:29 45°N | 98.81% | 98.85% |
| 1900…2100 · 0° | 73,414 | -0.03 | 0.75 | -1.289 | 2038-10-30 05:41:38 | 98.92% | 98.91% |
| 1900…2100 · 45°N | 73,414 | -0.03 | 0.84 | -1.585 | 2073-06-03 22:17:29 | 98.71% | 98.79% |
| 1900…2100 · 35°S | 73,414 | -0.03 | 0.79 | -1.460 | 1999-12-05 12:40:00 | 98.81% | 98.84% |
| -2000…-1049 · pooled | 43,809 | +1.33 | 2.14 | +6.107 | -1950-01-01 14:27:44 45°N | 97.22% | 97.33% |
| -2000…-1049 · 0° | 14,603 | +1.33 | 2.11 | +4.870 | -1950-01-24 18:53:46 | 97.09% | 97.33% |
| -2000…-1049 · 45°N | 14,603 | +1.32 | 2.17 | +6.107 | -1950-01-01 14:27:44 | 97.23% | 97.32% |
| -2000…-1049 · 35°S | 14,603 | +1.33 | 2.14 | +5.533 | -1950-06-26 03:40:22 | 97.34% | 97.34% |
| -1000…-49 · pooled | 43,806 | -0.16 | 0.80 | -2.022 | -0999-06-16 05:07:54 45°N | 98.76% | 98.83% |
| -1000…-49 · 0° | 14,602 | -0.16 | 0.74 | -1.533 | -0699-11-10 11:23:47 | 98.78% | 98.87% |
| -1000…-49 · 45°N | 14,602 | -0.17 | 0.85 | -2.022 | -0999-06-16 05:07:54 | 98.80% | 98.79% |
| -1000…-49 · 35°S | 14,602 | -0.15 | 0.80 | -1.836 | -0699-11-24 18:23:51 | 98.69% | 98.84% |
| 0…951 · pooled | 43,809 | +0.08 | 0.81 | +1.559 | 0151-01-07 04:15:15 45°N | 98.86% | 98.81% |
| 0…951 · 0° | 14,603 | +0.08 | 0.77 | +1.311 | 0950-02-24 06:42:30 | 98.88% | 98.92% |
| 0…951 · 45°N | 14,603 | +0.08 | 0.85 | +1.559 | 0151-01-07 04:15:15 | 98.81% | 98.77% |
| 0…951 · 35°S | 14,603 | +0.09 | 0.81 | +1.444 | 0951-07-14 15:35:24 | 98.88% | 98.75% |
| 1000…1651 · pooled | 30,666 | +0.09 | 0.78 | +1.570 | 1301-07-08 22:27:42 45°N | 98.87% | 98.92% |
| 1000…1651 · 0° | 10,222 | +0.09 | 0.73 | +1.305 | 1100-02-18 06:30:12 | 98.92% | 98.87% |
| 1000…1651 · 45°N | 10,222 | +0.09 | 0.82 | +1.570 | 1301-07-08 22:27:42 | 98.76% | 98.94% |
| 1000…1651 · 35°S | 10,222 | +0.09 | 0.78 | +1.458 | 1250-07-09 15:16:13 | 98.93% | 98.94% |
| 1700…1899 · pooled | 219,144 | +0.03 | 0.79 | +1.561 | 1771-01-17 01:34:43 45°N | 98.80% | 98.75% |
| 1700…1899 · 0° | 73,048 | +0.03 | 0.75 | +1.255 | 1788-02-07 06:11:22 | 98.77% | 98.79% |
| 1700…1899 · 45°N | 73,048 | +0.03 | 0.84 | +1.561 | 1771-01-17 01:34:43 | 98.78% | 98.77% |
| 1700…1899 · 35°S | 73,048 | +0.03 | 0.79 | +1.410 | 1752-07-12 15:06:12 | 98.84% | 98.68% |
| 1900…1999 · pooled | 109,572 | +0.01 | 0.79 | -1.542 | 1962-06-01 22:16:57 45°N | 98.79% | 98.86% |
| 1900…1999 · 0° | 36,524 | +0.01 | 0.74 | +1.224 | 1918-08-09 06:02:22 | 98.92% | 98.92% |
| 1900…1999 · 45°N | 36,524 | +0.01 | 0.83 | -1.542 | 1962-06-01 22:16:57 | 98.64% | 98.85% |
| 1900…1999 · 35°S | 36,524 | +0.01 | 0.79 | -1.460 | 1999-12-05 12:40:00 | 98.81% | 98.83% |
| 2000…2100 · pooled | 110,670 | -0.07 | 0.80 | -1.585 | 2073-06-03 22:17:29 45°N | 98.83% | 98.83% |
| 2000…2100 · 0° | 36,890 | -0.07 | 0.75 | -1.289 | 2038-10-30 05:41:38 | 98.92% | 98.91% |
| 2000…2100 · 45°N | 36,890 | -0.07 | 0.84 | -1.585 | 2073-06-03 22:17:29 | 98.77% | 98.73% |
| 2000…2100 · 35°S | 36,890 | -0.07 | 0.79 | +1.412 | 2012-07-19 15:04:19 | 98.82% | 98.86% |
| 2101…2451 · pooled | 16,428 | -0.10 | 0.81 | -1.391 | 2300-12-21 01:45:56 45°N | 98.75% | 98.72% |
| 2101…2451 · 0° | 5,476 | -0.11 | 0.77 | -1.201 | 2150-11-18 05:46:54 | 98.87% | 98.87% |
| 2101…2451 · 45°N | 5,476 | -0.10 | 0.85 | -1.391 | 2300-12-21 01:45:56 | 98.74% | 98.78% |
| 2101…2451 · 35°S | 5,476 | -0.11 | 0.81 | -1.224 | 2351-12-15 12:54:24 | 98.65% | 98.52% |
| 2500…2999 · pooled | 24,093 | -0.09 | 0.83 | -1.621 | 2950-06-02 23:25:34 45°N | 98.90% | 98.69% |
| 2500…2999 · 0° | 8,031 | -0.09 | 0.79 | -1.457 | 2950-11-03 06:47:41 | 99.03% | 98.64% |
| 2500…2999 · 45°N | 8,031 | -0.09 | 0.87 | -1.621 | 2950-06-02 23:25:34 | 98.84% | 98.66% |
| 2500…2999 · 35°S | 8,031 | -0.09 | 0.82 | -1.483 | 2651-12-01 13:15:17 | 98.82% | 98.77% |

</details>

<details>
<summary>Sunset by era and site</summary>

| Group | N | Mean s | RMS s | Worst s | Reference TT at worst | Same UT min | Same TT min |
|---|---:|---:|---:|---:|---|---:|---:|
| -2000…2999 · pooled | 641,997 | +0.08 | 0.95 | +6.120 | -1950-06-26 02:23:43 45°N | 98.71% | 98.71% |
| -2000…2999 · 0° | 213,999 | +0.08 | 0.91 | +4.878 | -1950-01-25 07:00:52 | 98.74% | 98.79% |
| -2000…2999 · 45°N | 213,999 | +0.09 | 0.99 | +6.120 | -1950-06-26 02:23:43 | 98.65% | 98.63% |
| -2000…2999 · 35°S | 213,999 | +0.08 | 0.95 | +5.662 | -1950-01-02 16:06:14 | 98.74% | 98.70% |
| 1700…2100 · pooled | 439,386 | +0.00 | 0.79 | -1.731 | 2001-08-22 12:56:26 45°N | 98.81% | 98.82% |
| 1700…2100 · 0° | 146,462 | -0.00 | 0.75 | -1.289 | 2038-10-29 17:48:31 | 98.83% | 98.89% |
| 1700…2100 · 45°N | 146,462 | +0.00 | 0.84 | -1.731 | 2001-08-22 12:56:26 | 98.72% | 98.76% |
| 1700…2100 · 35°S | 146,462 | -0.00 | 0.79 | +1.430 | 1771-01-18 03:16:41 | 98.87% | 98.81% |
| 1900…2100 · pooled | 220,242 | -0.03 | 0.79 | -1.731 | 2001-08-22 12:56:26 45°N | 98.82% | 98.84% |
| 1900…2100 · 0° | 73,414 | -0.03 | 0.75 | -1.289 | 2038-10-29 17:48:31 | 98.84% | 98.91% |
| 1900…2100 · 45°N | 73,414 | -0.03 | 0.84 | -1.731 | 2001-08-22 12:56:26 | 98.74% | 98.79% |
| 1900…2100 · 35°S | 73,414 | -0.03 | 0.79 | +1.362 | 1919-01-04 03:18:09 | 98.87% | 98.83% |
| -2000…-1049 · pooled | 43,809 | +1.33 | 2.15 | +6.120 | -1950-06-26 02:23:43 45°N | 97.29% | 97.39% |
| -2000…-1049 · 0° | 14,603 | +1.33 | 2.11 | +4.878 | -1950-01-25 07:00:52 | 97.35% | 97.49% |
| -2000…-1049 · 45°N | 14,603 | +1.35 | 2.19 | +6.120 | -1950-06-26 02:23:43 | 97.27% | 97.26% |
| -2000…-1049 · 35°S | 14,603 | +1.33 | 2.14 | +5.662 | -1950-01-02 16:06:14 | 97.24% | 97.41% |
| -1000…-49 · pooled | 43,806 | -0.16 | 0.80 | -2.082 | -0849-12-02 16:44:06 45°N | 98.82% | 98.67% |
| -1000…-49 · 0° | 14,602 | -0.16 | 0.74 | -1.531 | -0699-11-10 23:30:52 | 98.84% | 98.83% |
| -1000…-49 · 45°N | 14,602 | -0.14 | 0.86 | -2.082 | -0849-12-02 16:44:06 | 98.86% | 98.55% |
| -1000…-49 · 35°S | 14,602 | -0.17 | 0.79 | -1.612 | -0700-06-11 06:26:17 | 98.77% | 98.63% |
| 0…951 · pooled | 43,809 | +0.09 | 0.81 | +1.592 | 0951-07-14 14:15:01 45°N | 98.86% | 98.85% |
| 0…951 · 0° | 14,603 | +0.08 | 0.77 | +1.311 | 0950-02-24 18:49:10 | 98.88% | 99.05% |
| 0…951 · 45°N | 14,603 | +0.09 | 0.85 | +1.592 | 0951-07-14 14:15:01 | 98.69% | 98.69% |
| 0…951 · 35°S | 14,603 | +0.08 | 0.80 | +1.428 | 0151-01-07 05:54:53 | 99.00% | 98.82% |
| 1000…1651 · pooled | 30,666 | +0.09 | 0.78 | +1.690 | 1250-07-08 13:57:17 45°N | 98.81% | 98.84% |
| 1000…1651 · 0° | 10,222 | +0.09 | 0.73 | +1.305 | 1100-02-17 18:37:04 | 98.85% | 98.92% |
| 1000…1651 · 45°N | 10,222 | +0.09 | 0.83 | +1.690 | 1250-07-08 13:57:17 | 98.91% | 98.76% |
| 1000…1651 · 35°S | 10,222 | +0.09 | 0.78 | +1.429 | 1100-01-22 03:34:40 | 98.66% | 98.85% |
| 1700…1899 · pooled | 219,144 | +0.03 | 0.79 | +1.610 | 1752-07-11 13:46:24 45°N | 98.79% | 98.80% |
| 1700…1899 · 0° | 73,048 | +0.03 | 0.75 | +1.256 | 1788-02-07 18:18:18 | 98.82% | 98.87% |
| 1700…1899 · 45°N | 73,048 | +0.03 | 0.84 | +1.610 | 1752-07-11 13:46:24 | 98.70% | 98.73% |
| 1700…1899 · 35°S | 73,048 | +0.03 | 0.79 | +1.430 | 1771-01-18 03:16:41 | 98.86% | 98.78% |
| 1900…1999 · pooled | 109,572 | +0.01 | 0.79 | -1.627 | 1999-12-05 10:20:01 45°N | 98.83% | 98.83% |
| 1900…1999 · 0° | 36,524 | +0.01 | 0.74 | +1.225 | 1918-08-08 18:09:22 | 98.90% | 98.87% |
| 1900…1999 · 45°N | 36,524 | +0.02 | 0.84 | -1.627 | 1999-12-05 10:20:01 | 98.72% | 98.84% |
| 1900…1999 · 35°S | 36,524 | +0.01 | 0.79 | +1.362 | 1919-01-04 03:18:09 | 98.88% | 98.79% |
| 2000…2100 · pooled | 110,670 | -0.07 | 0.80 | -1.731 | 2001-08-22 12:56:26 45°N | 98.81% | 98.85% |
| 2000…2100 · 0° | 36,890 | -0.07 | 0.75 | -1.289 | 2038-10-29 17:48:31 | 98.79% | 98.94% |
| 2000…2100 · 45°N | 36,890 | -0.07 | 0.84 | -1.731 | 2001-08-22 12:56:26 | 98.76% | 98.74% |
| 2000…2100 · 35°S | 36,890 | -0.07 | 0.79 | -1.356 | 2037-06-08 00:56:23 | 98.87% | 98.86% |
| 2101…2451 · pooled | 16,428 | -0.11 | 0.81 | -1.485 | 2351-12-16 10:33:14 45°N | 98.76% | 98.55% |
| 2101…2451 · 0° | 5,476 | -0.11 | 0.77 | -1.201 | 2150-11-17 17:53:51 | 98.74% | 98.58% |
| 2101…2451 · 45°N | 5,476 | -0.11 | 0.85 | -1.485 | 2351-12-16 10:33:14 | 98.89% | 98.59% |
| 2101…2451 · 35°S | 5,476 | -0.10 | 0.81 | -1.284 | 2300-12-22 03:24:48 | 98.67% | 98.48% |
| 2500…2999 · pooled | 24,093 | -0.09 | 0.83 | -1.611 | 2651-12-02 10:55:57 45°N | 98.90% | 98.82% |
| 2500…2999 · 0° | 8,031 | -0.09 | 0.79 | -1.457 | 2950-11-02 18:54:36 | 98.97% | 98.80% |
| 2500…2999 · 45°N | 8,031 | -0.09 | 0.86 | -1.611 | 2651-12-02 10:55:57 | 98.89% | 98.68% |
| 2500…2999 · 35°S | 8,031 | -0.09 | 0.83 | -1.528 | 2950-06-03 02:05:44 | 98.84% | 98.98% |

</details>

<details>
<summary>Moonrise by era and site</summary>

| Group | N | Mean s | RMS s | Worst s | Reference TT at worst | Same UT min | Same TT min |
|---|---:|---:|---:|---:|---|---:|---:|
| -2000…2999 · pooled | 620,249 | +0.10 | 0.97 | +5.908 | -1950-07-07 01:14:28 45°N | 98.67% | 98.67% |
| -2000…2999 · 0° | 206,749 | +0.10 | 0.93 | +5.047 | -1899-02-14 03:35:56 | 98.73% | 98.74% |
| -2000…2999 · 45°N | 206,750 | +0.10 | 1.01 | +5.908 | -1950-07-07 01:14:28 | 98.61% | 98.61% |
| -2000…2999 · 35°S | 206,750 | +0.10 | 0.97 | +5.510 | -1950-01-11 15:23:56 | 98.67% | 98.67% |
| 1700…2100 · pooled | 424,506 | +0.01 | 0.81 | -2.006 | 2005-01-12 03:21:56 45°N | 98.80% | 98.79% |
| 1700…2100 · 0° | 141,502 | +0.00 | 0.76 | +1.381 | 1974-07-19 05:49:57 | 98.88% | 98.84% |
| 1700…2100 · 45°N | 141,502 | +0.01 | 0.86 | -2.006 | 2005-01-12 03:21:56 | 98.70% | 98.74% |
| 1700…2100 · 35°S | 141,502 | +0.01 | 0.81 | +1.489 | 1804-08-14 19:26:49 | 98.81% | 98.78% |
| 1900…2100 · pooled | 212,784 | -0.02 | 0.81 | -2.006 | 2005-01-12 03:21:56 45°N | 98.76% | 98.81% |
| 1900…2100 · 0° | 70,928 | -0.02 | 0.76 | +1.381 | 1974-07-19 05:49:57 | 98.81% | 98.88% |
| 1900…2100 · 45°N | 70,928 | -0.02 | 0.86 | -2.006 | 2005-01-12 03:21:56 | 98.69% | 98.76% |
| 1900…2100 · 35°S | 70,928 | -0.02 | 0.81 | +1.484 | 1972-02-11 09:48:13 | 98.79% | 98.79% |
| -2000…-1049 · pooled | 42,324 | +1.46 | 2.20 | +5.908 | -1950-07-07 01:14:28 45°N | 97.07% | 97.13% |
| -2000…-1049 · 0° | 14,108 | +1.46 | 2.17 | +5.047 | -1899-02-14 03:35:56 | 97.11% | 97.32% |
| -2000…-1049 · 45°N | 14,108 | +1.46 | 2.22 | +5.908 | -1950-07-07 01:14:28 | 97.07% | 97.02% |
| -2000…-1049 · 35°S | 14,108 | +1.46 | 2.20 | +5.510 | -1950-01-11 15:23:56 | 97.05% | 97.05% |
| -1000…-49 · pooled | 42,324 | -0.15 | 0.79 | -1.930 | -0700-06-13 04:48:17 45°N | 98.86% | 98.88% |
| -1000…-49 · 0° | 14,108 | -0.15 | 0.74 | -1.572 | -0400-10-09 23:02:10 | 98.84% | 98.94% |
| -1000…-49 · 45°N | 14,108 | -0.15 | 0.83 | -1.930 | -0700-06-13 04:48:17 | 98.96% | 98.74% |
| -1000…-49 · 35°S | 14,108 | -0.15 | 0.79 | -1.718 | -0699-05-20 08:03:07 | 98.78% | 98.95% |
| 0…951 · pooled | 42,319 | +0.18 | 0.83 | +1.790 | 0650-02-19 06:27:06 45°N | 98.65% | 98.83% |
| 0…951 · 0° | 14,106 | +0.18 | 0.78 | +1.427 | 0001-01-25 20:53:40 | 98.67% | 98.97% |
| 0…951 · 45°N | 14,107 | +0.19 | 0.88 | +1.790 | 0650-02-19 06:27:06 | 98.62% | 98.77% |
| 0…951 · 35°S | 14,106 | +0.18 | 0.82 | +1.519 | 0650-08-14 20:41:40 | 98.65% | 98.75% |
| 1000…1651 · pooled | 29,628 | +0.05 | 0.80 | +1.784 | 1301-02-26 05:12:02 45°N | 98.83% | 98.76% |
| 1000…1651 · 0° | 9,876 | +0.05 | 0.75 | +1.324 | 1601-02-11 13:11:35 | 98.82% | 98.85% |
| 1000…1651 · 45°N | 9,876 | +0.04 | 0.84 | +1.784 | 1301-02-26 05:12:02 | 98.83% | 98.73% |
| 1000…1651 · 35°S | 9,876 | +0.06 | 0.80 | +1.549 | 1450-08-25 19:19:52 | 98.86% | 98.71% |
| 1700…1899 · pooled | 211,722 | +0.03 | 0.81 | +1.756 | 1729-03-08 04:02:21 45°N | 98.83% | 98.76% |
| 1700…1899 · 0° | 70,574 | +0.03 | 0.77 | +1.380 | 1770-01-11 18:09:27 | 98.95% | 98.80% |
| 1700…1899 · 45°N | 70,574 | +0.03 | 0.86 | +1.756 | 1729-03-08 04:02:21 | 98.70% | 98.72% |
| 1700…1899 · 35°S | 70,574 | +0.03 | 0.81 | +1.489 | 1804-08-14 19:26:49 | 98.83% | 98.77% |
| 1900…1999 · pooled | 105,861 | +0.02 | 0.81 | +1.657 | 1991-02-23 05:11:53 45°N | 98.78% | 98.76% |
| 1900…1999 · 0° | 35,287 | +0.02 | 0.76 | +1.381 | 1974-07-19 05:49:57 | 98.84% | 98.86% |
| 1900…1999 · 45°N | 35,287 | +0.02 | 0.86 | +1.657 | 1991-02-23 05:11:53 | 98.72% | 98.63% |
| 1900…1999 · 35°S | 35,287 | +0.02 | 0.80 | +1.484 | 1972-02-11 09:48:13 | 98.79% | 98.79% |
| 2000…2100 · pooled | 106,923 | -0.06 | 0.81 | -2.006 | 2005-01-12 03:21:56 45°N | 98.75% | 98.86% |
| 2000…2100 · 0° | 35,641 | -0.06 | 0.77 | +1.342 | 2067-02-13 05:34:39 | 98.78% | 98.91% |
| 2000…2100 · 45°N | 35,641 | -0.06 | 0.86 | -2.006 | 2005-01-12 03:21:56 | 98.66% | 98.88% |
| 2000…2100 · 35°S | 35,641 | -0.06 | 0.81 | -1.468 | 2055-11-20 14:31:49 | 98.80% | 98.80% |
| 2101…2451 · pooled | 15,870 | -0.11 | 0.85 | -1.660 | 2450-05-02 18:34:36 45°N | 98.86% | 98.65% |
| 2101…2451 · 0° | 5,290 | -0.11 | 0.81 | -1.382 | 2300-05-21 07:34:45 | 98.85% | 98.66% |
| 2101…2451 · 45°N | 5,290 | -0.12 | 0.90 | -1.660 | 2450-05-02 18:34:36 | 98.90% | 98.54% |
| 2101…2451 · 35°S | 5,290 | -0.11 | 0.84 | -1.531 | 2300-10-05 08:12:50 | 98.83% | 98.75% |
| 2500…2999 · pooled | 23,278 | -0.08 | 0.85 | -1.639 | 2600-04-25 18:34:46 45°N | 98.69% | 98.61% |
| 2500…2999 · 0° | 7,759 | -0.08 | 0.81 | -1.450 | 2950-04-24 20:18:52 | 98.78% | 98.56% |
| 2500…2999 · 45°N | 7,759 | -0.09 | 0.90 | -1.639 | 2600-04-25 18:34:46 | 98.72% | 98.60% |
| 2500…2999 · 35°S | 7,760 | -0.08 | 0.84 | -1.542 | 2950-05-24 03:15:04 | 98.58% | 98.69% |

</details>

<details>
<summary>Moonset by era and site</summary>

| Group | N | Mean s | RMS s | Worst s | Reference TT at worst | Same UT min | Same TT min |
|---|---:|---:|---:|---:|---|---:|---:|
| -2000…2999 · pooled | 620,256 | +0.09 | 0.97 | +5.885 | -1950-01-10 13:01:39 45°N | 98.68% | 98.68% |
| -2000…2999 · 0° | 206,752 | +0.09 | 0.93 | +5.014 | -1899-03-25 00:01:08 | 98.74% | 98.77% |
| -2000…2999 · 45°N | 206,752 | +0.09 | 1.01 | +5.885 | -1950-01-10 13:01:39 | 98.64% | 98.60% |
| -2000…2999 · 35°S | 206,752 | +0.09 | 0.97 | +5.525 | -1950-02-20 11:48:28 | 98.67% | 98.68% |
| 1700…2100 · pooled | 424,509 | -0.01 | 0.81 | +1.834 | 1785-03-05 04:46:27 45°N | 98.81% | 98.79% |
| 1700…2100 · 0° | 141,503 | -0.00 | 0.76 | +1.376 | 1974-08-16 16:58:22 | 98.88% | 98.86% |
| 1700…2100 · 45°N | 141,503 | -0.01 | 0.86 | +1.834 | 1785-03-05 04:46:27 | 98.78% | 98.71% |
| 1700…2100 · 35°S | 141,503 | -0.01 | 0.81 | +1.516 | 1711-09-05 18:51:07 | 98.78% | 98.79% |
| 1900…2100 · pooled | 212,784 | -0.03 | 0.81 | +1.732 | 1971-02-20 05:15:17 45°N | 98.82% | 98.80% |
| 1900…2100 · 0° | 70,928 | -0.03 | 0.76 | +1.376 | 1974-08-16 16:58:22 | 98.90% | 98.90% |
| 1900…2100 · 45°N | 70,928 | -0.03 | 0.86 | +1.732 | 1971-02-20 05:15:17 | 98.79% | 98.73% |
| 1900…2100 · 35°S | 70,928 | -0.03 | 0.81 | -1.509 | 2021-10-12 08:36:43 | 98.76% | 98.78% |
| -2000…-1049 · pooled | 42,323 | +1.45 | 2.19 | +5.885 | -1950-01-10 13:01:39 45°N | 97.08% | 97.22% |
| -2000…-1049 · 0° | 14,108 | +1.45 | 2.16 | +5.014 | -1899-03-25 00:01:08 | 97.04% | 97.46% |
| -2000…-1049 · 45°N | 14,108 | +1.45 | 2.22 | +5.885 | -1950-01-10 13:01:39 | 96.97% | 96.97% |
| -2000…-1049 · 35°S | 14,107 | +1.45 | 2.18 | +5.525 | -1950-02-20 11:48:28 | 97.24% | 97.22% |
| -1000…-49 · pooled | 42,322 | -0.16 | 0.79 | -1.953 | -0700-11-10 18:33:11 45°N | 98.77% | 98.79% |
| -1000…-49 · 0° | 14,107 | -0.16 | 0.74 | -1.583 | -0400-10-09 10:33:31 | 98.79% | 98.89% |
| -1000…-49 · 45°N | 14,107 | -0.16 | 0.85 | -1.953 | -0700-11-10 18:33:11 | 98.69% | 98.67% |
| -1000…-49 · 35°S | 14,108 | -0.16 | 0.78 | -1.743 | -0700-05-15 07:46:18 | 98.82% | 98.80% |
| 0…951 · pooled | 42,324 | +0.17 | 0.83 | +1.744 | 0501-03-01 05:53:15 45°N | 98.75% | 98.78% |
| 0…951 · 0° | 14,108 | +0.17 | 0.78 | +1.427 | 0001-01-26 09:21:16 | 98.87% | 98.89% |
| 0…951 · 45°N | 14,108 | +0.16 | 0.86 | +1.744 | 0501-03-01 05:53:15 | 98.72% | 98.73% |
| 0…951 · 35°S | 14,108 | +0.18 | 0.83 | +1.520 | 0650-02-18 08:23:21 | 98.68% | 98.73% |
| 1000…1651 · pooled | 29,628 | +0.04 | 0.80 | +1.779 | 1301-02-12 05:58:45 45°N | 98.76% | 98.87% |
| 1000…1651 · 0° | 9,876 | +0.04 | 0.75 | +1.318 | 1100-01-07 08:10:59 | 98.88% | 98.98% |
| 1000…1651 · 45°N | 9,876 | +0.05 | 0.86 | +1.779 | 1301-02-12 05:58:45 | 98.69% | 98.77% |
| 1000…1651 · 35°S | 9,876 | +0.03 | 0.79 | +1.485 | 1600-08-31 19:04:16 | 98.72% | 98.87% |
| 1700…1899 · pooled | 211,725 | +0.02 | 0.81 | +1.834 | 1785-03-05 04:46:27 45°N | 98.80% | 98.77% |
| 1700…1899 · 0° | 70,575 | +0.02 | 0.77 | +1.373 | 1770-01-12 06:37:48 | 98.85% | 98.82% |
| 1700…1899 · 45°N | 70,575 | +0.02 | 0.86 | +1.834 | 1785-03-05 04:46:27 | 98.76% | 98.69% |
| 1700…1899 · 35°S | 70,575 | +0.02 | 0.81 | +1.516 | 1711-09-05 18:51:07 | 98.80% | 98.81% |
| 1900…1999 · pooled | 105,861 | +0.01 | 0.81 | +1.732 | 1971-02-20 05:15:17 45°N | 98.88% | 98.84% |
| 1900…1999 · 0° | 35,287 | +0.01 | 0.76 | +1.376 | 1974-08-16 16:58:22 | 98.97% | 98.95% |
| 1900…1999 · 45°N | 35,287 | +0.01 | 0.85 | +1.732 | 1971-02-20 05:15:17 | 98.80% | 98.81% |
| 1900…1999 · 35°S | 35,287 | +0.01 | 0.81 | -1.476 | 1981-06-03 01:36:35 | 98.86% | 98.76% |
| 2000…2100 · pooled | 106,923 | -0.07 | 0.82 | -1.684 | 2097-05-14 17:00:31 45°N | 98.76% | 98.76% |
| 2000…2100 · 0° | 35,641 | -0.07 | 0.77 | -1.346 | 2056-11-07 18:02:58 | 98.84% | 98.84% |
| 2000…2100 · 45°N | 35,641 | -0.07 | 0.87 | -1.684 | 2097-05-14 17:00:31 | 98.78% | 98.66% |
| 2000…2100 · 35°S | 35,641 | -0.07 | 0.81 | -1.509 | 2021-10-12 08:36:43 | 98.67% | 98.79% |
| 2101…2451 · pooled | 15,870 | -0.12 | 0.85 | -1.761 | 2450-04-17 19:10:02 45°N | 98.83% | 98.78% |
| 2101…2451 · 0° | 5,290 | -0.12 | 0.81 | -1.411 | 2300-05-21 20:05:17 | 98.71% | 98.77% |
| 2101…2451 · 45°N | 5,290 | -0.12 | 0.88 | -1.761 | 2450-04-17 19:10:02 | 98.90% | 98.85% |
| 2101…2451 · 35°S | 5,290 | -0.13 | 0.85 | -1.486 | 2450-10-13 09:00:24 | 98.87% | 98.73% |
| 2500…2999 · pooled | 23,280 | -0.09 | 0.85 | -1.716 | 2600-04-11 20:12:33 45°N | 98.74% | 98.66% |
| 2500…2999 · 0° | 7,760 | -0.09 | 0.81 | -1.459 | 2950-05-23 07:26:41 | 98.78% | 98.71% |
| 2500…2999 · 45°N | 7,760 | -0.09 | 0.89 | -1.716 | 2600-04-11 20:12:33 | 98.69% | 98.70% |
| 2500…2999 · 35°S | 7,760 | -0.10 | 0.85 | -1.570 | 2801-04-10 06:21:54 | 98.75% | 98.57% |

</details>

## Inputs and reproduction

No new downloads. The shared input manifests and exact cached files are as follows.

- [JPL DE441](https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/linux_m13000p17000.441), [download record](../16-probes/DOWNLOADS.sha256) dated 2026-10-20, local slice created 2026-12-16. Records 125225–182977, 470,340,432 bytes, SHA-256 `e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b`. The full file spans JD TDB −3100015.5 to 8000016.5. The local interval 979984.5 to 2828080.5 covers the API with light-time margins. The library domain limits the continuous comparison.
- [IAU SOFA ANSI C, 2023-10-11](https://www.iausofa.org/2023-10-11c), ZIP fetched 2026-12-17, 3,686,708 bytes, SHA-256 `375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538`. [R’s validated build and inputs](R-chain.md#inputs-and-reproduction), `libsofa_c.a`, 549,520 bytes, SHA-256 `26911b3abdd12ad16045cef0d9af4a8b726980cda53bdbd359676536146d50c2`. SOFA validation and R’s standalone test passed before use. Software Routines from the IAU SOFA Collection were used. Copyright © International Astronomical Union Standards of Fundamental Astronomy.
- Local [refchain.h](../23-probes/R/refchain.h) (1,764 bytes, SHA-256 `70e378c56b1b1fdbfa2ec57aad0d4a6552cca58483ba73d818791fff3bb32908`) and [refchain.cpp](../23-probes/R/refchain.cpp) (6,018 bytes, SHA-256 `336d2c12ca26a3ba287a2d8f2d31068a98f2ef30079c32e138fa8e816055159f`) from R, 2026-12-17. [CDS VI/42 and VI/49 provenance](../../tools/constellations/README.md) for study 22’s lines. This probe takes only those published coordinates and initial guesses from the study.
- [NAOJ long-term form](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_fy_en.cgi?year=2026) and [standard edition](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_f_en.cgi?year=2026), fetched by D on 2026-12-17. [D’s response URLs, sizes and hashes](D-naoj.md#reproduction-and-provenance) include the 296 TT responses (7,163,917 bytes concatenated, SHA-256 `3ab3e3c305bea9d494dbf2dfa5d6260ff171ff92387ef5521fc9189dd4d64b07`) and all 19 Pluto responses. Parsed `D/TT.tsv` (2,235,835 bytes, SHA-256 `86fb3d0c6d6435efcb1d5ac89a59e2b2c711ca6f59761ea22366f8aeea3bce90`) and `D/pluto.tsv` (3,530 bytes, SHA-256 `13f74bf1e9e9a45abd058c537dd58aee045a5b50deb0f2217f1e05552e06e731`) were read without modification.

From the main checkout with the provided layout, clang++ C++17 and Python 3 (tested with 3.14.6, standard library only), run

```bash
p="$TMPDIR/p23"  # any scratch directory holding the inputs listed above
bash _analysis/23-probes/A/run.sh "$p"
```

[run.sh](../23-probes/A/run.sh) uses the source list in `tests/sources.sh`. All binaries, raw records and generated tables stay in `$p/A`. The ten `walk*.txt` files retain the API seconds, full reference JD TT and signed residuals. The four `local*.txt` files retain UT and TT seconds. `decisions.tsv` holds the entire D comparison with flags for the random sample and hidden rays. [tables.py](../23-probes/A/tables.py) and [planets.py](../23-probes/A/planets.py) produce `events.md`, `local.md` and `planets.md`.

A second run through the complete script reproduced all three Markdown tables and `decisions.tsv` byte for byte. The report was checked against every generated table row. The 541 outliers and 300 distinct random controls are disjoint.
