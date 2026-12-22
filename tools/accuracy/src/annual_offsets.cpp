// Compare annual means through the public true ayanamsa. Remove only the position
// nutation. Check both sidereal searches by substituting the returned times.
#include "tests/goldens/annual_ayanamsa.h"
#include "tests/test_helpers.h"
#include "mdc_astro.h"
#include "math/deltat.h"
#include "math/nutation.h"
#include "astro/ayanamsa.h"
#include "offset_reference.h"
#include <cassert>

double mean(int model, double tt) {
    double ut = tt;
    for (int i=0; i<4; ++i) ut -= mdc::TerrestrialTimeDays(ut) - tt;
    double value, psi, eps;
    assert(!mdcAyanamsa(ut*86400+64, model, &value));
    mdc::PositionNutation(tt, psi, eps);
    return value / mdc::kArcsecToRad - psi;
}

int main() {
    for (const auto& r : annual_ayanamsa::rows) {
        double seconds = mean(r.model, (Eng(r.year, 1, 1)-64)/86400);
        double raw = seconds - (3600*r.degrees + 60*r.minutes + r.seconds);
        double resolved = raw - (r.model == 3 && r.year == 1932 ? 1200 : 0);
        std::printf("%d %d annual %.12g\n", r.model, r.year, resolved);
        std::printf("%d %d printed %.12g\n", r.model, r.year, raw);
    }
    // Primer Table III: the printed offset minus the library's, and the printed yearly steps.
    double previous=0;
    for (const auto& r : annual_ayanamsa::fagan) {
        const double printed=108000-(3600*r.degrees+60*r.minutes+r.tenthsOfSecond/10.);
        std::printf("1 %d table %.12g\n",r.year,printed-mean(1,origin_ref::besselian(r.year)));
        if (r.year>1800) std::printf("1 %d step %.12g\n",r.year,printed-previous);
        previous=printed;
    }
    // The book's worked ayanamsa for 1963-01-01, 0 h UT, on p. 16.
    double example;
    assert(!mdcAyanamsa(Eng(1963, 1, 1), 1, &example));
    std::printf("1 1963 example %.12g\n",example/mdc::kArcsecToRad-(24*3600+13*60+10.38));
    for (int i=0; i<=50000; ++i) {
        const double t=(i-40000)*3155760.;
        const double d=mdc::TerrestrialTimeDays((t-64)/86400);
        const double ref=origin_ref::mean(d,1);
        double lon,psi,eps;
        assert(!mdcAyanamsa(t,1,&lon));
        iauNut06a(DJ00,d,&psi,&eps);
        std::printf("1 %d mean %.12g\n",i,mdc::astro::FaganBradleyMeanArcsec(d)-ref/DAS2R);
        std::printf("1 %d true %.12g\n",i,(lon-ref-psi)/DAS2R);
    }
    for (int model : {1, 2, 3}) {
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
