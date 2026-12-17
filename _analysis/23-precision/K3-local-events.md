# K3 · Local events, lunar days and pointing

## What this means

The daily calls find short polar nights and short passages above the horizon. Each returns the first rise and first set. Counting lunar days uses every upward crossing, including rises that follow a brief dip below the horizon. A new moon in the 30-hour search window starts day 1 even when there is no rise. Passing a moonrise back advances the search. Passing a new moon back to the backward search gives exactly the same timestamp.

All eight defects survived the merge. On [W1's original grid](W1-local-events.md), wrong lunar-day counts fell from **32,011 to 1,989 of 2,269,262**. With the reference using the library's specified spherical limb convention, **40 of 2,269,266** remain, all from one grazing passage. On [W2's Horizons grid](W2-sky-and-display.md), 1900–2100 pointing RMS fell from **22.92″ to 0.30″** for the Moon and **6.81″ to 0.26″** for the Sun. Rise/set thresholds are unchanged.

## Reproductions

Before means the merged [J sources](../23-probes/J/src/). I ran the regressions before changing production code and checked the final tests against J again. The focused set had 8 failures in 30 cases on J and none after. Times below are UT1 with the library epoch offset, longitude zero unless specified.

| Test | Merged result | Fixed result |
|---|---|---|
| [riseset_short_polar_excursions](../../tests/riseset_tests.cpp) | 66° N, 2000-06-30 returned no sunrise and only the late sunset at 85,548 s. At 68° N, 2000-11-02 both Moon events disappeared. | Solar set and rise at 16.38 and 428.16 s after midnight. Lunar rise and set at 60,723.25 and 60,882.31 s. |
| riseset_next_rise_in_last_minutes_of_window | 64° N, 2025-09-30 noon returned NaN. | Rise after 107,895.42 s. Included at 30 h exactly and absent when the query moves five minutes earlier. |
| [moonday_new_moon_during_polar_gap](../../tests/moonday_zodiac_tests.cpp) | 68° N, 2025-05-26 noon returned NaN. | Returns the May 27 reset 54,135.35 s later. |
| moonday_counts_short_polar_intervals | 68° N, 2000-10-20 noon gave 19. | Day 22, including three rises hidden by the hourly walk. |
| riseset_continue_from_first_of_two_moonrises | 70° S, 2000-01-01. Starting at the first returned rise gave that rise again, about 297 s after midnight. The count was still 19. | Second rise at 86,271.94 s. The first rise itself starts day 20. |
| riseset_windows_end_at_supported_limit | One second below the upper bound at the equator, both daily calls and next rise returned all five events past the bound. | All five absent with success status. |
| [newmoon_exact_reset_is_inclusive](../../tests/newmoon_tests.cpp) | From 2002-01-14 noon, s = 64200579.551032014. Searching back at s gave 61634907.052068606. The 2003-05-02 example gave a tiny nonzero age. | Exactly s and zero age, with the preceding lunation still selected at s − 0.01 s. |
| [position_horizontal_airless_centres_at_sea_level](../../tests/position_tests.cpp) | Horizons Q4 at JD 2459933.25 TT, 30° E, 50° N. Moon altitude and azimuth off by −41.11″ and −5.09″, solar altitude by +7.38″. | +0.13″, −0.76″ and +0.27″ respectively. |

## Crossing search

[Core](../../src/core.cpp) shares a chronological scan between daily times, next rise and counts. Far from the horizon it retains the projected rotation rate skip. Near the horizon the scan checks whether an interior extremum could cross zero. With a local curvature bound K, the distance in time from an endpoint to such a turn must be at least √(2|h|/K). When the two minimum distances fit, subdivide and check both halves, left first. The curvature allowance is 0.12 |cos φ| + 0.003 rad/h², compared with about 0.069 |cos φ| per h² for rotation of the vertical component alone. This is a conservative numerical screen, validated on the grids below. Subdivision stops at 0.1 ms. An arbitrarily short grazing event cannot be guaranteed by finite sampling.

The count needs only the direction of each isolated bracket. For timestamps the safeguarded secant works in absolute engine seconds. If its estimate rounds to an endpoint, step one representable value into the bracket. Return the right endpoint on the new side, so a rise counts at its returned time and a strict continuation starts past the crossing. Daily windows translate [start, end) to the corresponding open-left, closed-right interval. The last sample is clipped to the real end, including the supported upper bound. For the next day start, look back for a reset from the first rise or the clipped 30-hour limit. At most one new moon fits. The [public header](../../src/mdc.h) specifies both endpoint conventions.

### W1 annual replay

I used all 136 year/longitude blocks, 17 latitudes, **844,186 site-days** in selected years −2000…2999. [W1 data](../23-probes/W1/data.py), [daily](../23-probes/W1/daily.py) and [boundary replay](../23-probes/W1/replay.py) ran in scratch with separate output directories and fresh shared libraries. I read the cached DE441 + SOFA roots at common TT and UT1. I omitted the assertion that the result must equal the old hourly count. I scored both W1's original W list (ellipsoidal Moon) and its S control (spherical lunar parallax, W for the Sun and new moons). Each replay generates probes from its own reference. The two samples overlap.

Daily error is the difference in event count per date, body and direction, including the second slot. Day-number error is signed days. Other rows score a wrong occurrence, kind, date or presence as 1, agreement as 0. RMS is over all N. Worst is absolute. The search rows include noons, ±120 s around rises and resets and the paired 30 h ±120 s probes. The count excludes the last group.

| Reference and measure | N | Wrong before → after | RMS before → after | Worst before → after |
|---|---:|---:|---:|---:|
| W daily | 3,376,744 | 4,122 → 3,794 | .034939 → .033520 | 1 → 1 |
| W next rise | 2,316,970 | 24,414 → 294 | .102650 → .011265 | 1 → 1 |
| W next start | 2,316,970 | 36,559 → 284 | .125614 → .011071 | 1 → 1 |
| W day number | 2,269,262 | 32,011 → 1,989 | .122859 → .029606 | 3 → 1 |
| W first to second moonrise | 1,708 | 842 → 0 | .702121 → 0 | 1 → 0 |
| W new moon alone, correct start | 12,148 | 12,147 → 3 | .999959 → .015715 | 1 → 1 |
| W rise just inside 30 h | 23,854 | 23,854 → 53 | 1 → .047136 | 1 → 1 |
| W rise just outside 30 h | 23,854 | 3 → 15 | .011215 → .025076 | 1 → 1 |
| S daily | 3,376,744 | 4,052 → 3,650 | .034641 → .032877 | 1 → 1 |
| S next rise | 2,316,982 | 24,299 → 6 | .102408 → .001609 | 1 → 1 |
| S next start | 2,316,982 | 36,445 → 6 | .125417 → .001609 | 1 → 1 |
| S day number | 2,269,266 | 31,851 → 40 | .122361 → .004198 | 3 → 1 |
| S first event on double dates | 3,646 | 46 → 0 | .112323 → 0 | 1 → 0 |
| S new moon alone, correct start | 12,146 | 12,146 → 0 | 1 → 0 | 1 → 0 |
| S rise just inside 30 h | 23,858 | 23,858 → 1 | 1 → .006474 | 1 → 1 |
| S rise just outside 30 h | 23,858 | 0 → 0 | 0 → 0 | 0 → 0 |

The longer scan exposes differences near the 30 h endpoint on W. In the 12,148 W reset-only windows the fixed search always returned an event, with three rises where W expected a reset. All S reset-only cases agree. The W daily ledger went from 4,062 missed, 16 extra and 23 moved across midnight to 3,698 missed, 54 extra and 23 moved. The S ledger went from 4,050 missed to 3,648, with zero extras and one date shift both times.

To distinguish a search loss from a model difference I reran the independent [W1 extremum search](../23-probes/W1/events.cpp) at one-hour spacing on the actual continuous limb functions, bypassing the public scans. W1's cached L roots predate J and its pointing-based reconstruction no longer defines the events. Relative to S there were only these two differences across the full grid.

- At 64° N on −0600-07-30, DE441 + SOFA has a 25.06 s lunar passage. The engine's maximum limb height is about −0.0473″ (sampled every 0.01 s within 50 s of the reference midpoint). There is no engine crossing. This one pair explains all 40 remaining S day-number discrepancies and three selection errors per search.
- At 60° S on 2950-08-25 the S rise is 0.014 s after midnight and the engine rise is 0.034 s before. This explains the other three date errors per search.

The other 3,646 omissions on S are second events of a kind. Of 450 S events lost inside a step on J, 448 correspond to actual engine crossings. This includes 46 first events on double dates. The fixed scan recovers those first events and the 402 additional daily answers. No second-event API was added.

**Range edges.** On [W1's edge probes](../23-probes/W1/checks.py) I clipped expected events to the domain. For each endpoint, N = 102 event requests (six per latitude). The upper check at 31,557,599,999 s had 67 out-of-range returns → 0, indicator RMS .810471 → 0, worst 1 → 0. The lower check at −126,230,400,000 s agreed throughout, RMS and worst 0. Day numbers agreed at both ends, N = 34, RMS and worst 0, using the preceding DE441 reset and W rises.

### Published observations

The [cached publisher checks](../23-probes/W1/published.py) used the same metrics as above. Horizons covers the six W1 windows in −2000, −1000, 1, 1000–1001, 2024–2025 and 2999. The clocks and printed marker conventions differ from the annual common-clock comparison.

| Reference | N | RMS before → after | Worst before → after |
|---|---:|---:|---:|
| Horizons daily multiplicity | 15,504 | .050155 → .047513 | 1 → 1 |
| Horizons noon next rise | 3,774 | .058691 → .058691 | 1 → 1 |
| Horizons noon next start | 3,774 | .126088 → .060906 | 1 → 1 |
| Horizons noon count, days | 3,145 | .102435 → .102435 | 1 → 1 |
| USNO 569 one-day files, 1700–2100, multiplicity | 2,276 | .051344 → .051344 | 1 → 1 |
| USNO [goldens](../../tests/goldens/usno_riseset.h), 2024–2027, presence | 160 | 0 → 0 | 0 → 0 |
| Same goldens, timing in seconds | 142 | 16.7282 → 16.7282 | 33.2459 → 33.2459 |

### J timing agreement

I reran the rise/set sections of [measure.cpp](../23-probes/J/measure.cpp) and the lunar-day section of [aux.cpp](../23-probes/J/aux.cpp) against J's cached DE441 + SOFA events at 45° N, 0°, −2000…3000 TT. Before uses J's candidate answers. The scratch probe evaluates solver residuals with the actual limb functions, since the horizontal calls now have different geometry. It checks the public call wherever supported. For the calendar extension beyond the upper bound it exercises the same internal scanner without the public time limit. This includes one moonrise with a supported start and unsupported result, verified absent publicly. All 7,182,607 targeted rise/set events paired in the extended run.

| Event | N | RMS seconds before → after | Absolute worst seconds before → after |
|---|---:|---:|---:|
| Sunrise | 1,826,578 | .000834794 → .000834814 | .00504926 → .00503920 |
| Sunset | 1,826,579 | .000823871 → .000823885 | .00497382 → .00497382 |
| Moonrise | 1,764,725 | .011953210 → .011953209 | .11105854 → .11106357 |
| Moonset | 1,764,725 | .011946040 → .011946027 | .10553151 → .10553151 |
| Lunar-day boundary, supported sample | 1,826,220 | .056745072 → .056745072 | 1.847294 → 1.847294 |

Agreement is unchanged at 0.1 ms precision. There are small increases in the raw numbers. Choosing the first representable timestamp on the new side raises solar RMS by at most 21 ns and the largest moonrise residual by 5.03 µs. The latter is below the 68 µs bound reported for [J's reference checks](J-combined.md#method-and-coverage). The change prevents repeated rises and gives the new count at a returned rise. No change was made to the horizon definition to tune these residuals.

## Exact new-moon reset

The original W2 example at 15837659 now passes on J. The full [reset sweep](../23-probes/W2/reset.cpp) still exposed rounding from adding a period to an already rounded seed. Each candidate now starts from the same integer lunation index times the period plus the anchor. The at-or-before comparison stays strict about future events.

I used W2's cached DE441 + SOFA [roots](../23-probes/W2/roots.cpp). Get s one day after each reference new moon, then check s and s ±0.01 s. The error on the exact call is returned time minus s. The indicator rows test equality and lunation choice separately.

| Metric | Era TT | N | Failures before → after | RMS before → after | Absolute worst before → after |
|---|---|---:|---:|---:|---:|
| Unequal at s | −2001…3000 | 61,843 | 166 → 0 | .051809 → 0 | 1 → 0 |
| Previous lunation at s | same | 61,843 | 71 → 0 | .033883 → 0 | 1 → 0 |
| Error at s in seconds | same | 61,843 | 166 → 0 | 86,455.93 → 0 | 2,577,048.35 → 0 |
| Wrong lunation at either flank | same | 61,843 pairs | 0 → 0 | 0 → 0 | 0 → 0 |
| Unequal at s | 1900…2100 | 2,487 | 38 → 0 | .123610 → 0 | 1 → 0 |
| Previous lunation at s | 1900…2100 | 2,487 | 15 → 0 | .077662 → 0 | 1 → 0 |
| s minus reference, seconds | −2001…3000 | 61,843 | — | .301682 → .301682 | 1.84731 → 1.84731 |

I also fed the forward phase search's new moons to the backward search, day-start search and day counter at longitude zero, latitude 1.3 rad. Across the same 61,843 events all three returned the expected timestamp or day 1, indicator RMS and worst 0.

## Local pointing

J's `HorizonFrame` already uses position nutation, true obliquity and apparent sidereal time. The public mean clock remains independent. For pointing I subtract the zero-height WGS84 station vector in the meridian plane, scaled by the body's distance, then project onto the geodetic vertical and horizontal plane. Both altitude and azimuth use the resulting vector. The bright-limb angle retains geocentric rays. Its [vector cross-check](../../tests/v2_tests.cpp) now intersects both sightlines with spheres of known geocentric range to recover those rays, with the original tolerance.

I ran [W2 sky](../23-probes/W2/sky.cpp) on all five cached sites, JD 990545.75…2816765.291667 TT (−2001…2999). As in W2's H comparison I inverted engine TT, recovered Horizons UT1 from Q30 and Q49 with SOFA TDB correction where available, and adjusted longitude by the difference in the engine's sidereal angles. I used the actual J horizon GAST in place of W2's GMST because that is the rotation used by the merged calls. The old probe's bitwise equality check between two lunar range paths was replaced by a 0.0001 km consistency check. The parallax check measures the separation from an independent SOFA WGS84 reconstruction. Results below are arcseconds against airless Horizons Q4. Sky distance uses `iauSeps`, azimuth uses the shortest angular difference.

| Body and measure | N | RMS before → after | Absolute worst before → after |
|---|---:|---:|---:|
| Moon sky | 151,887 | 25.5966 → 11.5246 | 93.4935 → 66.0481 |
| Moon altitude | 151,887 | 23.8257 → 9.3125 | 91.6247 → 65.8192 |
| Moon azimuth | 151,887 | 30.3448 → 25.6923 | 4,609.25 → 4,643.21 |
| Moon sky, within 2° of horizon | 3,941 | 13.8648 → 11.3562 | 67.3790 → 63.8752 |
| Moon sky, 1900–2100 | 6,106 | 22.9211 → .3007 | 45.3729 → 1.0158 |
| Sun sky | 151,887 | 13.3990 → 11.5390 | 71.8164 → 64.5704 |
| Sun altitude | 151,887 | 11.5562 → 9.3361 | 71.8131 → 64.4461 |
| Sun azimuth | 151,887 | 25.1193 → 25.1187 | 3,182.70 → 3,182.35 |
| Sun sky, within 2° of horizon | 3,937 | 14.7507 → 11.8890 | 70.9660 → 64.4469 |
| Sun sky, 1900–2100 | 6,106 | 6.8111 → .2578 | 9.2152 → .8089 |

On the same full grid (N = 151,887 per body), W2's exact 6,378 km sphere gives lunar sky RMS 13.8604″ and worst 68.5361″. The independent SOFA ellipsoid reconstruction and the fixed lunar call differ by 0.000000124″ RMS and 0.000000503″ worst. The DE441 + SOFA modern-frame control itself differs from Q4 by 11.5211″ RMS / 65.9225″ worst for the Moon and 11.5388″ / 64.5696″ for the Sun. W2 discusses the long-range rotation differences. Azimuth becomes ill-conditioned near vertical, and the largest lunar azimuth error increased even as sky separation improved.

## Gates and budget

- `bash tests/run_tests.sh` and the workflow's Node WASM Catch2 suite each gave **176 cases, 154 passed, 22 failed**. I compared the failing names with the merged run. Only the known 11 characterization, 10 K2 and one K4 cases remain. All 60 focused rise/set, new-moon, lunar-day, horizontal and v2 cases passed natively, including both USNO tests. No characterization file was changed.
- `bash tests/check_exports.sh` passed, including C11 headers, 28 core exports and separate module links. Native core builds passed C++17 with `-Wall -Wextra -Werror -pedantic-errors`.
- `EM_CACHE=$S/K/K3/em_cache bash tests/check_wasm_split.sh` with the private cache passed byte identity. Both core builds were 64,419 B, full build 2,211,524 B.
- NDK 28.0.13004108, API 21. Compiled all sources and linked shared libraries for arm64 and x86_64 with undefined-symbol checks. The arm64 Catch2 executable linked with `-llog`. No Android execution.
- [J size method](J-combined.md#combined-budget), arm64 Apple clang, `MDC_CORE_SRCS`, `-Os`, section splitting, dead stripping and shared link. Text 39,568 → 38,268 B, constants including DATA_CONST 29,024 → 29,072 B. Total **68,592 → 67,340 B (−1,252 B)**. Split WASM **65,876 → 64,419 B (−1,457 B)**.

### Cost per call

Nanoseconds per call. Three rotating passes, median of batch minima, same machine and Minsk inputs as J. [PN](../23-probes/PN/bench.cpp) and [Node](../23-probes/J/web.cjs) schedules for daily and horizontal calls, 2,000 warmups then seven batches of 20,000. [J search](../23-probes/J/search.cpp) schedule for the other native calls, 2,000 warmups then five batches of 2,000. Native direct links use `-O2`. Node uses the split `-Oz` builds. Baseline is a same-session timing of J's pre-candidate sources or WASM. Merged is J. Ratios use the baseline. All calls with published J baseline values also fit twice those values.

| Call | Baseline | Merged | Fixed | Change vs merged | Ratio |
|---|---:|---:|---:|---:|---:|
| Native SunRiseSet | 8,105 | 9,474 | 11,678 | +2,204 | 1.441× |
| Native MoonRiseSet | 8,915 | 12,396 | 15,238 | +2,842 | 1.709× |
| Native MoonNextRise | 5,948 | 7,833 | 9,250 | +1,417 | 1.555× |
| Native NextLunarDayStart | 11,081 | 11,776 | 13,322 | +1,546 | 1.202× |
| Native LunarDayNumber | 124,312 | 182,122 | 102,799 | −79,323 | .827× |
| Native MostRecentNewMoon | 5,141 | 3,830 | 3,897 | +67 | .758× |
| Native MoonAge | 5,100 | 3,821 | 3,815 | −6 | .748× |
| Native MoonHorizontal | 496 | 768 | 782 | +14 | 1.577× |
| Native SunHorizontal | 443 | 599 | 586 | −13 | 1.324× |
| Node SunRiseSet | 17,276 | 26,785 | 32,988 | +6,203 | 1.910× |
| Node MoonRiseSet | 31,334 | 46,957 | 57,866 | +10,909 | 1.847× |
| Node MoonHorizontal | 1,763 | 2,989 | 2,955 | −34 | 1.676× |
| Node SunHorizontal | 976 | 1,710 | 1,719 | +9 | 1.761× |

## Scope and open questions

I used W1's 30-hour limit for both branches of the day-start search. A polar gap containing neither event still gives NaN. No new API or production file was needed. No owner decision is pending for these fixes. The separate [lunar-day guide](../../docs/moon-days-and-zodiac.md) still describes the hourly walk and NaN propagation and will need an integration update outside the assigned files. Probe adaptations and logs are in `$S/K/K3`, with W1 runs in `before`, `after`, `baseS` and `afterS`. The repository changes are uncommitted in the private copy.
