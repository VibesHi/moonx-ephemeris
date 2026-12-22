# Rise and set

For developers building local calendars, this page explains how to select a
day, what crossing is timed, and how to interpret a missing event.

## Windows and missing events

Pass the start of the desired window in [engine seconds](time-and-coordinates.md)
and the observer's east longitude and geodetic latitude in radians.
`mdcMoonRiseSet` and `mdcSunRiseSet` each return the **first rise and first
set** in `[start, start + 86400)`, clipped to supported times. A set can
precede a rise. A day can contain two events in the same direction. Each
output is independently NaN when that event is absent. Check the status
before testing either output with `isnan`.

Use `mdcMoonRiseSetWindow` or `mdcSunRiseSetWindow` for a civil day
whose duration changes with the clocks. Convert each local midnight
separately to an engine instant and pass the two times as `from` and
`to`. The start is included and the end excluded. Both must be
supported, with a positive interval of at most 48 hours.

`mdcMoonNextRise` searches `(from, from + 108000]`, also clipped to the
supported interval. To request another rise, pass the returned time
directly. A successful NaN covers only that window. Advance to its end to
continue during a long polar gap.

## The crossing condition

Let h be the airless altitude of the geocentric centre in the local
frame. The scanner follows the sign of a height H. A negative-to-nonnegative
crossing is a rise. A crossing in the other direction is a set.

| Body | H |
|---|---|
| Sun | `h + 50′` |
| Moon | `h − asin(6378 / d) cos h + 34′ + asin(1737.4 / d)` |

Here d is the geometric lunar range in kilometres. The 34′ allowance
represents standard horizontal refraction. The Sun uses a fixed 16′
semidiameter. The Moon uses its distance-dependent semidiameter and a
spherical parallax approximation. These are calendar conventions based
on the [USNO upper-limb criteria](https://aa.usno.navy.mil/faq/RST_defs).

**Do not solve these equations with the altitude returned by a horizontal
position call.** That call already applies full vector parallax for a
sea-level WGS84 station. Both paths use true obliquity and apparent
sidereal rotation. Mountains, dip of the horizon and actual atmospheric
refraction can change visibility, especially for shallow crossings.

## Twilight and Moon transits

`mdcSunAltitudeCrossings` and `mdcMoonTransit` take the same window as the daily rise and
set calls. For twilight pass the Sun's centre altitude in radians, for example `-π/30`
for civil twilight. The crossing uses the airless altitude of `mdcSunHorizontal`, including
vector parallax. Passing −50′ therefore gives slightly different instants from `mdcSunRiseSet`.
The search compares sines of altitude so the function stays smooth near the zenith. It
adds the absolute target altitude to the absolute latitude when choosing the solar step
below. This protects short intervals at latitudes where the Sun can graze that altitude.

The Moon crosses the meridian when the sine of local apparent sidereal angle minus
apparent right ascension changes sign. A negative-to-positive crossing gives upper transit.
The reverse gives lower transit. The site lies in that plane, so subtracting the station
vector leaves the east component unchanged. Transit times depend on longitude alone.
Use the altitude at the event to decide whether to display a transit below the horizon.

For a calendar use `mdcMoonTransitsWindow` with the actual midnight
instants. In Paris the local day 2012-10-28 ran from 22:00 UTC on the
27th to 23:00 UTC on the 28th. It contained two upper passages with
a lower one between them. The daily call covers only the first 24 hours.
The window call includes a passage at the start and leaves one at the
end to the next window. Its count includes records that did not fit.

If only one kind matters, `mdcNextMoonTransit` searches strictly after
the input. Pass 0 for upper or 1 for lower. Reuse its exact time for
the following event. A successful NaN means the supported time range
ended first. Both searches refine whole six-hour cells and then apply
the requested time limits. The [hour-angle sweep](accuracy.md#meridian-passages)
checks the step and the 27-hour search horizon.

## How the scanner finds short intervals

[The shared scanner](../src/core.cpp) works chronologically. Base steps
are 3 hours, 1 hour and 15 minutes. It switches to the shorter steps above
absolute latitudes 58° and 62° for the Moon, 63° and 66° for the Sun.
A bound on the change of sine of altitude permits larger skips far from
the horizon. For the Moon, base steps begin at integer multiples of
the step in engine seconds. The scanner keeps the first and last cells
whole and filters the refined times against the requested window.
This keeps the brackets the same when the caller moves a window edge.

Equal signs at both ends can hide a short excursion. A curvature bound
identifies intervals that could contain a turn through zero. The scanner
subdivides those while their width exceeds 0.0001 s. For a bracketed
crossing it uses secant steps with midpoint fallback, switching to
bisection after 12 iterations. It stops when no representable time
remains between the two ends and returns the later one. The Sun's rises, sets
and altitude crossings and `mdcMoonTransit` stop after 48 iterations at the
latest. Moonrise, moonset and the next and windowed transits have no such limit.

For a [lunar day](moon-days-and-zodiac.md) a rising bracket wholly
inside the counting period proves that its rise counts. If the new moon
or query cuts the bracket, the scanner compares the refined rise with
both limits. The last counted rise supplies the day start. This handles
even a shallow crossing where rounding can put consecutive evaluations
of the height on alternating sides of zero.

[Accuracy by latitude](accuracy.md) compares this convention with an
independent search and with published minutes.
