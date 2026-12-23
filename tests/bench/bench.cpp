// This harness measures public API call times for docs/performance.md. Run it separately
// from the test suite as described in tests/bench/README.md.
//
// Each timed batch makes kIters calls with a different input on each call. To limit the effect
// of scheduling delays, the harness reports the average time per call in the fastest of kReps
// batches. It prints a running sum of results to keep the compiler from removing the calls.
// Usage: bench [TEXT]   time only the cases whose name contains TEXT
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "src/mdc.h"
#include "src/mdc_astro.h"
#include "src/mdc_planets.h"

namespace
{
constexpr int kIters = 20000;
constexpr int kReps = 7;
constexpr double kPi = 3.14159265358979323846;
constexpr double kDay = 86400.0;

// Start time (2025-12-31 12:00 UTC) in engine seconds and default location (Greenwich).
constexpr double kT0 = 820454464.0;
const double kLon = 0.0 * kPi / 180.0;
const double kLat = 51.48 * kPi / 180.0;

double gSink = 0.0;

// Skip NaN so a scan that finds no event leaves the running sum unchanged.
inline void Sink(double v)
{
    if (v == v) gSink += v;
}

// Cycle through successive eclipses, keeping the global search out of the timer.
std::vector<double> EclipsePeaks(int (*next)(double, double*, int*))
{
    std::vector<double> peaks;
    double t = kT0;
    for (int i = 0; i < 32; ++i)
    {
        double p = 0;
        int k = 0;
        next(t, &p, &k);
        peaks.push_back(p);
        t = p + 60;
    }
    return peaks;
}

struct Row
{
    std::string name;
    double nsPerCall;
    int callsPerIter;
};
std::vector<Row> gRows;
const char* gOnly = "";

// Each timed batch passes the same sequence of evenly spaced times to `f`.
template <typename F> void Time(const char* name, F f, int callsPerIter = 1)
{
    if (!std::strstr(name, gOnly)) return;
    // Warm up each case before timing to exclude cold-cache and first-touch costs.
    for (int i = 0; i < kIters / 10; ++i) f(kT0 + i * 13.0 * kDay);

    double best = 1e300;
    for (int rep = 0; rep < kReps; ++rep)
    {
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < kIters; ++i) f(kT0 + i * 27.321582 * kDay / 1000.0);
        const auto end = std::chrono::steady_clock::now();
        const double ns =
            (double)std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
        if (ns < best) best = ns;
    }
    gRows.push_back({name, best / kIters, callsPerIter});
}
} // namespace

