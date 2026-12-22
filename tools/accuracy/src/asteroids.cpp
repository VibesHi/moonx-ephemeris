// All six-hour Horizons observer rows, excluding one repeated day boundary at
// each join. The two event lists use the same observations and independent fits.
#include "common.h"
#include "tests/goldens/horizons_asteroids.h"
#include "mdc_planets.h"
#include <fstream>
#include <string>

double relative(double t, int body) {
    double l, b, d, p;
    ok(mdcMoonEcliptic(t, &l, &b, &d));
    ok(mdcPlanetEcliptic(t, body, &p, &b, &d));
    return l-p;
}

// Move a true place of date from the library's IAU 2006 axes to the axes of the IAU 1976 precession
// and IAU 1980 nutation, which Horizons uses for its places of date.
void olderAxes(double d, double& l, double& b) {
    double psi, eps, m[3][3];
    Mat mean = ecl(d);
    Vec v = inv(mean, xyz(l-nut(d, false), b));
    iauPnm80(J, d, m);
    iauRxp(m, v.data(), v.data());
    iauNut80(J, d, &psi, &eps);
    iauIr(m);
    iauRx(iauObl80(J, d)+eps, m);
    iauRxp(m, v.data(), v.data());
    l = lon(v);
    b = lat(v);
}

int main(int, char** argv) {
    for (int i=1; i<=4; ++i) {
        const int body = 2000000+i;
        const string key = to_string(i);
        double previous = 0, rateMax=0;
        int n=0;
        for (int j=1; j<=20; ++j) {
            ifstream input(string(argv[1])+"/"+key+"/obs_"+to_string(j)+".txt");
            assert(input);
            string line;
            while (getline(input,line) && line.find("$$SOE")==string::npos) {}
            while (getline(input,line) && line.find("$$EOE")==string::npos) {
                double jd, east, north, dist;
                assert(sscanf(line.c_str(),"%lf, , , %lf, %lf, %lf,", &jd, &east, &north, &dist)==4);
                if (jd==previous) continue;
                assert(!n || jd-previous==.25);
                previous=jd;
                ++n;
                const double d=jd-J, t=engine(d);
                double l,b,r,rate;
                ok(mdcPlanetEcliptic(t,body,&l,&b,&r));
                score("lon",key,d,angle(l-east*deg)/sec);
                score("lat",key,d,(b-north*deg)/sec);
                score("km",key,d,r-dist*au);
                olderAxes(d,l,b);
                score("sameLon",key,d,angle(l-east*deg)/sec);
                score("sameLat",key,d,(b-north*deg)/sec);
                ok(mdcPlanetLongitudeRate(t,body,&rate));
                rateMax=max(rateMax,abs(rate)/deg);
                assert(angle(relative(t+60,body)-relative(t-60,body))>0);
            }
        }
        assert(n==1314869);
        fprintf(stderr,"%d %d maxRate %.8f\n",i,n,rateMax);
        double from = engine(2305448.5-J);
        for (auto s:asteroids::stations) if (s.body==body) {
            double t;
            int k;
            ok(mdcNextPlanetStation(from,body,&t,&k));
            assert(k==s.kind && abs(tt(t)+J-s.jd)<1);
            score("station",key,s.jd-J,(tt(t)+J-s.jd)*day);
            from=t+60;
        }
        from=engine(2305448.5-J);
        for (auto s:asteroids::ingresses) if (s.body==body) {
            double t;
            int k, retro;
            ok(mdcNextPlanetZodiacIngress(from,body,&t,&k,&retro));
            if(k!=s.sign || retro!=s.retro || abs(tt(t)+J-s.jd)>=1)
                fprintf(stderr,"mismatch %d %.8f %d %d %.8f %d %d\n",body,s.jd,s.sign,s.retro,tt(t)+J,k,retro);
            assert(k==s.sign && retro==s.retro && abs(tt(t)+J-s.jd)<1);
            score("ingress",key,s.jd-J,(tt(t)+J-s.jd)*day);
            from=t+60;
        }
    }
    report();
}
