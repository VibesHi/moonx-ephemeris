// Decompose setting and rising times at the reference instant. Restore
// apparent sidereal time alone by changing the local hour angle via longitude.
#include "mdc.h"
#include "math/transform.h"
#include "math/utils.h"
#include <sofa.h>
#include <sofam.h>
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>

namespace {
struct Sum {
    int n=0;
    double sq[6]={};
    void add(double time,double ang,double solve,double stars) {
        ++n;
        double v[]={time,ang,solve,time-ang-solve,stars,time-stars};
        for (int j=0;j<6;j++) sq[j]+=v[j]*v[j];
    }
};
Sum a[3][4];
}
int main() {
    int i,y,id,k;
    double l,u,s,e;
    while (std::scanf("%d%d%d%d%lf%lf%lf%lf",&i,&y,&id,&k,&l,&u,&s,&e)==8) {
        constexpr double east[]={0,90,-120}, north[]={0,45,-35};
        auto height=[&](double ut, double shift=0.0) {
            double h,az,r;
            double x=east[i]*DD2R+shift, z=north[i]*DD2R;
            if (id==301) {
                assert(!mdcMoonHorizontal(ut+64,x,z,&h,&az));
                assert(!mdcMoonSemidiameter(ut+64,&r));
                return h+34*60*DAS2R+r;
            }
            assert(!mdcSunHorizontal(ut+64,x,z,&h,&az));
            return h+50*60*DAS2R;
        };
        double rate=(height(u+10)-height(u-10))/20;
        double miss=height(u), solve=height(l)/rate;
        double gast=iauGst06a(DJ00,u/DAYSEC,DJ00,s/DAYSEC);
        double hour=mdc::GlobalStellarTime((u+64)/mdc::kJulianCenturySeconds)*D2PI/DAYSEC;
        double stars=(height(u,iauAnpm(gast-hour))-miss)/rate;
        int j=k+(id==301?2:0);
        a[0][j].add(e,-miss/rate,solve,stars);
        if (y>=1700 && y<=2100) a[1][j].add(e,-miss/rate,solve,stars);
        if (y<-1000) a[2][j].add(e,-miss/rate,solve,stars);
    }
    assert(std::feof(stdin));
    for (int g=0;g<3;g++) for (int j=0;j<4;j++) {
        auto v=a[g][j];
        std::printf("%d %d %d",g,j,v.n);
        for (double d:v.sq) std::printf(" %.14g",d);
        std::puts("");
    }
}
