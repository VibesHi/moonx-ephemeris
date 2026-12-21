// Local pointing and Moon display quantities: a daily DE441 + SOFA grid rotating among five sites
// (keys R.*) and the direct JPL Horizons grids at the same sites (keys H.* and U.*).
// Usage:
//   local_sky <DE441 slice> daily         the daily DE grid over the whole interval
//   local_sky <DE441 slice> <directory>   the Horizons files <name>.txt from fetch.py
// The library's own core.cpp is compiled into this program for its horizon frame (GAST).
#include "core.cpp"
#include "book.h"
#include "reference.h"
#include <sstream>
using reference::Vec;
using reference::Place;
using reference::Chain;

struct Ray { double a,b; }; // az,alt or ra,dec
struct Site { string name; double lon, lat; };
const Site sites[]={{"N",30,50},{"S",151,-34},{"Q",-78,-.2},{"C",76,20},{"P",-48,-20}};
double diff(double a,double b) { return iauAnpm(a-b)*DR2AS; }
double sep(Ray m,Ray s) { return iauSeps(m.a,m.b,s.a,s.b); }
Vec unit(Ray x) {
    Vec p;
    iauS2c(x.a,x.b,p.data());
    return p;
}
Ray ray(Vec p) {
    Ray d;
    iauC2s(p.data(),&d.a,&d.b);
    return d;
}
Ray rotate(double l,double b,double e) {
    Vec v=unit({l,b});
    return ray({v[0],v[1]*cos(e)-v[2]*sin(e),v[1]*sin(e)+v[2]*cos(e)});
}
Ray local(Ray eq,double lst,double lat) {
    Ray h;
    iauHd2ae(lst-eq.a,eq.b,lat,&h.a,&h.b);
    return h;
}
// Station projected onto the north, east, up axes (geodetic latitude).
Vec station(double lat) {
    double p[3];
    ok(iauGd2gc(WGS84,0,lat,0,p));
    return {(-p[0]*sin(lat)+p[2]*cos(lat))/1000,0,(p[0]*cos(lat)+p[2]*sin(lat))/1000};
}
Ray shift(Ray h,double km,Vec r) {
    Vec v=unit(h);
    for(int i=0;i<3;i++) v[i]=v[i]*km-r[i];
    return ray(v);
}
double pa(Ray m,Ray s) {
    Vec v=unit(m), w=unit(s), z={0,0,1}, tangent, up;
    // In the (N,E,U) component array z cross v points towards larger azimuth.
    iauPxp(z.data(),v.data(),tangent.data());
    iauPxp(v.data(),tangent.data(),up.data());
    return atan2(iauPdp(w.data(),tangent.data()),iauPdp(w.data(),up.data()));
}
double sid(double t){return mdc::core::HorizonFrame(t,0).local;}
// Nearest point on the terrestrial ellipsoid to the apparent centre.
// Solve for the Lagrange multiplier of the ellipsoid constraint in
// Cartesian coordinates, then take the direction of the surface normal.
Ray closest(Ray eq,double km,double gast) {
    double a,f;
    ok(iauEform(WGS84,&a,&f));
    a/=1000;
    const double b=a*(1-f);
    auto v=unit({eq.a-gast,eq.b});
    for (double& x:v) x*=km;
    const double p=std::hypot(v[0],v[1]);
    double lo=0,hi=a*km;
    for (int i=0;i<56;++i) {
        const double m=(lo+hi)/2, u=a*p/(a*a+m), w=b*v[2]/(b*b+m);
        if (u*u+w*w>1) lo=m;
        else hi=m;
    }
    return {std::atan2(v[1],v[0]),std::atan2(v[2]/(b*b+hi),p/(a*a+hi))};
}
struct Reading {
    Ray m,s;
    double angle;
    Reading(double t,double lon,double lat) {
        ok(mdcMoonHorizontal(t,lon,lat,&m.b,&m.a));
        ok(mdcSunHorizontal(t,lon,lat,&s.b,&s.a));
        ok(mdcMoonBrightLimbAngle(t,lon,lat,&angle));
    }
};
struct Public {
    double t,l,b,km,sl,skm,cycle,lit,earth,dl,prec,mr,sr;
    int oct;
    Ray eq;
    Public(double time) : t(time) {
        double check;
        ok(mdcMoonEquatorial(t,&eq.a,&eq.b,&km));
        ok(mdcMoonEcliptic(t,&l,&b,&check));
        require(std::abs(check-km)<.0001,"inconsistent lunar ranges");
        ok(mdcSunEcliptic(t,&sl,&skm));
        ok(mdcMoonSemidiameter(t,&mr));
        ok(mdcSunSemidiameter(t,&sr));
        ok(mdcPhaseInfo(t,&cycle,&lit));
        ok(mdcEarthshine(t,&earth));
        ok(mdcElongation(t,&dl));
        ok(mdcElongationPrecise(t,&prec));
        ok(mdcPhaseOctant(t,&oct));
        require(earth+lit==1 && std::abs(cycle*D2PI-dl)<2e-15,"phase convention");
    }
};
struct Sky : Book {
    void orientation(const string& key,double t,double lon,double lat,Ray topocentric) {
        double ha,dec,value;
        iauAe2hd(topocentric.a,topocentric.b,lat,&ha,&dec);
        const double expected=iauHd2pa(ha,dec,lat);
        ok(mdcMoonParallacticAngle(t,lon,lat,&value));
        put(key+".singular",std::isnan(value));
        if(std::isnan(value)) return;
        const double error=diff(value,expected), h=topocentric.b*DR2D;
        put(key,error,h);
        put(key+(h>=88?".Z":h<=-88?".D":".other"),error,h);
    }
    void subpoints(double t,double gast,Ray m,Ray s,double mk,double sk) {
        Ray moon,sun;
        ok(mdcSunMoonSubpoints(t,&sun.a,&sun.b,&moon.a,&moon.b));
        errors("R.subM",moon,closest(m,mk,gast));
        errors("R.subS",sun,closest(s,sk,gast));
        double alt,az,q;
        ok(mdcMoonHorizontal(t,moon.a,moon.b,&alt,&az));
        put("R.subM.zenith",(DPI/2-alt)*DR2AS);
        ok(mdcMoonParallacticAngle(t,moon.a,moon.b,&q));
        require(std::isnan(q),"parallactic angle at the lunar subpoint");
        ok(mdcSunHorizontal(t,sun.a,sun.b,&alt,&az));
        put("R.subS.zenith",(DPI/2-alt)*DR2AS);
    }
    void errors(string name,Ray actual,Ray ref,bool eq=false) {
        double angle=diff(actual.a,ref.a), aux=ref.b*DR2D;
        put(name+".x",angle,aux);
        put(name+".y",diff(actual.b,ref.b),aux);
        put(name+".sep",sep(actual,ref)*DR2AS,aux);
        if (eq) put(name+".arc",angle*cos(ref.b),aux);
    }
    void display(string name,const Public& p,double lon,double e,double percent,double m,double s) {
        bool flip=(lon>DPI)!=(p.prec>DPI);
        put(name+".lon",diff(p.dl,lon));
        put(name+".cycle",diff(p.cycle*D2PI,lon)/(360*3600));
        put(name+".fold",diff(std::min(p.prec,D2PI-p.prec),e));
        put(name+".prec",diff(p.prec,lon>DPI ? D2PI-e : e),e*DR2D);
        if (!flip) put(name+".same",diff(p.prec,lon>DPI ? D2PI-e : e),e*DR2D);
        put(name+".flip",flip);
        put(name+".lit",p.lit*100-percent);
        put(name+".moon",p.mr*DR2AS-m,m);
        put(name+".sun",p.sr*DR2AS-s,s);
        put(name+".oct",p.oct!=int(lon/(DPI/4)));
    }
    void pointing(string name,Ray actual,Ray ref) {
        double h=ref.b*DR2D;
        errors(name,actual,ref);
        errors(name+(h>=88?".Z":h<=-88?".D":std::abs(h)<=2?".H":h>0?".V":".B"),actual,ref);
    }
    void limb(string key,double actual,Ray m,Ray s) {
        double e=sep(m,s), a=std::min(e,DPI-e)*DR2D,h=m.b*DR2D;
        double d=diff(actual,pa(m,s))/3600;
        put(key,d,a);
        put(key+(h>=88?".Z":h<=-88?".D":std::abs(h)<=2?".H":h>0?".V":".B"),d,a);
        put(key+(a<=2?".A":a<=10?".L":".O"),d,a);
        if (h>2 && h<88 && a>10) put(key+".clear",d,a);
    }
    void compare(string key,const Reading& val,Ray m,Ray s) {
        pointing(key+".M",val.m,m);
        pointing(key+".S",val.s,s);
        limb(key+".pa",val.angle,m,s);
    }
    void corrections(string key,const Public& p,Site place,Ray m,Ray s,const Reading& val,double lst) {
        const double lat=place.lat*DD2R;
        Vec r=station(lat);
        Ray raw=local(p.eq,lst,lat);
        Ray ball=shift(raw,p.km,{0,0,6378});
        Ray ell=shift(raw,p.km,r), sun=shift(val.s,p.skm,r);
        errors(key+".linear",val.m,ball);
        errors(key+".sphere",ball,ell);
        errors(key+".solar",val.s,sun);
        if (std::abs(s.b)<=2*DD2R) errors(key+".solarH",val.s,sun);
        if (s.b>=88*DD2R) errors(key+".solarZ",val.s,sun);
        if (std::abs(m.b)<=2*DD2R) {
            errors(key+".linearH",val.m,ball);
            errors(key+".sphereH",ball,ell);
        }
        errors(key+".ball",ball,m);
        errors(key+".ell",ell,m);
        errors(key+".add",sun,s);
        put("H.rebuild",sep(ell,val.m)*DR2AS);
    }
    // Unit tests on every returned value plus dense independent reference.
    void reference(const Chain& de,double t,double jd,Site place) {
        at(jd);
        Public p(t);
        auto epoch=de.at(jd);
        Place m=epoch.apparent(301),s=epoch.apparent(10),g=epoch.geometricMoon();
        Ray eq={m.ra,m.dec}, seq={s.ra,s.dec};
        double e=sep(eq,seq);
        double x=g.distKm-s.distKm*cos(e);
        double pct=50*(1+x/hypot(x,s.distKm*sin(e)));
        display("R",p,iauAnp(m.lon-s.lon),e,pct,asin(1737.4/g.distKm)*DR2AS,asin(695700/s.distKm)*DR2AS);
        put("R.retarded",diff(p.mr,asin(1737.4/m.distKm)));
        put("R.range",p.km-g.distKm);
        put("R.Mmin",1/p.mr); put("R.Mmax",p.mr);
        put("R.Smin",1/p.sr); put("R.Smax",p.sr);
        errors("R.eq",p.eq,eq,true);
        Ray mean=rotate(p.l,p.b,iauObl06(jd,0)),real=rotate(p.l,p.b,epoch.trueObliquity());
        errors("R.mean",mean,eq,true);
        errors("R.true",real,eq,true);
        errors("R.tilt",mean,real,true);
        errors("R.poly",p.eq,mean,true);
        site=place.name;
        double lat=place.lat*DD2R, lon=place.lon*DD2R;
        double lst=iauGst06a(DJ00,(t-64)/DAYSEC,jd,0)+lon;
        Ray mh=local(eq,lst,lat),sh=local(seq,lst,lat);
        Vec r=station(lat);
        Ray mt=shift(mh,g.distKm,r),st=shift(sh,s.distKm,r);
        Reading val(t,lon,lat);
        compare("R",val,mt,st);
        orientation("R.q",t,lon,lat,mt);
        subpoints(t,lst-lon,eq,seq,g.distKm,s.distKm);
        limb("R.geo",val.angle,mh,sh);
        limb("R.geom",val.angle,local({g.ra,g.dec},lst,lat),sh);
        limb("R.shift",pa(mh,sh),mt,st);
        corrections("R",p,place,mt,st,val,sid(t)+lon);
        put("R.rotation",diff(sid(t)+lon,lst));
    }
};

