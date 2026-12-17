#include <sofa.h>
#include <cstdio>
int main(){
    for(double tt=-1460970.5+.371;tt<365607.5;tt+=10){
        double rb[3][3],rp[3][3],bp[3][3],rn[3][3],m[3][3],p,e,b;
        iauPn06a(2451545.,tt,&p,&e,&b,rb,rp,bp,rn,m);
        const double a=iauAnpm(iauGst06(2451545.,0,2451545.,tt,m)-iauEra00(2451545.,0));
        const double row[]={tt,p,e,a};
        fwrite(row,sizeof row,1,stdout);
    }
}
