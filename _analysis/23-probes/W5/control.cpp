#include "catalog.h"
#include "../R/refchain.h"
int main(int argc,char **argv){
    string root=argv[1];
    setup(root);init(root);readChiron(root);
    refchain::Chain chain((root+"/de441/de441_rec125225_182977.bin").c_str());
    for(double d=lo;;d=min(hi,d+5)){
        double t=clamp(engine(d),mdc::kMinSupportedTimeSeconds,mdc::kMaxSupportedTimeSeconds);
        Grid grid(d);double psi=nut(d,false);
        for(int id:{301,10,1,2,4,5,6,7,8,9,chiron}){
            if(id==chiron && (d<2305448.5-J || d>2634166.5-J))continue;
            double l,b=0,r;
            if(id==301)ok(mdcMoonEcliptic(t,&l,&b,&r));
            else if(id==10)ok(mdcSunEcliptic(t,&l,&r));
            else ok(mdcPlanetEcliptic(t,id,&l,&b,&r));
            int k;ok(mdcConstellation(t,l,b,&k));
            string z=to_string(id);
            assert(names[k]==lookup(mul(grid.mdc,xyz(l-psi,b))));
            for(Path p:{Fixed,Combined}){
                bool mismatch=lookup(grid.point(l-psi,b,p))!=names[k];
                score(p==Fixed?"track":"trackBoth",z,d,mismatch);
            }
            int sign;
            double off;
            ok(mdcZodiacConstellation(t,l,&sign,&off));
            score("zodiac",z,d,lookup(grid.point(l-psi,0,Fixed))!=signs[sign]);
        }
        // Check the reduction against R, and shrink the differentiation
        // interval near the Sun to check convergence at the limiter.
        int i=round((d-lo)/5);
        if(i%50==0 || i==365250){
            for(int id:{301,10,1,2,4,5,6,7,8,9}){
                auto ref=[&](double x){
                    auto at=chain.at(J+x);
                    return id==301 ? at.geometricMoon().lon:at.apparent(id,refchain::Disk::KeepBending).lon;
                };
                auto here=[&](double x){return Sky(x).position(id)+nut(x,true);};
                double u=(d+J)-J;
                string z=to_string(id);
                score("compare",z,d,angle(ref(u)-here(u))/sec);
                score("diff",z,d,(deriv(ref,u,1./128)-deriv(here,u,1./128))/sec);
            }
        }
        Sky sky(d);
        for(int id:{1,2,4,5,6,7,8,9,chiron}){
            if(id==chiron && (d<2305448.5-J || d>2634166.5-J))continue;
            double e;sky.position(id,&e);
            if(e>=deg)continue;
            auto ref=[&](double x){
                if(id==chiron)return Sky(x).position(id)+nut(x,true);
                return chain.apparent(id,J+x,refchain::Disk::KeepBending).lon;
            };
            double a=deriv(ref,d,1./4096),b=deriv(ref,d,1./16384);
            score("shrink",to_string(id),d,(a-b)/sec);
            double r;ok(mdcPlanetLongitudeRate(t,id,&r));
            if(abs(r-b)>15*sec){
                auto p=chain.apparent(id,J+d,refchain::Disk::KeepBending);
                double broad=angle(ref(d+1./24)-ref(d-1./24))*12;
                fprintf(stderr,"%d %.10f deg %.8f hidden %d mdc %.6f R %.6f R60 %.6f\n",id,J+d,e/deg,p.behindSun,r/sec,b/sec,broad/sec);
            }
        }
        if(d==hi)break;
    }
    for(double x:{2305447.75,2305448.5,2634163.5,2634166.49}){
        double d=x-J;
        double r=deriv([](double d){return Sky(d).position(chiron)+nut(d,true);},d,1./128);
        fprintf(stderr,"Chiron JD %.4f %.6f arcsec/day\n",x,r/sec);
    }
    report();
}
