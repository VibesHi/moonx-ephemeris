#include "mdc.h"
#include <cassert>
#include <cstdio>
#include <cmath>
#include <array>
// Revisit the single largest Q672 shared-model error with other search starts.
int main(){
    FILE* f=fopen("rise.bin","rb");
    FILE* g=fopen("Q672.rs","rb");
    assert(f&&g);
    std::array<double,5> event;
    double old=0,t=0;
    while(fread(&event,sizeof(event),1,f)){
        double e;
        assert(fread(&e,sizeof(e),1,g));
        if(fabs(e)>old){t=event[0];old=fabs(e);}
    }
    fclose(f);fclose(g);
    for(double h:{.5,1.,1.5,2.,2.5,3.5,6.}){
        double u;
        assert(!mdcMoonNextRise(t-3600*h,0,M_PI/4,&u));
        printf("%.1f h: %+.6f s\n",h,u-t);
    }
}
