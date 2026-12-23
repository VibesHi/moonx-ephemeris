// When each planet, Chiron and the four asteroids pass the middle of each sign (15, 45, ... 345 degrees),
// against DE441 and Horizons. The reference stations split each track into arcs of one-way motion with
// steps of at most 40 days. That gives the passages, their order and direction without the library, and
// each time is then solved again on the reference longitudes. The previous search must repeat what the
// next one gave. A second walk compares the multiples of 30 degrees with mdcNextPlanetZodiacIngress.
// Usage: planet_longitudes <DE441 slice> <Horizons chiron.txt> <asteroid directory> <turns>
// Scores: TT seconds, "near" within ten days of a station and "away" otherwise. "sign": seconds between
// the two calls.
#include "common.h"
#include "reference.h"
#include "tests/goldens/horizons_asteroids.h"
#include <memory>

// Six-hour apparent longitudes of an asteroid, unwrapped, read as asteroids.cpp does.
struct Rows {
    double first=0;
    vector<double> lon;
    Rows(const string &dir,int body){
        for(int j=1;j<=20;j++){
            ifstream in(dir+"/"+to_string(body-2000000)+"/obs_"+to_string(j)+".txt");
            assert(in);
            string line;
            while(getline(in,line) && line.find("$$SOE")==string::npos){}
            while(getline(in,line) && line.find("$$EOE")==string::npos){
                double jd,east,north,dist;
                assert(sscanf(line.c_str(),"%lf, , , %lf, %lf, %lf,",&jd,&east,&north,&dist)==4);
                if(lon.empty())first=jd-J;
                else if(jd-J<first+.25*lon.size())continue;   // one day boundary repeats at each join
                assert(jd-J==first+.25*lon.size());
                lon.push_back(lon.empty()?east*deg:lon.back()+angle(east*deg-lon.back()));
            }
        }
    }
    // The fifth-degree polynomial through the six nearest rows.
    double at(double d) const {
        const double x=(d-first)/.25;
        const int k=min(max(int(floor(x))-2,0),int(lon.size())-6);
        double sum=0;
        for(int i=0;i<6;i++){
            double w=1;
            for(int j=0;j<6;j++)if(j!=i)w*=(x-k-j)/(i-j);
            sum+=w*(lon[k+i]-lon[k]);
        }
        return lon[k]+sum;
    }
};

int main(int argc,char **argv){
    assert(argc==5);
    init(argv[1]); readChiron(argv[2]);
    reference::Chain chain(argv[1]);
    map<int,vector<double>> turns;
    ifstream in(argv[4]);
    double d,l,t; int id,k;
    while(in>>id>>d>>l>>t>>k)turns[id].push_back(d);
    for(const auto &s:asteroids::stations)turns[s.body].push_back(s.jd-J);
    double targets[12];
    for(int j=0;j<12;j++)targets[j]=(15+30*j)*deg;
    for(int body:{1,2,4,5,6,7,8,9,chiron,2000001,2000002,2000003,2000004}){
        unique_ptr<Rows> rows;
        if(body<=2000004 && body>=2000001)rows=make_unique<Rows>(argv[3],body);
        auto pos=[&](double v){return rows?rows->at(v):body==chiron?Sky(v).position(body)+nut(v,true):
            chain.apparent(body,J+v,reference::Disk::KeepBending).lon;};
        const bool planet=body<10;
        const double start=planet?lo:2305450-J,end=planet?hi:2634160-J;
        vector<double> v;
        for(double x:turns[body])if(x>start && x<end)v.push_back(x);
        assert(!v.empty());
        const auto stations=v;
        v.push_back(end);
        double from=planet?mdc::kMinSupportedTimeSeconds:engine(start),prev=start,a=pos(start),nearest=1e12;
        for(double x:stations)for(double target:targets)nearest=min(nearest,abs(angle(pos(x)-target))/sec);
        double lastTime=0;
        int lastTarget=-1,lastBack=0,n=0;
        for(double b:v)while(prev<b){
            const double next=min(prev+40,b),q=pos(next),move=angle(q-a);
            const int dir=move>0?1:-1;
            // The targets on this stretch, in the order of motion.
            vector<pair<double,int>> passed;
            for(int j=0;j<12;j++){
                double gap=dir*angle(targets[j]-a);
                if(gap>0 && gap<=dir*move)passed.push_back({gap,j});
            }
            sort(passed.begin(),passed.end());
            for(const auto &p:passed){
                const int j=p.second;
                int target,back; double api;
                ok(mdcNextPlanetLongitude(from,body,targets,12,&api,&target,&back));
                assert(target==j && back==(dir<0));
                double r=tt(api);
                auto off=[&](double y){return angle(pos(y)-targets[j]);};
                for(int i=0;i<8;i++){
                    const double slope=(off(r+.0005)-off(r-.0005))/.001;
                    assert(slope*dir>0);
                    const double correction=off(r)/slope;
                    r-=correction;
                    if(abs(correction)*day<.0002)break;
                }
                assert(r>=prev && r<=next && abs(off(r))<1e-9);
                const auto s=lower_bound(stations.begin(),stations.end(),r);
                const bool near=(s!=stations.end() && *s-r<10)||(s!=stations.begin() && r-s[-1]<10);
                score(string(rows?"asteroid-":"")+(near?"near":"away"),to_string(body),r,(tt(api)-r)*day);
                if(n++){
                    double when; int which,way;
                    ok(mdcMostRecentPlanetLongitude(api,body,targets,12,&when,&which,&way));
                    assert(when==lastTime && which==lastTarget && way==lastBack);
                }
                lastTime=from=api;lastTarget=target;lastBack=back;
            }
            prev=next;a=q;
        }
        int target,back;
        // Nothing is left before the end of the reference.
        if(mdcNextPlanetLongitude(from,body,targets,12,&t,&target,&back)==0)assert(!planet && tt(t)>end);
        double signs[12];
        for(int j=0;j<12;j++)signs[j]=30*j*deg;
        for(double x=planet?mdc::kMinSupportedTimeSeconds:engine(start),y=x;;){
            double when,other; int sign,way;
            const int one=mdcNextPlanetLongitude(x,body,signs,12,&when,&target,&back);
            const int two=mdcNextPlanetZodiacIngress(y,body,&other,&sign,&way);
            assert(one==two);
            if(one)break;
            assert(way==back && (sign+way)%12==target);
            score("sign",to_string(body),tt(when),when-other);
            x=when;y=other+60;
        }
        fprintf(stderr,"%d %d passages, station clearance %.6f arcsec\n",body,n,nearest);
    }
    report();
}
