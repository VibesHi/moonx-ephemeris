#pragma once
#ifndef MDC_API_COMMON_H
#define MDC_API_COMMON_H

// The core, astro and planets modules share the time check and status helpers.
// The core and astro modules also share the location check.
// See "Calling conventions" in docs/api.md.
#include <cmath>
#include "math/utils.h"
#include "status.h"

namespace mdc::api
{

constexpr double kPi = 3.14159265358979323846;

// Public entry points check each time argument against the supported interval.
// Both bounds are finite, so the range check rejects NaN and both infinities.
inline bool ValidTime(double v)
{
    return mdc::TimeSupported(v);
}

inline bool ValidLocation(double lonRad, double latRad)
{
    // Both coordinates must be finite. Their limits are independent of the time interval.
    // Longitude must be in [−π, 2π] and latitude in [−π/2, π/2] radians, endpoints included.
    return std::isfinite(lonRad) && std::isfinite(latRad) && lonRad >= -kPi && lonRad <= 2 * kPi &&
           latRad >= -kPi / 2 && latRad <= kPi / 2;
}

inline int Ok()
{
    return (int)mdc::mcStatus::Success;
}

inline int Bad()
{
    return (int)mdc::mcStatus::ArgumentRange;
}

} // namespace mdc::api

#endif
