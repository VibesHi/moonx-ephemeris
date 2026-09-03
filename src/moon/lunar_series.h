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

// Evaluates the lunar series at `centuriesTt`, Julian centuries of Terrestrial Time from J2000
// (i.e. tt / 36525, with tt the day number math/deltat.h produces).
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
// ACCURACY — MEASURED against JPL Horizons at pinned Terrestrial Time, 2026-09-03
// (_analysis/11-jpl-horizons.md; this supersedes the "roughly 1″ … over several centuries" and
// "~10 km" figures this comment carried before, both of which came from the source publication
// rather than from any measurement made here):
//   longitude RMS  0.82″ in the 2000s — but the error is a PARABOLA centred near J2000:
//                  1.47″ at 1900, 2.10″ at 2100, 5.99″ at 1800, 7.33″ at 2200, 14.12″ at 1700.
//                  The ~1″ figure holds for roughly 1900–2100 and NOT for "several centuries".
//   latitude  RMS  0.27″–1.69″ over 1700–2300.
//   distance  RMS  29.2 km, flat at every century sampled (mean −10.5 km) — a stable systematic,
//                  about 3× the "~10 km" previously claimed.
// Beyond 1700–2300 nothing is measured, and the parabola implies the domain edges are far worse.
//
// Still far better than the 14-term truncation this library shipped before (defect D1 / audit G6:
// mean −15″, RMS 74″ against JPL DE441). NOTE (audit G11, _analysis/11 §4): this series carries a
// ≈ +0.70″ modern-era longitude bias that happens to cancel the light-time correction this
// library does not apply — so applying light-time alone makes agreement WORSE near J2000.
//
// NO ALLOCATION, NO STATE. Every call builds its own working context on the stack; the routine is
// a pure function of its argument and is safe to call concurrently.
LunarSeries CalcLunarSeries(double centuriesTt);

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
MoonEcliptic EclipticGeoMoon(double tt);

} // namespace mdc

#endif
