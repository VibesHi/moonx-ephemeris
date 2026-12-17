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
// Series `index`'s ASTROMETRIC geocentric position at `tt`: the body where it was one light time
// earlier, seen from where the Earth is now — P(t - tau) - E(t), iterated to convergence. ICRF, au.
bool Astrometric(int index, double tt, Vector3& out);

// The Sun's position from the Earth's centre at `tt`, ICRF, au: the vector the light deflection below
// uses, taken from the core's DE441 Sun fit with the aberration removed.
bool SunFromEarth(double tt, Vector3& out);

// The body's APPARENT geocentric position (IAU: astrometric, then light deflection by the Sun, then
// annual aberration, then the frame bias, precession and nutation) in the true ecliptic and equinox of
// date. Uses the shared position frame. Longitude in [0, 2pi), latitude in radians, distance
// |P(t - tau) - E(t)|, km.
struct Apparent
{
    double lonRad;
    double latRad;
    double distKm;
};
bool ApparentEcliptic(int index, double tt, Apparent& out);

// Two apparent places for a derivative by differences, at ttA and ttB near anchorTt: every Earth
// lookup on the segment it would use at anchorTt (ephemeris.h, BarycentricOn), and the body's on the
// one segment the first point's light-time-corrected lookup uses. So the two values come from the
// same polynomials, and a segment join never enters the difference.
bool ApparentEclipticPair(int index, double ttA, double ttB, double anchorTt, Apparent& a, Apparent& b);

} // namespace mdc::planets

#endif
