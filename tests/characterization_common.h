// Shared scenario definitions for the engine-behavior characterization golden.
// Used by gen_characterization.cpp (writes goldens/engine_characterization.h) and
// characterization_tests.cpp (recomputes and compares). Regenerate the golden only for an
// intended change to engine output and review the diff.
//
// Instants are in engine seconds. Angles are in radians except for fields ending in `Deg`,
// which use degrees. Distances are in kilometres. GMST, LMST, GAST and LAST are in sidereal seconds.
// The golden records NaN as NAN, including absent rises and sets. CharClose matches a NaN
// only with another NaN.
#pragma once
#include "test_helpers.h"
#include "../src/mdc.h"
#include "../src/mdc_astro.h"
#include "../src/mdc_planets.h"
#include <array>
#include <cmath>
#include <iterator>

struct CharScenario {
    const char* name;
    // The UTC offset `tz` (hours) only selects the local civil day for rise and set.
    // CivilDayStart in test_helpers.h finds the start of that day.
    double t, lonDeg, latDeg, tz;
    // Outputs are doubles except for the integers `lunarDay`, `octant`, `usnoName`, `usnoPercent`,
    // `tithi` and the two names of the local civil day.
    double moonLon, moonLat, moonDistKm;
    double moonRa, moonDec;
    double sunLon, sunDistKm;
    double elong, elongPrecise;
    // Age is in days since the last new moon. Earthshine is Earth's illuminated fraction as seen
    // from the Moon.
    double phaseFraction, illumFraction, ageDays, earthshine;
    double gmst, lmst;
    double sunAlt, sunAz;
    double moonAlt, moonAz, brightLimb;
    double sunRise, sunSet, moonRise, moonSet;
    double newMoon;
    double moonSemidiam, sunSemidiam;
    int lunarDay;
    int octant;
    int usnoName, usnoPercent;
    int tithi;
    int dayAstronomical, dayAstrological;
    double tithiStart, tithiEnd;
    double civilBegin, civilEnd, upperTransit, lowerTransit;
};

struct CharPhaseEvent {
    double when;
    int kind;
};
struct CharZodiacEvent {
    double when, lonDeg;
};
struct CharOctantEvent {
    double when;
    int octant;
};

// Chart angles and house cusps at each scenario's time and place, in kCharScenarios order.
// Each cusp array runs from house 1 to house 12.
struct CharAstro {
    double gast, dpsi, deps, trueObl;
    double ramc, asc, mc;
    std::array<double, 12> placidus, porphyry, wholeSign;
    int placidusUsed;
};

// Ayanamsa, lunar nodes and apogees at each scenario's time. Rates are in radians per day.
struct CharAstroPoints {
    double ayanamsa, meanNode, meanNodeRate, trueNode, trueNodeRate;
    double meanApogee, meanApogeeRate, osculatingApogee, osculatingApogeeRate;
};

// The golden stores 16 crossing times from 2026-01-01. The first 12 are for the tropical Sun
// at 0 through 330 deg in 30 deg steps. Next come the sidereal Sun at 0 and 90 deg and the
// sidereal Moon at 0 and 120 deg.
inline void ComputeAstroCrossings(double from, std::array<double, 16>& out) {
    constexpr double kDegRad = 3.14159265358979323846 / 180.0;
    for (int k = 0; k < 12; ++k)
        (void)mdcNextSunLongitude(from, k * 30.0 * kDegRad, &out[k]);
    (void)mdcNextSunLongitudeSidereal(from, 0, 0.0, &out[12]);
    (void)mdcNextSunLongitudeSidereal(from, 0, 90.0 * kDegRad, &out[13]);
    (void)mdcNextMoonLongitudeSidereal(from, 0, 0.0, &out[14]);
    (void)mdcNextMoonLongitudeSidereal(from, 0, 120.0 * kDegRad, &out[15]);
}

// Both kinds from midnight, total and three records on the long Paris day.
// The final two next searches have no remaining time in the domain.
inline bool ComputeMoonTransits(std::array<double, 11>& out) {
    const double from = Eng(2012,10,27,22), lon = 2.3522*kDeg, lat = 48.8566*kDeg;
    MdcMoonTransitEvent events[3];
    int n;
    if (mdcMoonTransitsWindow(from,from+90000,lon,lat,events,3,&n) || n != 3) return false;
    out[2] = n;
    for (int i=0; i<3; ++i) {
        out[3+2*i] = events[i].when;
        out[4+2*i] = events[i].kind;
    }
    for (int k=0; k<=1; ++k) {
        if (mdcNextMoonTransit(from,lon,lat,k,&out[k]) ||
            mdcNextMoonTransit(10.*36525*86400,lon,lat,k,&out[9+k])) return false;
    }
    return true;
}

