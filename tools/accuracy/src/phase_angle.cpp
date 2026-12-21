// Validate both light-time legs against Horizons 43 before using DE441
// as the daily reference. All phase angles have the vertex at the Moon.
#include "common.h"
#include <stdexcept>
#include "moon/lunar_series.h"
#include "sun/solar_series.h"

double refPhase(double d, double& raw) {
    double b=tdb(d), tm=0, ts=0;
    Vec obs=earth(b),m,v,ve,vm,s;
    // Offsets keep the lunar light time separate from the TT epoch.
    for(int i=0;i<4;i++) {
        m=add(earth(b,&ve,tm),1,state(9,b,&vm,tm));
        tm=-norm(add(m,-1,obs))/light;
    }
    for(int i=0;i<4;i++) {
        s=state(10,b,nullptr,ts);
        ts=tm-norm(add(s,-1,m))/light;
    }
    // Aberrate the incoming solar direction using the Moon's barycentric
    // velocity at reflection. Keep the ray to Earth astrometric.
    Vec sun=add(s,-1,m),toObs=add(obs,-1,m),w=unit(sun);
    raw=iauSepp(sun.data(),toObs.data());
    v=scale(add(vm,1,ve),1/light);
    Vec a;
    iauAb(w.data(),v.data(),norm(sun)/au,sqrt(1-iauPdp(v.data(),v.data())),a.data());
    return iauSepp(a.data(),toObs.data());
}

// Separate spherical-to-vector evaluation for derivative sensitivity.
struct Pair{ Vec moon, sun; };
Pair pairAt(double d) {
    auto m=mdc::MoonBeforeNutation(d);
    auto s=mdc::SunBeforeNutation(d);
    return {scale(xyz(m.lonRad,m.latRad),m.distAu*mdc::kKmPerAu),scale(xyz(s.lonRad,s.latRad),s.radiusAu*au)};
}
double trial(double d,double h) {
    Pair now=pairAt(d);
    double l=max(lo,d-h),r=min(hi,d+h);
    auto before=pairAt(l), after=pairAt(r);
    Vec sun=add(unit(add(now.sun,-1,now.moon)),1/((r-l)*light),add(after.moon,-1,before.moon));
    Vec obs=scale(add(unit(now.moon),1/((r-l)*light),add(after.sun,-1,before.sun)),-1);
    return iauSepp(sun.data(),obs.data());
}

void direct(const string& path,const string& name,int n) {
    ifstream input(path+"/phase-"+name+".txt");
    string line;
    while(getline(input,line) && line!="$$SOE") {}
    int seen=0;
    while(getline(input,line) && line!="$$EOE") {
        replace(line.begin(),line.end(),',',' ');
        istringstream row(line);
        double jd,k,sto,phi;
        if(!(row>>jd>>k>>sto>>phi)) throw runtime_error("unreadable Horizons phase row");
        ++seen;
        const double d=jd-J,t=engine(d);
        double raw,a,p,lit;
        const double ref=refPhase(d,raw);
        ok(mdcMoonPhaseAngle(t,&a));
        ok(mdcPhaseInfo(t,&p,&lit));
        double mr,md,mk,sr,sd,sk;
        ok(mdcMoonEquatorial(t,&mr,&md,&mk));
        ok(mdcSunEquatorial(t,&sr,&sd,&sk));
        const double e=iauSeps(mr,md,sr,sd), triangle=atan2(sk*sin(e),mk-sk*cos(e));
        score("ref",name,d,(ref-phi*deg)/sec);
        score("raw",name,d,(raw-phi*deg)/sec);
        score("angle",name,d,(a-phi*deg)/sec);
        score("sto",name,d,(a-sto*deg)/sec);
        score("lit",name,d,(acos(clamp(2*lit-1,-1.,1.))-phi*deg)/sec);
        score("triangle",name,d,(triangle-phi*deg)/sec);
        score("q10",name,d,100*lit-k);
        score("columns",name,d,(sto-phi)*3600);
    }
    if(seen!=n || line!="$$EOE") throw runtime_error("incomplete Horizons phase table");
}

int main(int argc,char** argv) {
    if(argc!=3) return 2;
    init(argv[1]);
    direct(argv[2],"wide",2001);
    direct(argv[2],"daily",2557);
    direct(argv[2],"solar",289);
    direct(argv[2],"lunar",289);
    // Quantity 43 is printed to 0.0001 degree. The independent computation
    // must reproduce it to half a unit plus 0.001 arcsecond.
    if(abs(stats.at("ref all *").peak)>.181) throw runtime_error("phase reference mismatch");
    constexpr int n=50*36525;
    for(int i=0;i<=n;++i) {
        const double t=mdc::kMinSupportedTimeSeconds+day*i,d=tt(t);
        double raw,a;
        const double ref=refPhase(d,raw);
        ok(mdcMoonPhaseAngle(t,&a));
        if(!(a>=0 && a<=M_PI)) throw runtime_error("phase angle range");
        const double delta=(a-ref)/sec;
        score("grid","all",d,delta);
        if(i==0 || i==n) score("ends","all",d,delta);
        if(ref<deg || ref>M_PI-deg) score("alignment","all",d,delta);
        if(abs(ref-M_PI/2)<deg) score("right","all",d,delta);
        const double r=norm(state(9,tdb(d)));
        if(r<360000) score("near","all",d,delta);
        if(r>405000) score("far","all",d,delta);
    }
    for(int i=0;i<=50000;++i) {
        const double d=i==50000?hi:lo+(hi-lo)*(i/50000.);
        const double base=trial(d,.01);
        for(double h: {.001,.005,.02}) score("step",to_string(h),d,(base-trial(d,h))/sec);
    }
    report();
}
