// Fits lunar argument offsets and a quadratic eccentricity term to geocentric Moon positions
// from JPL DE441. Prints C++ coefficients for kArgumentFix and kEccentricityFixT2 in
// src/moon/lunar_series.cpp and a per-era report.
// Built and run only by tests/gen_de441_moon.sh, which pins the inputs' checksums.
//
// Inputs (argv): three JPL Horizons vector tables of the geocentric Moon, DE441, ICRF, TT, km — the
// modern, wide and domain files of tests/gen_de441_node.sh. Each DE441 position is carried into the
// library's own frame of date (precession, nutation, true obliquity: src/math) and compared with
// EclipticGeoMoon(tt, offsets), longitude times cos(latitude) and latitude, arcseconds.
//
// The model: offsets to the series' mean arguments l0, l, F and D, each c1 T + c2 T^2 + c3 T^3 + c4 T^4
// arcseconds (T in Julian centuries of TT), and c T^2 added to the eccentricity factor of the Sun's
// anomaly, which the series has only as a linear term. Gauss-Newton from zero offsets on the domain
// file alone (uniform in time over -2000...+2997); the other two files are reported, not fitted.
#include "../src/math/frames.h"
#include "../src/math/nutation.h"
#include "../src/moon/lunar_series.h"

#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

namespace {

constexpr double kArcsecPerRad = 206264.80624709636;
constexpr double kKmPerAu = 149597870.700;
constexpr int kArgs = 4, kPowers = 4, kParams = kArgs * kPowers + 1;

struct Epoch {
    double tt, lonDeg, latDeg, distKm;
    int file; // 0 modern, 1 wide, 2 domain
};

std::vector<Epoch> Load(const char* path, int file) {
    std::vector<Epoch> out;
    FILE* f = std::fopen(path, "r");
    if (!f) return out;
    char line[512];
    bool in = false;
    while (std::fgets(line, sizeof line, f)) {
        if (!std::strncmp(line, "$$SOE", 5)) { in = true; continue; }
        if (!std::strncmp(line, "$$EOE", 5)) break;
        double jd, r[3];
        char cal[64];
        if (!in || std::sscanf(line, " %lf, %63[^,], %lf, %lf, %lf", &jd, cal, &r[0], &r[1], &r[2]) != 5) continue;
        const double tt = jd - 2451545.0;
        mdc::Vector3 q;
        q.x = r[0];
        q.y = r[1];
        q.z = r[2];
        const mdc::Vector3 eqd = mdc::Nutate(mdc::Precess(q, tt, mdc::PrecessDir::From2000), tt, mdc::PrecessDir::From2000);
        const mdc::EclipticCoords e = mdc::EquatorialToEcliptic(eqd, mdc::EarthTiltAt(tt).tobl);
        out.push_back({tt, e.elon, e.elat, std::sqrt(r[0] * r[0] + r[1] * r[1] + r[2] * r[2]), file});
    }
    std::fclose(f);
    return out;
}

mdc::LunarArgumentOffsets Offsets(const std::array<double, kParams>& p, double T) {
    double o[kArgs];
    for (int a = 0; a < kArgs; ++a) {
        const double* c = &p[a * kPowers];
        o[a] = T * (c[0] + T * (c[1] + T * (c[2] + T * c[3]))) / kArcsecPerRad;
    }
    return {o[0], o[1], o[2], o[3], p[kParams - 1] * T * T};
}

void Residual(const Epoch& e, const std::array<double, kParams>& p, double& dLon, double& dLat, double& dDist) {
    const mdc::MoonEcliptic m = mdc::EclipticGeoMoon(e.tt, Offsets(p, e.tt / 36525.0));
    dLon = std::remainder(m.lonDeg - e.lonDeg, 360.0) * 3600.0 * std::cos(e.latDeg * M_PI / 180.0);
    dLat = (m.latDeg - e.latDeg) * 3600.0;
    dDist = m.distAu * kKmPerAu - e.distKm;
}

void Report(const std::vector<Epoch>& all, const std::array<double, kParams>& p, const char* label) {
    struct Era { double first, end; int file; };
    const Era eras[] = {{-2000, -1500, 2}, {-1500, -1000, 2}, {-1000, -500, 2}, {-500, 0, 2}, {0, 500, 2},
                        {500, 1000, 2},    {1000, 1500, 2},   {1500, 2000, 2},  {2000, 2500, 2}, {2500, 3000, 2},
                        {1700, 1800, 1},   {1900, 2000, 1},   {2000, 2100, 1},  {2200, 2300, 1}, {2020, 2030, 0}};
    std::printf("%s (longitude x cos(latitude) and latitude, arcsec; distance, km)\n", label);
    for (const Era& era : eras) {
        double sl = 0, sb = 0, sd = 0, wl = 0, wb = 0, ml = 0;
        long n = 0;
        for (const Epoch& e : all) {
            const double year = 2000.0 + e.tt / 365.25;
            if (e.file != era.file || year < era.first || year >= era.end) continue;
            double dl, db, dd;
            Residual(e, p, dl, db, dd);
            ml += dl;
            sl += dl * dl;
            sb += db * db;
            sd += dd * dd;
            wl = std::fmax(wl, std::fabs(dl));
            wb = std::fmax(wb, std::fabs(db));
            ++n;
        }
        std::printf("  %s %5.0f..%-5.0f n %5ld  lon mean %+8.3f RMS %9.3f worst %9.3f  lat RMS %8.3f worst %8.3f  dist RMS %6.1f\n",
                    era.file == 2 ? "domain" : era.file == 1 ? "wide  " : "modern", era.first, era.end, n, ml / n,
                    std::sqrt(sl / n), wl, std::sqrt(sb / n), wb, std::sqrt(sd / n));
    }
}

// Gaussian elimination with partial pivoting; the normal equations here are 17 x 17.
std::array<double, kParams> Solve(std::array<std::array<double, kParams>, kParams> a, std::array<double, kParams> b) {
    for (int i = 0; i < kParams; ++i) {
        int pivot = i;
        for (int r = i + 1; r < kParams; ++r)
            if (std::fabs(a[r][i]) > std::fabs(a[pivot][i])) pivot = r;
        std::swap(a[i], a[pivot]);
        std::swap(b[i], b[pivot]);
        for (int r = i + 1; r < kParams; ++r) {
            const double f = a[r][i] / a[i][i];
            for (int c = i; c < kParams; ++c) a[r][c] -= f * a[i][c];
            b[r] -= f * b[i];
        }
    }
    std::array<double, kParams> x{};
    for (int i = kParams - 1; i >= 0; --i) {
        double s = b[i];
        for (int c = i + 1; c < kParams; ++c) s -= a[i][c] * x[c];
        x[i] = s / a[i][i];
    }
    return x;
}

} // namespace

