#include "ref.hpp"
namespace mdc {MoonEcliptic Candidate(double);}
struct Acc{
    double sum=0,sq=0,worst=0,date=0;
    void add(double t,double a){
        sum+=a;sq+=a*a;
        if(fabs(a)>fabs(worst)){worst=a;date=t+2451545.;}
    }
};
int main(int argc,char** argv){
    load(argv[1]);
    std::vector<Record> obs(days+2*extra+1);
    FILE* f=fopen("daily.bin","rb");assert(f&&fread(obs.data(),sizeof(Record),obs.size(),f)==obs.size());fclose(f);
    std::vector<std::array<Acc,6>> out(10);
    parallel(10,[&](int era){
        for(int i=era*days/10;i<(era+1)*days/10;i++){
            for(int h=0;h<(i==days-1?25:24);h++){
                double u=h/24.,t=start+i+u,n=0,d=0;
                for(int j=-4;j<=5;j++){
                    double l=1;
                    for(int k=-4;k<=5;k++)if(j!=k)l*=(u-k)/(j-k);
                    auto& r=obs[i+extra+j];d+=l*r.tdb;n+=l*r.nut;
                }
                V goal=calc(t,d).app;
                for(int j=0;j<2;j++){
                    auto y=j?mdc::Candidate(t):mdc::EclipticGeoMoon(t);
                    auto q=out[era].data()+j*3;
                    q[0].add(t,wrap(y.lonDeg*3600-goal[0]-n));
                    q[1].add(t,y.latDeg*3600-goal[1]);
                    q[2].add(t,y.distAu*mdc::kKmPerAu-goal[2]);
                }
            }
        }
    });
    save("hourly.bin",out);
}