// One group per epoch. True offset, sign and its offset and width, four
// crossings, Moon and Sun bounds, and the void in that complete Moon stay.
inline bool ComputeFagan(std::array<double, 57>& out) {
    constexpr int model=MDC_AYANAMSA_FAGAN_BRADLEY;
    constexpr int sid=MDC_ZODIAC_SIDEREAL;
    const int bodies[]={10,1,2,4,5,6,7,8,9};
    const double angles[]={0,kPi/3,kPi/2,2*kPi/3,kPi};
    std::size_t i=0;
    for (double t : {Eng(1700,1,1),Eng(1963,1,1),Eng(2026,1,1)}) {
        int sign,moon,sun,has,body,rule;
        if (mdcAyanamsa(t,model,&out[i]) ||
            mdcZodiacPosition(t,2.1,sid,model,&sign,&out[i+2],&out[i+3]) ||
            mdcNextMoonLongitudeSidereal(t,model,0,&out[i+4]) ||
            mdcMostRecentMoonLongitudeSidereal(t,model,0,&out[i+5]) ||
            mdcNextSunLongitudeSidereal(t,model,0,&out[i+6]) ||
            mdcMostRecentSunLongitudeSidereal(t,model,0,&out[i+7]) ||
            mdcMoonSignBounds(t,sid,model,&moon,&out[i+9],&out[i+10]) ||
            mdcSunSignBounds(t,sid,model,&sun,&out[i+12],&out[i+13]) ||
            mdcMoonVoidOfCourseInSign(out[i+9],out[i+10],bodies,9,angles,5,
                                     &out[i+14],&out[i+15],&has,&body,&rule)) return false;
        out[i+1]=sign;
        out[i+8]=moon;
        out[i+11]=sun;
        out[i+16]=has;
        out[i+17]=body;
        out[i+18]=rule;
        i+=19;
    }
    return i==out.size();
}

inline bool ComputeFortune(std::array<double, 12>& out) {
    std::size_t i=0;
    for (double t : {Eng(1700,1,1),Eng(2026,6,21),Eng(2026,12,21)}) {
        for (double phi : {-.8,1.4}) {
            int flag;
            if (mdcParsFortunae(t,.71,phi,&out[i],&flag)) return false;
            out[i+1]=flag;
            i+=2;
        }
    }
    return true;
}

inline bool ComputeHouseNumbers(std::array<int, 8>& out) {
    std::size_t i=0;
    for (int system : {0,1,2,0}) {
        int used;
        double cusps[12];
        const double lat=i==6 ? 80*kDeg : 51*kDeg;
        if (mdcHouseCusps(Eng(2026,1,1),.71,lat,system,.28,cusps,&used) ||
            mdcHouseOfLongitude(2.1,cusps,&out[i]) ||
            mdcHouseOfLongitude(cusps[11],cusps,&out[i+1])) return false;
        i+=2;
    }
    return true;
}

// Start, exit, presence flag, body index and rule index, using complete
// stays for the two empty examples and two stays containing contacts.
inline bool ComputeVoidIntervals(std::array<double, 20>& out) {
    const int bodies[]={10,1,2,4,5,6,7,8,9};
    const double angles[]={0,kPi/3,kPi/2,2*kPi/3,kPi};
    std::size_t i=0;
    for (double t : {Eng(2002,8,5,16),Eng(2001,7,2,12),Eng(2026,4,26,12),Eng(2032,6,27)}) {
        int sign,has,body,rule;
        double entry,exit;
        if (mdcMoonSignBounds(t,(i/5)%2 ? 2 : 0,0,&sign,&entry,&exit)) return false;
        if (mdcMoonVoidOfCourseInSign(entry,exit,bodies,9,angles,5,&out[i],&out[i+1],
                                       &has,&body,&rule)) return false;
        out[i+2]=has;
        out[i+3]=body;
        out[i+4]=rule;
        i+=5;
    }
    return true;
}

