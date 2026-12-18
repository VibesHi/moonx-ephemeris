// Rise, set, next moonrise, next lunar-day start and lunar-day number at 19 latitudes against
// independent DE441 roots: one seven-day window per Julian year, rotating through the year and in
// longitude, 5,000 windows. Earlier roots are kept for the day count.
// Usage: local_events <DE441 slice>
// Output: "<band> <key> N mean RMS worst <TT JD of worst>", bands low (0, 35, 55 deg), mid (60, 64),
// circle (66, 68) and high (70, 78, 85), both hemispheres; keys ending in "presence" are 0/1
// disagreements on whether the event exists.
#include "local_grid.h"
#include <map>
#include <string>
struct Stats {
    int n=0;
    double sum=0,sq=0,worst=0,date=0;
    void put(double x,double t) {
        assert(isfinite(x));
        if(!n || abs(x)>abs(worst)){worst=x;date=2451545+(t-64)/D;}
        ++n; sum+=x; sq+=x*x;
    }
};
int main(int,char **argv){
    reference::Chain de(argv[1]);
    map<string,Stats> stats;
    auto scanRoots=[](auto fn,bool reset){
        // The independent extremum and crossing search of local_grid.h.
        FILE* file=tmpfile();
        assert(file);
        scan(file,'S',reset?2:0,-33*D,9*D,reset?D:3600,fn);
        rewind(file);
        vector<double> roots[2];
        char what; double t; int body;
        while(fscanf(file," S %d %c %lf",&body,&what,&t)==3)roots[what=='s'].push_back(t);
        fclose(file);
        return make_pair(roots[0],roots[1]);
    };
    for(int i=0;i<5000;i++){
        double t0=mdc::kMinSupportedTimeSeconds+D*floor(365.25*i+(i*137)%355);
        Grid g(t0,10800,de,true);
        g.fill(-34*D,10*D);
        auto resets=scanRoots([&](double t){return g.get(t)[0];},true).first;
        for(int lat:{0,35,-35,55,-55,60,-60,64,-64,66,-66,68,-68,70,-70,78,-78,85,-85}){
            Site site(g,(i*73)%360-180,lat);
            string band=abs(lat)<60?"low":abs(lat)<66?"mid":abs(lat)<70?"circle":"high";
            for(int body:{0,1}){
                auto roots=scanRoots([&](double t){return site.height(t,body);},false);
                for(int j=0;j<7;j++){
                    double a=t0+j*D,h=j*D+D/2,r,s;
                    assert(!(body?mdcSunRiseSet:mdcMoonRiseSet)(a,site.lon,site.lat,&r,&s));
                    auto pairEvent=[&](string key,double api,double ref){
                        bool same=isfinite(api)==isfinite(ref);
                        stats[band+" "+key+" presence"].put(!same,a);
                        if(isfinite(api)&&same){
                            double error=api-t0-ref;
                            stats[band+" "+key].put(error,a);
                            if(abs(error)>60)
                                fprintf(stderr,"%d %d %d %s from %.9f expected %.9f got %.9f\n",
                                        i,lat,j,key.c_str(),h,ref,api-t0);
                            else stats[band+" "+key+" paired"].put(error,a);
                        }
                    };
                    for(int k:{0,1}){
                        auto &list=k?roots.second:roots.first;
                        auto p=lower_bound(list.begin(),list.end(),j*D);
                        double ref=p!=list.end()&&*p<(j+1)*D?*p:NAN;
                        pairEvent(string(body?"sun":"moon")+(k?"set":"rise"),k?s:r,ref);
                    }
                    if(body)continue;
                    auto p=upper_bound(resets.begin(),resets.end(),h);
                    assert(p!=resets.begin());
                    auto &rise=roots.first;
                    auto q=upper_bound(rise.begin(),rise.end(),h);
                    int count=1+(q-upper_bound(rise.begin(),rise.end(),p[-1])),actual;
                    if(j==3){
                        assert(!mdcLunarDayNumber(t0+h,site.lon,site.lat,&actual));
                        stats[band+" day"].put(actual-count,a);
                        if(actual!=count){
                            double reset,first,last;
                            assert(!mdcMostRecentNewMoon(t0+h,&reset));
                            assert(!mdcMoonNextRise(t0+p[-1]-100,site.lon,site.lat,&first));
                            assert(!mdcMoonNextRise(t0+h-100,site.lon,site.lat,&last));
                            fprintf(stderr,"%d %d day %d/%d ref reset %.9f first %.9f last %.9f time %.9f api reset %.9f first %.9f last %.9f\n",
                                i,lat,actual,count,p[-1],*upper_bound(rise.begin(),rise.end(),p[-1]),q[-1],h,
                                reset-t0,first-t0,last-t0);
                        }
                    }
                    double m=p==resets.end()?INFINITY:*p,u=q==rise.end()?INFINITY:*q;
                    assert(!mdcNextLunarDayStart(t0+h,site.lon,site.lat,&r));
                    assert(!mdcMoonNextRise(t0+h,site.lon,site.lat,&s));
                    pairEvent("next",s,u<=h+108000?u:NAN);
                    pairEvent("start",r,min(u,m)<=h+108000?min(u,m):NAN);
                }
            }
        }
        if(i%500==0)fprintf(stderr,"year %d\n",i-2000);
    }
    for(auto &[key,v]:stats)printf("%s %d %.9g %.9g %.9g %.8f\n",key.c_str(),v.n,v.sum/v.n,sqrt(v.sq/v.n),v.worst,v.date);
}
