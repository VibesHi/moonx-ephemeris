# Choosing a phase name

For developers who show a Moon phase in a calendar, a widget, a profile or a text. The library can
name a phase in more than one way, and the answers differ on many days. This page gives the default
for each place, with the reason, so that programs built on the library agree with each other and
with what people see elsewhere.

## What to use where

First ask what the phase describes: a **date** or a **moment**.

| You show | Call | Why |
|---|---|---|
| The phase of a date: calendar, day page, widget, watch face, the day a photo was taken | `mdcDayPhase`, system 0 (**the default**) | A main phase is an instant, so the day that contains it takes its name. Almanacs and weather services do the same |
| The same, for someone who chose astrological names | `mdcDayPhase`, system 1 | The eight equal stages of astrology |
| The phase someone was born in, compatibility, a due date | `mdcPhaseOctant` at that moment | Rudhyar defined the eight stages for the moment of birth |
| A text, task or notification chosen by the phase of a date | `mdcDayPhase`, system 1 | The same eight stages, so it agrees with the birth phase |
| The same, chosen for this moment | `mdcPhaseOctant` now | As above |
| "Full Moon at 01:28", countdowns, reminders | `mdcNextPhaseAfter`, `mdcPhasesInRange` | The exact instant, the same everywhere on Earth |
| How much of the Moon is lit, or its picture | `mdcPhaseInfo` | A number, not a name |
| The name printed by the U.S. Naval Observatory's one-day service | `mdcPhaseUsno` at local noon | Only to match that page |

When in doubt, use `mdcDayPhase` with system 0.

A user setting that switches between the systems should change two things: the phase of a date and
the list of names. The number of a birth phase and the choice of a text stay the same, because
they use the stages in either case.

## The two systems

Both return the same eight numbers, so a program needs one list of names per language and system.

| Number | Astronomical name | Astrological name | Begins at |
|---:|---|---|---|
| 0 | New Moon | New Moon | the new moon |
| 1 | Waxing Crescent | Crescent Moon | 45° |
| 2 | First Quarter | First Quarter | the first quarter |
| 3 | Waxing Gibbous | Gibbous Moon | 135° |
| 4 | Full Moon | Full Moon | the full moon |
| 5 | Waning Gibbous | Disseminating Moon | 225° |
| 6 | Last Quarter | Last Quarter | the last quarter |
| 7 | Waning Crescent | Balsamic Moon | 315° |

- **Astronomical.** A main phase (0, 2, 4, 6) names one day, the day it happens. Every other day is the
  crescent or gibbous between two main phases.
- **Astrological.** The cycle is divided into eight stages of 45° each, about 3.7 days long. The last
  column shows where each begins, as the Moon's distance from the Sun along the ecliptic. A day
  takes the stage that begins in it, or else the one it lies in.

On the day of a main phase the two always agree. The last week of 2026, in UTC:

| Date | Astronomical | Astrological |
|---|---|---|
| 24 December, full moon at 01:28 | Full Moon | Full Moon |
| 25 and 26 December | Waning Gibbous | Full Moon |
| 27 to 29 December | Waning Gibbous | Disseminating Moon |
| 30 December, last quarter at 18:59 | Last Quarter | Last Quarter |
| 31 December | Waning Crescent | Last Quarter |

