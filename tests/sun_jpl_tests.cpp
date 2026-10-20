// The core Earth — and so the core Sun, its negation — against JPL DE441 (_analysis/16 section 19).
// The heliocentric Earth of src/sun/solar_series.cpp, latitude correction included, at DE441's own
// epochs (tests/goldens/de441_earth.h, written by tests/gen_de441_earth.py). Compared in EQJ at the
// same Terrestrial Time, so no precession, nutation or Delta-T enters (TDB - TT is at most 1.7 ms,
// 50 m of the Earth's motion, far below every band here).
//   latitude:  in the series' own ecliptic (VSOP87's dynamical ecliptic of J2000), the quantity the
//              correction targets;
//   direction: the whole angle between the two vectors, longitude included. Far from J2000 it is the
//              truncated series' LONGITUDE error, untouched by the correction and documented per
//              era since 2026-09-03 (_analysis/11 section 7).
// Measured 2026-10-20 (RMS / worst, arcsec):
//   years          latitude      direction      latitude before the correction, same rows
//   -2000..-1000   0.505 1.167   33.52 77.18    182.35 362.71
//   -1000..0       0.381 0.930   16.64 34.30     95.43 207.45
//       0..1000    0.279 0.779    5.44 15.64     37.72  95.45
//    1000..1500    0.235 0.630    1.74  4.77     10.82  26.81
//    1500..2500    0.204 0.678    0.69  2.30      1.98   8.14
//    2500..3003    0.242 0.717    1.86  3.87     10.48  26.47
//    2020..2030    0.186 0.527    0.66  1.86      0.48   1.12
// The bands are those, rounded up; they may only tighten.
#include "testing.h"
#include "goldens/de441_earth.h"
#include "../src/sun/solar_series.h"

#include <cmath>

namespace {

constexpr double kArcsecPerRad = 206264.80624709636;

// The series' ecliptic pole in EQJ: the third column of VsopRotate (src/sun/solar_series.cpp). That
// matrix is orthogonal to ~1e-13, so this is the frame's pole to far better than the bands.
constexpr double kPole[3] = {-0.000000190919, -0.397776982902, 0.917482137087};

double Latitude(double x, double y, double z) {
    return std::asin((x * kPole[0] + y * kPole[1] + z * kPole[2]) / std::sqrt(x * x + y * y + z * z));
}

struct Band {
    double firstYear, endYear; // [first, end)
    double latRms, latWorst, dirRms, dirWorst; // arcsec
};

} // namespace

TEST_CASE("sun_earth_matches_de441_by_era", "[sun][jpl]") {
    const Band bands[] = {
        {-2000, -1000, 0.55, 1.25, 36, 82}, {-1000, 0, 0.42, 1.0, 18, 37}, {0, 1000, 0.31, 0.85, 6, 17},
        {1000, 1500, 0.26, 0.7, 1.9, 5.2},  {1500, 2500, 0.23, 0.75, 0.75, 2.5}, {2500, 3003, 0.27, 0.8, 2.0, 4.2},
        {2020, 2030, 0.21, 0.58, 0.72, 2.0},
    };
    for (const Band& b : bands) {
        double latSq = 0, latWorst = 0, dirSq = 0, dirWorst = 0;
        long n = 0;
        for (const de441_earth::Row& r : de441_earth::kRows) {
            const double year = 2000.0 + (r.jdTdb - 2451545.0) / 365.25;
            if (year < b.firstYear || year >= b.endYear) continue;
            const mdc::Vector3 e = mdc::EarthHeliocentricEqj(r.jdTdb - 2451545.0);
            const double dLat = (Latitude(e.x, e.y, e.z) - Latitude(r.x, r.y, r.z)) * kArcsecPerRad;
            const double cross[3] = {e.y * r.z - e.z * r.y, e.z * r.x - e.x * r.z, e.x * r.y - e.y * r.x};
            const double dot = e.x * r.x + e.y * r.y + e.z * r.z;
            const double dDir =
                std::atan2(std::sqrt(cross[0] * cross[0] + cross[1] * cross[1] + cross[2] * cross[2]), dot) *
                kArcsecPerRad;
            latSq += dLat * dLat;
            latWorst = std::fmax(latWorst, std::fabs(dLat));
            dirSq += dDir * dDir;
            dirWorst = std::fmax(dirWorst, dDir);
            ++n;
        }
        const double latRms = std::sqrt(latSq / n), dirRms = std::sqrt(dirSq / n);
        WARN(Str("years %5.0f..%-5.0f n %4ld  latitude RMS %.3f\" worst %.3f\"  direction RMS %.3f\" worst %.3f\"",
                 b.firstYear, b.endYear, n, latRms, latWorst, dirRms, dirWorst));
        CHECK(n > 100);
        CHECK(latRms <= b.latRms);
        CHECK(latWorst <= b.latWorst);
        CHECK(dirRms <= b.dirRms);
        CHECK(dirWorst <= b.dirWorst);
    }
}
