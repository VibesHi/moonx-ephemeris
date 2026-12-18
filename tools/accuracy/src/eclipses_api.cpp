// Every solar and lunar eclipse the public API returns from the supported start, walked with
// mdcNextSolarEclipse and mdcNextLunarEclipse.
// Usage: eclipses_api
// Output rows: S|L, TT JD of the peak, kind (N penumbral, P partial, A annular, T total,
// H hybrid), Delta T seconds, library time of the peak.
#include "mdc_astro.h"
#include "api_common.h"
#include "math/deltat.h"
#include <initializer_list>
#include <cassert>
#include <cstdio>

int main() {
    using namespace mdc;
    for(char body : {'S','L'}){
        auto next = body=='S' ? mdcNextSolarEclipse : mdcNextLunarEclipse;
        double from=kMinSupportedTimeSeconds, peak, end;
        int kind, last;
        do {
            assert(next(from,&peak,&kind)==api::Ok() && peak>from && kind>=1 && kind<=5);
            double ut=(peak-kEngineEpochToUtSeconds)/86400.;
            printf("%c %.10f %c %.4f %.3f\n",body,TerrestrialTimeDays(ut)+2451545.,
                   "-NPATH"[kind],DeltaTSeconds(ut),peak);
            from=peak+60;
        } while(TimeSupported(from));
        assert(next(kMaxSupportedTimeSeconds,&end,&last)==api::Ok() && end==peak && last==kind);
        assert(next(kMaxSupportedTimeSeconds+1,&end,&last)!=api::Ok());
    }
}
