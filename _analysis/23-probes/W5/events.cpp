#include "catalog.h"
#include "../R/refchain.h"
template<class F>double solve(double d,F f,double &res){
    double y=f(d),s=(f(d+1./256)-y)*256;
    assert(s>0);
    double p=d-y/s;
    p-=f(p)/s;
    res=f(p)/s*day;
    assert(abs(res)<.001);
    return p-res/day;
}
int main(int argc,char **argv){
    string root=argv[1];setup(root);init(root);
    for(int id:{10,301}){
        bool sun=id==10;
        string tag=sun?"Sun":"Moon";
        double from=mdc::kMinSupportedTimeSeconds,last=lo;
        int n=0,prev=-1;
        auto at=[&](double d){
            if(sun)return Sky(d).position(10);
            auto m=ecl(d);
            return lon(mul(m,state(9,tdb(d))));
        };
        auto member=[&](double d){return lookup(Grid(d).point(at(d),0,Combined));};
        string initial=member(lo);
        while(from<mdc::kMaxSupportedTimeSeconds){
            int k;double when;
            ok((sun?mdcNextSunZodiacConstellation:mdcNextMoonZodiacConstellation)(from,&when,&k));
            assert(isfinite(when) && when>from);
            if(when>mdc::kMaxSupportedTimeSeconds)break;
            double d=tt(when);
            assert((n==0?initial:signs[prev])==signs[(k+12)%13]);
            double s[13];ok(mdcZodiacConstellationStarts(when,s));
            double seed=s[k]-nut(d,false);
            string z=signs[k];
            auto diff=[&](double x,Path mode,bool de){
                double l,b,r;
                if(de)l=at(x);
                else{
                    ok(sun?mdcSunEcliptic(engine(x),&l,&r):mdcMoonEcliptic(engine(x),&l,&b,&r));
                    l-=nut(x,false);
                }
                return angle(l-Grid(x).root(k,seed,mode));
            };
            for(int j=0;j<5;j++){
                Path mode= j==0?Fixed:j==1?Chart:j==2?Combined:j==3?At1950:Combined;
                bool de=j==4;
                double res;
                double x=solve(d,[&](double u){return diff(u,mode,de);},res);
                score(tag+(de?"DE":mode==Fixed?"FK":mode==Chart?"CDS":mode==At1950?"1950":"both"),z,x,(d-x)*day);
                if(de){
                    assert(x>last && x<hi && x-last<(sun?49:4.2));
                    assert(member(x-.0001)==signs[(k+12)%13] && member(x+.0001)==z);
                    score(tag+"res",z,x,res);
                    last=x;
                }
            }
            from=when+60;prev=k;
            if(++n%100000==0)fprintf(stderr,"%s %d\n",tag.c_str(),n);
        }
        assert(member(hi)==signs[prev] && hi-last<(sun?49:4.2));
        fprintf(stderr,"%s %d events to JD %.10f\n",tag.c_str(),n,last+J);
        report();fflush(stdout);stats.clear();
    }
}
