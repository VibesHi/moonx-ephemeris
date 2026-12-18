// Run this directory's run.py in a tree with src/ and tests/sources.sh from 21337aa.
// check() uses that revision's GeometricSunEcliptic to compare the Sun and Moon at the same TT.
// The runner builds this against the private copy and IAU SOFA iauNut00b.
#define kArcsecToRad pnScale
#define kArcsecPerTurn pnTurn
#include "math/nutation2000b.cpp"
#undef kArcsecToRad
#undef kArcsecPerTurn
#include "math/nutation.h"
#include "math/deltat.h"
#include "math/utils.h"
#include "astro/sidereal.h"
#include "sun/solar_series.h"
#include "moon/lunar_series.h"
#include "mdc.h"
#include "mdc_astro.h"
#include <algorithm>
#include <atomic>
#include <cassert>
#include <cstdio>
#include <string>
#include <thread>
#include <vector>

extern "C" void iauNut00b(double,double,double*,double*);
namespace original {void Nutation2000B(double,double&,double&);}
using mdc::countPN;
constexpr double day=86400., rad=mdc::kArcsecToRad, pi=3.14159265358979323846;
constexpr double tmin=mdc::kMinSupportedTimeSeconds, tmax=mdc::kMaxSupportedTimeSeconds;
constexpr int N[]={5,8,10,13,16,20,30,40,77}, K=9;
constexpr int years[]={-2000,-1000,0,1000,1900,2100,3001}, E=6;
double jan(int year) {
    int a=year+4799;
    return 307+365*a+a/4-a/100+a/400-32045-2451545-.5;
}
double ut(double t) {return (t-64.)/day;}
double eng(double d) {return d*day+64.;}
int era(double d) {
    int i=0;
    while (i<E-1 && d>=jan(years[i+1])) ++i;
    return i;
}
struct Stats {
    long long n=0, extra=0, missing=0;
    double sum=0, sq=0, peak=0, date=0;
    void worst(double x, double d) {
        if (std::abs(x)>std::abs(peak)) {peak=x; date=d;}
    }
    void add(double x, double d) {
        assert(std::isfinite(x));
        if (!n) date=d;
        ++n; sum+=x; sq+=x*x; worst(x,d);
    }
    void print(const std::string& kind,int i,int k) const {
        std::printf("%s,%d,%d,%lld,%.16g,%.16g,%.16g,%.16g,%lld,%lld\n",kind.c_str(),i,N[k],n,sum,sq,peak,date,extra,missing);
    }
};
struct Series {
    Stats st[E][K];
    void add(int k,double x,double d) {st[era(d)][k].add(x,d);}
    void print(const std::string& name) const {
        for(int i=0;i<E;++i) for(int k=0;k<K;++k) if(st[i][k].n) st[i][k].print(name,i,k);
    }
};

struct Angles {double p=0,e=0;};
using Errors = std::array<Angles,K>;
// Add omitted terms from smallest up. This is equivalent to subtracting
// the full solution, without cancellation of the common leading terms.
Errors tails(double tt) {
    const double t=tt/36525.;
    const double arg[]={485868.249036+1717915923.2178*t,1287104.79305+129596581.0481*t,
        335779.526232+1739527262.8478*t,1072260.70369+1602961601.2090*t,450160.398036-6962890.5431*t};
    std::array<double,5> theta;
    for(int j=0;j<5;j++) theta[j]=std::fmod(arg[j],1296000.)*rad;
    mdc::DelaunayMultiples m(theta);
    Errors result{};
    double p=0,e=0;
    for(int j=76,k=K-2;j>=5;--j) {
        const auto& row=mdc::kTerms[mdc::rankPN[j]];
        double c,s; m.Of(row.n,c,s);
        const auto& a=row.c;
        p+=(a[0]+a[1]*t)*s+a[2]*c;
        e+=(a[3]+a[4]*t)*c+a[5]*s;
        if(j==N[k]) result[k--]={-1e-7*p,-1e-7*e};
    }
    return result;
}

