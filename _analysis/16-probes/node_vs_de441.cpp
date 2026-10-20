// Phase 2 step 3 measurement (_analysis/16 section 15): the true (osculating) lunar node from the core's
// Moon vs JPL DE441's, per 500-year era, for several central-difference half-steps; plus the mean
// node's distance from the osculating one. Input: the *.node lists tests/gen_de441_node.sh writes
// ("JD(TT) node-radians"), on stdin.
#include <array>
#include <cmath>
#include <cstdio>
#include <map>
#include "src/core.h"
#include "src/astro/lunar_node.h"
#include "src/math/deltat.h"
#include "src/mdc_astro.h"
static const double kAs = 206264.80624709636, kTwoPi = 6.283185307179586;
static std::array<double, 3> R(double t) { double l, b, q; mdc::core::MoonEclipticAt(t, l, b, q); return {q * cos(b) * cos(l), q * cos(b) * sin(l), q * sin(b)}; }
static double TrueNode(double t, double d) {
    auto a0 = R(t - d), r = R(t), a1 = R(t + d); std::array<double, 3> v{}, a{};
    for (int k = 0; k < 3; k++) { v[k] = (a1[k] - a0[k]) / (2 * d); a[k] = (a1[k] - 2 * r[k] + a0[k]) / (d * d); }
    double lon, rate; mdc::astro::OsculatingNode(r, v, a, lon, rate); return lon;
}
// Engine seconds at which the library's TT equals jdTt (inverting its Delta-T).
static double EngineAtTt(double jdTt) {
    const double tt = jdTt - 2451545.0; double ut = tt;
    for (int i = 0; i < 4; i++) ut = tt - (mdc::TerrestrialTimeDays(ut) - ut);
    return ut * 86400.0 + 64.0;
}
struct Acc { double s2 = 0, mx = 0; long n = 0; void add(double v) { s2 += v * v; n++; if (fabs(v) > fabs(mx)) mx = v; } };
int main() {
    const double steps[] = {600, 1800, 3600, 7200};
    std::map<int, Acc> acc[4], meanGap; double jd, node;
    while (scanf("%lf %lf", &jd, &node) == 2) {
        const double t = EngineAtTt(jd); const int era = (int)floor((jd - 2451545.0) / 365.25 / 500.0 + 4) * 500 - 2000 + 2000;
        for (int k = 0; k < 4; k++) acc[k][era].add(std::remainder(TrueNode(t, steps[k]) - node, kTwoPi) * kAs);
        double lon, rate; mdcMoonNode(t, 0, &lon, &rate); meanGap[era].add(std::remainder(lon - node, kTwoPi) * 180 / M_PI);
    }
    printf("%-11s | %-18s | %-18s | %-18s | %-18s | mean-osc (deg)\n", "era start", "600 s", "1800 s", "3600 s", "7200 s");
    for (auto& kv : acc[0]) { const int e = kv.first; printf("%11d |", e);
        for (int k = 0; k < 4; k++) printf(" %7.2f / %+8.2f |", sqrt(acc[k][e].s2 / acc[k][e].n), acc[k][e].mx);
        printf(" %+.2f   (n=%ld)\n", meanGap[e].mx, kv.second.n); }
    printf("(true node minus DE441, arcsec, RMS / worst)\n");
}