int main(int argc, char** argv) {
    if (argc != 4) {
        std::fprintf(stderr, "usage: %s modern.txt wide.txt domain.txt\n", argv[0]);
        return 2;
    }
    std::vector<Epoch> all;
    for (int i = 0; i < 3; ++i) {
        const std::vector<Epoch> one = Load(argv[i + 1], i);
        if (one.empty()) {
            std::fprintf(stderr, "no epochs read from %s\n", argv[i + 1]);
            return 1;
        }
        all.insert(all.end(), one.begin(), one.end());
    }

    std::array<double, kParams> p{};
    Report(all, p, "BEFORE: the Improved Lunar Ephemeris as published");
    // A probe step per parameter that moves the argument by ~0.1" at the domain's far edge (T = -40).
    std::array<double, kParams> step{};
    for (int k = 0; k < kParams - 1; ++k) step[k] = 0.1 / std::pow(40.0, k % kPowers + 1);
    step[kParams - 1] = 1e-6 / 1600.0;
    for (int iteration = 0; iteration < 5; ++iteration) {
        std::array<std::array<double, kParams>, kParams> normal{};
        std::array<double, kParams> rhs{};
        for (const Epoch& e : all) {
            if (e.file != 2) continue;
            double l0, b0, d0;
            Residual(e, p, l0, b0, d0);
            std::array<double, kParams> jl{}, jb{};
            for (int k = 0; k < kParams; ++k) {
                std::array<double, kParams> q = p;
                q[k] += step[k];
                double l1, b1, d1;
                Residual(e, q, l1, b1, d1);
                jl[k] = (l1 - l0) / step[k];
                jb[k] = (b1 - b0) / step[k];
            }
            for (int i = 0; i < kParams; ++i) {
                rhs[i] -= jl[i] * l0 + jb[i] * b0;
                for (int j = 0; j < kParams; ++j) normal[i][j] += jl[i] * jl[j] + jb[i] * jb[j];
            }
        }
        const std::array<double, kParams> dx = Solve(normal, rhs);
        double largest = 0; // the step's effect at T = -40, arcsec
        for (int k = 0; k < kParams; ++k) {
            p[k] += dx[k];
            largest = std::fmax(largest, std::fabs(dx[k]) * (k < kParams - 1 ? std::pow(40.0, k % kPowers + 1) : 1600.0 * kArcsecPerRad));
        }
        std::printf("iteration %d: largest change at T = -40: %.3e\"\n", iteration, largest);
    }

    std::printf("\n// arcseconds; columns T, T^2, T^3, T^4\n");
    const char* names[kArgs] = {"l0", "l", "F", "D"};
    for (int a = 0; a < kArgs; ++a)
        std::printf("    {%.12e, %.12e, %.12e, %.12e}, // %s\n", p[a * kPowers], p[a * kPowers + 1], p[a * kPowers + 2],
                    p[a * kPowers + 3], names[a]);
    std::printf("constexpr double kEccentricityFixT2 = %.12e;\n\n", p[kParams - 1]);
    Report(all, p, "AFTER");
    return 0;
}
