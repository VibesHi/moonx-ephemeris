// The core Earth — and so the core Sun, its negation — against JPL DE441 (_analysis/16 sections
// 19-20). The heliocentric Earth of src/sun/solar_series.cpp, both corrections included, at DE441's own
// epochs (tests/goldens/de441_earth.h, written by tests/gen_de441_earth.py). Compared in EQJ at the
// same Terrestrial Time, so no precession, nutation or Delta-T enters (TDB - TT is at most 1.7 ms,
// 50 m of the Earth's motion, far below every band here).
//   latitude, longitude: in the series' own ecliptic (VSOP87's dynamical ecliptic of J2000), the
//              quantities the corrections target;
//   direction: the whole angle between the two vectors.
// Measured 2026-10-20 (RMS / worst, arcsec), now and with the truncation alone, same rows:
//   years          latitude now   longitude now  direction now  latitude before  longitude before
//   -2000..-1000   0.505 1.167    2.379 5.981    2.432 5.981    182.35 362.71    33.52 77.18
//   -1000..0       0.381 0.930    1.904 4.897    1.942 4.920     95.43 207.45    16.63 34.30
//       0..1000    0.279 0.779    1.179 3.610    1.211 3.614     37.72  95.45     5.43 15.64
//    1000..1500    0.235 0.630    0.731 2.158    0.768 2.162     10.82  26.81     1.72  4.76
//    1500..2500    0.204 0.678    0.624 2.000    0.657 2.000      1.98   8.14     0.66  2.30
//    2500..3003    0.242 0.717    0.875 2.393    0.908 2.416     10.48  26.47     1.85  3.86
//    2020..2030    0.186 0.527    0.635 1.860    0.661 1.861      0.48   1.12     0.63  1.86
// What remains in longitude is planetary periodic terms the truncation lacks (_analysis/16 section 20).
// The bands are those, rounded up; they may only tighten.
#include "testing.h"
#include "goldens/de441_earth.h"
#include "../src/sun/solar_series.h"

#include <cmath>

namespace {

constexpr double kArcsecPerRad = 206264.80624709636;

// The series' ecliptic pole in EQJ: the third column of VsopRotate (src/sun/solar_series.cpp). That
// matrix is orthogonal to ~1e-13, so this is the frame's pole to far better than the bands.
// Its x and y axes are the first two columns, for the longitude.
constexpr double kPole[3] = {-0.000000190919, -0.397776982902, 0.917482137087};
constexpr double kAxisX[3] = {1.0, -0.000000479966, 0.0};
constexpr double kAxisY[3] = {0.000000440360, 0.917482137087, 0.397776982902};

double Latitude(double x, double y, double z) {
    return std::asin((x * kPole[0] + y * kPole[1] + z * kPole[2]) / std::sqrt(x * x + y * y + z * z));
}

double Longitude(double x, double y, double z) {
    return std::atan2(x * kAxisY[0] + y * kAxisY[1] + z * kAxisY[2], x * kAxisX[0] + y * kAxisX[1] + z * kAxisX[2]);
}

struct Band {
    double firstYear, endYear; // [first, end)
    double latRms, latWorst, lonRms, lonWorst, dirRms, dirWorst; // arcsec
};

} // namespace

TEST_CASE("sun_earth_matches_de441_by_era", "[sun][jpl]") {
    const Band bands[] = {
        {-2000, -1000, 0.55, 1.25, 2.6, 6.5, 2.6, 6.5}, {-1000, 0, 0.42, 1.0, 2.1, 5.3, 2.1, 5.3},
        {0, 1000, 0.31, 0.85, 1.3, 3.9, 1.3, 3.9},       {1000, 1500, 0.26, 0.7, 0.8, 2.35, 0.85, 2.35},
        {1500, 2500, 0.23, 0.75, 0.68, 2.2, 0.72, 2.2},  {2500, 3003, 0.27, 0.8, 0.95, 2.6, 1.0, 2.65},
        {2020, 2030, 0.21, 0.58, 0.7, 2.0, 0.72, 2.0},
    };
    for (const Band& b : bands) {
        double latSq = 0, latWorst = 0, lonSq = 0, lonWorst = 0, dirSq = 0, dirWorst = 0;
        long n = 0;
        for (const de441_earth::Row& r : de441_earth::kRows) {
            const double year = 2000.0 + (r.jdTdb - 2451545.0) / 365.25;
            if (year < b.firstYear || year >= b.endYear) continue;
            const mdc::Vector3 e = mdc::EarthHeliocentricEqj(r.jdTdb - 2451545.0);
            const double dLat = (Latitude(e.x, e.y, e.z) - Latitude(r.x, r.y, r.z)) * kArcsecPerRad;
            const double dLon =
                std::remainder(Longitude(e.x, e.y, e.z) - Longitude(r.x, r.y, r.z), 2.0 * M_PI) * kArcsecPerRad;
            const double cross[3] = {e.y * r.z - e.z * r.y, e.z * r.x - e.x * r.z, e.x * r.y - e.y * r.x};
            const double dot = e.x * r.x + e.y * r.y + e.z * r.z;
            const double dDir =
                std::atan2(std::sqrt(cross[0] * cross[0] + cross[1] * cross[1] + cross[2] * cross[2]), dot) *
                kArcsecPerRad;
            latSq += dLat * dLat;
            latWorst = std::fmax(latWorst, std::fabs(dLat));
            lonSq += dLon * dLon;
            lonWorst = std::fmax(lonWorst, std::fabs(dLon));
            dirSq += dDir * dDir;
            dirWorst = std::fmax(dirWorst, dDir);
            ++n;
        }
        const double latRms = std::sqrt(latSq / n), lonRms = std::sqrt(lonSq / n), dirRms = std::sqrt(dirSq / n);
        WARN(Str("years %5.0f..%-5.0f n %4ld  latitude %.3f/%.3f\"  longitude %.3f/%.3f\"  direction %.3f/%.3f\"",
                 b.firstYear, b.endYear, n, latRms, latWorst, lonRms, lonWorst, dirRms, dirWorst));
        CHECK(n > 100);
        CHECK(latRms <= b.latRms);
        CHECK(latWorst <= b.latWorst);
        CHECK(lonRms <= b.lonRms);
        CHECK(lonWorst <= b.lonWorst);
        CHECK(dirRms <= b.dirRms);
        CHECK(dirWorst <= b.dirWorst);
    }
}
