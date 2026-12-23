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

// The first station strictly after `fromTt`. The step limit is 1.5 mean synodic periods divided by
// the body's scan step, rounded up; 1.5 synodic periods always contain two stations. The scan stops
// at the first zero rate or sign change and refines a sign change by the Illinois method. False if
// a rate is unavailable, refinement fails or the scan reaches its limit without finding a station.
bool NextStation(int index, double fromTt, Station& out);

// The apparent longitude's crossing of `targetRad` in [aTt, bTt) during direct motion (a retrograde
// cycle's shadow boundary). The signed offset from `targetRad`, wrapped to [-pi, pi], must be <= 0
// at `aTt` and > 0 at `bTt`. False if the bracket is invalid, data are missing or refinement fails.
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
// False if the search cannot find the retrograde and direct stations in order, evaluate their
// longitudes or find both shadow crossings.
bool NextRetrogradeCycle(int index, double fromTt, RetrogradeCycle& out);

// A sign change: the apparent ecliptic longitude crosses a multiple of 30 degrees. `sign` (0 Aries ..
// 11 Pisces) is the sign the body is in just after `tt`; `retrograde` is true when the longitude is
// decreasing there (the body moves back into the previous sign).
struct Ingress
{
    double tt;
    int sign;
    bool retrograde;
};

// The first sign change strictly after `fromTt`, in either direction of motion. The search skips
// intervals where the body's rate bound rules out a crossing. Elsewhere it finds stations as
// NextStation does and splits scan steps there. On each monotonic piece it targets the next boundary
// in the direction of motion; a piece that starts exactly on a boundary targets the next one, not
// that one. Turning back short of
// a boundary does not count as a crossing. False if data are missing, the crossing is not bracketed,
// refinement of a station or crossing fails or the search reaches its limit.
bool NextZodiacIngress(int index, double fromTt, Ingress& out);

// The first time after `tSec` (engine seconds) when the apparent longitude reaches one of `count` targets in
// [-pi, 2*pi], or the last time before it for direction -1. A target reached at that time is
// `target`, the lowest index if there are several, and `retrograde` is the direction of motion.
// Every target is solved between two points that do not depend on tSec: the ends of a scan step, a
// station or the edge of the data. That gives an event one time from every start and in both directions.
// `when` can lie outside the domain. False if tSec is outside the data or the search leaves the
// domain or the data.
bool LongitudeEvent(int index, double tSec, int direction, const double* targets, int count, double& when,
                    int& target, bool& retrograde);

// Bracket width tolerance for refinement (1 s). An exact zero also ends refinement successfully.
// Refinement fails if an evaluation fails or the bracket is still too wide at the iteration limit.
constexpr double kStationToleranceDays = 1.0 / 86400.0;

} // namespace mdc::planets

#endif
