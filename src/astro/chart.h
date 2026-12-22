#pragma once
#ifndef MDC_ASTRO_CHART_H
#define MDC_ASTRO_CHART_H

// Internal. Chart angles and house cusps from their spherical-astronomy definitions, on a given
// frame: `ramc` the right ascension of the meridian (local apparent sidereal time as an angle),
// `eps` the obliquity, `lat` the geographic latitude — radians. Every longitude returned is on the
// ecliptic that `eps` defines, radians in [0, 2pi). The public surface (mdc_astro.h) feeds these
// the true obliquity and apparent sidereal time of date.
#include <array>

namespace mdc::astro
{

// Paulus, chapter 23. Longitudes and topocentric solar altitude in radians.
double LotOfFortune(double asc, double moon, double sun, double altitude, int& isDay);

// Midheaven: the ecliptic point on the upper meridian (hour angle 0), tan(lambda) = tan(ramc)/cos(eps).
double MidheavenLongitude(double ramc, double eps);

// Ascendant: the ecliptic point on the eastern horizon, i.e. the one rising. It is the end of the
// line where the horizon and ecliptic planes meet that points east, which holds at every latitude:
// inside the polar circles the usual closed form returns the western end (the Descendant) for part
// of each day, and the poles need no tan(lat). Equivalently, (Ascendant - Midheaven) mod 2pi lies
// in (0, pi), except where neither end points strictly east (at the poles, and at isolated
// instants inside the polar circles): the line's first end is kept and the difference can be
// exactly 0 or pi. If the two planes coincide (zenith exactly on the ecliptic pole, a measure-zero
// instant at |lat| = pi/2 - eps) the Ascendant is taken as Midheaven + pi/2.
double AscendantLongitude(double ramc, double eps, double lat);

// Where sign k (0..11) of an equal zodiac starts when its first sign starts at `origin`. The Whole
// Sign cusps and the sign lookups both take it from here: a cusp computed any other way can differ
// in its last bit and fall in the sign before.
double SignStartLongitude(double origin, int k);

enum class HouseSystem : int
{
    Placidus = 0,
    Porphyry = 1,
    WholeSign = 2,
};

// Twelve cusps, cusps[0] = 1st house; returns the system actually used.
// - Placidus: cusps 11 and 12 lie 1/3 and 2/3 of their semi-diurnal arc east of the meridian (2/3
//   and 1/3 of it covered since rising); cusps 2 and 3 have covered 2/3 and 1/3 of their
//   semi-nocturnal arc since the lower meridian (1/3 and 2/3 left before rising). Undefined where
//   some ecliptic point never rises or sets, |lat| >= pi/2 - eps: Porphyry is used there instead.
// - Porphyry: each quadrant between the angles split into three equal arcs of longitude.
// - Placidus and Porphyry: cusp 1 = Ascendant, 4 = IC, 7 = Descendant, 10 = Midheaven; opposite cusps
//   differ by pi.
// - Whole Sign: cusp 1 = the start of the sign holding the Ascendant, the others 30 deg apart; signs
//   start at `signOrigin` (0 tropical, the ayanamsa for a sidereal zodiac), which the other
//   systems ignore.
HouseSystem HouseCusps(HouseSystem system, double ramc, double eps, double lat, double signOrigin,
                       std::array<double, 12>& cusps);

} // namespace mdc::astro

#endif
