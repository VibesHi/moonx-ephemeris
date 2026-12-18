// The mean and true lunar nodes every five days: the mean node against SOFA iauFaom03 plus 06A
// nutation, the true node against the plane of the geometric DE441 Moon's position and velocity.
// Usage: nodes <DE441 slice>
#include "common.h"
struct Node{
    double mean,real,matched;
    Node(double d){
        double a=nut(d,true),b=nut(d,false),f=iauFaom03(d/36525);
        mean=f+a;matched=f+b;
        Vec v,h;
        auto m=ecl(d);
        Vec p=state(9,tdb(d),&v);
        iauPxp(p.data(),v.data(),h.data());
        Vec w=mul(m,h);
        real=atan2(w[0],-w[1])+a;
    }
};
int main(int argc,char **argv){
    init(argv[1]);
    constexpr double h=1./32;
    for(double d=ceil(lo);d<hi;d+=5){
        Node c(d),u(d-h),v(d+h),p(d-2*h),q(d+2*h);
        auto diff=[&](double Node::*field){
            return (8*angle(v.*field-u.*field)-angle(q.*field-p.*field))/(12*h);
        };
        double t=engine(d),l,r;
        ok(mdcMoonNode(t,0,&l,&r));
        score("mean","lon",d,angle(l-c.mean)/sec);
        score("mean","rate",d,(r-diff(&Node::mean))/sec);
        score("same","lon",d,angle(l-c.matched)/sec);
        score("same","rate",d,(r-diff(&Node::matched))/sec);
        ok(mdcMoonNode(t,1,&l,&r));
        score("true","lon",d,angle(l-c.real)/sec);
        score("true","rate",d,(r-diff(&Node::real))/sec);
        if(r*diff(&Node::real)<0)score("flip","node",d,(r-diff(&Node::real))/sec);
        // Same rotating axes as the implementation, differentiated from DE positions.
        auto moving=[](double x){
            auto m=ecl(x);
            iauRz(-nut(x,true),m.r);
            return mul(m,state(9,tdb(x)));
        };
        auto rot=[&](double x){
            Vec p=moving(x),v{},w;
            for(int i:{-2,-1,1,2})v=add(v,(abs(i)==1?8.:-.5)*i,moving(x+i*h));
            iauPxp(p.data(),v.data(),w.data());
            return atan2(w[0],-w[1]);
        };
        if(int(d)%17==0){
            score("rot","lon",d,angle(l-rot(d))/sec);
            score("rot","rate",d,(r-deriv(rot,d,h))/sec);
            score("half","node",d,(diff(&Node::real)-deriv([](double x){return Node(x).real;},d,h/2))/sec);
            score("own","rate",d,(r-deriv([](double x){
                double a,b;ok(mdcMoonNode(engine(x),1,&a,&b));return a;
            },d,h))/sec);
        }
    }
    report();
}
