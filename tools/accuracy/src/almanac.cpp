// The DE441 rise or set nearest to a library event, on the library's clock: for each USNO row
// already paired by date, site and direction, bracket the spherical threshold within 15 minutes
// on a one-minute grid of the independent sky.
// Usage: almanac <DE441 slice> < rows "<library time> <east longitude> <latitude> <1 Sun, 0 Moon>"
// Output: one line per row, the DE441 event minus the library time in seconds.
#include "local_grid.h"
int main(int,char **argv){
    reference::Chain de(argv[1]);
    double t,x,y;int body;
    while(scanf("%lf%lf%lf%d",&t,&x,&y,&body)==4){
        Grid g(t,60,de,true);
        g.fill(-900,900);
        Site place(g,x,y);
        auto h=[&](double dt){return place.height(dt,body);};
        assert(h(-900)*h(900)<0);
        printf("%.8f\n",root(-900,900,h(-900),h(900),h));
    }
}
