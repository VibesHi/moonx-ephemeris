// W1. Times in this file are seconds from the beginning of a block of local days.
#include "mdc.h"
#include "core.h"
#include "math/utils.h"
#include "math/transform.h"
#include "math/deltat.h"
#include "refchain.h"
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
using Data=array<double,10>;  // sin phase, then XYZ and distance for each body, spare
struct Grid {
    double epoch, h;
    int first;
    vector<Data> points;
    const refchain::Chain& de;
    int n;
    const double *times,*offsets;

    double delta(double t) const {
        if (!n) return mdc::DeltaTSeconds((epoch-64+t)/D);
        int i=clamp(int(upper_bound(times,times+n,t)-times),1,n-1);
        return offsets[i-1]+(offsets[i]-offsets[i-1])*(t-times[i-1])/(times[i]-times[i-1]);
    }
    Data sample(double t, bool mean) const {
        double u=(epoch-64+t)/D, tt=u+delta(t)/D;
        auto at=de.at(DJ00+tt);
        auto m=at.apparent(301), s=at.apparent(10);
        Data a{sin(m.lon-s.lon)};
        double g=mean ? mdc::GlobalStellarTime((epoch+t)/mdc::kJulianCenturySeconds)*2*M_PI/D
                      : iauGst06a(DJ00,u,DJ00,tt);
        int j=1;
        for (auto p : {m,s}) {
            if (mean) {
                double eps=mdc::EclipticInclination((epoch+t)/mdc::kJulianCenturySeconds);
                double l=p.lon, b=p.lat, y=sin(l)*cos(b), z=sin(b);
                p.ra=atan2(y*cos(eps)-z*sin(eps),cos(l)*cos(b));
                p.dec=asin(y*sin(eps)+z*cos(eps));
            }
            double a0=g-spin*t-p.ra;
            a[j++]=cos(a0)*cos(p.dec);
            a[j++]=sin(a0)*cos(p.dec);
            a[j++]=sin(p.dec);
            a[j++]=p.distKm;
        }
        return a;
    }
    void fill(double lo, double hi, bool mean) {
        points.clear();
        first=int(floor(lo/h))-5;
        for (int i=first;i<=ceil(hi/h)+5;++i) points.push_back(sample(i*h,mean));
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

// W = common limb definition, ellipsoid. S = spherical approximation.
// F = S with the library rotation. H = diagnostic, variable sizes and solar parallax.
// L = public model sampled independently of its event finders.
struct Site {
    const Grid& g;
    double lon,lat,c,s,r,z;
    Site(const Grid& g, double x,double y):g(g),lon(x*degree),lat(y*degree),c(cos(lat)),s(sin(lat)){
        double p[3];
        int rc=iauGd2gc(1,0,lat,0,p);
        assert(rc==0);
        r=p[0]/1000; z=p[2]/1000;
    }
    double height(double t,int b,char mode) const {
        if (mode=='L') {
            double alt,az,e=g.epoch+t;
            if (b) {
                mdc::core::SunHorizontalAt(e,lon,lat,alt,az);
                return alt+50*arc;
            }
            mdc::core::MoonHorizontalAt(e,lon,lat,alt,az);
            return alt+34*arc+mdc::core::MoonSemidiameterAt(e);
        }
        auto a=g.get(t);
        int i=1+4*b;
        double l=spin*t+lon, x=cos(l)*a[i]-sin(l)*a[i+1], y=a[i+2], d=a[i+3];
        double up=x*c+y*s;
        if (b && mode!='H') return up+sin(50*arc);
        if (mode=='S'||mode=='F') {
            double alt=asin(clamp(up,-1.,1.));
            return alt-asin(6378/d)*cos(alt)+34*arc+asin(1737.4/d);
        }
        double range=sqrt(d*d+r*r+z*z-2*d*(r*x+z*y));
        double sd=asin((b ? 695700. : 1737.4)/(mode=='H' ? range : d));
        return (d*up-r*c-z*s)/range+sin(34*arc+sd);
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

// Refine sampled local extrema on both sides of the nearest grid point. A pair
// of roots entirely inside a sampling interval can then supply two brackets.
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

extern "C" double model(double t){return mdc::DeltaTSeconds((t-64)/D);}
extern "C" void lists(const char* slice,const char* file,double epoch,int days,
                      double lon,int count,const double* lat,int fine,
                      int n,const double* times,const double* offsets) {
    refchain::Chain de(slice);
    FILE* out=fopen(file,"w");
    assert(out);
    double lo=-34*D,hi=(days+34)*D,step=7200./fine;
    Grid g{epoch,10800./fine,0,{},de,n,times,offsets};
    for (bool mean : {false,true}) {
        if (mean && n) break;
        g.fill(lo-D,hi+D,mean);
        if (!mean) {
            scan(out,'W',2,lo,hi,D,[&](double t){return g.get(t)[0];});
            // Test interpolation off-grid against direct DE441 and SOFA evaluations.
            double err=0,when=0;
            for (double t=0.057*D;t<days*D;t+=D) {
                auto p=g.get(t), q=g.sample(t,false);
                for (int i=0;i<9;++i) {
                    double diff=abs(p[i]-q[i])/(i==4||i==8 ? q[i] : 1);
                    if (diff>err) {err=diff; when=t;}
                }
            }
            fprintf(out,"check %.12g %.3f\n",err,when);
        }
        for (int j=0;j<count;++j) {
            Site site(g,lon,lat[j]);
            fprintf(out,"site %.9f\n",lat[j]);
            for (char mode : {'W','S','F','L','H'}) {
                if (mean!=(mode=='F') || (n && mode!='H' && mode!='W') || (!n && mode=='H')) continue;
                for (int b=0;b<2;++b) {
                    if (b && mode=='S') continue; // same as W
                    scan(out,mode,b,lo,hi,step,[&](double t){return site.height(t,b,mode);});
                }
            }
        }
    }
    fclose(out);
}
