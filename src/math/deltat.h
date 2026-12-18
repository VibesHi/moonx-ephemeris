#pragma once
#ifndef MDC_MATH_DELTAT_H
#define MDC_MATH_DELTAT_H

namespace mdc
{

// ΔT = TT − UT, in seconds, at the given UT.
//
// `ut` is days since 2000-01-01 12:00 UT (the ephemeris day number this library computes on; see
// docs/time-and-coordinates.md and kEngineEpochToUtSeconds in math/utils.h for the bridge from
// engine seconds).
//
// See "ΔT and calendar time" in docs/accuracy.md for a comparison with observed ΔT and
// the limits of ΔT forecasts.
double DeltaTSeconds(double ut);

// Terrestrial Time as a day number on the same origin as `ut`: tt = ut + ΔT/86400.
double TerrestrialTimeDays(double ut);

} // namespace mdc

#endif