The systems name about one day in three differently. The [exact counts](accuracy.md#us-naval-observatory)
are measured over 1950–2050.

## Why these defaults

**Dates.** The U.S. Naval Observatory [defines](https://aa.usno.navy.mil/faq/moon_phases) the new moon, first
quarter, full moon and last quarter as instants, and the crescents and gibbouses as the time
between them. Giving the whole day the name of the instant it contains is a convention, not an
astronomical standard, but a common one. As of December 2026:

- [OpenWeather](https://openweathermap.org/api/one-call-3),
  [Visual Crossing](https://www.visualcrossing.com/resources/documentation/weather-api/how-to-include-sunrise-sunset-and-moon-phase-data-into-your-api-requests)
  and [QWeather](https://dev.qweather.com/en/docs/api/astronomy/moon-guide/) describe this rule in their documentation.
- The Moon calendar of Apple's Weather app gave the same phase as system 0 on all 62 days of December 2026 and
  January 2027 at UTC+3, including two phases less than 40 minutes before midnight.
  Apple's developer pages and user guides do not state a rule.
- The Old Farmer's Almanac [calendar](https://www.almanac.com/astronomy/moon/calendar/ny/new-york/2026-12) for New York
  and the [calendar](https://mooncalendar.astro-seek.com/moon-phases-calendar-december-2026) of the astrology
  site Astro-Seek gave the same names on all 31 days of December 2026.

Some services differ. [HERE](https://docs.here.com/destination-weather/docs/astronomy-items-type-1), for
example, keeps the name of a main phase for several days.

**Births and texts.** The eight stages are Dane Rudhyar's. His
[article of 1951](https://www.khaldea.com/rudhyar/astroarticles/lunationguidance.php) defines each by the
Moon's distance from the Sun at birth, in steps of 45° from the new moon.
[Astrodienst](https://www.astro.com/astrowiki/en/Lunation_Cycle),
[Cafe Astrology](https://cafeastrology.com/natal/lunarphases.html) and
[AstroMitra](https://www.astromitra.com/western-astrology/birth-moon-phase.php) describe the same eight
steps for a birth chart.

These services show how widely a convention is used. They are not evidence for the accuracy of the
library, which is [measured](accuracy.md) against observatories and ephemerides.

## Using them correctly

- **Pass real days.** `from` and `to` are two consecutive local midnights, converted to
  [engine seconds](time-and-coordinates.md). On the days when clocks change they are 23 or 25 hours apart.
- **Use the right place.** A calendar uses the user's time zone, a photo the time zone where it was
  taken, and a birth the local time of the birthplace. A page made on a server should say which time
  zone it uses.
- **A birth without a time.** Use local noon and tell the reader that the phase is approximate. A new
  stage begins on about one day in four, so the birth phase can be the neighbouring one.
- **Show a stage with its dates**, for example "Full Moon, 24–27 December". At noon the stage differs from
  the astronomical name of the date on about half of all days. Both are right, but without the dates
  it looks like a mistake.
- **Add no rule of your own.** Do not derive a name from the lit percent, and do not widen a phase by some hours
  before or after its instant. Either brings back the differences this page removes.
- **At the instant of a phase**, use the number that `mdcNextOctantAfter` returned with the time. Asking
  `mdcPhaseOctant` for that same time can still give the stage before, because of rounding.

To find when the stage that contains `t` begins and ends, start 4.5 days before `t`, which is longer than
[any stage lasts](accuracy.md#us-naval-observatory), and step forward:

```c
#include "src/mdc.h"
#include <math.h>

/* The stage at t, its start and its end, in engine seconds. Returns 0 on success. */
int stage_bounds(double t, int* stage, double* start, double* end)
{
    double when = t - 108 * 3600.0;
    int entered = -1, status;
    *stage = -1;
    while ((status = mdcNextOctantAfter(when, &when, &entered)) == 0 && when <= t)
    {
        *start = when;
        *stage = entered;
        when += 60;
    }
    *end = when;
    return status != 0 || *stage < 0 || isnan(when);
}
```

For the stage of a date (`mdcDayPhase`, system 1), call it with the last instant of the day,
`nextafter(to, -INFINITY)`. It then finds the same stage as `mdcDayPhase`. Do not use local noon here: on
about 13 % of [days](accuracy.md#us-naval-observatory) the new stage begins later than noon, and noon gives the
stage before it.

The method behind the phases is in [Phases and new moon](phases-and-new-moon.md), and the exact
contract of each call in [Conventions](conventions.md#3-core-results-mdch).
