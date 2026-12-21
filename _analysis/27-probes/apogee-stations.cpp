// Compare the nearest projected-rate zero to any sign disagreement on
// the Horizons sample. Link the same objects as the accuracy apogee sweep.
// Usage: apogee-stations <DE441 slice>
#include "tools/accuracy/src/common.h"
#include "tests/goldens/apogee.h"

double longitude(double d) {
    Vec v,h,e;
    auto r=state(9,tdb(d),&v);
    v=scale(v,1/day);
    iauPxp(r.data(),v.data(),h.data());
    iauPxp(v.data(),h.data(),e.data());
    auto axes=ecl(d);
    return lon(mul(axes,add(unit(r),-1/4.0350323562548013e5,e)))+nut(d,true);
}

double rate(double d,bool ref) {
    if(ref) return angle(longitude(d+.01)-longitude(d-.01))/.02/sec;
    double a,b,c;
    ok(mdcMoonApogeeEcliptic(engine(d),1,&a,&b,&c));
    return c/sec;
}

double reversal(double d,bool ref) {
    double l=d-.2,r=d+.2;
    const bool sign=rate(l,ref)>0;
    assert((rate(r,ref)>0)!=sign);
    while((r-l)*day>.01) {
        double m=(l+r)/2;
        if((rate(m,ref)>0)==sign) l=m; else r=m;
    }
    return ((l+r)/2-d)*day;
}

int main(int argc,char **argv) {
    if(argc!=2) return 2;
    init(argv[1]);
    for(size_t i=0;i<std::size(apogee::directions);++i) {
        const double jd=apogee::rows[i].jd,d=jd-J;
        const double sample=apogee::directions[i].oscRate/sec;
        const double got=rate(d,false);
        if((got>0)!=(sample>0)) {
            const double a=reversal(d,false),b=reversal(d,true);
            printf("row %zu JD %.3f sample %.9g library %.9g ref %.9g arcsec/day, "
                   "zero in %.6f vs %.6f seconds, difference %+.6f s\n",
                   i,jd,sample,got,rate(d,true),a,b,a-b);
        }
    }
}
