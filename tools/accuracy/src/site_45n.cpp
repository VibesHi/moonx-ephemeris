// Sunrise, sunset, moonrise, moonset and lunar-day starts at 45 deg N, 0 deg longitude against the
// continuous reference lists. Each query starts two hours before the event or, for close
// successive day starts, halfway between them. Events whose query start or result is outside the
// supported interval are skipped.
// Usage: site_45n <directory with events0, events3 and events4 from continuous_events>
#include "common.h"
struct Event {double t,d,slot,rate;};
int main(int,char **argv){
    string root=argv[1];
    vector<Event> starts;
    for(int k:{0,3,4}){
        ifstream input(root+"/events"+to_string(k),ios::binary);
        assert(input);
        Event e;
        while(input.read(reinterpret_cast<char*>(&e),sizeof(e))){
            double from=e.t-7200;
            if(!mdc::TimeSupported(from)||!mdc::TimeSupported(e.t))continue;
            if(!e.slot && k!=4)starts.push_back(e);
            if(!k)continue;
            double a,b;
            ok((k==3?mdcMoonRiseSet:mdcSunRiseSet)(from,0,M_PI/4,&a,&b));
            double t=e.slot?b:a;
            assert(abs(t-e.t)<60);
            score(k==3?"moon":"sun",e.slot?"set":"rise",e.d,(tt(t)-e.d)*day);
        }
    }
    sort(starts.begin(),starts.end(),[](auto a,auto b){return a.t<b.t;});
    double prev=mdc::kMinSupportedTimeSeconds;
    for(auto e:starts){
        double t;
        ok(mdcNextLunarDayStart(max(e.t-7200,(prev+e.t)/2),0,M_PI/4,&t));
        assert(abs(t-e.t)<60);
        score("start","all",e.d,(tt(t)-e.d)*day);
        prev=e.t;
    }
    report();
}
