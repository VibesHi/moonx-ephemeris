// Approach every Horizons-derived aspect from both sides in engine time, then compare in TT.
#include "tests/goldens/horizons_aspects.h"
#include "mdc_planets.h"
#include "math/deltat.h"
#include "math/utils.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>

int main() {
    for (const auto& row : horizons_aspects::events) {
        double tt = row.jdTt - 2451545., ut = tt;
        for (int i = 0; i < 4; ++i) ut -= mdc::TerrestrialTimeDays(ut) - tt;
        const double t = ut * 86400 + mdc::kEngineEpochToUtSeconds;
        const double angle = std::min(row.angleDeg, 360-row.angleDeg) * (std::acos(-1.)/180);
        int b, a;
        double next, prev;
        assert(!mdcNextMoonAspect(t-3600, &row.body, 1, &angle, 1, &next, &b, &a));
        assert(!mdcMostRecentMoonAspect(t+3600, &row.body, 1, &angle, 1, &prev, &b, &a));
        auto residual = [tt](double event) {
            return (mdc::TerrestrialTimeDays((event-mdc::kEngineEpochToUtSeconds)/86400) - tt) * 86400;
        };
        std::printf("%d %d %.10f %.8f %.8f\n", row.body, row.angleDeg, row.jdTt, residual(next), residual(prev));
    }
}
