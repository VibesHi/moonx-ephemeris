// Phase 2 step 6 measurement (_analysis/16 section 18): every lunar and solar eclipse the astro module
// finds over the supported domain, through the public API. Output lines: "L|S jdTT kind".
#include <cstdio>
#include "src/mdc_astro.h"
#include "src/math/deltat.h"
int main() {
    const double lo = -40.0 * 36525.0 * 86400.0 + 86400.0, hi = 10.0 * 36525.0 * 86400.0 - 40 * 86400.0;
    for (int solar = 0; solar < 2; ++solar)
        for (double t = lo;;) {
            double peak; int kind;
            if (solar) mdcNextSolarEclipse(t, &peak, &kind); else mdcNextLunarEclipse(t, &peak, &kind);
            if (!(peak < hi)) break;
            std::printf("%c %.6f %d\n", solar ? 'S' : 'L', mdc::TerrestrialTimeDays((peak - 64.0) / 86400.0) + 2451545.0, kind);
            t = peak + 60.0;
        }
}
