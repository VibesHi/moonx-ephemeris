#pragma once
#ifndef MDC_PLANETS_APPARENT_H
#define MDC_PLANETS_APPARENT_H

#include "../math/frames.h"

namespace mdc::planets
{

// Times are Terrestrial Time `tt`, days from J2000; TT is taken for TDB (|TDB - TT| < 1.7 ms). The
// Earth is DE441's Earth-Moon barycentre (planet_data.h) minus the core Moon's share,
// Moon / (1 + EMRAT), with DE441's Earth/Moon mass ratio.
//
// Every function below has a form taking `anchorTt`: each ephemeris lookup is then made on the
// segment it would use at anchorTt (ephemeris.h, BarycentricOn), so values at nearby times differ
// smoothly — what a derivative by central differences needs. The plain forms anchor at `tt`.

// Series `index`'s ASTROMETRIC geocentric position at `tt`: the body where it was one light time
// earlier, seen from where the Earth is now — P(t - tau) - E(t), iterated to convergence. ICRF, au.
bool Astrometric(int index, double tt, Vector3& out);
bool Astrometric(int index, double tt, double anchorTt, Vector3& out);

// The body's APPARENT geocentric position (IAU: astrometric, then light deflection by the Sun, then
// annual aberration, then precession and nutation) in the true ecliptic and equinox of date: IAU 2006
// precession with the full IAU 2000B nutation, the astro module's frame. (The core Sun and Moon use
// its 5-term truncation, up to ~0.2" away, the same for every body.) Longitude in [0, 2pi), latitude,
// radians; the distance is the light-time distance |P(t - tau) - E(t)|, km.
struct Apparent
{
    double lonRad;
    double latRad;
    double distKm;
};
bool ApparentEcliptic(int index, double tt, Apparent& out);
bool ApparentEcliptic(int index, double tt, double anchorTt, Apparent& out);

} // namespace mdc::planets

#endif
