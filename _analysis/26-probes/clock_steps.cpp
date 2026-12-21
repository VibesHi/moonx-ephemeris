// Link against either release with the flags in the 3.6.0 record.
#include "tests/test_helpers.h"
#include "src/core.h"
#include "src/math/deltat.h"
#include "src/math/utils.h"
#include "src/mdc_planets.h"
#include <algorithm>
#include <cassert>

double Angle(double t, int body) {
    double moon, other, lat, distance;
    assert(!mdcMoonEcliptic(t, &moon, &lat, &distance));
    if (body == 10) assert(!mdcSunEcliptic(t, &other, &distance));
    else assert(!mdcPlanetEcliptic(t, body, &other, &lat, &distance));
    return std::abs(std::remainder(moon-other, 2*kPi));
}

double Find(double t, int body, double angle, bool forward) {
    int b, a;
    double when;
    auto search = forward ? mdcNextMoonAspect : mdcMostRecentMoonAspect;
    return search(t, &body, 1, &angle, 1, &when, &b, &a) ? NAN : when;
}

int main() {
    int major, minor, patch;
    assert(!mdcVersion(&major,&minor,&patch));
    printf("version %d.%d.%d\n", major, minor, patch);
    for (double t : {0., 3600.}) {
        int n = 0;
        double w = t;
        while (n < 10000) {
            w = Find(w, 10, Angle(0,10), false);
            if (std::abs(w) > 1e-6) break;
            ++n;
        }
        printf("from %.0f, %d hits within one microsecond of zero, last %.17g\n", t,n,w);
    }
    for (double t : {mdc::kMinSupportedTimeSeconds, mdc::kMaxSupportedTimeSeconds}) {
        int exact = 0;
        for (int body : {10,1,2,4,5,6,7,8,9})
            exact += Find(t+(t < 0 ? 10 : -10), body, Angle(t,body), t > 0) == t;
        printf("endpoint %.0f, exact %d/9\n", t, exact);
    }
    int pairs = 0, missing = 0;
    for (int y : {-500,500,1600,1700,1800,1860,1900,1920,1941,1961,1986,2005,2050,2150}) {
        const double t = ((y-2000)*365.24217+14)*86400+64;
        const auto dt = [](double s) { return mdc::DeltaTSeconds((s-64)/86400); };
        const double jump = dt(t+.001)-dt(t-.001);
        printf("%d  deltaT change %+.9f s", y, jump);
        if (jump >= 0) {
            puts("");
            continue;
        }
        const double angle = (Angle(t-.0001,10)+Angle(t+.0001,10))/2;
        const double a = Find(t-100,10,angle,true), b = Find(t+100,10,angle,false);
        printf("  angle %.17g  next, previous minus join %+.9f %+.9f s", angle, a-t, b-t);
        if (minor == 5) {
            puts("");
            continue;
        }
        assert(a == b && t-1 < a && a < t);
        for (int body : {10,1,2,4,5,6,7,8,9,2000001,2000002,2000003,2000004,2002060}) {
            if (y < 1600 && body >= 2000000) continue;
            for (double fraction : {.01,.1,.25,.5,.75,.9,.99}) {
                const double target = Angle(t+fraction*jump,body);
                const double early = Find(t-100,body,target,true);
                const double late = Find(t+100,body,target,false);
                assert(early == late && t-1 < early && early < t);
                assert(Find(t-.005*jump,body,target,false) == early);
                assert(Find(t-.005*jump,body,target,true) > t+1);
                assert(Find(early,body,target,true) > t+1);
                const double prev = Find(early,body,target,false);
                if (std::isnan(prev)) {
                    // The preceding angle can predate JPL's integration.
                    assert(y == 1600 && body >= 2000000);
                    ++missing;
                } else assert(prev < t-1);
                ++pairs;
            }
        }
        int n, n1;
        double start, end, s1, e1, reset;
        assert(!mdcTithi(t-1, &n, &start, &end) && !mdcTithi(t+1, &n1, &s1, &e1));
        assert(n == n1 && start == s1 && end == e1);
        assert(!mdcMostRecentNewMoon(t+1, &reset) && reset < t-1);
        printf("  nearest tithi %.3f s", std::min(t-start,end-t));
        // Select an equatorial site with moonrise halfway through the
        // repeated interval. Earth rotation continues to advance in UT.
        const double target = t-jump/2;
        double lo = -kPi;
        for (int i=0; i<360; ++i, lo+=kDeg) {
            if (!mdc::core::MoonAboveHorizon(target,lo,0) &&
                 mdc::core::MoonAboveHorizon(target,lo+kDeg,0)) break;
        }
        assert(lo < kPi);
        double hi = lo+kDeg;
        for (int i=0; i<48; ++i) {
            const double mid = (lo+hi)/2;
            (mdc::core::MoonAboveHorizon(target,mid,0) ? hi : lo) = mid;
        }
        double rise, next, day, following;
        assert(!mdcMoonNextRise(t-1,lo,0,&rise) && !mdcMoonNextRise(rise,lo,0,&next));
        assert(!mdcNextLunarDayStart(t-1,lo,0,&day) && !mdcNextLunarDayStart(day,lo,0,&following));
        printf("  lon %.9f deg  rise offset %+.9f s  next rise/day gaps %.3f %.3f s\n",
               lo/kDeg, rise-t, next-rise, following-day);
        assert(t < rise && rise < t-jump);
        assert(day == rise && next > t+1 && following > t+1);
    }
    if (pairs) printf("%d forward/backward pairs, %d preceding events out of range\n", pairs, missing);
    return 0;
}
