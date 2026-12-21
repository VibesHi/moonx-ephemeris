// Every phase, tropical Sun and Moon sign change and 13-sign constellation change returned by the
// API, each solved again as an independent DE441 + SOFA root at TT.
// Usage:
//   crossings <DE441 slice> <from> <to>   walk the interval, in Julian centuries from J2000
//   crossings <DE441 slice>               planet relative angles: rows "index body k inferior t"
//                                         on stdin
// Output, one row per event: family (0 phase, 1 Sun 30 deg, 2 Moon 30 deg, 3 Sun 13 signs,
// 4 Moon 13 signs, 5 planet), k, index, library time, reference TT JD, library minus reference
// seconds, body and target differences in arcseconds, rate in degrees per day, solver miss and
// reference residual in seconds, 0/1 hidden behind the Sun, library UT seconds, control,
// previous solar crossing error and previous minus forward (TT seconds, zero for other bodies).
// Times are seconds since J2000 noon on the indicated scale. Every sign bracket is checked.
#include "reference.h"
#include "mdc.h"
#include "mdc_astro.h"
#include "mdc_planets.h"
#include "math/deltat.h"
#include "math/utils.h"
#include <sofa.h>
#include <sofam.h>
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace {
constexpr double day = DAYSEC, origin = DJ00;
double tt(double t) {
    double u = t-64;
    return u+mdc::DeltaTSeconds(u/day);
}
double engine(double s) {
    double t=s+64;
    for (int i=0;i<4;i++) t+=s-tt(t);
    assert(std::abs(s-tt(t))<0.00004);
    return t;
}
void check(int rc) { assert(rc==0); }
double longitude(int id, double t) {
    double l, b, d;
    if (id==301) check(mdcMoonEcliptic(t,&l,&b,&d));
    else if (id==10) check(mdcSunEcliptic(t,&l,&d));
    else check(mdcPlanetEcliptic(t,id,&l,&b,&d));
    return l;
}

// Constellation sign starts: solve in B1875 coordinates, iterating the longitude of a point on the
// ecliptic of date until its right ascension or declination reaches the boundary.
struct Boundary {
    double b[3][3];
    Boundary() {
        double jd1,jd2;
        iauEpb2jd(1875,&jd1,&jd2);
        iauPmat06(jd1,jd2,b);
    }
    double start(int k, double jd, double psi) {
        constexpr int minutes[]={100,197,353,473,555,691,855,0,976,1056,1200,1312,0};
        constexpr double guess[]={28.69,53.42,90.14,117.99,138.04,173.85,217.81,
                                  241.05,247.64,266.24,299.66,327.49,351.65};
        double e[3][3],inv[3][3],r[3][3];
        iauEcm06(origin,jd-origin,e);
        iauTr(e,inv);
        iauRxr(b,inv,r);
        double l=(guess[k]+1.4*(jd-origin)/36525)*DD2R;
        for (int i=0;i<7;i++) {
            double c=std::cos(l), s=std::sin(l);
            double a[]={c,s,0}, v[]={-s,c,0}, p[3], d[3];
            iauRxp(r,a,p);
            iauRxp(r,v,d);
            double ra,dec,err,rate;
            iauC2s(p,&ra,&dec);
            if (minutes[k]) {
                err=iauAnpm(ra-minutes[k]*DD2R/4);
                rate=(p[0]*d[1]-p[1]*d[0])/(1-p[2]*p[2]);
                assert(rate>0);
            } else {
                err=dec+(k==7?20:4)*DD2R;
                rate=d[2]/std::cos(dec);
                assert((k==7 ? -rate : rate)>0);
            }
            if (std::abs(err)<3e-15) return iauAnp(l+psi);
            l-=err/rate;
        }
        std::abort();
    }
} edges;

enum Family { Phase, Sun, Moon, Sun13, Moon13, Planet };
struct Place {
    double lon,target;
    bool hidden=false;
    bool nearer=false;
    double psi=0;
    double f() const { return iauAnpm(lon-target); }
};
struct Event {
    Family family;
    int k,id;
    bool relative() const { return family==Phase || family==Planet; }
    bool moving() const { return family==Sun13 || family==Moon13; }
    double angle() const { return k*(relative()?90.:30.)*DD2R; }
    Place lib(double t) const {
        double target=angle();
        if (relative()) target+=longitude(10,t);
        if (moving()) {
            double starts[13];
            check(mdcZodiacConstellationStarts(t,starts));
            target=starts[k];
        }
        return {longitude(id,t),target};
    }
    Place ref(const reference::Chain& de, double jd) const {
        auto at=de.at(jd);
        auto p=at.apparent(id); // default Horizons disk convention
        double target=angle();
        bool nearer=false;
        if (relative()) {
            auto s=at.apparent(10);
            target+=s.lon;
            nearer=p.distKm<s.distKm;
        }
        if (moving()) target=edges.start(k,jd,at.nutationLongitude());
        return {p.lon,target,p.behindSun,nearer,at.nutationLongitude()};
    }
    double measure(const reference::Chain& de, double t, int index, int inferior=0) const {
        double s=tt(t);
        double w=family==Planet ? 1200 : id==10 ? 256 : 32;
        double a=origin+(s-w)/day, b=origin+(s+w)/day;
        double fa=ref(de,a).f(), fb=ref(de,b).f();
        if (moving() && !(fa*fb<0)) {
            // The shallow Scorpius edge amplifies precession differences.
            w*=5;
            a=origin+(s-w)/day; b=origin+(s+w)/day;
            fa=ref(de,a).f(); fb=ref(de,b).f();
        }
        if (!(fa*fb<0)) {
            std::fprintf(stderr,"unbracketed %d %d %.6f %.9f %.9f\n",family,k,t,fa,fb);
            std::abort();
        }
        double rate=(fb-fa)/((b-a)*day);
        assert(std::abs(fa-fb)<0.01 && std::abs(rate)>1e-8);
        if (family!=Planet) assert(rate>0);
        double jd=0;
        for (int i=0;i<6;i++) {
            double mid=a-fa*(b-a)/(fb-fa);
            double h=0.00036/day;
            double lo=mid-h, hi=mid+h;
            double fl=ref(de,lo).f(), fh=ref(de,hi).f();
            if (fl*fh<=0) {
                assert((hi-lo)*day<0.0008 && (fh-fl)*rate>0);
                jd=lo-fl*(hi-lo)/(fh-fl);
                assert(jd>=lo && jd<=hi);
                break;
            }
            if (fl*fa>0) { a=lo; fa=fl; }
            else { b=hi; fb=fh; }
        }
        assert(jd>0);
        double r=(jd-origin)*day;
        auto p=ref(de,jd);
        assert(std::abs(p.f()/rate)<0.00015);
        if (family==Planet && id<3) assert(p.nearer==bool(inferior));
        double u=engine(r);
        auto m=lib(u);
        double body=iauAnpm(m.lon-p.lon), target=iauAnpm(m.target-p.target);
        double miss=lib(t).f()/rate;
        double control=0;
        if (moving()) {
            double psi,eps,obl,tr;
            check(mdcNutation(u,&psi,&eps,&obl,&tr));
            control=(target-(psi-p.psi))/DAS2R;
        }
        if (family==Planet)
            control=(lib(u+60).f()-lib(u-60).f())*DR2D*day/120;
        // One row per event. Store the library time at full precision, the
        // solved TT JD, signed errors in seconds, and diagnostics in arcsec.
        double back=0,delta=0;
        if (family==Sun || family==Sun13) {
            double w;
            const double before=std::min(t+day,mdc::kMaxSupportedTimeSeconds);
            if(family==Sun) check(mdcMostRecentSunLongitude(before,k*30*DD2R,&w));
            else {
                int entered;
                check(mdcMostRecentSunZodiacConstellation(before,&w,&entered));
                assert(entered==k);
            }
            assert(std::isfinite(w) && w<before && std::abs(w-t)<.01);
            back=tt(w)-r;
            delta=tt(w)-s;
        }
        std::printf("%d %d %d %.17g %.17g %.9f %.9f %.9f %.9f %.9f %.9f %d %.17g %.9f %.9f %.9f\n",
            family,k,index,t,jd,s-r,body/DAS2R,target/DAS2R,rate*day*DR2D,
            miss,p.f()/rate,p.hidden,u-64,control,back,delta);
        return r;
    }
};

void walk(const reference::Chain& de, Family f, double first, double end) {
    int id=(f==Sun || f==Sun13) ? 10 : 301;
    int n=f==Phase ? 4 : (f==Sun13 || f==Moon13) ? 13 : 12;
    int next=-1,count=0;
    double from=first, prev=tt(first), maxAlias=0;
    auto visit=[&](double time,int k) {
        assert(time>from && time<end && k>=0 && k<n);
        if (count) assert(k==next);
        else {
            // Confirm the same first crossing independently in the reference.
            Event current{f,k,id}, last{f,(k+n-1)%n,id};
            double jd=origin+prev/day;
            assert(current.ref(de,jd).f()<0 && last.ref(de,jd).f()>=0);
        }
        auto r=Event{f,k,id}.measure(de,time,count);
        double limit=(f==Phase ? 10 : id==10 ? 50 : 4)*day;
        assert(r>prev && r-prev<limit && r<tt(end));
        prev=r;
        next=(k+1)%n;
        ++count;
        from=time+60;
    };
    if (f==Phase) {
        MdcPhaseEvent rows[1024];
        while (from<end) {
            int len;
            check(mdcPhasesInRange(from,end,rows,1024,&len));
            for (int i=0;i<len;i++) visit(rows[i].when,rows[i].kind);
            if (len<1024) break;
        }
    } else {
        while (from<end) {
            int k;
            double t;
            if (f==Sun) {
                k=(int(longitude(10,from)/(30*DD2R))+1)%12;
                check(mdcNextSunLongitude(from,k*30*DD2R,&t));
            } else if (f==Moon) {
                double l,other;
                check(mdcNextZodiacIngress(from,&t,&l));
                k=std::lround(l/(30*DD2R));
                check(mdcNextMoonLongitude(from,l,&other));
                assert(std::isfinite(other));
                maxAlias=std::max(maxAlias,std::abs(t-other));
                if (std::abs(t-other)>=0.01)
                    std::fprintf(stderr,"Moon solver gap %.17g %.17g %.17g %d %.9f\n",
                                 from,t,other,k,t-other);
            } else if (f==Sun13) check(mdcNextSunZodiacConstellation(from,&t,&k));
            else check(mdcNextMoonZodiacConstellation(from,&t,&k));
            assert(std::isfinite(t));
            if (t>=end) break;
            visit(t,k);
        }
    }
    assert(count);
    double jd=origin+tt(end)/day;
    Event current{f,next,id}, last{f,(next+n-1)%n,id};
    assert(current.ref(de,jd).f()<=0 && last.ref(de,jd).f()>0);
    std::fprintf(stderr,"%.0f %d %d %.9f\n",first,f,count,maxAlias);
}
}

int main(int argc, char** argv) {
    if (argc!=2 && argc!=4) return 1;
    reference::Chain de(argv[1]);
    if (argc==2) {
        int i,id,k,inf;
        double t;
        while (std::scanf("%d%d%d%d%lf",&i,&id,&k,&inf,&t)==5)
            Event{Planet,k,id}.measure(de,t,i,inf);
        assert(std::feof(stdin));
    } else {
        double a=std::atof(argv[2])*mdc::kJulianCenturySeconds;
        double b=std::atof(argv[3])*mdc::kJulianCenturySeconds;
        assert(mdc::TimeSupported(a) && mdc::TimeSupported(b) && a<b);
        for (auto f:{Phase,Sun,Sun13,Moon,Moon13}) walk(de,f,a,b);
    }
    return std::fflush(stdout)!=0;
}
