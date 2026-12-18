// Nutation, the true Lahiri ayanamsa, meridian right ascension, Chiron, aspect decisions, the
// Sun-Moon arc and the constellation sign starts and membership, every five days (starts and
// membership every 50 days), against SOFA, DE441 and the CDS boundaries.
// Usage: frame <DE441 slice> <Horizons chiron.txt> <CDS directory>
// The CDS directory holds VI/42 data.dat and VI/49 bound_18.dat and bound_20.dat.
#include "constellations.h"
#include "math/nutation.h"
#include "reference.h"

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
