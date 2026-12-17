#include "grid.cpp"
// Rows are already paired by date, site and direction. Independently solve the
// nearest threshold in the DE sky on the library clock, with a one-minute grid.
int main(int,char **argv){
    refchain::Chain de(argv[1]);
    double t,x,y;int body;
    while(scanf("%lf%lf%lf%d",&t,&x,&y,&body)==4){
        Grid g{t,60,0,{},de,0,nullptr,nullptr};
        g.fill(-900,900,false);
        Site place(g,x,y);
        auto h=[&](double dt){return place.height(dt,body,'S');};
        assert(h(-900)*h(900)<0);
        printf("%.8f\n",root(-900,900,h(-900),h(900),h));
    }
}