int main(int argc, char** argv)
{
    if (argc > 1) gOnly = argv[1];
    double a = 0, b = 0, c = 0;
    int n = 0;

    Time("mdcGmst", [&](double t) { mdcGmst(t, &a); Sink(a); });
    Time("mdcLmst", [&](double t) { mdcLmst(t, kLon, &a); Sink(a); });
    Time("mdcMoonEcliptic", [&](double t) { mdcMoonEcliptic(t, &a, &b, &c); Sink(a); });
    Time("mdcSunEcliptic", [&](double t) { mdcSunEcliptic(t, &a, &b); Sink(a); });
    Time("mdcMoonEquatorial", [&](double t) { mdcMoonEquatorial(t, &a, &b, &c); Sink(a); });
    Time("mdcSunEquatorial", [&](double t) { mdcSunEquatorial(t, &a, &b, &c); Sink(a); });
    Time("mdcElongation", [&](double t) { mdcElongation(t, &a); Sink(a); });
    Time("mdcElongationPrecise", [&](double t) { mdcElongationPrecise(t, &a); Sink(a); });
    Time("mdcMoonSemidiameter", [&](double t) { mdcMoonSemidiameter(t, &a); Sink(a); });
    Time("mdcSunSemidiameter", [&](double t) { mdcSunSemidiameter(t, &a); Sink(a); });
    Time("mdcPhaseOctant", [&](double t) {
        int o = 0;
        mdcPhaseOctant(t, &o);
        Sink((double)o);
    });
    Time("mdcPhaseUsno", [&](double t) {
        int o = 0, p = 0;
        mdcPhaseUsno(t, &o, &p);
        Sink((double)(o + p));
    });
    Time("mdcDayPhase (astronomical)", [&](double t) {
        int p = 0;
        mdcDayPhase(t, t + kDay, MDC_DAY_PHASE_ASTRONOMICAL, &p);
        Sink((double)p);
    });
    Time("mdcDayPhase (astrological)", [&](double t) {
        int p = 0;
        mdcDayPhase(t, t + kDay, MDC_DAY_PHASE_ASTROLOGICAL, &p);
        Sink((double)p);
    });
    Time("mdcTithi", [&](double t) {
        int n = 0;
        double s = 0, e = 0;
        mdcTithi(t, &n, &s, &e);
        Sink((double)n + s + e);
    });
    Time("mdcPhaseInfo", [&](double t) { mdcPhaseInfo(t, &a, &b); Sink(a); });
    Time("mdcMoonPhaseAngle", [&](double t) { mdcMoonPhaseAngle(t, &a); Sink(a); });
    Time("mdcEarthshine", [&](double t) { mdcEarthshine(t, &a); Sink(a); });
    Time("mdcMoonHorizontal", [&](double t) { mdcMoonHorizontal(t, kLon, kLat, &a, &b); Sink(a); });
    Time("mdcSunHorizontal", [&](double t) { mdcSunHorizontal(t, kLon, kLat, &a, &b); Sink(a); });
    Time("mdcMoonParallacticAngle", [&](double t) { mdcMoonParallacticAngle(t, kLon, kLat, &a); Sink(a); });
    Time("mdcSunMoonSubpoints", [&](double t) {
        double lat;
        mdcSunMoonSubpoints(t, &a, &b, &c, &lat);
        Sink(a+b+c+lat);
    });
    Time("mdcMoonBrightLimbAngle",
         [&](double t) { mdcMoonBrightLimbAngle(t, kLon, kLat, &a); Sink(a); });

    // --- Astro and planets modules (mdc_astro.h and mdc_planets.h) ---
    Time("mdcNutation", [&](double t) {
        double d = 0;
        mdcNutation(t, &a, &b, &c, &d);
        Sink(a);
    });
    Time("mdcGast", [&](double t) { mdcGast(t, &a); Sink(a); });
    Time("mdcLast", [&](double t) { mdcLast(t, kLon, &a); Sink(a); });
    Time("mdcParsFortunae", [&](double t) {
        int isDay;
        mdcParsFortunae(t, kLon, kLat, &a, &isDay); Sink(a);
    });
    Time("mdcChartAngles", [&](double t) {
        mdcChartAngles(t, kLon, kLat, &a, &b, &c);
        Sink(b);
    });
    double natal[12];
    int houseSystem;
    mdcHouseCusps(kT0, kLon, kLat, 0, 0.0, natal, &houseSystem);
    Time("mdcHouseOfLongitude", [&](double t) {
        int house;
        mdcHouseOfLongitude(std::fmod((t-kT0)/1e7,2*kPi), natal, &house); Sink(house);
    });
    Time("mdcHouseCusps (Placidus)", [&](double t) {
        double cusps[12];
        int used = 0;
        mdcHouseCusps(t, kLon, kLat, 0, 0.0, cusps, &used);
        Sink(cusps[10]);
    });
    Time("mdcHouseCusps (Placidus, 66 N)", [&](double t) {
        double cusps[12];
        int used = 0;
        mdcHouseCusps(t, kLon, 66.0 * kPi / 180.0, 0, 0.0, cusps, &used);
        Sink(cusps[10]);
    });
    Time("mdcAyanamsa", [&](double t) { mdcAyanamsa(t, 0, &a); Sink(a); });
    for (const int model : {1, 2, 3}) {
        // Move the grid back a century to interpolate the printed tables.
        constexpr double century = 36525 * kDay;
        const std::string suffix = model==1 ? " (Fagan-Bradley)" : model==2 ? " (KP)" : " (Raman)";
        Time(model==2 ? "mdcAyanamsa (Krishnamurti)" : ("mdcAyanamsa"+suffix).c_str(), [&](double t) {
            mdcAyanamsa(t-century, model, &a); Sink(a);
        });
        Time(("mdcNextSunLongitudeSidereal"+suffix).c_str(), [&](double t) {
            mdcNextSunLongitudeSidereal(t-century, model, 2.1, &a); Sink(a);
        });
        Time(("mdcNextMoonLongitudeSidereal"+suffix).c_str(), [&](double t) {
            mdcNextMoonLongitudeSidereal(t-century, model, 2.1, &a); Sink(a);
        });
        Time(("mdcMostRecentMoonLongitudeSidereal"+suffix).c_str(), [&](double t) {
            mdcMostRecentMoonLongitudeSidereal(t-century, model, 2.1, &a); Sink(a);
        });
        Time(("mdcMostRecentSunLongitudeSidereal"+suffix).c_str(), [&](double t) {
            mdcMostRecentSunLongitudeSidereal(t-century, model, 2.1, &a); Sink(a);
        });
    }
    Time("mdcMoonNode (mean)", [&](double t) { mdcMoonNode(t, 0, &a, &b); Sink(a); });
    Time("mdcMoonNode (true)", [&](double t) { mdcMoonNode(t, 1, &a, &b); Sink(a); });
    Time("mdcMoonApogee (mean)", [&](double t) { mdcMoonApogee(t, 0, &a, &b); Sink(a); });
    Time("mdcMoonApogee (osculating)", [&](double t) { mdcMoonApogee(t, 1, &a, &b); Sink(a); });
    Time("mdcMoonApogeeEcliptic (mean)", [&](double t) { mdcMoonApogeeEcliptic(t, 0, &a, &b, &c); Sink(a); });
    Time("mdcMoonApogeeEcliptic (osculating)", [&](double t) { mdcMoonApogeeEcliptic(t, 1, &a, &b, &c); Sink(a); });
    Time("mdcNextSunLongitude (search)", [&](double t) { mdcNextSunLongitude(t, 2.1, &a); Sink(a); });
    Time("mdcNextSunLongitudeSidereal (search)",
         [&](double t) { mdcNextSunLongitudeSidereal(t, 0, 2.1, &a); Sink(a); });
    Time("mdcNextMoonLongitudeSidereal (search)",
         [&](double t) { mdcNextMoonLongitudeSidereal(t, 0, 2.1, &a); Sink(a); });
    Time("mdcConstellation", [&](double t) {
        int i = 0;
        mdcConstellation(t, 4.0, 0.05, &i);
        Sink(i);
    });
    struct ZodiacCase { const char* name; int system, model; };
    const ZodiacCase zodiacs[] = {{"tropical",0,0},{"Lahiri",1,0},{"Fagan-Bradley",1,1},
                                  {"KP",1,2},{"Raman",1,3},{"astronomical",2,0}};
    for (const auto& z : zodiacs) {
        const auto label = [&](const char* name) { return std::string(name)+" ("+z.name+")"; };
        int sign;
        Time(label("mdcZodiacPosition").c_str(), [&](double t) {
            mdcZodiacPosition(t,4.0,z.system,z.model,&sign,&a,&b); Sink(sign+a+b);
        });
        Time(label("mdcMoonSignBounds").c_str(), [&](double t) {
            mdcMoonSignBounds(t,z.system,z.model,&sign,&a,&b); Sink(sign+a+b);
        });
        Time(label("mdcSunSignBounds").c_str(), [&](double t) {
            mdcSunSignBounds(t,z.system,z.model,&sign,&a,&b); Sink(sign+a+b);
        });
    }
    Time("mdcZodiacConstellation", [&](double t) {
        int s = 0;
        mdcZodiacConstellation(t, 4.0, &s, &a);
        Sink(a);
    });
    Time("mdcZodiacConstellationStarts", [&](double t) {
        double starts[13];
        mdcZodiacConstellationStarts(t, starts);
        Sink(starts[7]);
    });
    Time("mdcNextSunZodiacConstellation (search)", [&](double t) {
        int s = 0;
        mdcNextSunZodiacConstellation(t, &a, &s);
        Sink(a);
    });
    Time("mdcNextMoonZodiacConstellation (search)", [&](double t) {
        int s = 0;
        mdcNextMoonZodiacConstellation(t, &a, &s);
        Sink(a);
    });
    Time("mdcNextLunarEclipse (search)", [&](double t) {
        int k = 0;
        mdcNextLunarEclipse(t, &a, &k);
        Sink(a);
    });
    const auto lunar = EclipsePeaks(mdcNextLunarEclipse);
    std::size_t lunarIndex = 0;
    Time("mdcLunarEclipseDetails", [&](double) {
        MdcLunarEclipse e{};
        mdcLunarEclipseDetails(lunar[lunarIndex++ % lunar.size()], &e);
        Sink(e.p1);
    });
    Time("mdcLunarEclipseLocal", [&](double) {
        MdcLunarLocal e{};
        mdcLunarEclipseLocal(lunar[lunarIndex++ % lunar.size()], kLon, kLat, &e);
        Sink(e.altitude[3]);
    });
    Time("mdcNextSolarEclipse (search)", [&](double t) {
        int k = 0;
        mdcNextSolarEclipse(t, &a, &k);
        Sink(a);
    });
    const auto solar = EclipsePeaks(mdcNextSolarEclipse);
    std::size_t solarIndex = 0;
    Time("mdcSolarEclipseLocal", [&](double) {
        MdcSolarLocal e{};
        mdcSolarEclipseLocal(solar[solarIndex++ % solar.size()], kLon, kLat, &e);
        Sink(e.magnitude);
    });
    const int bodies[] = {10, 1, 2, 4, 5, 6, 7, 8, 9};
    const double angles[] = {0, kPi/3, kPi/2, 2*kPi/3, kPi};
    Time("mdcMoonVoidOfCourseInSign (9 x 5)", [&](double t) {
        int has,body,angle;
        mdcMoonVoidOfCourseInSign(t,t+2*86400.,bodies,9,angles,5,&a,&b,&has,&body,&angle);
        Sink(a+b+has+body+angle);
    });
    Time("mdcMostRecentMoonAspect (9 x 5)", [&](double t) {
        int body = 0, angle = 0;
        mdcMostRecentMoonAspect(t, bodies, 9, angles, 5, &a, &body, &angle);
        Sink(a);
    });
    Time("mdcNextMoonAspect (9 x 5)", [&](double t) {
        int body = 0, angle = 0;
        mdcNextMoonAspect(t, bodies, 9, angles, 5, &a, &body, &angle);
        Sink(a);
    });
    Time("mdcPlanetEcliptic (Mercury)", [&](double t) {
        mdcPlanetEcliptic(t, 1, &a, &b, &c);
        Sink(a);
    });
    Time("mdcPlanetEcliptic (Jupiter)", [&](double t) {
        mdcPlanetEcliptic(t, 5, &a, &b, &c);
        Sink(a);
    });
    Time("mdcPlanetLongitudeRate (Venus)", [&](double t) {
        mdcPlanetLongitudeRate(t, 2, &a);
        Sink(a);
    });
    Time("mdcNextPlanetStation (Mercury, search)", [&](double t) {
        int k = 0;
        mdcNextPlanetStation(t, 1, &a, &k);
        Sink(a);
    });
    Time("mdcNextPlanetStation (Mars, search)", [&](double t) {
        int k = 0;
        mdcNextPlanetStation(t, 4, &a, &k);
        Sink(a);
    });
    Time("mdcNextRetrogradeCycle (Mars, search)", [&](double t) {
        MdcRetrogradeCycle cy{};
        mdcNextRetrogradeCycle(t, 4, &cy);
        Sink(cy.shadowEnd);
    });
    Time("mdcPlanetEcliptic (Chiron)", [&](double t) {
        mdcPlanetEcliptic(t, 2002060, &a, &b, &c);
        Sink(a);
    });
    Time("mdcPlanetEcliptic (Pallas)", [&](double t) {
        mdcPlanetEcliptic(t, 2000002, &a, &b, &c); Sink(a);
    });
    Time("mdcNextPlanetStation (Ceres)", [&](double t) {
        mdcNextPlanetStation(t, 2000001, &a, &n); Sink(a);
    });
    Time("mdcNextPlanetZodiacIngress (Vesta)", [&](double t) {
        int retro = 0;
        mdcNextPlanetZodiacIngress(t, 2000004, &a, &n, &retro); Sink(a);
    });
    Time("mdcNextPlanetStation (Chiron, search)", [&](double t) {
        int k = 0;
        mdcNextPlanetStation(t, 2002060, &a, &k);
        Sink(a);
    });
    Time("mdcNextPlanetZodiacIngress (Mercury, search)", [&](double t) {
        int g = 0, r = 0;
        mdcNextPlanetZodiacIngress(t, 1, &a, &g, &r);
        Sink(a);
    });
    Time("mdcNextPlanetZodiacIngress (Pluto, search)", [&](double t) {
        int g = 0, r = 0;
        mdcNextPlanetZodiacIngress(t, 9, &a, &g, &r);
        Sink(a);
    });
    {
        // 288 longitudes, spread over the circle.
        double targets[288];
        for (int j = 0; j < 288; ++j) targets[j] = std::fmod(j * 1.7, 2 * kPi);
        int j = 0, r = 0;
        Time("mdcNextPlanetLongitude (Mercury, 1 target)", [&](double t) {
            mdcNextPlanetLongitude(t, 1, targets + 1, 1, &a, &j, &r); Sink(a);
        });
        Time("mdcNextPlanetLongitude (Mercury, 288 targets)", [&](double t) {
            mdcNextPlanetLongitude(t, 1, targets, 288, &a, &j, &r); Sink(a);
        });
        Time("mdcNextPlanetLongitude (Pluto, 1 target)", [&](double t) {
            mdcNextPlanetLongitude(t, 9, targets + 1, 1, &a, &j, &r); Sink(a);
        });
        Time("mdcNextPlanetLongitude (Pluto, 288 targets)", [&](double t) {
            mdcNextPlanetLongitude(t, 9, targets, 288, &a, &j, &r); Sink(a);
        });
        Time("mdcMostRecentPlanetLongitude (Mercury, 288 targets)", [&](double t) {
            mdcMostRecentPlanetLongitude(t, 1, targets, 288, &a, &j, &r); Sink(a);
        });
    }
    Time("mdcAspects (12 points, default set)", [&](double t) {
        double lon[12];
        for (int i = 0; i < 12; ++i)
            lon[i] = std::fmod(t * 1e-7 * (i + 1), 2 * kPi);
        MdcAspect out[66];
        mdcAspects(lon, 12, nullptr, 0, out, 66, &n);
        Sink((double)n);
    });
    Time("mdcHouseCusps (Porphyry)", [&](double t) {
        double cusps[12];
        int used = 0;
        mdcHouseCusps(t, kLon, kLat, 1, 0.0, cusps, &used);
        Sink(cusps[10]);
    });

    // --- Core searches and scans ---
    Time("mdcMoonAge (search)", [&](double t) { mdcMoonAge(t, &a); Sink(a); });
    Time("mdcMostRecentNewMoon (search)", [&](double t) { mdcMostRecentNewMoon(t, &a); Sink(a); });
    Time("mdcNextPhaseAfter (search)", [&](double t) {
        int k = 0;
        mdcNextPhaseAfter(t, &a, &k);
        Sink(a);
    });
    Time("mdcNextOctantAfter (search)", [&](double t) {
        int o = 0;
        mdcNextOctantAfter(t, &a, &o);
        Sink(a);
    });
    Time("mdcNextMoonElongation (search)",
         [&](double t) { mdcNextMoonElongation(t, 2.1, &a); Sink(a); });
    Time("mdcMostRecentMoonElongation", [&](double t) { mdcMostRecentMoonElongation(t, 2.1, &a); Sink(a); });
    Time("mdcNextMoonApsis (search)", [&](double t) { mdcNextMoonApsis(t, &a, &n, &b); Sink(a + b); });
    Time("mdcMostRecentMoonApsis", [&](double t) { mdcMostRecentMoonApsis(t, &a, &n, &b); Sink(a + b); });
    Time("mdcNextZodiacIngress (search)",
         [&](double t) { mdcNextZodiacIngress(t, &a, &b); Sink(a); });
    Time("mdcNextMoonLongitude (search)",
         [&](double t) { mdcNextMoonLongitude(t, 2.1, &a); Sink(a); });
    Time("mdcMostRecentMoonLongitude", [&](double t) { mdcMostRecentMoonLongitude(t, 2.1, &a); Sink(a); });
    Time("mdcMostRecentSunLongitude", [&](double t) { mdcMostRecentSunLongitude(t, 2.1, &a); Sink(a); });
    Time("mdcMostRecentSunLongitudeSidereal (Lahiri)", [&](double t) {
        mdcMostRecentSunLongitudeSidereal(t, 0, 2.1, &a); Sink(a);
    });
    Time("mdcMostRecentSunZodiacConstellation", [&](double t) {
        mdcMostRecentSunZodiacConstellation(t, &a, &n); Sink(a);
    });
    Time("mdcMostRecentMoonLongitudeSidereal", [&](double t) {
        mdcMostRecentMoonLongitudeSidereal(t, 0, 2.1, &a); Sink(a);
    });
    Time("mdcMostRecentMoonZodiacConstellation", [&](double t) {
        mdcMostRecentMoonZodiacConstellation(t, &a, &n); Sink(a);
    });
    // One synodic month holds four principal phases, or five when the window catches one twice.
    Time("mdcPhasesInRange (one month)", [&](double t) {
        MdcPhaseEvent ev[8];
        mdcPhasesInRange(t, t + 29.530589 * kDay, ev, 8, &n);
        Sink(ev[0].when);
    });
    Time("mdcMoonRiseSet (scan)",
         [&](double t) { mdcMoonRiseSet(t, kLon, kLat, &a, &b); Sink(a); });
    Time("mdcSunRiseSet (scan)", [&](double t) { mdcSunRiseSet(t, kLon, kLat, &a, &b); Sink(a); });
    Time("mdcMoonRiseSetWindow (23 h)", [&](double t) {
        mdcMoonRiseSetWindow(t, t+82800, kLon, kLat, &a, &b); Sink(a);
    });
    Time("mdcSunRiseSetWindow (25 h)", [&](double t) {
        mdcSunRiseSetWindow(t, t+90000, kLon, kLat, &a, &b); Sink(a);
    });
    Time("mdcLunarDayBounds", [&](double t) { mdcLunarDayBounds(t, kLon, kLat, &n, &a, &b); Sink(a); });
    Time("mdcLunarDayInterval", [&](double t) { mdcLunarDayInterval(t, kLon, kLat, &n, &a, &b); Sink(b); });
    Time("mdcLunarDayInterval (pole)", [&](double t) {
        mdcLunarDayInterval(t, kLon, kPi/2, &n, &a, &b);
        Sink(b);
    });
    Time("mdcSunAltitudeCrossings (civil)", [&](double t) {
        mdcSunAltitudeCrossings(t, kLon, kLat, -kPi / 30, &a, &b); Sink(a);
    });
    Time("mdcMoonTransit", [&](double t) { mdcMoonTransit(t, kLon, kLat, &a, &b); Sink(a); });
    Time("mdcNextMoonTransit (upper)", [&](double t) {
        mdcNextMoonTransit(t, kLon, kLat, 0, &a);
        Sink(a);
    });
    Time("mdcNextMoonTransit (lower)", [&](double t) {
        mdcNextMoonTransit(t, kLon, kLat, 1, &a);
        Sink(a);
    });
    Time("mdcMoonTransitsWindow (25 h)", [&](double t) {
        MdcMoonTransitEvent events[4];
        mdcMoonTransitsWindow(t, t+90000, kLon, kLat, events, 4, &n);
        Sink(n);
        if (n) Sink(events[0].when);
    });
    Time("mdcMoonNextRise (scan)", [&](double t) { mdcMoonNextRise(t, kLon, kLat, &a); Sink(a); });
    Time("mdcNextLunarDayStart (scan)",
         [&](double t) { mdcNextLunarDayStart(t, kLon, kLat, &a); Sink(a); });
    // The lunar day number is one plus the number of moonrises since the last new moon.
    Time("mdcLunarDayNumber (rise count since new moon)", [&](double t) {
        mdcLunarDayNumber(t, kLon, kLat, &n);
        Sink((double)n);
    });

    std::printf("%-36s %14s\n", "entry point", "per call");
    std::printf("%-36s %14s\n", "------------------------------------", "--------------");
    for (const Row& r : gRows)
    {
        if (r.nsPerCall < 1000.0)
            std::printf("%-36s %11.3f ns\n", r.name.c_str(), r.nsPerCall);
        else
            std::printf("%-36s %11.3f us\n", r.name.c_str(), r.nsPerCall / 1000.0);
    }
    std::printf("\n(best of %d repetitions x %d calls, argument varied every call)\n", kReps, kIters);
    std::printf("sink %.6f\n", gSink);
    return 0;
}
