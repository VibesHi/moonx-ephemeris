#include "moonpos.h"
#include "../math/deltat.h"
#include "../math/utils.h"
#include "lunar_series.h"

namespace mdc
{

// Geocentric ecliptic longitude and latitude of the Moon (true ecliptic and equinox of date) and
// its distance as a fraction of the mean distance 384 400 km.
//
// Provenance: the Nautical Almanac Office's Improved Lunar Ephemeris (E. W. Brown's lunar theory)
// in the compact form published by Montenbruck & Pfleger, implemented in moon/lunar_series.cpp;
// carried from the series' own frame (ECM, the mean ecliptic of date) to ECT by the precession /
// nutation / obliquity rotations in math/frames.h. This is the UNABRIDGED series: the 14-term
// truncation this file used to carry measured mean −15″, RMS 74″, extremes ±270″ against JPL DE441
// (defect D1 / audit G6), and its transcription error in the Sun's mean-anomaly epoch (audit G51)
// died with it. See docs/moon-position.md.
//
// Time bridge as in sunpos.cpp: ut = (t_seconds − 64) / 86400, then TT via math/deltat.h. The
// vendored engine that used to compute this applied ΔT internally; the port applies it here, with
// the same Espenak/Meeus model, so the Terrestrial Time reaching the series is unchanged.
//
// NO FAILURE MODE. The chain is total: a series evaluation, three rotations and an atan2, none of
// which can fail on a finite argument, so there is no status to test and no error branch to take.
// A non-finite `time` propagates to NaN through the arithmetic exactly as it did before — and the
// public surfaces reject such times before they get here (TimeSupported, math/utils.h).
void MoonPos(double time, double& lambda, double& beta, double& distance)
{
    const double ut = (time * kJulianCenturySeconds - kEngineEpochToUtSeconds) / 86400.0;
    const MoonEcliptic moon = EclipticGeoMoon(TerrestrialTimeDays(ut));

    // The rotation reports longitude in [0, 360] INCLUSIVE; norm() keeps the documented [0, 2pi)
    // half-open range, on which the zodiac boundary arithmetic depends.
    lambda = norm(moon.lonDeg * Deg(), 360 * Deg());
    beta = moon.latDeg * Deg();
    // au -> mean-distance ratio, through the same au the series' sine-parallax was converted with
    // (kKmPerAu, math/utils.h), so the round trip is exact. (mdc.cpp's IAU-2012 astronomical unit
    // differs by 9 m and is used only for the Sun's public distance.) 384 400 km is the Moon's
    // mean distance; core.cpp, mcobject.cpp and mdc.cpp each spell the same divisor to convert
    // this ratio back into kilometres.
    distance = moon.distAu * (kKmPerAu / 384400.0);
}
} // namespace mdc