// For each omitted (a+bt)sin(wd)+c cos(wd) or its quadrature,
// bound the second derivative in arcsec/day^2, |t| < 41 centuries.
Errors curvature() {
    const double freq[]={1717915923.2178,129596581.0481,1739527262.8478,1602961601.2090,-6962890.5431};
    Errors bound{};
    for(int k=0;k<K;k++) for(int j=N[k];j<77;j++) {
        const auto& row=mdc::kTerms[mdc::rankPN[j]];
        double w=0;
        for(int i=0;i<5;i++) w+=row.n[i]*freq[i];
        w=std::abs(w)*rad/36525.;
        auto term=[&](int i) {
            double b=std::abs(row.c[i+1]);
            return ((std::abs(row.c[i])+41*b+std::abs(row.c[i+2]))*w*w+2*b*w/36525.)*1e-7;
        };
        bound[k].p+=term(0);
        bound[k].e+=term(3);
    }
    return bound;
}
void refine(Stats& st,int k,double Angles::*axis,double bound,double d,double h,double a,double b) {
    // Error of linear interpolation <= max |f''| h^2/8. Only subdivide
    // intervals that can improve the incumbent absolute peak.
    if(std::max(std::abs(a),std::abs(b))+bound*h*h/8 <= std::abs(st.peak)+1e-10) return;
    double m=tails(d+h/2)[k].*axis;
    st.worst(m,d+h/2);
    refine(st,k,axis,bound,d,h/2,a,m);
    refine(st,k,axis,bound,d+h/2,h/2,m,b);
}
void grid() {
    Series psi,eps,eo,chkP,chkE;
    Errors lim=curvature();
    constexpr double h=.125;
    for(int i=0;i<E;++i) {
        double begin=jan(years[i]), end=jan(years[i+1]);
        Errors prev{};
        for(double d=begin; d<=end; d+=h) {
            auto err=tails(d);
            double p,e,u,v;
            mdc::Nutation2000BFull(d,p,e);
            iauNut00b(2451545.,d,&u,&v);
            if(d<end) {
                chkP.st[i][K-1].add(p-u/rad,d);
                chkE.st[i][K-1].add(e-v/rad,d);
            }
            const bool daily=d<end && std::floor(d+.5)==d+.5;
            double base=daily?mdc::astro::EquationOfOrigins(d,p,e):0;
            for(int k=0;k<K;++k) {
                auto& a=psi.st[i][k]; auto& b=eps.st[i][k];
                if(d<end) {
                    a.add(err[k].p,d); b.add(err[k].e,d);
                } else {
                    a.worst(err[k].p,d); b.worst(err[k].e,d);
                }
                if(d!=begin && k<K-1) {
                    refine(a,k,&Angles::p,lim[k].p,d-h,h,prev[k].p,err[k].p);
                    refine(b,k,&Angles::e,lim[k].e,d-h,h,prev[k].e,err[k].e);
                }
                if(daily) {
                    countPN=N[k]; double x,y;
                    mdc::Nutation2000B(d,x,y);
                    assert(std::abs(x-u/rad-err[k].p)<1e-11 && std::abs(y-v/rad-err[k].e)<1e-11);
                    eo.st[i][k].add((base-mdc::astro::EquationOfOrigins(d,x,y))/(15*rad),d);
                }
            }
            prev=err;
        }
        std::fprintf(stderr,"finished grid era %d\n",i);
    }
    psi.print("psi"); eps.print("eps"); eo.print("gast");
    chkP.print("sofaP"); chkE.print("sofaE");
}

void check() {
    Series common,stockP,stockE;
    for (double d=jan(-2000);d<jan(3001);++d) {
        double p,e,x,y,base=0;
        original::Nutation2000B(d,p,e);
        countPN=5;
        mdc::Nutation2000B(d,x,y);
        stockP.add(0,p-x,d);
        stockE.add(0,e-y,d);
        for(int k=K-1;k>=0;k--) {
            countPN=N[k];
            double separation=mdc::EclipticGeoMoon(d).lonDeg-mdc::GeometricSunEcliptic(d).lonDeg;
            if(k==K-1) base=separation;
            common.add(k,3600.*std::remainder(separation-base,360.),d);
        }
    }
    common.print("common"); stockP.print("stockP"); stockE.print("stockE");
}
double diff(double a,double b) {return std::remainder(a-b,2*pi);}
double phaseRoot(double t,int kind) {
    auto angle=[](double v) {
        double x;
        assert(mdcElongation(v,&x)==0);
        return x;
    };
    for (int j=0;j<2;j++) {
        double rate=diff(angle(t+60),angle(t-60))/120.;
        assert(rate>1.e-6 && rate<4.e-6);
        t-=diff(angle(t),kind*pi/2)/rate;
    }
    return t;
}
void events() {
    Series sol,moon,elong,phRaw,phPolished,season,cross;
    double check=0, lag=0, astro=0;
    // UT midnight, identical public input on both sides. Test the actual
    // two epochs in the core and the common-epoch cancellation separately.
    for(double d=std::ceil(ut(tmin)+.5)-.5; d<=ut(tmax); d++) {
        double t=eng(d), m0=0,s0=0;
        double tMoon=mdc::TerrestrialTimeDays(d), tSun=mdc::TerrestrialTimeDays(d-1/173.1446326846693);
        auto dm=tails(tMoon), ds=tails(tSun);
        double p,e,mean,ob,x,y;
        assert(mdcNutation(t,&p,&e,&mean,&ob)==0);
        iauNut00b(2451545.,tMoon,&x,&y);
        astro=std::max({astro,std::abs(p-x)/rad,std::abs(e-y)/rad});
        for(int k=K-1;k>=0;k--) {
            double m,s,b,r;
            countPN=N[k];
            assert(mdcMoonEcliptic(t,&m,&b,&r)==0 && mdcSunEcliptic(t,&s,&r)==0);
            if(k==K-1) {m0=m; s0=s;}
            double a=diff(m,m0)/rad, z=diff(s,s0)/rad;
            sol.add(k,z,d); moon.add(k,a,d); elong.add(k,a-z,d);
            check=std::max({check,std::abs(a-dm[k].p),std::abs(z-ds[k].p)});
            lag=std::max(lag,std::abs((a-z)-(dm[k].p-ds[k].p)));
        }
    }
    std::fprintf(stderr,"max lambda tail mismatch %.12g, differential %.12g, astro %.12g arcsec\n",check,lag,astro);
    assert(check<1e-8 && lag<1e-8 && astro<1e-11);
    for(int deg=0;deg<360;deg+=15) {
        double from=tmin;
        while(from<tmax) {
            double ref=0;
            for(int k=K-1;k>=0;k--) {
                countPN=N[k];
                double t;
                assert(mdcNextSunLongitude(from,deg*pi/180.,&t)==0 && std::isfinite(t));
                if(k==K-1) ref=t;
                assert(std::abs(t-ref)<30 && ref>from);
                if(ref>tmax) break;
                cross.add(k,t-ref,ut(ref));
                if(deg%90==0) season.add(k,t-ref,ut(ref));
            }
            from=ref+300*day;
        }
    }
    double from=tmin;
    int last=-1;
    while(from<tmax) {
        double ref=0,exact=0;
        for(int k=K-1;k>=0;k--) {
            countPN=N[k];
            double t;
            int kind;
            assert(mdcNextPhaseAfter(from,&t,&kind)==0 && std::isfinite(t));
            if(k==K-1) {
                ref=t;
                if(last>=0) assert(kind==(last+1)%4);
                last=kind;
            }
            assert(kind==last && std::abs(t-ref)<30 && ref>from);
            if(ref>tmax) break;
            double polished=phaseRoot(t,kind);
            if(k==K-1) exact=polished;
            phRaw.add(k,t-ref,ut(ref));
            phPolished.add(k,polished-exact,ut(ref));
        }
        from=ref+4*day;
    }
    sol.print("sun"); moon.print("moon"); elong.print("elong");
    phRaw.print("phase"); phPolished.print("root"); season.print("season"); cross.print("solar15");
}

