#include "common.h"
#include "../R/refchain.h"
int main(int argc,char **argv){
    string root=argv[1];
    init(root);readChiron(root);
    refchain::Chain chain((root+"/de441/de441_rec125225_182977.bin").c_str());
    double d=1597825.776509157-J;
    for(int s:{-180,-60,-5,-2,2,5,60,180}){
        double r,x=d+s/day;
        ok(mdcPlanetLongitudeRate(engine(x),9,&r));
        double ref=deriv([&](double u){return chain.apparent(9,J+u).lon;},x,1./32);
        printf("Pluto %+d s: API %.8f R %.8f arcsec/day\n",s,r/sec,ref/sec);
    }
    for(int s:{-86400,-180,-60,-5,-2,2,5,60,180}){
        double w;int k;
        ok(mdcNextPlanetStation(engine(d+s/day),9,&w,&k));
        printf("from %+d s: kind %d root %.3f s relative to join\n",s,k,(tt(w)-d)*day);
    }
    ifstream f(root+"/p23/W5/turns");
    double t,x,api;int id,k;
    map<int,double> gaps;
    double minGap=1e6;
    while(f>>id>>t>>x>>api>>k){
        if(gaps.count(id))minGap=min(minGap,t-gaps[id]);
        gaps[id]=t;
        if(abs(t+J-1032340.72643)<.01 || abs(t+J-1040385.26432)<.01 || abs(t+J-1597825.77650)<.01){
            auto matched=[&](double u){return Sky(u).position(id)+nut(u,false);};
            auto rate=[&](double u){return deriv(matched,u,1./32);};
            double b=t;
            for(int i=0;i<4;i++)b-=rate(b)*.005/(rate(b+.005)-rate(b));
            printf("id %d TT %.9f API-R %.5f, API-B %.5f, B-R %.5f s\n",id,t+J,(tt(api)-t)*day,(tt(api)-b)*day,(b-t)*day);
        }
    }
    printf("nearest turns %.9f d\n",minGap);
    // Compare the two node conventions at the longitude maximum.
    double l,r;
    d=1460541-J;
    ok(mdcMoonNode(engine(d),1,&l,&r));
    Vec v,h;
    Vec p=state(9,tdb(d),&v);
    iauPxp(p.data(),v.data(),h.data());
    auto m=ecl(d);
    auto w=mul(m,h);
    double ref=iauAnp(atan2(w[0],-w[1])+nut(d,true));
    printf("node JD 1460541 API %.10f DE %.10f deg\n",l/deg,ref/deg);
}
