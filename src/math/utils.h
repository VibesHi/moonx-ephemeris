#pragma once
#ifndef MDC_MATH_UTILS_H
#define MDC_MATH_UTILS_H

namespace mdc
{

// The engine's time origin (t = 0) is the consumer J2000 epoch 2000-01-01T11:58:56Z, which sits
// exactly this many seconds before 2000-01-01T12:00:00 UT — the origin used both by the vendored
// ephemeris (`Astronomy_TimeFromDays`, days since noon UTC) and by the IAU-1982 GMST polynomial.
// Every conversion from engine time to a UT-based scale subtracts it; see docs/time-and-coordinates.md.
constexpr double kEngineEpochToUtSeconds = 64.0;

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
