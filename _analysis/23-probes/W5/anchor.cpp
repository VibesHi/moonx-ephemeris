#include "catalog.h"
int main(int argc,char **argv){
    setup(argv[1]);
    fprintf(stderr,"%zu arcs\n",segments.size());
    for(auto p:oldCat){
        if(abs(p.d)>89*deg)continue;
        Vec v=p.vec(),w;
        double best=60*sec;
        for(auto &q:newCat)if(q.orig && upper(p.name)==upper(q.name)){
            Vec u=mul(b1875,inv(j2000,q.vec()));
            double x=norm(add(v,-1,u));
            if(x<best)w=q.vec(),best=x;
        }
        if(best>=60*sec)continue;
        for(int i:{0,1,2,3,4}){
            Vec a=i==0?mul(b1875,inv(j2000,w)):fk(i<=2?mul(hip,w):inv(j2000,w),i%2?1875:1950);
            score("printed",to_string(i),0,iauSepp(a.data(),v.data())/sec);
            Vec rounded=xyz(round(p.r/(15*sec))*15*sec,round(p.d/(60*sec))*60*sec);
            score("whole",to_string(i),0,iauSepp(a.data(),rounded.data())/sec);
        }
    }
    for(int k=0;k<13;k++)fprintf(stderr,"%s %d %.8f %.8f\n",signs[k].c_str(),zodiac[k].mer,iauAnp(zodiac[k].x)/15/deg,zodiac[k].y/deg);
    report();
}
