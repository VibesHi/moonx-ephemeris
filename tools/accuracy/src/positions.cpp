// Positions of the Sun, Moon and planets against the DE441 + SOFA reference on a six-hour grid
// over the whole supported interval, both endpoints included.
// Usage: positions <DE441 slice> [steps per day, default 4]
// Output, one row per century and field: century, field, N, sum, sum of squares, signed extreme,
// TT JD of the extreme. Fields (library minus reference, arcseconds unless stated):
//   0-4    geometric Moon: longitude, latitude, range km, right ascension, declination
//   5-9    apparent Moon: the same five, with the geometric range at reception
//   10     geometric minus apparent Moon longitude (reference only)
//   11-12  library ecliptic rotated with the reference true obliquity, vs geometric Moon RA, Dec
//   13-15  Sun: longitude, latitude, retarded range km
//   16     SOFA P03 classical angles with 2000B nutation minus 06A, longitude nutation
//   17-18  first and last TT JD of the century (bookkeeping)
//   10*(body+1) + 0..7 for Mercury, Venus, Mars..Pluto (bodies 1, 2, 4..9): longitude, latitude,
//          range km with deflection kept behind the solar disc; library longitude and latitude
//          against the reference apparent ray in the classical 2000B frame; longitude and latitude
//          with the Horizons convention behind the disc; 0/1 behind the disc
#include "reference.h"
#include "mdc.h"
#include "mdc_planets.h"
#include "math/deltat.h"
#include "math/utils.h"
#include "sun/solar_series.h"
#include <sofa.h>
#include <sofam.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <thread>

using namespace reference;
struct Stat {
    int n = 0;
    double sum=0, ss=0, extreme=0, jd=0;
    void put(double x, double time) {
        if (!std::isfinite(x)) throw std::runtime_error("nonfinite position");
        if (!n || std::abs(x)>std::abs(extreme)) { extreme=x; jd=time; }
        ++n; sum+=x; ss+=x*x;
    }
    void dump(int century, int field) const {
        if (n) std::printf("%d %d %d %.17g %.17g %.17g %.12f\n",century,field,n,sum,ss,extreme,jd);
    }
};
double delta(double a, double b) { return iauAnpm(a-b)*DR2AS; }
void check(int status) { if (status) throw std::runtime_error("library call failed"); }

// Diagnostic only: SOFA's alternative P03 parameterization with 2000B nutation, applied to the
// same apparent ICRF ray as the main reference.
void classic(double tt, double r[3][3], double& dpsi) {
    double e0,psi,omega,eps,chi,tmp;
    iauP06e(DJ00,tt,&e0,&psi,&omega,&tmp,&tmp,&tmp,&tmp,&eps,&chi,
            &tmp,&tmp,&tmp,&tmp,&tmp,&tmp,&tmp);
    iauPmat06(DJ00,0,r);
    iauRx(e0,r); iauRz(-psi,r); iauRx(-omega,r); iauRz(chi,r);
    iauRx(eps,r);
    iauNut00b(DJ00,tt,&dpsi,&tmp);
    iauRz(-dpsi,r);
}

void century(const Chain& de, int index, int steps) {
    Stat stats[110];
    const int size=36525*steps;
    for (int sample=size*index; sample<size*(index+1)+(index==9); ++sample) {
        const double t=sample*(DAYSEC/steps), ut=(t-mdc::kEngineEpochToUtSeconds)/DAYSEC;
        const double tt=mdc::TerrestrialTimeDays(ut), jd=DJ00+tt;
        auto at=de.at(jd);
        auto put = [&](int id,double x){ stats[id].put(x,jd); };
        double l,b,r,ra,dec,km;
        check(mdcMoonEcliptic(t,&l,&b,&r));
        check(mdcMoonEquatorial(t,&ra,&dec,&km));
        // The two lunar ranges come from different paths; they may differ by rounding only.
        if (std::abs(r-km)>.0001) throw std::runtime_error("different Moon distances");
        auto ecl = [&](int id,const Place& ref) {
            put(id,delta(l,ref.lon)); put(id+1,delta(b,ref.lat)); put(id+2,r-ref.distKm);
        };
        auto moon = [&](int id,const Place& ref) {
            ecl(id,ref); put(id+3,delta(ra,ref.ra)); put(id+4,delta(dec,ref.dec));
        };
        auto geo=at.geometricMoon(), app=at.apparent(301);
        moon(0,geo); moon(5,app);
        put(10,delta(geo.lon,app.lon));
        // Change just the rotation used for the library's equatorial output.
        double mat[3][3], p[3], q[3];
        iauS2c(l,b,p); iauIr(mat); iauRx(-at.trueObliquity(),mat); iauRxp(mat,p,q);
        iauC2s(q,&ra,&dec);
        put(11,delta(ra,geo.ra)); put(12,delta(dec,geo.dec));
        check(mdcSunEcliptic(t,&l,&r));
        const auto sun=mdc::ApparentSunEcliptic((t/mdc::kJulianCenturySeconds*
                            mdc::kJulianCenturySeconds-mdc::kEngineEpochToUtSeconds)/DAYSEC);
        if (std::abs(delta(l,sun.lonDeg*DD2R))>1e-8) throw std::runtime_error("Sun path");
        b=sun.latDeg*DD2R;
        ecl(13,at.apparent(10));
        double psi;
        classic(tt,mat,psi);
        put(16,delta(psi,at.nutationLongitude()));
        if (sample==size*index) put(17,jd);
        if (sample==size*(index+1)-1+(index==9)) put(18,jd);
        for (int body : {1,2,4,5,6,7,8,9}) {
            int id=body*10+10;
            check(mdcPlanetEcliptic(t,body,&l,&b,&r));
            auto ref=at.apparent(body,Disk::KeepBending);
            ecl(id,ref);
            iauRxp(mat,ref.apparent.data(),q);
            iauC2s(q,&ra,&dec);
            put(id+3,delta(l,ra)); put(id+4,delta(b,dec));
            Place h=ref.behindSun ? at.apparent(body) : ref;
            put(id+5,delta(l,h.lon)); put(id+6,delta(b,h.lat));
            put(id+7,ref.behindSun);
        }
    }
    for (int k=0;k<110;++k) stats[k].dump(2000+index*100,k);
    std::fflush(stdout);
}

int main(int argc,char** argv) {
    if (argc<2) return 1;
    Chain de(argv[1]);
    int steps=argc>2 ? std::stoi(argv[2]) : 4;
    if (steps<1 || steps>24 || 24%steps) return 1;
    std::atomic<int> next{-40};
    auto worker=[&] {
        for (;;) {
            int i=next++;
            if (i>=10) break;
            century(de,i,steps);
        }
    };
    std::thread a(worker),b(worker);
    worker(); a.join(); b.join();
}
