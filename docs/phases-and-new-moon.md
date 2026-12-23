# Phases, illumination and the new moon

For calendar and display developers, this page distinguishes a phase event,
a phase label, the fraction of the Moon that is lit and the time since new moon.

## 1. Phase events

Let `E = (λMoon − λSun) mod 2π`, using the apparent geocentric ecliptic
longitudes at the same instant. Both include light time. Their common
position nutation cancels, so [the implementation](../src/core.cpp)
subtracts the mean-equinox longitudes before rounding. The events follow
the [USNO definition](https://aa.usno.navy.mil/faq/moon_phases).

| Kind | E | Name | Octant beginning here |
|---:|---:|---|---:|
| 0 | 0° | New moon | 0 |
| 1 | 90° | First quarter | 2 |
| 2 | 180° | Full moon | 4 |
| 3 | 270° | Last quarter | 6 |

`mdcNextPhaseAfter` finds the first event strictly after its input.
`mdcPhasesInRange` returns events inside the open interval `(t0, t1)`.
If `capacity > 0` and the buffer fills, set `t0` to the last returned time
plus 60 seconds. Continue only if `t0 < t1`.
Location affects how an instant is displayed on a calendar.

## 2. How the search stops

The seed grid has a period of 29.53058812 days and a new-moon anchor at
engine second 454416. These are search constants. The actual events solve
the longitude equation. Quarter seeds are spaced by one fourth of the
period and odd octant seeds are offset by another eighth.

For each candidate the solver reduces the angular error to the nearest
turn and divides it by an angular speed. It starts with the mean speed
and uses the most recent positive secant slope when available. It applies
the correction, stopping when its magnitude falls below **0.01 s** or
after 12 iterations. The forward searches check at most 16 candidate
slots per grid. A numerical stopping condition gives no bound on the
physical event time. See [measured accuracy](accuracy.md).

## 3. Age and the reset

`mdcMostRecentNewMoon` includes a new moon at its input time. It forms the seed
from an integer lunation index and checks neighbouring lunations when
needed. `mdcMoonAge` is `(t − mostRecentNewMoon) / 86400` days. At a returned
new moon the age is zero. Crossing the reset changes the age by almost
a complete lunation, so avoid rounding the input before looking up age.
[Local lunar days](moon-days-and-zodiac.md) use the same reset.

## 4. Eight sectors

`mdcPhaseOctant` takes the integer part of `E / 45°`. If the division
rounds up to 8, the function caps the result at 7. The half-open sectors,
in order, are new, waxing crescent, first quarter, waxing gibbous, full,
waning gibbous, last quarter and waning crescent. These are intervals
beginning at the boundaries. Even boundaries in `mdcNextOctantAfter` come
from the quarter search. Odd boundaries solve `45° + 90° k`. The function
returns the earlier candidate and the sector entered. Use the returned
sector at the event itself because floating-point evaluation can place
the angle on either side. Resume at `when + 60` only if that start time
is finite and within the supported input range.

## 5. USNO's day names

USNO's one-day service names each civil day. The name comes from the lit percent of the disc at
local noon, rounded to a whole number, and the side of the cycle. `mdcPhaseUsno` applies that rule to
the instant it is given: 0 is new, 100 full, 50 a quarter, below 50 a crescent and above 50 a
gibbous, waxing while `E < π`. It returns the percent and the name as one of the eight values of
`mdcPhaseOctant`. The caller supplies the instant, local noon of the civil day in the time zone the
calendar uses, in engine seconds.

The name belongs to a day, so it differs from a phase event and from the 45° sectors in four ways.

- A day is named after a quarter only when its rounded percent is exactly 50. Most quarters fall on
  days named a crescent or a gibbous, and the days named a quarter are rarer than the quarter events.
- A full or new moon can have two days of its name, when noon on both sides of the event rounds to
  100 or to 0, or none, when neither does.
- The name changes with the time zone, because it depends on which instant is local noon.
- A name can disagree with `mdcPhaseOctant` at the same instant, because the octant uses the
  elongation and the name uses the percent.

The counts for 1950–2050 are in [accuracy.md](accuracy.md#us-naval-observatory), with the comparison
against USNO's answers. For the phase name of a calendar day, use the next section: this
rule leaves most days with a quarter without its name.

## 6. The phase of a day

`mdcDayPhase` names a whole day. It searches for the first phase at or after the start of the day,
or for the first sector boundary in the astrological system. If that instant comes before the end
of the day, the day takes its name. Otherwise the day lies entirely in the part of the cycle
before it, and takes that name.

The time of a phase does not depend on where the search began. The search starts one
representable number before the day, so that it includes a phase at midnight itself. The next
day starts from the same number, so each phase falls in exactly one day, whether the
day has 23, 24 or 25 hours.

[Choosing a phase name](choosing-a-phase.md) shows the two systems side by side and says which to use where.

## 7. Tithis

A tithi is a unit of the Indian lunar calendar: the time in which the Moon gains 12° on the Sun.
There are thirty from one new moon to the next. Tithi 1 begins at the new moon and tithi 16 at the
full moon. `mdcTithi` returns the number of the tithi that contains an instant, and the times it
starts and ends. It uses the same apparent elongation as the phases.
[Printed tithi ends](accuracy.md#indian-astronomical-ephemeris) of the Indian Astronomical Ephemeris
usually agree with it to a few seconds.

The end of one tithi and the start of the next are exactly the same number. To walk through tithis,
pass the returned end to the next call, without rounding it. The times that the phase calls return
for a new or full moon also start tithis 1 and 16 exactly.

A tithi is the same everywhere on the Earth. For a day that changes at the local moonrise, use
[lunar days](moon-days-and-zodiac.md#local-lunar-days).

## 8. Any Moon–Sun angle

`mdcNextMoonElongation` and `mdcMostRecentMoonElongation` find when `E` reaches an angle of the
caller's choice, for a calendar with its own divisions of the month. They use the solver of the
phases. The seed is the mean time of the target in one lunation, and the result depends on that
lunation and the target alone. That is why every start, and both directions, give the same number.

To map a whole cycle, treat its two ends apart. 0° is the new moon that begins the cycle, which a search
from there does not find again. 360° is the next new moon. Search from the beginning for that one and for
every angle between:

```c
double start, end, when[360];
mdcMostRecentNewMoon(t, &start);
mdcNextMoonElongation(start, 0.0, &end);          /* 360 degrees: the next new moon */
when[0] = start;                                  /* 0 degrees: no search */
for (int d = 1; d < 360; ++d)
    mdcNextMoonElongation(start, d * (pi / 180), &when[d]);
```

A search for 0 from `start` gives `end`, because the angle at `start` already equals the target. For
the same reason treat an angle less than 10⁻⁹ rad from either end as that end. `start` can lie before
the supported times and `end` after them, so check both before passing them on.

## 9. Display quantities

`mdcPhaseInfo` returns `E / 2π` and the illuminated fraction. For the latter,
let ψ be the angular separation, D the lunar distance and R the solar
distance in the same units. The phase geometry uses
`cos ψ = cos βMoon cos E`, approximating solar latitude as zero.

```text
i   = atan2(R sin ψ, D − R cos ψ)
lit = (1 + cos i) / 2
```

`mdcMoonPhaseAngle` gives the physical phase angle φ in radians for a
geocentric observer. It follows [Horizons quantity 43](references.md).
At the Moon, one ray points to the apparent Sun at reflection. The other
points back to Earth at reception along the astrometric line of sight.
This second ray is why recovering i from the lit fraction gives a
different angle. A full moon on the calendar can have φ greater than
zero because the Moon can pass north or south of the shadow.

The calculation starts with the fitted apparent positions on the mean
ecliptic of date. It estimates velocities by differencing the Cartesian
positions over ±0.01 TT day, clipping the stencil at the supported limits.
For the solar ray it adds the Moon's geocentric velocity divided by the
speed of light to the unit Moon-to-Sun direction. To undo aberration on
the observer leg, it uses the Sun's geocentric velocity as an estimate
of the negative of Earth's barycentric velocity. It reverses the resulting
lunar ray and takes the angle using the cross and dot products. The
[accuracy comparison](accuracy.md#physical-lunar-phase-angle) checks this
first-order approximation against both light-time legs solved separately.

`mdcElongation` returns E. `mdcElongationPrecise` returns ψ on the waxing
side and 2π − ψ when E > π. Near conjunction or opposition, the Moon's
latitude can keep ψ away from 0 or π. Use E for timing phase events.

`mdcEarthshine` is the complement of the illuminated fraction. It
approximates Earth's lit fraction seen from the Moon. The Sun's finite
distance limits this approximation. Actual brightness also depends on
reflectance and viewing conditions.

See [Sun](sun-position.md), [Moon](moon-position.md) and the
[fit generator](../tools/sunmoon/README.md) for the inputs to these calculations.
