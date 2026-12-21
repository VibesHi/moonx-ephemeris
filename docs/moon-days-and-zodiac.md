# Lunar days and zodiac crossings

For developers building a calendar, use this page to choose between a
local moonrise count, equal longitude sectors and IAU constellations.

## Local lunar days

**Day 1 starts at the geocentric new moon**, even if no moonrise occurs
nearby. Every subsequent local moonrise starts another day. At an instant
`t`, `mdcLunarDayNumber` returns one plus the number of rises in
`(mostRecentNewMoon, t]`. A rise exactly at the reset adds nothing. The
number depends on the observer, can stay unchanged through a polar gap
and has no fixed daily duration. It follows the moonrise convention
described by Globa in the [references](references.md).

For the thirty divisions of the Moon–Sun elongation use
[`mdcTithi`](phases-and-new-moon.md) instead. These divisions are
independent of the observer and the choice of sidereal offset. Keep
the exact engine seconds for each boundary. Rounding a start to the
nearest minute can put it in the preceding day.

**For a complete calendar**, `mdcLunarDayInterval` returns the number and
the two instants that enclose the query. A day lasts from its start up to
but excluding its end. Pass the exact end back to get the next day. At
the limits of the supported time range either bound can be NaN. The
number remains available. A day can end at new moon several days after
the last moonrise. It can also last less than a second when a rise falls
just after new moon.

**For a limited search**, `mdcNextLunarDayStart` returns the earlier of the next rise and the next
new moon in `(from, from + 30 h]`, limited to supported times. When only
a new moon lies inside the window, it returns that new moon. A successful
NaN means neither event is in the window. Resume at the returned time
or, for an empty window, at the end of the window.

`mdcLunarDayBounds` gives the same number and start as the complete
interval. Its end has the same 30-hour limit as the next-start call.
An absent end therefore leaves a usable number and start.

The complete search continues at the upper limit of each empty
window. Each window excludes its start and includes its end. The
next new moon bounds the search even at a pole.

The count and next-start search use the [rise/set scanner](rise-set.md)
and the same [new-moon solver](phases-and-new-moon.md). If a rise and
reset are almost simultaneous, small position differences can reverse
their order and change the count for the rest of that lunation.

## Choosing a longitude boundary

| Desired boundary | Search |
|---|---|
| Next tropical Moon sign | `mdcNextZodiacIngress` returns the time and the multiple of 30° in radians |
| A specified apparent longitude | `mdcNextMoonLongitude` or `mdcNextSunLongitude` |
| A specified sidereal longitude | `mdcNextMoonLongitudeSidereal` or `mdcNextSunLongitudeSidereal` with model 0 Lahiri, 1 Fagan–Bradley, 2 Krishnamurti or 3 Raman |
| Next constellation sign | `mdcNextMoonZodiacConstellation` or `mdcNextSunZodiacConstellation` |
| Next tropical planet sign, either direction | `mdcNextPlanetZodiacIngress` |

Tropical longitudes run from the true equinox of date. Sidereal longitude
subtracts the true ayanamsa at the event, including its motion during the
search. The two position nutations cancel. A fixed offset added once to
the target implements a different convention.

The 13 constellation signs follow the ecliptic itself, including Ophiuchus.
`mdcZodiacConstellation` uses longitude alone. `mdcConstellation` takes
latitude too and can give a different constellation. The library removes
position nutation, rotates to the B1875 grid and uses the IAU boundary
table. `mdcZodiacConstellationStarts` returns the starts for the requested
instant. Each crossing solves against the moving start.

## Covering a civil day

