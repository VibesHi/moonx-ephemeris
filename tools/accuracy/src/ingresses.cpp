// Tropical sign changes of the planets and Chiron. The reference stations from the stations sweep
// split each track into monotone arcs (interior steps capped at 40 days); every returned sign and
// direction is checked and each root is solved again on the reference sky.
// Usage: ingresses <DE441 slice> <Horizons chiron.txt> <turns>
#include "common.h"
#include "reference.h"
int main(int argc, char** argv) {
    assert(argc==4);
    init(argv[1]); readChiron(argv[2]);
    reference::Chain chain(argv[1]);
    map<int,vector<pair<double,double>>> turns;
    ifstream in(argv[3]);
    double d,l,t; int id,k;
    while(in>>id>>d>>l>>t>>k) turns[id].push_back({d,l});
    for(int body:{1,2,4,5,6,7,8,9,chiron}){
        auto pos=[&](double v){return body==chiron ? Sky(v).position(body)+nut(v,true):
            chain.apparent(body,J+v,reference::Disk::KeepBending).lon;};
        auto &v=turns[body];
        assert(!v.empty());
        double start=body==chiron?2305447.75-J:lo,end=body==chiron?2634166.49-J:hi;
        double from=body==chiron?engine(start):mdc::kMinSupportedTimeSeconds;
        double prev=start,a=pos(start),nearest=1e12,closest=1e12;
        v.push_back({end,pos(end)});
        constexpr double unit=M_PI/6;
        int n=0;
        for(auto [b,z]:v){
            if(b!=end) nearest=min(nearest,abs(remainder(z,unit))/sec);
            while(prev<b){
                double next=min(prev+40,b),q=next==b?z:pos(next);
                double x=a+angle(q-a);
                int dir=x>a?1:-1;
                for(int s=floor(a/unit);s!=floor(x/unit);){
                    s+=dir;
                    int sign,retro; double api;
                    ok(mdcNextPlanetZodiacIngress(from,body,&api,&sign,&retro));
                    assert(sign==(s+24)%12 && retro==(dir<0));
                    if(n++)closest=min(closest,api-from+60);
                    from=api+60;
                    double target=(s+retro)*unit;
                    double r=tt(api);
                    auto gap=[&](double y){return angle(pos(y)-target);};
                    for(int i=0;i<6;i++){
                        double slope=(gap(r+.0005)-gap(r-.0005))/.001;
                        assert(slope*dir>0);
                        double correction=gap(r)/slope;
                        r-=correction;
                        if(abs(correction)*day<.0002)break;
                    }
                    assert(r>=prev && r<=next && abs(gap(r))<1e-9);
                    score("ingress",to_string(body),r,(tt(api)-r)*day);
                }
                prev=next;a=q;
            }
        }
        int sign,retro;
        assert(mdcNextPlanetZodiacIngress(from,body,&t,&sign,&retro)==5);
        fprintf(stderr,"%d %d min separation %.5f s station clearance %.6f arcsec\n",body,n,closest,nearest);
    }
    report();
}
