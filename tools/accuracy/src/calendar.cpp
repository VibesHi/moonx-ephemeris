// Compare at equal TT against geocentric apparent Horizons quantities 2, 20 and 31.
// The event walk also checks the previous crossing from one hour after each forward root.
#include "mdc_astro.h"
#include "math/deltat.h"
#include "math/utils.h"
#include "reference.h"
#include <sofa.h>
#include "tests/test_helpers.h"
#include "tests/goldens/usno_riseset.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <fstream>
#include <sstream>
#include <vector>

namespace {
constexpr double day=86400;
struct Errors {
    int n=0;
    double sum=0, square=0, worst=0;
    void add(double v) {
        assert(std::isfinite(v));
        ++n;
        sum+=v;
        square+=v*v;
        worst=std::max(worst,std::abs(v));
    }
    void show(const char* label) const {
        assert(n>0);
        std::printf("%s %d %.12g %.12g %.12g\n",label,n,sum/n,std::sqrt(square/n),worst);
    }
};
double jd(double t) { return 2451545+mdc::TerrestrialTimeDays((t-64)/day); }
double engine(double date) {
    double t=(date-2451545)*day+64;
    for(int i=0;i<4;i++) t-=(jd(t)-date)*day;
    return t;
}

template <class Visit> void each(const std::string& path,Visit visit) {
    std::ifstream in(path);
    std::string line;
    while(std::getline(in,line) && line!="$$SOE") {}
    while(std::getline(in,line)) {
        if(line=="$$EOE") return;
        std::replace(line.begin(),line.end(),',',' ');
        std::istringstream input(line);
        double date,a,b,c=0;
        input>>date>>a>>b;
        assert(input);
        input>>c;
        visit(date,a,b,c);
    }
    std::abort();
}

void solar(const std::string& folder,const reference::Chain& de) {
    Errors ra,dec,km,raDe,decDe,kmDe;
    each(folder+"/sun.txt",[&](double date,double a,double b,double au) {
        double r,d,k;
        assert(!mdcSunEquatorial(engine(date),&r,&d,&k));
        ra.add(3600*std::remainder(r/kDeg-a,360));
        dec.add(3600*(d/kDeg-b));
        km.add(k-au*149597870.7);
        const auto place=de.apparent(10,date);
        raDe.add(3600*std::remainder(r-place.ra,2*kPi)/kDeg);
        decDe.add(3600*(d-place.dec)/kDeg);
        kmDe.add(k-place.distKm);
    });
    ra.show("ra"); dec.show("dec"); km.show("km");
    raDe.show("raDe"); decDe.show("decDe"); kmDe.show("kmDe");
}

struct Grid {
    double first=0;
    std::vector<double> lon;
    explicit Grid(const std::string& folder) {
        for(int y=1900;y<=2100;y+=10)
            each(folder+"/moon"+std::to_string(y)+".txt",[&](double date,double l,double,double) {
                if(lon.empty()) first=date;
                const auto i=static_cast<size_t>(8*(date-first));
                if(i==lon.size()) lon.push_back(l);
                else assert(i<lon.size() && std::abs(l-lon[i])<1e-6);
            });
    }
    // Six neighbouring three-hour samples, unwrapped around the central one.
    double at(double date) const {
        double t=(date-first)*8;
        int j=int(t);
        double y=lon.at(j);
        for(int k=-2;k<=3;++k) {
            double term=std::remainder(lon.at(j+k)-lon[j],360);
            for(int m=-2;m<=3;++m) if(m!=k) term*=(t-j-m)/(k-m);
            y+=term;
        }
        return y;
    }
};

void signs(const Grid& grid,int model,const char* label) {
    Errors time,angle;
    double from=Eng(1900,1,1), l,b,k,offset=0;
    assert(!mdcMoonEcliptic(from,&l,&b,&k));
    if(model>=0) assert(!mdcAyanamsa(from,model,&offset));
    int sign=(int(std::floor((l-offset)/(30*kDeg)))+13)%12;
    while(from<Eng(2101,1,1)) {
        double next,prev;
        double target=sign*30*kDeg;
        if(model==-2) {
            int s;
            assert(!mdcNextMoonZodiacConstellation(from,&next,&s));
            if(next>=Eng(2101,1,1)) break;
            int prior;
            assert(!mdcMostRecentMoonZodiacConstellation(next+3600,&prev,&prior) && s==prior);
            double starts[13];
            assert(!mdcZodiacConstellationStarts(prev,starts));
            target=starts[s];
        } else if(model<0) {
            assert(!mdcNextMoonLongitude(from,target,&next));
            if(next>=Eng(2101,1,1)) break;
            assert(!mdcMostRecentMoonLongitude(next+3600,target,&prev));
        } else {
            assert(!mdcNextMoonLongitudeSidereal(from,model,target,&next));
            if(next>=Eng(2101,1,1)) break;
            assert(!mdcMostRecentMoonLongitudeSidereal(next+3600,model,target,&prev));
            assert(!mdcAyanamsa(prev,model,&offset));
            target+=offset;
        }
        assert(next>from && next-from<6*day);
        time.add(prev-next);
        angle.add(3600*std::remainder(grid.at(jd(prev))-target/kDeg,360));
        sign=(sign+1)%12;
        from=next+60;
    }
    time.show((std::string(label)+"Time").c_str());
    angle.show(label);
}

void windows() {
    Errors usno,dst;
    int absent=0;
    for(bool moon : {false,true}) {
        auto window=moon?mdcMoonRiseSetWindow:mdcSunRiseSetWindow;
        auto daily=moon?mdcMoonRiseSet:mdcSunRiseSet;
        for(auto r:kUsnoRiseSet) {
            double t=Eng(r.year,r.month,r.day),a,b;
            assert(!window(t,t+day,r.lonDeg*kDeg,r.latDeg*kDeg,&a,&b));
            auto check=[&](double v,int minutes) {
                if(minutes<0 || std::isnan(v)) { assert(minutes<0 && std::isnan(v)); ++absent; }
                else usno.add(v-t-60*minutes);
            };
            check(a,moon?r.moonRise:r.sunRise);
            check(b,moon?r.moonSet:r.sunSet);
        }
        // USNO's post-2007 rule, New York: 05 UT to 04 UT and the reverse.
        for(int year=2007;year<=2100;++year) for(int month:{3,11}) {
            int d=month==3?8:1;
            while((DaysFromCivil(year,month,d)+4)%7!=0) ++d;
            double start=Eng(year,month,d,month==3?5:4), end=start+(month==3?23:25)*3600;
            double lon=-74.006*kDeg, lat=40.7128*kDeg;
            double a,b,c,f,g,h;
            assert(!daily(start,lon,lat,&a,&b) && !daily(start+day,lon,lat,&c,&f));
            assert(!window(start,end,lon,lat,&g,&h));
            auto check=[&](double u,double v,double got) {
                double ref=std::isfinite(u)?u:v;
                if(ref<end) dst.add(got-ref);
                else assert(std::isnan(got));
            };
            check(a,c,g); check(b,f,h);
        }
    }
    usno.show("usno"); dst.show("dst");
    std::printf("absent %d\n",absent);
}

// Compare ordered passages with a four-hour scan of the independent
// apparent direction. Bisect each sign change to a bracket below 0.1 ms.
void transits(const char* slice) {
    reference::Chain de(slice);
    Errors residual[2], legacy;
    for (int i=0; i<5000; ++i) {
        const double start=mdc::kMinSupportedTimeSeconds + day*(std::floor(365.25*i+(i*137)%355)+3.5);
        const double lon=((i*73)%360-180)*kDeg;
        const auto sine=[&](double t) {
            const double ut=(t-64)/day, tt=mdc::TerrestrialTimeDays(ut);
            return std::sin(iauGst06a(2451545,ut,2451545,tt)+lon-de.at(2451545+tt).apparent(301).ra);
        };
        MdcMoonTransitEvent events[8];
        int n, matched=0;
        assert(!mdcMoonTransitsWindow(start,start+2*day,lon,0,events,8,&n));
        assert(n<=8);
        double v=sine(start), cursor[]={start,start};
        for (int j=1; j<=12; ++j) {
            double hi=start+j*14400, lo=hi-14400;
            const double w=sine(hi);
            if ((w<0)!=(v<0)) {
                while (hi-lo>.0001) {
                    const double mid=(lo+hi)/2;
                    if ((sine(mid)<0)==(v<0)) lo=mid;
                    else hi=mid;
                }
                const int k=v<0?0:1;
                assert(matched<n && events[matched].kind==k);
                double next;
                assert(!mdcNextMoonTransit(cursor[k],lon,0,k,&next));
                assert(next==events[matched].when && next>cursor[k]);
                cursor[k]=next;
                residual[k].add(next-(lo+hi)/2);
                ++matched;
            }
            v=w;
        }
        assert(matched==n);
        for (double t : {start,start+day}) {
            double old[2];
            assert(!mdcMoonTransit(t,lon,0,&old[0],&old[1]));
            for (int j=0; j<n; ++j) {
                const auto& e=events[j];
                if (e.when>=t && e.when<t+day) {
                    legacy.add(old[e.kind]-e.when);
                    old[e.kind]=NAN;
                }
            }
            assert(std::isnan(old[0]) && std::isnan(old[1]));
        }
    }
    residual[0].show("upper");
    residual[1].show("lower");
    legacy.show("transitDaily");
}

void bounds() {
    Errors start,end,complete;
    int missing=0;
    for(int y:{1900,2000,2024,2026,2100}) for(int deg:{-78,-70,-68,-66,-64,-60,-55,-35,0,35,55,60,64,66,68,70,78}) {
        const double lat=deg*kDeg;
        double a;
        assert(!mdcMostRecentNewMoon(Eng(y,1,1),&a));
        while(a<Eng(y+1,1,1)) {
            double cursor=a,b;
            do {
                assert(!mdcNextLunarDayStart(cursor,0,lat,&b));
                cursor+=108000;
                assert(cursor-a<35*day);
            } while(!std::isfinite(b));
            assert(b>a);
            const double mid=(a+b)/2;
            if(mid>=Eng(y,1,1) && mid<Eng(y+1,1,1)) {
                double u,v;
                int n,m;
                assert(!mdcLunarDayBounds(mid,0,lat,&n,&u,&v));
                assert(!mdcLunarDayNumber(mid,0,lat,&m) && m==n);
                start.add(u-a);
                if(b-mid<=108000) end.add(v-b);
                else { assert(std::isnan(v)); ++missing; }
                double left,right;
                assert(!mdcLunarDayInterval(mid,0,lat,&m,&left,&right));
                assert(n==m && left==u && left==a && right==b);
                assert(std::isnan(v) || v==right);
                complete.add(right-b);
                assert(!mdcLunarDayInterval(b,0,lat,&m,&left,&right));
                assert(left==b && right>b && (m==1 || m==n+1));
            }
            a=b;
        }
    }
    start.show("start"); end.show("end"); complete.show("complete");
    std::printf("missing %d\n",missing);
}
}
int main(int argc,char** argv) {
    assert(argc==3);
    transits(argv[2]);
    solar(argv[1],reference::Chain(argv[2]));
    Grid grid(argv[1]);
    signs(grid,-1,"tropical"); signs(grid,0,"lahiri"); signs(grid,1,"fagan"); signs(grid,2,"kp");
    signs(grid,3,"raman"); signs(grid,-2,"constellation");
    windows();
    bounds();
}