// Evaluate every complete UT day. Retain the API's actual scan and termination
// rules. Count absence changes separately. Polish every pair to distinguish
// solver stopping effects from changes to the underlying altitude crossing.
double polish(bool moon,double phi,double t) {
    auto limb=[&](double v){
        double h,z,r=16.*pi/10800;
        int rc=(moon?mdcMoonHorizontal:mdcSunHorizontal)(v,0,phi,&h,&z);
        assert(rc==0);
        if(moon) assert(mdcMoonSemidiameter(v,&r)==0);
        return h+34.*pi/10800+r;
    };
    for (int i=0;i<3;i++) {
        double correction=limb(t)*2/(limb(t+1)-limb(t-1));
        assert(std::abs(correction)<2.);
        t-=correction;
        if(std::abs(correction)<.0001) break;
    }
    return t;
}
void horizons() {
    std::atomic<int> next(0);
    constexpr int block=20000;
    const double first=std::ceil(ut(tmin)+.5)-.5, last=std::floor(ut(tmax)+.5)-.5;
    auto work=[&]() {
        while(true) {
            double start=first+next.fetch_add(1)*block;
            if(start>=last) break;
            for(int lat:{45,70}) for(int moon:{0,1}) {
                double phi=lat*pi/180;
                auto fn=moon?mdcMoonRiseSet:mdcSunRiseSet;
                Series rs[2],roots[2];
                for(double d=start; d<std::min(last,start+block); ++d) {
                    int i=era(d);
                    double ref[2], val[2], root[2];
                    for(int k=K-1;k>=0;--k) {
                        countPN=N[k];
                        assert(fn(eng(d),0,phi,&val[0],&val[1])==0);
                        for(int j:{0,1}) {
                            auto& st=rs[j].st[i][k];
                            if(k==K-1) ref[j]=val[j];
                            if(std::isfinite(val[j]) && std::isfinite(ref[j])) {
                                assert(std::abs(val[j]-ref[j])<3600);
                                st.add(val[j]-ref[j],ut(ref[j]));
                                double v=polish(moon,phi,val[j]);
                                if(k==K-1) root[j]=v;
                                roots[j].st[i][k].add(v-root[j],ut(root[j]));
                            } else if(std::isfinite(val[j])) ++st.extra;
                            else if(std::isfinite(ref[j])) ++st.missing;
                        }
                    }
                }
                for(int j:{0,1}) {
                    std::string name=std::string(moon?"m":"s")+std::to_string(lat)+(j?"set":"rise");
                    rs[j].print(name);
                    roots[j].print("root"+name);
                }
            }
            std::fprintf(stderr,"finished UT block %.1f\n",start);
            std::fflush(stdout);
        }
    };
    std::thread a(work),b(work),c(work);
    work(); a.join(); b.join(); c.join();
}

int main(int argc, char **argv) {
    assert(argc==2 && jan(2000)==-.5);
    std::string mode(argv[1]);
    std::puts("metric,era,N,n,sum,sq,peak,date,extra,missing");
    if(mode=="grid") grid();
    else if(mode=="check") check();
    else if(mode=="events") events();
    else if(mode=="horizon") horizons();
    else return 1;
}
