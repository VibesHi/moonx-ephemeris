// Check the Moon's geocentric longitude and latitude against JPL DE441 by era.
// tests/gen_de441_moon.sh samples geometric ICRF vectors from JPL Horizons for
// tests/goldens/de441_moon.h. At each TT epoch, the test rotates the vector to the true
// ecliptic and equinox of date (docs/conventions.md).
//
// EclipticGeoMoon(tt) returns an apparent direction including light time and aberration.
// The differences therefore include the offset between apparent and geometric directions.
// The range is geometric at reception and is not tested here. The full-interval comparison
// in docs/accuracy.md uses an apparent direction as its reference.
//
// Each band limits the RMS and maximum absolute differences in arcseconds and may only tighten.
// The test scales longitude differences by the cosine of the DE441 latitude.
#include "testing.h"
#include "goldens/de441_moon.h"
#include "../src/math/frames.h"
#include "../src/math/nutation.h"
#include "../src/moon/lunar_series.h"

#include <cmath>
#include <iterator>

namespace {

struct Band {
    const de441_moon::Row* rows;
    std::size_t count;
    double firstYear, endYear; // [first, end)
    double lonRms, lonWorst, latRms, latWorst; // arcsec
};

} // namespace

TEST_CASE("moon_matches_de441_by_era", "[moon][jpl]") {
    using de441_moon::kDomain;
    using de441_moon::kModern;
    using de441_moon::kWide;
    const Band bands[] = {
        {kDomain, std::size(kDomain), -2000, -1500, 2.5, 7.0, 4.4, 8.1},
        {kDomain, std::size(kDomain), -1500, -1000, 2.1, 5.4, 2.1, 4.2},
        {kDomain, std::size(kDomain), -1000, -500, 1.55, 4.6, 1.1, 2.25},
        {kDomain, std::size(kDomain), -500, 0, 1.6, 4.5, 0.71, 1.6},
        {kDomain, std::size(kDomain), 0, 500, 1.27, 4.95, 0.55, 1.2},
        {kDomain, std::size(kDomain), 500, 1000, 1.21, 2.8, 0.47, 1.37},
        {kDomain, std::size(kDomain), 1000, 1500, 1.78, 4.3, 0.375, 0.86},
        {kDomain, std::size(kDomain), 1500, 2000, 1.26, 3.05, 0.375, 1.28},
        {kDomain, std::size(kDomain), 2000, 2500, 1.37, 3.55, 0.375, 1.05},
        {kDomain, std::size(kDomain), 2500, 3000, 1.1, 3.55, 0.245, 0.7},
        {kWide, std::size(kWide), 1700, 1800, 1.0, 2.6, 0.39, 1.05},
        {kWide, std::size(kWide), 1900, 2100, 1.17, 3.25, 0.38, 0.95},
        {kWide, std::size(kWide), 2200, 2300, 1.4, 3.35, 0.34, 0.85},
        {kModern, std::size(kModern), 2020, 2030, 1.32, 4.1, 0.32, 1.06},
    };
    for (const Band& b : bands) {
        double lonSq = 0, lonWorst = 0, latSq = 0, latWorst = 0;
        long n = 0;
        for (std::size_t i = 0; i < b.count; ++i) {
            const de441_moon::Row& r = b.rows[i];
            const double year = 2000.0 + (r.jdTt - 2451545.0) / 365.25;
            if (year < b.firstYear || year >= b.endYear) continue;
            const double tt = r.jdTt - 2451545.0;
            mdc::Vector3 q;
            q.x = r.x;
            q.y = r.y;
            q.z = r.z;
            const mdc::Vector3 eqd =
                mdc::Nutate(mdc::Precess(q, tt, mdc::PrecessDir::From2000), tt, mdc::PrecessDir::From2000);
            const mdc::EclipticCoords jpl = mdc::EquatorialToEcliptic(eqd, mdc::EarthTiltAt(tt).tobl);
            const mdc::MoonEcliptic ours = mdc::EclipticGeoMoon(tt);
            const double dLon = std::remainder(ours.lonDeg - jpl.elon, 360.0) * 3600.0 * std::cos(jpl.elat * M_PI / 180.0);
            const double dLat = (ours.latDeg - jpl.elat) * 3600.0;
            lonSq += dLon * dLon;
            lonWorst = std::fmax(lonWorst, std::fabs(dLon));
            latSq += dLat * dLat;
            latWorst = std::fmax(latWorst, std::fabs(dLat));
            ++n;
        }
        const double lonRms = std::sqrt(lonSq / n), latRms = std::sqrt(latSq / n);
        WARN(Str("years %5.0f..%-5.0f n %4ld  longitude %.3f/%.3f\"  latitude %.3f/%.3f\"", b.firstYear, b.endYear, n,
                 lonRms, lonWorst, latRms, latWorst));
        CHECK(n > 50);
        CHECK(lonRms <= b.lonRms);
        CHECK(lonWorst <= b.lonWorst);
        CHECK(latRms <= b.latRms);
        CHECK(latWorst <= b.latWorst);
    }
}
