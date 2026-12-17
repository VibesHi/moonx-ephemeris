// Geocentric apparent directions before nutation. TT is in days from J2000.
// The Python driver owns the contiguous arrays passed to these routines.
#include "math/utils.h"
#include "moon/lunar_series.h"
#include <sofa.h>
#include <array>
#include <cmath>
#include <thread>

namespace
{
constexpr double arcsec = 648000.0 / 3.14159265358979323846;
constexpr double lightSpeed = 299792.458 * 86400; // km/day
constexpr double au = 149597870.7;                // km
constexpr double share = 1.0 / 82.3005682214972154;
using Vec = std::array<double, 3>;

Vec operator+(Vec a, Vec b)
{
    for (int i = 0; i < 3; ++i) a[i] += b[i];
    return a;
}

Vec operator-(Vec a, Vec b)
{
    for (int i = 0; i < 3; ++i) a[i] -= b[i];
    return a;
}

Vec operator*(Vec a, double k)
{
    for (double& x : a) x *= k;
    return a;
}

double length(Vec a)
{
    return std::sqrt(iauPdp(a.data(), a.data()));
}

// DE441 header.441 GROUP 1050. Evaluate a position and optionally its derivative
// by advancing the Chebyshev polynomials together. Retain the small light-time
// offset by evaluating in days from J2000 throughout the lunar calculation.
template<int first, int count, int span>
Vec position(const double* records, double t, Vec* velocity = nullptr)
{
    double u = t - (records[0] - 2451545.0);
    const int record = int(u / 32);
    u -= record * 32;
    const int part = int(u / span);
    const double* coefficients = records + record * 1018 + first - 1 + part * 3 * count;
    const double x = (u - part * span) * 2.0 / span - 1;
    double a = 1, b = x, da = 0, db = 1;
    Vec p{}, v{};
    for (int i = 0; i < 3; ++i)
    {
        p[i] = coefficients[i * count] + x * coefficients[i * count + 1];
        v[i] = coefficients[i * count + 1];
    }
    for (int h = 2; h < count; ++h)
    {
        const double z = 2 * x * b - a, dz = 2 * (b + x * db) - da;
        for (int i = 0; i < 3; ++i)
        {
            p[i] += z * coefficients[i * count + h];
            if (velocity) v[i] += dz * coefficients[i * count + h];
        }
        a = b;
        b = z;
        da = db;
        db = dz;
    }
    if (velocity) *velocity = v * (2.0 / span);
    return p;
}

void apparent(double tt, double* unit, double* velocity, double sunAu, double* out)
{
    double proper[3], matrix[3][3], ecliptic[3];
    iauAb(unit, velocity, sunAu, std::sqrt(1 - iauPdp(velocity, velocity)), proper);
    iauEcm06(2451545.0, tt, matrix);
    iauRxp(matrix, proper, ecliptic);
    iauC2s(ecliptic, out, out + 1);
}

Vec lunarTarget(const double* records, double tt)
{
    const double t = tt + iauDtdb(2451545.0, tt, 0, 0, 0, 0) / 86400;
    const auto moon = position<441, 13, 4>;
    const auto emb = position<231, 13, 16>;
    Vec vm, vb;
    const Vec geo = moon(records, t, &vm);
    const Vec earth = emb(records, t, &vb) - geo * share;
    Vec velocity = (vb - vm * share) * (1.0 / lightSpeed);
    const double sunAu = length(position<753, 11, 16>(records, t) - earth) / au;
    Vec m = geo;
    for (int i = 0; i < 3; ++i)
    {
        const double emission = t - length(m) / lightSpeed;
        m = (emb(records, emission, nullptr) - earth) + moon(records, emission, nullptr) * (1 - share);
    }
    Vec unit = m * (1.0 / length(m));
    double angles[2];
    apparent(tt, unit.data(), velocity.data(), sunAu, angles);
    return {iauAnp(angles[0]) * arcsec, angles[1] * arcsec, length(geo)};
}

template<class Function>
void parallel(Function work)
{
    std::thread a(work, 0), b(work, 1);
    work(2);
    a.join();
    b.join();
}
} // namespace

