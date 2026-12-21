// Independent sign membership for the sign-interval and Moon aspect sweeps.
#pragma once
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

const Zodiac systems[]={{0,0,"tropical"},{1,0,"lahiri"},{1,1,"fagan"},
                        {1,2,"kp"},{1,3,"raman"},{2,0,"sky"}};
