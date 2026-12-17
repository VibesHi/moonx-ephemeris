// Independent syzygy census. Uses no library code or catalogue seeds.
#include "refchain.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <algorithm>
using namespace refchain;
constexpr double a=6378.137, day=86400, deg=M_PI/180;
double dot(Vec x, Vec y){return x[0]*y[0]+x[1]*y[1]+x[2]*y[2];}
Vec xyz(Place p) {
    double r = p.distKm/a;
    return {r*cos(p.dec)*cos(p.ra), r*cos(p.dec)*sin(p.ra), r*sin(p.dec)};
}
struct Plane {
    double x,y,d,z,r,dm,ds;
    double d2() const { return x*x+y*y; }
    void write() const {printf(" %.12g %.12g %.12g %.12g %.12g %.12g %.12g",x,y,d,z,r,dm,ds);}
};

struct Alignment {
    const Chain& de;
    bool solar;
    int mode;
    double phase(double t) const {
        auto at=de.at(t);
        return remainder(at.apparent(301).lon-at.apparent(10).lon-(solar?0:M_PI),2*M_PI);
    }
    Plane operator()(double t) const {
        auto at=de.at(t);
        auto m=mode==1?at.geometricMoon():at.apparent(301);
        auto s=at.apparent(10);
        Vec moon=xyz(m), axis=xyz(s);
        if(mode==2){ // NAOJ 1995 centre-of-figure convention, sensitivity only
            double l=m.lon+.50*deg/3600, b=m.lat-.25*deg/3600, e=at.trueObliquity();
            double y=cos(b)*sin(l), z=sin(b);
            moon={cos(b)*cos(l),cos(e)*y-sin(e)*z,sin(e)*y+cos(e)*z};
            for(double& c:moon) c*=m.distKm/a;
        }
        if(solar) for(int i=0;i<3;i++) axis[i]-=moon[i];
        double r=sqrt(dot(axis,axis));
        for(auto& c:axis) c/=r;
        double ra=atan2(axis[1],axis[0]), d=asin(axis[2]);
        Vec east={-sin(ra),cos(ra),0}, north={-cos(ra)*sin(d),-sin(ra)*sin(d),cos(d)};
        return {dot(moon,east),dot(moon,north),d,dot(moon,axis),r,m.distKm/a,s.distKm/a};
    }
    double peak(double t) const {
        // Newton on squared offset. Recheck derivative more widely to bound finite difference noise.
        for(double sec : {600.,100.,15.,30.}){
            double h=sec/day, l=(*this)(t-h).d2(), m=(*this)(t).d2(), r=(*this)(t+h).d2();
            assert(l+r>2*m);
            double dt=0.5*sec*(l-r)/(l+r-2*m);
            if(sec==30) assert(fabs(dt)<0.003);
            else t+=dt/day;
        }
        return t;
    }
};

int main(int argc, char** argv) {
    assert(argc==2);
    Chain de(argv[1]);
    double maxPhase=0, maxShift=0, maxReach=0, maxPeak=0;
    for(int k=-49476;k<=12381;k++)for(bool solar : {true,false}){
        Alignment sky{de,solar,false};
        double seed=2451550.1+(k+(solar?0:.5))*29.530589;
        double t=seed;
        for(int i=0;i<3;i++){
            double f=sky.phase(t), v=(sky.phase(t+.01)-f)/.01;
            assert(v>0.16 && v<0.28);
            t-=f/v;
        }
        maxPhase=std::max(maxPhase,fabs(sky.phase(t))/deg);
        maxShift=std::max(maxShift,fabs(t-seed));
        double p=sky.peak(t);
        auto base=sky(p);
        maxPeak=std::max(maxPeak,fabs(p-t));
        // Upper envelope for both penumbral radii plus the receiving body.
        // Even a 3% enlargement of Earth + solar terms is conservative.
        maxReach=std::max(maxReach,1.03*(1+base.dm*(110.+1)/base.r)+.273);
        if(base.d2()>1.7*1.7) continue;
        for(int mode=0;mode<3;mode++){
            sky.mode=mode;
            double tt=mode?sky.peak(p):p;
            auto plane=sky(tt);
            assert((plane.z>0)==solar);
            printf("%c %d %d %.10f",solar?'S':'L',k,mode,tt);
            plane.write();
            if(solar) for(double h : {-3.,-1.5,1.5,3.,0.75}) sky(tt+h/24).write();
            puts("");
        }
    }
    fprintf(stderr,"Max phase error %.6g deg, max seed shift %.6f d\n",maxPhase,maxShift);
    fprintf(stderr,"Max reach %.6f, max peak shift %.6f d\n",maxReach,maxPeak);
    assert(maxReach<1.65 && maxPeak<.1);
    assert(maxPhase<1e-5 && maxShift<1.2);
}
