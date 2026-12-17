#define J_AUX
#include "measure.cpp"
// Verify the other public searches. Tolerances here judge solver closure, not ephemeris quality.
int main(){
    auto ev=load<Event>("../events5");
    std::vector<Result> oct(ev.size());
    parallel(int(ev.size()),[&](int i){
        Event r=ev[i];
        double t;
        int kind;
        double from=r.t-day/2;
        if(TimeSupported(from)){assert(!mdcNextOctantAfter(from,&t,&kind));}
        else core::NextOctantAfter(from,t,kind);
        assert(kind==2*r.slot+1);
        oct[i]={(timeTT(t)-r.tt)*day,delta(core::ElongationAt(t),kind*pi/4)/r.rate,
                (timeTT(t)-r.tt)*day-(t-r.t),double(TimeSupported(from)),t};
    });
    save("answer5",oct);
    std::vector<Event> marks;
    for(auto r:load<Event>("events0"))if(r.slot==0)marks.push_back(r);
    for(auto r:load<Event>("events3"))if(r.slot==0){r.slot=1;marks.push_back(r);}
    std::sort(marks.begin(),marks.end(),[](Event a,Event b){return a.t<b.t;});
    while(marks.back().t>kMaxSupportedTimeSeconds-2*day)marks.pop_back();
    std::vector<std::array<double,4>> lunar(marks.size());
    parallel(int(marks.size()),[&](int i){
        auto r=marks[i];double t;
        double from=r.t-7200;
        if(i)from=std::max(from,(r.t+marks[i-1].t)/2);
        assert(!mdcNextLunarDayStart(from,0,phi,&t));
        assert(std::isfinite(t));
        double separate;
        if(r.slot==0){assert(!mdcMostRecentNewMoon(r.t+7200,&separate));}
        else{assert(!mdcMoonNextRise(from,0,phi,&separate));}
        assert(std::isfinite(separate));
        lunar[i]={r.tt,(timeTT(t)-r.tt)*day,(timeTT(separate)-r.tt)*day,r.slot};
    });
    save("lunardays",lunar);
    // Difference from the corresponding target evaluated at the returned timestamp.
    std::vector<std::array<double,6>> residual(182584);
    parallel(int(residual.size()),[&](int i){
        double t=(-1460970.+i*10)*day,a,l,b,r,p,starts[13];
        int k;
        auto at=[&](bool moon){
            if(moon){assert(!mdcMoonEcliptic(a,&l,&b,&r));}
            else{assert(!mdcSunEcliptic(a,&l,&r));}
        };
        auto& row=residual[i];row[0]=timeTT(t);
        assert(!mdcNextMoonLongitude(t,0,&a));at(true);row[1]=delta(l,0);
        for(int j=0;j<=1;j++){
            auto sid=j?mdcNextMoonLongitudeSidereal:mdcNextSunLongitudeSidereal;
            auto edge=j?mdcNextMoonZodiacConstellation:mdcNextSunZodiacConstellation;
            assert(!sid(t,0,0,&a));at(j);assert(!mdcAyanamsa(a,0,&p));row[2+j]=delta(l,p);
            assert(!edge(t,&a,&k));at(j);assert(!mdcZodiacConstellationStarts(a,starts));row[4+j]=delta(l,starts[k]);
        }
    });
    save("closure",residual);
}
