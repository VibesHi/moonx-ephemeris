#pragma once
#ifndef MDC_PLANETS_STATIONS_H
#define MDC_PLANETS_STATIONS_H

namespace mdc::planets
{

// The apparent ecliptic longitude's rate of series `index` at `tt` (days from J2000), radians per
// day: a central difference over +-1 h with both points on the same segments
// (apparent.h, ApparentEclipticPair), so segment joins never enter. False outside the data.
bool LongitudeRate(int index, double tt, double& rateRadPerDay);

// A station: the instant the apparent ecliptic longitude's rate changes sign. `retrograde` is true
// when the motion turns retrograde (rate + to -), false when it turns direct.
struct Station
{
    double tt;
    bool retrograde;
};

// The first station strictly after `fromTt`. The rate is sampled at a per-body step shorter than
// the body's shortest retrograde or direct arc, then the sign change is solved by the Illinois method
// to kStationToleranceDays. The search spans 1.5 synodic periods, which always holds two stations.
// False if it runs out of data (or, never observed, finds no sign change).
bool NextStation(int index, double fromTt, Station& out);

// The apparent longitude's first crossing of `targetRad` in [aTt, bTt], over which the motion is
// direct and the crossing is bracketed (the retrograde-cycle shadows). False if not bracketed.
bool LongitudeCrossing(int index, double targetRad, double aTt, double bTt, double& whenTt);

// One retrograde cycle: the pre-shadow begins when the planet, still direct, first reaches the
// longitude where it will turn direct again; the post-shadow ends when, direct again, it passes the
// longitude where it turned retrograde.
struct RetrogradeCycle
{
    double shadowStartTt, stationRetrogradeTt, stationDirectTt, shadowEndTt;
    double lonStationRetrogradeRad, lonStationDirectRad;
};

// The cycle whose retrograde station is the first one strictly after `fromTt`.
bool NextRetrogradeCycle(int index, double fromTt, RetrogradeCycle& out);

// Every solver above ends when its bracket is this short: 1 s.
constexpr double kStationToleranceDays = 1.0 / 86400.0;

} // namespace mdc::planets

#endif
