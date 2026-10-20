// The core Moon against JPL DE441 (_analysis/16 section 21): EclipticGeoMoon, DE441 offsets included, at
// DE441's own epochs (tests/goldens/de441_moon.h, written by tests/gen_de441_moon.sh). DE441's geocentric
// positions are carried into the library's own frame of date (precession, nutation, true obliquity), so
// the comparison is of the Moon alone, at the same Terrestrial Time; longitude is scaled by cos(latitude).
// The library's Moon is geometric (no light time), as DE441's vectors are.
// Measured 2026-10-20, longitude / latitude RMS and worst, arcsec, now and with zero offsets (the published
// series), same rows:
//   years          longitude now    latitude now    longitude before      latitude before
//   -2000..-1500   2.273  6.296     3.977 7.309     3089.24 4289.23       152.87 298.65
//   -1500..-1000   1.869  4.878     1.885 3.764     2237.59 3170.79       112.17 216.53
//   -1000..-500    1.394  4.150     0.976 2.011     1560.79 2203.48        77.93 141.36
//    -500..0       1.425  4.027     0.641 1.412     1018.65 1433.03        50.65  94.05
//       0..500     1.142  4.469     0.496 1.081      603.11  888.75        29.40  59.65
//     500..1000    1.090  2.508     0.426 1.233      307.09  481.77        14.08  32.99
//    1000..1500    1.604  3.892     0.337 0.776      115.23  212.76         4.65  14.26
//    1500..2000    1.138  2.749     0.337 1.155       21.18   53.10         0.61   2.25
//    2000..2500    1.235  3.214     0.336 0.943       14.68   38.76         2.18   6.00
//    2500..3000    0.988  3.208     0.221 0.625       89.66  157.93         8.72  19.98
//    1700..1800    0.896  2.359     0.354 0.946       12.62   17.91         0.33   0.94
//    1900..2100    1.058  2.946     0.345 0.860        1.08    3.53         0.41   1.15
//    2200..2300    1.262  3.036     0.305 0.761        7.27   12.68         1.63   3.10
//    2020..2030    1.190  3.708     0.291 0.955        1.29    3.82         0.35   1.08
// About 0.85" of the modern longitude is a near-constant offset of the series that offsets the
// light time this library does not apply (_analysis/11 section 4); the latitude left at -2000 is the
// frame's (a 5.5" tilt of the ecliptic of date, _analysis/16 section 21). Bands: these, rounded up;
// they may only tighten.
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
