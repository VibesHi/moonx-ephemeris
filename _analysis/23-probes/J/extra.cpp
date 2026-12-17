#include "astro/eclipses.cpp"
#include "math/frames.h"
#include <sofa.h>
#include <cassert>
#include <cstdio>
#include <array>
using namespace mdc;
using namespace mdc::astro;
int main(){
    // A second stencil checks the local minimum on the same ephemeris.
    for(int k:{0,1}){
        double start=-1460970.5*86400;
        FILE* file=fopen(k?"solar.peak":"lunar.peak","wb");assert(file);
        for(;;){
            auto e=(k?NextSolarEclipse:NextLunarEclipse)(start);
            const double t=e.peakSec,tt=TerrestrialTimeDays((t-64)/86400.);
            assert(t>start);
            if(tt>=365607.5)break;
            auto f=[&](double dt){
                const auto g=GeometryAt(t+dt);
                const double r=k?SolarAxisDistance(g):LunarAxisDistance(g);
                return r*r;
            };
            const double c=f(0),a=f(-90),b=f(90),d=f(-180),h=f(180);
            double diff=(8*(b-a)-(h-d))/(12*90.);
            double dd=(16*(a+b)-30*c-d-h)/(12*90.*90.);
            assert(dd>0);
            double row[]={tt,diff/dd};
            assert(fwrite(row,sizeof row,1,file)==1);
            start=t+60.;
        }
        fclose(file);
    }
    // Independent check of the actual frame and the fitted equation of the origins.
    FILE* file=fopen("orientation","wb");assert(file);
    FILE* input=fopen("../ref","rb");assert(input);
    fseek(input,8*27*sizeof(double),SEEK_SET);
    for(int i=0;i<1826578;i++){
        double r[27];assert(fread(r,sizeof r,1,input)==1);
        const double tt=i-1460970.,t=tt/36525.,x=(t+15.)/25.;
        double q[3][3],m[3][3],a[3][3],b[3][3],c[3][3],n[3][3],e;
        iauEcm06(2451545.,tt,q);
        iauPn06(2451545.,tt,r[6],r[7],&e,a,b,c,n,m);
        const auto matrix=BiasPrecession(tt,0,0);
        double worst=0;
        for(int j=0;j<3;j++){
            Vector3 v=j==0?matrix.r0:j==1?matrix.r1:matrix.r2;
            auto p=EquatorialToEcliptic(v,MeanObliquityDeg(tt)).vec;
            worst=std::fmax(worst,std::fabs(p.x-q[0][j]));
            worst=std::fmax(worst,std::fabs(p.y-q[1][j]));
            worst=std::fmax(worst,std::fabs(p.z-q[2][j]));
        }
        auto tilt=EarthTiltAt(tt);
        auto evaluate=[&](){
            const double om=(450160.398036+t*(-6962890.5431+t*(7.4722+t*(.007702-.00005939*t))))*kArcsecToRad;
            double angle=0;
#include "math/origins.inc"
            return iauAnpm(angle+iauEra00(2451545.,0)-iauGst06(2451545.,0,2451545.,tt,m))/kArcsecToRad;
        };
        double row[]={worst,evaluate(),0};
        tilt.dpsi=r[6]/kArcsecToRad;tilt.deps=r[7]/kArcsecToRad;
        row[2]=evaluate();
        assert(fwrite(row,sizeof row,1,file)==1);
    }
    fclose(file);fclose(input);
}
