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
   series in the Montenbruck and Pfleger formulation. `LunarArgumentFit`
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

## Perigee and apogee

`mdcNextMoonApsis` and `mdcMostRecentMoonApsis` give the times when the Moon is closest to the Earth
(perigee, kind 0) or farthest from it (apogee, kind 1), with the distance in kilometres. Over the
supported times a perigee lies 356,353 to 370,408 km away and an apogee 404,040 to 406,720 km.

The search looks for the time when the distance stops shrinking or growing. Around that time the
distance is nearly constant: ten seconds away it differs by about a centimetre. A small error of the
distance therefore moves the time by seconds. [Against JPL DE441](accuracy.md#perigee-and-apogee) the
distance is within a fraction of a kilometre and the time typically within ten seconds. Show the time to
the minute.

A full moon near perigee looks larger, and is often called a supermoon. The word was
coined in astrology, no astronomical authority defines it, and published rules differ, so the library
leaves the rule to the program. This finds the perigee and the apogee nearest to a full moon at `full`:

```c
double when[2] = {NAN, NAN}, km[2] = {NAN, NAN};   /* 0 perigee, 1 apogee */
for (int back = 0; back < 2; ++back) {
    double t = full;
    for (int i = 0; i < 2; ++i) {                  /* one of each kind on each side */
        double w, d;
        int kind;
        if (back) mdcMostRecentMoonApsis(t, &w, &kind, &d);
        else mdcNextMoonApsis(t, &w, &kind, &d);
        if (kind < 0) break;                       /* outside the supported times */
        if (isnan(when[kind]) || fabs(w - full) < fabs(when[kind] - full)) {
            when[kind] = w;
            km[kind] = d;
        }
        t = w;
    }
}
```

`mdcMoonEcliptic` gives the distance at the full moon itself, to compare with `km[0]` and `km[1]`.
A common rule asks that the Moon has come at least 90% of the way from apogee to perigee. The choice of
the two distances matters. Measured between the nearest perigee and apogee, as in
[Espenak's tables](https://astropixels.com/ephemeris/moon/fullperigee2001.html), the rule picks 1,606 of
the 4,973 new and full moons of 1900–2100. Measured between the extremes of the calendar year, as in
[Nolle's examples](https://astropro.com/features/articles/supermoon/), it picks 1,059.

## Lunar apogee on the sky

For a sky view, `mdcMoonApogeeEcliptic` gives the longitude and latitude
of the direction to the apogee and the signed rate of that longitude.
Use kind 0 for a mean orbit or kind 1 for the orbit defined by the
Moon's instantaneous geometric position and velocity. This is a geometric
point on an orbit. It has no visible disc or light-time shift of its own.

For a chart that uses the element sum Ω + ω + π, use `mdcMoonApogee`.
That angle adds a turn in the ecliptic to a turn in the orbital plane.
To plot the actual direction, rotate the point through the inclination
about the node. Its projected longitude and its rate can both change.
See the [definitions](conventions.md) and [comparison](accuracy.md#lunar-apogee).

## Choosing an output

- `mdcMoonEquatorial` rotates by true obliquity, IAU 2006 mean tilt plus
  position Δε. It returns geocentric right ascension, declination and range.
- `mdcMoonHorizontal` subtracts the sea-level WGS84 station vector. It
  returns airless altitude and azimuth of the centre. [Rise and set](rise-set.md)
  use a separate upper-limb convention.
- `mdcMoonParallacticAngle` gives the direction of the zenith measured
  from celestial north at the topocentric Moon. With north-through-east
  azimuth A, altitude h and geodetic latitude φ, the tangent-plane
  components give `atan2(−cos φ sin A, sin φ cos h − cos φ sin h cos A)`.
  Near overhead and directly underfoot, a small change of position can
  rotate the vertical substantially. See the [singular cases](conventions.md).
- `mdcSunMoonSubpoints` locates both centres on a world map. At the
  [returned site](sun-position.md#geographic-subpoints), the local vertical
  points at the body. The parallactic angle there is undefined.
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
