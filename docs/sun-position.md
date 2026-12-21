# Position of the Sun

For developers using solar coordinates or calculating seasons, this page explains
what the solar fit represents and how to reproduce it.

## Apparent position at reception

`mdcSunEcliptic` returns apparent geocentric longitude in radians on the true
ecliptic and equinox of date, and retarded distance in kilometres. The internal
solution also carries solar latitude. The horizon and equatorial rotations use
it. `mdcSunEquatorial` rotates that direction by the true obliquity
of date, retaining the same retarded distance. The core phase geometry
approximates solar latitude as zero.

[SunPos](../src/sun/sunpos.cpp) converts engine time to TT and calls
[SunBeforeNutation](../src/sun/solar_series.cpp). This evaluates a direct fit
to JPL DE441 in the mean ecliptic of date. Adding position Δψ once at reception
gives true longitude. Light time and annual aberration are already in the fit.

## What is fitted

The [generator](../tools/sunmoon/README.md) constructs each training direction
from the Earth at reception to the Sun at emission. It obtains Earth from the
Earth–Moon barycentre and geocentric Moon, converts TT to TDB, iterates light
time, applies SOFA aberration and uses the IAU 2006 Fukushima–Williams rotation.
It omits gravitational bending and Shapiro delay for this fit.

The fit removes a linear carrier `4.895 + 6283.32 t` radians from longitude,
where `t` is in Julian millennia from J2000. It draws candidate frequencies from
VSOP87B Earth rows and a Fourier analysis of the residual. It retains 216
frequencies shared by longitude, latitude and range. The VSOP87B rows supply
frequencies for fitting. The shipped apparent coordinates come from the fitted
coefficients in [solar_fit.inc](../src/sun/solar_fit.inc).

## Geographic subpoints

`mdcSunMoonSubpoints` uses each apparent right ascension minus apparent
Greenwich sidereal time for east longitude. A sea-level WGS84 vertical
generally misses the centre of the Earth. Geodetic latitude φ therefore
differs from declination δ. With geocentric distance r, prime vertical
radius N and squared eccentricity e², zero north component of the local
direction requires `r sin(φ − δ) = N e² sin φ cos φ`. Four iterations
from δ solve this for each body. The calculation shares the airless
pointing frame and ignores polar motion. The [independent check](accuracy.md#parallactic-angle-and-geographic-subpoints)
finds the nearest point on the ellipsoid in Cartesian coordinates.

## Which radius and which event

`mdcSunSemidiameter` uses `asin(695700 / distanceKm)`. Sunrise and sunset
use a fixed 16′ solar radius and 34′ refraction allowance. Pointing uses the
actual distance for parallax. See [rise and set](rise-set.md).

`mdcNextSunLongitude` and `mdcMostRecentSunLongitude` solve the
moving Sun against a fixed target in either direction. The seasonal
targets are 0°, 90°, 180° and 270° in March, June, September and December
order. Sidereal and constellation searches also move the target. All use
bracketed secant steps with midpoint fallback, apply the last correction and
stop below 0.01 s or at 30 iterations. See [longitude searches](moon-days-and-zodiac.md).

For the common frame see [time and coordinates](time-and-coordinates.md).
For the comparison with DE441, USNO and NAOJ see [accuracy](accuracy.md).
