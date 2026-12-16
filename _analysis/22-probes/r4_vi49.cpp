// R4: which precession reproduces VI/49's own B1875 -> J2000 conversion (bound_18 -> bound_20, the 'O' points).
// usage: r4_vi49 bound_18.dat bound_20.dat
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include "src/astro/constellations.h"
#include "src/math/frames.h"

using namespace mdc;
constexpr double kPi = 3.14159265358979323846;
constexpr double kDeg = kPi / 180.0;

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

struct P
{
    double ra, dec;
    std::string c;
};

double SepArcsec(double ra1, double d1, double ra2, double d2)
{
    const double x = cos(d1) * cos(ra1) * cos(d2) * cos(ra2) + cos(d1) * sin(ra1) * cos(d2) * sin(ra2) + sin(d1) * sin(d2);
    const double cx = cos(d1) * sin(ra1) * sin(d2) - sin(d1) * cos(d2) * sin(ra2);
    const double cy = sin(d1) * cos(d2) * cos(ra2) - cos(d1) * cos(ra1) * sin(d2);
    const double cz = cos(d1) * cos(ra1) * cos(d2) * sin(ra2) - cos(d1) * sin(ra1) * cos(d2) * cos(ra2);
    return atan2(sqrt(cx * cx + cy * cy + cz * cz), x) / kDeg * 3600.0;
}

int main(int argc, char** argv)
{
    if (argc < 3) return 1;
    std::vector<P> b18, b20;
    char line[256];
    FILE* f = fopen(argv[1], "r");
    while (fgets(line, sizeof line, f))
        if (strlen(line) > 20) b18.push_back({atof(line) * 15 * kDeg, atof(line + 9) * kDeg, std::string(line + 19, 4)});
    fclose(f);
    f = fopen(argv[2], "r");
    while (fgets(line, sizeof line, f))
        if (strlen(line) > 28 && line[29] == 'O') b20.push_back({atof(line) * kDeg, atof(line + 12) * kDeg, std::string(line + 24, 4)});
    fclose(f);
    std::printf("bound_18 %zu points, bound_20 %zu original points\n", b18.size(), b20.size());
    const RotationMatrix to2000 = PrecessionRot(astro::kB1875TtDays, PrecessDir::Into2000);
    // match each bound_18 point to the nearest bound_20 'O' point of the same constellation (by Herget)
    double sumC = 0, sumH = 0, maxC = 0, maxH = 0;
    double dRaC = 0, dDecC = 0;
    int n = 0, unmatched = 0;
    for (const P& p : b18)
    {
        if (fabs(p.dec) > 89.0 * kDeg) continue;
        double raH, decH;
        Herget(p.ra, p.dec, 1875.0, 2000.0, raH, decH);
        Vector3 v;
        v.x = cos(p.dec) * cos(p.ra);
        v.y = cos(p.dec) * sin(p.ra);
        v.z = sin(p.dec);
        const Vector3 w = Rotate(to2000, v);
        double raC = atan2(w.y, w.x);
        if (raC < 0) raC += 2 * kPi;
        const double decC = asin(w.z);
        const P* best = nullptr;
        double bestSep = 1e9;
        for (const P& q : b20)
        {
            if (strncasecmp(q.c.c_str(), p.c.c_str(), 3) != 0) continue;
            const double s = SepArcsec(raH, decH, q.ra, q.dec);
            if (s < bestSep) bestSep = s, best = &q;
        }
        if (!best || bestSep > 60.0)
        {
            ++unmatched;
            continue;
        }
        const double sH = SepArcsec(raH, decH, best->ra, best->dec);
        const double sC = SepArcsec(raC, decC, best->ra, best->dec);
        sumH += sH * sH, sumC += sC * sC;
        maxH = fmax(maxH, sH), maxC = fmax(maxC, sC);
        dRaC += std::remainder(best->ra - raC, 2 * kPi) * cos(decC) / kDeg * 3600.0;
        dDecC += (best->dec - decC) / kDeg * 3600.0;
        ++n;
    }
    std::printf("matched %d (unmatched %d)\n", n, unmatched);
    std::printf("Herget 1875->2000 vs VI/49: RMS %.3f\" worst %.3f\"\n", sqrt(sumH / n), maxH);
    std::printf("IAU 2006 B1875->J2000 vs VI/49: RMS %.3f\" worst %.3f\"; mean offset VI49-ours dRA*cosD %.3f\" dDec %.3f\"\n",
                sqrt(sumC / n), maxC, dRaC / n, dDecC / n);
    return 0;
}
