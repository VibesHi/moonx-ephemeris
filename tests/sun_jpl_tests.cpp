// The Sun the planets' light deflection uses (src/planets/apparent.h, SunFromEarth: the core's DE441
// Sun fit with the aberration removed) against JPL DE441's geometric Sun, the negated heliocentric
// Earth of tests/goldens/de441_earth.h. Compared in the ICRF at the same time (TDB - TT is at most
// 1.7 ms, 50 m of the Earth's motion). The distance differs by the Sun's own motion during the light
// time, which the fit's retarded distance includes and the geometric position does not.
#include "testing.h"
#include "goldens/de441_earth.h"
#include "../src/planets/apparent.h"

#include <cmath>

namespace {

constexpr double kArcsecPerRad = 206264.80624709636;
constexpr double kKmPerAu = 149597870.7;

struct Band {
    double firstYear, endYear; // [first, end)
    double dirRms, dirWorst;   // arcsec
    double kmRms, kmWorst;     // km
};

} // namespace

TEST_CASE("planets_deflection_sun_matches_de441_by_era", "[planets][jpl]") {
    // Measured (RMS / worst): direction 0.012-0.014" / 0.045", distance 6.2-7.2 km / 27.3 km. The bands
    // are those, rounded up; they may only tighten.
    const Band bands[] = {
        {-2000, -1000, 0.015, 0.05, 7.5, 30}, {-1000, 0, 0.015, 0.05, 7.5, 30},
        {0, 1000, 0.015, 0.05, 7.5, 30},      {1000, 2000, 0.015, 0.05, 7.5, 30},
        {2000, 3000, 0.015, 0.05, 7.5, 30},   {2020, 2030, 0.015, 0.05, 7.5, 30},
    };
    for (const Band& b : bands) {
        double dirSq = 0, dirWorst = 0, kmSq = 0, kmWorst = 0;
        long n = 0;
        for (const de441_earth::Row& r : de441_earth::kRows) {
            const double year = 2000.0 + (r.jdTdb - 2451545.0) / 365.25;
            if (year < b.firstYear || year >= b.endYear) continue;
            mdc::Vector3 s;
            REQUIRE(mdc::planets::SunFromEarth(r.jdTdb - 2451545.0, s));
            const double x = -r.x, y = -r.y, z = -r.z;
            const double cross[3] = {s.y * z - s.z * y, s.z * x - s.x * z, s.x * y - s.y * x};
            const double dDir =
                std::atan2(std::sqrt(cross[0] * cross[0] + cross[1] * cross[1] + cross[2] * cross[2]),
                           s.x * x + s.y * y + s.z * z) *
                kArcsecPerRad;
            const double dKm =
                (std::sqrt(s.x * s.x + s.y * s.y + s.z * s.z) - std::sqrt(x * x + y * y + z * z)) * kKmPerAu;
            dirSq += dDir * dDir;
            dirWorst = std::fmax(dirWorst, dDir);
            kmSq += dKm * dKm;
            kmWorst = std::fmax(kmWorst, std::fabs(dKm));
            ++n;
        }
        const double dirRms = std::sqrt(dirSq / n), kmRms = std::sqrt(kmSq / n);
        WARN(Str("years %5.0f..%-5.0f n %4ld  direction %.4f/%.4f\"  distance %.2f/%.2f km", b.firstYear,
                 b.endYear, n, dirRms, dirWorst, kmRms, kmWorst));
        CHECK(n > 100);
        CHECK(dirRms <= b.dirRms);
        CHECK(dirWorst <= b.dirWorst);
        CHECK(kmRms <= b.kmRms);
        CHECK(kmWorst <= b.kmWorst);
    }
}
