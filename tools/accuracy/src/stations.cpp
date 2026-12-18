// Stations and retrograde cycles of the planets and Chiron. Each reference station is the root of
// the reference longitude rate inside a bracket from the rates sweep; each shadow crossing is the
// reference return to the opposite station's longitude, found with 06A nutation.
// Usage: stations <DE441 slice> <Horizons chiron.txt> <brackets> <turns output>
#include "common.h"
#include "reference.h"
struct Turn{double d,lon,api;int kind;};
map<int,vector<Turn>> turns;
const double left=2305447.75-J,right=2634166.49-J;
double start(int id){return id==chiron?::left:lo;}
double stop(int id){return id==chiron?::right:hi;}
double from(int id){return id==chiron?engine(::left):mdc::kMinSupportedTimeSeconds;}
template<class F> double findRoot(F f,double l,double a,double r,double b){
    double slope=(b-a)/(r-l);
    for(int i=0;i<16;++i){
        if(!b)return r;
        if(abs(l-r)>1e-4)slope=(b-a)/(r-l);
        double step=-b/slope;
        if(abs(step)*day<.003)return r+step;
        l=r;a=b;r+=step;b=f(r);
    }
    fprintf(stderr,"solver %.10f %g %g %g s\n",r+J,a,b,b/slope*day);
    assert(abs(b/slope*day)<.03);
    return r-b/slope;
}
int main(int argc,char **argv){
    assert(argc==5);
    init(argv[1]);readChiron(argv[2]);
    reference::Chain chain(argv[1]);
    ifstream f(argv[3]);
    int id,n=0;
    FILE *cache=fopen(argv[4],"w");
    double l,r,a,b;
    while(f>>id>>l>>r>>a>>b){
        auto pos=[&](double d){
            return id==chiron?Sky(d).position(id)+nut(d,true):chain.apparent(id,J+d,reference::Disk::KeepBending).lon;
        };
        auto rate=[&](double d){return deriv(pos,d,1./32);};
        auto matched=[&](double d){return deriv([&](double x){return Sky(x).position(id)+nut(x,false);},d,1./32);};
        string z=to_string(id);
        double d=findRoot(rate,l,a,r,b);
        assert(d>=l && d<=r);
        auto &v=turns[id];
        int kind,expected=a>0?1:2;
        double api,t=v.empty()?from(id):v.back().api+60;
        int status=mdcNextPlanetStation(t,id,&api,&kind);
        if(status || kind!=expected || !(api>t && abs(tt(api)-d)<1)){
            fprintf(stderr,"miss %d %.10f status %d kind %d vs %d\n",id,d+J,status,kind,expected);abort();
        }
        if(!v.empty())assert(v.back().kind!=kind && d-v.back().d>10);
        double x=pos(d),y,w,q;
        ok(mdcPlanetEcliptic(api,id,&y,&w,&q));
        v.push_back({d,x,api,kind});
        fprintf(cache,"%d %.17g %.17g %.17g %d\n",id,d,x,api,kind);
        score("station",z,d,(tt(api)-d)*day);
        score("longitude",z,d,angle(y-x)/sec);
        double g=matched(d),h=matched(d+.01),acc=(h-g)*100;
        double tB=findRoot(matched,d,g,d+.01,h);
        score("stationB",z,d,(tt(api)-tB)*day);
        score("frame",z,d,(tB-d)*day);
        if(id==chiron || n%20==0){
            score("check",z,d,deriv(pos,d,1./64)/acc*day);
            if(id==chiron){
                auto sparse=[&](double t){return Sky(t).position(id,nullptr,2)+nut(t,true);};
                score("sparse",z,d,deriv(sparse,d,1./32)/acc*day);
            }
        }
        if(++n%10000==0)fprintf(stderr,"turns %d\n",n);
    }
    assert(n>92000);
    fclose(cache);
    report();fflush(stdout);stats.clear();
    for(auto &entry:turns){
        int body=entry.first;
        auto &v=entry.second;
        double x;int k;
        assert(mdcNextPlanetStation(v.back().api+60,body,&x,&k)==5);
        string z=to_string(body);
        double origin=from(body);
        int count=0;
        for(int i=0;i<int(v.size());i++){
            auto turn=v[i];
            if(turn.kind!=1)continue;
            MdcRetrogradeCycle c{};
            int status=mdcNextRetrogradeCycle(origin,body,&c);
            if(i+1==int(v.size())){assert(status==5);break;}
            auto direct=v[i+1];
            // Follow only the two adjoining direct legs, in 8-day intervals.
            auto shadow=[&](int side){
                double limit=side<0?(i?v[i-1].d:start(body)):(i+2<v.size()?v[i+2].d:stop(body));
                double target=side<0?direct.lon:turn.lon;
                double u=side<0?turn.d:direct.d,w=angle((side<0?turn.lon:direct.lon)-target);
                auto miss=[&](double d){
                    double p=body==chiron?Sky(d).position(body)+nut(d,true):chain.apparent(body,J+d,reference::Disk::KeepBending).lon;
                    return angle(p-target);
                };
                assert(w*side<0);
                while(u!=limit){
                    double p=u+side*min(8.,abs(u-limit));
                    if(abs(p-limit)<1e-8)p=limit;
                    // Find a bracket with 2000B first. Recheck both ends with 06A.
                    double rough=angle(Sky(p).position(body)+nut(p,false)-target);
                    if(rough*side>=-2*sec){
                        double g=miss(p);
                        if(g*side>=0){
                            double r=findRoot(miss,u,miss(u),p,g);
                            assert((r-u)*side>=0 && (p-r)*side>=0);
                            return r;
                        }
                    }
                    u=p;
                }
                return NAN*1.;
            };
            double pre=shadow(-1),post=shadow(1);
            if(status || !isfinite(pre+post)){
                fprintf(stderr,"edge %d %d/%zu %.7f %.7f %.7f %.7f status %d\n",body,i,v.size(),pre+J,turn.d+J,direct.d+J,post+J,status);
                assert(status==5);
                if(isfinite(pre+post))score("missing",z,turn.d,1);
                origin=turn.api+60;
                continue;
            }
            assert(c.shadowStart<c.stationRetrograde && c.stationRetrograde<c.stationDirect &&
                c.stationDirect<c.shadowEnd && c.stationRetrograde>origin);
            assert(abs(tt(c.stationRetrograde)-turn.d)<1 && abs(tt(c.stationDirect)-direct.d)<1);
            assert(abs(tt(c.shadowStart)-pre)<1 && abs(tt(c.shadowEnd)-post)<1);
            score("pre",z,pre,(tt(c.shadowStart)-pre)*day);
            score("post",z,post,(tt(c.shadowEnd)-post)*day);
            score("retro",z,turn.d,(tt(c.stationRetrograde)-turn.d)*day);
            score("direct",z,direct.d,(tt(c.stationDirect)-direct.d)*day);
            score("C-R",z,turn.d,angle(c.lonStationRetrograde-turn.lon)/sec);
            score("C-D",z,direct.d,angle(c.lonStationDirect-direct.lon)/sec);
            for(int j:{0,1}){
                double d=j?c.shadowEnd:c.shadowStart;
                double a,b,s,g;
                ok(mdcPlanetEcliptic(d,body,&a,&b,&s));
                ok(mdcPlanetLongitudeRate(d,body,&g));assert(g>0);
                score("closure",z,tt(d),angle(a-(j?c.lonStationRetrograde:c.lonStationDirect))/sec);
                score("pair",z,j?direct.d:turn.d,j?c.stationDirect-direct.api:c.stationRetrograde-turn.api);
            }
            origin=c.stationRetrograde+60;
            ++count;
        }
        MdcRetrogradeCycle last;
        assert(mdcNextRetrogradeCycle(origin,body,&last)==5);
        fprintf(stderr,"%d %zu turns %d cycles first %.8f last %.8f\n",body,v.size(),count,v.front().d+J,v.back().d+J);
    }
    report();
}
