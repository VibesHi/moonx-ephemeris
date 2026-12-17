#include "catalog.h"
int main(int argc,char **argv){
    string root=argv[1];setup(root);
    FILE *arcs=fopen((root+"/p23/W5/arcs.tsv").c_str(),"w");
    fprintf(arcs,"index\tregion\taxis\tRA_h\tDec_deg\tMDC-FK4_arcsec\n");
    vector<double> fixed;
    for(Edge e:segments){
        auto miss=[&](double dist){return e.miss(fk(inv(b1875,e.point(dist))));};
        double x=-miss(0);x-=miss(x);
        assert(abs(miss(x))<1e-12);
        fprintf(arcs,"%zu\t%s\t%s\t%.8f\t%.8f\t%.9g\n",fixed.size(),e.name.c_str(),e.mer?"RA":"Dec",iauAnp(e.x)/(deg*15),e.y/deg,-x/sec);
        fixed.push_back(x);
    }
    fclose(arcs);
    for(int y=-2000;y<=3000;y++){
        double d=clamp((y-2000)*365.25,lo,hi);
        double t=clamp(engine(d),mdc::kMinSupportedTimeSeconds,mdc::kMaxSupportedTimeSeconds);
        double psi=nut(d,false),s[13];ok(mdcZodiacConstellationStarts(t,s));
        Grid grid(d);
        int changes=0;
        string prev=lookup(grid.point(0,0,Combined));
        for(int i=1;i<=720;i++){
            string next=lookup(grid.point(i*.5*deg,0,Combined));
            if(next!=prev)changes++;
            prev=next;
        }
        assert(changes==13);
        for(int k=0;k<13;k++){
            double seed=s[k]-psi;
            string z=signs[k];
            for(Path p:{Direct,Fixed,Combined,At1950,Chart}){
                double x=grid.root(k,seed,p);
                string which=p==Fixed?"FK":p==Direct?"SOFA":p==Combined?"both":p==At1950?"1950":"CDS";
                score(which,z,d,(seed-x)/sec);
                if(p!=Chart){
                    assert(lookup(grid.point(x+1e-9,0,p))==z);
                    assert(lookup(grid.point(x-1e-9,0,p))==signs[(k+12)%13]);
                }
                if(p==Fixed){
                    double o;int a;
                    double mid=iauAnp(seed+psi+.01);
                    ok(mdcZodiacConstellation(t,mid,&a,&o));assert(a==k);
                    score("offset",z,d,angle(o-(mid-psi-x))/sec);
                    double inside=iauAnp((seed+x)/2+psi);
                    ok(mdcZodiacConstellation(t,inside,&a,&o));
                    if(signs[a]!=lookup(grid.point(inside-psi,0,Fixed)))score("cross",z,d,abs(x-seed)/sec);
                    ok(mdcZodiacConstellation(t,iauAnp(max(seed,x)+psi+sec),&a,&o));assert(a==k);
                    ok(mdcZodiacConstellation(t,iauAnp(min(seed,x)+psi-sec),&a,&o));assert(a==(k+12)%13);
                }
            }
        }
        for(int i=0;i<segments.size();i++){
            auto &e=segments[i];
            auto point=[&](double dist){return inv(grid.mdc,e.point(dist));};
            auto side=[&](double dist){
                Vec p=point(dist);int k;
                ok(mdcConstellation(t,iauAnp(lon(p)+psi),lat(p),&k));
                assert(names[k]==lookup(e.point(dist)));
                return names[k];
            };
            auto test=[&](double dist,Path mode){
                Vec p=point(dist);return grid.point(lon(p),lat(p),mode);
            };
            auto miss=[&](double dist){return e.miss(test(dist,Combined));};
            double x=-miss(0);x-=miss(x);
            string z=to_string(i);
            score("arcs",z,d,-fixed[i]/sec);
            score("combined",z,d,-x/sec);
            double mid=fixed[i]/2;
            if(side(mid)!=lookup(test(mid,Fixed)))score("inside",e.name,d,-fixed[i]/sec);
            for(double u:{-sec,sec})assert(side(u)==lookup(test(u,Fixed)));
            double u=x/2;
            if(abs(x)>1e-10)assert(side(u)!=lookup(test(u,Combined)));
        }
        if(y%1000==0)fprintf(stderr,"year %d\n",y);
    }
    report();
}
