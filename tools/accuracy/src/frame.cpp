// Nutation, the true Lahiri ayanamsa, meridian right ascension, Chiron, aspect decisions, the
// Sun-Moon arc and the constellation sign starts and membership, every five days (starts and
// membership every 50 days), against SOFA, DE441 and the CDS boundaries.
// Usage: frame <DE441 slice> <Horizons chiron.txt> <CDS directory>
// The CDS directory holds VI/42 data.dat and VI/49 bound_18.dat and bound_20.dat.
#include "constellations.h"
#include "math/nutation.h"
#include "reference.h"
#include "core.h"
#include <sofam.h>

// Independent IAU/SOFA reference. Subtract the geodetic station vector
// from the solar centre in true equatorial axes. Use the up component
// for the horizon decision and the eastern ecliptic intersection for Asc.
void fortune(double t,double d,const reference::Epoch& epoch,const reference::Place& sun,
             const reference::Place& moon,int i) {
    constexpr double latitudes[]={-90,-80,-66.56,-40,0,45,66.56,80,90};
    const double phi=latitudes[i%9]*deg;
    const double lambda=remainder(137.5*i,360.)*deg;
    const double theta=iauGst06a(J,(t-64)/day,J,d)+lambda;
    Vec site,up=xyz(theta,phi),east=xyz(theta+M_PI/2,0);
    ok(iauGd2gc(WGS84,theta,phi,0,site.data()));
    Vec top=add(scale(xyz(sun.ra,sun.dec),sun.distKm),-.001,site);
    const bool daylight=iauPdp(up.data(),top.data())>=0;
    const double eps=epoch.trueObliquity();
    Vec pole=xyz(-M_PI/2,M_PI/2-eps),r;
    iauPxp(pole.data(),up.data(),r.data());
    if(iauPdp(r.data(),east.data())<0) r=scale(r,-1);
    const double asc=atan2(r[1]*cos(eps)+r[2]*sin(eps),r[0]);
    const double arc=iauAnp(daylight ? moon.lon-sun.lon : sun.lon-moon.lon);
    const double expected=iauAnp(asc+arc);
    double got,ramc,a,mc,l,b,dist,s,alt,az;
    int flag;
    ok(mdcParsFortunae(t,lambda,phi,&got,&flag));
    ok(mdcChartAngles(t,lambda,phi,&ramc,&a,&mc));
    ok(mdcMoonEcliptic(t,&l,&b,&dist));
    ok(mdcSunEcliptic(t,&s,&dist));
    ok(mdcSunHorizontal(t,lambda,phi,&alt,&az));
    assert(got>=0 && got<2*M_PI && flag==int(alt>=0));
    // Rotate a unit vector by the signed arc as a second check of
    // implementation using the same public positions and chart frame.
    double Q[3][3];
    Vec p=xyz(a,0),q;
    iauIr(Q);iauRz(flag?s-l:l-s,Q);iauRxp(Q,p.data(),q.data());
    score("lot","sameInputs",d,angle(got-lon(q)));
    score("lot","day",d,flag);
    score("lot","halfCircle",d,flag!=int(iauAnp(s-a)>=M_PI));
    score("lot","rise",d,flag!=int(mdc::core::SunAboveHorizon(t,lambda,phi)));
    score("lot","wrong",d,flag!=int(daylight));
    score("lot","allError",d,angle(got-expected)/sec);
    const double alternative=iauAnp(a+l-s);
    score("lot","oneArc",d,angle(got-alternative)/deg);
    score("lot","oneSign",d,int(got/(30*deg))!=int(alternative/(30*deg)));
    if(flag==int(daylight)) {
        score("lot",flag?"sunUp":"sunDown",d,angle(got-expected)/sec);
        score("lot","matched",d,angle(got-expected)/sec);
        score("lot","sign",d,int(got/(30*deg))!=int(expected/(30*deg)));
    }
}

