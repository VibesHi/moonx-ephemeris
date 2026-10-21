// Shared scenario definitions for the engine-behavior characterization golden.
// Used by gen_characterization.cpp (writes goldens/engine_characterization.h) and
// characterization_tests.cpp (recomputes and compares). The golden pins CURRENT behavior, so any
// change to engine output is a deliberate, reviewed event.
//
// REBASED ONTO v2 (2026-09-03). This harness was written against the v1 object API; with v1
// removed it computes the same scenarios through the stateless `mdc*` surface. The field list
// changed with it, and the changes are all deletions of things v1 alone had:
//   - `age`/`luminance`/`planetshine` were v1's own documented formulas (phase*29.53, sin^2(e/2),
//     luminance^1.25). v2's `ageDays` is the real elapsed-time-since-new-moon definition and
//     `earthshine` is the physical quantity, so those columns are NOT continuations of the old
//     ones and must not be compared across the rebase.
//   - `posAngle` was v1's quadrant-ambiguous acos form; `brightLimb` is v2's atan2 replacement.
//   - `lmst` briefly went with v1 and came back: mdcLmst was added 2026-09-03 so that removing
//     the deprecated surface would not silently drop a real capability. Same value as before.
// Distances are now KILOMETRES throughout (v1 reported the Moon as a fraction of 384 400 km and
// the Sun in au), so those columns changed units as well as values.
#pragma once
#include "test_helpers.h"
#include "../src/mdc.h"
#include "../src/mdc_astro.h"
#include "../src/mdc_planets.h"
#include <array>
#include <cmath>

struct CharScenario {
    const char* name;
    // inputs. `tz` only selects which civil day the rise/set window covers.
    double t, lonDeg, latDeg, tz;
    // outputs (all doubles; NAN = engine returned NaN)
    double moonLon, moonLat, moonDistKm;
    double moonRa, moonDec;
    double sunLon, sunDistKm;
    double elong, elongPrecise;
    double phaseFraction, illumFraction, ageDays, earthshine;
    double gmst, lmst;
    double sunAlt, sunAz;
    double moonAlt, moonAz, brightLimb;
    double sunRise, sunSet, moonRise, moonSet;
    double newMoon;
    double moonSemidiam, sunSemidiam;   // added at 3.1.0 (_analysis/15)
    int lunarDay;
    int octant;                         // added at 3.1.0 (_analysis/15)
};

struct CharPhaseEvent {
    double when;
    int kind;
};
struct CharZodiacEvent {
    double when, lonDeg;
};
struct CharOctantEvent {   // added at 3.1.0 (_analysis/15)
    double when;
    int octant;
};

// ASTRO module (3.2.0, _analysis/16 sections 13-14), at each scenario's instant and place. A
// separate table appended to the golden, so every pre-3.2.0 line of it stays byte-identical.
struct CharAstro {
    double gast, dpsi, deps, trueObl;
    double ramc, asc, mc;
    std::array<double, 12> placidus, porphyry, wholeSign;
    int placidusUsed;
};

// The astro module's points (_analysis/16 section 15): a third table, so the two before it stay
// byte-identical.
struct CharAstroPoints {
    double ayanamsa, meanNode, meanNodeRate, trueNode, trueNodeRate;
};

// The astro module's crossings (_analysis/16 section 16), from 2026-01-01: the Sun at every 30 deg,
// then the sidereal Sun at 0 and 90 deg and the sidereal Moon at 0 and 120 deg. A fourth table.
inline void ComputeAstroCrossings(double from, std::array<double, 16>& out) {
    constexpr double kDegRad = 3.14159265358979323846 / 180.0;
    for (int k = 0; k < 12; ++k)
        (void)mdcNextSunLongitude(from, k * 30.0 * kDegRad, &out[k]);
    (void)mdcNextSunLongitudeSidereal(from, 0, 0.0, &out[12]);
    (void)mdcNextSunLongitudeSidereal(from, 0, 90.0 * kDegRad, &out[13]);
    (void)mdcNextMoonLongitudeSidereal(from, 0, 0.0, &out[14]);
    (void)mdcNextMoonLongitudeSidereal(from, 0, 120.0 * kDegRad, &out[15]);
}

