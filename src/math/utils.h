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