double precession(double d){
    double p[16];
    iauP06e(J,d,p,p+1,p+2,p+3,p+4,p+5,p+6,p+7,p+8,p+9,p+10,p+11,p+12,p+13,p+14,p+15);
    return 85885.53*sec+p[12];
}
int main(int argc,char **argv){
    assert(argc==4);
    setup(argv[3]);init(argv[1]);readChiron(argv[2]);
    reference::Chain chain(argv[1]);
    double narrow=360,wide=0;
    for(int i=0;i<=365250;i++){
        double t=mdc::kMinSupportedTimeSeconds+i*5*day,d=tt(t),a,b,u,v,m,h,g,l;
        iauNut06a(J,d,&a,&b);
        mdc::PositionNutation(d,u,v);
        score("position","psi",d,u-a/sec);score("position","eps",d,v-b/sec);
        ok(mdcNutation(t,&m,&h,&g,&l));
        iauNut00b(J,d,&u,&v);
        score("clock","psi",d,(m-u)/sec);score("clock","eps",d,(h-v)/sec);
        ok(mdcAyanamsa(t,0,&u));
        score("Lahiri","true",d,(u-precession(d)-a)/sec);
        ok(mdcChartAngles(t,0,0,&g,&l,&h));
        score("RAMC","06A",d,angle(g-iauGst06a(J,(t-64)/day,J,d))/sec);
        if(d>2305448.5-J && d<2634166.5-J){
            ok(mdcPlanetEcliptic(t,chiron,&l,&b,&h));
            score("Chiron","lon",d,angle(l-Sky(d).position(chiron)-a)/sec);
        }
        // Compare aspect classification and signed orbs on the same pair of input angles.
        double pair[2]={},p;
        ok(mdcMoonEcliptic(t,pair,&b,&p));ok(mdcSunEcliptic(t,pair+1,&p));
        int count;MdcAspect result;
        ok(mdcAspects(pair,2,nullptr,0,&result,1,&count));
        double gap=abs(atan2(sin(pair[0]-pair[1]),cos(pair[0]-pair[1])));
        double rules[]={0,180,120,90,60,72},orbs[]={10,10,8,5,6,1};
        int found=-1;double best=10;
        for(int j=0;j<6;j++){
            double x=gap-rules[j]*deg;
            if(abs(x)<=orbs[j]*deg+1e-12 && abs(x)<abs(best)-1e-12){best=x;found=j;}
        }
        score("aspects","wrong",d,count!=(found>=0)||(count&&result.rule!=found));
        if(count)score("aspects","orb",d,(result.orbRad-best)/sec);
        auto epoch=chain.at(J+d);
        auto sun=epoch.apparent(10),moon=epoch.apparent(301);
        fortune(t,d,epoch,sun,moon,i);
        score("separation","sunmoon",d,(gap-abs(angle(moon.lon-sun.lon)))/sec);
        if(i%10==0){
            Grid grid(d);double s[13];ok(mdcZodiacConstellationStarts(t,s));
            for(int j=0;j<13;j++){
                double x=grid.root(j,s[j]-a,Direct);
                score("starts",signs[j],d,angle(s[j]-a-x)/sec);
                double w=iauAnp(s[(j+1)%13]-s[j])/deg;
                narrow=min(narrow,w);wide=max(wide,w);
                int k;ok(mdcConstellation(t,s[j],0,&k));
                assert(lookup(grid.point(x+1e-8,0,Direct))==signs[j]);
                assert(lookup(grid.point(x-1e-8,0,Direct))==signs[(j+12)%13]);
            }
            for(auto ray:{sun,moon}){
                int k;ok(mdcConstellation(t,ray.lon,ray.lat,&k));
                score("catalog","wrong",d,names[k]!=lookup(grid.point(ray.lon-a,ray.lat,Direct)));
            }
        }
    }
    fprintf(stderr,"width %.9g %.9g\n",narrow,wide);
    // The largest planet sign-change residual (Venus, 1206-09-22 TT): longitude difference and
    // reference speed there.
    double v=2161806.696962167-J;
    auto venus=[&](double d){return chain.apparent(2,J+d,reference::Disk::KeepBending).lon;};
    double x,y,z;ok(mdcPlanetEcliptic(engine(v),2,&x,&y,&z));
    fprintf(stderr,"Venus %.9g arcsec, %.9g arcsec/day\n",angle(x-venus(v))/sec,deriv(venus,v,.001)/sec);
    report();
}
