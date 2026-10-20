// What the core Sun-latitude fix does to PUBLISHED numbers (_analysis/16 section 19.4): the apparent
// Sun longitude SunPos returns, on a 7.3-day grid over the domain, one "day longitude" line each. Build
// it at the commit before the fix and at the fix, and difference the two outputs per era.
#include <cstdio>
#include "src/sun/sunpos.h"
#include "src/math/utils.h"
int main() {
    for (double d = -1460900.0; d < 365250.0; d += 7.3) {
        const double tCenturies = (d * 86400.0 + 64.0) / mdc::kJulianCenturySeconds;
        double lon = 0, dist = 0;
        mdc::SunPos(tCenturies, lon, dist);
        std::printf("%.1f %.17g\n", d, lon);
    }
}
