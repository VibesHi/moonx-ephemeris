// Every solar and lunar eclipse the public API returns from the supported start, walked with
// mdcNextSolarEclipse and mdcNextLunarEclipse.
// Usage: eclipses_api
// Output rows: S|L, TT JD of the peak, kind (N penumbral, P partial, A annular, T total,
// H hybrid), Delta T seconds, library time of the peak. Supported lunar peaks also give gamma,
// penumbral and umbral magnitude, durations in TT seconds, and the number of visibility checks.
#include "mdc_astro.h"
#include "api_common.h"
#include "math/deltat.h"
#include <initializer_list>
#include <cassert>
#include <cstdio>

namespace {
double duration(double first, double last) {
    auto tt=[](double t){ return mdc::TerrestrialTimeDays((t-mdc::kEngineEpochToUtSeconds)/86400.); };
    return std::isfinite(first) ? (tt(last)-tt(first))*86400 : std::nan("");
}

void details(double peak) {
    MdcLunarEclipse d{};
    assert(mdcLunarEclipseDetails(peak,&d)==0 && d.greatest==peak);
    int checked=0;
    for(double lat : {-.9,0.,.9}) {
        MdcLunarLocal local{};
        assert(mdcLunarEclipseLocal(peak,0,lat,&local)==0);
        int i=0;
        for(double t : {d.p1,d.u1,d.u2,peak,d.u3,d.u4,d.p4}) {
            bool up=(local.visibleMask & (1<<i))!=0;
            double altitude=local.altitude[i++];
            if(!std::isfinite(t)) {
                assert(!up && std::isnan(altitude));
                continue;
            }
            double alt,az,rise,set;
            assert(mdcMoonHorizontal(t,0,lat,&alt,&az)==0 && alt==altitude);
            assert(mdcMoonRiseSet(t,0,lat,&rise,&set)==0);
            // If either crossing occurs over the next day, its direction tells
            // which side of the horizon the Moon was on at the contact.
            if(std::isfinite(rise) || std::isfinite(set)) {
                assert(up==(!std::isfinite(rise) || set<rise));
                ++checked;
            }
        }
    }
    printf(" %.12g %.12g %.12g %.8f %.8f %.8f %d",d.gamma,d.penumbralMagnitude,d.umbralMagnitude,
           duration(d.p1,d.p4),duration(d.u1,d.u4),duration(d.u2,d.u3),checked);
}
}

// Read each full-precision UT peak and site in degrees. Emit the public
// circumstances in the same column order as solar.py, with angles in degrees.
void localSolar() {
    double peak, lat, lon;
    constexpr double rad=mdc::api::kPi/180;
    while(std::scanf("%lf%lf%lf",&peak,&lat,&lon)==3){
        MdcSolarLocal s{};
        int rc=mdcSolarEclipseLocal(peak,lon*rad,lat*rad,&s);
        std::printf("%d %d",rc,s.visibleMask);
        for(double v : {s.c1,s.c2,s.maximum,s.c3,s.c4,s.magnitude,s.obscuration})
            std::printf(" %.17g",v);
        for(double v : s.altitude) std::printf(" %.10f",v/rad);
        for(double v : s.azimuth) std::printf(" %.10f",v/rad);
        std::puts("");
    }
}

int main(int argc, char**) {
    if(argc==2){ localSolar(); return 0; }
    using namespace mdc;
    for(char body : {'S','L'}){
        auto next = body=='S' ? mdcNextSolarEclipse : mdcNextLunarEclipse;
        double from=kMinSupportedTimeSeconds, peak, end;
        int kind, last;
        do {
            assert(next(from,&peak,&kind)==api::Ok() && peak>from && kind>=1 && kind<=5);
            double ut=(peak-kEngineEpochToUtSeconds)/86400.;
            printf("%c %.10f %c %.4f %.3f",body,TerrestrialTimeDays(ut)+2451545.,
                   "-NPATH"[kind],DeltaTSeconds(ut),peak);
            if(body=='L' && TimeSupported(peak)) details(peak);
            std::puts("");
            from=peak+60;
        } while(TimeSupported(from));
        assert(next(kMaxSupportedTimeSeconds,&end,&last)==api::Ok() && end==peak && last==kind);
        assert(next(kMaxSupportedTimeSeconds+1,&end,&last)!=api::Ok());
    }
}
