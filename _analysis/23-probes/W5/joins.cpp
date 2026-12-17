#include "common.h"
#include "planets/planet_data.h"
#include "../R/refchain.h"
int main(int argc,char **argv){
    string root=argv[1];init(root);readChiron(root);
    refchain::Chain chain((root+"/de441/de441_rec125225_182977.bin").c_str());
    for(int id:{1,2,4,5,6,7,8,9,chiron}){
        string z=to_string(id);
        auto &body=mdc::planets::SeriesAt(id==chiron?9:id-1);
        auto &emb=mdc::planets::SeriesAt(2);
        for(auto s:{&body,&emb}){
            for(int j=1;j<s->segments;j++){
                double edge=s->jd0-J+j*s->segmentDays;
                if(edge<lo || edge>hi || (id==chiron && (edge<2305449-J || edge>2634164-J)))continue;
                double center=edge;
                if(s==&body){
                    // ApparentEclipticPair selects the retarded segment using
                    // the earlier evaluation shifted to the rate's center.
                    for(int i=0;i<4;i++){
                        double l,b,r;
                        ok(mdcPlanetEcliptic(engine(center-1./24),id,&l,&b,&r));
                        center=edge+r/light;
                    }
                }
                double prev=0;
                for(int sign:{-1,1}){
                    double d=center+sign*2/day,r;
                    ok(mdcPlanetLongitudeRate(engine(d),id,&r));
                    double e;Sky(d).position(id,&e);
                    auto f=[&](double x){
                        if(id==chiron)return Sky(x).position(id)+nut(x,true);
                        return chain.apparent(id,J+x,refchain::Disk::KeepBending).lon;
                    };
                    double ref=deriv(f,d,e<deg?1./16384:1./128);
                    score("joins",z,d,(r-ref)/sec);
                    if(e>3*deg)score("farJoin",z,d,(r-ref)/sec);
                    if(sign>0)score("jump",z,center,(r-ref-prev)/sec);
                    if(r*ref<0)score("joinFlip",z,d,(r-ref)/sec);
                    prev=r-ref;
                }
            }
        }
    }
    report();
}
