#pragma once
#ifndef MDC_MATH_UTILS_H
#define MDC_MATH_UTILS_H

namespace mdc
{

// The engine's time origin (t = 0) is the consumer J2000 epoch 2000-01-01T11:58:56Z, which sits
// exactly this many seconds before 2000-01-01T12:00:00 UT — the origin used both by this library's
// ephemeris (math/deltat.h, days since noon UT) and by the IAU-1982 GMST polynomial. Every
// conversion from engine time to a UT-based scale subtracts it; see docs/time-and-coordinates.md.
constexpr double kEngineEpochToUtSeconds = 64.0;

// Length of the astronomical unit in kilometres, as the ephemeris in this library expresses it.
//
// This is the au the lunar series' sine-parallax is converted through (moon/lunar_series.cpp) and
// that VSOP87's radius vector is stated in (sun/solar_series.cpp), so it is also the au that
// moon/moonpos.cpp must divide back out to report the Moon's distance as a fraction of 384 400 km.
// One definition, used by all three, so the round trip is exact by construction.
//
// It is NOT the current defining value: IAU 2012 Resolution B2 fixes the au at exactly
// 149 597 870.700 km, and mdc.cpp carries that value separately for the Sun's public distance. The
// two differ by ~9 m — far below either series' accuracy — and the older value is kept here
// because the series were fitted with it; changing it would move numbers this library has measured.
constexpr double kKmPerAu = 1.4959787069098932e+8;

// Supported time domain. The ephemeris this library computes on uses the Espenak/Meeus ΔT model,
// whose published coverage is the "Five Millennium Canon of Solar Eclipses" (−1999…+3000); outside
// it the model extrapolates and no accuracy statement holds. Times beyond this range are rejected
// with ArgumentRange rather than answered with unusable numbers (audit G47; the same rule that
// makes non-finite input an error, and it also puts every internal search loop on a finite domain
// — audit G53). Expressed in Julian centuries from the engine epoch, rounded to whole centuries.
constexpr double kJulianCenturySeconds = 86400.0 * 36525.0;
constexpr double kMinSupportedTimeSeconds = -40.0 * kJulianCenturySeconds;   // ≈ year −2000
constexpr double kMaxSupportedTimeSeconds = 10.0 * kJulianCenturySeconds;    // ≈ year +3000

// True only for a finite time inside the supported domain — NaN and ±inf fail the comparison and
// are therefore rejected by the same test.
constexpr bool TimeSupported(double tSec) noexcept
{
    return tSec >= kMinSupportedTimeSeconds && tSec <= kMaxSupportedTimeSeconds;
}

double DMS(double deg, double min = 0, double sec = 0);

double HMS(double hours, double min = 0, double sec = 0);

double sec(double s);

// radians per degree; constexpr literal is bit-identical to the former atan(1)/45
constexpr double Deg() noexcept
{
    return 0.78539816339744830962 / 45.0;
}

double norm(double value, double range);

} // namespace mdc

#endif
