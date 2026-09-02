// Shared scenario definitions for the engine-behavior characterization golden.
// Used by gen_characterization.cpp (writes goldens/engine_characterization.h) and
// characterization_tests.cpp (recomputes and compares). The golden pins CURRENT behavior —
// bugs included — so any change to engine output is a deliberate, reviewed event.
#pragma once
#include "test_helpers.h"
#include <cmath>

struct CharScenario {
    const char* name;
    // inputs
    double t, lonDeg, latDeg, tz;
    // outputs (all doubles; NAN = engine returned NaN)
    double eclLon, eclLat, eclDist;
    double ra, dec;
    double elong, elongPrecise;
    double phase, age, luminance, planetshine;
    double gmst, lmst;
    double sunAlt, sunAz, sunDist;
    double moonAlt, moonAz, posAngle;
    double sunRise, sunSet, moonRise, moonSet;
    double newMoon;
    int riseCount;
};

struct CharPhaseEvent {
    double when;
    int kind;
};
struct CharZodiacEvent {
    double when, lonDeg;
};

inline void ComputeScenario(CharScenario& s) {
    Mc mc;
    (void)mcSetLocation(mc, s.lonDeg, s.latDeg);
    (void)mcSetTime(mc, s.t, s.tz);
    double distDummy;
    (void)mcGetEclipticPosition(mc, s.eclLon, s.eclLat, s.eclDist);
    (void)mcGetEquatorialPosition(mc, s.ra, s.dec, distDummy);
    (void)mcGetElongation(mc, s.elong);
    (void)mcGetElongationPrecise(mc, s.elongPrecise);
    (void)mcGetPhaseInformation(mc, s.phase, s.age, s.luminance);
    { // D3: planetshine caches at the first queried time per object — use a fresh object
        Mc fresh;
        (void)mcSetTime(fresh, s.t, s.tz);
        (void)mcGetRelativePlanetshine(fresh, s.planetshine);
    }
    (void)mcGetGlobalStellarTime(mc, s.gmst);
    (void)mcGetLocalStellarTime(mc, s.lmst);
    (void)mcGetSunHorizontalPosition(mc, s.sunAlt, s.sunAz, s.sunDist);
    (void)mcGetMoonHorizontalPosition(mc, s.moonAlt, s.moonAz, s.posAngle);
    (void)mcGetSunRiseSet(mc, s.sunRise, s.sunSet);
    (void)mcMoonGetRiseSet(mc, s.moonRise, s.moonSet);
    (void)mcGetNewMoon(mc, s.newMoon);
    (void)mcGetRiseCount(mc, s.riseCount);
}

// First `n` phase events from `start` (padded enumeration not applied — raw engine behavior).
inline int ComputePhaseSequence(double start, int n, CharPhaseEvent* out) {
    Mc mc;
    (void)mcEnumeratePhases(mc, start, start + (n + 4) * kSynodicMonthSec / 4);
    int i = 0;
    while (i < n) {
        double when = 0;
        int kind = -1;
        if (mcNextPhase(mc, when, kind) != 0) break;
        out[i++] = {when, kind};
    }
    return i;
}

inline int ComputeZodiacSequence(double from, int n, CharZodiacEvent* out) {
    Mc mc;
    int i = 0;
    while (i < n) {
        double when = 0, lon = 0;
        if (mcGetNextMoonZodiacLon(mc, from, when, lon) != 0) break;
        out[i++] = {when, lon / kDeg};
        from = when + 60;
    }
    return i;
}

// Tolerant compare: same-machine regeneration is bit-identical; the small relative tolerance
// only absorbs libm ulp differences if the suite ever runs on another platform.
inline bool CharClose(double got, double want) {
    if (std::isnan(got) && std::isnan(want)) return true;
    if (std::isnan(got) != std::isnan(want)) return false;
    const double scale = std::fmax(1.0, std::fmax(std::fabs(got), std::fabs(want)));
    return std::fabs(got - want) <= 1e-9 * scale;
}
