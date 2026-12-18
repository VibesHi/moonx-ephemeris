// Planet stations in right ascension, as NAOJ defines them, near each printed NAOJ station: the
// library's apparent ecliptic positions are rotated to the true equator (06A nutation in
// obliquity) and the reversal of their +/-1 h right-ascension rate is bisected; the DE441
// reversal is bisected independently from the SOFA chain's apparent right ascension.
// Usage: right_ascension <DE441 slice> < rows "<body id> <printed TT seconds from J2000>"
// Output: common.h report rows for lib (library minus print), DE (DE minus print) and diff.
#include "common.h"
#include "math/nutation.h"
#include "planets/apparent.h"
#include "reference.h"
#include <iostream>
int main(int,char **argv){
    reference::Chain chain(argv[1]);
    int id;
    double stamp;
    while(cin>>id>>stamp){
        auto ra=[](const mdc::planets::Apparent& p,double d){
            double x,y;
            mdc::PositionNutation(d,x,y);
            double e=iauObl06(J,d)+y*sec;
            return atan2(sin(p.lonRad)*cos(e)-tan(p.latRad)*sin(e),cos(p.lonRad));
        };
        auto rate=[&](double d){
            double h=1./24;
            mdc::planets::Apparent a{},b{};
            assert(mdc::planets::ApparentEclipticPair(id-1,d-h,d+h,d,a,b));
            return angle(ra(b,d+h)-ra(a,d-h))/(2*h);
        };
        auto reference=[&](double d){
            return deriv([&](double v){return chain.apparent(id,J+v).ra;},d,1./32);
        };
        auto solve=[&](auto f){
            double a=stamp/day-1,b=stamp/day+1,x=f(a);
            assert(x*f(b)<0);
            for(int i=0;i<30;i++){
                double mid=(a+b)/2;
                if(x*f(mid)>0)a=mid;else b=mid;
            }
            return (a+b)/2;
        };
        double u=solve(rate),r=solve(reference);
        score("lib",to_string(id),r,u*day-stamp);
        score("DE",to_string(id),r,r*day-stamp);
        score("diff",to_string(id),r,(u-r)*day);
    }
    report();
}
