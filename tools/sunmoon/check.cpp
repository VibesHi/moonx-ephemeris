// Evaluate the newly generated includes at fixed TT, bypassing civil-time conversion.
#include "math/nutation.h"
#include "math/utils.h"
#include "moon/lunar_series.h"
#include "sun/solar_series.h"
#include <cmath>

extern "C" void evaluate(int n, const double* tt, double* out)
{
    using namespace mdc;
    for (int i = 0; i < n; ++i, out += 9)
    {
        const auto sun = SunBeforeNutation(tt[i]);
        const auto moon = MoonBeforeNutation(tt[i]);
        const auto tilt = EarthTiltAt(tt[i]);
        const double t = tt[i] / 36525.0, x = (t + 15.0) / 25.0;
        const double om = (450160.398036 + t*(-6962890.5431 + t*(7.4722 + t*(.007702 - .00005939*t)))) * kArcsecToRad;
        double angle = 0;
#include "origins.inc"
        out[0] = sun.lonRad / kArcsecToRad + tilt.dpsi;
        out[1] = sun.latRad / kArcsecToRad;
        out[2] = sun.radiusAu * 149597870.7;
        out[3] = moon.lonRad / kArcsecToRad + tilt.dpsi;
        out[4] = moon.latRad / kArcsecToRad;
        out[5] = moon.distAu * kKmPerAu;
        out[6] = tilt.dpsi;
        out[7] = tilt.deps;
        out[8] = angle / kArcsecToRad;
    }
}