// Each nine-field group holds a point lookup and two complete stays.
// The final four triples exercise the two missing sides at the time limits.
inline bool ComputeSignIntervals(std::array<double, 57>& out) {
    std::size_t i = 0;
    const auto stays = [&](double t, int system, int model) {
        for (auto call : {mdcMoonSignBounds,mdcSunSignBounds}) {
            int sign;
            if (call(t,system,model,&sign,&out[i+1],&out[i+2])) return false;
            out[i] = sign;
            i += 3;
        }
        return true;
    };
    for (int system : {0,1,2}) for (int model : {0,2,3}) {
        if (system!=1 && model!=0) continue;
        int sign;
        const double t=Eng(2000,1,30,12);
        if (mdcZodiacPosition(t,-2.,system,model,&sign,&out[i+1],&out[i+2])) return false;
        out[i] = sign;
        i += 3;
        if (!stays(t,system,model)) return false;
    }
    return stays(-40.*36525*86400,0,0) && stays(10.*36525*86400,2,0) && i==out.size();
}

// Previous solar roots at engine zero, at a modern date and at the lower cutoff.
inline bool ComputePreviousSunCrossings(std::array<double, 18>& out) {
    std::size_t i = 0;
    for (double t : {0., Eng(2026,1,1), -40.*36525*86400}) {
        int sign;
        if (mdcMostRecentSunLongitude(t,0,&out[i++])) return false;
        for (int model : {0,2,3})
            if (mdcMostRecentSunLongitudeSidereal(t,model,0,&out[i++])) return false;
        if (mdcMostRecentSunZodiacConstellation(t,&out[i++],&sign)) return false;
        out[i++] = sign;
    }
    return true;
}

// Projected longitude, latitude and longitude rate, both kinds, on three dates.
inline bool ComputeApogeeDirections(std::array<double, 18>& out) {
    std::size_t i = 0;
    for (double t : {Eng(1700,1,1), 0., Eng(2026,1,1)}) {
        for (int kind : {0,1}) {
            if (mdcMoonApogeeEcliptic(t,kind,&out[i],&out[i+1],&out[i+2])) return false;
            i += 3;
        }
    }
    return true;
}

// Physical phase near the 2024 solar and 2025 lunar eclipses and away from alignment.
inline bool ComputeMoonPhaseAngles(std::array<double, 4>& out) {
    std::size_t i = 0;
    for (double t : {Eng(1700,1,1), 0., Eng(2024,4,8,18), Eng(2025,3,14,7)})
        if (mdcMoonPhaseAngle(t,&out[i++])) return false;
    return true;
}

// Subsolar and sublunar coordinates, local angle and singular value at the sublunar point.
inline bool ComputeMoonOrientation(std::array<double, 18>& out) {
    std::size_t i = 0;
    for (double t : {Eng(1700,6,1), Eng(2000,1,1), Eng(2026,1,1)}) {
        if (mdcSunMoonSubpoints(t,&out[i],&out[i+1],&out[i+2],&out[i+3]) ||
            mdcMoonParallacticAngle(t,0,51.48*kDeg,&out[i+4]) ||
            mdcMoonParallacticAngle(t,out[i+2],out[i+3],&out[i+5])) return false;
        i += 6;
    }
    return true;
}

// Number, start and complete end at a short appearance and at both poles.
inline bool ComputeLunarIntervals(std::array<double, 9>& out) {
    std::size_t i = 0;
    for (double lat : {68., 90., -90.}) {
        int number;
        const double t = i == 0 ? Eng(2000,11,2) : Eng(2026,1,1);
        if (mdcLunarDayInterval(t, 0, lat*kDeg, &number, &out[i+1], &out[i+2])) return false;
        out[i] = number;
        i += 3;
    }
    return true;
}

// Solar coordinates, the two local clock changes in New York and previous
// Moon crossings. Store the sign entered in forward time.
inline void ComputeCalendar(std::array<double, 32>& out) {
    const double lon = -74.006*kDeg, lat = 40.7128*kDeg;
    std::size_t i = 0;
    for (double t : {Eng(2026, 3, 8, 5), Eng(2026, 11, 1, 4)}) {
        double to = t + (i == 0 ? 82800 : 90000);
        int n, sign;
        (void)mdcSunEquatorial(t, &out[i], &out[i+1], &out[i+2]);
        (void)mdcMoonRiseSetWindow(t, to, lon, lat, &out[i+3], &out[i+4]);
        (void)mdcSunRiseSetWindow(t, to, lon, lat, &out[i+5], &out[i+6]);
        (void)mdcLunarDayBounds(t, lon, lat, &n, &out[i+8], &out[i+9]);
        out[i+7] = n;
        (void)mdcMostRecentMoonLongitude(t, 0, &out[i+10]);
        (void)mdcMostRecentMoonLongitudeSidereal(t, 0, 0, &out[i+11]);
        (void)mdcMostRecentMoonLongitudeSidereal(t, 2, 0, &out[i+12]);
        (void)mdcMostRecentMoonLongitudeSidereal(t, 3, 0, &out[i+13]);
        (void)mdcMostRecentMoonZodiacConstellation(t, &out[i+14], &sign);
        out[i+15] = sign;
        i += 16;
    }
}

