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

// Kilometres per astronomical unit (au) for lunar distances. The lunar series uses this scale
// to convert kilometres to au. MoonPos uses the same scale to express the Moon's distance
// as a fraction of 384 400 km.
//
// For the Sun's distance, mdc.cpp uses the IAU 2012 Resolution B2 value of 149 597 870.7 km per au.
// The two differ by 9 m. The lunar fit was made with this value, so changing it would move the
// Moon's computed distances.
constexpr double kKmPerAu = 1.4959787069098932e+8;

// Input times span −40 to +10 Julian centuries from the engine epoch, inclusive. These limits
// come from the published coverage of the Espenak/Meeus ΔT model, rounded to whole centuries.
// The public API returns ArgumentRange for non-finite times or times outside this interval.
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

// Radians per degree.
constexpr double Deg() noexcept
{
    return 0.78539816339744830962 / 45.0;
}

double norm(double value, double range);

} // namespace mdc

#endif
