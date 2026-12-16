// R1 and R4 for _analysis/22: walk the mean ecliptic of date with Roman's search (the library's lookup), every
// year -2000..+3000: how many boundaries it crosses, into which constellations, across which boundary edge
// (a meridian or parallel of B1875), and the signs' widths; a 0.001 deg scan at six epochs as a check on the
// 0.25 deg step; and, crossing by crossing, the IAU 2006 chain against Roman's own (Herget/Newcomb) precession.
// Build from the repository root (bash): . tests/sources.sh; clang++ -std=c++17 -O2 -I. $MDC_CORE_SRCS \
//   src/astro/constellations.cpp src/astro/constellation_data.cpp _analysis/22-probes/r1_r4_ecliptic.cpp -o r1
#include <array>
#include <cmath>
#include <cstdio>
#include <map>
#include <set>
#include <string>
#include "src/astro/constellations.h"
#include "src/math/nutation.h"

using namespace mdc;
using namespace mdc::astro;
constexpr double kPi = 3.14159265358979323846;
constexpr double kDeg = kPi / 180.0;

struct Crossing
{
    double lon;
    int index;
};

// Scan at 0.25 deg, bisect each change to 1e-11 rad.
int Scan(const Frame1875& f, Crossing* out)
{
    int n = 0, a = ConstellationOfMeanEcliptic(f, 0.0, 0.0);
    double lonA = 0.0;
    for (int k = 1; k <= 1440; ++k)
    {
        const double lonB = k * 0.25 * kDeg;
        const int b = ConstellationOfMeanEcliptic(f, lonB, 0.0);
        if (b != a)
        {
            double lo = lonA, hi = lonB;
            while (hi - lo > 1e-11)
            {
                const double mid = 0.5 * (lo + hi);
                (ConstellationOfMeanEcliptic(f, mid, 0.0) == a ? lo : hi) = mid;
            }
            out[n++] = {std::fmod(hi, 2 * kPi), b};
        }
        lonA = lonB;
        a = b;
    }
    return n;
}

// Roman's program.c HGTPRC, radians, epochs in years.
void Herget(double ra1, double dec1, double ep1, double ep2, double& ra2, double& dec2)
{
    const double csr = kDeg / 3600.0, t = 0.001 * (ep2 - ep1), st = 0.001 * (ep1 - 1900.0);
    const double a = csr * t * (23042.53 + st * (139.75 + 0.06 * st) + t * (30.23 - 0.27 * st + 18.0 * t));
    const double b = csr * t * t * (79.27 + 0.66 * st + 0.32 * t) + a;
    const double c = csr * t * (20046.85 - st * (85.33 + 0.37 * st) + t * (-42.67 - 0.37 * st - 41.8 * t));
    const double sa = sin(a), sb = sin(b), sc = sin(c), ca = cos(a), cb = cos(b), cc = cos(c);
    const double r[3][3] = {{ca * cb * cc - sa * sb, -ca * sb - sa * cb * cc, -cb * sc},
                            {sa * cb + ca * sb * cc, ca * cb - sa * sb * cc, -sb * sc},
                            {ca * sc, -sa * sc, cc}};
    const double x1[3] = {cos(dec1) * cos(ra1), cos(dec1) * sin(ra1), sin(dec1)};
    double x2[3];
    for (int i = 0; i < 3; ++i) x2[i] = r[i][0] * x1[0] + r[i][1] * x1[1] + r[i][2] * x1[2];
    ra2 = atan2(x2[1], x2[0]);
    if (ra2 < 0) ra2 += 2 * kPi;
    dec2 = asin(x2[2]);
}

// The ecliptic point's constellation by Roman's own precession from the mean equator of date.
int HergetConstellation(double tt, double lon)
{
    const double eps = MeanObliquityDeg(tt) * kDeg;
    double ra2, dec2;
    Herget(atan2(sin(lon) * cos(eps), cos(lon)), asin(sin(lon) * sin(eps)), 2000.0 + tt / 365.25, 1875.0, ra2, dec2);
    return ConstellationB1875(ra2 * 12 / kPi, dec2 / kDeg);
}

