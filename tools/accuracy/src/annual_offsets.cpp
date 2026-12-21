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
    for (int y=1800; y<=2000; ++y) {
        double d=origin_ref::besselian(y);
        double residual=mean(1,d)-origin_ref::fagan(y)/DAS2R;
        std::printf("1 %d annual %.12g\n",y,residual);
        std::printf("1 %d printed %.12g\n",y,residual);
        if (y<2000) {
            double midpoint=origin_ref::besselian(y+.5);
            std::printf("1 %d midpoint %.12g\n",y,mean(1,midpoint)-origin_ref::mean(midpoint,1)/DAS2R);
        }
    }
    for (int i=0; i<=50000; ++i) {
        const double t=(i-40000)*3155760.;
        const double d=mdc::TerrestrialTimeDays((t-64)/86400);
        const double ref=origin_ref::mean(d,1);
        double lon,psi,eps;
        assert(!mdcAyanamsa(t,1,&lon));
        iauNut06a(DJ00,d,&psi,&eps);
        const double epoch=iauEpb(DJ00,d);
        const char* segment=epoch<1800?"before":epoch>2000?"after":"inside";
        std::printf("1 %d %s %.12g\n",i,segment,mdc::astro::AnnualMeanArcsec(d,1)-ref/DAS2R);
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
