// Compare complete sign intervals with independent DE441 and Roman
// membership scans. Usage: sign_intervals <DE441 slice> <CDS directory>
#include "constellations.h"
#include "reference.h"
#include "offset_reference.h"
#include <stdexcept>

struct Zodiac {
    int system,model;
    string name;
    int count() const { return system==2 ? 13 : 12; }

    int sign(double d,double longitude,double psi) const {
        if (system!=2) {
            double x=longitude;
            if (system==1) x-=origin_ref::mean(d,model)+psi;
            return int(iauAnp(x)/(30*deg))%12;
        }
        // VI/42 bands in B1875, with longitude on the mean ecliptic of date.
        auto eq=ecl(d);
        const auto constellation=lookup(mul(b1875,inv(eq,xyz(longitude-psi,0))));
        const int k=find(begin(signs),end(signs),constellation)-begin(signs);
        assert(k<13);
        return k;
    }
};

const Zodiac systems[]={{0,0,"tropical"},{1,0,"lahiri"},{1,2,"kp"},{1,3,"raman"},{2,0,"sky"}};

struct Stay { int sign; double from,to; };
Stay bounds(int id,const Zodiac& z,double t) {
    Stay r;
    ok((id==301?mdcMoonSignBounds:mdcSunSignBounds)(t,z.system,z.model,&r.sign,&r.from,&r.to));
    assert(r.from<=t && t<r.to);
    return r;
}

int atLongitude(int id,const Zodiac& z,double t) {
    double l,lat,r,u,w;
    if(id==301) ok(mdcMoonEcliptic(t,&l,&lat,&r));
    else ok(mdcSunEcliptic(t,&l,&r));
    int sign;
    ok(mdcZodiacPosition(t,l,z.system,z.model,&sign,&u,&w));
    assert(u>=0 && u<w);
    if(z.system==2) {
        int k;
        double offset;
        ok(mdcZodiacConstellation(t,l,&k,&offset));
        assert(k==sign && offset==u);
    }
    return sign;
}

// Sample without using a library event to place the reference bracket.
// At the measured rates the narrowest sign outlasts either sample spacing.
void walk(const reference::Chain& de,const Zodiac& z,int id,double first,double last) {
    const auto member=[&](double d) {
        auto epoch=de.at(J+d);
        return z.sign(d,epoch.apparent(id).lon,epoch.nutationLongitude());
    };
    const string key=(id==301?"moon-":"sun-")+z.name;
    Stay current=bounds(id,z,engine(first));
    double a=first;
    int k=member(a);
    assert(k==current.sign);
    while(a<last) {
        const double b=min(last,a+(id==301?.25:4.));
        const int after=member(b);
        if(k!=after) {
            assert(after==(k+1)%z.count());
            double left=a,right=b;
            while((right-left)*day>.001) {
                double mid=(left+right)/2;
                if(member(mid)==k) left=mid;
                else right=mid;
            }
            const double d=(left+right)/2,t=current.to;
            const double error=(tt(t)-d)*day;
            assert(abs(error)<60);
            score(key,"time",d,error);
            const auto prior=bounds(id,z,nextafter(t,-INFINITY));
            const auto entered=bounds(id,z,t);
            const auto next=bounds(id,z,nextafter(t,INFINITY));
            assert(prior.sign==k && prior.from==current.from && prior.to==t);
            assert(entered.sign==after && entered.from==t);
            assert(next.from==t && next.to==entered.to && next.sign==after);
            assert(atLongitude(id,z,t)==after && atLongitude(id,z,nextafter(t,-INFINITY))==k);
            if(z.system==2) {
                int label;
                double estimate;
                ok((id==301?mdcNextMoonZodiacConstellation:mdcNextSunZodiacConstellation)(t-60,&estimate,&label));
                assert(label==after && abs(estimate-t)<.01);
                score(key,"estimate",d,atLongitude(id,z,estimate)!=after);
                score(key,"delta",d,estimate-t);
            }
            current=entered;
            k=after;
        }
        a=b;
    }
    assert(tt(current.to)>last);
}

// For longitude lookup recover the enclosing arcs by scanning membership
// in each direction and bisecting between the sample and a point 60° away.
void classify(const reference::Chain& de,const Zodiac& z) {
    for(int i=0;i<=5000;++i) {
        const double t=mdc::kMinSupportedTimeSeconds+i*365.25*day,d=tt(t);
        const auto epoch=de.at(J+d);
        const int bodies[]={10,301,1,2,4,5,6,7,8,9};
        const double l=epoch.apparent(bodies[i%10]).lon,psi=epoch.nutationLongitude();
        const int k=z.sign(d,l,psi);
        double distances[2];
        for(int j:{0,1}) {
            double a=0,b=60*deg;
            for(int m=0;m<46;++m) {
                const double x=(a+b)/2;
                if(z.sign(d,l+(j?x:-x),psi)==k) a=x;
                else b=x;
            }
            distances[j]=(a+b)/2;
        }
        int got;
        double offset,width;
        ok(mdcZodiacPosition(t,l,z.system,z.model,&got,&offset,&width));
        assert(offset>=0 && offset<width);
        score(z.name,"wrong",d,k!=got);
        if(k==got) {
            score(z.name,"offset",d,(offset-distances[0])/sec);
            score(z.name,"width",d,(width-distances[0]-distances[1])/sec);
        }
    }
}

int main(int argc,char** argv) {
    if(argc!=3) return 2;
    setup(argv[2]);
    reference::Chain de(argv[1]);
    for(const auto& z:systems) {
        classify(de,z);
        for(int id:{10,301}) {
            for(int c=-40;c<10;++c) {
                const double start=36525.*c+70*365.25;
                walk(de,z,id,start,start+365.25);
            }
            walk(de,z,id,origin_ref::january(2000),origin_ref::january(2050));
        }
    }
    report();
}
