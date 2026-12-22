# Time and coordinates

For callers converting a timestamp or comparing positions with another service,
this guide identifies the time scale, origin and rotation behind each result.

## From a timestamp to TT

Engine time is seconds since **2000-01-01 11:58:56 UTC**. Subtract
`946727936` from ordinary Unix seconds. This is a whole-second convention.
At the epoch TT − UTC was 64.184 s, so the origin is 0.184 s later than
J2000.0 TT. Use the exact engine offset of 64 s in the following conversion.

```text
u  = (t − 64) / 86400              UT days from JD 2451545.0
tt = u + DeltaTSeconds(u) / 86400  TT days from JD 2451545.0
```

The input supplies UT1 for rotation. A UTC timestamp approximates UT1 and
leaves DUT1 (UT1 − UTC) uncorrected. The [ΔT routine](../src/math/deltat.cpp)
approximates TT − UT1 with the Espenak–Meeus piecewise polynomials. Its
decimal year is `2000 + (u − 14) / 365.24217`. It omits the
optional correction tied to the lunar theory in the eclipse canons.

When a search supplies the next input, keep the engine seconds for
[continuation](api.md#continuation-and-endpoint-rules). At a larger
epoch offset, adjacent engine times can map to the same floating-point
timestamp. Converting that timestamp back cannot recover which one
the search returned.

**Apply ΔT only once.** For a comparison at a specified TT, solve the two
equations above for `t`. Start at `u = tt` and repeatedly set
`u = tt − DeltaTSeconds(u) / 86400`, then use `t = 86400 u + 64`.
JPL vector data use TDB, Barycentric Dynamical Time, which stays within 2 ms of TT. The fit generator and independent reference convert
TT to TDB. The input API takes neither Julian dates nor TDB.

The input interval is [−126230400000, 31557600000] engine seconds. The
[accuracy page](accuracy.md) gives ΔT by era and the shorter span of the five small bodies.
The library has no time zone or civil calendar. The nominal rise/set window
is 86,400 seconds, clipped at the upper time limit.
For a civil day with a clock change, convert both UTC endpoints to
engine seconds and pass them to `mdcMoonRiseSetWindow` or
`mdcSunRiseSetWindow`.

## Which nutation applies

Both paths use IAU 2006 mean obliquity. Their nutation arguments differ.

| Quantity | Nutation |
|---|---|
| Apparent positions, chart angles, houses, nodes, apogee, ayanamsas, constellations and local sky | **Position nutation**. The 77 IAU 2000B rows with IERS polynomial arguments and the IAU 2006 adjustment |
| `mdcNutation`, `mdcGast`, `mdcLast` | **IAU 2000B**. Linear arguments and fixed planetary offsets as in SOFA `iauNut00b` |
| `mdcGmst`, `mdcLmst` | Mean sidereal time, independent of nutation |

[Bias and precession](../src/math/frames.cpp) use the Fukushima–Williams
angles γ̄, φ̄, ψ̄ and εA. In SOFA's rotation convention the matrix from ICRF
to the mean equator of date is `R1(−εA) R3(−ψ̄) R1(φ̄) R3(γ̄)`. Adding Δψ
to ψ̄ and Δε to εA gives the true equatorial rotation. For a mean-equinox
ecliptic direction of date, add Δψ to longitude and use εA + Δε when
rotating to the equator. In particular, reconstructing a position with
`mdcNutation` can give a different answer. Position nutation approximates
IAU 2006/2000A with a shorter series.

## Sidereal clocks and the horizon

The public mean clocks use the IAU 1982 expression. The apparent clocks
use Earth rotation angle minus the equation of the origins, evaluated
with the public IAU 2000B nutation. Local time adds east longitude and
wraps to one turn. Sidereal clocks return seconds in [0, 86400).
Multiply by 2π/86400 to obtain radians.

The chart's meridian right ascension uses the apparent rotation with
**position** nutation. It can therefore differ from `mdcLast` converted
to radians. The core horizon uses Earth rotation angle plus a fitted
GAST − ERA correction and east longitude. The [generator](../tools/sunmoon/README.md)
derives this correction from SOFA.

Observers supply geodetic latitude, positive north. For airless pointing,
the library subtracts the sea-level WGS84 observer position from the
geocentric vector and resolves it along east, north and up. Azimuth runs
eastward from north and is undefined at the zenith and nadir. The model
omits polar motion, observer height, terrain and weather. See the separate
[upper-limb thresholds](rise-set.md) and [primary references](references.md).
