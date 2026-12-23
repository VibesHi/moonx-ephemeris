// Octant labels, the most recent new moon and the Moon's age around every octant boundary, against
// the independent DE441 roots and against printed phase lists.
// Usage: new_moons <directory> <list>...
// The directory holds roots.txt (from octant_roots) and, for each further list, <list>.txt:
// "roots" uses the DE441 roots themselves; "NASA" rows are "UT JD, boundary, Delta T seconds";
// "IMCCE" rows are "UTC JD, boundary, ignored" (TAI - UTC from SOFA from 1961, else 0).
#include "book.h"
#include <iostream>

struct Edge {
    double jd; int k;
    double word; // printed UT JD for GSFC
};
using List=std::vector<Edge>;
List read(string folder,string name) {
    std::ifstream input(folder+"/"+name+".txt");
    double word,delta;
    int k;
    List all;
    while (input>>word>>k) {
        double date=word;
        if (name!="roots") {
            require(bool(input>>delta),"delta missing");
            if (name=="IMCCE") {
                int y,m,d;
                double f,dat=0;
                ok(iauJd2cal(word,0,&y,&m,&d,&f));
                if (y>=1961) require(iauDat(y,m,d,f,&dat)>=0,"bad UTC");
                delta=dat+32.184;
            }
            date+=delta/DAYSEC;
        }
        all.push_back({date,k,word});
    }
    require(!all.empty(),"no rows");
    return all;
}
double longitude(double t,int k) {
    double a;
    ok(mdcElongation(t,&a));
    return iauAnpm(a-k*DPI/4);
}
// An instantaneous label changes when the public longitude crosses the edge.
// A final check samples the actual label on both sides.
double crossing(double t,int k) {
    double a=t-3600,b=t+3600,u=longitude(a,k),v=longitude(b,k);
    require(u<0 && v>0,"bracket");
    for(int i=0;i<8;i++) {
        double x=b-v*(b-a)/(v-u);
        double w=longitude(x,k);
        if (std::abs(w)<1e-9) {
            int before,after;
            ok(mdcPhaseOctant(x-.002,&before));
            ok(mdcPhaseOctant(x+.002,&after));
            require(before==(k+7)%8 && after==k,"octant");
            return x;
        }
        a=b; u=v; b=x; v=w;
    }
    throw std::runtime_error("longitude solver");
}
struct Display:Book {
    void run(const List& all,const List& roots,string key) {
        bool gs=key=="NASA", ref=key=="roots";
        string tag=ref?"D":gs?"G":"I";
        double prev=0;
        size_t cursor=0;
        long used=0,skip=0;
        int last=-1;
        for(auto event:all) {
            int k=event.k;
            double jd=event.jd;
            bool inside=jd>=toTT(mdc::kMinSupportedTimeSeconds) && jd<=toTT(mdc::kMaxSupportedTimeSeconds);
            if(!inside) {
                if (k==0 && jd<toTT(mdc::kMinSupportedTimeSeconds)) prev=engine(jd);
                ++skip;
                continue;
            }
            if (last>=0) require(k==(last+(ref?1:2))%8,"skipped phase");
            ++used;
            last=k;
            while(cursor<roots.size() && roots[cursor].jd<jd-1) ++cursor;
            require(cursor<roots.size() && roots[cursor].k==k && std::abs(roots[cursor].jd-jd)<1,"no match");
            at(jd);
            site=std::to_string(k);
            double t=engine(jd);
            double edge=crossing(t,k);
            double delay=(toTT(edge)-jd)*DAYSEC;
            put(tag+".edge",delay);
            put(tag+".k"+site,delay);
            if (!ref) put(tag+".list",(jd-roots[cursor].jd)*DAYSEC);
            if (gs) {
                // The printed UT minute itself: the library, DE on the library's clock, and whether the
                // library's time rounds to another minute.
                double printed=(event.word-DJ00)*DAYSEC+64, late=edge-printed;
                put(tag+".ut",late);
                put(tag+".utlist",engine(roots[cursor].jd)-printed);
                put(tag+".minute",late<-30 || late>=30);
                put(tag+".clock",mdc::DeltaTSeconds((edge-64)/DAYSEC)-(jd-event.word)*DAYSEC);
            }
            if (ref) put(k%2?"D.odd":"D.even",delay);
            if(k==0 || k==4) {
                for (int sign:{-1,1}) {
                    double p;
                    ok(mdcElongationPrecise(t+sign,&p));
                    bool wrong=(p>DPI)!=((k==4)==(sign>0));
                    put(tag+".branch",wrong);
                }
            }
            for(int offset:{1,10,60,600,3600}) {
                int a,b;
                ok(mdcPhaseOctant(t-offset,&a));
                ok(mdcPhaseOctant(t+offset,&b));
                put(tag+".oct"+std::to_string(offset),a!=(k+7)%8 || b!=k);
            }
            if(k!=0) continue;
            double stamp,age,atStamp,before;
            ok(mdcMostRecentNewMoon(t+DAYSEC,&stamp));
            ok(mdcMoonAge(t+DAYSEC,&age));
            put(tag+".new",(toTT(stamp)-jd)*DAYSEC);
            put(tag+".age",age*DAYSEC-DAYSEC);
            put(tag+".solver",stamp-edge);
            if (gs) {
                double ut=(event.word-DJ00)*DAYSEC+64;
                put(tag+".newUT",stamp-ut);
                double ageUT;
                ok(mdcMoonAge(ut+DAYSEC,&ageUT));
                put(tag+".ageUT",ageUT*DAYSEC-DAYSEC);
            }
            ok(mdcMostRecentNewMoon(stamp,&atStamp));
            ok(mdcMostRecentNewMoon(stamp-.01,&before));
            ok(mdcMoonAge(stamp,&age));
            put(tag+".self",atStamp-stamp);
            put(tag+".atWrong",std::abs(atStamp-stamp)>DAYSEC);
            put(tag+".notZero",age!=0);
            put(tag+".before",stamp-before<29*DAYSEC || stamp-before>30*DAYSEC);
            double after;
            ok(mdcMostRecentNewMoon(stamp+.01,&after));
            put(tag+".after",std::abs(after-stamp)>.01);
            if (ref && (age!=0 || stamp-before<29*DAYSEC || stamp-before>30*DAYSEC))
                std::fprintf(stderr,"JD %.10f t %.12f at %.12f before %.12f after %.12f age %.12g\n",jd,stamp,atStamp,before,after,age);
            if (prev) {
                for (int offset:{1,10,60,600,3600,86400}) {
                    bool missed=false;
                    for(int sign:{-1,1}) {
                        double u=t+sign*offset, expected=sign<0?prev:t, chosen,days;
                        ok(mdcMostRecentNewMoon(u,&chosen));
                        ok(mdcMoonAge(u,&days));
                        require(chosen<=u && days==(u-chosen)/DAYSEC,"age");
                        double err=days*DAYSEC-(u-expected);
                        missed|=std::abs(err)>DAYSEC;
                        if(offset==1 || offset==60) put(tag+".jump"+std::to_string(offset),err/DAYSEC,sign);
                    }
                    put(tag+".miss"+std::to_string(offset),missed);
                }
            }
            prev=t;
        }
        std::cerr<<key<<" used "<<used<<", outside "<<skip<<"\n";
    }
};
int main(int argc,char **argv) {
    auto roots=read(argv[1],"roots");
    Display d;
    for(int i=2;i<argc;i++) {
        string name=argv[i];
        if (name=="roots") d.run(roots,roots,name);
        else d.run(read(argv[1],name),roots,name);
    }
    d.save();
}
