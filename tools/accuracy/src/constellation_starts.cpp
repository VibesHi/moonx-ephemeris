// The library's J2000.0 zodiac constellation starts against the J2000 boundaries of CDS VI/49
// (bound_20.dat: Davenhall & Leggett, precessed with SCAR/Starlink), the values
// tests/astro_constellations_tests.cpp pins. A VI/49 point is taken as lying on a start's boundary
// if, carried back to B1875 with the library's precession, it is within 20" of that boundary's
// meridian or parallel (only the selection uses the library's precession); the crossing is then
// computed from VI/49's own J2000 coordinates: the nearest selected points on either side of the
// J2000 mean ecliptic, interpolated on their chord, less the chord's own curvature error.
// Usage: constellation_starts <bound_20.dat>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include "src/astro/constellations.h"
#include "src/math/frames.h"
#include "src/math/nutation.h"

using namespace mdc;
using namespace mdc::astro;
constexpr double kPi = 3.14159265358979323846;
constexpr double kDeg = kPi / 180.0;

struct Pt
{
    double v[3];
    std::string c;
};

int main(int argc, char** argv)
{
    if (argc < 2) return 1;
    const char* zod[13] = {"ARI", "TAU", "GEM", "CNC", "LEO", "VIR", "LIB", "SCO", "OPH", "SGR", "CAP", "AQR", "PSC"};
    // edge per start: meridian RA seconds (kind 0) or parallel Dec arcmin (kind 1), as constellations.cpp
    const int kind[13] = {0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    const int value[13] = {6000, 11820, 21180, 28380, 33300, 41460, 51300, -1200, 58560, 63360, 72000, 78720, -240};
    std::vector<Pt> pts;
    char line[256];
    FILE* f = fopen(argv[1], "r");
    while (fgets(line, sizeof line, f))
    {
        if (strlen(line) < 28) continue;
        const double ra = atof(line) * kDeg, dec = atof(line + 12) * kDeg;
        std::string c(line + 24, 4);
        while (!c.empty() && c.back() == ' ') c.pop_back();
        pts.push_back({{cos(dec) * cos(ra), cos(dec) * sin(ra), sin(dec)}, c});
    }
    fclose(f);
    const RotationMatrix to1875 = PrecessionRot(kB1875TtDays, PrecessDir::From2000);
    const double eps = MeanObliquityDeg(0.0) * kDeg;
    std::array<double, kZodiacSignCount> ours;
    ZodiacStartsMean(MeanEclipticToB1875(0.0), ours);
    double worst = 0;
    for (int k = 0; k < 13; ++k)
    {
        const std::string a = zod[(k + 12) % 13], b = zod[k];
        const double lam = ours[k];
        const double target[3] = {cos(lam), sin(lam) * cos(eps), sin(lam) * sin(eps)}; // J2000 equatorial
        double bestAbove = 1e9, bestBelow = -1e9;
        const double *pa = nullptr, *pb = nullptr;
        int n = 0;
        for (const Pt& p : pts)
        {
            if (p.c != a && p.c != b) continue;
            if (p.v[0] * target[0] + p.v[1] * target[1] + p.v[2] * target[2] < cos(4 * kDeg)) continue;
            Vector3 v;
            v.x = p.v[0], v.y = p.v[1], v.z = p.v[2];
            const Vector3 w = Rotate(to1875, v);
            double off;
            if (kind[k] == 0)
            {
                double ra = atan2(w.y, w.x);
                if (ra < 0) ra += 2 * kPi;
                off = std::remainder(ra - value[k] * (2 * kPi / 86400.0), 2 * kPi) * sqrt(1 - w.z * w.z);
            }
            else
                off = asin(w.z) - value[k] * (kPi / 10800.0);
            if (fabs(off) > 20.0 / 3600.0 * kDeg) continue;
            ++n;
            const double h = -p.v[1] * sin(eps) + p.v[2] * cos(eps); // above the J2000 ecliptic
            if (h > 0 && h < bestAbove) bestAbove = h, pa = p.v;
            if (h < 0 && h > bestBelow) bestBelow = h, pb = p.v;
        }
        if (!pa || !pb)
        {
            std::printf("%s|%s: no straddling points (%d on the boundary)\n", a.c_str(), b.c_str(), n);
            continue;
        }
        // Chord crossing between two J2000 points (equatorial unit vectors).
        const auto chordLon = [&](const double* u, const double* v)
        {
            const double hu = -u[1] * sin(eps) + u[2] * cos(eps), hv = -v[1] * sin(eps) + v[2] * cos(eps);
            const double s = hu / (hu - hv);
            double q[3];
            for (int i = 0; i < 3; ++i) q[i] = u[i] + s * (v[i] - u[i]);
            double l = atan2(q[1] * cos(eps) + q[2] * sin(eps), q[0]);
            return l < 0 ? l + 2 * kPi : l;
        };
        double lon = chordLon(pa, pb);
        // The chord's own error: the same chord between OUR J2000 images of the boundary at the pair's B1875
        // positions, against our exact crossing. Only the boundary's curvature enters; subtract it.
        const auto ourImage = [&](const double* p, double* out)
        {
            Vector3 v;
            v.x = p[0], v.y = p[1], v.z = p[2];
            const Vector3 w = Rotate(to1875, v);
            double ra = atan2(w.y, w.x), dec = asin(w.z);
            if (kind[k] == 0) ra = value[k] * (2 * kPi / 86400.0);
            else dec = value[k] * (kPi / 10800.0);
            Vector3 e;
            e.x = cos(dec) * cos(ra), e.y = cos(dec) * sin(ra), e.z = sin(dec);
            const Vector3 j = Rotate(PrecessionRot(kB1875TtDays, PrecessDir::Into2000), e);
            out[0] = j.x, out[1] = j.y, out[2] = j.z;
        };
        double oa[3], ob[3];
        ourImage(pa, oa);
        ourImage(pb, ob);
        const double chordErr = std::remainder(chordLon(oa, ob) - lam, 2 * kPi);
        std::printf("    chord error on this pair %+.3f\"\n", chordErr / kDeg * 3600);
        lon -= chordErr;
        const double gap = acos(pa[0] * pb[0] + pa[1] * pb[1] + pa[2] * pb[2]) / kDeg;
        const double d = std::remainder(lam - lon, 2 * kPi) / kDeg * 3600;
        worst = fmax(worst, fabs(d));
        std::printf("%s  VI/49 %.6f  ours %.6f  ours-VI/49 %+.3f\"  (%d points on the boundary, pair %.2f deg apart)\n", b.c_str(),
                    lon / kDeg, lam / kDeg, d, n, gap);
    }
    std::printf("worst |ours - VI/49| %.3f\"\n", worst);
    return 0;
}
