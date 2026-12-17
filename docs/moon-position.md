# Position of the Moon

For developers using lunar directions, distances or a sky display, this page
explains the model and which corrections each output includes.

## Direction and range

`mdcMoonEcliptic` returns the Moon's apparent geocentric longitude and
latitude on the true ecliptic and equinox of date, in radians. **Direction
includes light time. Distance is the geometric Earth–Moon separation at
reception**, in kilometres. The same range determines the lunar semidiameter,
`asin(1737.4 / distanceKm)`, and enters the parallax calculation.

[MoonBeforeNutation](../src/moon/lunar_series.cpp) combines two calculations
at Terrestrial Time.

1. `CalcLunarSeries` evaluates a compact Brown / Improved Lunar Ephemeris
   series in the Montenbruck and Pfleger formulation. `LunarArgumentCorrection`
   adjusts mean longitude, anomaly, argument of latitude, elongation and
   the factor on the Sun's anomaly. Periodic terms produce longitude,
   latitude and distance.
2. [lunar_fit.inc](../src/moon/lunar_fit.inc) adds a fit to the residual
   against JPL DE441. Its targets are apparent direction at the mean equinox
   of date and geometric range. The fit includes slow terms and 304 harmonics
   with time-dependent sine and cosine amplitudes.

The training calculation iterates the emission time, applies aberration and
uses the IAU 2006 Fukushima–Williams frame. At run time the library adds
position nutation in longitude once. See [regenerating the fits](../tools/sunmoon/README.md)
for the sampling grids, frequency selection, packing and input checksums.

## Choosing an output

- `mdcMoonEquatorial` rotates by true obliquity, IAU 2006 mean tilt plus
  position Δε. It returns geocentric right ascension, declination and range.
- `mdcMoonHorizontal` subtracts the sea-level WGS84 station vector. It
  returns airless altitude and azimuth of the centre. [Rise and set](rise-set.md)
  use a separate upper-limb convention.
- `mdcMoonBrightLimbAngle` uses the pre-parallax Sun and Moon in the local
  horizon frame. It measures the tangent direction toward the Sun from the
  direction toward the zenith, positive toward increasing azimuth. Its
  `atan2` result is in (−π, π]. The angle becomes poorly determined near
  alignment or the zenith. A drawing based on fully topocentric directions
  can have a different orientation.
- [Phases and new moon](phases-and-new-moon.md) use the apparent longitudes
  of both bodies. The osculating [node](api.md) uses the lunar position
  vector and central differences for velocity and acceleration.

See [time and coordinates](time-and-coordinates.md) for the rotation
conventions and [accuracy](accuracy.md) for the size of the residuals.
