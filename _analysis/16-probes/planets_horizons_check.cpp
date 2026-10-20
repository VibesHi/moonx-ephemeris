// The planets module against every row of JPL Horizons' tables (_analysis/16 §22.4), not the golden's
// subsample: quantity 31 (apparent ecliptic of date, 1962-2026) through ApparentEcliptic and quantity 1
// (astrometric ICRF, the whole domain) through Astrometric. Per body: RMS / worst of the angle between
// the two directions, distance RMS; rows within 0.3 deg of the Sun apart (Horizons omits light
// deflection behind the Sun's disk, SOFA keeps it); quantity 1 also per millennium from -1999.
// With --q31-rows it prints each quantity-31 row's signed residual instead, for planets_q31_terms.py:
//   body JD lon lat sunLon (deg) dlon*cos(lat) dlat (arcsec)
// Input: planets_horizons_rows.py's output (fetch_horizons_planets.sh's tables; checksums in
// tests/goldens/horizons_planets.h).
// usage: ./planets_horizons_check rows.txt [--q31-rows]
#include "src/math/deltat.h"
#include "src/math/utils.h"
#include "src/mdc.h"
#include "src/planets/apparent.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>

namespace
{

double EngineOfTt(double tt)
{
    double ut = tt;
    for (int i = 0; i < 4; ++i)
        ut -= mdc::TerrestrialTimeDays(ut) - tt;
    return ut * 86400.0 + mdc::kEngineEpochToUtSeconds;
}

struct Acc
{
    long n = 0, nSun = 0;
    double s = 0, worst = 0, sd = 0, worstSun = 0;
};

} // namespace

int main(int argc, char** argv)
{
    const double as = 206264.80624709636, au = 149597870.7;
    const bool rows = argc > 2 && std::strcmp(argv[2], "--q31-rows") == 0;
    std::FILE* f = std::fopen(argv[1], "r");
    if (!f) return 2;
    const int naif[] = {1, 2, -1, 4, 5, 6, 7, 8, 9};
    std::map<std::pair<int, int>, Acc> acc, era;
    int kind = 0, body = 0;
    double jd = 0, a = 0, b = 0, d = 0;
    while (std::fscanf(f, "%d %d %lf %lf %lf %lf", &kind, &body, &jd, &a, &b, &d) == 6)
    {
        int index = 0;
        while (naif[index] != body)
            ++index;
        const double tt = jd - 2451545.0, ar = a * M_PI / 180, br = b * M_PI / 180;
        double err = 0, dkm = 0, elong = 180;
        if (kind == 0)
        {
            mdc::planets::Apparent p{};
            if (!mdc::planets::ApparentEcliptic(index, tt, p)) return 1;
            const double dl = std::remainder(p.lonRad - ar, 2 * M_PI) * std::cos(br), db = p.latRad - br;
            double sunLon = 0, sunKm = 0;
            mdcSunEcliptic(EngineOfTt(tt), &sunLon, &sunKm);
            if (rows)
            {
                std::printf("%d %.1f %.7f %.7f %.7f %.5f %.5f\n", body, jd, a, b, sunLon * 180 / M_PI, dl * as, db * as);
                continue;
            }
            err = std::hypot(dl, db) * as;
            dkm = p.distKm - d * au;
            elong = std::acos(std::cos(br) * std::cos(ar - sunLon)) * 180 / M_PI;
        }
        else
        {
            if (rows) continue;
            mdc::Vector3 v;
            if (!mdc::planets::Astrometric(index, tt, v)) return 1;
            const double r = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
            const double ux = std::cos(br) * std::cos(ar), uy = std::cos(br) * std::sin(ar), uz = std::sin(br);
            const double cx = v.y * uz - v.z * uy, cy = v.z * ux - v.x * uz, cz = v.x * uy - v.y * ux;
            err = std::atan2(std::sqrt(cx * cx + cy * cy + cz * cz), v.x * ux + v.y * uy + v.z * uz) * as;
            dkm = (r - d) * au;
            Acc& e = era[{body, static_cast<int>(std::floor((jd - 990545.0) / 365250.0))}];
            ++e.n;
            e.s += err * err;
            e.worst = std::fmax(e.worst, err);
        }
        Acc& x = acc[{kind, body}];
        if (elong < 0.3)
        {
            ++x.nSun;
            x.worstSun = std::fmax(x.worstSun, err);
            continue;
        }
        ++x.n;
        x.s += err * err;
        x.sd += dkm * dkm;
        x.worst = std::fmax(x.worst, err);
    }
    if (rows) return 0;
    for (const auto& [k, x] : acc)
        std::printf("%s body %d: n %5ld RMS %.3f\" worst %.3f\", distance RMS %.1f km; within 0.3 deg of the Sun %ld, "
                    "worst %.3f\"\n",
                    k.first ? "q1 " : "q31", k.second, x.n, std::sqrt(x.s / x.n), x.worst, std::sqrt(x.sd / x.n), x.nSun,
                    x.worstSun);
    for (const auto& [k, x] : era)
        std::printf("q1  body %d, millennium %d from -1999: RMS %.3f\" worst %.3f\"\n", k.first, k.second + 1,
                    std::sqrt(x.s / x.n), x.worst);
    return 0;
}