extern "C" void epochs(int n, const double* tt, double* tdbMinusTt)
{
    for (int i = 0; i < n; ++i)
        tdbMinusTt[i] = iauDtdb(2451545.0, tt[i], 0, 0, 0, 0);
}

extern "C" void solar(int n, const double* tt, double* geo, double* retarded, double* velocity, double* out)
{
    for (int i = 0; i < n; ++i, geo += 3, retarded += 3, velocity += 3, out += 3)
    {
        double unit[3];
        iauSxp(1 / iauPm(retarded), retarded, unit);
        out[2] = iauPm(geo);
        apparent(tt[i], unit, velocity, out[2], out);
    }
}

extern "C" void lunar(int n, const double* tt, const double* records, double* out, bool residual)
{
    parallel([&](int worker) {
        for (int i = worker * n / 3; i < (worker + 1) * n / 3; ++i)
        {
            Vec v = lunarTarget(records, tt[i]);
            if (residual)
            {
                const double t = tt[i] / 36525.0;
                const auto base = mdc::CalcLunarSeries(t, mdc::LunarArgumentCorrection(t));
                v[0] = std::remainder(v[0] - base.lonRad * arcsec, 1296000.0);
                v[1] -= base.latRad * arcsec;
                v[2] -= base.distAu * mdc::kKmPerAu;
            }
            for (int j = 0; j < 3; ++j) out[i * 3 + j] = v[j];
        }
    });
}

extern "C" void rotation(int n, const double* tt, double* out)
{
    // UT1 cancels from GAST - ERA. Hold it fixed while varying TT.
    parallel([&](int worker) {
        for (int i = worker * n / 3; i < (worker + 1) * n / 3; ++i)
        {
            double rb[3][3], rp[3][3], bp[3][3], rn[3][3], matrix[3][3], mean;
            double* row = out + 4 * i;
            row[0] = tt[i];
            iauPn06a(2451545.0, tt[i], row + 1, row + 2, &mean, rb, rp, bp, rn, matrix);
            row[3] = iauAnpm(iauGst06(2451545.0, 0, 2451545.0, tt[i], matrix) - iauEra00(2451545.0, 0));
        }
    });
}

// One complex correlation per century and frequency, or subtract the fitted
// quadratic envelopes. Each worker owns disjoint centuries in both passes.
// Each frequency has 50 pairs of three-coordinate sums on output, or two
// triples of three-coordinate coefficients (cosine, sine) on subtraction.
extern "C" void project(double* y, int count, const double* frequencies, double* rows, bool subtract)
{
    constexpr int days = 50 * 36525;
    parallel([&](int worker) {
        for (int j = 0; j < count; ++j)
        {
            const double w = frequencies[j] * (2 * 3.14159265358979323846) / 36525;
            const double ca = std::cos(w), sa = std::sin(w);
            for (int k = worker; k < 50; k += 3)
            {
                const double angle = (k * 36525 + .5 - days * .5) * w;
                double c = std::cos(angle), s = std::sin(angle);
                Vec cosine{}, sine{};
                double* row = rows + j * (subtract ? 18 : 300);
                for (int i = k * 36525; i < (k + 1) * 36525; ++i)
                {
                    if (subtract)
                    {
                        const double x = (i + .5) * (2.0 / days) - 1;
                        for (int d = 0; d < 3; ++d)
                            y[3 * i + d] -= c * (row[d] + x * (row[3+d] + x * row[6+d])) +
                                            s * (row[9+d] + x * (row[12+d] + x * row[15+d]));
                    }
                    else
                    {
                        for (int d = 0; d < 3; ++d)
                        {
                            cosine[d] += c * y[3 * i + d];
                            sine[d] += s * y[3 * i + d];
                        }
                    }
                    const double next = c * ca - s * sa;
                    s = s * ca + c * sa;
                    c = next;
                }
                if (!subtract)
                    for (int d = 0; d < 3; ++d)
                    {
                        row[6 * k + d] = cosine[d];
                        row[6 * k + 3 + d] = sine[d];
                    }
            }
        }
    });
}
