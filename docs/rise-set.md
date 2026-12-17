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

## How the scanner finds short intervals

[The shared scanner](../src/core.cpp) works chronologically. Base steps
are 3 hours, 1 hour and 15 minutes. It switches to the shorter steps above
absolute latitudes 58° and 62° for the Moon, 63° and 66° for the Sun.
A bound on the change of sine of altitude permits larger skips far from
the horizon. The last interval ends at the actual search limit.

Equal signs at both ends can hide a short excursion. A curvature bound
identifies intervals that could contain a turn through zero. The scanner
subdivides those while their width exceeds 0.0001 s. For a bracketed
crossing it uses secant steps with midpoint fallback, switching to
bisection after 12 iterations. It returns the right endpoint when no
representable interior time remains or after 48 iterations. Counting
rises for a [lunar day](moon-days-and-zodiac.md) only needs crossing
directions.

[Accuracy by latitude](accuracy.md) compares this convention with an
independent search and with published minutes.
