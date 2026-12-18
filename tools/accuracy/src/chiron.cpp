// Chiron's apparent position every two days within its JPL integration span against the Horizons
// path reduced with the DE441 observer and SOFA (06A nutation).
// Usage: chiron <DE441 slice> <Horizons chiron.txt>
#include "common.h"
int main(int argc,char **argv){
    assert(argc==3);
    init(argv[1]);readChiron(argv[2]);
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
