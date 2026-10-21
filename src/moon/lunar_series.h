#pragma once
#ifndef MDC_MOON_LUNAR_SERIES_H
#define MDC_MOON_LUNAR_SERIES_H

namespace mdc
{

// The Moon's geocentric position from the lunar series, in the frame the series itself produces:
// ECM, the MEAN ecliptic and equinox of date. Nothing here is precessed or nutated.
struct LunarSeries
{
    double lonRad; // geocentric ecliptic longitude λ, radians in [0, 2π)
    double latRad; // geocentric ecliptic latitude β, radians
    double distAu; // geocentric distance, astronomical units
};

// Offsets to the series' mean arguments l0 (mean longitude), l (mean anomaly), F (argument of
// latitude) and D (mean elongation), radians, ADDED after their published polynomials.
struct LunarArgumentOffsets
{
    double l0, l, f, d;
    double e; // added to the eccentricity factor of the Sun's anomaly
};

// Evaluates the lunar series at `centuriesTt`, Julian centuries of Terrestrial Time from J2000
// (i.e. tt / 36525, with tt the day number math/deltat.h produces), with `offsets` added to its mean
// arguments. All zero is the Improved Lunar Ephemeris exactly as transcribed — the case
// tests/oracle_tests.cpp compares with the reference engine bit for bit; the library's Moon passes
// LunarArgumentCorrection(T).
//
// THE MODEL. This is the Nautical Almanac Office's *Improved Lunar Ephemeris* (1954), itself a
// tabulation of E. W. Brown's lunar theory, in the compact form published by O. Montenbruck and
// T. Pfleger, *Astronomy on the Personal Computer* (Springer), whose Turbo Pascal MoonPos routine
// is the direct ancestor of the code in lunar_series.cpp — the Pascal array bounds and the
// argument names L0/L/LS/F/D survive in it deliberately, so the transcription stays checkable
// against the published listing.
//
// The series sums 104 periodic terms in the four fundamental arguments (l, l′, F, D) for
// longitude, latitude-amplitude and sine-parallax; 10 further terms for the latitude's N
// component; long-period corrections to the arguments themselves; and 11 planetary terms in
// longitude.
//
// ACCURACY. As published, the series' error is a PARABOLA centred near J2000 — measured against JPL
// Horizons 2026-09-03 (_analysis/11-jpl-horizons.md): longitude RMS 0.82" in the 2000s, 14.1" at 1700,
// 3 089" at -2000 (against DE441). Since 3.2.0 the library adds DE441-fitted offsets to the mean
// arguments (LunarArgumentCorrection below; _analysis/16 section 21), and the drift is gone:
//   longitude RMS  0.8-1.3" in every century 1700-2300 against Horizons; 1.0-2.3" in every 500 years
//                  of the domain against DE441.
//   latitude  RMS  0.32-0.37" over 1700-2300; up to 4.0" at -2000, which is a tilt of the frame's
//                  ecliptic of date, not the series.
//   distance  mean -10.5 km, RMS 10.6 km against DE441's geometric range in every era (before 3.2.0 up
//                  to 429 km RMS at -2000: the offsets to l and D move every parallax term). Against
//                  Horizons' observer "delta" it reads 29.2 km RMS, but delta is the light-time-
//                  aberrated range, ~27 km RMS from the geometric one: a convention, not series error.
// Figures per era: docs/moon-position.md section 7. Still far better than the 14-term truncation this
// library shipped before (defect D1 / audit G6: mean −15″, RMS 74″ against JPL DE441).
// NOTE (audit G11, _analysis/11 §4): the series
// carries a near-constant ≈ -0.85" longitude offset against DE441's geometric Moon that happens to
// stand in for the light-time correction this library does not apply — so applying light-time alone
// makes agreement with apparent positions WORSE near J2000.
//
// NO ALLOCATION, NO STATE. Every call builds its own working context on the stack; the routine is
// a pure function of its arguments and is safe to call concurrently.
LunarSeries CalcLunarSeries(double centuriesTt, const LunarArgumentOffsets& offsets);

// The offsets the library applies (since 3.2.0): the DE441 correction described above.
LunarArgumentOffsets LunarArgumentCorrection(double centuriesTt);

// The Moon's geocentric position in ECT: the TRUE ecliptic and equinox of date.
struct MoonEcliptic
{
    double lonDeg; // ecliptic longitude, degrees in [0, 360]
    double latDeg; // ecliptic latitude, degrees in [−90, +90]
    double distAu; // geocentric distance, astronomical units (the series' own value, unrotated)
};

// Wraps CalcLunarSeries in the frame chain that carries its ECM output to ECT, at Terrestrial Time
// `tt` (days from J2000): spherical → Cartesian → mean obliquity to the mean equator of date →
// nutation to the true equator of date → true obliquity back to the ecliptic. The distance is a
// scalar and passes through the rotations unchanged, so it is returned as the series computed it.
// The one-argument form is the library's Moon (LunarArgumentCorrection); the other takes explicit
// offsets, for the transcription gate and the fit (tests/gen_de441_moon.cpp).
MoonEcliptic EclipticGeoMoon(double tt);
MoonEcliptic EclipticGeoMoon(double tt, const LunarArgumentOffsets& offsets);

} // namespace mdc

#endif