// Annular at Albuquerque, total at Dallas, partial at Barcelona and a local miss.
inline void ComputeSolarLocal(std::array<double, 72>& out) {
    constexpr double rad = 3.14159265358979323846 / 180;
    const double sites[][3] = {{Eng(2023, 10, 1), 35.1, -106.6}, {Eng(2024, 4, 1), 32.78, -96.8},
                               {Eng(2026, 8, 1), 41.39, 2.17}, {Eng(2024, 4, 1), -80, -180}};
    std::size_t i = 0;
    for (const auto& site : sites) {
        double p = 0;
        int kind = 0;
        MdcSolarLocal e{};
        (void)mdcNextSolarEclipse(site[0], &p, &kind);
        (void)mdcSolarEclipseLocal(p, site[2]*rad, site[1]*rad, &e);
        for (double v : {e.c1, e.c2, e.maximum, e.c3, e.c4, e.magnitude, e.obscuration}) out[i++] = v;
        for (double v : e.altitude) out[i++] = v;
        for (double v : e.azimuth) out[i++] = v;
        out[i++] = e.visibleMask;
    }
}

// Total, partial and penumbral, at Greenwich.
inline void ComputeLunarDetails(std::array<double, 54>& out) {
    constexpr double kDegRad = 3.14159265358979323846 / 180.0;
    double t = Eng(2026, 1, 1);
    std::size_t i = 0;
    for (int k = 0; k < 3; ++k) {
        double peak = 0;
        int kind = 0;
        MdcLunarEclipse d{};
        MdcLunarLocal l{};
        (void)mdcNextLunarEclipse(t, &peak, &kind);
        (void)mdcLunarEclipseDetails(peak, &d);
        (void)mdcLunarEclipseLocal(peak, 0, 51.48 * kDegRad, &l);
        for (double v : {d.gamma, d.penumbralMagnitude, d.umbralMagnitude, d.p1, d.u1, d.u2,
                         d.greatest, d.u3, d.u4, d.p4}) out[i++] = v;
        for (double v : l.altitude) out[i++] = v;
        out[i++] = l.visibleMask;
        t = peak + 60;
    }
}

// The golden stores the next four lunar eclipses from 2026-01-01, then the next four solar
// eclipses. Each pair holds the peak time and eclipse kind.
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

// Store 16 values per body in the order of the nine NAIF codes below. For 2026-01-01 and
// then 1700-06-01, store longitude, latitude, distance and longitude rate (radians per TT day).
// From 2026-01-01, store the next station (time, kind) and the next retrograde cycle (shadow
// start, retrograde station, direct station, shadow end, then both station longitudes in order).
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

inline void ComputeAsteroids(std::array<double, 72>& out) {
    const double t = Eng(2026, 1, 1);
    for (int i = 0; i < 4; ++i) {
        int body = 2000001+i, kind = 0, sign = 0, retro = 0, b = 0, a = 0;
        double* row = &out[18*i];
        (void)mdcPlanetEcliptic(t, body, row, row+1, row+2);
        (void)mdcPlanetLongitudeRate(t, body, row+3);
        (void)mdcNextPlanetStation(t, body, row+4, &kind);
        row[5] = kind;
        (void)mdcNextPlanetZodiacIngress(t, body, row+6, &sign, &retro);
        row[7] = sign;
        row[8] = retro;
        MdcRetrogradeCycle cycle{};
        (void)mdcNextRetrogradeCycle(t, body, &cycle);
        row[9] = cycle.shadowStart;
        row[10] = cycle.stationRetrograde;
        row[11] = cycle.stationDirect;
        row[12] = cycle.shadowEnd;
        row[13] = cycle.lonStationRetrograde;
        row[14] = cycle.lonStationDirect;
        const double angles[] = {0, kPi/2};
        (void)mdcMostRecentMoonAspect(t, &body, 1, angles, 2, row+15, &b, &a);
        (void)mdcNextMoonAspect(t, &body, 1, angles, 2, row+16, &b, &a);
        row[17] = a;
    }
}

