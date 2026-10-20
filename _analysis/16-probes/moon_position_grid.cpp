// What the core Moon's DE441 correction does to PUBLISHED numbers (_analysis/16 section 21.4): MoonPos
// longitude and latitude on a 1.37-day grid over the domain, one "day longitude latitude" line each.
// Build it at the commit before the correction and at the correction, and difference the outputs per era.
#include <cstdio>
#include "src/moon/moonpos.h"
#include "src/math/utils.h"
int main() {
    for (double d = -1460900.0; d < 365250.0; d += 1.37) {
        const double tCenturies = (d * 86400.0 + 64.0) / mdc::kJulianCenturySeconds;
        double lon = 0, lat = 0, dist = 0;
        mdc::MoonPos(tCenturies, lon, lat, dist);
        std::printf("%.2f %.17g %.17g\n", d, lon, lat);
    }
}
