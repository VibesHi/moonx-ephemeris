// Measurements behind the wording of the continuation rules and the tithi length:
//   tithi     shortest and longest tithi over the supported range
//   resume    each next / previous search resumed at the returned time and 60 s past it
//   signs     how often a crossing time still gives the old sign, at the time and 60 s later
//   deltat    forward minus backward longitude crossings near the steps of the Delta-T model
// Build:  clang++ -std=c++17 -O2 -IROOT/src contract_checks.cpp <library objects>
#include "mdc_astro.h"
#include "mdc_planets.h"
#include <cmath>
#include <cstdio>
#include <functional>

constexpr double kYear = 31557600., kDay = 86400, kDeg = 3.14159265358979323846 / 180;

void tithi() {
    double low = 1e9, high = 0;
    long n = 0;
    int k;
    for (double t = -3999 * kYear, a, b; t < 999 * kYear; t = b, ++n) {
        if (mdcTithi(t, &k, &a, &b) != 0 || !(b > t)) { std::printf("tithi stopped at %.3f\n", t); return; }
        if (n > 0) low = std::fmin(low, b - a), high = std::fmax(high, b - a);
    }
    std::printf("tithi: N %ld, %.4f to %.4f h\n", n, low / 3600, high / 3600);
}

using Search = std::function<double(double)>;
void resume(const char* name, double sign, const Search& next) {
    int same = 0, repeats60 = 0, n = 0;
    for (double t = 0; n < 500; ++n) {
        const double w = next(t);
        if (!std::isfinite(w)) break;
        same += std::fabs(next(w) - w) < 60;            // the same event again
        repeats60 += std::fabs(next(w + sign * 60) - w) < 60;
        t = w + sign * 60;
    }
    std::printf("%-44s N %d, repeats at the time %d, 60 s past it %d\n", name, n, same, repeats60);
}

int main() {
    tithi();
    double w, x;
    int k;
    resume("mdcNextMoonLongitude", 1, [&](double t) { mdcNextMoonLongitude(t, 1, &w); return w; });
    resume("mdcNextSunLongitude", 1, [&](double t) { mdcNextSunLongitude(t, 1, &w); return w; });
    resume("mdcNextMoonLongitudeSidereal", 1, [&](double t) { mdcNextMoonLongitudeSidereal(t, 0, 1, &w); return w; });
    resume("mdcNextZodiacIngress", 1, [&](double t) { mdcNextZodiacIngress(t, &w, &x); return w; });
    resume("mdcNextMoonZodiacConstellation", 1, [&](double t) { mdcNextMoonZodiacConstellation(t, &w, &k); return w; });
    resume("mdcNextPhaseAfter", 1, [&](double t) { mdcNextPhaseAfter(t, &w, &k); return w; });
    resume("mdcNextOctantAfter", 1, [&](double t) { mdcNextOctantAfter(t, &w, &k); return w; });
    resume("mdcNextSolarEclipse", 1, [&](double t) { mdcNextSolarEclipse(t, &w, &k); return w; });
    resume("mdcMostRecentMoonLongitude", -1, [&](double t) { mdcMostRecentMoonLongitude(t, 1, &w); return w; });
    resume("mdcMostRecentSunLongitude", -1, [&](double t) { mdcMostRecentSunLongitude(t, 1, &w); return w; });
    resume("mdcMostRecentMoonLongitudeSidereal", -1, [&](double t) { mdcMostRecentMoonLongitudeSidereal(t, 0, 1, &w); return w; });
    resume("mdcMostRecentSunLongitudeSidereal", -1, [&](double t) { mdcMostRecentSunLongitudeSidereal(t, 0, 1, &w); return w; });
    resume("mdcMostRecentMoonZodiacConstellation", -1, [&](double t) { mdcMostRecentMoonZodiacConstellation(t, &w, &k); return w; });
    resume("mdcMostRecentSunZodiacConstellation", -1, [&](double t) { mdcMostRecentSunZodiacConstellation(t, &w, &k); return w; });
    resume("mdcMostRecentNewMoon", -1, [&](double t) { mdcMostRecentNewMoon(t, &w); return w; });

    // Tropical signs, 2000-2050: does the interval call already give the new sign at the crossing?
    for (const bool moon : {true, false}) {
        const auto bounds = moon ? mdcMoonSignBounds : mdcSunSignBounds;
        long n = 0, old = 0, later = 0;
        for (double t = 0, lon; t < 50 * kYear; t = w + 60) {
            double a, b;
            if (moon) mdcNextZodiacIngress(t, &w, &lon);
            else {
                double now, km;
                mdcSunEcliptic(t, &now, &km);
                lon = (std::floor(now / (30 * kDeg)) + 1) * 30 * kDeg;
                mdcNextSunLongitude(t, lon, &w);
            }
            const int entered = static_cast<int>(std::lround(lon / (30 * kDeg))) % 12;
            bounds(w, 0, 0, &k, &a, &b);
            old += k != entered;
            bounds(w + 60, 0, 0, &k, &a, &b);
            later += k != entered;
            ++n;
        }
        std::printf("%s sign changes: N %ld, old sign at the time %ld, 60 s later %ld\n", moon ? "Moon" : "Sun", n, old, later);
    }

    // Longitude crossings within a second of the instants where the Delta-T model changes formula. Where
    // Delta-T steps down, the same longitude is reached twice.
    for (const bool moon : {true, false}) {
        double worst = 0, elsewhere = 0;
        int year = 0;
        for (int y : {-500, 500, 1600, 1700, 1800, 1860, 1900, 1920, 1941, 1961, 1986, 2005, 2050, 2150, 1000, 1750, 2026})
            for (int i = -150; i <= 150; ++i) {
                const double t = ((y - 2000) * 365.24217 + 14) * kDay + 64 + i * .01; // the model's own year
                double lon, lat, km, next, last;
                if (moon) mdcMoonEcliptic(t, &lon, &lat, &km);
                else mdcSunEcliptic(t, &lon, &km);
                (moon ? mdcNextMoonLongitude : mdcNextSunLongitude)(t - 5 * kDay, lon, &next);
                (moon ? mdcMostRecentMoonLongitude : mdcMostRecentSunLongitude)(t + 5 * kDay, lon, &last);
                const double d = std::fabs(next - last);
                if (y == 1000 || y == 1750 || y == 2026) elsewhere = std::fmax(elsewhere, d);
                else if (d > worst) worst = d, year = y;
            }
        std::printf("%s, forward minus backward: %.6f s at a formula change (year %d), %.6f s elsewhere\n",
                    moon ? "Moon" : "Sun", worst, year, elsewhere);
    }
}