inline void ComputeAnnualOffsets(std::array<double, 18>& out) {
    int i = 0;
    for (int model : {2, 3}) {
        for (double t : {Eng(1700, 6, 1), Eng(1912, 3, 1), Eng(2026, 1, 1)}) {
            (void)mdcAyanamsa(t, model, &out[i++]);
            (void)mdcNextSunLongitudeSidereal(t, model, 0, &out[i++]);
            (void)mdcNextMoonLongitudeSidereal(t, model, 0, &out[i++]);
        }
    }
}

// Times and both winning indices on either side of two epochs.
inline void ComputeMoonAspects(std::array<double, 12>& out) {
    const int bodies[] = {10, 1, 2, 4, 5, 6, 7, 8, 9, 2002060};
    const double angles[] = {0, 60*kDeg, 90*kDeg, 120*kDeg, kPi};
    int i = 0;
    for (double t : {Eng(1900, 1, 1), Eng(2026, 1, 1)}) {
        for (auto search : {mdcMostRecentMoonAspect, mdcNextMoonAspect}) {
            int b = -1, a = -1;
            (void)search(t, bodies, 10, angles, 5, &out[i++], &b, &a);
            out[i++] = b;
            out[i++] = a;
        }
    }
}

// Each body's next two sign changes from 2026-01-01 and from 1700-06-01, in ComputePlanets order.
// Each crossing stores the time, sign entered and retrograde flag (1 if retrograde).
// The table holds 9 bodies x 2 starts x 2 crossings x 3 values.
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

// For each planet and small body, the next two and the previous two passages of three longitudes from
// 2026-01-01, as time, target index and retrograde flag.
inline void ComputePlanetLongitudes(std::array<double, 156>& out) {
    const int bodies[] = {1, 2, 4, 5, 6, 7, 8, 9, 2002060, 2000001, 2000002, 2000003, 2000004};
    const double targets[] = {-2.5, 0.4, 5.1};
    std::size_t k = 0;
    for (int body : bodies)
        for (auto search : {mdcNextPlanetLongitude, mdcMostRecentPlanetLongitude}) {
            double t = Eng(2026, 1, 1);
            for (int n = 0; n < 2; ++n) {
                int target = 0, retrograde = 0;
                (void)search(t, body, targets, 3, &t, &target, &retrograde);
                out[k++] = t;
                out[k++] = target;
                out[k++] = retrograde;
            }
        }
}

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
    (void)mdcMoonApogee(s.t, 0, &p.meanApogee, &p.meanApogeeRate);
    (void)mdcMoonApogee(s.t, 1, &p.osculatingApogee, &p.osculatingApogeeRate);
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
    (void)mdcPhaseUsno(s.t, &s.usnoName, &s.usnoPercent);
    (void)mdcTithi(s.t, &s.tithi, &s.tithiStart, &s.tithiEnd);
    (void)mdcDayPhase(dayStart, dayStart + 86400, MDC_DAY_PHASE_ASTRONOMICAL, &s.dayAstronomical);
    (void)mdcDayPhase(dayStart, dayStart + 86400, MDC_DAY_PHASE_ASTROLOGICAL, &s.dayAstrological);
    (void)mdcSunAltitudeCrossings(dayStart, lon, lat, -6 * kDeg, &s.civilBegin, &s.civilEnd);
    (void)mdcMoonTransit(dayStart, lon, lat, &s.upperTransit, &s.lowerTransit);
}

// First `n` phase events strictly after `start`.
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

