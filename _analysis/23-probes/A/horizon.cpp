// Compare the same rise/set criterion and UT-to-TT clock at three sites.
#include "refchain.h"
#include "math/deltat.h"
#include "mdc.h"
#include <sofa.h>
#include <sofam.h>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace {
double tt(double u) { return u+mdc::DeltaTSeconds(u/DAYSEC); }
double jan(int year) {
    double a,b;
    assert(!iauCal2jd(year,1,1,&a,&b));
    return (a-DJ00+b)*DAYSEC;
}

void compare(const refchain::Chain& de, int site, int year, int id, int kind,
             double lon, double lat, double u) {
    auto limb=[&](double x) {
        double d=tt(x)/DAYSEC;
        auto p=de.apparent(id,DJ00+d);
        double gast=iauGst06a(DJ00,x/DAYSEC,DJ00,d);
        double az,h;
        iauHd2ae(gast+lon-p.ra,p.dec,lat,&az,&h);
        if (id==10) return h+50*DAS2R*60;
        return h-std::asin(6378/p.distKm)*std::cos(h)+34*DAS2R*60+std::asin(1737.4/p.distKm);
    };
    double a=u-90, b=u+90, fa=limb(a), fb=limb(b);
    assert(fa*fb<0 && (fa>0)==bool(kind));
    double rate=(fb-fa)/(b-a);
    double m=a-fa/rate;
    for (int i=0;i<5;i++) {
        double f=limb(m);
        m-=f/rate;
        if (std::abs(f/rate)<0.00015) break;
    }
    assert(a<m && m<b && limb(m-0.00038)*limb(m+0.00038)<=0);
    std::printf("%d %d %d %d %.17g %.17g %.17g %.9f\n",site,year,id,kind,u,m,tt(m),tt(u)-tt(m));
}
}

int main(int argc,char** argv) {
    assert(argc==4);
    refchain::Chain de(argv[1]);
    int part=std::atoi(argv[2]), n=std::atoi(argv[3]);
    constexpr double east[]={0,90,-120}, north[]={0,45,-35};
    int seq=0;
    for (int y=-2000;y<=2999;y++) {
        if ((y+2000)%50>1 && (y<1700 || y>2100) && y<2998) continue;
        if (seq++%n!=part) continue;
        double stop=jan(y+1);
        for (int j=0;j<3;j++) {
            double lon=east[j]*DD2R, lat=north[j]*DD2R;
            for (double local=jan(y);local<stop;local+=DAYSEC) {
                double d=local-east[j]*240; // window starts at local mean midnight
                for (int id : {10,301}) {
                    double t[2];
                    auto func=id==10 ? mdcSunRiseSet : mdcMoonRiseSet;
                    assert(!func(d+64,lon,lat,&t[0],&t[1]));
                    for (int k=0;k<2;k++) {
                        if (std::isnan(t[k])) { assert(id==301); continue; }
                        assert(t[k]>=d+64 && t[k]<d+64+DAYSEC);
                        compare(de,j,y,id,k,lon,lat,t[k]-64);
                    }
                }
            }
        }
    }
    return std::fflush(stdout)!=0;
}
