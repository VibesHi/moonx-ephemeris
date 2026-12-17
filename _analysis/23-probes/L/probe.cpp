// Sun position for the planets' light-bending step: today's VSOP87 Earth series (old) versus the
// core's DE441 Sun fit turned back into a geometric vector (new), both against DE441 itself.
// Usage: probe <de441 slice> <step days>. Build against commit bfaba30 (SunOld calls the Earth series
// removed after it), with $MDC_SRCS and SOFA 2023-10-11, as _analysis/23-probes/R/run.sh builds.
// probe_step2.txt is its output with a 2-day step.
#include "math/frames.h"
#include "math/nutation.h"
#include "sun/solar_series.h"
#include <sofa.h>
#include <sofam.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <fcntl.h>
#include <stdexcept>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>

using V = std::array<double, 3>;
constexpr int kWords = 1018;
struct Layout { int first, n, parts; };
constexpr Layout kLayout[] = {{3, 14, 4}, {171, 10, 2}, {231, 13, 2}, {309, 11, 1}, {342, 8, 1}, {366, 7, 1},
                              {387, 6, 1}, {405, 6, 1},  {423, 6, 1},  {441, 13, 8}, {753, 11, 2}};
constexpr double kShare = 1 / (1 + 81.3005682214972154);
constexpr double kC = 173.1446326846693;   // au/day, as src/planets/apparent.cpp
constexpr double kSrs = 1.97412574336e-8;  // au
constexpr double kAuKm = 149597870.7;
constexpr double kRadToArcsec = 206264.80624709636;

const double* gData;
std::size_t gCount;

V State(int block, double jd, V* vel = nullptr)
{
    double i = std::floor((jd - gData[0]) / 32);
    if (i < 0 || i >= gCount) throw std::out_of_range("date");
    const double* r = gData + kWords * std::size_t(i);
    double t = jd - r[0];
    auto [first, n, parts] = kLayout[block];
    const double dt = 32. / parts;
    int part = std::min(int(t / dt), parts - 1);
    const double* a = r + first - 1 + part * 3 * n;
    double x = 2 * (t - part * dt) / dt - 1;
    V v{}, d{};
    for (int axis = 0; axis < 3; ++axis, a += n)
    {
        double b = 0, b2 = 0, e = 0, e2 = 0;
        for (int k = n - 1; k > 0; --k)
        {
            double ne = 2 * (b + x * e) - e2;
            e2 = e;
            e = ne;
            double nb = a[k] + 2 * x * b - b2;
            b2 = b;
            b = nb;
        }
        v[axis] = a[0] + x * b - b2;
        d[axis] = (b + x * e - e2) * 2 / dt;
    }
    for (int k = 0; k < 3; ++k) v[k] /= DAU / 1000, d[k] /= DAU / 1000;
    if (vel) *vel = d;
    return v;
}

