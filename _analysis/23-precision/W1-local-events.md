# W1 · Local event completeness and lunar days

2026-12-17 · Library 3.3.0 at `21337aac4d523573d39427ce4d64e463f5de81be` · [Probes](../23-probes/W1/) · [Inventory gap 1](T0-inventory.md#gaps-no-task-covers-in-reader-priority-order)

## What this means

**A calendar built from one rise/set call per body per day will be incomplete.** On 844,186 sampled site-days, the two calls missed 4,085 of 2,802,660 independent crossings, added 34 and put 38 on the adjoining date. Most omissions were second events that the first-only interface (`21337aa:docs/rise-set.md`, §3, lines 77–97) cannot show. But sometimes the first event disappears too. A short polar night can fit between two samples.

**The lunar-day count can stay low until the next new moon.** At 68° N, 0° on 2000-10-20, both continuous altitude calculations gave day 22 at noon. `mdcLunarDayNumber` gave 19. The one-hour walk had missed three rises. And callers waiting for `mdcNextLunarDayStart` can miss a new moon altogether when there is no moonrise in range.

A useful first change would be to share a crossing iterator that checks extrema and samples the actual end of the search. Keep the existing first-event calls for compatibility. A list or continuation API could expose the second events. Returning an available new moon during a polar gap would change [documented behavior](../../docs/moon-days-and-zodiac.md), so it needs an explicit contract decision. No library changes were made.

## What was compared

- **Primary direct check.** JPL Horizons observer lists, then all of B's cached USNO one-day files. The [Horizons section](#horizons) separates published markers from matched-clock results. [IMCCE OPALE RTS](https://opale.imcce.fr/api/v1/phenomena/rts/capability) covers −4700…2100 but uses the refracted disk center. Its published interface offers no matching upper-limb criterion. A time correction cannot recover a grazing pair which never crossed the center threshold. I excluded it.
- **Extension.** Independent crossings and new moons from JPL DE441 and IAU SOFA across the library range. This allows complete years, unrounded midnight comparisons and identical TT and UT1 at each evaluation. The extension and publisher samples overlap and are **never added together**.
- **Calendar.** Astronomical years including 0, proleptic Gregorian labels, sea level. The caller supplies local midnight. I used fixed offsets, with no DST or historical zone reconstruction. Each day is half-open and exactly 86,400 s. At longitude 0° the local day is UT1. In B's data I retained the requested zero offset at every longitude.
- **Matching.** Match like events across day boundaries within six hours, one to one, with padding. Successive events of one kind in each annual root list were more than 12 h apart. A matched crossing that moved through midnight counts once as a date error. An unmatched crossing counts once as missed or extra. Count false absence and false presence separately by day and kind. These overlap event errors. Sort matched events by instant, irrespective of argument order. NaN with success denotes absence.
- **Statistics.** Daily residual = API multiplicity minus reference multiplicity for one site, date, body and direction. An error of −1 includes returning one of two. Day-number residual = returned minus independently counted number. Selection and order failures use 0 for correct and 1 for wrong, so their mean is the failure fraction and RMS its square root. Worst dates show one tied example. These are counts, not time residuals. [B](B-usno.md) measures the printed times.

## Horizons

The [manual, RETS-only mode](https://ssd.jpl.nasa.gov/horizons/manual.html#rets-only-print-mode) and [API](https://ssd-api.jpl.nasa.gov/doc/horizons.html) distinguish geometric, visual and radar horizons. I requested `R_T_S_ONLY=YES`, `STEP_SIZE='1 m GEO'`, TT, geodetic `coord@399`, 0 km and a 0° cutoff. GEO includes refraction, measures from the local horizontal and omits dip. Both disks use the upper limb. `APPARENT=AIRLESS` applies to the reported center elevation. The response separately confirms refracted geometric RTS. I kept only r and s, including repetitions, and checked the four empty solar tables against independent roots.

Every one of 13,670 r/s rows including padding had reported airless elevation + half diameter + 34′ on the expected side of zero. The [library convention](../../docs/conventions.md) fixes the solar radius at 16′ and uses geocentric solar altitude. Horizons has varying disk sizes and observer parallax. I solved first with topocentric ranges and radii on the Horizons clock, then with the library thresholds, then with the shared library clock. The first two lists matched the scored marker dates and multiplicities throughout. The geometric reconstruction is approximate. It omits polar motion, diurnal aberration and the observatory's differential light time.

The marker reports a crossing during the preceding step. The returned legend allows two steps. Eight markers were within 120 s after midnight. I checked the day with the independent roots instead of blindly rounding the marker. In the scored windows every matched reconstructed topocentric crossing was within 120 s of its marker.

I converted TT tags to UT1 with quantity 30 minus 49 where available, using TDB ≈ TT to within about 2 ms. Before 1962 quantity 30 already refers to UT1. For the diagnostic roots I interpolated these offsets. [JPL's time model](https://ssd.jpl.nasa.gov/horizons/manual.html#statement-of-ephemeris-limitations) freezes its last Earth-orientation predictions in the future. The library extrapolates ΔT. At the six starts below, library minus JPL was approximately +578, +251, +103, −86, +5 and +4,365 s. These differences move the Moon relative to the rotating Earth. They are not event-time errors of those sizes.

**Direct comparison.** 17 sites at 0° longitude × both bodies × six 40-day TT requests per site/body. I retained the inner 38 full UT1 days of each, N = 2,584 daily residuals per row. Horizons publishes these bodies over 9999 BC…AD 9999. The engine is bounded near −2000…3000. I used short separated windows for the minute-step service and extended the coverage locally below.

| First to last scored date | Moon / Sun events | Double / empty | Miss / extra / date | False absent / present | Mean / RMS | Worst and date |
|---|---:|---:|---:|---:|---:|---|
| −2000-02-04…03-12 | 1,032 / 1,235 | 0 / 317 | 0 / 0 / 2 | 2 / 2 | 0 / .039344 | −1 Mar 5 |
| −1000-03-02…04-08 | 1,157 / 1,292 | 0 / 135 | 0 / 0 / 0 | 0 / 0 | 0 / 0 | 0 throughout |
| 0001-09-02…10-09 | 1,085 / 1,292 | 0 / 207 | 0 / 0 / 0 | 0 / 0 | 0 / 0 | 0 throughout |
| 1000-12-02…1001-01-08 | 896 / 818 | 14 / 884 | 16 / 0 / 0 | 2 / 0 | −.006192 / .078689 | −1 Jan 4, 1001 |
| 2024-12-31…2025-02-06 | 952 / 1,024 | 7 / 615 | 7 / 0 / 0 | 0 / 0 | −.002709 / .052048 | −1 Jan 15, 2025 |
| 2999-11-02…12-09 | 1,153 / 1,046 | 4 / 389 | 6 / 2 / 1 | 3 / 3 | −.001548 / .062209 | −1 Nov 27 |
| **N = 15,504** | **6,275 / 6,707** | **25 / 2,547** | **29 / 2 / 3** | **7 / 5** | **−.001741 / .048852** | **±1** |

All 25 second events were omitted. The remaining two search misses were sunrise and sunset at 68° N on 1001-01-04, both inside one 15-minute bin. No matched same-body inversions. Changing only ΔT accounts for **all remaining differences**. At 64° S and 70° S moonrise moved from March 5 and 6 respectively to the next date in −2000. At 64° N it moved from November 21 to 22 in 2999. The 2999 clock substitution also removed a short Moon visibility interval at 70° N on November 29 and introduced a short below-horizon interval at 78° S on November 7. On the common clock the lists differ by **27 omissions only**.

### Noon replay of the published Moon lists

For 37 noons per site with at least 30 h of coverage, I merged the actual rise markers with DE441 new moons on JPL's clock. I counted days only after an in-window new moon. The two searches each have N = 629 per row. Their errors score the first applicable boundary within 30 h, including a new moon alone. Nonzero worst search errors are 1.

| Window starting year | Next rise errors, mean / RMS | Next start errors, mean / RMS | Example dates in that order | Day N, errors, mean / RMS, worst |
|---|---|---|---|---|
| −2000 | 2, .00318 / .05639 | 7, .01113 / .10549 | Mar 5 / Feb 7 | 544, 0, 0 / 0, 0 |
| −1000 | 0, 0 / 0 | 0, 0 / 0 | — | 629, 0, 0 / 0, 0 |
| 0001 | 0, 0 / 0 | 1, .00159 / .03987 | — / Oct 3 | 595, 0, 0 / 0, 0 |
| 1000 | 0, 0 / 0 | 30, .04769 / .21839 | — / Dec 4 | 578, 0, 0 / 0, 0 |
| 2024 | 0, 0 / 0 | 7, .01113 / .10549 | — / Jan 28, 2025 | 629, 0, 0 / 0, 0 |
| 2999 | 11, .01749 / .13224 | 15, .02385 / .15443 | Nov 21 / Nov 28 | 170, 33, +.01765 / .44059, +1 Nov 29 |

Of 13 rise discrepancies, three are the date changes above. In 2999 two reflect the gained/lost pairs and seven reflect rises moving across noon on December 6–7. The last, November 12 at 78° N, is ambiguous at marker resolution. The marker is 50.6 s after noon and the reconstructed crossing 0.27 s before it. The next-start results also include 45 no-rise new moons suppressed by the documented rule and two order changes on November 28 at 64° S and 66° S. The latter are clock effects. The new moon moved before the rises. The 33 count differences all resolve with the common clock. There were 18 positive differences at those two sites, ten negative ones from the missing 70° N rise and five negative ones from crossings moving through noon. Two more noon shifts canceled a positive difference.

## USNO from B only

I read and hash-checked 569 [one-day responses](https://aa.usno.navy.mil/data/api) from B, including its two adjacent-day checks. They cover 83 dates across the published 1700–2100 range at Greenwich, Minsk, Sydney, Quito, Tromsø, 60° N and 65° N, all at offset zero. I made no USNO requests. Most dates are isolated, unsuitable for continuous lunation counts.

| Years | N | Events / empty | Mean / RMS | Worst and date |
|---|---:|---:|---:|---|
| 1700–1799 | 560 | 522 / 38 | 0 / 0 | 0 throughout |
| 1800–1899 | 568 | 531 / 37 | 0 / .083918 | +1 on 1848-04-26 |
| 1900–1999 | 560 | 529 / 33 | −.003571 / .059761 | −1 on 1900-05-13 |
| 2000–2100 | 588 | 543 / 45 | 0 / 0 | 0 throughout |

- **Two omitted events, no extras, no same-body reversals.** Tromsø on 1900-05-13 has sunrises at 00:06 and 23:57 and moonsets at 00:05 and 23:44. The midnight calls return the first of each. A window starting at noon recovers both second events.
- **Two apparent date changes**, producing two false absences and two false presences. In Minsk, moonrise 5.59 s before midnight on 1848-04-26 and moonset 3.03 s before midnight on 1871-08-27 round to USNO's 00:00 on the following days. The unrounded USNO dates are unresolved. With ±12 h windows, deduplication and assignment by printed minute, all 2,125 occurrences reconcile. These extra calls are a diagnostic.

## Full-year extension at common TT and UT1

I used every date in **122 selected years** at longitude 0°. The sample includes every 50th year from −2000 through 2950, plus −1999, 1, every year 2010–2028 and 2999. I repeated −1999, −1000, 1, 1000, 1900, 2025 and 2999 at 77° E with +05:30 and 60° W with −03:30. Every block includes 0°, ±35°, ±55°, ±60°, ±64°, ±66°, ±68°, ±70° and ±78°. The high latitudes are deliberately overrepresented. The offset runs contributed 623 misses, zero extras and nine date errors.

**Independent list.** Convert local midnight to UT1 and engine seconds by adding 64 s to elapsed seconds since J2000 noon. Use the same [ΔT function](../../src/math/deltat.cpp) for TT at a given UT1 on both sides. This isolates position and search effects from clock choice. [R's reader](../23-probes/R/refchain.cpp) evaluates DE441 at TDB from TT, iterates light time and returns apparent true-of-date directions with SOFA. Rotate with `iauGst06a`. Apply these criteria.

- Sun center at −50′ geocentric, matching the fixed solar convention.
- Moon center at −34′ minus asin(1737.4 km / geocentric range), after subtracting the observer's WGS84 position (`iauGd2gc`) and projecting onto the geodetic zenith.
- New moons are increasing zero crossings of the sine of the apparent longitude difference. One plus the number of rises in (most recent new moon, query] is the independent lunar day. No published lunar-day numbering is assumed.

[events.cpp](../23-probes/W1/events.cpp) interpolates slow direction components and distances at eight 3-hour nodes after removing the daily spin. For each two-hour grid it also refines near-horizon extrema between like signs and brackets both sides of any excursion. It pads both ends by 34 days. Repeating **all** blocks with 90-minute nodes and one-hour scans preserved counts and dates for 9,777,306 roots including diagnostic variants. Largest root change was 0.00633 s or less, 35° N moonset 1600-01-15. This checks numerical stability only. Finite sampling cannot exclude an arbitrarily short grazing event.

### Daily answers

One call to each of `mdcMoonRiseSet` and `mdcSunRiseSet` per local midnight. Each row has 844,186 trials. Empty and double refer to the independent list.

| Kind | Reference | Returned | Empty | Double | Miss | Extra | Date | False absent | False present |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Moonrise | 683,842 | 682,067 | 162,052 | 1,708 | 1,786 | 11 | 17 | 91 | 24 |
| Moonset | 683,820 | 682,052 | 162,071 | 1,705 | 1,779 | 11 | 12 | 86 | 23 |
| Sunrise | 717,500 | 717,290 | 126,745 | 59 | 216 | 6 | 4 | 161 | 10 |
| Sunset | 717,498 | 717,200 | 126,860 | 172 | 304 | 6 | 5 | 135 | 9 |
| **Total** | **2,802,660** | **2,798,609** | **577,728** | **3,644** | **4,085** | **34** | **38** | **473** | **66** |

| Absolute latitude | Site-days | Doubles | Miss / extra / date | False absent / present |
|---|---:|---:|---:|---:|
| 0° | 49,658 | 0 | 0 / 0 / 1 | 1 / 1 |
| 35° | 99,316 | 0 | 0 / 0 / 1 | 1 / 1 |
| 55° | 99,316 | 0 | 0 / 0 / 0 | 0 / 0 |
| 60° | 99,316 | 4 | 4 / 0 / 4 | 4 / 4 |
| 64° | 99,316 | 238 | 266 / 2 / 6 | 33 / 7 |
| 66° | 99,316 | 454 | 654 / 10 / 7 | 207 / 17 |
| 68° | 99,316 | 630 | 737 / 8 / 10 | 114 / 15 |
| 70° | 99,316 | 840 | 907 / 6 / 6 | 71 / 10 |
| 78° | 99,316 | 1,478 | 1,517 / 8 / 3 | 42 / 11 |

| Era | N daily residuals | Reference | Miss / extra / date | False absent / present | Mean / RMS | Worst and date |
|---|---:|---:|---:|---:|---:|---|
| −2000…−1001 | 571,064 | 468,487 | 747 / 0 / 5 | 75 / 5 | −.001308 / .036409 | −1 on −2000-06-30 |
| −1000…−1 | 546,176 | 454,855 | 621 / 6 / 6 | 61 / 12 | −.001126 / .034205 | −1 on −1000-01-16 |
| 0…999 | 571,064 | 474,249 | 656 / 8 / 5 | 63 / 11 | −.001135 / .034253 | −1 on 0000-06-10 |
| 1000…1699 | 397,256 | 326,599 | 522 / 2 / 8 | 56 / 8 | −.001309 / .036732 | −1 on 1000-06-08 |
| 1700…2100 | 794,648 | 661,125 | 964 / 12 / 11 | 122 / 21 | −.001198 / .035368 | −1 on 1700-01-15 |
| 2101…2999 | 496,536 | 417,345 | 575 / 6 / 3 | 96 / 9 | −.001146 / .034383 | −1 on 2150-07-12 |
| All | 3,376,744 | 2,802,660 | 4,085 / 34 / 38 | 473 / 66 | −.001200 / .035196 | ±1 |

### Accounting for the differences

I solved the continuous library limb functions independently of the scans (`21337aa:src/core.cpp`, line 356). To isolate causes I also substituted the library's spherical parallax into the reference, then its mean obliquity and mean sidereal rotation, then the remaining position model. Attributions follow this order. A grazing pair can appear in one step and disappear in another.

1. **3,575 omissions** existed in both continuous lists and were recovered by an extra call starting at noon. The original scan stops once it has one rise and one set. This is the documented output limit.
2. **410 more omissions** existed in both continuous lists but shared a grid cell with the opposite crossing. A noon restart cannot help because the probe intervals divide 12 h. At 66° N, 0° on 2000-06-30 the independent Sun set at 00:00:16 and rose at 00:07:08. The hourly grid saw daylight at both ends and reported only the late sunset. Across the library's own roots the scan omitted 4,039 events, 3,575 recoverable and 464 inside a step. Of the latter, 54 had no corresponding independent crossing. Counting by output capacity first would assign 28 of these 464 to the second slot as well.
3. **100 missing and 34 extra crossings** were already different before scanning. Spherical lunar parallax accounts for 46 misses and 18 extras, the rotation change for 54 and 16. These are near-tangent pair changes. No extra event was invented by the search.
4. **38 date shifts** persisted with the continuous functions. Fourteen were isolated to lunar parallax, 22 to rotation, one to the remaining position model and one changed sides at all three steps. For example, at 78° N, 0° on 2011-03-20 the independent rise was 19.14 s before midnight. The spherical approximation placed it 0.57 s after midnight and the public call 2.72 s after. Changes in multiplicity can mask a date shift in the daily counts.

### Ordering and continuation

No matched same-body rise/set pair reversed. In a merged Sun and Moon calendar, **119 of 2,462,711 matched cross-body pairs** separated by less than 12 h reversed. The first reversal occurred at the parallax step in 79 cases (three flipped back and again), at rotation in 39 and at position in one. The widest reversed gap was 46.26 s on 2999-11-16 at 70° S, 77° E. The Moon rose first on the reference clock and the Sun first in the library, with common ΔT.

**Walking the 1,708 double moonrises.** The daily call found the first in every case. Passing that returned time unchanged to `mdcMoonNextRise` found the second in 938. It repeated the first in 770, including 401 bit-identical times. The maximum advance on a repeat was 31 μs or less. A refined estimate still on the negative side of zero can immediately re-bracket the same crossing. Starting two seconds later found **all 1,708** second rises. This workaround only addresses continuation from a known crossing.

| Era | Reversed / N | Mean / RMS | Example | Repeated / N | Mean / RMS | Example |
|---|---:|---:|---|---:|---:|---|
| −2000…−1001 | 15 / 408,205 | .000037 / .006062 | −1950-07-11 | 156 / 313 | .49840 / .70598 | −2000-07-21 |
| −1000…−1 | 28 / 400,397 | .000070 / .008362 | −1000-06-11 | 126 / 269 | .46840 / .68440 | −1000-06-20 |
| 0…999 | 25 / 417,370 | .000060 / .007739 | 0100-08-21 | 122 / 285 | .42807 / .65427 | 0000-06-10 |
| 1000…1699 | 16 / 284,616 | .000056 / .007498 | 1000-05-06 | 99 / 220 | .45000 / .67082 | 1000-06-08 |
| 1700…2100 | 17 / 581,748 | .000029 / .005406 | 1750-11-05 | 157 / 400 | .39250 / .62650 | 1700-06-12 |
| 2101…2999 | 18 / 370,375 | .000049 / .006971 | 2150-04-06 | 110 / 221 | .49774 / .70551 | 2150-12-17 |

Both indicators have worst value 1 in every era.

## Next rise and lunar days

[replay.py](../23-probes/W1/replay.py) queries every noon, then 120 s before and after each of 28,696 site-specific new-moon resets and 683,842 independent moonrises. The two searches also get paired tests 30 h 02 min and 29 h 58 min before each of 23,854 rises following a gap longer than 30 h 02 min. The preceding rise is outside both test windows. These deliberately difficult probes must be separated from normal use.

I scored the first moonrise within 30 h and the earliest new moon or moonrise within 30 h. A later or earlier crossing is a different occurrence of the right kind. Wrong kind takes precedence over date. An empty answer when an event was expected is a miss. A returned event for an empty window is extra.

| Function and starts | N | Miss | Extra | Earlier / later | Wrong kind | Date |
|---|---:|---:|---:|---:|---:|---:|
| Next rise, noon | 844,186 | 313 | 16 | 23 / 18 | — | 17 |
| Next rise, either side of boundaries | 1,425,076 | 92 | 19 | 15 / 52 | — | 34 |
| Next rise, 30 h tests | 47,708 | 23,850 | 6 | 4 / 0 | — | 0 |
| **Next rise, all** | **2,316,970** | **24,255** | **41** | **42 / 70** | — | **51** |
| Next start, noon | 844,186 | 5,940 | 15 | 23 / 18 | 1 | 17 |
| Next start, either side of boundaries | 1,425,076 | 5,577 | 17 | 14 / 51 | 6 | 34 |
| Next start, 30 h tests | 47,708 | 24,883 | 6 | 3 / 0 | 1 | 0 |
| **Next start, all** | **2,316,970** | **36,400** | **38** | **40 / 69** | **8** | **51** |

| Era | N each | Next rise failures | Mean / RMS | Example | Next start failures | Mean / RMS | Example |
|---|---:|---:|---:|---|---:|---:|---|
| −2000…−1001 | 388,858 | 4,522 | .011629 / .107837 | −2000-09-08 | 6,753 | .017366 / .131781 | −2000-01-09 |
| −1000…−1 | 376,864 | 3,673 | .009746 / .098723 | −1000-01-03 | 5,496 | .014584 / .120762 | −1000-01-30 |
| 0…999 | 392,398 | 4,069 | .010370 / .101831 | 0000-01-07 | 6,142 | .015652 / .125110 | 0000-05-19 |
| 1000…1699 | 269,732 | 3,185 | .011808 / .108665 | 1000-10-15 | 4,756 | .017632 / .132787 | 1000-01-13 |
| 1700…2100 | 545,318 | 5,723 | .010495 / .102444 | 1700-01-07 | 8,538 | .015657 / .125128 | 1700-01-19 |
| 2101…2999 | 343,800 | 3,287 | .009561 / .097779 | 2150-10-27 | 4,921 | .014314 / .119639 | 2150-06-24 |
| All | 2,316,970 | 24,459 | .010556 / .102745 | worst 1 | 36,606 | .015799 / .125694 | worst 1 |

**Why the searches disagree.** These are query counts. A single physical discrepancy can affect several queries. Each failed query is assigned once, first checking for an actual scan loss against the library's continuous roots.

| Diagnostic | Next rise | Next start |
|---|---:|---:|
| Last probe too early | 24,031 | 24,031 |
| Opposite crossings in one step | 165 | 172 |
| New moon alone suppressed by NaN | — | 12,147 |
| Different grazing pair in the continuous models | 131 | 124 |
| Matched rise moved across query / 30 h endpoint | 52 / 29 | 52 / 25 |
| Matched new moon moved across query | — | 4 |
| Right crossing, other local date | 51 | 51 |

- `MoonNextRise` (`21337aa:src/core.cpp`, line 412) samples while elapsed time is **less than** 30 h. The last possible samples are 27 h through 58°, 29 h through 62° and 29 h 45 min above 62°. At 64° N, 0°, from 2025-09-30 noon, both continuous curves rise near 17:58 on October 1. The call returns NaN. Of the 23,854 just-inside tests, 23,850 gave NaN and four selected an earlier crossing. The terminal gap explains 23,785 of them, plus 234 noon and 12 other boundary failures. Of the just-outside tests, 23,848 correctly returned NaN and six found an additional modeled rise.
- In **812,382** windows with at least two reference rises the first was selected on the right day 812,296 times. Seventy jumped to a later rise, 15 shifted date and one gave NaN.
- `NextLunarDayStart` (`21337aa:src/core.cpp`, lines 758–765) compares the new moon to a possibly NaN rise. When the rise is absent the comparison is false and it returns the missing rise. At 68° N, 0° from 2025-05-26 noon it returned NaN despite a May 27 new moon around 03:02 and no rise until June 1. Across **12,148 reference windows with only a new moon**, 12,145 gave NaN, two gave the reset and one gave a different rise. This reference grouping differs slightly from the table's library-side cause. If NaN is required whenever the reference lacks a rise, the next-start failure count becomes **24,463**. The other 12,143 net differences reflect the documented convention.
- No matched new moon and moonrise reversed in the annual sample at common ΔT. The eight wrong kinds came from four new moons crossing the query and four changes in the available rises. A **separate constructed near-tie** does reverse. At 35° N, 23.056016° E on 2025-05-27 UT1 the independent new moon precedes moonrise by 0.73 s. The library puts moonrise first by 0.73 s. Two minutes after both, the independent count is 2 and the library returns 1. I selected the longitude to put the two models on opposite sides of the tie. This tests sensitivity, not prevalence or subsecond physical predictability.

### Lunar-day count

| Era | Number probes | Wrong | Mean days | RMS days | Worst, date and latitude |
|---|---:|---:|---:|---:|---|
| −2000…−1001 | 380,040 | 6,376 | −.017027 | .147667 | −29, −1300-06-12, 64° N |
| −1000…−1 | 369,718 | 4,368 | −.011863 | .124296 | +28, −700-06-12, 35° S |
| 0…999 | 384,438 | 5,418 | −.014353 | .123610 | −2, 0001-08-28, 68° S |
| 1000…1699 | 263,552 | 3,299 | −.012696 | .114247 | −2, 1100-09-08, 70° N |
| 1700…2100 | 534,148 | 7,946 | −.014655 | .125358 | −3, 2000-10-20, 68° N |
| 2101…2999 | 337,366 | 4,685 | −.014711 | .127903 | −2, 2150-01-25, 68° N |
| All | 2,269,262 | 32,092 | −.014327 | .128080 | −29 |

At noon, **13,031 / 844,186** counts differed. On the 162,052 dates without a reference rise, 3,953 noon counts differed, usually carrying an earlier miss. All 28,696 probes two minutes after a new moon gave day 1.

I reconstructed the hourly walk (`21337aa:src/core.cpp`, line 692) on each failing query from the library's own continuous crossings, using its most recent new moon, one-hour bins and the final partial hour. This reproduced every returned count. In **30,728** cases the grid alone explains the error. Another 1,241 reflect a different grazing pair, 79 a rise moving through the query and four a new moon moving through it. The remaining 40 combine grid loss with a pair change (38) or a query crossing (two).

The −29 example was queried 120 s after moonrise, just 5.29 s before the reference reset and 4.17 s after the library reset. That jump is a choice of lunation. The sustained −3 example is different. At 68° N, 0° the grid anchored near 19:52:54 on 2000-09-27 missed a 15.85-minute above-horizon interval on October 4 and below-horizon intervals of 50.06 and 41.16 minutes on October 18 and 19. All three hid an upward crossing. Noon counts stayed three low on October 20–26.

### Domain edges

Separate input tests at all 17 latitudes, longitude zero, at the exact lower bound (−2001-12-02) and one second before the upper bound (3000-01-08). Day numbers agreed at both ends. At the lower bound both searches found 16 rises and one absence. At the upper end `mdcNextLunarDayStart` returned 17 NaNs as guarded. `mdcMoonNextRise` returned 15 times beyond the supported range. The 24 h calls likewise returned 13 moonrises, 15 moonsets, 12 sunrises and 12 sunsets past the bound. These match the geometric extensions but cannot safely be fed back as supported inputs. I excluded them from annual totals.

## Provenance and reproduction

- **Horizons.** [Observer API](https://ssd.jpl.nasa.gov/api/horizons.api), 2026-12-17 UTC, 204 text files, 4,462,542 bytes. [fetch.py](../23-probes/W1/fetch.py) builds the exact URLs. Quantities 4, 13, 30 and 49, targets 301 and 10. Cached once, serially, with a 1.15 s pause before each uncached request.
- **USNO.** [One-day service](https://aa.usno.navy.mil/api/rstt/oneday?date=1900-05-13&coords=69.6496,18.956&tz=0), 2026-12-17, 569 JSON files, 710,844 bytes. B's read-only `manifest.tsv` supplies URLs and dates, 233,760 bytes, SHA-256 `f6fa696add41b1a6fa2d04f4ccd25e34af4e26765071b34c1bf47573ef185c2d`.
- **File-level records.** [inputs.tsv](../23-probes/W1/inputs.tsv) gives filename, UTC date or timestamp, bytes and SHA-256 for each of the 773 inputs. The full `W1/sources.tsv` with URLs was 209,313 bytes, SHA-256 `ec1984699577596f13bb941d0e096682912d680f141dc29541e2129c7da2acd6`. Live EOP revisions and response timestamps can change raw hashes.
- **DE441.** [JPL binary](https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/linux_m13000p17000.441), full span −13200…17191. [Shared range](../../tools/planets/README.md) bytes 1019848688–1490189119, JD 979984.5…2828080.5, 470,340,432 bytes, SHA-256 `e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b`. Shared copy dated 2026-12-16 by filesystem time. Original transfer date was unavailable. Verified 2026-12-17.
- **IAU SOFA.** [C 2023-10-11](https://www.iausofa.org/2023-10-11c), fetched 2026-12-17, 3,686,708 bytes, SHA-256 `375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538`. Shared `t_sofa_c` passed before use. Local R reader SHA-256 `336d2c12ca26a3ba287a2d8f2d31068a98f2ef30079c32e138fa8e816055159f` (cpp) and `70e378c56b1b1fdbfa2ec57aad0d4a6552cca58483ba73d818791fff3bb32908` (header).

From the repository root with the shared inputs in place, Python 3.12 and clang++ C++17. The fetch step reuses the saved responses. All generated files go in W1 scratch.

```sh
P="$TMPDIR/p23"
D=_analysis/23-probes/W1
mkdir -p "$P/W1"
bash "$D/build.sh" "$P"
python3 -B "$D/fetch.py" "$P/W1"
python3 -B "$D/data.py" "$P" h
python3 -B "$D/published.py" "$P" > "$P/W1/published"
python3 -B "$D/data.py" "$P" annual
python3 -B "$D/data.py" "$P" fine
python3 -B "$D/daily.py" "$P"
python3 -B "$D/replay.py" "$P"
python3 -B "$D/summary.py" "$P" > "$P/W1/summary"
python3 -B "$D/checks.py" "$P" > "$P/W1/checks.log"
```

**Individual traces.** The block name encodes integer part of the starting JD, length, longitude, offset and refinement factor. Times are seconds from the first local midnight. `.daily` gives latitude, body (0 Moon, 1 Sun), direction and stage. Rows marked `all` show reference, spherical, mean-frame, continuous library and actual API times, with missing matches shown as None. `day` gives zero-based date index and count difference. `cross` and `repeat` track ordering and continuation. `.replay` gives the query, probe kind, failed function, discrepancy and cause with reference and library inputs and outputs. `published` lists individual direct discrepancies. All files are regenerable from the probes.
