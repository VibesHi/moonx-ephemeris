// J's continuous event list at 45 N. Skip roots with an unsupported start or result.
#include "../W5/common.h"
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