// The astro module's eclipses (_analysis/16 section 18), from 2026-01-01: the next four lunar, then the
// next four solar, as (peak, kind). A fifth table.
inline void ComputeAstroEclipses(double from, std::array<double, 16>& out) {
    for (int solar = 0; solar < 2; ++solar) {
        double t = from;
        for (int k = 0; k < 4; ++k) {
            double peak = 0;
            int kind = 0;
            (void)(solar ? mdcNextSolarEclipse(t, &peak, &kind) : mdcNextLunarEclipse(t, &peak, &kind));
            out[solar * 8 + 2 * k] = peak;
            out[solar * 8 + 2 * k + 1] = kind;
            t = peak + 60.0;
        }
    }
}

// The planets module (_analysis/16 sections 22-23), every body (NAIF 1 2 4 5 6 7 8 9, Chiron 2002060):
// at 2026-01-01 and 1700-06-01 its longitude, latitude, distance and longitude rate; from 2026-01-01
// its next station (instant, kind) and next retrograde cycle (shadow start, the two stations, shadow
// end, the two station longitudes). 16 values per body, bodies in that order. A sixth table.
inline void ComputePlanets(std::array<double, 144>& out) {
    const int bodies[] = {1, 2, 4, 5, 6, 7, 8, 9, 2002060};
    const double at[] = {Eng(2026, 1, 1), Eng(1700, 6, 1)};
    for (int b = 0; b < 9; ++b) {
        double* v = &out[16 * b];
        for (int i = 0; i < 2; ++i) {
            (void)mdcPlanetEcliptic(at[i], bodies[b], &v[4 * i], &v[4 * i + 1], &v[4 * i + 2]);
            (void)mdcPlanetLongitudeRate(at[i], bodies[b], &v[4 * i + 3]);
        }
        int kind = 0;
        (void)mdcNextPlanetStation(at[0], bodies[b], &v[8], &kind);
        v[9] = kind;
        MdcRetrogradeCycle c{};
        (void)mdcNextRetrogradeCycle(at[0], bodies[b], &c);
        const double cycle[] = {c.shadowStart, c.stationRetrograde, c.stationDirect, c.shadowEnd,
                                c.lonStationRetrograde, c.lonStationDirect};
        for (int k = 0; k < 6; ++k)
            v[10 + k] = cycle[k];
    }
}

// Since 3.3.0: each body's next two sign changes from 2026-01-01 and from 1700-06-01 (instant, sign
// entered, 1 if retrograde): 9 bodies x 2 starts x 2 crossings x 3 values.
inline void ComputePlanetIngress(std::array<double, 108>& out) {
    const int bodies[] = {1, 2, 4, 5, 6, 7, 8, 9, 2002060};
    const double at[] = {Eng(2026, 1, 1), Eng(1700, 6, 1)};
    std::size_t k = 0;
    for (int body : bodies)
        for (double from : at)
            for (int n = 0; n < 2; ++n) {
                double when = 0;
                int sign = 0, retrograde = 0;
                (void)mdcNextPlanetZodiacIngress(from, body, &when, &sign, &retrograde);
                out[k++] = when;
                out[k++] = sign;
                out[k++] = retrograde;
                from = when + 60.0;
            }
}

// CivilDayStart lives in testing.h, shared with the rest of the suite.

inline void ComputeAstro(const CharScenario& s, CharAstro& a) {
    const double lon = s.lonDeg * kDeg, lat = s.latDeg * kDeg;
    double meanObl = 0;
    int used = 0;
    (void)mdcGast(s.t, &a.gast);
    (void)mdcNutation(s.t, &a.dpsi, &a.deps, &meanObl, &a.trueObl);
    (void)mdcChartAngles(s.t, lon, lat, &a.ramc, &a.asc, &a.mc);
    (void)mdcHouseCusps(s.t, lon, lat, 0, 0.0, a.placidus.data(), &a.placidusUsed);
    (void)mdcHouseCusps(s.t, lon, lat, 1, 0.0, a.porphyry.data(), &used);
    (void)mdcHouseCusps(s.t, lon, lat, 2, 0.0, a.wholeSign.data(), &used);
}

inline void ComputeAstroPoints(const CharScenario& s, CharAstroPoints& p) {
    (void)mdcAyanamsa(s.t, 0, &p.ayanamsa);
    (void)mdcMoonNode(s.t, 0, &p.meanNode, &p.meanNodeRate);
    (void)mdcMoonNode(s.t, 1, &p.trueNode, &p.trueNodeRate);
}