int main()
{
    std::set<int> zodiac(kZodiacConstellation, kZodiacConstellation + kZodiacSignCount);
    std::set<int> ras, decs;
    for (const ConstellationBand& b : kConstellationBands)
    {
        ras.insert(b.raLo);
        ras.insert(b.raHi);
        decs.insert(b.decLo);
    }
    std::map<std::string, std::array<int, 3>> edges; // "prev>next edge" -> first year, last year, count
    int minN = 99, maxN = 0, nonZodiac = 0;
    double narrow = 1e9, wide = 0;
    Crossing cr[64];
    for (int year = -2000; year <= 3000; ++year)
    {
        const double tt = (year - 2000) * 365.25;
        const Frame1875 f = MeanEclipticToB1875(tt);
        const int n = Scan(f, cr);
        minN = std::min(minN, n), maxN = std::max(maxN, n);
        for (int i = 0; i < n; ++i)
        {
            nonZodiac += !zodiac.count(cr[i].index);
            const double w = std::fmod(cr[(i + 1) % n].lon - cr[i].lon + 4 * kPi, 2 * kPi) / kDeg;
            narrow = std::fmin(narrow, w), wide = std::fmax(wide, w);
            const double v[3] = {cos(cr[i].lon), sin(cr[i].lon), 0};
            double e[3];
            for (int k = 0; k < 3; ++k) e[k] = f.m[k][0] * v[0] + f.m[k][1] * v[1];
            double ra = atan2(e[1], e[0]) * 43200 / kPi;
            if (ra < 0) ra += 86400;
            const double dec = asin(e[2]) / kDeg * 60;
            std::string edge = "?";
            for (int r : ras)
                if (fabs(ra - r) < 1e-4) edge = "RA " + std::to_string(r) + " s";
            for (int d : decs)
                if (fabs(dec - d) < 1e-4) edge = "Dec " + std::to_string(d) + "'";
            const std::string key = std::string(kConstellationAbbrev[cr[(i + n - 1) % n].index]) + ">" +
                                    kConstellationAbbrev[cr[i].index] + " " + edge;
            auto& s = edges[key];
            if (s[2] == 0) s[0] = year;
            s[1] = year, s[2]++;
        }
    }
    std::printf("R1: %d..%d crossings a year, %d into a non-zodiac constellation; widths %.3f..%.3f deg\n", minN, maxN,
                nonZodiac, narrow, wide);
    for (auto& kv : edges) std::printf("R1: %-22s years %5d..%5d (%d)\n", kv.first.c_str(), kv.second[0], kv.second[1], kv.second[2]);
    for (int year : {-2000, -1000, 0, 1000, 2000, 3000})
    {
        const Frame1875 f = MeanEclipticToB1875((year - 2000) * 365.25);
        int changes = 0, prev = ConstellationOfMeanEcliptic(f, 0, 0);
        for (int k = 1; k <= 360000; ++k)
        {
            const int c = ConstellationOfMeanEcliptic(f, k * 0.001 * kDeg, 0);
            changes += c != prev;
            prev = c;
        }
        std::printf("R1 check %5d: %d changes at 0.001 deg, %d by the 0.25 deg scan\n", year, changes, Scan(f, cr));
    }
    for (int year : {-2000, -1000, 0, 1000, 1500, 1800, 1875, 1950, 2000, 2100, 2500, 3000})
    {
        const double tt = (year - 2000) * 365.25;
        const int n = Scan(MeanEclipticToB1875(tt), cr);
        double worst = 0;
        for (int i = 0; i < n; ++i)
        {
            double lo = cr[i].lon - 0.5 * kDeg, hi = cr[i].lon + 0.5 * kDeg;
            const int a = HergetConstellation(tt, lo);
            while (hi - lo > 1e-11)
            {
                const double mid = 0.5 * (lo + hi);
                (HergetConstellation(tt, mid) == a ? lo : hi) = mid;
            }
            worst = std::fmax(worst, fabs(std::remainder(hi - cr[i].lon, 2 * kPi)) / kDeg * 3600);
        }
        std::printf("R4 %5d: worst |Herget - IAU 2006| over the 13 crossings %.2f\"\n", year, worst);
    }
    return 0;
}
