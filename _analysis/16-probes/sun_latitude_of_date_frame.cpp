// The Sun's latitude of date near -2000 (_analysis/16 section 19.7): DE441's own Earth through the core's
// precession, nutation and true obliquity, against the core's corrected Earth through the same frames.
// Equal sizes mean the residual latitude of date is the frame's, not the Earth's.
// To reproduce §19.7, run the §19 build command in this directory's README from the repo root at 901a04c.
// Building at 21337aa includes the later §20 longitude fit. 0edc0c2 removed GeometricSunEcliptic.
#include <cmath>
#include <cstdio>
#include "src/math/nutation.h"
#include "src/sun/solar_series.h"
#include "tests/goldens/de441_earth.h"
using namespace mdc;
static double LatOfDate(Vector3 eqj, double tt) {
    const Vector3 eqm = Precess(eqj, tt, PrecessDir::From2000);
    const Vector3 eqd = Nutate(eqm, tt, PrecessDir::From2000);
    return EquatorialToEcliptic(eqd, EarthTiltAt(tt).tobl).elat * 3600.0;
}
int main() {
    double wj = 0, wo = 0, wd = 0;
    for (const auto& r : de441_earth::kRows) {
        const double tt = r.jdTdb - 2451545.0;
        if (tt > -1461000.0 + 365.25 * 200) continue; // years -2000 .. -1800
        Vector3 j;
        j.x = -r.x;
        j.y = -r.y;
        j.z = -r.z;
        const double bj = LatOfDate(j, tt), bo = GeometricSunEcliptic(tt).latDeg * 3600.0;
        wj = std::fmax(wj, std::fabs(bj));
        wo = std::fmax(wo, std::fabs(bo));
        wd = std::fmax(wd, std::fabs(bo - bj));
    }
    std::printf("-2000..-1800: |beta of date| DE441 Earth %.3f\"  ours %.3f\"  |ours-DE441| %.3f\"\n", wj, wo, wd);
}
