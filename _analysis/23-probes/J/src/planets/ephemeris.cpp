#include "ephemeris.h"
#include "../math/frames.h"
#include "planet_data.h"

#include <array>
#include <cmath>
#include <cstdint>

namespace mdc::planets
{

namespace
{

constexpr double kPi = 3.14159265358979323846;

Vector3 Vec(double x, double y, double z)
{
    Vector3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}
constexpr double kDegToRad = kPi / 180.0;

// Standish Table 2a: a (au), e, I, L, long. perihelion, long. node (deg), then their rates per
// Julian century. Rows in series order: Mercury, Venus, Earth-Moon barycentre, Mars.
constexpr std::array<std::array<double, 12>, 4> kTable2a = {{
    {{0.38709843, 0.20563661, 7.00559432, 252.25166724, 77.45771895, 48.33961819, 0.00000000, 0.00002123,
      -0.00590158, 149472.67486623, 0.15940013, -0.12214182}},
    {{0.72332102, 0.00676399, 3.39777545, 181.97970850, 131.76755713, 76.67261496, -0.00000026, -0.00005107,
      0.00043494, 58517.81560260, 0.05679648, -0.27274174}},
    {{1.00000018, 0.01673163, -0.00054346, 100.46691572, 102.93005885, -5.11260389, -0.00000003, -0.00003661,
      -0.01337178, 35999.37306329, 0.31795260, -0.24123856}},
    {{1.52371243, 0.09336511, 1.85181869, -4.56813164, -23.91744784, 49.71320984, 0.00000097, 0.00009149,
      -0.00724757, 19140.29934243, 0.45223625, -0.26852431}},
}};
constexpr double kJplEpsilonDeg = 23.43928;
// Newton steps on Kepler's equation: the same fixed count as kepler.py, past convergence (5 reach
// rounding for e < 0.21), so the two evaluate the same sequence of operations.
constexpr int kKeplerSteps = 8;

// Reads `width` bits at bit offset `bit` of a little-endian 64-bit word stream, sign-extended.
std::int64_t ReadSigned(const std::uint64_t* words, std::uint64_t bit, int width)
{
    const std::uint64_t word = bit >> 6U;
    const auto shift = static_cast<unsigned>(bit & 63U);
    std::uint64_t v = words[word] >> shift;
    if (shift + static_cast<unsigned>(width) > 64U) v |= words[word + 1] << (64U - shift);
    const std::uint64_t mask = (std::uint64_t{1} << static_cast<unsigned>(width)) - 1U;
    v &= mask;
    const std::uint64_t sign = std::uint64_t{1} << static_cast<unsigned>(width - 1);
    return static_cast<std::int64_t>((v ^ sign) - sign);
}

// sum c[k] T_k(x) and its derivative in x, k = 0..n (T and U recurrences: T_k' = k U_{k-1}).
void ChebyshevWithDerivative(const std::array<double, kMaxDegree + 1>& c, int n, double x, double& f, double& df)
{
    double t0 = 1.0, t1 = x, u0 = 1.0, u1 = 2.0 * x;
    f = c[0] + (n >= 1 ? c[1] * x : 0.0);
    df = n >= 1 ? c[1] : 0.0;
    for (int k = 2; k <= n; ++k)
    {
        const double t2 = 2.0 * x * t1 - t0;
        f += c[k] * t2;
        df += c[k] * k * u1;
        const double u2 = 2.0 * x * u1 - u0;
        t0 = t1;
        t1 = t2;
        u0 = u1;
        u1 = u2;
    }
}

// Clenshaw's recurrence for sum c[k] T_k(x), k = 0..n.
double Chebyshev(const std::array<double, kMaxDegree + 1>& c, int n, double x)
{
    double b1 = 0.0, b2 = 0.0;
    for (int k = n; k >= 1; --k)
    {
        const double b0 = 2.0 * x * b1 - b2 + c[k];
        b2 = b1;
        b1 = b0;
    }
    return x * b1 - b2 + c[0];
}

} // namespace

void KeplerIcrfState(int series, double tdbJd, Vector3& pos, Vector3& vel)
{
    const std::array<double, 12>& el = kTable2a[series];
    const double t = (tdbJd - 2451545.0) / 36525.0;
    const double a = el[0] + el[6] * t, e = el[1] + el[7] * t, inc = el[2] + el[8] * t;
    const double mlon = el[3] + el[9] * t, lper = el[4] + el[10] * t, lnode = el[5] + el[11] * t;
    const double omega = (lper - lnode) * kDegToRad;
    double m = std::fmod(mlon - lper + 180.0, 360.0);
    if (m < 0) m += 360.0; // numpy's mod is floored; fmod truncates
    m = (m - 180.0) * kDegToRad;
    double ecc = m + e * std::sin(m);
    for (int i = 0; i < kKeplerSteps; ++i)
        ecc = ecc - (ecc - e * std::sin(ecc) - m) / (1.0 - e * std::cos(ecc));
    const double se = std::sin(ecc), ce = std::cos(ecc), root = std::sqrt(1.0 - e * e);
    const double xp = a * (ce - e), yp = a * root * se;
    // dE/dt = n / (1 - e cos E), n the mean motion: the mean longitude's rate less the perihelion's.
    const double edot = (el[9] - el[10]) * kDegToRad / 36525.0 / (1.0 - e * ce);
    const double vxp = -a * se * edot, vyp = a * root * ce * edot;
    const double co = std::cos(omega), so = std::sin(omega);
    const double cn = std::cos(lnode * kDegToRad), sn = std::sin(lnode * kDegToRad);
    const double ci = std::cos(inc * kDegToRad), si = std::sin(inc * kDegToRad);
    const double m11 = co * cn - so * sn * ci, m12 = -so * cn - co * sn * ci;
    const double m21 = co * sn + so * cn * ci, m22 = -so * sn + co * cn * ci;
    const double m31 = so * si, m32 = co * si;
    const double cj = std::cos(kJplEpsilonDeg * kDegToRad), sj = std::sin(kJplEpsilonDeg * kDegToRad);
    const auto toIcrf = [&](double u, double w)
    {
        const double x = m11 * u + m12 * w, y = m21 * u + m22 * w, z = m31 * u + m32 * w;
        Vector3 r;
        r.x = x;
        r.y = cj * y - sj * z;
        r.z = sj * y + cj * z;
        return r;
    };
    pos = toIcrf(xp, yp);
    vel = toIcrf(vxp, vyp);
}

Vector3 KeplerIcrf(int series, double tdbJd)
{
    Vector3 pos, vel;
    KeplerIcrfState(series, tdbJd, pos, vel);
    return pos;
}

bool Barycentric(int index, double tdbJd, Vector3& out)
{
    return BarycentricOn(index, tdbJd, tdbJd, out);
}

bool BarycentricOn(int index, double tdbJd, double segmentJd, Vector3& out)
{
    const Series& s = SeriesAt(index);
    const double us = (segmentJd - s.jd0) / s.segmentDays;
    if (!(us >= 0.0 && us <= s.segments)) return false;
    const int seg = us >= s.segments ? s.segments - 1 : static_cast<int>(us);
    const double x = 2.0 * ((tdbJd - s.jd0) / s.segmentDays - seg) - 1.0;
    std::uint64_t bit = static_cast<std::uint64_t>(seg) * static_cast<std::uint64_t>(s.strideBits);
    std::array<double, 3> xyz{};
    std::array<double, kMaxDegree + 1> c{};
    for (double& component : xyz)
    {
        for (int k = 0; k <= s.degree; ++k)
        {
            c[k] = static_cast<double>(ReadSigned(s.words, bit, s.widths[k])) * s.quantumAu;
            bit += s.widths[k];
        }
        component = Chebyshev(c, s.degree, x);
    }
    out.x = xyz[0];
    out.y = xyz[1];
    out.z = xyz[2];
    if (s.kepler)
    {
        const Vector3 k = KeplerIcrf(index, tdbJd);
        out.x += k.x;
        out.y += k.y;
        out.z += k.z;
    }
    return true;
}

bool BarycentricState(int index, double tdbJd, double segmentJd, Vector3& pos, Vector3& vel)
{
    const Series& s = SeriesAt(index);
    const double us = (segmentJd - s.jd0) / s.segmentDays;
    if (!(us >= 0.0 && us <= s.segments)) return false;
    const int seg = us >= s.segments ? s.segments - 1 : static_cast<int>(us);
    const double x = 2.0 * ((tdbJd - s.jd0) / s.segmentDays - seg) - 1.0;
    std::uint64_t bit = static_cast<std::uint64_t>(seg) * static_cast<std::uint64_t>(s.strideBits);
    std::array<double, 3> p{}, v{};
    std::array<double, kMaxDegree + 1> c{};
    for (int comp = 0; comp < 3; ++comp)
    {
        for (int k = 0; k <= s.degree; ++k)
        {
            c[k] = static_cast<double>(ReadSigned(s.words, bit, s.widths[k])) * s.quantumAu;
            bit += s.widths[k];
        }
        double f = 0, df = 0;
        ChebyshevWithDerivative(c, s.degree, x, f, df);
        p[comp] = f;
        v[comp] = df * 2.0 / s.segmentDays;
    }
    pos = Vec(p[0], p[1], p[2]);
    vel = Vec(v[0], v[1], v[2]);
    if (s.kepler)
    {
        Vector3 kp, kv;
        KeplerIcrfState(index, tdbJd, kp, kv);
        pos = Vec(pos.x + kp.x, pos.y + kp.y, pos.z + kp.z);
        vel = Vec(vel.x + kv.x, vel.y + kv.y, vel.z + kv.z);
    }
    return true;
}

} // namespace mdc::planets
