#include "sofa.h"
#include "math/frames.h"
#include "math/nutation.h"
#include "math/deltat.h"
#include <cmath>

constexpr double as=648000/M_PI;
extern "C" void epochs(int n, double *tt, double *out){
    for(int i=0;i<n;++i) out[i]=iauDtdb(2451545.,tt[i],0,0,0,0);
}

extern "C" void project(int n,double *tt,double *inputs,double *out) {
    double bias[3][3];
    iauPmat06(2451545.,0,bias);
    for(int i=0;i<n;++i,out+=20,inputs+=15){
        double t=tt[i],r[3][3],dp,de,v[3],a[3],p[3];
        iauEcm06(2451545.,t,r);
        iauNut00b(2451545.,t,&dp,&de);
        auto sph=[](double *q,double *o){iauC2s(q,o,o+1);};
        auto ecl=[&](double *q,double *o){double u[3]; iauRxp(r,q,u); sph(u,o);};
        // Geometric, iterated astrometric, proper, fixed-light-time, EMB.
        ecl(inputs,out); ecl(inputs+3,out+2);
        double *vel=inputs+6;
        iauSxp(1/iauPm(inputs+3),inputs+3,p);
        iauAb(p,vel,iauPm(inputs),sqrt(1-iauPdp(vel,vel)),a);
        ecl(a,out+4); ecl(inputs+9,out+6); ecl(inputs+12,out+8);
        out[10]=dp; out[11]=iauPm(inputs); out[12]=iauPm(inputs+12);
        // Same DE direction, projected with core P03 instead of Fukushima-Williams.
        iauRxp(bias,inputs,v);
        auto eqm=mdc::Precess({v[0],v[1],v[2]},t,mdc::PrecessDir::From2000);
        auto ec=mdc::EquatorialToEcliptic(eqm,mdc::MeanObliquityDeg(t));
        out[13]=ec.elon*M_PI/180; out[14]=ec.elat*M_PI/180;
        // Exact transpose of the near-orthogonal VSOP rotation applied to Earth.
        double vs[3]={-v[0]+.000000479966*v[1],
                      -.000000440360*v[0]-.917482137087*v[1]-.397776982902*v[2],
                      .000000190919*v[0]+.397776982902*v[1]-.917482137087*v[2]};
        sph(vs,out+15);
        double ut=t;
        for(int j=0;j<4;++j) ut=t-mdc::DeltaTSeconds(ut)/86400;
        out[17]=ut;
        double ds;
        mdc::Nutation2000B(t,out[18],ds);
        mdc::Nutation2000B(mdc::TerrestrialTimeDays(ut-1./173.1446326846693),out[19],ds);
        out[18]/=as; out[19]/=as;
    }
}
