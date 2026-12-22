# The phase of a day: `mdcDayPhase` and the guide

Why 3.6.0 has a function that names a whole day, why it works as it does, and how each figure was
measured. All measurements are from 2026-12-22.

## 1. The question

The library had two ways to name a phase: `mdcPhaseOctant`, eight 45° sectors for a moment, and `mdcPhaseUsno`,
USNO's name from the rounded lit percent at noon. Neither gives what almanacs and weather services show for
a date: the day of the full moon is "Full Moon", the days around it are not. Programs that need that
name had to write the rule themselves, and each wrote a different one.

## 2. Decisions

| Decision | Reason |
|---|---|
| One new function for a date, with a choice of two systems. A moment keeps `mdcPhaseOctant` | A caller always knows whether it has a date or a moment. One function for both would ignore some arguments in each case |
| Astronomical is system 0 and the default of the guide | USNO defines the four main phases as instants and the other four as the time between. The rule for a day follows from that with one convention: the day takes the name of the instant in it |
| Astrological is Rudhyar's sector that begins in the day, else the one the day lies in | It keeps the four main names on the same days in both systems |
| The start of the window counts, the end does not | Consecutive days then share the phases out exactly once |
| The window is at most 48 hours, like the other window calls | Days of 23 and 25 hours fit. A window never holds two sector starts, because the shortest sector lasts 76.16 hours |
| `mdcPhaseUsno` stays as it is | It reproduces USNO's service, which names 136 of 1,249 first quarters in 1950–2050 at UTC |
| The guide names services that use a convention, apart from the evidence for accuracy | Another program's output never supports a claim of accuracy ([rule 4](../CONTRIBUTING.md#accuracy-claims)) |

Two alternatives were dropped. A single function with a "describes" argument (day, person, chosen by phase) returned the
same number for the last two. A text chosen for a date could also be read at local noon, but the sector at
noon differs from the astrological name of the date on 13 % of days, so the two would contradict each other.

## 3. Who names days this way

The rule in the vendor's own words:

- OpenWeather, One Call API, `daily.moon_phase`: if the values between the start and the end of the day pass a
  round value (0, 0.25, 0.5, 0.75), that value is taken, otherwise the average.
- Visual Crossing, `moonphase`: reported at midday, rounded to the quarter value on days when a
  quarter phase occurs.
- QWeather, "dominant moon phase": a main phase at any time during the local date is used, otherwise the
  phase at 12:00.
- HERE uses bands around each main phase and so keeps its name for several days.
- Apple (WeatherKit, the Weather guides for iPhone and Mac) and Google's Weather API describe the shapes, not the rule.

[The probe](29-probes/day_names.cpp) compares months of published names with four rules
([output](29-probes/day_names.out)). The day of the phase matches all 124 days: two months of Apple
Weather, one of the Old Farmer's Almanac and one of Astro-Seek. January 2027 at UTC+3 tests the end of the day,
with the new moon at 23:24 on the 7th and the first quarter at 23:34 on the 15th.

A sample of the WeatherKit API from October 2024 (Apple developer forum, thread 766749) does not follow the
rule: for the full moon of 17 October at 11:26 UTC it gives "full" to the next day in Japan and to no
day in Germany. The app and the API therefore need not agree.

For births, the 45° sectors from the new moon are in Rudhyar's article of 1951 and on the pages of
Astrodienst, Cafe Astrology and AstroMitra.

## 4. Measurements

- **Against USNO's list of phases**, every UT day of 1700–2100: 146,450 of 146,462 names, and 19,833 of 19,839
  phases on the listed day. The six others are printed at 00:00 and lie 4.0, 7.5, 13.9, 16.1, 34.3 and 80.5 s before
  midnight in the library. `tools/accuracy/daynames.py` repeats this and the counts in
  [accuracy.md](../docs/accuracy.md#us-naval-observatory).
- **Tests.** Thirteen deliberate mistakes in the function and its argument checks were each caught by the new tests:
  the start excluded, the end included, a wrong or unwrapped previous name, the systems swapped, either name always returned,
  and each argument check removed or changed.
- **Existing results.** The characterization snapshot gained two fields. No earlier value moved.