inline void ComputeScenario(CharScenario& s) {
    const double lon = s.lonDeg * kDeg, lat = s.latDeg * kDeg;
    const double dayStart = CivilDayStart(s.t, s.tz);

    (void)mdcMoonEcliptic(s.t, &s.moonLon, &s.moonLat, &s.moonDistKm);
    (void)mdcMoonEquatorial(s.t, &s.moonRa, &s.moonDec, &s.moonDistKm);
    (void)mdcSunEcliptic(s.t, &s.sunLon, &s.sunDistKm);
    (void)mdcElongation(s.t, &s.elong);
    (void)mdcElongationPrecise(s.t, &s.elongPrecise);
    (void)mdcPhaseInfo(s.t, &s.phaseFraction, &s.illumFraction);
    (void)mdcMoonAge(s.t, &s.ageDays);
    (void)mdcEarthshine(s.t, &s.earthshine);
    (void)mdcGmst(s.t, &s.gmst);
    (void)mdcLmst(s.t, lon, &s.lmst);
    (void)mdcSunHorizontal(s.t, lon, lat, &s.sunAlt, &s.sunAz);
    (void)mdcMoonHorizontal(s.t, lon, lat, &s.moonAlt, &s.moonAz);
    (void)mdcMoonBrightLimbAngle(s.t, lon, lat, &s.brightLimb);
    (void)mdcSunRiseSet(dayStart, lon, lat, &s.sunRise, &s.sunSet);
    (void)mdcMoonRiseSet(dayStart, lon, lat, &s.moonRise, &s.moonSet);
    (void)mdcMostRecentNewMoon(s.t, &s.newMoon);
    (void)mdcMoonSemidiameter(s.t, &s.moonSemidiam);
    (void)mdcSunSemidiameter(s.t, &s.sunSemidiam);
    (void)mdcLunarDayNumber(s.t, lon, lat, &s.lunarDay);
    (void)mdcPhaseOctant(s.t, &s.octant);
}

// First `n` phase events at or after `start`.
inline int ComputePhaseSequence(double start, int n, CharPhaseEvent* out) {
    int i = 0;
    double from = start;
    while (i < n) {
        double when = 0;
        int kind = -1;
        if (mdcNextPhaseAfter(from, &when, &kind) != 0) break;
        out[i++] = {when, kind};
        from = when + 60;   // past the solver tolerance, so the next call cannot re-find this one
    }
    return i;
}

inline int ComputeZodiacSequence(double from, int n, CharZodiacEvent* out) {
    int i = 0;
    while (i < n) {
        double when = 0, boundary = 0;
        if (mdcNextZodiacIngress(from, &when, &boundary) != 0) break;
        out[i++] = {when, boundary / kDeg};
        from = when + 60;
    }
    return i;
}

inline int ComputeOctantSequence(double from, int n, CharOctantEvent* out) {   // 3.1.0
    int i = 0;
    while (i < n) {
        double when = 0;
        int octant = -1;
        if (mdcNextOctantAfter(from, &when, &octant) != 0) break;
        out[i++] = {when, octant};
        from = when + 60;
    }
    return i;
}

// Tolerant compare: same-machine regeneration is bit-identical. The relative 1e-12 absorbs the
// last-bit drift of other builds (no FMA contraction at -O0 and in WebAssembly, another libm) and
// nothing more: 0.8 ms on a 2026 instant, 4e-10 deg on a longitude, 0.4 mm on the Moon's distance.
// So any real change of an output fails, e.g. the 0.3 s 3.2.0's DE441 corrections moved phase
// instants by. (Until 2026-10-21 it was 1e-9, which let ~0.8 s of an instant through.)
// `absTol` widens it for the few outputs whose method amplifies that drift, sized to the method, not
// the drift: a finite-difference rate, or an instant a solver brackets to 1 s.
inline bool CharClose(double got, double want, double absTol = 0.0) {
    if (std::isnan(got) && std::isnan(want)) return true;
    if (std::isnan(got) != std::isnan(want)) return false;
    const double scale = std::fmax(1.0, std::fmax(std::fabs(got), std::fabs(want)));
    return std::fabs(got - want) <= std::fmax(1e-12 * scale, absTol);
}
