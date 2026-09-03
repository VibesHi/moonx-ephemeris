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
// KNOWN LIMITATION, measured and recorded (audit G57, README "Accuracy status"): this model reads
// +5.87 s high for 2026 and drifts to +23.78 s by 2050. It is kept here unchanged because the port
// is a transcription, not a re-derivation; replacing it is its own decision
// (_analysis/09-port-vs-vendor.md, "Open question").
double DeltaTSeconds(double ut);

// Terrestrial Time as a day number on the same origin as `ut`: tt = ut + ΔT/86400.
double TerrestrialTimeDays(double ut);

} // namespace mdc

#endif