V Sub(V a, V b) { return {a[0] - b[0], a[1] - b[1], a[2] - b[2]}; }
V Add(V a, V b) { return {a[0] + b[0], a[1] + b[1], a[2] + b[2]}; }
V Mul(V a, double s) { return {a[0] * s, a[1] * s, a[2] * s}; }
double Dot(V a, V b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
double Norm(V a) { return std::sqrt(Dot(a, a)); }
V Unit(V a) { return Mul(a, 1 / Norm(a)); }
double Angle(V a, V b) { V c; iauPxp(a.data(), b.data(), c.data()); return std::atan2(Norm(c), Dot(a, b)); }

// iauAb with the arguments src/planets/apparent.cpp uses.
V Ab(V p, V vc, double em)
{
    V out;
    iauAb(p.data(), vc.data(), em, std::sqrt(1 - Dot(vc, vc)), out.data());
    return out;
}

double gRb[3][3];  // IAU 2006 frame bias, ICRS -> mean J2000
V Unbias(V v) { V o; iauTrxp(gRb, v.data(), o.data()); return o; }

// NEW: the core's apparent Sun (mean ecliptic of date, retarded range) to the ICRF the way
// apparent.cpp's MoonIcrf takes the Moon there, then aberration removed with the Earth's velocity.
V SunNew(double tt, V vc)
{
    const mdc::SolarSeries s = mdc::SunBeforeNutation(tt);
    const mdc::EarthTilt tilt = mdc::EarthTiltAt(tt);
    mdc::Vector3 ecm{s.radiusAu * std::cos(s.latRad) * std::cos(s.lonRad),
                     s.radiusAu * std::cos(s.latRad) * std::sin(s.lonRad), s.radiusAu * std::sin(s.latRad)};
    const mdc::Vector3 eqj =
        mdc::Rotate(mdc::PrecessionRot(tt, mdc::PrecessDir::Into2000), mdc::EclipticToEquatorial(tilt.mobl, ecm));
    const V app = Unit(Unbias({eqj.x, eqj.y, eqj.z}));
    V u = app;
    for (int k = 0; k < 3; ++k) u = Unit(Add(u, Sub(app, Ab(u, vc, s.radiusAu))));
    return Mul(u, s.radiusAu);
}

V SunOld(double tt)
{
    const mdc::Vector3 e = mdc::EarthHeliocentricEqj(tt);
    return Mul(Unbias({e.x, e.y, e.z}), -1);
}

V Deflect(V p, V body, V earth, V sun)
{
    V q = Unit(Sub(body, sun)), ev = Sub(earth, sun), out;
    const double em = Norm(ev);
    ev = Mul(ev, 1 / em);
    iauLd(1, p.data(), q.data(), ev.data(), em, 6e-6, out.data());
    return out;
}

struct Stat
{
    double sum = 0, max = 0;
    long n = 0;
    void Add(double x) { sum += x * x, max = std::max(max, std::fabs(x)), ++n; }
    double Rms() const { return n ? std::sqrt(sum / n) : 0; }
};

int main(int argc, char** argv)
{
    int fd = open(argv[1], O_RDONLY);
    struct stat st{};
    fstat(fd, &st);
    gData = static_cast<const double*>(mmap(nullptr, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0));
    gCount = st.st_size / (kWords * sizeof(double));
    const double step = argc > 2 ? atof(argv[2]) : 10;
    double rp[3][3], rbp[3][3];
    iauBp06(DJ00, 0, gRb, rp, rbp);

    const char* names[] = {"Mercury", "Venus", "", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune", "Pluto"};
    const int bodies[] = {0, 1, 3, 4, 5, 6, 7, 8};
    // per millennium: Sun direction (") and distance (km) errors, old and new
    Stat dirOld[5], dirNew[5], kmOld[5], kmNew[5];
    Stat bendOld[9], bendNew[9], bendOldNear[9], bendNewNear[9];
    const double jd0 = gData[0] + 1, jd1 = gData[(gCount - 1) * kWords + 1] - 1;
    for (double jd = jd0; jd < jd1; jd += step)
    {
        const double tt = jd - DJ00;
        const double tdb = jd + iauDtdb(jd, 0, 0, 0, 0, 0) / DAYSEC;
        const int m = std::clamp(int(std::floor(tt / 365250.0 + 4.0)), 0, 4);  // (year + 2000) / 1000
        V vm, vb;
        const V moon = State(9, tdb, &vm), emb = State(2, tdb, &vb);
        const V earth = Sub(emb, Mul(moon, kShare)), vel = Sub(vb, Mul(vm, kShare));
        const V sunTrue = Sub(State(10, tdb), earth);  // geometric geocentric Sun
        const V vc = Mul(vel, 1 / kC);
        const V so = SunOld(tt), sn = SunNew(tt, vc);
        dirOld[m].Add(Angle(so, sunTrue) * kRadToArcsec);
        dirNew[m].Add(Angle(sn, sunTrue) * kRadToArcsec);
        kmOld[m].Add((Norm(so) - Norm(sunTrue)) * kAuKm);
        kmNew[m].Add((Norm(sn) - Norm(sunTrue)) * kAuKm);
        for (int b : bodies)
        {
            V body = State(b, tdb);
            for (int k = 0; k < 3; ++k)
            {
                const double tau = Norm(Sub(body, earth)) / kC;
                body = State(b, tdb - tau);
            }
            const V p = Unit(Sub(body, earth));
            const V sunBary = Add(earth, sunTrue);
            const V ref = Deflect(p, body, earth, sunBary);
            const double dOld = Angle(Deflect(p, body, earth, Add(earth, so)), ref) * kRadToArcsec;
            const double dNew = Angle(Deflect(p, body, earth, Add(earth, sn)), ref) * kRadToArcsec;
            bendOld[b].Add(dOld);
            bendNew[b].Add(dNew);
            if (Angle(p, sunTrue) < 5 * DD2R) bendOldNear[b].Add(dOld), bendNewNear[b].Add(dNew);
        }
    }
    printf("Sun position against DE441 (geometric, geocentric), per millennium from -2000\n");
    printf("%-12s %22s %22s %22s %22s\n", "millennium", "old dir RMS/max (\")", "new dir RMS/max (\")",
           "old km RMS/max", "new km RMS/max");
    for (int m = 0; m < 5; ++m)
        printf("%5d..%-5d %10.4f %10.4f  %10.5f %10.5f  %10.1f %10.1f  %10.2f %10.2f\n", -2000 + 1000 * m,
               -1000 + 1000 * m, dirOld[m].Rms(), dirOld[m].max, dirNew[m].Rms(), dirNew[m].max, kmOld[m].Rms(),
               kmOld[m].max, kmNew[m].Rms(), kmNew[m].max);
    printf("\nEffect on the deflected direction of each planet (micro-arcseconds), all epochs / within 5 deg of "
           "the Sun\n");
    printf("%-8s %14s %14s   %8s %14s %14s\n", "body", "old RMS/max", "new RMS/max", "n<5deg", "old max", "new max");
    for (int b : bodies)
        printf("%-8s %7.3f %7.2f %7.4f %7.4f   %8ld %14.2f %14.4f\n", names[b], bendOld[b].Rms() * 1e6,
               bendOld[b].max * 1e6, bendNew[b].Rms() * 1e6, bendNew[b].max * 1e6, bendOldNear[b].n,
               bendOldNear[b].max * 1e6, bendNewNear[b].max * 1e6);
}
