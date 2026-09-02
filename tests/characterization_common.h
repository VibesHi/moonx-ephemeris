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
    mcSetLocation(mc, s.lonDeg, s.latDeg);
    mcSetTime(mc, s.t, s.tz);
    double distDummy;
    mcGetEclipticPosition(mc, s.eclLon, s.eclLat, s.eclDist);
    mcGetEquatorialPosition(mc, s.ra, s.dec, distDummy);
    mcGetElongation(mc, s.elong);
    mcGetElongationPrecise(mc, s.elongPrecise);
    mcGetPhaseInformation(mc, s.phase, s.age, s.luminance);
    { // D3: planetshine caches at the first queried time per object — use a fresh object
        Mc fresh;
        mcSetTime(fresh, s.t, s.tz);
        mcGetRelativePlanetshine(fresh, s.planetshine);
    }
    mcGetGlobalStellarTime(mc, s.gmst);
    mcGetLocalStellarTime(mc, s.lmst);
    mcGetSunHorizontalPosition(mc, s.sunAlt, s.sunAz, s.sunDist);
    mcGetMoonHorizontalPosition(mc, s.moonAlt, s.moonAz, s.posAngle);
    mcGetSunRiseSet(mc, s.sunRise, s.sunSet);
    mcMoonGetRiseSet(mc, s.moonRise, s.moonSet);
    mcGetNewMoon(mc, s.newMoon);
    mcGetRiseCount(mc, s.riseCount);
}

// First `n` phase events from `start` (padded enumeration not applied — raw engine behavior).
inline int ComputePhaseSequence(double start, int n, CharPhaseEvent* out) {
    Mc mc;
    mcEnumeratePhases(mc, start, start + (n + 4) * kSynodicMonthSec / 4);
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
