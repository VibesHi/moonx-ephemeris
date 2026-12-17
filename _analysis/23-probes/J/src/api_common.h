#pragma once
#ifndef MDC_API_COMMON_H
#define MDC_API_COMMON_H

// INTERNAL. The argument validation every public surface applies — the core's mdc.cpp and the
// astro module's astro/mdc_astro.cpp — in ONE place, so the two modules cannot drift apart on what
// they accept (moved here unchanged from mdc.cpp's anonymous namespace when the astro module was
// added; the rules themselves are documented in docs/api.md "Conventions").
#include <cmath>
#include "math/utils.h"
#include "status.h"

namespace mdc::api
{

constexpr double kPi = 3.14159265358979323846;

// Every public entry point validates its TIME argument with this: finite AND inside the supported
// domain (audit G47). NaN and +-inf fail the range comparison, so one predicate covers both, and
// no search loop can be reached with an input it cannot terminate on (audit G53).
//
// This was called `Finite` until 2026-09-03, and ValidLocation below borrowed it for longitude and
// latitude. That was correct only by accident: the time domain spans ~-1.26e11..3.16e10 seconds,
// so every physical coordinate passed it. Narrowing the time domain — under active discussion,
// _analysis/11-jpl-horizons.md section 8 — would have silently begun rejecting valid coordinates
// with no test to catch it.
inline bool ValidTime(double v)
{
    return mdc::TimeSupported(v);
}

inline bool ValidLocation(double lonRad, double latRad)
{
    // v2 range: physical values only (unlike v1's degree-wrapping quirk). Finiteness here is
    // exactly finiteness — coordinates have nothing to do with the supported time domain.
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