// The golden stores the first 16 octant boundaries after 2026-01-01 as (time, octant entered).
inline int ComputeOctantSequence(double from, int n, CharOctantEvent* out) {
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

// Next and previous times of ten Moon-Sun angles, from 2026-01-01.
inline void ComputeMoonElongations(std::array<double, 20>& out) {
    for (int i = 0; i < 10; ++i) {
        (void)mdcNextMoonElongation(Eng(2026, 1, 1), (i * 36 + .5) * kDeg, &out[2*i]);
        (void)mdcMostRecentMoonElongation(Eng(2026, 1, 1), (i * 36 + .5) * kDeg, &out[2*i+1]);
    }
}

// The next six perigees and apogees from 2026-01-01 and the previous six, as time, kind and distance.
inline void ComputeMoonApsides(std::array<double, 36>& out) {
    std::size_t i = 0;
    for (auto search : {mdcNextMoonApsis, mdcMostRecentMoonApsis}) {
        double t = Eng(2026, 1, 1);
        for (int j = 0; j < 6; ++j) {
            int kind = 0;
            (void)search(t, &out[i], &kind, &out[i+2]);
            out[i+1] = kind;
            t = out[i];
            i += 3;
        }
    }
}

// In kCharScenarios order, store local apparent sidereal time, the next moonrise and lunar
// day start, then the Moon's IAU constellation, 13-sign zodiac sign and offset into that sign.
struct CharSky {
    double last, nextRise, nextDayStart;
    int constellation, sign;
    double offset;
};

inline bool ComputeSky(const CharScenario& s, CharSky& sky) {
    const double lon = s.lonDeg * kDeg, lat = s.latDeg * kDeg;
    return mdcLast(s.t, lon, &sky.last) == 0 &&
           mdcMoonNextRise(s.t, lon, lat, &sky.nextRise) == 0 &&
           mdcNextLunarDayStart(s.t, lon, lat, &sky.nextDayStart) == 0 &&
           mdcConstellation(s.t, s.moonLon, s.moonLat, &sky.constellation) == 0 &&
           mdcZodiacConstellation(s.t, s.moonLon, &sky.sign, &sky.offset) == 0;
}

// For 2026-01-01 then 1700-06-01, store the 13 sign starts from Aries through Pisces,
// the Moon's next crossing of 120 degrees, then the Moon's and Sun's next entries
// into a zodiac constellation (time, sign entered).
inline const double kCharZodiacDates[] = {Eng(2026, 1, 1), Eng(1700, 6, 1)};
struct CharZodiacCrossings {
    std::array<double, 13> starts;
    double moon120, moonWhen;
    int moonSign;
    double sunWhen;
    int sunSign;
};

inline bool ComputeZodiacCrossings(double from, CharZodiacCrossings& c) {
    return mdcZodiacConstellationStarts(from, c.starts.data()) == 0 &&
           mdcNextMoonLongitude(from, 120.0 * kDeg, &c.moon120) == 0 &&
           mdcNextMoonZodiacConstellation(from, &c.moonWhen, &c.moonSign) == 0 &&
           mdcNextSunZodiacConstellation(from, &c.sunWhen, &c.sunSign) == 0;
}

// The benchmark's first 12-point chart with default rules. Store each matching pair
// in index order, followed by its rule index and signed orb.
inline bool ComputeAspects(std::array<MdcAspect, 66>& out, int& found) {
    constexpr double t = 820454464.0; // kT0 in bench/bench.cpp
    double lon[12];
    for (int i = 0; i < 12; ++i)
        lon[i] = std::fmod(t * 1e-7 * (i + 1), 2 * kPi);
    return mdcAspects(lon, 12, nullptr, 0, out.data(), out.size(), &found) == 0;
}

// Store January 2026 phases in time order (time, kind), then those strictly between
// the first and last phases. Use this build's exact event times for both open endpoints.
struct CharPhaseRange {
    int count;
    MdcPhaseEvent events[8];
};

inline bool ComputePhaseRanges(CharPhaseRange& month, CharPhaseRange& interior) {
    if (mdcPhasesInRange(Eng(2026, 1, 1), Eng(2026, 2, 1), month.events,
                         std::size(month.events), &month.count) != 0 || month.count < 2)
        return false;
    return mdcPhasesInRange(month.events[0].when, month.events[month.count - 1].when,
                            interior.events, std::size(interior.events), &interior.count) == 0;
}

// Allow for rounding differences across builds. Callers can raise the tolerance with `absTol`
// for finite-difference rates, solver times and values derived from the Sun and Moon fits.
inline bool CharClose(double got, double want, double absTol = 0.0) {
    if (std::isnan(got) && std::isnan(want)) return true;
    if (std::isnan(got) != std::isnan(want)) return false;
    const double scale = std::fmax(1.0, std::fmax(std::fabs(got), std::fabs(want)));
    return std::fabs(got - want) <= std::fmax(1e-12 * scale, absTol);
}
