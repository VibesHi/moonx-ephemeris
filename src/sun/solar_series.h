#pragma once
#ifndef MDC_SUN_SOLAR_SERIES_H
#define MDC_SUN_SOLAR_SERIES_H

#include "../math/frames.h"

namespace mdc
{

// The Earth's heliocentric position from the planetary series, in the frame the series itself
// produces: heliocentric ecliptic spherical coordinates referred to the dynamical ecliptic and
// equinox of J2000. Nothing here is rotated, precessed or nutated.
//
// This file is called `solar_series` and holds an EARTH series on purpose: the Sun's geocentric
// position is the Earth's heliocentric position negated, so the Earth's orbit *is* the solar
// theory. Nothing outside this file needs the Earth as such.
struct SolarSeries
{
    double lonRad;   // heliocentric ecliptic longitude L, radians — NOT normalized to [0, 2π)
    double latRad;   // heliocentric ecliptic latitude B, radians
    double radiusAu; // heliocentric distance R, astronomical units
};

// Evaluates the Earth series at `millenniaTt`, Julian millennia of Terrestrial Time from J2000
// (i.e. tt / 365250, with tt the day number math/deltat.h produces — millennia, not the centuries
// the lunar series takes, because that is the argument this theory is expressed in).
//
// THE MODEL. VSOP87 — P. Bretagnon and G. Francou, "Planetary theories in rectangular and
// spherical variables: VSOP87 solutions", Astronomy & Astrophysics 202 (1988), 309 — in its
// spherical form (L, B, R referred to the dynamical equinox of J2000), evaluated as
// Σ_s t^s · Σ_i A cos(B + C·t).
//
// TRUNCATION, stated plainly: this is NOT the full VSOP87 Earth solution. VSOP87 publishes many
// thousands of Earth terms; what is tabulated here is 51 of them (28+3+1 in longitude, 0+2 in
// latitude, 14+2+1 in radius). The truncation is the one the ephemeris this file is transcribed
// from selected, and its stated design bound is **1 arcminute** of heliocentric position. That
// bound is the design claim for this function — it is a truncated series, not the reference theory.
//
// THAT BOUND IS NOW VERIFIED, and it is very conservative. Measured against JPL Horizons at pinned
// Terrestrial Time on 2026-09-03 (_analysis/11-jpl-horizons.md), the apparent geocentric solar
// longitude never exceeds **1.08″ RMS** in any century from 1700 to 2300 — about 55× inside the
// quoted 1 arcminute (1.14″ at 2200 since 3.2.0's DE441 corrections, docs/accuracy.md section 1).
// Distance RMS is 607–814 km. Previously this comment said the bound was "quoted, not verified"; it
// is now measured, over 19 923 epochs.
//
// NO ALLOCATION, NO STATE. The tables are read-only; the routine is a pure function of its
// argument and is safe to call concurrently.
SolarSeries CalcEarthSeries(double millenniaTt);

// The latitude the truncation above is missing, radians, to be ADDED to its B (same argument, same
// frame). Since 3.2.0. Seven rows fitted to JPL DE441 (tests/gen_de441_earth.py, _analysis/16
// section 19): without them the Earth's latitude is +288" off at -2000, with them 0.53" RMS over
// -2000...-1500 and 0.19" RMS in 2020-2030. Kept apart from CalcEarthSeries so that function stays the
// checkable transcription it is (tests/oracle_tests.cpp).
double EarthLatitudeCorrection(double millenniaTt);

// The same for the series' longitude L, radians, to be ADDED to it. Since 3.2.0; four rows fitted to
// DE441 the same way (_analysis/16 section 20): the longitude drift, -31.7" mean at -2000...-1500,
// goes to 2.2" RMS there; 2020-2030 stays 0.63" RMS (planetary terms the truncation lacks).
double EarthLongitudeCorrection(double millenniaTt);

// The Earth's heliocentric position as a Cartesian vector in EQJ (the J2000 mean equator and
// equinox), in au: the series above with both corrections added, converted from spherical to
// rectangular and rotated out of the VSOP87 dynamical frame into FK5/J2000.
Vector3 EarthHeliocentricEqj(double tt);

// The Sun's geocentric position in ECT: the TRUE ecliptic and equinox of date.
struct SolarEcliptic
{
    double lonDeg; // ecliptic longitude, degrees in [0, 360]
    double latDeg; // ecliptic latitude, degrees in [−90, +90]
    double distAu; // geocentric distance, au — the length of vecAu
    Vector3 vecAu; // the same position as an ECT Cartesian vector, au
};

// The Sun's GEOMETRIC geocentric position at Terrestrial Time `tt` (days from J2000): where the
// Sun actually is at that instant, with no correction for the time its light takes to arrive.
// A pure function of TT — it is the half of the chain that carries no dependence on ΔT, which is
// what lets it be verified against the reference ephemeris independently of the time scale.
//
// Chain: heliocentric Earth (EQJ) → negate → geocentric Sun (EQJ) → precess to the mean equator of
// date (EQM) → nutate to the true equator of date (EQD) → rotate to the ecliptic with the TRUE
// obliquity (ECT).
SolarEcliptic GeometricSunEcliptic(double tt);

// The Sun's APPARENT geocentric position, at Universal Time `ut` (days from 2000-01-01 12:00 UT —
// the same day number math/deltat.h takes).
//
// "Apparent" is the whole point of this entry: it evaluates the Sun's position one light travel
// time — 1/c in au/day, ≈499 s — EARLIER than `ut`, which is where the Sun is seen to be rather
// than where it is. Omitting that step biases every derived instant (equinoxes, solstices, lunar
// phases) early by about 8 minutes, and its absence in this library's previous solar series was
// defect D2 / audit G9 (+29.8″ mean error, no aberration term at all).
//
// WHY THIS TAKES UT AND NOT TT. The retardation is subtracted from UT and Terrestrial Time is then
// re-derived from the shifted UT — tt' = TerrestrialTimeDays(ut − 1/c) — rather than subtracted
// from TT directly. That is what the ephemeris being transcribed does, and the two are not the
// same: ΔT changes across those 499 s, and doing the subtraction in TT instead moves the Sun's
// longitude by up to 1.7·10⁻⁵ arcsec (measured on the port's oracle harness, worst near −2000).
// Tiny — but 17× the harness's own gate, and this is a transcription and not a re-derivation, so
// the structure is preserved exactly.
SolarEcliptic ApparentSunEcliptic(double ut);

} // namespace mdc

#endif