// Read columns verbatim, ignore sky flags and the /r marker.
struct Table {
    std::ifstream in;
    std::vector<string> col;
    explicit Table(string path):in(path+".txt") {
        string line;
        while(std::getline(in,line) && line!="$$SOE") {}
        require(line=="$$SOE","no start marker");
    }
    bool read() {
        string line,word;
        require(bool(std::getline(in,line)),"missing end");
        if (line=="$$EOE") return false;
        col.clear();
        std::istringstream parser(line);
        while (std::getline(parser,word,',')) col.push_back(word);
        return true;
    }
    double operator()(int i) const { return std::stod(col.at(i)); }
};
void horizons(const Chain& de,Sky& r,string dir,int k) {
    Table moon(dir+"geo301"),sun(dir+"geo10"),rev(dir+"rev");
    int i=k?3:0,j=k?5:3;
    std::vector<Table> rows;
    for (string tag : (k?std::vector<string>{"cancer","capricorn"}:
                         std::vector<string>{"north","south","tropic"})) {
        rows.emplace_back(dir+tag+"301");
        rows.emplace_back(dir+tag+"10");
    }
    while(moon.read()) {
        double jd=moon(0);
        require(sun.read() && rev.read() && sun(0)==jd && rev(0)==jd,"mismatched grids");
        double t=engine(jd);
        if (!mdc::TimeSupported(t)) throw std::runtime_error("TT bounds");
        r.at(jd);
        Public p(t);
        auto epoch=de.at(jd);
        auto a=epoch.apparent(301),b=epoch.apparent(10);
        Ray eq={moon(3)*DD2R,moon(4)*DD2R};
        r.errors("H.eq",p.eq,eq,true);
        r.errors("H.true",rotate(p.l,p.b,epoch.trueObliquity()),eq,true);
        r.errors("H.axes",{a.ra,a.dec},eq,true);
        r.display("H",p,iauAnp((moon(9)-sun(4))*DD2R),moon(7)*DD2R,moon(5),moon(6)/2,sun(3)/2);
        r.put("H.reverse",p.earth*100-rev(3));
        r.put("H.complement",100-moon(5)-rev(3));
        double psi=iauSeps(a.ra,a.dec,b.ra,b.dec),d=epoch.geometricMoon().distKm-b.distKm*cos(psi);
        r.put("H.triangle",50*(1+d/hypot(d,b.distKm*sin(psi)))-moon(5));
        for (auto& f:rows) require(f.read() && f(0)==jd,"missing observation");
        for(int n=i;n<j;n++) {
            Site site=sites[n];
            r.site=site.name;
            auto& x=rows[2*(n-i)];
            auto& y=rows[2*(n-i)+1];
            require(x(5)==y(5) && x.col[6]==y.col[6],"clock");
            Ray m={x(3)*DD2R,x(4)*DD2R},s={y(3)*DD2R,y(4)*DD2R};
            double lon=site.lon*DD2R,lat=site.lat*DD2R;
            double dt=x(5);
            if(x.col[6].find("n.a.")==string::npos) {
                double geo[3];
                ok(iauGd2gc(WGS84,0,lat,0,geo));
                dt-=x(6)+iauDtdb(jd,0,fmod(jd+.5-dt/DAYSEC,1.),lon,geo[0]/1000,geo[2]/1000);
            }
            double ut=(jd-DJ00)-dt/DAYSEC, native=ut*DAYSEC+64;
            require(mdc::TimeSupported(native),"UT bounds");
            r.put("H.clock",mdc::DeltaTSeconds(ut)-dt);
            double gast=iauGst06a(DJ00,ut,jd,0);
            // Keep the true site's local sidereal angle while matching Horizons TT.
            double lst=sid(native)+lon;
            Reading match(t,iauAnpm(lst-sid(t)),lat), original(native,lon,lat);
            r.compare("H",match,m,s);
            r.orientation("H.q",t,iauAnpm(lst-sid(t)),lat,m);
            r.compare("U",original,m,s);
            r.corrections("H",p,site,m,s,match,lst);
            Vec pos=station(lat);
            Ray ma=shift(local({a.ra,a.dec},gast+lon,lat),epoch.geometricMoon().distKm,pos);
            Ray sa=shift(local({b.ra,b.dec},gast+lon,lat),b.distKm,pos);
            r.errors("H.checkM",ma,m);
            r.errors("H.checkS",sa,s);
            // Same geocentric Q2 inputs. Compare older equinox-based rotation to Q4.
            double old=iauGmst82(DJ00,ut)+iauEqeq94(jd,0)+lon;
            r.errors("H.from2",shift(local(eq,old,lat),epoch.geometricMoon().distKm,pos),m);
            r.put("H."+site.name+"M",sep(match.m,m)*DR2AS);
            r.put("H."+site.name+"S",sep(match.s,s)*DR2AS);
        }
    }
    require(!sun.read() && !rev.read(),"extra rows");
    for(auto& table:rows) require(!table.read(),"extra observations");
}
int main(int argc,char **argv) {
    Chain de(argv[1]);
    Sky r;
    if (string(argv[2])=="daily") {
        int n=50*36525;
        for(int i=0;i<=n;++i) {
            double t=mdc::kMinSupportedTimeSeconds+DAYSEC*(i+(i==n?0.:(i*29%47)/47.));
            r.reference(de,t,toTT(t),sites[i%5]);
        }
    } else {
        horizons(de,r,string(argv[2])+"/",0);
        horizons(de,r,string(argv[2])+"/b",1);
    }
    r.save();
}
