#include "mdc.h"
#include <cassert>
#include <cstdio>
#include <cmath>
#include <array>
int main(int argc,char** argv){
    FILE* f=fopen("phase.bin","rb"),*g=fopen(argv[1],"rb"); assert(f&&g);
    std::array<double,5> event;
    double errors[2];
    while(fread(&event,sizeof(event),1,f)){
        assert(fread(errors,sizeof(errors),1,g));
        double t=event[0]+errors[0],m,b,d,s;
        assert(!mdcMoonEcliptic(t,&m,&b,&d) && !mdcSunEcliptic(t,&s,&d));
        double z=remainder(m-s-event[2]*M_PI/2,2*M_PI);
        double correction=z*29.53058812*86400./(2*M_PI);
        double after=errors[0]-correction;
        fwrite(&after,sizeof(double),1,stdout);
    }
    fclose(f);fclose(g);
}
