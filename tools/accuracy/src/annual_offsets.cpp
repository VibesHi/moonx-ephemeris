// Compare annual means through the public true ayanamsa. Remove only the position
// nutation. Check both sidereal searches by substituting the returned times.
#include "tests/goldens/annual_ayanamsa.h"
#include "tests/test_helpers.h"
#include "mdc_astro.h"
#include "math/deltat.h"
#include "math/nutation.h"
#include <cassert>

double mean(int model, int year) {
    double tt = (Eng(year, 1, 1)-64)/86400, ut = tt;
    for (int i=0; i<4; ++i) ut -= mdc::TerrestrialTimeDays(ut) - tt;
    double value, psi, eps;
    assert(!mdcAyanamsa(ut*86400+64, model, &value));
    mdc::PositionNutation(tt, psi, eps);
    return value / mdc::kArcsecToRad - psi;
}

int main() {
    for (const auto& r : annual_ayanamsa::rows) {
        double seconds = mean(r.model, r.year);
        double raw = seconds - (3600*r.degrees + 60*r.minutes + r.seconds);
        double resolved = raw - (r.model == 3 && r.year == 1932 ? 1200 : 0);
        std::printf("%d %d annual %.12g\n", r.model, r.year, resolved);
        std::printf("%d %d printed %.12g\n", r.model, r.year, raw);
    }
    for (int model : {2, 3}) {
        for (int year=-1999; year<=2998; ++year) {
            double from = Eng(year, 1, 1), target = ((year+1999)%12)*30*kDeg;
            double s, m, a, b, d, lat;
            assert(!mdcNextSunLongitudeSidereal(from, model, target, &s) && s > from);
            assert(!mdcNextMoonLongitudeSidereal(from, model, target, &m) && m > from);
            double back;
            assert(!mdcMostRecentSunLongitudeSidereal(s+86400,model,target,&back));
            assert(std::abs(back-s)<.01);
            std::printf("%d %d previousSun %.12g\n",model,year,back-s);
            assert(!mdcSunEcliptic(s, &a, &d) && !mdcAyanamsa(s, model, &b));
            std::printf("%d %d sun %.12g\n", model, year, std::remainder(a-b-target,2*kPi)/mdc::kArcsecToRad);
            assert(!mdcMoonEcliptic(m, &a, &lat, &d) && !mdcAyanamsa(m, model, &b));
            std::printf("%d %d moon %.12g\n", model, year, std::remainder(a-b-target,2*kPi)/mdc::kArcsecToRad);
        }
    }
}
