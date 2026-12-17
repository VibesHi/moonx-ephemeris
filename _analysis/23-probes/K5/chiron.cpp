#include "sky3.h"
int main(int,char **argv){
    string root=argv[1];
    init(root);readChiron(root);
    for(double d=2305448.5-J;d<2634166.5-J;d+=2){
        double x,y,r;
        ok(mdcPlanetEcliptic(engine(d),chiron,&x,&y,&r));
        auto p=Sky(d).coordinates(chiron);
        score("Chiron","lon",d,angle(x-p[0]-nut(d,true))/sec);
        score("Chiron","lat",d,angle(y-p[1])/sec);
        score("Chiron","km",d,r-p[2]);
    }
    report();
}
