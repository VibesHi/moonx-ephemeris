// TOOL ONLY — never part of a shipping build. The planets module's ephemeris interface
// (src/planets/ephemeris.h) answered from JPL's raw DE441 records instead of the packed data: link
// this INSTEAD OF ephemeris.cpp + planet_data.cpp, call LoadRawDe441() first, and the module's own
// apparent-place chain and solvers run on exact DE441. tools/planets/gen_stations.cpp uses it to
// produce truth for the compressed data to be measured against (_analysis/16 section 22).
//
// The file is whole 32-day records of linux_m13000p17000.441 (tools/planets/de441.py documents the
// layout; header records, if present, are skipped).
#include "../../src/planets/ephemeris.h"
#include "../../src/planets/planet_data.h"

#include <array>
#include <cmath>
#include <cstdio>
#include <vector>

namespace
{

constexpr int kCoeffs = 1018;
constexpr double kAuKm = 149597870.7;
// GROUP 1050 (header.441): first coefficient (1-based), coefficients per component, sub-intervals —
// Mercury, Venus, EMB, Mars, Jupiter, Saturn, Uranus, Neptune, Pluto, in series order.
constexpr std::array<std::array<int, 3>, 9> kLayout = {
    {{3, 14, 4}, {171, 10, 2}, {231, 13, 2}, {309, 11, 1}, {342, 8, 1}, {366, 7, 1}, {387, 6, 1}, {405, 6, 1}, {423, 6, 1}}};

std::vector<double> g_records; // record-major, kCoeffs per record
double g_jd0 = 0, g_jd1 = 0;

} // namespace

bool LoadRawDe441(const char* path)
{
    std::FILE* f = std::fopen(path, "rb");
    if (!f) return false;
    std::vector<double> rec(kCoeffs);
    while (std::fread(rec.data(), sizeof(double), kCoeffs, f) == static_cast<size_t>(kCoeffs))
        if (std::fabs(rec[1] - rec[0] - 32.0) < 1e-9) g_records.insert(g_records.end(), rec.begin(), rec.end());
    std::fclose(f);
    if (g_records.empty()) return false;
    g_jd0 = g_records[0];
    g_jd1 = g_records[g_records.size() - kCoeffs + 1];
    return true;
}

namespace mdc::planets
{

Vector3 KeplerIcrf(int, double)
{
    return Vector3{0, 0, 0}; // not needed: the raw records are positions, not differences
}

bool BarycentricState(int index, double tdbJd, double segmentJd, Vector3& pos, Vector3& vel)
{
    if (index >= kDe441SeriesCount || !(segmentJd >= g_jd0 && segmentJd <= g_jd1)) return false; // Chiron is not in DE441
    const auto r = static_cast<size_t>(std::fmin((segmentJd - g_jd0) / 32.0, g_records.size() / kCoeffs - 1));
    const double* c = &g_records[r * kCoeffs];
    const int first = kLayout[index][0], n = kLayout[index][1], nsub = kLayout[index][2];
    const double span = 32.0 / nsub;
    const int k = std::min(static_cast<int>((segmentJd - c[0]) / span), nsub - 1);
    const double x = 2.0 * (tdbJd - c[0] - k * span) / span - 1.0;
    std::array<double, 3> p{}, v{};
    for (int comp = 0; comp < 3; ++comp)
    {
        const double* a = c + (first - 1) + k * 3 * n + comp * n;
        double t0 = 1.0, t1 = x, u0 = 1.0, u1 = 2.0 * x;
        double f = a[0] + a[1] * x, df = a[1];
        for (int m = 2; m < n; ++m)
        {
            const double t2 = 2.0 * x * t1 - t0, u2 = 2.0 * x * u1 - u0;
            f += a[m] * t2;
            df += a[m] * m * u1;
            t0 = t1;
            t1 = t2;
            u0 = u1;
            u1 = u2;
        }
        p[comp] = f / kAuKm;
        v[comp] = df * (2.0 / span) / kAuKm;
    }
    pos = Vector3{p[0], p[1], p[2]};
    vel = Vector3{v[0], v[1], v[2]};
    return true;
}

bool BarycentricOn(int index, double tdbJd, double segmentJd, Vector3& out)
{
    Vector3 vel;
    return BarycentricState(index, tdbJd, segmentJd, out, vel);
}

bool Barycentric(int index, double tdbJd, Vector3& out)
{
    return BarycentricOn(index, tdbJd, tdbJd, out);
}

} // namespace mdc::planets
