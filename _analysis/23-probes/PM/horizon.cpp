#include "ref.hpp"
// Additional end-to-end control. Hold the Moon fixed to DE441 and change
// the common horizon model to true equator + apparent sidereal time, then WGS84.
struct Event{double t,tt,kind,rate,lon;};
constexpr double phi=M_PI/4;
int main(int argc,char** argv){
    load(argv[1]);
    FILE* f=fopen("rise.bin","rb");assert(f);
    std::vector<Event> ev;Event row;
    while(fread(&row,sizeof(row),1,f))ev.push_back(row);
    fclose(f);
    V obs; assert(!iauGd2gc(1,0,phi,0,obs.data()));obs=obs*(.001);
    std::vector<V> out(ev.size());
    parallel(ev.size(),[&](int i){
        Event q=ev[i];double dp,de;
        iauNut06a(2451545.,q.tt,&dp,&de);
        double tdb=clockTdb(q.tt);
        auto h=[&](double dt,bool ellipsoid,bool direct=false){
            double ut=(q.t+dt-64)/86400.,tt=mdc::TerrestrialTimeDays(ut);
            double p=dp,e=de,rm[3][3],eps;
            if(direct)iauNut06a(2451545.,tt,&p,&e);
            double rb[3][3],rp[3][3],rbp[3][3],rn[3][3];
            iauPn06(2451545.,tt,p,e,&eps,rb,rp,rbp,rn,rm);
            double st=iauGst06(2451545.,ut,2451545.,tt,rm);
            auto v=calc(tt,direct?clockTdb(tt):tdb).app;
            V m;iauS2p(v[0]/A+p,v[1]/A,v[2],m.data());
            double y=m[1]*cos(eps+e)-m[2]*sin(eps+e);
            double z=m[1]*sin(eps+e)+m[2]*cos(eps+e);
            V r{m[0]*cos(st)+y*sin(st),y*cos(st)-m[0]*sin(st),z};
            if(ellipsoid)r=r-obs;
            double d=length(r),alt=asin((r[0]*cos(phi)+r[2]*sin(phi))/d);
            if(!ellipsoid)alt-=asin(6378./d)*cos(alt);
            return (alt+asin(1737.4/d))*A+34*60;
        };
        double maxCheck=0;
        for(int j=0;j<2;j++){
            double a=0,b=1,x=h(a,j),y=h(b,j);
            for(int k=0;k<6 && fabs(y)>.0005;k++){
                double c=b-y*(b-a)/(y-x);
                a=b;x=y;b=c;y=h(b,j);
            }
            assert(fabs(y)<.001 && fabs(b)<100);
            if(i%100==0)maxCheck=std::max(maxCheck,fabs(h(b,j,true)));
            out[i][j]=b;
        }
        out[i][2]=maxCheck;
    });
    save("horizon.bin",out);
}
