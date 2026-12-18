// The library's own Earth (src/sun/solar_series.cpp EarthHeliocentricEqj: the truncated VSOP87 Earth
// carried since the 2026-09-03 port) as heliocentric EQJ au, at TT Julian dates read from stdin.
// Compared against DE441 (Horizons 399 from 500@10, ICRF) by compare_earth.py.
// To reproduce §0.5, run the build and comparison commands in _analysis/16-probes/README.md
// from the root of a checkout of 3dc3a28. At 21337aa, EarthHeliocentricEqj includes later
// latitude and longitude corrections. Commit 0edc0c2 removed the function.
#include <cstdio>
#include "src/sun/solar_series.h"
int main() {
    double jd;
    while (scanf("%lf", &jd) == 1) {
        const mdc::Vector3 e = mdc::EarthHeliocentricEqj(jd - 2451545.0);
        printf("%.6f %.15e %.15e %.15e\n", jd, e.x, e.y, e.z);
    }
}
