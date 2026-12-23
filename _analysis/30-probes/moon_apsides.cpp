// What the contract and the documentation of the perigee and apogee searches rest on.
// 1. The span of the difference that stands for the range rate: the error it adds to the time.
// 2. How little the distance changes near its extreme.
// 3. New and full moons of 1900-2100 that three readings of "supermoon" pick.
//
// Build and run from the repository root:
//   . tests/sources.sh
//   clang++ -std=c++17 -O2 -I. _analysis/30-probes/moon_apsides.cpp $MDC_CORE_SRCS -o tests/.build/probe
//   tests/.build/probe
#include "src/mdc.h"
#include "tests/test_helpers.h"
#include "src/math/utils.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>

struct Apsis {
    double when, km;
    int kind;
};

double distance(double t) {
    double lon, lat, km = NAN;
    (void)mdcMoonEcliptic(t, &lon, &lat, &km);
    return km;
}

// Zero of f in [a, b], to 0.1 ms.
template <class F> double root(F f, double a, double b) {
    const bool low = f(a) > 0;
    while (b - a > 1e-4) {
        const double m = (a + b) / 2;
        ((f(m) > 0) == low ? a : b) = m;
    }
    return (a + b) / 2;
}

int main() {
    std::vector<Apsis> all;
    for (double t = mdc::kMinSupportedTimeSeconds;;) {
        Apsis e;
        if (mdcNextMoonApsis(t, &e.when, &e.kind, &e.km) || std::isnan(e.when)) break;
        all.push_back(e);
        t = e.when;
    }
    std::printf("%zu events\n", all.size());

    // The reference is the zero of a fourth-order derivative over four hours, free of both faults.
    std::printf("half-span of the difference, s: error of the time, RMS / worst s (every 13th event)\n");
    for (double h : {1., 10., 60., 300., 1800., 3600.}) {
        double sum = 0, worst = 0;
        int n = 0;
        for (std::size_t i = 5; i + 5 < all.size(); i += 13) {
            const double a = all[i].when - 7200, b = all[i].when + 7200;
            const double plain = root([h](double t) { return distance(t + h) - distance(t - h); }, a, b);
            const double fine = root([](double t) {
                return 8 * (distance(t + 3600) - distance(t - 3600)) - (distance(t + 7200) - distance(t - 7200)); }, a, b);
            sum += (plain - fine) * (plain - fine);
            worst = std::max(worst, std::fabs(plain - fine));
            ++n;
        }
        std::printf("  %5.0f  %.3f / %.3f  (n = %d)\n", h, std::sqrt(sum / n), worst, n);
    }

    double most[2] = {}, least[2] = {1e9, 1e9};
    for (std::size_t i = 1; i + 1 < all.size(); ++i) {
        const Apsis& e = all[i];
        const double change = std::fabs((distance(e.when - 3600) + distance(e.when + 3600)) / 2 - e.km);
        most[e.kind] = std::max(most[e.kind], change);
        least[e.kind] = std::min(least[e.kind], change);
    }
    for (int k : {0, 1})
        std::printf("%s: the distance changes by %.2f to %.2f km in an hour, %.1f to %.1f cm in ten seconds\n",
                    k ? "apogee" : "perigee", least[k], most[k], least[k] / 1.296, most[k] / 1.296);

    // Within 90 percent of the closest approach: of the nearest perigee and apogee, of the extremes
    // of the calendar year, or a fixed distance from the mean ones (368,630 km).
    int moons = 0, nearest = 0, yearly = 0, fixed = 0, differ = 0;
    for (int year = 1900; year <= 2100; ++year) {
        double low = 1e9, high = 0;
        for (const Apsis& e : all)
            if (e.when >= Eng(year, 1, 1) && e.when < Eng(year + 1, 1, 1)) {
                low = std::min(low, e.km);
                high = std::max(high, e.km);
            }
        for (double t = Eng(year, 1, 1);;) {
            double when;
            int kind;
            (void)mdcNextPhaseAfter(t, &when, &kind);
            if (when >= Eng(year + 1, 1, 1)) break;
            t = when + 60;
            if (kind % 2) continue;
            const Apsis* near[2] = {};
            for (const Apsis& e : all)
                if (std::fabs(e.when - when) < 30 * 86400. &&
                    (!near[e.kind] || std::fabs(e.when - when) < std::fabs(near[e.kind]->when - when)))
                    near[e.kind] = &e;
            const double km = distance(when);
            const bool one = km <= near[0]->km + .1 * (near[1]->km - near[0]->km);
            const bool two = km <= low + .1 * (high - low);
            ++moons;
            nearest += one;
            yearly += two;
            fixed += km <= 368630;
            differ += one != two;
        }
    }
    std::printf("%d new and full moons of 1900-2100: nearest perigee and apogee %d, extremes of the year %d, "
                "fixed distance %d; the first two differ on %d\n", moons, nearest, yearly, fixed, differ);
}
