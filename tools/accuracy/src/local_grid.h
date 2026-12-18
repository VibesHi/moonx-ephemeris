// Independent rise, set and new-moon roots for the local-event sweeps. Times in this file are
// seconds from the start of a block of local days.
//
// The grid samples the DE441 + SOFA apparent Moon and Sun every few hours with the library's
// Delta T and SOFA's GAST, removes Earth's rotation and interpolates with eight-point Lagrange
// polynomials. A site's altitude function uses the library's spherical upper-limb definitions:
// the Sun's centre at -50', the Moon's upper limb at -34' with spherical parallax (6378 km) and a
// 1737.4 km lunar radius. The scanner refines sampled extrema, so a pair of roots inside one
// sampling interval still gives two brackets.
#include "mdc.h"
#include "math/utils.h"
#include "math/deltat.h"
#include "reference.h"
#include <sofa.h>
#include <sofam.h>
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <vector>

using namespace std;
constexpr double D=86400, degree=M_PI/180, arc=degree/60;
constexpr double spin=2*M_PI*1.00273781191135448/D;
using Data=array<double,10>;  // sin(Moon - Sun longitude), then XYZ and distance for each body, spare
struct Grid {
    double epoch, h;
    const reference::Chain& de;
    // Lunar distance: geometric at reception (the library's definition) or the retarded range.
    bool geometric;
    int first=0;
    vector<Data> points;
    Grid(double epoch,double h,const reference::Chain& de,bool geometric)
        : epoch(epoch),h(h),de(de),geometric(geometric) {}

    Data sample(double t) const {
        double u=(epoch-64+t)/D, tt=u+mdc::DeltaTSeconds(u)/D;
        auto at=de.at(DJ00+tt);
        auto m=at.apparent(301), s=at.apparent(10);
        if (geometric) m.distKm=at.geometricMoon().distKm;
        Data a{sin(m.lon-s.lon)};
        double g=iauGst06a(DJ00,u,DJ00,tt);
        int j=1;
        for (auto p : {m,s}) {
            double a0=g-spin*t-p.ra;
            a[j++]=cos(a0)*cos(p.dec);
            a[j++]=sin(a0)*cos(p.dec);
            a[j++]=sin(p.dec);
            a[j++]=p.distKm;
        }
        return a;
    }
    void fill(double lo, double hi) {
        points.clear();
        first=int(floor(lo/h))-5;
        for (int i=first;i<=ceil(hi/h)+5;++i) points.push_back(sample(i*h));
    }
    Data get(double t) const {
        // Eight-point Lagrange, with Earth's rapid rotation removed.
        double q=t/h;
        int i=int(floor(q))-3;
        assert(i>=first && i-first+7<int(points.size()));
        double x=q-i, left[8], right=1;
        left[0]=1;
        for (int k=1;k<8;++k) left[k]=left[k-1]*(x-(k-1));
        constexpr double inv[]={-1./5040,1./720,-1./240,1./144,-1./144,1./240,-1./720,1./5040};
        Data r{};
        for (int k=7;k>=0;--k) {
            double w=left[k]*right*inv[k];
            const auto& a=points[i-first+k];
            for (int j=0;j<9;++j) r[j]+=w*a[j];
            right*=x-k;
        }
        return r;
    }
};

struct Site {
    const Grid& g;
    double lon,lat,c,s;
    Site(const Grid& g, double x,double y):g(g),lon(x*degree),lat(y*degree),c(cos(lat)),s(sin(lat)){}
    // Altitude of the event point minus the threshold (body 0 Moon, 1 Sun); a rise is a root
    // where it increases.
    double height(double t,int b) const {
        auto a=g.get(t);
        int i=1+4*b;
        double l=spin*t+lon, x=cos(l)*a[i]-sin(l)*a[i+1], y=a[i+2], d=a[i+3];
        double up=x*c+y*s;
        if (b) return up+sin(50*arc);
        double alt=asin(clamp(up,-1.,1.));
        return alt-asin(6378/d)*cos(alt)+34*arc+asin(1737.4/d);
    }
};

template<class Fn>
double root(double a,double b,double fa,double fb,Fn f) {
    for (int i=0;i<48 && b-a>0.0002;++i) {
        double t=a-fa*(b-a)/(fb-fa);
        if (!(a<t && t<b) || i>12) t=(a+b)*.5;
        double v=f(t);
        if (abs(v)<1e-13) return t;
        if ((fa<0)==(v<0)) {a=t; fa=v;} else {b=t; fb=v;}
    }
    return (a+b)/2;
}

// Rows "<mode> <body> <kind> <seconds>": kind r (rise), s (set) or, for body 2, n (new moon,
// an upward zero of the elongation sine). Roots outside [lo, hi) are dropped.
template<class Fn>
void scan(FILE *out, char mode, int body, double lo, double hi, double step,Fn f) {
    auto emit=[&](double a,double b,double va,double vb){
        if ((va<0)==(vb<0) || (body==2 && va>=0)) return;
        double t=root(a,b,va,vb,f);
        if (t>=lo && t<hi)
            fprintf(out,"%c %d %c %.6f\n",mode,body,body==2?'n':va<0?'r':'s',t);
    };
    double a=lo-step, va=f(a), b=lo, vb=f(b);
    for (;b<=hi;b+=step) {
        double c=b+step, vc=f(c);
        if (body!=2 && abs(vb)<0.10 && (va-vb)*(vc-vb)>0 && (va<0)==(vb<0) &&
            (vc<0)==(vb<0) && ((vb<0)==(va<vb))) {
            double l=a, r=c, sign=vb<0 ? -1 : 1;
            for (int j=0;j<38;++j) {
                double p=l+(r-l)/3, q=r-(r-l)/3;
                if (sign*f(p)<sign*f(q)) r=q; else l=p;
            }
            double m=(l+r)/2,v=f(m);
            if ((v<0)!=(vb<0)) {emit(a,m,va,v); emit(m,c,v,vc);}
        }
        emit(a,b,va,vb);
        a=b; va=vb; vb=vc;
    }
}
