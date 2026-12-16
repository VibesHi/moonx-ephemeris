// Performance harness for the public surface. NOT part of the test suite — it measures, it does
// not assert, so it is run deliberately (tests/bench/README.md).
//
// WHY IT LIVES HERE. The previous harness was written in a scratch directory, its numbers were
// quoted into six documents, and then the directory was deleted. The figures survived as
// unreproducible claims for a day. Anything whose output ends up in docs/ belongs in the repo.
//
// METHOD. Each entry point is timed over kIters calls with the argument VARIED every call, so the
// figure includes realistic branch behaviour rather than a hot loop on one input. The whole
// measurement is repeated kReps times and the BEST repetition is reported: the minimum is the
// statistic least polluted by scheduler noise on a shared machine. A running sink is accumulated
// and printed so no call can be optimised away.
#include <chrono>
#include <cmath>
#include <cstdio>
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

// 2026-01-01 in engine seconds, and a location (Minsk) for the topocentric entries.
constexpr double kT0 = 820454464.0;
const double kLon = 27.5590 * kPi / 180.0;
const double kLat = 53.9006 * kPi / 180.0;

double gSink = 0.0;

// Scans legitimately return NaN (no event: polar night, no rise in the horizon). Fold only
// finite values in, so a NaN cannot make the sink read as a broken measurement.
inline void Sink(double v)
{
    if (v == v) gSink += v;
}

struct Row
{
    std::string name;
    double nsPerCall;
    int callsPerIter;
};
std::vector<Row> gRows;

// `f` receives a time that advances by an irrational-ish stride, so successive calls land on
// genuinely different ephemeris arguments across a year and a half.
template <typename F> void Time(const char* name, F f, int callsPerIter = 1)
{
    // Untimed warmup. Without it the FIRST entry point measured pays every cold-cache and
    // first-touch cost for the whole run — the flaw that made mdcLmst appear 2.5x FASTER than the
    // mdcGmst it calls, which is impossible and was the tell that the harness was wrong.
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

int main()
{
    double a = 0, b = 0, c = 0;
    int n = 0;

    Time("mdcGmst", [&](double t) { mdcGmst(t, &a); Sink(a); });
    Time("mdcLmst", [&](double t) { mdcLmst(t, kLon, &a); Sink(a); });
    Time("mdcMoonEcliptic", [&](double t) { mdcMoonEcliptic(t, &a, &b, &c); Sink(a); });
    Time("mdcSunEcliptic", [&](double t) { mdcSunEcliptic(t, &a, &b); Sink(a); });
    Time("mdcMoonEquatorial", [&](double t) { mdcMoonEquatorial(t, &a, &b, &c); Sink(a); });
    Time("mdcElongation", [&](double t) { mdcElongation(t, &a); Sink(a); });
    Time("mdcMoonSemidiameter", [&](double t) { mdcMoonSemidiameter(t, &a); Sink(a); });
    Time("mdcSunSemidiameter", [&](double t) { mdcSunSemidiameter(t, &a); Sink(a); });
    Time("mdcPhaseOctant", [&](double t) {
        int o = 0;
        mdcPhaseOctant(t, &o);
        Sink((double)o);
    });
    Time("mdcPhaseInfo", [&](double t) { mdcPhaseInfo(t, &a, &b); Sink(a); });
    Time("mdcEarthshine", [&](double t) { mdcEarthshine(t, &a); Sink(a); });
    Time("mdcMoonHorizontal", [&](double t) { mdcMoonHorizontal(t, kLon, kLat, &a, &b); Sink(a); });
    Time("mdcMoonBrightLimbAngle",
         [&](double t) { mdcMoonBrightLimbAngle(t, kLon, kLat, &a); Sink(a); });

    // --- ASTRO module (mdc_astro.h) ---
    Time("mdcNutation", [&](double t) {
        double d = 0;
        mdcNutation(t, &a, &b, &c, &d);
        Sink(a);
    });
    Time("mdcGast", [&](double t) { mdcGast(t, &a); Sink(a); });
    Time("mdcLast", [&](double t) { mdcLast(t, kLon, &a); Sink(a); });
    Time("mdcChartAngles", [&](double t) {
        mdcChartAngles(t, kLon, kLat, &a, &b, &c);
        Sink(b);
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
    Time("mdcMoonNode (mean)", [&](double t) { mdcMoonNode(t, 0, &a, &b); Sink(a); });
    Time("mdcMoonNode (true)", [&](double t) { mdcMoonNode(t, 1, &a, &b); Sink(a); });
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
    Time("mdcNextSolarEclipse (search)", [&](double t) {
        int k = 0;
        mdcNextSolarEclipse(t, &a, &k);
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

    // --- the searches and scans, an order of magnitude dearer ---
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
    Time("mdcNextZodiacIngress (bisect)",
         [&](double t) { mdcNextZodiacIngress(t, &a, &b); Sink(a); });
    Time("mdcNextMoonLongitude (search)",
         [&](double t) { mdcNextMoonLongitude(t, 2.1, &a); Sink(a); });
    Time("mdcMoonRiseSet (scan)",
         [&](double t) { mdcMoonRiseSet(t, kLon, kLat, &a, &b); Sink(a); });
    Time("mdcSunRiseSet (scan)", [&](double t) { mdcSunRiseSet(t, kLon, kLat, &a, &b); Sink(a); });
    Time("mdcMoonNextRise (scan)", [&](double t) { mdcMoonNextRise(t, kLon, kLat, &a); Sink(a); });
    Time("mdcNextLunarDayStart (scan)",
         [&](double t) { mdcNextLunarDayStart(t, kLon, kLat, &a); Sink(a); });
    // The heaviest thing the library does: an hourly walk from the last new moon.
    Time("mdcLunarDayNumber (hourly walk)", [&](double t) {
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
