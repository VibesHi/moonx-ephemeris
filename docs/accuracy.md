# Measured accuracy

For readers choosing an observable or checking a calendar, this page separates
three questions. How well does the library reproduce a reference sky at the
same instant? How closely does it match published tables? How much does the
clock matter?

For example, quarter phases (RMS / worst):
- **against JPL DE441 at equal Terrestrial Time (TT)**, all 247,371 over
  the full interval: 0.282 / 1.847 s;
- **against USNO's printed UT minutes**, all 19,839 over 1700–2100:
  25.17 / 113.63 s. DE441 itself, on the same clock, gives 25.15 / 113.65 s
  against the same tables: the difference is the minute rounding and the
  clock, not the sky.

The event and almanac tables below give the populations, extremes and
reasons. Neither figure is a guarantee for a particular civil date.

## Reading the results

- Each pair is **RMS / largest absolute difference**. N counts comparisons,
  including outliers unless a row explicitly identifies a subset. Angular
  differences use the shortest arc. Longitude and right-ascension differences
  are coordinate differences, not multiplied by cos(latitude) or
  cos(declination). ″ means arcseconds, pp percentage points.
  Times are seconds. Samples establish observed errors, not bounds.
- **Full** means the supported interval, about −2000…3000, with astronomical
  year numbers. The [exact limits](#limits) matter near the endpoints.
  The five small bodies use JPL's 1600–2500 integration span throughout.
- **DE** means JPL DE441 evaluated independently with IAU SOFA. At reception
  TT, convert to TDB (Barycentric Dynamical Time, the time scale of DE441), recover Earth from the Earth–Moon barycentre and Moon,
  iterate light time, apply aberration and rotate into IAU 2006/2000A of date.
  Planet comparisons retain solar deflection through the disc unless stated.
  The Moon's direction is apparent and its range geometric at reception.
  Other ranges are retarded. These tests measure agreement with the fitted
  reference, including interpolation between training dates.
- **Horizons** means the service's own output. Its frame of date and local
  observer reduction differ from the DE calculation. [References](references.md)
  identifies the publications and [time and coordinates](time-and-coordinates.md)
  explains why TT, UT1 and UTC matter.

## Positions

Full interval, six-hour grid including both endpoints against DE. The solar
latitude is an internal coordinate. Mars through Pluto use system barycentres.
Chiron uses a two-day grid within its integration span. Its reference uses
eight-point interpolation of JPL Horizons astrometric directions and ranges
converted to barycentric emission positions, then the DE observer and SOFA
reduction. This checks the representation of the same orbit.

| Body | N per coordinate | Longitude ″ | Latitude ″ | Distance km |
|---|---:|---:|---:|---:|
| Sun | 7,305,001 | 0.01097 / 0.05573 | 0.00394 / 0.02052 | 4.86 / 27.94 |
| Moon | 7,305,001 | 0.1453 / 1.0973 | 0.0691 / 0.5409 | 0.187 / 1.134 |
| Mercury | 7,305,001 | 0.02968 / 0.3190 | 0.00812 / 0.1001 | 20.0 / 147.6 |
| Venus | 7,305,001 | 0.03894 / 0.5259 | 0.00751 / 0.0891 | 12.4 / 71.7 |
| Mars | 7,305,001 | 0.02394 / 0.3496 | 0.00353 / 0.0483 | 18.3 / 119.1 |
| Jupiter | 7,305,001 | 0.01626 / 0.0974 | 0.00150 / 0.0074 | 58.9 / 297.4 |
| Saturn | 7,305,001 | 0.00830 / 0.0691 | 0.00147 / 0.0075 | 62.7 / 436.1 |
| Uranus | 7,305,001 | 0.00499 / 0.0201 | 0.00077 / 0.0034 | 98.1 / 403.3 |
| Neptune | 7,305,001 | 0.00363 / 0.0124 | 0.00097 / 0.0039 | 119.4 / 357.8 |
| Pluto | 7,305,001 | 0.00202 / 0.0127 | 0.00086 / 0.0055 | 63.5 / 335.7 |
| Chiron | 164,359 | 0.00123 / 0.00961 | 0.00024 / 0.00198 | 10.2 / 70.3 |

On the same six-hour DE grid the Moon's right ascension differs by
0.147 / 1.144″ and declination by 0.078 / 0.677″ (N = 7,305,001 each).

For display and search planning, these are **output ranges**, separate
from the DE errors above. They use 43,830,001 hourly samples across the
full input interval and 43,830,000 consecutive longitude differences.
The extrema describe that grid only.

| Library output | Moon | Sun |
|---|---:|---:|
| Range, km | 356,353–406,720 | 146,870,479–152,325,283 |
| Latitude, degrees | −5.306 to +5.306 | −0.000704 to +0.000703 |
| Geocentric semidiameter, ″ | 881.11–1,005.65 | 942.06–977.04 |
| Hourly motion, degrees per day | 11.757–15.402 | 0.9502–1.0227 |

### Solar equatorial coordinates

`mdcSunEquatorial` is compared at the Earth's centre every 755 TT hours across the supported era.
The first reference is DE441 with SOFA, on the IAU 2006 axes of date that the library uses. The
second is Horizons, quantities 2 and 20. Horizons measures right ascension and declination from the
older IAU 1976/1980 equator and equinox of date. The difference between the two sets of axes grows
to a few arcseconds far from the present, and it makes up nearly all of the second column. The
range is the retarded distance. Pairs are RMS / worst.

| Coordinate | N | DE441 and SOFA | Horizons |
|---|---:|---:|---:|
| Right ascension ″ | 58,053 | 0.0110 / 0.0533 | 2.6424 / 3.8297 |
| Declination ″ | 58,053 | 0.0049 / 0.0275 | 0.8659 / 2.4773 |
| Range km | 58,053 | 4.8607 / 24.2350 | 4.8607 / 24.2350 |

### Local pointing and appearance

The daily DE grid rotates among five sea-level sites at (longitude, latitude)
in degrees (30, 50), (151, −34), (−78, −0.2), (76, 20) and (−48, −20).
Both calculations use identical TT and UT1. The reference subtracts a WGS84
station vector and uses SOFA apparent sidereal rotation. The direct Horizons
grid samples the same sites at two cadences across the full interval and
aligns both clocks. Its airless apparent directions include a different
rotation and observer model. Azimuth becomes ill-conditioned near the zenith
and nadir, so angular separation is the better measure of pointing.

| Quantity | Reference and era | N | RMS / worst |
|---|---|---:|---:|
| Moon altitude ″ | DE full | 1,826,251 | 0.119 / 1.068 |
| Moon azimuth ″ | DE full | 1,826,251 | 0.490 / 434.3 |
| Moon sky separation ″ | DE full | 1,826,251 | 0.161 / 1.123 |
| Sun altitude ″ | DE full | 1,826,251 | 0.00875 / 0.0540 |
| Sun azimuth ″ | DE full | 1,826,251 | 0.0317 / 13.20 |
| Sun sky separation ″ | DE full | 1,826,251 | 0.0117 / 0.0562 |
| Moon sky separation ″ | Horizons Q4 full | 151,887 | 11.52 / 66.05 |
| Sun sky separation ″ | Horizons Q4 full | 151,887 | 11.54 / 64.57 |
| Moon sky separation ″ | Q4, 1900–2100 subset | 6,106 | 0.301 / 1.016 |
| Sun sky separation ″ | Q4, 1900–2100 subset | 6,106 | 0.258 / 0.809 |
| Lunar elongation in longitude ″ | DE full | 1,826,251 | 0.146 / 1.086 |
| Phase fraction, turns | DE full | 1,826,251 | 1.13×10⁻⁷ / 8.38×10⁻⁷ |
| Directed angular separation ″ | DE full | 1,826,251 | 0.195 / 2.364 |
| Moon illuminated fraction, pp | DE phase triangle, full | 1,826,251 | 0.000026 / 0.000184 |
| Moon illuminated fraction, pp | Horizons Q10 full | 69,980 | 0.00168 / 0.00254 |
| Earth illuminated fraction, pp | Horizons Q10 from Moon, full | 69,980 | 0.0797 / 0.1375 |
| Moon semidiameter ″ | DE reception range, full | 1,826,251 | 0.000462 / 0.00290 |
| Sun semidiameter ″ | DE retarded range, full | 1,826,251 | 0.000031 / 0.000185 |
| Moon semidiameter ″ | Horizons Q13 / 2, full | 69,980 | 0.0655 / 0.0986 |
| Sun semidiameter ″ | Horizons Q13 / 2, full | 69,980 | 0.000148 / 0.000408 |
| Bright limb angle ° | DE pre-parallax tangent, full | 1,826,251 | 0.000267 / 0.115 |
| Bright limb angle ° | DE topocentric tangent, full | 1,826,251 | 3.19 / 179.34 |

As a control, the independent DE station calculation itself differs from
Horizons Q4 across the same 151,887 site-times by 11.52 / 65.92″ for the
Moon and 11.54 / 64.57″ for the Sun. The modern subset illustrates the
effect of comparing frames over a shorter span.

The phase triangle uses the apparent directions and the stated distances.
The library neglects solar latitude in this triangle. Horizons evaluates
illumination from the requested viewpoint. Swapping the observer and target
at finite solar distance does not give exactly complementary phases. Bright
limb uses **pre-parallax** directions. The topocentric comparison shows
the size of that choice, especially near alignment.

### Parallactic angle and geographic subpoints

The daily DE441 grid and the Horizons site-times above cover the full
interval. For each airless topocentric Moon direction, SOFA `iauAe2hd`
recovers hour angle and declination and `iauHd2pa` gives the angle from
celestial north to the zenith. Differences are wrapped across ±π.
The two caps use reference altitude. Both stay in the overall result.

For each DE441 centre, the reference minimizes Cartesian distance to
the WGS84 ellipsoid by solving for a Lagrange multiplier. The surface
normal gives geodetic coordinates. Normal separation measures the angle
between those normals. The last two rows check internal consistency by
calling the horizontal functions at the returned sites.

| Comparison | N | RMS / worst ″ |
|---|---:|---:|
| Parallactic angle, DE441 | 1,826,251 | 0.4809 / 434.4011 |
| Within 2° of zenith | 787 | 10.3809 / 127.9259 |
| Within 2° of nadir | 836 | 17.0845 / 434.4011 |
| Outside both caps | 1,824,628 | 0.2265 / 11.8695 |
| Parallactic angle, Horizons Q4 | 151,887 | 25.212 / 4,655.834 |
| Q4 within 2° of zenith | 111 | 362.506 / 1,709.617 |
| Q4 within 2° of nadir | 102 | 594.600 / 4,655.834 |
| Q4 outside both caps | 151,674 | 17.396 / 927.529 |
| Q4, 1900–2100 subset | 6,106 | 0.852 / 37.375 |
| Sublunar longitude | 1,826,251 | 0.1472 / 1.1371 |
| Sublunar latitude | 1,826,251 | 0.0781 / 0.6549 |
| Sublunar normal separation | 1,826,251 | 0.1606 / 1.1094 |
| Subsolar longitude | 1,826,251 | 0.0111 / 0.0586 |
| Subsolar latitude | 1,826,251 | 0.0049 / 0.0334 |
| Subsolar normal separation | 1,826,251 | 0.0117 / 0.0562 |
| Moon at returned point vs zenith | 1,826,251 | 1.26×10⁻⁷ / 3.82×10⁻⁷ |
| Sun at returned point vs zenith | 1,826,251 | 1.24×10⁻⁷ / 3.75×10⁻⁷ |

No angle was undefined among the 1,826,251 DE441 or 151,887 Horizons
site-times. The separate check at every returned lunar subpoint gave
NaN for all 1,826,251 angles, as required at zenith.

The parallactic angle says which way is up at the Moon. Close to the zenith or the nadir a tiny
change in the Moon's direction turns it a long way, so the worst cases of both comparisons are
there. Far from the present Horizons also places the horizon differently from the DE441
calculation, as the [pointing table](#local-pointing-and-appearance) shows. In 1900–2100 the two
agree much better.

### Physical lunar phase angle

`mdcMoonPhaseAngle` approximates [Horizons quantity 43](references.md)
for Earth centre at reception. The [four TT tables](../tools/accuracy/inputs/phase.tsv)
cover 2,001 equally spaced epochs from JD 990546.5 to 2816794.5, daily
samples from 2024-01-01 to 2030-12-31, and five-minute samples from
midnight to midnight on 2024-04-08 and 2025-03-14. The pooled result
counts all rows, including repeated midnights. The printed resolution
of both angles is 0.0001° (0.36″).

The [reference calculation](../tools/accuracy/src/phase_angle.cpp) converts
TT to TDB, holds the Earth at reception, solves for lunar reflection
and then solar emission using barycentric DE441 positions. It applies
SOFA `iauAb` with the Moon's barycentric velocity at reflection to the
solar ray. The Earth leg is astrometric. The uncorrected comparison
omits that aberration. Quantity 24 includes stellar aberration on the
observer leg. Inverting the lit fraction and retaining solar latitude
in the apparent triangle are two further controls.

After checking that reference against the printed φ, the daily comparison
samples every 86,400 engine seconds across the entire supported interval,
including both limits. Alignment and quadrature subsets use the DE441
angle. Distance subsets use the simultaneous geometric lunar range.
Mean is the first value minus its reference.

| Comparison | N | Mean ″ | RMS / worst ″ |
|---|---:|---:|---:|
| DE441 calculation vs Q43 | 5,136 | −0.00122 | 0.10458 / 0.18000 |
| Two uncorrected rays vs Q43 | 5,136 | −1.13558 | 19.90921 / 21.62384 |
| Physical angle vs Q43 | 5,136 | −0.00399 | 0.18357 / 0.68647 |
| Broad grid vs Q43 | 2,001 | +0.00636 | 0.18186 / 0.68647 |
| 2024–2030 daily vs Q43 | 2,557 | +0.00060 | 0.16810 / 0.65880 |
| 2024 solar eclipse vs Q43 | 289 | −0.16432 | 0.31851 / 0.49721 |
| 2025 lunar eclipse vs Q43 | 289 | +0.04405 | 0.13580 / 0.27410 |
| Physical angle vs Q24 | 5,136 | +0.07416 | 14.45264 / 20.98157 |
| Q24 minus Q43 | 5,136 | −0.07815 | 14.44356 / 20.88000 |
| Inverted lit fraction vs Q43 | 5,136 | −0.13138 | 13.93435 / 20.18021 |
| Apparent triangle with both latitudes vs Q43 | 5,136 | −0.07667 | 13.93373 / 20.18188 |
| Physical angle vs DE441 daily | 1,826,251 | +0.00334 | 0.15501 / 1.17083 |
| Within 1° of 0 or π | 2,008 | −0.00223 | 0.14311 / 0.65186 |
| Within 1° of π/2 | 20,914 | +0.01112 | 0.13788 / 0.57609 |
| Range under 360,000 km | 73,557 | −0.00642 | 0.22735 / 1.17083 |
| Range over 405,000 km | 121,679 | −0.00336 | 0.13568 / 0.61167 |
| Both supported limits | 2 | −0.22827 | 0.26064 / 0.35408 |

On the same 5,136 rows the existing lit fraction differed from Horizons
quantity 10 by 0.001591 / 0.002507 percentage points RMS / worst.

#### Velocity sampling

The [approximation](phases-and-new-moon.md#9-display-quantities) uses
a velocity on each leg. Varying the TT half-step at 50,001 evenly
spaced TT epochs over the full interval gives the changes below. The
stencil is clipped at both limits. These are differences from the
0.01-day choice.

| TT half-step | N | RMS / worst ″ vs 0.01 d |
|---|---:|---:|
| 0.001 d | 50,001 | 1.38×10⁻⁵ / 2.30×10⁻³ |
| 0.005 d | 50,001 | 7.63×10⁻⁶ / 1.28×10⁻³ |
| 0.02 d | 50,001 | 1.53×10⁻⁵ / 2.56×10⁻³ |

## Phase and longitude events

All crossings in the full interval, compared at TT with independent DE
roots. Seasons are a subset of the tropical Sun crossings. Sidereal roots
subtract the moving Lahiri origin. Constellation roots use IAU boundary
segments on the B1875 grid rotated with SOFA. They follow the ecliptic
point at the body's longitude. The last two columns are in seconds.

| Event | N | RMS | Worst |
|---|---:|---:|---:|
| New, first quarter, full and last quarter | 247,371 | 0.282 | 1.847 |
| All eight octant boundaries | 494,741 | 0.284 | 1.847 |
| Intermediate 45° + 90° k boundaries | 247,370 | 0.287 | 1.569 |
| Moon–Sun angles, every multiple of 0.1° | 509,457 | 0.283 | 1.698 |
| Most recent new moon, queried one day later | 61,843 | 0.302 | 1.847 |
| Age in elapsed seconds at that query | 61,843 | 0.302 | 1.847 |
| Equinoxes and solstices | 20,001 | 0.27 | 1.305 |
| Tropical Sun sign changes | 60,001 | 0.27 | 1.305 |
| Tropical Moon sign changes | 802,112 | 0.26 | 1.632 |
| Sidereal Sun sign changes | 59,999 | 0.266 | 1.299 |
| Sidereal Moon sign changes | 802,110 | 0.262 | 1.701 |
| Sun, 13 constellation signs | 64,999 | 0.27 | 1.310 |
| Moon, 13 constellation signs | 868,954 | 0.26 | 1.698 |

On the full daily DE sample, 2 of 1,826,251 instantaneous octant labels
differed (0/1 error RMS 0.00105, worst 1). The Moon–Sun angles are taken in
turn, 43.7° apart, through the supported times. In all 1,018,906 checks from
later starts the previous search returned the same time as the next one (RMS
and worst 0 s). At all 61,843 returned new
moons the inclusive backward lookup returned the same time (RMS and worst
0 s). Age is discontinuous at the reset. A query between two estimates
of new moon can differ by a whole lunation.

### Perigee and apogee

All perigees and apogees in the full interval. The reference finds the zeros of the range rate from the
DE441 position and velocity of the Moon and returns the same events in the same order. Times are
compared at TT.

| Event | N | Time s | Distance km |
|---|---:|---:|---:|
| Perigee | 66,277 | 9.22 / 52.64 | 0.194 / 0.805 |
| Apogee | 66,278 | 8.54 / 42.64 | 0.163 / 0.611 |

The time is less certain than the time of a phase, and the distance is not. Near its extreme the
distance is flat: it changes by 0.38 to 1.79 km in the hour around a perigee, 0.54 to 1.16 km around an
apogee, and by about a centimetre in ten seconds. The time is where the rate of the distance is
zero, so a slow error of a few hundred metres in the fitted distance moves it by seconds.

The library takes the rate from the distances five minutes before and after. On every 13th event this
alone moves the time by 0.018 / 0.057 s (N = 10,196). In 265,110 checks, from the following event and from
a day after each event, the previous search returned the time, the kind and the distance of the next one.
Neighbouring events are 11.71 to 16.10 days apart and always alternate. Perigees lie at 356,353 to
370,408 km and apogees at 404,040 to 406,720 km.

### Zodiac position

`mdcZodiacPosition` is given 5,001 longitudes, one per 365.25 days from the lower to the upper
limit. They are DE441 longitudes of the Sun, the Moon and the planets Mercury to Pluto in turn. The
reference finds the sign of the same longitude on its own. The start of the zodiac comes from SOFA.
For the astronomical system the sign comes from the bands of Roman's catalogue VI/42 on the sky of
B1875, and its edges are found by bisection. The library's constellation data come from the same
catalogue, so this row checks the rotation and the lookup, not Delporte's boundaries. Pairs are
RMS / worst where the signs match. A displayed zero can result from rounding.

| System | N | Different signs | Offset ″ | Width ″ |
|---|---:|---:|---:|---:|
| Tropical | 5,001 | 0 | 0.000000 / 0.000000 | 5.13×10⁻¹⁰ / 3.11×10⁻⁹ |
| Lahiri | 5,001 | 0 | 0.000585 / 0.002217 | 5.22×10⁻¹⁰ / 3.12×10⁻⁹ |
| Fagan–Bradley | 5,001 | 0 | 0.000585 / 0.002217 | 4.63×10⁻¹⁰ / 3.10×10⁻⁹ |
| Krishnamurti | 5,001 | 0 | 0.000585 / 0.002217 | 5.21×10⁻¹⁰ / 3.14×10⁻⁹ |
| Raman | 5,001 | 0 | 0.000585 / 0.002217 | 5.13×10⁻¹⁰ / 3.11×10⁻⁹ |
| Astronomical | 5,001 | 0 | 0.000585 / 0.002217 | 1.26×10⁻⁹ / 3.41×10⁻⁹ |

### Complete sign intervals

| System | Moon exits | Moon s | Sun exits | Sun s |
|---|---:|---:|---:|---:|
| Tropical | 16,043 | 0.2456 / 1.2308 | 1,200 | 0.2610 / 0.9362 |
| Lahiri | 16,044 | 0.2456 / 1.1359 | 1,200 | 0.2667 / 1.0585 |
| Fagan–Bradley | 16,044 | 0.2456 / 1.1587 | 1,200 | 0.2657 / 1.0277 |
| Krishnamurti | 16,044 | 0.2456 / 1.1331 | 1,200 | 0.2669 / 1.0619 |
| Raman | 16,043 | 0.2455 / 1.0949 | 1,200 | 0.2676 / 1.0963 |
| Astronomical | 17,381 | 0.2479 / 1.1952 | 1,300 | 0.2695 / 0.9949 |

For each system the [independent scan](../tools/accuracy/src/sign_intervals.cpp)
covers one Julian year beginning 70 years into each of the 50 Julian
centuries and a continuous span from 2000-01-01 to 2050-01-01 TT. It
samples DE441 positions every six hours for the Moon and four days for
the Sun. Each membership change is bisected to a bracket narrower than
0.001 s. Times above are library minus reference in TT, RMS / worst.
No missing or extra entry was found. Every exit agreed with the next
entry exactly, and the two neighboring engine times belonged to
different signs.

For astronomical signs, the older forward searches were also started
60 seconds before each refined exit. Lookup at the estimated crossing
still gave the prior sign in 8,654 of 17,381 Moon cases and 636 of
1,300 Sun cases. The time differences were 0.0000081 / 0.0000610 s
and 0.0000078 / 0.0000458 s respectively. Use the sign returned by the
search for a finite event. Reuse an exact interval exit for the new stay.

### Previous Sun crossings

For every forward Sun sign crossing across the supported era, search
backward from one day later, clipped to the supported end. Match the
target, date and direction of entry before measuring times in TT. For
the tropical and constellation rows reuse the independent DE441 and
B1875 roots above. For sidereal signs use independent apparent solar
longitude, removing common nutation and a moving mean offset. Lahiri
uses SOFA general precession. [The other offsets](../tools/accuracy/src/offset_reference.h)
use the printed annual rows, the documented Raman 1932 resolution,
SOFA calendar conversion and the specified extensions. All pairs
are RMS / worst in seconds. No matching crossing was missed.

| Boundary | N | Previous vs DE441 s | Previous vs next s |
|---|---:|---:|---:|
| Tropical | 60,001 | 0.2659 / 1.3046 | 0.0000111 / 0.0000763 |
| Lahiri | 59,999 | 0.2658 / 1.2994 | 0.0000118 / 0.0000805 |
| Fagan–Bradley | 59,999 | 0.2658 / 1.3054 | 0.0000118 / 0.0001006 |
| Krishnamurti | 59,999 | 0.2658 / 1.2979 | 0.0000118 / 0.0000805 |
| Raman | 59,999 | 0.2659 / 1.2679 | 0.0000118 / 0.0000805 |
| Constellation | 64,999 | 0.2682 / 1.3096 | 0.0000112 / 0.0000763 |

Against the same independent roots the forward differences were
0.2658 / 1.3054 s for Fagan–Bradley, 0.2658 / 1.2979 s for
Krishnamurti and 0.2659 / 1.2679 s for Raman.
The test suite also starts a previous search ten days after each of the 1,604 equinoxes and
solstices that USNO prints for 1700–2100. Each result is within 0.01 s of the next search's, so the
[comparison with USNO](#us-naval-observatory) holds for both directions.

### Fagan–Bradley Moon crossings

Use the same full-interval search as for the Sun. For each successive
30° crossing compare the forward and backward results with the root
of the DE441 lunar longitude minus common nutation and the independently
interpolated mean offset. Refine in TT and verify the angular residual
divided by the relative rate is less than 0.001 s.

| Direction | N | RMS / worst s |
|---|---:|---:|
| Next vs DE441 | 802,110 | 0.2615 / 1.7084 |
| Previous vs DE441 | 802,110 | 0.2615 / 1.7084 |
| Previous vs next | 802,110 | 0.0000117 / 0.0000805 |

### Most recent Moon crossings

Walk every sign change from 1900 through 2100. From one hour after
each forward crossing, search backward for the same boundary. The first
pair measures the time difference between these two searches. The second
compares Horizons' geocentric apparent lunar longitude (quantity 31)
with the target at the backward root, including the moving offset or
constellation boundary. Interpolate six neighbouring three-hour TT
samples after unwrapping longitude. The angular comparison includes
frame differences and checks the Moon against an independent direction.

| Boundary | N | Round trip s | Horizons longitude ″ |
|---|---:|---:|---:|
| Tropical | 32,244 | 0.000000295 / 0.000001907 | 0.1625 / 0.8128 |
| Lahiri | 32,244 | 0.000000292 / 0.000001431 | 0.1625 / 0.7905 |
| Fagan–Bradley | 32,244 | 0.000000294 / 0.000002623 | 0.1625 / 0.7978 |
| Krishnamurti | 32,244 | 0.000000293 / 0.000001907 | 0.1625 / 0.7897 |
| Raman | 32,245 | 0.000000293 / 0.000002861 | 0.1625 / 0.7763 |
| Constellation | 34,931 | 0.000000294 / 0.000001907 | 0.1623 / 0.8126 |

## Local events and lunar days

Reference times use DE, common TT and UT1 and the library's [upper-limb
definitions](rise-set.md), including spherical lunar parallax and geometric
lunar range. The independent search checks extrema between grid points.
The table samples one rotating seven-day window per Julian year across
the full interval, with changing longitude, 665,000 site-days in total.
Each cell gives **N · RMS / worst seconds** for the first event of that
direction. All four daily presence decisions agreed (N = 2,660,000,
0/1 RMS and worst 0). A second event of the same kind is outside this API.

| Latitudes sampled | Sunrise | Sunset | Moonrise | Moonset |
|---|---:|---:|---:|---:|
| 0°, ±35°, ±55° | 174,933 · 0.00083 / 0.0052 | 174,928 · 0.00083 / 0.0052 | 169,083 · 0.0122 / 0.092 | 169,062 · 0.0122 / 0.099 |
| ±60°, ±64° | 139,868 · 0.00116 / 0.0066 | 139,870 · 0.00116 / 0.0068 | 129,784 · 0.0228 / 1.618 | 129,808 · 0.0228 / 1.619 |
| ±66°, ±68° | 121,866 · 0.00551 / 1.598 | 121,865 · 0.00551 / 1.596 | 110,763 · 0.0453 / 9.003 | 110,764 · 0.0453 / 9.009 |
| ±70°, ±78°, ±85° | 81,873 · 0.00487 / 0.303 | 81,864 · 0.00487 / 0.303 | 80,128 · 0.0764 / 5.641 | 80,130 · 0.0770 / 5.611 |

Near tangency a small altitude error can change the time substantially
or remove a crossing. Real refraction and terrain are outside this test.

| Search at the same sites, full era | Next moonrise, N · RMS / worst s | Next lunar day, N · RMS / worst s |
|---|---:|---:|
| 0°, ±35°, ±55° | 175,000 · 0.0122 / 0.092 | 175,000 · 0.0381 / 1.265 |
| ±60°, ±64° | 134,763 · 0.0235 / 1.618 | 134,915 · 0.0444 / 1.618 |
| ±66°, ±68° | 116,082 · 0.0462 / 9.003 | 116,854 · 0.0639 / 9.003 |
| ±70°, ±78°, ±85° | 86,663 · 0.0818 / 5.641 | 90,887 · 0.1075 / 5.641 |

Of 95,000 day numbers sampled at the midpoint of each week, one differed from the
DE count (RMS 0.00324 day, worst 1 day). The DE rise followed the reset
by 0.254 s. The library put it 0.029 s before the reset. This reverses
whether the rise counts. Day 1 always starts at new moon, including
during a stretch with no moonrise.

For complete lunar days, add both poles to those 19 latitudes. At the
midpoint of each of the 5,000 weeks, merge the independent DE441
moonrises and new moons on either side of the query. Compare the
number and both endpoints with `mdcLunarDayInterval`. One start
preceded the lower time limit and was absent in both calculations.
The single count discrepancy is the rise and reset reversal above.

| Complete day vs DE441 | N | RMS / worst |
|---|---:|---:|
| Number, days | 105,000 | 0.00309 / 1.00000 |
| Start, s | 104,999 | 0.13487 / 3.16733 |
| End, s | 105,000 | 0.13704 / 4.05782 |

A separate stress test uses 136 year and longitude combinations over
−2000…2999, 17 latitudes and queries around rises, resets and the end
of the 30 h window. Against DE with the same spherical convention, 40 of
2,269,266 day numbers differed (0.00420 / 1 day). Next-rise and next-start
selection each differed on 6 of 2,316,982 queries (0/1 RMS 0.00161,
worst 1). In 12,146 windows containing a reset without a preceding rise,
every next-start query found the reset (0/1 RMS and worst 0).

A separate continuous DE sweep at 45° N, 0° longitude covers all supported
events for which the query lead also fits. Queries start two hours before
each event or, for close successive day starts, halfway between them.
For the complete-day row, start at the first new moon shared by the
reference lists and follow each returned end to the upper limit.
Match the ordered boundaries within 60 seconds and restart the
reference count at each new moon. All 1,826,212 matched, with no
extra or missed events. The day numbers agreed at every match.

| Full interval at 45° N | N | RMS s | Worst s |
|---|---:|---:|---:|
| Sunrise | 1,826,221 | 0.000835 | 0.00504 |
| Sunset | 1,826,221 | 0.000824 | 0.00497 |
| Moonrise | 1,764,379 | 0.01195 | 0.1111 |
| Moonset | 1,764,380 | 0.01194 | 0.1055 |
| Lunar-day start, rise or reset | 1,826,221 | 0.05675 | 1.847 |
| Complete day boundary | 1,826,212 | 0.05675 | 1.847 |

### Meridian passages

The Moon's apparent hour angle advanced 14.312029–14.611030 degrees
per hour across 43,830,000 consecutive one-hour steps over the full
supported interval. These are grid extrema. Even 14° per hour gives
378° in 27 hours, while 15° per hour gives only 90° in a six-hour
cell. The next search allows 27 hours for a full turn. Both new searches
use six-hour cells to separate the two kinds of passage.

For an independent check take one 48-hour window per Julian year over
the full interval, rotating the date and longitude across 5,000 windows.
Use DE441 apparent right ascension and SOFA apparent sidereal time on
the same clock. Bracket zeros of the sine of the hour angle every four
hours and bisect to a width below 0.0001 s. The returned kinds and order
matched, with no missing or extra events. The next search gave the same
times as the window. The last row compares each window with two
successive 24-hour calls on the same inputs.

| Moon transits | N | RMS / worst s |
|---|---:|---:|
| Upper vs DE441 | 9,656 | 0.010118 / 0.055527 |
| Lower vs DE441 | 9,666 | 0.010089 / 0.055923 |
| Window vs daily call | 19,322 | 0 / 0 |

### Civil windows and lunar days

For 24-hour windows compare raw times against USNO's printed UT
minutes on eight dates in 2024–2027 at five sites. Both sources report
18 absent events. For 23-hour and 25-hour days use New York and the
US daylight saving rule from 2007, applied through 2100. Filter two
successive 24-hour calls to the interval between local midnights and
compare their first events with one variable-window call.

At longitude zero and 17 latitudes from 78° S to 78° N, walk lunar
day starts in 1900, 2000, 2024, 2026 and 2100. Continue at the end of
each empty 30-hour window. At the midpoint of each day in those years,
compare the number with the separate number call and both bounds with
the walk. All numbers agree. The 30-hour limit leaves 1,110 ends unavailable
in `mdcLunarDayBounds`. The complete interval query supplies all of them.
At each end the next interval starts at exactly that time. These checks
measure internal agreement.

| Check | N | RMS / worst s |
|---|---:|---:|
| 24 h vs USNO | 142 | 17.59 / 33.25 |
| 23 and 25 h vs daily calls | 740 | 0 / 0 |
| Day start vs walk | 25,107 | 0 / 0 |
| Day end vs walk | 23,997 | 0 / 0 |
| Complete day end vs walk | 25,107 | 0 / 0 |

## Planets, stations and cycles

Full DE interval, with the Horizons reconstruction above for Chiron.
Rates compare the API's ±1 h difference with a five-point derivative
every five days. Reference rate reversals bracket stations. Between
stations the reference search counts crossings of each tropical boundary
in either direction. A retrograde loop can cross one boundary repeatedly.

| Body | Rate, N · RMS / worst ″ per day | Station, N · RMS / worst s | Sign change, N · RMS / worst s |
|---|---:|---:|---:|
| Mercury | 365,251 · 0.128 / 47.48 | 31,520 · 3.24 / 67.78 | 74,142 · 1.03 / 39.50 |
| Venus | 365,251 · 0.0130 / 5.22 | 6,254 · 5.88 / 59.20 | 63,358 · 2.34 / 281.59 |
| Mars | 365,251 · 0.00468 / 1.82 | 4,683 · 7.06 / 86.92 | 34,462 · 2.46 / 164.36 |
| Jupiter | 365,251 · 0.0368 / 9.32 | 9,157 · 4.15 / 57.45 | 8,081 · 4.17 / 111.46 |
| Saturn | 365,251 · 0.0294 / 10.77 | 9,661 · 4.65 / 47.27 | 4,225 · 4.29 / 95.91 |
| Uranus | 365,251 · 0.0451 / 9.51 | 9,881 · 7.62 / 53.63 | 2,044 · 4.37 / 45.71 |
| Neptune | 365,251 · 0.01309 / 5.99 | 9,940 · 11.58 / 59.87 | 1,288 · 4.89 / 40.23 |
| Pluto | 365,251 · 0.00991 / 5.44 | 9,959 · 14.87 / 88.55 | 1,027 · 3.06 / 29.88 |
| Chiron | 65,744 · 0.00041 / 0.070 | 1,763 · 5.66 / 35.63 | 543 · 0.61 / 3.10 |

All 92,818 station kinds and 189,170 sign and direction pairs matched
the reference sequence. Timing RMS / worst was 7.57 / 88.55 s for stations
and 2.22 / 281.59 s for sign changes. Near the Sun the deflection can
change sharply within the differencing interval. At least 3° from the Sun
the rate difference was 0.00523 / 0.416″ per day (N = 2,915,588).
Near a station even a small longitude difference can mean minutes. At the
worst Venus crossing on 1206-09-22 TT the difference was 0.152″ at a
reference speed of 46.9″ per day.

Every complete retrograde cycle was matched by both turns. The reference
solves the shadow crossings at the opposite station's longitude. The
table includes Chiron and excludes cycles cut by a domain edge.

| Full interval, DE or Horizons for Chiron | N | RMS s | Worst s |
|---|---:|---:|---:|
| Pre-shadow begins | 46,401 | 2.04 | 16.91 |
| Retrograde station returned in cycle | 46,401 | 7.57 | 86.99 |
| Direct station returned in cycle | 46,401 | 7.56 | 88.55 |
| Post-shadow ends | 46,401 | 2.03 | 16.47 |

### Four asteroids

The [Horizons observer tables](../tools/accuracy/inputs/asteroids.tsv) give apparent
geocentric longitude, latitude and range every six hours from 1600-01-02 through
2499-12-31 at 00:00 TT. This omits a day at either end for emission and search
samples. Horizons measures longitude and latitude from the older IAU 1976/1980 ecliptic and equinox
of date, and the library from the IAU 2006 ones. The first pair of columns compares the published
numbers as they are. For the second pair the library's place is first turned to the older axes with
SOFA. What remains, about a tenth of an arcsecond, is the difference that belongs to the asteroids.
The largest values occur when a body passes behind the Sun. Pairs are RMS / worst.

| Body | N | Longitude ″ | Latitude ″ | Longitude ″, same axes | Latitude ″, same axes | Range km |
|---|---:|---:|---:|---:|---:|---:|
| Ceres | 1,314,869 | 0.739 / 2.931 | 0.033 / 1.970 | 0.095 / 2.277 | 0.023 / 1.919 | 9.85 / 68.41 |
| Pallas | 1,314,869 | 0.736 / 2.063 | 0.032 / 1.677 | 0.095 / 2.225 | 0.022 / 1.703 | 9.28 / 65.88 |
| Juno | 1,314,869 | 0.738 / 3.090 | 0.032 / 2.043 | 0.094 / 2.318 | 0.023 / 2.072 | 9.96 / 71.72 |
| Vesta | 1,314,869 | 0.739 / 3.523 | 0.033 / 2.137 | 0.094 / 2.272 | 0.024 / 2.103 | 9.98 / 63.94 |

[Local quartics](../tools/planets/gen_asteroids.py) in unwrapped longitude give
station times from five neighbouring observations and sign changes from six.
Starting once per body at the first observation and resuming 60 seconds after
each returned event gives every listed station kind and every sign and direction
in order. The table gives raw TT seconds, RMS / worst. Near a station a small
longitude difference can move a sign change by many minutes.

| Body | Stations | Time s | Sign changes | Time s |
|---|---:|---:|---:|---:|
| Ceres | 1,410 | 3.66 / 31.76 | 2,991 | 75.76 / 786.08 |
| Pallas | 1,410 | 3.64 / 27.80 | 3,205 | 70.60 / 697.61 |
| Juno | 1,386 | 3.91 / 29.24 | 3,155 | 90.99 / 1,545.52 |
| Vesta | 1,304 | 3.40 / 20.10 | 3,606 | 72.42 / 1,491.86 |

Across all four bodies the 5,259,476 longitudes give 0.738 / 3.523″, and 0.095 / 2.318″ on the
same axes. The 5,510 stations give 3.66 / 31.76 s and the 12,957 sign changes 77.67 / 1,545.52 s.
At every six-hour sample the Moon moved eastward relative to the asteroid, which the
[aspect search](#exact-moon-aspects) relies on.

### Planet longitudes

`mdcNextPlanetLongitude` with a list of twelve targets, the middle of each sign (15°, 45° … 345°),
walked through all supported times for the planets and through 1600–2499 for the small bodies.
[The comparison](../tools/accuracy/src/planet_longitudes.cpp) finds the passages on its own: the reference
stations split each track into arcs of one-way motion, and each time is solved on the reference
longitudes. These are exact DE441 for the planets, the Horizons reconstruction above for Chiron and
the Horizons tables for the asteroids. Differences are in TT seconds.

| Body | Away from stations, N · RMS / worst s | Within ten days of a station, N · RMS / worst s |
|---|---:|---:|
| Mercury | 62,236 · 0.39 / 5.66 | 11,863 · 3.00 / 127.73 |
| Venus | 62,543 · 0.86 / 22.06 | 821 · 22.10 / 296.89 |
| Mars | 34,261 · 1.24 / 31.77 | 205 · 14.84 / 69.53 |
| Jupiter | 7,989 · 3.19 / 32.58 | 112 · 28.21 / 122.81 |
| Saturn | 4,181 · 2.86 / 29.95 | 59 · 41.77 / 188.77 |
| Uranus | 2,001 · 3.42 / 24.01 | 26 · 24.50 / 40.91 |
| Neptune | 1,270 · 4.13 / 17.86 | 32 · 22.83 / 49.12 |
| Pluto | 990 · 2.79 / 21.20 | 12 · 24.33 / 48.74 |
| Chiron | 523 · 0.61 / 3.96 | 6 · 5.39 / 8.77 |
| Ceres | 2,972 · 67.20 / 512.39 | 20 · 597.64 / 1,662.47 |
| Pallas | 3,182 · 62.91 / 394.48 | 29 · 1,299.76 / 4,791.27 |
| Juno | 3,137 · 63.93 / 377.02 | 24 · 1,800.16 / 5,810.86 |
| Vesta | 3,576 · 55.56 / 322.94 | 26 · 302.35 / 630.66 |

All 202,096 passages came in the reference's order, with its target and direction, and
`mdcMostRecentPlanetLongitude` gave the same time, target and direction for each. The planets and Chiron
have 189,130 passages, with 1.25 / 32.58 s away from stations and 7.73 / 296.89 s within ten days of
one. The asteroids have 12,966, with 62.26 / 512.39 s and 1,173.30 / 5,810.86 s. Their differences are larger
because Horizons measures longitude in the [older axes](#four-asteroids), 0.7″ away, and near a station a body
needs a long time for so small an angle.

At the multiples of 30° the times differ from `mdcNextPlanetZodiacIngress` by 0.09 / 0.50 s over the
202,127 sign changes in the same spans, with the same signs and directions. That search is solved to half
a second.

### Exact Moon aspects

The [Horizons comparison](../tests/goldens/horizons_aspects.h) uses apparent geocentric
longitude of date, quantity 31, for the Moon, Sun, Mercury through Pluto excluding Earth,
and Chiron. It covers the two full TT years 2026 and 2027 plus January of 1900, 1950,
2000, 2050 and 2100. A three-hour grid locates every crossing at 0°, ±60°, ±90°, ±120°
and 180°. Interpolation of the signed longitude difference between adjacent one-minute
samples gives the reference instant. The searches start an hour on either side. Each
column gives RMS / worst in TT seconds. The comparison includes any difference between
the Horizons IAU 1976/1980 ecliptic of date and the library's frame.
The two directions also return identical engine times for each
of these crossings. This checks consistency separately from the
comparison with Horizons.

| Horizons TT | N | Next, s | Previous, s |
|---|---:|---:|---:|
| 2026–2027 | 2,076 | 0.270 / 3.061 | 0.270 / 3.061 |
| January samples | 440 | 0.241 / 0.656 | 0.241 / 0.656 |
| All | 2,516 | 0.265 / 3.061 | 0.265 / 3.061 |

The largest difference is an opposition to Chiron. The 258 aspects to Chiron
give 0.311 / 3.061 s and the 2,258 to the other bodies 0.260 / 0.964 s.

### Void-of-course intervals

For the Horizons rows above, a bounded search with the one body and
angle from each row, from an hour before to an hour after the reference
instant, returned the same times as both strict searches in all 2,516
cases. The [independent DE441 comparison](../tools/accuracy/src/moon_aspects.cpp)
uses the Sun and Mercury through Pluto except Earth, with 0°, ±60°,
±90°, ±120° and 180°. It covers 2000-01-01 to 2050-01-01 TT plus
32 days starting 70 Julian years into each of the 50 Julian centuries
of the supported era. Scan the signed longitude differences every
six hours, then bisect each crossing to a bracket narrower than
0.001 s. In a 20-minute window centred on each of the 50,745 reference
roots, the single-body, single-angle calculation gave 0.247 / 2.728 s
RMS / worst in TT.

For the combined lists, independently scan sign membership at six-hour
spacing using the [same reference frames](#zodiac-position). Keep
every stay with both ends in a scan window and bisect both boundaries.
Compare the last reference contact in each stay with the bounded result
on the library's own complete bounds. Empty means no selected contact.
Presence differences count disagreements about emptiness. Last contact
differences include those and any change of winning body or angle.
Start, end and duration include every row. The last column includes
only matches. Pairs are RMS / worst in TT seconds.

| System | N | Empty | Reference empty | Presence differences | Last contact differences | Start s | End s | Duration s | Matched start s |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Tropical | 8,672 | 1 | 1 | 0 | 0 | 0.247 / 1.305 | 0.237 / 1.231 | 0.065 / 0.498 | 0.247 / 1.305 |
| Lahiri | 8,673 | 1 | 1 | 0 | 0 | 0.245 / 1.208 | 0.237 / 1.136 | 0.065 / 1.400 | 0.245 / 1.208 |
| Fagan–Bradley | 8,673 | 0 | 0 | 0 | 0 | 0.246 / 1.208 | 0.237 / 1.159 | 0.065 / 1.410 | 0.246 / 1.208 |
| Krishnamurti | 8,673 | 1 | 1 | 0 | 0 | 0.245 / 1.208 | 0.237 / 1.133 | 0.065 / 1.399 | 0.245 / 1.208 |
| Raman | 8,671 | 0 | 0 | 0 | 0 | 0.246 / 1.208 | 0.237 / 1.095 | 0.065 / 1.382 | 0.246 / 1.208 |
| Astronomical | 9,398 | 207 | 207 | 0 | 0 | 0.250 / 2.502 | 0.239 / 1.195 | 0.068 / 2.341 | 0.250 / 2.502 |

A void interval can be very short. In the 13-sign zodiac on 2032-06-27 the last aspect in
Capricornus comes less than a second before the Moon enters Aquarius. Rounding the times first would
lose this interval.

### Annual ayanamsas

Krishnamurti and Raman define their ayanamsas by [yearly tables](../tests/goldens/annual_ayanamsa.h),
1840–2001 and 1880–2000. The library's mean offset, without nutation, is compared with every
transcribed row on 1 January at 00:00 TT. The library's table comes from the same transcription, so
this checks the interpolation and not the reading of the books. Krishnamurti prints whole
arcminutes: his own values are uncertain by about 30″. The figures are RMS / worst in arcseconds.
Raman's 1932 row prints 7′ between 26′51″ and 28′31″ in the adjacent years. The print column takes
it as printed. The resolved column reads it as 27′, as the library does. At the two worked dates in
Raman's *Manual*, 1912 and 1918, his table is one arcsecond below his approximate rule.

| Model | Rows | Print ″ | Resolved ″ |
|---|---:|---:|---:|
| Krishnamurti | 162 | 0.000 / 0.000 | 0.000000 / 0.000000 |
| Raman | 121 | 109.091 / 1,200.000 | 0 / 0 |

The next table checks that a sidereal search returns the instant at which its own target is met.
A search starts on 1 January of each year from −1999 to 2998, and its target steps through the
multiples of 30°. The residual is the apparent longitude at the returned time, minus the offset
with nutation, minus the target.

| Model | Searches each | Sun ″ | Moon ″ |
|---|---:|---:|---:|
| Fagan–Bradley | 4,998 | 0.0000005 / 0.0000025 | 0.0000055 / 0.0000313 |
| Krishnamurti | 4,998 | 0.0000005 / 0.0000024 | 0.0000054 / 0.0000317 |
| Raman | 4,998 | 0.0000005 / 0.0000033 | 0.0000055 / 0.0000370 |

### Fagan–Bradley offsets

The library takes one value from the *Primer of Sidereal Astrology*, the mean vernal point at
1950.0 on p. 13, and adds IAU 2006 precession. The book also prints the mean vernal point at the
start of each Besselian year from 1800 to 2000, in
[Table III](../tools/ayanamsa/README.md#faganbradley). The first two rows below compare that table
with the library, and all 201 printed values are included. The last two rows compare the library
with the same definition computed with SOFA's precession and nutation, every 0.1 Julian year over
the full interval.

| Comparison | N | RMS / worst ″ |
|---|---:|---:|
| Table III minus the library, 1800–1999 | 200 | 0.639 / 1.286 |
| Table III minus the library, all rows | 201 | 0.644 / 1.328 |
| Mean offset minus SOFA | 50,001 | 1.05×10⁻¹⁰ / 1.31×10⁻¹⁰ |
| Offset with nutation minus SOFA | 50,001 | 6.08×10⁻⁴ / 2.73×10⁻³ |

The table minus the library is +1.229″ in 1800, +0.455″ in 1900, +0.040″ in 1950 and −0.441″ in
1999. The book's positions therefore move about 0.008″ a year less than IAU 2006 precession. In
2000 the difference jumps to −1.328″, because the printed step into that year is 49.4″ where the
usual step is 50.2″ or 50.3″. The steps into 1859 (49.2″), 1860 (51.3″), 1868 (49.3″) and 1870
(51.3″) are irregular as well.

On p. 16 the book works out the ayanamsa for 0 h UT on 1963-01-01, 24°13′10.38″. The library gives
0.182″ more.

### Lunar apogee

The full-interval grid samples every five days. For the mean element the reference is
the sum of SOFA's lunar arguments F + Ω − l, which is the longitude of the mean perigee,
plus 180°. For the osculating element the reference uses
the eccentricity vector and orbit normal from DE441's geometric lunar state. Both
use SOFA IAU 2006/2000A nutation. A separate [Horizons sample](../tests/goldens/apogee.h)
uses 1,001 equally spaced TDB epochs across 1600–2500, treating TDB as TT. It rotates
the orbital pole and periapsis from JPL's elements into the mean ecliptic of date
with SOFA, then forms Ω + ω + π plus nutation. Both checks use centred differences
at ±0.01 day for rates. Columns show RMS / worst.

| Elements and reference | N | Longitude ″ | Rate ″/day |
|---|---:|---:|---:|
| Mean, SOFA full interval | 365,250 | 0.000608 / 0.003297 | 0.000326 / 0.002194 |
| Osculating, DE441 full interval | 365,250 | 7.989 / 51.309 | 8.377 / 48.053 |
| Mean, SOFA 1600–2500 | 1,001 | 0.000569 / 0.002046 | 0.000247 / 0.001030 |
| Osculating, Horizons 1600–2500 | 1,001 | 7.223 / 30.424 | 7.986 / 38.987 |

### Projected apogee directions

`mdcMoonApogeeEcliptic` projects the mean or osculating apogee onto the
sky. On the same five-day grid the mean reference constructs a basis from
the node and orbital pole, using the same SOFA arguments and the mean
inclination of Simon et al. (1994). This checks the rotation of the mean
orbit into the ecliptic. The osculating reference rotates the opposite of the
instantaneous DE441 eccentricity vector. On the Horizons dates the
generator rotates the mean orbit with SOFA and takes the opposite of
the rotated Horizons perigee. Longitude differences wrap at 2π.
Separation is the angle between sky directions. Rates measure the
change in projected longitude over ±0.01 TT day. Pairs are RMS / worst.

| Direction and reference | N | Longitude ″ | Latitude ″ | Separation ″ | Rate ″/day | Opposite rate signs |
|---|---:|---:|---:|---:|---:|---:|
| Mean, SOFA full interval | 365,250 | 0.0006077 / 0.0032969 | 0.0000002 / 0.0000020 | 0.0006065 / 0.0032948 | 0.0003260 / 0.0021919 | 0 |
| Osculating, DE441 full interval | 365,250 | 7.9897 / 51.2996 | 0.5183 / 4.5925 | 7.9900 / 51.3061 | 8.3791 / 48.2136 | 50 |
| Mean, SOFA 1600–2500 | 1,001 | 0.0005694 / 0.0020458 | 0.0000000 / 0.0000001 | 0.0005682 / 0.0020431 | 0.0002470 / 0.0010300 | 0 |
| Osculating, Horizons 1600–2500 | 1,001 | 7.2226 / 30.3234 | 0.4739 / 2.5487 | 7.2237 / 30.4182 | 7.9884 / 38.9296 | 1 |

#### Projected rates and element differences

| Kind | N | Element difference ″ | Rate difference ″/day | Smaller step ″/day | Step sign changes | Sampled sign changes | Reference changes |
|---|---:|---:|---:|---:|---:|---:|---:|
| Mean | 365,250 | 295.764747 / 418.262497 | 1.696849 / 2.404863 | 0.000029 / 0.000182 | 0 | 0 | 0 |
| Osculating | 365,250 | 296.056556 / 441.702299 | 25.459678 / 93.786350 | 2.941544 / 33.899050 | 21 | 114,815 | 114,815 |

Element differences compare the projected longitude and rate with
`mdcMoonApogee` for the same kind. The smaller step uses ±0.001 TT day
on the same position model. Step sign changes count dates where reducing
the step changed the rate sign. Sampled sign changes count reversals
between consecutive samples among 365,249 pairs per kind. Additional
reversals can fall between samples.

At the 1,197 osculating samples with reference speed below 60″/day,
the rate errors were 7.4106 / 41.2639″/day RMS / worst. These include
all 50 rate-sign disagreements on the five-day grid. On the 1,001
Horizons dates there is one. When the rate is this close to zero, its sign
does not reliably show the direction of motion.

## Clocks, chart angles and astrology

SOFA comparisons span the full interval. The daily grid includes both
endpoints, with six longitudes for local clocks. **2000B** uses
`iauNut00b` and the IAU 2006 rotation with those nutations. **06A** uses
SOFA IAU 2006/2000A. The five-day angle grid samples both nutation models.

| Output and reference | N | RMS / worst |
|---|---:|---:|
| GMST vs `iauGmst82`, s | 1,826,251 | 0.00000549 / 0.0000259 |
| LMST vs same + longitude, s | 10,957,506 | 0.00000549 / 0.0000259 |
| GAST vs 2000B `iauGst06`, s | 1,826,251 | 0.00000325 / 0.0000101 |
| LAST vs same + longitude, s | 10,957,506 | 0.00000325 / 0.0000101 |
| GMST vs `iauGmst06`, s | 1,826,251 | 1.467 / 5.046 |
| GAST vs `iauGst06a`, s | 1,826,251 | 0.01542 / 0.05631 |
| Mean tilt vs `iauObl06`, ″ | 1,826,251 | 6.05×10⁻¹² / 1.14×10⁻¹¹ |
| True tilt vs mean + 2000B Δε, ″ | 1,826,251 | 6.05×10⁻¹² / 2.29×10⁻¹¹ |
| `mdcNutation` Δψ vs 2000B, ″ | 365,251 | 1.48×10⁻¹⁵ / 8.39×10⁻¹⁵ |
| `mdcNutation` Δε vs 2000B, ″ | 365,251 | 8.32×10⁻¹⁶ / 4.19×10⁻¹⁵ |
| Position Δψ vs 06A, ″ | 365,251 | 0.000609 / 0.00329 |
| Position Δε vs 06A, ″ | 365,251 | 0.000477 / 0.00168 |

The chart uses position nutation. Reference angles come from independent
horizon and meridian intersections using SOFA 06A. The daily grid covers
12 latitudes. At high latitude the ecliptic can nearly coincide with the
horizon. Small orientation differences then have a large effect.

| Full interval | N | RMS / worst ″ |
|---|---:|---:|
| Meridian right ascension vs 06A, five-day grid at Greenwich | 365,251 | 0.000546 / 0.00297 |
| Meridian right ascension vs SOFA 2000B local apparent angle | 21,915,012 | 0.231 / 0.844 |
| Midheaven vs 06A | 21,915,012 | 0.000554 / 0.00321 |
| Ascendant at −55°, −34°, 0°, 27°, 51°, 55° vs 06A | 10,957,506 | 0.000771 / 0.00857 |
| Ascendant at ±66.56°, ±70°, ±89.9° vs 06A | 10,957,506 | 0.00642 / 4.675 |
| True Lahiri vs 23°51′25.53″ + SOFA `iauP06e` pA + 06A Δψ | 365,251 | 0.000609 / 0.00329 |
| Mean node vs `iauFaom03` + 06A Δψ | 365,250 | 0.000608 / 0.00330 |
| Osculating node vs DE instantaneous orbital plane | 365,250 | 1.356 / 8.653 |
| Mean node rate, ″/day vs reference derivative | 365,250 | 0.000258 / 0.00161 |
| Osculating node rate, ″/day vs reference derivative | 365,250 | 1.054 / 6.586 |
| Constellation sign starts vs CDS boundaries and SOFA rotation | 474,838 | 0.000607 / 0.00305 |
| Sun–Moon shorter longitude arc vs DE | 365,251 | 0.146 / 1.069 |

The five-day node grid compares the true node with the plane normal
`position × velocity` of the geometric DE Moon. The API differentiates
apparent vectors in moving axes. The rate sign differed at 1,081 of
365,250 samples, so use care near a reversal. The constellation comparison
tests all 13 starts every 50 days with IAU 2006 precession to B1875.
The 474,838 sampled sign widths range from 6.017° to 44.107°.
Membership agreed on 73,052 supplied DE Sun and Moon directions against
CDS VI/42 (0/1 RMS and worst 0). This does not resolve the historical
FK4 interpretation of the catalogue axes.

### Definition checks

These measure arithmetic with the same inputs. They exclude errors in
the sky positions and chart frame. The full five-day grid cycles through
11 latitudes from 80° S to 80° N. For Placidus, recover meridian right
ascension from each intermediate cusp and its semi-arc. For Porphyry and
Whole Sign, compare to divisions of longitude. The aspect check uses
independently computed shortest arcs of supplied Sun and Moon longitudes.

| Definition, full interval | N | RMS / worst |
|---|---:|---:|
| Placidus meridian residual ″ | 929,736 | 2.12×10⁻¹⁰ / 3.43×10⁻⁹ |
| Porphyry intermediate cusps ″ | 1,461,000 | 8.62×10⁻¹¹ / 3.66×10⁻¹⁰ |
| Whole Sign cusps with Lahiri origin ″ | 4,383,000 | 8.09×10⁻¹¹ / 3.88×10⁻¹⁰ |
| Incorrect polar fallback, 0/1 | 132,816 | 0 / 0 |
| Incorrect default aspect decision, 0/1 | 365,251 | 0 / 0 |
| Signed orb among matches ″ | 121,995 | 3.70×10⁻¹¹ / 9.16×10⁻¹¹ |

As a historical table comparison, [Dalton's 1900 edition](references.md)
gives 3.014′ RMS and 17.106′ worst for 775 latitude-dependent cusps at
printed sidereal times and fixed obliquity 23°27′15″. The hand-transcribed
sample covers 24 columns at five latitudes plus all 35 latitudes of one
more column. The Ascendant is printed to 1′ and intermediate cusps to 6′.
Some differences exceed a printed unit. This is a check of agreement
with that table only.

### Lot of Fortune

The [five-day comparison](../tools/accuracy/src/frame.cpp) spans the
full input range, advancing longitude by 137.5° per sample and cycling
through latitudes −90°, −80°, −66.56°, −40°, 0°, 45°, 66.56°, 80° and
90°. Use DE441 apparent places and SOFA rotation and obliquity.
Subtract the WGS84 station vector from the solar position, then
project onto the local vertical for the day flag. Intersect the
ecliptic and horizon with a vector cross product and choose the
eastern end. Add the arc from the Sun to the Moon by day or its
reverse by night. Differences use the shortest angular distance.

The first row checks arithmetic alone by rotating a vector with
the public chart and position inputs. The last row measures the
effect of using the same arc day and night with those inputs.

| Comparison | N | RMS / worst |
|---|---:|---:|
| Same inputs, independent rotation rad | 365,251 | 2.79×10⁻¹⁶ / 1.78×10⁻¹⁵ |
| All DE441 and SOFA longitudes ″ | 365,251 | 0.14589 / 1.06893 |
| Matching day flags ″ | 365,251 | 0.14589 / 1.06893 |
| Both day ″ | 182,558 | 0.14585 / 1.04550 |
| Both night ″ | 182,693 | 0.14592 / 1.06893 |
| Always using the daytime arc ° | 365,251 | 73.89961 / 179.99994 |

### Lot classifications

| Comparison | N | Count |
|---|---:|---:|
| Daytime samples | 365,251 | 182,558 |
| Day flags different from DE441 | 365,251 | 0 |
| Different tropical signs on matching flags | 365,251 | 2 |
| Sign changes with daytime arc only | 365,251 | 170,684 |
| Day flags different from rise and set convention | 365,251 | 4,310 |
| Day flags different from solar half-circle test | 365,251 | 73,454 |

The day flag agreed with the independent horizon calculation at
every sampled instant. Near the horizon a small position error can
still reverse the chosen arc. The last two counts compare different
definitions using the library's positions. One uses the standard
upper-limb rise and set threshold. The other calls it day when
(Sun longitude − Ascendant) modulo 360° is at least 180°.
The grid gives substantial weight to polar latitudes.

In the two sign differences the lot lies so close to the start of a sign that
the library and the reference fall on opposite sides of it.

### House by longitude

The [partition check](../tools/accuracy/src/houses.cpp) sorts the twelve
cusps with their original house numbers. For each distinct ordered set,
find the last cusp at or before each query in that sorted list, wrapping
to the final cusp if needed. Test every cusp, its two adjacent floating-point
longitudes and the midpoint of the following arc. All 11,335,632 assignments
agreed, for 0 / 0 RMS / worst in the 0 or 1 error indicator.

The rotating grid covers the full time range at 0.1 Julian year steps,
advancing longitude by 137.5° with latitudes distributed in sine from
pole to pole. The polar grid uses both hemispheres at 70°, 80° and 90°
every ten Julian years. At each latitude it samples the two zeros of
the eastward projection and offsets of ±10⁻¹⁴ and ±0.0001 rad in local
rotation. The rejected arrays have coincident cusps. All returned status
5. Fallback counts include rejected arrays and refer to the cusp calculation.

| Sites | Requested | Charts | Fallback | Rejected | Assignments | Wrong |
|---|---:|---:|---:|---:|---:|---:|
| Rotating | Placidus | 50,001 | 4,196 | 0 | 2,400,048 | 0 |
| Rotating | Porphyry | 50,001 | 0 | 0 | 2,400,048 | 0 |
| Rotating | Whole Sign | 50,001 | 0 | 0 | 2,400,048 | 0 |
| Polar | Placidus | 30,060 | 30,060 | 2,012 | 1,346,304 | 0 |
| Polar | Porphyry | 30,060 | 0 | 2,012 | 1,346,304 | 0 |
| Polar | Whole Sign | 30,060 | 0 | 0 | 1,442,880 | 0 |

## Published almanacs

The tables below keep the printed values at their published precision.
A nearest-minute grid alone contributes up to 30 s, or 17.32 s RMS for
uniformly distributed rounding errors. One-second and six-second grids
give 0.289 s and 1.73 s RMS under that assumption. These are mathematical
rounding scales. The **DE / print** column replaces the library sky with
the independent reference while retaining the comparison clock. It
measures the combined effects of rounding, clock and almanac conventions.
The contributions cannot generally be separated from a printed minute.

### US Naval Observatory

All USNO phases and seasons over the service's 1700–2100 span, plus a
sample of local events at seven sites across that span. Times are compared
directly with the UT minute. Local events are paired by direction across
midnight, including second events via shifted windows.

| USNO 1700–2100 | N | Library / print, s | DE / print, s |
|---|---:|---:|---:|
| Quarter phases | 19,839 | 25.17 / 113.63 | 25.15 / 113.65 |
| New moons alone | 4,960 | 25.33 / 113.63 | 25.32 / 113.65 |
| Equinoxes and solstices | 1,604 | 25.15 / 110.31 | 25.15 / 109.99 |
| Rise and set | 2,121 | 17.81 / 42.77 | 17.81 / 42.77 |

Rounding the library time to the nearest UT minute gives the same
printed minute for 16,599 of 19,839 phases and 1,342 of 1,604 seasons.

A separate [USNO sample](../tests/goldens/usno_riseset.h) exercises
the daily API on 142 printed events in 2024–2027 (17.59 / 33.25 s).
The corresponding full USNO-era **TT** tests against DE give 0.27 / 1.267 s
for the 19,839 phases and 0.25 / 0.958 s for the 1,604 seasons.

For twilight the [annual tables](../tests/goldens/usno_twilight.h) cover every day of
1700, 2026 and 2100 at longitude zero and nine latitudes from 0° to 66.5° N. At each
limit all beginnings and ends pair in order by direction, including two second ends.
Noon-to-noon searches keep short nights together. For Moon transit the one-day sample
covers 81 dates at seven sites in 1700–2100. Shifting the start back 30 s assigns events
to the printed date. Screening for the upper limb above the horizon (airless topocentric
altitude plus semidiameter and 34′) reproduces the listing on all 567 site-days.
The transit calls have no visibility filter. USNO lists only upper transits.
The next and windowed searches agree exactly on every listed passage.
The tests also check lower transits against upper ones at the opposite longitude.

The differences are unrounded library time minus the printed UT minute, RMS / worst.
The last column counts matches after rounding to the nearest minute.

| Event | N | Library / print, s | Same minute |
|---|---:|---:|---:|
| Civil | 18,946 | 17.27 / 31.82 | 18,671 |
| Nautical | 17,622 | 17.33 / 32.03 | 17,363 |
| Astronomical | 15,870 | 17.35 / 32.78 | 15,632 |
| Moon upper transit | 549 | 17.23 / 31.86 | 545 |
| Upper transit, window and next | 549 | 17.23 / 31.86 | 545 |

USNO's one-day service names each civil day and prints its lit percent. The table compares
`mdcPhaseUsno` at local noon with 1,694 such answers: every day of 2026 at UTC, February to May
2027 at UTC−5, and every 121st day of 1700–2100 at UTC, UTC−5 and UTC+9 in turn. The name does
not depend on the coordinates sent with the request.

| USNO day names | N | Same percent | Same name |
|---|---:|---:|---:|
| 1700–1899 | 604 | 603 | 604 |
| 1900–2025 | 381 | 381 | 381 |
| 2026–2027 | 489 | 489 | 489 |
| 2028–2100 | 220 | 220 | 220 |
| All days | 1,694 | 1,693 | 1,694 |

The percent differs on one day, 1842-02-15 at UTC: USNO prints 21, and the library's unrounded value is
21.5001, which rounds to 22. No name differs. The library's own counts show how often a phase has
no day, one day or two days of its name: a day is named after a phase when its rounded percent is 0
for a new moon, 100 for a full moon and 50 for a quarter, within three days of each phase event in
1950–2050.

| Days named for the phase, 1950–2050 | UTC: none / one / two | UTC−5: none / one / two |
|---|---:|---:|
| New moon (1,249 events) | 1 / 1,033 / 215 | 11 / 1,019 / 219 |
| First quarter (1,249 events) | 1,113 / 136 / 0 | 1,138 / 111 / 0 |
| Full moon (1,250 events) | 6 / 1,041 / 203 | 8 / 1,013 / 229 |
| Last quarter (1,249 events) | 1,109 / 140 / 0 | 1,138 / 111 / 0 |

For `mdcDayPhase` the reference is USNO's list of phases, with every phase of 1700–2100 to the minute.
In the astronomical system a day on which USNO lists a phase must carry its name, and any other day the
crescent or gibbous that follows the last listed phase. The library's names are those on 146,450 of
146,462 UT days, and 19,833 of the 19,839 phases fall on the listed day. The six others are printed at 00:00. The
library puts them 4 to 81 seconds earlier, on the day before, so two days differ for each.

The library's own counts compare its two systems of day names, and both with the 45° sector at local
noon, over the civil days of 1950–2050.

| Names of days, 1950–2050 | UTC | UTC−5 |
|---|---:|---:|
| All days | 36,890 | 36,890 |
| Days with a principal phase | 4,997 | 4,997 |
| Named differently by the two systems | 13,445 | 13,519 |
| Named differently, with a principal phase | 0 | 0 |
| A 45° sector begins | 9,993 | 9,994 |
| Octant at local noon differs from the astronomical name | 18,358 | 18,724 |
| Octant at local noon differs from the astrological name | 4,913 | 5,205 |

A 45° sector lasts 76.16 to 100.16 hours, measured on the 494,741 complete ones in the supported
times. A day of at most 48 hours therefore contains the start of one sector at most.

The USNO sidereal service covers 1800–2050. Probes include every date at
two longitudes and additional hourly series. For four inconsistent date
labels the requested sequence determines the instant. The table compares
each library clock with 235,936 printed USNO readings. The library uses
the IAU 1982 convention for mean sidereal time (GMST and LMST).

| Sidereal time, 1800–2050 | USNO readings (N) | RMS s | Worst s |
|---|---:|---:|---:|
| GMST and LMST, each | 235,936 | 0.01965 | 0.03641 |
| GAST and LAST, each | 235,936 | 0.0000669 | 0.000270 |

### NAOJ, IMCCE and NASA phases

The NAOJ solar terms cover every eligible 15° crossing in the long-term
tables through 2999. The separate phase and planet tables are a sample
of 296 annual editions, every year in 1900–2100 and every fiftieth year
from −2000 to 2950. Pluto uses the available standard editions. The full
DE event sweeps extend beyond these printed samples.

| Publication and clock | N | Library / print, s | DE / print, s |
|---|---:|---:|---:|
| NAOJ solar terms, −2001…2999 TT | 120,002 | 17.32 / 30.74 | 17.32 / 30.00 |
| NAOJ phases, sampled years TT | 14,649 | 17.30 / 30.51 | 17.30 / 30.00 |
| NAOJ right-ascension stations, sampled years TT | 4,794 | 18.20 / 55.63 | 17.30 / 30.40 |
| NAOJ Sun–planet angles, sampled years TT | 7,365 | 21.49 / 633.61 | 21.49 / 634.38 |
| NAOJ phases, sampled years UT | 14,648 | 132.78 / 600.53 | 132.78 / 600.42 |
| NAOJ Sun–planet angles, sampled years UT | 7,364 | 133.02 / 623.90 | 133.01 / 624.67 |
| NAOJ Pluto conjunctions and oppositions, 2009–2027, UT + printed ΔT | 37 | 19.42 / 30.05 | 19.44 / 29.94 |
| IMCCE phases, supported start through 2100, UTC converted to TT | 202,894 | 189.68 / 596.64 | 189.68 / 596.76 |
| IMCCE phases, 1900–2100 subset | 9,945 | 0.592 / 2.430 | 0.531 / 2.138 |
| NASA Goddard phases, −1999 through supported end, reconstructed TT | 247,319 | 763.16 / 2,311.79 | 763.16 / 2,311.39 |
| NASA phases, 1900–2100 subset, reconstructed TT | 9,945 | 25.57 / 75.91 | 25.55 / 76.02 |
| NASA phases, 1900–2100 subset, UT minutes as printed | 9,945 | 18.15 / 47.85 | 18.15 / 47.97 |

At TT every sampled NAOJ phase and every solar term lies within rounding
of DE. The UT editions include NAOJ's clock model. Events near a year
boundary can appear in different annual lists on the two clocks.
NAOJ defines stations by right ascension. The comparison rotates the
library's apparent positions to the equator and solves for a reversal
in right ascension. The API's station search uses ecliptic longitude.
The planet comparison solves longitude conjunctions, oppositions and
quadratures from position calls. The largest discrepancy is the Venus
conjunction on 2016-06-06 behind the solar disc. DE supports the library
there. The full interval yields 134,375 relative-angle crossings with
0.600 / 9.951 s against DE using the Horizons occultation convention.
Mercury and Venus contribute conjunctions, Mars through Neptune all four
angles, Pluto conjunctions and oppositions.

IMCCE OPALE prints seconds and ends in 2100. Its UTC conversion uses
TAI − UTC = 0 before 1961 and SOFA's offset thereafter, holding the last
leap-second offset forward. NASA begins at −1999 and prints both UT and
annual ΔT in minutes. Against the 247,319 UT minutes directly the phase
boundaries differ by 762.02 / 2,297.98 s. Neither minute rounding nor
the library's equal-TT sky error explains the ancient discrepancies.
The converted lists themselves diverge from DE by comparable amounts.

For 1900–2100 the last row is the plain comparison: the library's time beside
the minute NASA prints. Every phase is within a minute, and 9,291 of the 9,945
fall in the printed minute. The row above it is larger because the conversion
to TT adds NASA's ΔT, which is itself rounded to a minute.

NASA's and USNO's lists do not always agree with each other either. From 2056
they are 1 or 2 minutes apart for most phases, so no library can match both.
The sky is not the cause: DE on the library's clock is as close to NASA as the
library is. The lists forecast the Earth's rotation differently (see
[ΔT and calendar time](#δt-and-calendar-time)).

| NASA minus USNO, printed minutes | N | Same | 1 min apart | 2 min apart | Mean, min |
|---|---:|---:|---:|---:|---:|
| 1900–1999 | 4,948 | 4,582 | 366 | 0 | +0.01 |
| 2000–2055 | 2,770 | 2,528 | 242 | 0 | +0.06 |
| 2056–2100 | 2,227 | 777 | 1,305 | 145 | −0.71 |

### IMCCE and NAOJ perigees and apogees

IMCCE's OPALE service lists every perigee and apogee at TT with the distance, for 1000–2199, printed to
0.1 s. NAOJ's long-term tables print the minute. The sample takes every fiftieth year from −1950
to 2950. Every printed event has one event of the library within ten minutes, of the same kind.

| Publication and event | N | Library / print, s | DE / print, s | Library / print, km | DE / print, km |
|---|---:|---:|---:|---:|---:|
| IMCCE OPALE, 1600–2199, perigee | 7,953 | 9.40 / 48.14 | 0.13 / 0.54 | 0.189 / 0.705 | 0.001 / 0.006 |
| IMCCE OPALE, 1600–2199, apogee | 7,953 | 8.27 / 38.64 | 0.12 / 0.49 | 0.158 / 0.611 | 0.000 / 0.002 |
| IMCCE OPALE, 1000–1599, perigee | 7,953 | 25.25 / 91.61 | 23.08 / 76.00 | 0.199 / 0.734 | 0.062 / 0.235 |
| IMCCE OPALE, 1000–1599, apogee | 7,953 | 24.49 / 93.04 | 23.03 / 74.05 | 0.165 / 0.604 | 0.011 / 0.048 |
| NAOJ, sampled years, to the minute, perigee | 1,314 | 19.98 / 63.46 | 17.46 / 30.38 | — | — |
| NAOJ, sampled years, to the minute, apogee | 1,315 | 19.24 / 55.24 | 17.12 / 30.02 | — | — |

Before 1600 OPALE's times leave DE441, by more the earlier the date. NAOJ's agree with DE441 to the
printed minute through the whole sample, the years before 1600 included. The distances NAOJ prints
have three decimals of the mean distance and are not compared.

### Indian Astronomical Ephemeris

The four available issues, 2024–2027, include overlapping calendar pages
from December 2023 to March 2028. Count printed rows, including repeats.
Convert IST by subtracting 5 h 30 min and carry hours beyond 24 into the
next date. The time grid is 0.1 minute. The DE column solves the moving
Lahiri crossing and uses the same ΔT model.

| Sidereal sign entries | N | Library / print, s | DE / print, s |
|---|---:|---:|---:|
| Sun | 60 | 6.16 / 10.88 | 6.11 / 10.89 |
| Moon, all timed rows | 800 | 4,386 / 52,706 | 4,386 / 52,706 |
| Moon, within one minute of DE | 789 | 5.67 / 14.06 | 5.61 / 14.04 |

Of the 801 printed Moon rows, one lacks an hour. Eleven timed entries differ by hours
also against DE, consistent with printing or layout errors. Against DE at
equal TT the same 60 Sun and 789 screened Moon crossings give 0.223 / 0.522 s
and 0.234 / 0.900 s respectively.

The true Lahiri table prints 0.1″. Across all 644 entries the difference
is 0.957 / 5.416″. The last 25 entries of the 2026 issue show an offset
absent from the overlapping 2027 issue. Excluding that block leaves 619
entries at 0.0295 / 0.0527″. The full-interval SOFA comparison above
checks the underlying formula separately.

The day tables print tithi endings to 0.1 minute in Indian Standard Time.
Compare the end of the tithi two hours before each print, subtracting 5 h 30 min
to convert the reference to UT. For the 2024–2027 issues, counting only the
first end of each sunrise day in the issue's own calendar year, there are
1,416 ends. Of these, 1,415 give −4.70 s mean and 5.75 / 20.40 s RMS / worst, library minus
print. The mean is −3.74, −4.45, −5.07 and −5.52 s in the 2024 to 2027 issues. One print names a
tithi that the library ends 3,604.8 s earlier, consistent with a printing error.

### Tithi ends on the observed clock

How much of the early timing follows from ΔT? Recompute the same 12°
crossings with the [observed ΔT series](#δt-and-calendar-time). Use the
daily IERS C04 samples bracketing the original TT root. Limit the search
to their UT1 interval within two hours of the printed time. For each
trial UT1 instant, interpolate ΔT linearly between those samples
and evaluate the same apparent longitudes at the resulting TT. Bisect
the difference from the target elongation. As a check, convert the
original TT root back to UT1 with the observed clock. Keep only the
dates common to both calculations. All entries are seconds relative to
print, positive for a later end.

| Issue | N | Model mean s | RMS / worst s | Observed mean s | RMS / worst s |
|---|---:|---:|---:|---:|---:|
| 2024 | 353 | −3.743 | 5.081 / 20.397 | 1.237 | 3.631 / 25.081 |
| 2025 | 355 | −4.450 | 5.588 / 15.894 | 1.171 | 3.565 / 10.790 |
| 2026 through Nov 15 | 310 | −5.104 | 5.986 / 16.426 | 1.054 | 3.291 / 10.263 |
| Together | 1,018 | −4.404 | 5.545 / 20.397 | 1.159 | 3.508 / 25.081 |

Using observed ΔT removes the growing early bias on this subset.
The ends now average 1.159 s late. The worst difference increases to
25.081 s, beyond the six-second printing step. The clock difference
therefore accounts for the direction and trend of the mean without
explaining every discrepancy or establishing the ephemeris's adopted
ΔT. The outlier remains 3,599.853 s early. The other 397 ends fall
beyond C04, including all of 2027. No observed values were extrapolated.
The public calls retain the Espenak–Meeus model.

### Additional tithi comparisons

The [archived ephemerides](https://archive.org/details/Indian_Astronomical_Ephemeris)
cover 2018–2022. The comparison uses dates in each issue's own year.
The inputs lack a 2023 edition, so the 2023 dates printed in the
2022 and 2024 editions are excluded.
Both first and second ends enter the archive comparison. The table
also shows the second ends from the four later issues and every
whole-minute end on the [Panchang sample page](references.md).
The first three numeric columns use all listed prints. The remaining
columns compare the model and observed clocks on the same C04 dates.

| Source | N | Mean s | RMS / worst s | C04 N | Model mean s | Observed mean s | Observed RMS / worst s |
|---|---:|---:|---:|---:|---:|---:|---:|
| 2018–2022, all printed ends | 1,855 | −3.300 | 37.847 / 1,620.563 | 1,855 | −3.300 | −0.713 | 37.719 / 1,618.429 |
| Excluding 2019-10-21 K 8 | 1,854 | −2.428 | 4.081 / 27.484 | 1,854 | −2.428 | 0.159 | 3.270 / 29.277 |
| 2024–2027, second ends | 68 | −4.490 | 4.853 / 8.738 | 48 | −4.123 | 1.414 | 2.217 / 4.360 |
| Panchang, March 22–25, 2022 | 5 | −8.847 | 18.816 / 27.001 | 5 | −8.847 | −5.313 | 17.436 / 23.470 |

The 2019 issue prints K 8 at 29 h 52.5 min IST on the October 21 row.
The discrepancy of about 27 minutes persists on both clocks. The table
keeps this end in the first row and separates its effect in the second.
The Panchang page tests two successive endings on one sunrise day
and times past 24 hours. All five agree to the printed minute.

## Eclipses

Pair greatest eclipses by body and lunation, keeping different kinds in
the timing statistics. The independent DE calculation searches syzygies
and tests shadow geometry with the NASA canon conventions. The comparison
covers −1999 through the last reachable peaks in 3000. The final solar and
two final lunar catalogue entries lie beyond any answer from a supported
start. NAOJ covers the first supported query through 2999. “Missed” and
“extra” are relative to the named list.

| Reference | Paired N | Missed | Extra | Different kind | Peak RMS / worst s |
|---|---:|---:|---:|---:|---:|
| DE solar TT | 11,897 | 0 | 0 | 1 | 0.306 / 1.512 |
| DE lunar TT | 12,067 | 0 | 0 | 1 | 0.295 / 1.606 |
| NASA solar TT | 11,896 | 1 | 1 | 5 | 109.33 / 358.49 |
| NASA lunar TT | 12,062 | 0 | 5 | 4 | 109.48 / 354.05 |
| NAOJ solar UT | 11,899 | 0 | 0 | 83 | 218.75 / 604.56 |
| NAOJ lunar UT | 12,069 | 112 | 0 | 42 | 218.80 / 606.08 |

NASA prints dynamical time to the second. Its VSOP87 and ELP-2000/82
sky differs from DE, especially in antiquity. On the same paired rows
DE minus NASA gives 109.32 / 358.47 s solar and 109.48 / 353.59 s lunar.
In the 1900–2100 subset the library differs from NASA by 0.403 / 1.315 s
solar (N = 454) and 3.572 / 15.605 s lunar (N = 459). NAOJ prints UT
minutes. DE on the library clock gives 218.76 / 605.14 s solar and
218.80 / 606.30 s lunar on the paired NAOJ rows. Different shadow and
disc sizes can change NAOJ classifications.

The library tests solar contacts against Earth's ellipsoid. A grazing
central path on 0985-07-20 is sensitive to lunar range at first contact.
On 1553-07-25 the lunar radius ratio 0.2725076 gives a partial eclipse,
while the canon ratio 0.2724880 on the DE sky gives a penumbral one.
The five lunar events additional to NASA are penumbral in DE too.

### Lunar eclipse details

These are library minus NASA values for paired lunar peaks within the
input range, from −1999 through 2999. The final peak returned by the
forward search is beyond the input limit. Gamma is in equatorial Earth
radii and magnitudes in lunar diameters. NASA prints four decimals
for these and tenths of a minute for durations. Convert both contact
instants to TT before subtracting and include a duration only when
both sources have that phase. A short graze is sensitive to small
changes in the position and radius of the Moon.

| Quantity | Full N | RMS / worst | 1900–2100 N | RMS / worst |
|---|---:|---:|---:|---:|
| Gamma | 12,061 | 0.00060 / 0.00215 | 459 | 0.00004 / 0.00015 |
| Penumbral magnitude | 12,061 | 0.00111 / 0.00406 | 459 | 0.00014 / 0.00035 |
| Umbral magnitude | 12,061 | 0.00110 / 0.00402 | 459 | 0.00009 / 0.00028 |
| P4 − P1, s | 12,061 | 13.97 / 386.03 | 459 | 4.45 / 34.04 |
| U4 − U1, s | 7,685 | 11.49 / 309.71 | 288 | 2.13 / 5.84 |
| U3 − U2, s | 3,479 | 11.61 / 218.16 | 166 | 2.38 / 17.81 |

At longitude zero and latitudes −0.9, 0 and +0.9 rad, compare the Moon's
altitude at each contact and greatest eclipse with `mdcMoonHorizontal`.
When the next 24 hours contain a crossing, a set before a rise implies
the Moon was up. All 175,551 visibility checks matched over 12,061 lunar eclipses.
This tests consistency with `mdcMoonRiseSet`.

### Local solar eclipses

The library solves for the topocentric Sun and Moon at a sea-level
WGS84 site. Compare raw UT1 times at the contacts and maximum in
seconds. Magnitude is in solar diameters and obscuration is a fraction
of the disc area. Each pair is RMS / worst. The site count is the
number of eclipse and location pairs.

The independent calculation projects the site into the shadow plane
using [NASA's elements](references.md#positions-calendars-and-eclipses)
and their ΔT. First compare with all 93 USNO replies on 62 eclipse
dates in 1999–2026. USNO gives visible events to tenths of a second,
uses radii of 696,000 and 1,737.4 km and describes its altitude as
refracted. The library uses the solar canon's radii and airless
pointing. The elements give the direction of the shadow axis as an
approximation to the Sun's direction. Compare azimuth modulo 360°.

| Comparison | Times | RMS / worst s | Sites | Magnitude | Obscuration |
|---|---:|---:|---:|---:|---:|
| Elements − USNO | 352 | 1.507 / 7.062 | 93 | 0.000325 / 0.000716 | 0.000437 / 0.001077 |
| Elevated − sea level | 17 | 0.925 / 1.800 | 4 | 0.000500 / 0.001000 | 0 / 0 |
| Library − USNO | 335 | 1.377 / 3.955 | 89 | 0.000363 / 0.000839 | 0.000443 / 0.001133 |
| Library − elements | 50,715 | 49.641 / 302.709 | 11,895 | 0.001572 / 0.013490 | 0.001062 / 0.011822 |
| Library − elements, 1900–2100 | 1,958 | 0.605 / 5.304 | 454 | 0.000316 / 0.000524 | 0.000813 / 0.001510 |
| Below horizon | 29 | 0.216 / 0.407 | 7 | 0.000355 / 0.000456 | 0.000595 / 0.001261 |

Elements minus USNO altitude 0.028 / 0.056° and azimuth 0.032 / 0.090°
over 352 events. Library minus USNO altitude 0.028 / 0.054° and azimuth
0.032 / 0.085° over the 335 sea-level events.

| Check | Sample | Differences |
|---|---:|---:|
| USNO visible instants missed | 335 | 0 |
| Additional visible instants | 335 | 1 |
| Unmatched global eclipses | 11,896 | 1 |
| Different local overlap | 11,895 | 0 |
| Different inner contact presence | 11,895 | 183 |

The first two rows compare the visibility bits with the same USNO
list. At 70.64552° S, 131.26288° E on 2014-04-29, the additional
bit is C3. At −0.022° airless centre altitude it still clears the
sunset threshold. USNO lists maximum and sunset but omits C3.

The full comparison uses the location of greatest eclipse for each
catalogue entry from −1999 through 2999. The local overlap check uses
the matched global events. The inner contact check uses events where
both calculations find local overlap. The unmatched global event is
−1838-04-04. Compare times only when both calculations find that
contact. In 1900–2100 the one inner
contact pair absent from the library is on 1986-10-03. The two lunar
radii used for external and internal tangency mean that near a graze
the magnitude alone cannot determine whether C2 and C3 exist.
On seven dates in 1999–2026 the elements also select one site with
all contacts below the horizon and one outside the penumbra per date.
All fourteen masks were clear. The seven misses returned NaN times.

### Effect of site height

For Munich, Albuquerque, Dallas and Barcelona in date order, subtract
USNO's sea-level times from those requested at the heights shown.
Only the sea-level answers enter the library comparison.

| Date | Height, m | Times | RMS s | Worst s |
|---|---:|---:|---:|---:|
| 1999-08-11 | 520 | 5 | 0.241 | 0.400 |
| 2023-10-14 | 1,500 | 5 | 1.686 | 1.800 |
| 2024-04-08 | 130 | 5 | 0.089 | 0.100 |
| 2026-08-12 | 10 | 2 | 0.000 | 0.000 |

### Solar maximum at the edge of a path

Local maximum is the closest approach of the two centres, held between the contacts
([definition](conventions.md)). This table shows how far the returned time moves between
neighbouring sites at the two edges where contacts appear: the edge of the partial eclipse, where
C1 and C4 begin, and the edge of the central path, where C2 and C3 begin. It covers the 46 solar
eclipses of 2010–2029 on twelve meridians each. Every edge is located to the last bit of the
latitude and then followed inward in steps of 0.25 m for 30 m.

| Move | N | RMS / worst s |
|---|---:|---:|
| Partial edge, first 0.25 m | 696 | 1.146 / 3.040 |
| Partial edge, each later 0.25 m | 82,824 | 0.081 / 1.277 |
| Across the edge of the central path | 592 | 0.145 / 0.570 |
| Central edge, first 0.25 m | 592 | 0.134 / 0.513 |
| Central edge, each later 0.25 m | 70,448 | 0.002 / 0.162 |

At the partial edge the contacts separate as the square root of the distance from the edge, so the
time changes quickly but without a jump. At the edge of the central path there is a real step of up
to 0.570 s, because C2 and C3 appear a little before or after the closest approach.

## Limits

### ΔT and calendar time

ΔT is TT − UT1. The library uses the Espenak–Meeus model. These are **sizes
of the correction**, in seconds, sampled at the Sun's 15° crossings by
approximate era. A large correction need not mean a large error.

| Era | N | RMS | Largest magnitude |
|---|---:|---:|---:|
| Start through −1001 | 24,002 | 36,047 | 46,679 |
| −1000…−1 | 24,000 | 17,919 | 25,428 |
| 0–999 | 24,000 | 6,399 | 10,584 |
| 1000–1699 | 16,800 | 678 | 1,574 |
| 1700–1899 | 4,800 | 11.23 | 17.13 |
| 1900–1999 | 2,400 | 36.19 | 63.84 |
| 2000–2055 | 1,344 | 78.94 | 105.19 |
| 2056–2100 | 1,080 | 156.70 | 204.94 |
| 2101–2499 | 9,576 | 840 | 1,459 |
| 2500 through end | 12,001 | 2,943 | 4,435 |

For an observed comparison, combine daily IERS C04 UT1 − UTC with
SOFA's TAI − UTC and TT − TAI = 32.184 s. This series runs from
1962-01-01 to 2026-11-16 in the reference data.

| Model minus observed ΔT | N | RMS s | Worst s |
|---|---:|---:|---:|
| 1962–1971 | 3,652 | 0.0463 | 0.122 |
| 1972–1999 | 10,227 | 0.0569 | 0.165 |
| 2000–2019 | 7,305 | 0.966 | 2.215 |
| 2020 through 2026-11-16 | 2,512 | 4.484 | 6.336 |

For a fixed TT event an overestimate of ΔT gives an earlier UT. USNO
does not publish the effective ΔT used in these tables. Phase differences
against USNO in 2000–2055 are 17.53 / 36.57 s (N = 2,770), rising to
53.04 / 113.63 s in 2056–2100 (N = 2,227, mean −44.11 s). Replacing the
sky with DE on the same clock gives 52.99 / 113.65 s in the latter era.
The discrepancy includes the clock assumptions of the tables. These are
comparisons of predictions. Future Earth rotation is unknown.

IMCCE prints phases to the second in UTC, so its list shows what the model
costs on a clock today. A negative mean means that the library is early.
IMCCE holds the last leap-second offset forward and does not forecast the
Earth's rotation, so the later rows compare two assumptions.

| Library minus IMCCE, phases in UTC | N | Mean s | RMS s | Worst s |
|---|---:|---:|---:|---:|
| 1972–2004 | 1,632 | +0.02 | 0.50 | 1.51 |
| 2005–2019 | 742 | −1.03 | 1.23 | 2.96 |
| 2020–2026 | 347 | −4.63 | 4.81 | 7.63 |
| 2027–2035 | 445 | −9.37 | 9.52 | 13.10 |
| 2036–2055 | 989 | −21.50 | 22.39 | 36.70 |
| 2056–2100 | 2,227 | −85.00 | 89.77 | 137.33 |

### Domain and unmeasured effects

The input interval is **−40 to +10 Julian centuries** from the engine
epoch, inclusive. On the model TT clock this is JD 990545.53952 through
2816795.05060 (−2001-12-03 to 3000-01-08 proleptic Gregorian). The
whole-century limit extends slightly beyond the nominal starting year
of NASA's ΔT polynomials. Longer DE441 coverage does not extend the API.
The small bodies need emission and search times within their JPL integrations.
See [endpoint rules](api.md#continuation-and-endpoint-rules).

These comparisons do not establish physical accuracy of the ancient or
future UT clock, the underlying JPL orbits, or Chiron's long extrapolation.
They do not measure actual visibility through weather or terrain or the
photometric brightness of earthshine.
Finite grids leave unsampled dates and sites. Near a tangent, a station,
a label boundary or a singular direction, agreement elsewhere does not
guarantee the same event, date, label or angle.

## Reproducing the figures

The references are public: JPL's DE441 file `linux_m13000p17000.441`
([export page](https://ssd.jpl.nasa.gov/planets/eph_export.html)), the IAU's
[SOFA 2023-10-11](https://www.iausofa.org/2023-10-11c), and the published
tables of USNO, NAOJ, IMCCE, NASA's eclipse canons and the Indian
Astronomical Ephemeris linked in [references](references.md).

- The [Sun and Moon generator](../tools/sunmoon/README.md#accuracy-spot-check)
  rebuilds the fits from DE441 and SOFA and checks them against an
  independent DE441 calculation.
- The [Horizons comparison](../tests/horizons/README.md) evaluates the
  library against JPL Horizons output.
- Running the [test suite](../tests/README.md) checks the library against
  pinned reference values from these sources.
- The [accuracy sweeps](../tools/accuracy/README.md) download the inputs of
  this page, check them against pinned SHA-256 digests, rerun every
  comparison and print each table in the form shown here, followed by the
  results quoted in the text. Dates, sites and sample counts that describe a
  method are not printed. A result that a test checks instead names the test suite.