Use `mdcMoonSignBounds` or `mdcSunSignBounds` when you need the entire
stay. The inputs are an engine instant, a [zodiac system and an
ayanamsa selector](api.md#astro-module). An astronomical sign uses the
body's longitude projected onto the ecliptic. A planet's position can
also be classified with `mdcZodiacPosition`. Its offset and width are
radians. Multiply each by 180/π for display in degrees. The astronomical
offset can exceed 30° in wide signs.

1. Convert two consecutive local midnights to engine seconds `a` and `b`.
   Begin at `t = a`. A skipped civil date with equal midnights has no stays.
2. While `t < b`, obtain the sign, entry and exit at `t`. On error stop
   and handle the status. Keep the original bounds for event calculations.
   For display, clip to the day, treating an unavailable side as open.
3. If the exit is missing or at or beyond `b`, stop. Otherwise require
   `exit > t` and repeat at the exact exit. The new stay owns that instant.

On 2000-01-30 UTC the Moon passes from Libra through Scorpius and into
Ophiuchus in the astronomical zodiac. A single check at each midnight
would lose Scorpius. The interval routines use six-hour Moon cells and
four-day Sun cells anchored on engine zero, then refine a crossing
to adjacent representable times in a fixed order. They compare the
query time with these refined instants to settle membership.

## Void of course within a sign

Start with the uncut Moon stay, even when it begins on a previous date.
The astro module supplies the sign in the chosen zodiac. The planets
module takes the two engine times and the selected bodies and angles.
It can also accept a complete stay supplied by the caller. Each optional
module still links independently with core.

The [library convention](conventions.md#5-planets-module-mdc_planetsh)
starts the void period at the last selected exact contact during the stay.
If there is no such contact, the result covers the entire stay and
`hasAspect` is zero. This permits a calendar to show or omit that case.
Only after computing the full result should a calendar intersect it
with a civil day.

```c
/* t is a supported engine time. The example uses tropical signs. */
int sign, hasAspect, bodyIndex, angleIndex;
double entry, exitTime, start, end;
const int bodies[] = {10, 1, 2, 4, 5, 6, 7, 8, 9};
const double pi = 3.14159265358979323846;
const double angles[] = {0, pi/3, pi/2, 2*pi/3, pi};
int status = mdcMoonSignBounds(t, MDC_ZODIAC_TROPICAL, 0,
                               &sign, &entry, &exitTime);
if (status == 0 && isfinite(entry) && isfinite(exitTime)) {
    status = mdcMoonVoidOfCourseInSign(entry, exitTime, bodies, 9,
        angles, 5, &start, &end, &hasAspect, &bodyIndex, &angleIndex);
    /* On success [start, end) is the interval. Use the indices
       only when hasAspect is one. */
}
```

Include both optional headers and `<math.h>`. A missing bound near
the time limits leaves the stay incomplete. A body with insufficient
ephemeris coverage gives status 5.

## Search and continuation

For the next tropical Moon sign the core brackets the next boundary
within 3.5 days. The arbitrary-target searches unwrap longitude around
a mean advance and bracket with angular speed limits. A secant step
outside the bracket falls back to the midpoint. The last correction is
applied before stopping at a step smaller than 0.01 s or 30 iterations.

For the most recent crossing use `mdcMostRecentMoonLongitude` for a
fixed target, `mdcMostRecentMoonLongitudeSidereal` for a moving one
or `mdcMostRecentMoonZodiacConstellation` for the previous 13-sign
boundary. These calls search strictly backward. The sign index
describes the sign entered at that crossing in ordinary time order.

For the Sun, `mdcMostRecentSunLongitude` finds the previous seasonal
or other tropical target. `mdcMostRecentSunLongitudeSidereal` includes
the motion of the chosen origin, and `mdcMostRecentSunZodiacConstellation`
finds the last moving constellation boundary. The reverse search uses
the solar rate limits. Its sign index also describes forward entry.
Check for NaN at the beginning of the supported era before resuming.

An equal target requests one revolution in the search direction.
The astro searches allow a rounding margin of 10⁻¹² rad. In the
forward core search, an extremely close crossing can round to the
input time. Resume forward searches at `when + 60` seconds and
previous crossings at `when − 60` seconds.

Planets can reverse. Their search splits the path at stations and checks
each monotone arc, including crossings during retrograde motion. See
[API details](api.md) and [accuracy near a station](accuracy.md).
