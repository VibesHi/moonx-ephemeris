// Longitude rates of the planets and Chiron every five days against a five-point derivative of the
// reference longitude, and the brackets of every rate reversal for the station search.
// Usage: rates <DE441 slice> <Horizons chiron.txt> <brackets output>
#include "common.h"
int main(int argc,char **argv){
    assert(argc==4);
    init(argv[1]);readChiron(argv[2]);
    FILE *f=fopen(argv[3],"w");
    constexpr double h=1./128;
    map<int,pair<double,double>> last;
    for(double d=lo;;d=min(hi,d+5)){
        Sky c(d),a(d-2*h),b(d-h),u(d+h),v(d+2*h);
        auto psi=[&](bool full){return deriv([&](double x){return nut(x,full);},d,h);};
        double pa=psi(true),pb=psi(false);
        double t=clamp(engine(d),mdc::kMinSupportedTimeSeconds,mdc::kMaxSupportedTimeSeconds);
        int k=round((d-lo)/5);
        for(int id:{1,2,4,5,6,7,8,9,chiron}){
            if(id==chiron && (d<2305448.5-J || d>2634166.5-J))continue;
            double e,r; c.position(id,&e);
            string z=to_string(id);
            double raw=(8*angle(u.position(id)-b.position(id))-angle(v.position(id)-a.position(id)))/(12*h);
            if(e<deg || k%100==0){
                double near=deriv([&](double x){return Sky(x).position(id);},d,e<deg?1./4096:h/2);
                score(e<deg?"nearstep":"step",z,d,(raw-near)/sec);
                if(e<deg)raw=near;
            }
            double ref=raw+pa;
            ok(mdcPlanetLongitudeRate(t,id,&r));
            score("rate",z,d,(r-ref)/sec);
            score("matched",z,d,(r-raw-pb)/sec);
            score(e>=3*deg?"clear":e<.27*deg?"disk":"near",z,d,(r-ref)/sec);
            if(e<deg){
                double x=(angle(Sky(d+1./24).position(id)-Sky(d-1./24).position(id))*12);
                score("hour",z,d,(r-x-pb)/sec);
                score("stencil",z,d,(x-raw)/sec);
            }
            if(r*ref<0)score("flip",z,d,(r-ref)/sec);
            if(id==chiron && d>cx.front().first+40 && d<cx.back().first-40){
                double y=deriv([&](double x){return Sky(x).position(id,nullptr,2);},d,h);
                score("sparse",z,d,(raw-y)/sec);
            }
            auto [prev,rate]=last[id];
            if(rate*ref<0)fprintf(f,"%d %.13f %.13f %.14g %.14g\n",id,prev,d,rate,ref);
            last[id]={d,ref};
        }
        if(k%50000==0)fprintf(stderr,"grid %d\n",k);
        if(d==hi)break;
    }
    fclose(f);
    report();
}
