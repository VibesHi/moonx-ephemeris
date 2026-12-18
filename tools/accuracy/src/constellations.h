// The IAU constellation boundaries as an independent reference: Roman's search bands (CDS VI/42)
// for membership, the VI/49 boundary segments for the 13 ecliptic sign starts, and SOFA rotations
// from the ecliptic of date to the B1875 equator.
#pragma once
#include "common.h"
#include "astro/constellations.h"
string signs[]={"ARI","TAU","GEM","CNC","LEO","VIR","LIB","SCO","OPH","SGR","CAP","AQR","PSC"};
string upper(string s){for(char &c:s)c=toupper(c);return s.substr(0,3);}
struct Band{double a,b,d;string name;};
vector<Band> bands;
vector<string> names;
string lookup(Vec v){
    double x=iauAnp(lon(v)),y=lat(v);
    for(auto &b:bands)if(y>=b.d && x>=b.a && x<b.b)return b.name;
    abort();
}
struct Pt{double r,d;string name;bool orig;Vec vec()const{return xyz(r,d);}};
vector<Pt> oldCat,newCat;
struct Edge{
    bool mer;
    double x,y;
    string name;
    double miss(Vec v)const{return mer?angle(lon(v)-x)*cos(y):lat(v)-y;}
    Vec point(double normal=0)const{return mer?xyz(x+normal/cos(y),y):xyz(x,y+normal);}
};
vector<Edge> segments;
Edge zodiac[13];
// VI/49 J2000 points reduced to the direct B1875 grid for local
// interpolation of their departures from a meridian or parallel.
map<double,double> trace[13];
double along(Edge e,Vec p){return e.mer?lat(p)-e.y:angle(lon(p)-e.x);}
double chart(int k,Vec p){
    auto &t=trace[k];
    double u=along(zodiac[k],p);
    auto b=t.lower_bound(u);
    assert(b!=t.end() && b!=t.begin());
    auto a=prev(b);
    return a->second+(u-a->first)/(b->first-a->first)*(b->second-a->second);
}
Mat b1875,hip,herget,j2000;
// Load CDS VI/42 (Roman 1987) and VI/49 (B1875 and J2000 boundary points) from one directory.
// The B1875-to-B1950 rotation follows VI/42 program.c (HGTPRC), used only between those equinoxes.
void setup(string root){
    double b,m;iauEpb2jd(1875,&b,&m);
    iauPmat06(b,m,b1875.r);iauPmat06(J,0,j2000.r);
    double spin[3];iauFk5hip(hip.r,spin);
    double t=-.075,s=.05;
    double a=sec*t*(23042.53+s*(139.75+.06*s)+t*(30.23-.27*s+18*t));
    double z=a+sec*t*t*(79.27+.66*s+.32*t);
    double c=sec*t*(20046.85-s*(85.33+.37*s)+t*(-42.67-.37*s-41.8*t));
    iauIr(herget.r);iauRz(-a,herget.r);iauRy(c,herget.r);iauRz(-z,herget.r);
    root+="/";
    ifstream f(root+"data.dat");
    double r,d;string n;
    set<string> ns;
    while(f>>r>>b>>d>>n){
        bands.push_back({round(r*3600)*15*sec,round(b*3600)*15*sec,round(d*60)*60*sec,upper(n)});
        ns.insert(upper(n));
    }
    names.assign(ns.begin(),ns.end());
    assert(bands.size()==357 && ns.size()==88);
    for(bool old:{true,false}){
        ifstream g(root+(old?"bound_18.dat":"bound_20.dat"));
        string mark;
        while(g>>r>>d>>n>>mark){
            (old?oldCat:newCat).push_back({r*deg*(old?15:1),d*deg,n,mark=="O"});
        }
    }
    assert(oldCat.size()==1565 && newCat.size()==12948);
    for(int i=0,j;i<int(oldCat.size());i=j){
        j=i+1;
        while(j<int(oldCat.size()) && oldCat[i].name==oldCat[j].name)j++;
        for(int k=i;k<j;k++){
            Pt p=oldCat[k],q=oldCat[k+1==j?i:k+1];
            auto ra=[](Pt p){return round(p.r/(15*sec))*15*sec;};
            auto de=[](Pt p){return round(p.d/(60*sec))*60*sec;};
            if(p.name=="OCT" && p.d!=q.d && abs(angle(p.r))+abs(angle(q.r))<1e-8)continue;
            Edge e{p.d!=q.d,ra(p)+.5*angle(ra(q)-ra(p)),.5*(de(p)+de(q)),upper(p.name)};
            if(abs(cos(e.y))<1e-10)continue; // zero-length arcs at the pole
            assert((lookup(e.point(.01*sec))==e.name)!=(lookup(e.point(-.01*sec))==e.name));
            segments.push_back(e);
        }
    }
    // Determine the 13 edges from actual VI/49 segments crossing the J2000
    // ecliptic, using VI/42 on the two sides. Locate the exact segment
    // by a Roman scan and the adjacent line, independent of library starts.
    Mat eq=ecl(0);
    int found=0;
    auto vec=[&](double l){return mul(b1875,inv(eq,xyz(l,0)));};
    string prev=lookup(vec(0));
    for(int j=1;j<=3600;j++){
        double l=j*deg/10;string next=lookup(vec(l));
        if(next==prev)continue;
        int k=find(begin(signs),end(signs),next)-begin(signs);
        assert(k<13 && prev==signs[(k+12)%13]);found++;
        double a=l-deg/10;
        for(int i=0;i<42;i++){
            double mid=(l+a)/2;
            if(lookup(vec(mid))==next)l=mid;else a=mid;
        }
        Vec p=vec(l);
        bool assigned=false;
        for(auto e:segments)if(e.name==next && abs(e.miss(p))<1e-10){
            zodiac[k]={e.mer,lon(p),lat(p),next};assigned=true;
        }
        assert(assigned);
        prev=next;
    }
    assert(found==13);
    for(int k=0;k<13;k++){
        Edge e=zodiac[k];
        for(auto &q:newCat)if(q.name==e.name || q.name==signs[(k+12)%13]){
            Vec p=mul(b1875,inv(j2000,q.vec()));
            if(abs(e.miss(p))<20*sec && abs(along(e,p))<5*deg)
                trace[k][along(e,p)]=e.miss(p);
        }
    }
}
Vec fk(Vec icrf,double epoch=1875){
    Vec u=inv(hip,icrf);
    double r,d,x,y;
    iauFk54z(lon(u),lat(u),epoch,&r,&d,&x,&y);
    return mul(herget,xyz(r,d));
}
Mat lib(double d){
    auto f=mdc::astro::MeanEclipticToB1875(d);
    Mat m;
    for(int i=0;i<3;i++)for(int j=0;j<3;j++)m.r[i][j]=f.m[i][j];
    return m;
}
enum Path{Direct,Fixed,Combined,At1950,Chart};
struct Grid{
    Mat date,mdc;
    Grid(double d):date(ecl(d)),mdc(lib(d)){}
    Vec point(double l,double b,Path mode){
        Vec v=xyz(l,b);
        if(mode==Fixed)return fk(inv(b1875,mul(mdc,v)));
        if(mode==Chart)return mul(mdc,v);
        Vec p=inv(date,v);
        if(mode==Direct)return mul(b1875,p);
        return fk(p,mode==At1950?1950:1875);
    }
    double root(int k,double seed,Path mode){
        auto miss=[&](double l){
            Vec p=point(l,0,mode);
            return zodiac[k].miss(p)-(mode==Chart?chart(k,p):0.);
        };
        double x=miss(seed),s=(miss(seed+.00001)-x)/.00001;
        assert(abs(s)>.15);
        double p=seed-x/s;
        return p-miss(p)/s;
    }
};
