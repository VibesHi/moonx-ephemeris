// PLANETS module (mdc_planets.h) against JPL and NAOJ (_analysis/16 section 22):
//   - the packed series against raw DE441 positions (goldens/de441_planets.h, tools/planets/gen_planets.py);
//   - the apparent places (1962-2026) and astrometric places (the whole domain) against JPL Horizons'
//     (goldens/horizons_planets.h, tests/gen_horizons_planets.py);
//   - stations and retrograde cycles against the same solvers run on exact DE441
//     (goldens/de441_stations.h, tools/planets/gen_stations.cpp with tools/planets/ephemeris_raw.cpp);
//   - right-ascension stations against NAOJ's almanac;
//   - the API contract.
// Bands are the measured values rounded up; they may only tighten.
#include "testing.h"
#include "goldens/de441_planets.h"
#include "goldens/de441_stations.h"
#include "goldens/horizons_chiron.h"
#include "goldens/horizons_planets.h"
#include "goldens/horizons_stations.h"
#include "../src/math/deltat.h"
#include "../src/math/frames.h"
#include "../src/math/nutation.h"
#include "../src/math/nutation2000b.h"
#include "../src/math/utils.h"
#include "../src/mdc_planets.h"
#include "../src/planets/apparent.h"
#include "../src/planets/ephemeris.h"
#include "../src/planets/planet_data.h"

#include <array>
#include <cmath>
#include <limits>

namespace {

constexpr double kArcsecPerRad = 206264.80624709636;
constexpr double kAuKm = 149597870.7;
// The generator's budget (tools/planets/gen_planets.py): 0.5" at each body's minimum geocentric distance,
// tightened for the slow bodies whose stations need it.
constexpr std::array<double, 9> kDminAu = {0.55, 0.26, 0.26, 0.37, 3.9, 7.9, 17.2, 28.7, 28.5};
constexpr std::array<double, 9> kTimingScale = {1.0, 1.0, 1.0, 1.0, 0.25, 0.5, 1.0, 0.33, 1.0};
constexpr std::array<int, 9> kNaif = {1, 2, 0, 4, 5, 6, 7, 8, 9}; // series -> NAIF code (0: not published)

double EngineOfTt(double tt) {
    double ut = tt;
    for (int i = 0; i < 4; ++i)
        ut -= mdc::TerrestrialTimeDays(ut) - tt;
    return ut * 86400.0 + mdc::kEngineEpochToUtSeconds;
}

double TtOf(double t) {
    return mdc::TerrestrialTimeDays((t - mdc::kEngineEpochToUtSeconds) / 86400.0);
}

int SeriesOfNaif(int body) {
    for (int i = 0; i < 9; ++i)
        if (kNaif[i] == body) return i;
    return -1;
}

} // namespace

TEST_CASE("planets_packed_series_reproduce_de441", "[planets]") {
    std::array<double, 9> worst{};
    std::array<int, 9> n{};
    for (const auto& r : de441_planets::kRows) {
        mdc::Vector3 p;
        REQUIRE(mdc::planets::Barycentric(r.series, r.jdTdb, p));
        const double d = std::sqrt((p.x - r.x) * (p.x - r.x) + (p.y - r.y) * (p.y - r.y) + (p.z - r.z) * (p.z - r.z));
        worst[r.series] = std::fmax(worst[r.series], d);
        ++n[r.series];
    }
    for (int i = 0; i < 9; ++i) {
        WARN(Str("series %d: n %d, worst %.3e au = %.3f\" at %.2f au", i, n[i], worst[i],
                 worst[i] / kDminAu[i] * kArcsecPerRad, kDminAu[i]));
        CHECK(n[i] > 100);
        CHECK(worst[i] <= 0.5 / kArcsecPerRad * kDminAu[i] * kTimingScale[i]); // the generator's tolerance
    }
}

TEST_CASE("planets_apparent_places_match_horizons", "[planets]") {
    // 1962-2026, RMS / worst, arcsec. Of the ~0.055" RMS in longitude, 0.03" is this module's data: the
    // rest is Horizons' IAU 1976/1980 frame of date against IAU 2006's with its frame bias (_analysis/16
    // section 22) — a constant equinox offset, and the obliquity constants' 0.043" sin(lon) in latitude. Behind the Sun's
    // disk (elongation < 0.3 deg) Horizons applies no light deflection and this library applies SOFA's (up
    // to 2.3" where SOFA's limiter takes over), so those rows have their own band.
    struct Band {
        int body;
        double lonRms, lonWorst, latRms, latWorst, distRmsKm;
    };
    const Band bands[] = {{1, 0.06, 0.17, 0.035, 0.075, 25},   {2, 0.065, 0.4, 0.035, 0.1, 15},
                          {4, 0.06, 0.17, 0.035, 0.07, 20},    {5, 0.055, 0.12, 0.035, 0.05, 70},
                          {6, 0.055, 0.11, 0.035, 0.055, 170}, {7, 0.065, 0.14, 0.035, 0.065, 700},
                          {8, 0.05, 0.065, 0.035, 0.055, 250}, {9, 0.055, 0.1, 0.035, 0.07, 500}};
    for (const Band& b : bands) {
        double sl = 0, sb = 0, sd = 0, wl = 0, wb = 0, wSun = 0;
        long n = 0, nearSun = 0;
        for (const auto& r : horizons_planets::kApparent) {
            if (r.body != b.body) continue;
            mdc::planets::Apparent a{};
            REQUIRE(mdc::planets::ApparentEcliptic(SeriesOfNaif(b.body), r.jdTt - 2451545.0, a));
            const double dl = std::remainder(a.lonRad - r.aDeg / 180.0 * M_PI, 2 * M_PI) * kArcsecPerRad *
                              std::cos(r.bDeg / 180.0 * M_PI);
            const double db = (a.latRad - r.bDeg / 180.0 * M_PI) * kArcsecPerRad;
            double sunLon = 0, sunKm = 0;
            REQUIRE(mdcSunEcliptic(EngineOfTt(r.jdTt - 2451545.0), &sunLon, &sunKm) == 0);
            const double elong =
                std::acos(std::cos(r.bDeg / 180.0 * M_PI) * std::cos(r.aDeg / 180.0 * M_PI - sunLon)) * 180.0 / M_PI;
            if (elong < 0.3) {
                wSun = std::fmax(wSun, std::fmax(std::fabs(dl), std::fabs(db)));
                ++nearSun;
                continue;
            }
            sl += dl * dl;
            sb += db * db;
            sd += (a.distKm - r.distAu * kAuKm) * (a.distKm - r.distAu * kAuKm);
            wl = std::fmax(wl, std::fabs(dl));
            wb = std::fmax(wb, std::fabs(db));
            ++n;
        }
        const double lonRms = std::sqrt(sl / n), latRms = std::sqrt(sb / n), distRms = std::sqrt(sd / n);
        WARN(Str("body %d: n %ld, lon RMS %.3f\" worst %.3f\", lat RMS %.3f\" worst %.3f\", dist RMS %.1f km; "
                 "behind the Sun's disk %ld, worst %.3f\"",
                 b.body, n, lonRms, wl, latRms, wb, distRms, nearSun, wSun));
        CHECK(n > 200);
        CHECK(lonRms <= b.lonRms);
        CHECK(wl <= b.lonWorst);
        CHECK(latRms <= b.latRms);
        CHECK(wb <= b.latWorst);
        CHECK(distRms <= b.distRmsKm);
        CHECK(wSun <= 2.0);
    }
}

TEST_CASE("planets_astrometric_places_match_horizons", "[planets]") {
    // The whole domain, every 7.7 years, in the ICRF: light time only, so no frame model enters and
    // this is the module's data and light-time chain alone. RMS / worst, arcsec; distance RMS, km. The
    // bands are this subsample's (every 29th row); the full set's figures are in _analysis/16 section
    // 22.4 (planets_horizons_check.cpp).
    struct Band {
        int body;
        double rms, worst, distRmsKm;
    };
    const Band bands[] = {{1, 0.03, 0.15, 20},   {2, 0.04, 0.25, 15},  {4, 0.025, 0.15, 20}, {5, 0.02, 0.1, 65},
                          {6, 0.025, 0.12, 190}, {7, 0.035, 0.13, 700}, {8, 0.01, 0.03, 250}, {9, 0.015, 0.05, 300}};
    for (const Band& b : bands) {
        double s = 0, sd = 0, worst = 0;
        long n = 0;
        for (const auto& r : horizons_planets::kAstrometric) {
            if (r.body != b.body) continue;
            mdc::Vector3 v;
            REQUIRE(mdc::planets::Astrometric(SeriesOfNaif(b.body), r.jdTt - 2451545.0, v));
            const double dist = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
            const double ra = r.aDeg / 180.0 * M_PI, dec = r.bDeg / 180.0 * M_PI;
            const mdc::Vector3 u{std::cos(dec) * std::cos(ra), std::cos(dec) * std::sin(ra), std::sin(dec)};
            const double cx = v.y * u.z - v.z * u.y, cy = v.z * u.x - v.x * u.z, cz = v.x * u.y - v.y * u.x;
            const double sep =
                std::atan2(std::sqrt(cx * cx + cy * cy + cz * cz), v.x * u.x + v.y * u.y + v.z * u.z) * kArcsecPerRad;
            s += sep * sep;
            sd += (dist - r.distAu) * (dist - r.distAu) * kAuKm * kAuKm;
            worst = std::fmax(worst, sep);
            ++n;
        }
        const double rms = std::sqrt(s / n), distRms = std::sqrt(sd / n);
        WARN(Str("body %d: n %ld, RMS %.3f\" worst %.3f\", dist RMS %.1f km", b.body, n, rms, worst, distRms));
        CHECK(n > 500);
        CHECK(rms <= b.rms);
        CHECK(worst <= b.worst);
        CHECK(distRms <= b.distRmsKm);
    }
}

TEST_CASE("planets_stations_match_exact_de441", "[planets]") {
    // Every station of the golden windows (eleven, -1999..+2999), enumerated through the API, against the
    // same solver on exact DE441: the same count and kinds, and the instant within the band (what the
    // compression costs).
    for (int series = 0; series < 9; ++series) {
        if (kNaif[series] == 0) continue;
        double worst = 0;
        int n = 0;
        double t = 0, previous = -1e300;
        for (const auto& g : de441_stations::kStations) {
            if (g.series != series) continue;
            if (g.jdTt - previous > 1000.0) t = EngineOfTt(g.jdTt - 1.0 - 2451545.0); // a window's first station
            previous = g.jdTt;
            double when = 0;
            int kind = 0;
            REQUIRE(mdcNextPlanetStation(t, kNaif[series], &when, &kind) == 0);
            CHECK(kind == g.kind);
            worst = std::fmax(worst, std::fabs((TtOf(when) + 2451545.0 - g.jdTt) * 86400.0));
            t = when + 60.0;
            ++n;
        }
        WARN(Str("series %d: %d stations, worst |dt| %.1f s", series, n, worst));
        CHECK(n > 30);
        CHECK(worst <= 60.0);
    }
}

TEST_CASE("planets_stations_match_horizons", "[planets]") {
    // Stations timed from JPL Horizons' own hourly apparent longitudes, 2019-2026, where its frame of
    // date follows the measured pole: an external check of the frame's longitude RATE, which decides a
    // slow planet's station (tests/gen_horizons_stations.py). Worst |dt| per body, seconds.
    struct Band {
        int body;
        double worst;
    };
    const Band bands[] = {{1, 6}, {2, 9}, {4, 11}, {5, 15}, {6, 12}, {7, 22}, {8, 25}, {9, 40}};
    for (const Band& b : bands) {
        double worst = 0, sum = 0;
        int n = 0;
        for (const auto& h : horizons_stations::kStations) {
            if (h.body != b.body) continue;
            double when = 0;
            int kind = 0;
            REQUIRE(mdcNextPlanetStation(EngineOfTt(h.jdTt - 2.0 - 2451545.0), b.body, &when, &kind) == 0);
            CHECK(kind == h.kind);
            const double dt = (TtOf(when) + 2451545.0 - h.jdTt) * 86400.0;
            worst = std::fmax(worst, std::fabs(dt));
            sum += dt * dt;
            ++n;
        }
        WARN(Str("body %d: %d stations, RMS %.1f s, worst %.1f s", b.body, n, std::sqrt(sum / n), worst));
        CHECK(n >= 6);
        CHECK(worst <= b.worst);
    }
}

namespace {

// The published definition of a cycle (mdc_planets.h), checked through the public API: the longitude
// at each station is the one stored, the pre-shadow starts where the planet reaches lonStationDirect,
// the post-shadow ends where it passes lonStationRetrograde, and the rate has the right sign at each
// station's side. Crossings are solved to 1 s, which is 0.06" of Mercury's fastest motion.
void CheckCycleDefinition(int body, const MdcRetrogradeCycle& c) {
    const auto lonAt = [body](double t) {
        double lon = 0, lat = 0, dist = 0;
        REQUIRE(mdcPlanetEcliptic(t, body, &lon, &lat, &dist) == 0);
        return lon;
    };
    const auto arcsec = [](double a, double b) { return std::fabs(std::remainder(a - b, 2 * M_PI)) * kArcsecPerRad; };
    CHECK(arcsec(lonAt(c.stationRetrograde), c.lonStationRetrograde) < 1e-5); // rounding (1.1e-6" on musl)
    CHECK(arcsec(lonAt(c.stationDirect), c.lonStationDirect) < 1e-5);
    CHECK(arcsec(lonAt(c.shadowStart), c.lonStationDirect) < 0.1);
    CHECK(arcsec(lonAt(c.shadowEnd), c.lonStationRetrograde) < 0.1);
    double before = 0, after = 0;
    REQUIRE(mdcPlanetLongitudeRate(c.stationRetrograde - 3600.0, body, &before) == 0);
    REQUIRE(mdcPlanetLongitudeRate(c.stationRetrograde + 3600.0, body, &after) == 0);
    CHECK((before > 0 && after < 0));
    REQUIRE(mdcPlanetLongitudeRate(c.stationDirect - 3600.0, body, &before) == 0);
    REQUIRE(mdcPlanetLongitudeRate(c.stationDirect + 3600.0, body, &after) == 0);
    CHECK((before < 0 && after > 0));
}

} // namespace

TEST_CASE("planets_retrograde_cycles_match_exact_de441", "[planets]") {
    for (const auto& g : de441_stations::kCycles) {
        MdcRetrogradeCycle c{};
        REQUIRE(mdcNextRetrogradeCycle(EngineOfTt(g.retro - 2451545.0 - 10.0), kNaif[g.series], &c) == 0);
        INFO(Str("series %d, retrograde station JD %.5f", g.series, g.retro));
        CHECK(std::fabs((TtOf(c.stationRetrograde) + 2451545.0 - g.retro) * 86400.0) <= 60.0);
        CHECK(std::fabs((TtOf(c.stationDirect) + 2451545.0 - g.direct) * 86400.0) <= 60.0);
        CHECK(std::fabs((TtOf(c.shadowStart) + 2451545.0 - g.start) * 86400.0) <= 60.0);
        CHECK(std::fabs((TtOf(c.shadowEnd) + 2451545.0 - g.end) * 86400.0) <= 60.0);
        CHECK(std::fabs(std::remainder(c.lonStationRetrograde - g.lonRetro, 2 * M_PI)) * kArcsecPerRad <= 0.5);
        CHECK(std::fabs(std::remainder(c.lonStationDirect - g.lonDirect, 2 * M_PI)) * kArcsecPerRad <= 0.5);
        // Order, and the shadow arc is the retrograde arc.
        CHECK(c.shadowStart < c.stationRetrograde);
        CHECK(c.stationRetrograde < c.stationDirect);
        CHECK(c.stationDirect < c.shadowEnd);
        CHECK(std::remainder(c.lonStationRetrograde - c.lonStationDirect, 2 * M_PI) > 0);
        CheckCycleDefinition(kNaif[g.series], c);
    }
}

TEST_CASE("planets_right_ascension_stations_match_naoj", "[planets]") {
    // NAOJ's almanac defines a station by right ascension. Mercury, 2026 (UT to the minute, NAOJ's
    // Delta-T 69 s; _analysis/16 section 2.3). Source: National Astronomical Observatory of Japan,
    // Ephemeris Computation Office (eco.mtk.nao.ac.jp/koyomi), (c) NAOJ, free to re-use with that credit. The module's apparent place, carried to the equator of
    // date, solved for the RA rate's sign change: within NAOJ's rounding plus margin.
    const auto ra = [](const mdc::planets::Apparent& a, double tt) {
        const mdc::Vector3 ect{std::cos(a.latRad) * std::cos(a.lonRad), std::cos(a.latRad) * std::sin(a.lonRad),
                               std::sin(a.latRad)};
        double dpsi = 0, deps = 0; // the module's frame: the full IAU 2000B (apparent.h)
        mdc::Nutation2000BFull(tt, dpsi, deps);
        const mdc::Vector3 eqd = mdc::EclipticToEquatorial(mdc::MeanObliquityDeg(tt) + deps / 3600.0, ect);
        return std::atan2(eqd.y, eqd.x);
    };
    const auto rate = [&](double tt) {
        const double h = 1.0 / 24.0;
        mdc::planets::Apparent before{}, after{};
        REQUIRE(mdc::planets::ApparentEclipticPair(mdc::planets::kMercury, tt - h, tt + h, tt, before, after));
        return std::remainder(ra(after, tt + h) - ra(before, tt - h), 2 * M_PI) / (2 * h);
    };
    struct Naoj {
        int day; // JD at 0h UT, minus 2461000.5
        int hour, minute;
    };
    const Naoj naoj[] = {{96, 16, 46}, {118, 19, 46}, {220, 1, 58}, {244, 17, 14}, {337, 11, 49}, {357, 9, 15}};
    for (const Naoj& s : naoj) {
        const double tt = 2461000.5 + s.day + (s.hour + s.minute / 60.0) / 24.0 + 69.0 / 86400.0 - 2451545.0;
        double a = tt - 1, b = tt + 1, fa = rate(a);
        REQUIRE((fa > 0) != (rate(b) > 0));
        for (int i = 0; i < 40; ++i) {
            const double c = 0.5 * (a + b), fc = rate(c);
            if ((fc > 0) == (fa > 0)) {
                a = c;
                fa = fc;
            } else {
                b = c;
            }
        }
        const double dt = (0.5 * (a + b) - tt) * 86400.0;
        INFO(Str("NAOJ JD %.5f TT: ours %+.1f s", tt + 2451545.0, dt));
        CHECK(std::fabs(dt) <= 45.0);
    }
}

TEST_CASE("planets_api_contract", "[planets]") {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double t = 26.8 * 365.25 * 86400.0; // 2026-10
    double lon = 0, lat = 0, dist = 0, rate = 0, when = 0;
    int kind = 0;
    MdcRetrogradeCycle c{};
    for (int body : {1, 2, 4, 5, 6, 7, 8, 9}) {
        INFO(Str("body %d", body));
        REQUIRE(mdcPlanetEcliptic(t, body, &lon, &lat, &dist) == 0);
        CHECK(lon >= 0);
        CHECK(lon < 2 * M_PI);
        CHECK(std::fabs(lat) < 0.31); // Pluto's 17 deg is the largest
        CHECK(dist > 0.2 * kAuKm);
        REQUIRE(mdcPlanetLongitudeRate(t, body, &rate) == 0);
        CHECK(std::fabs(rate) < 0.05); // Mercury's fastest is ~2.2 deg/day
        REQUIRE(mdcNextPlanetStation(t, body, &when, &kind) == 0);
        CHECK(when > t);
        CHECK((kind == 1 || kind == 2));
        double before = 0, after = 0;
        REQUIRE(mdcPlanetLongitudeRate(when - 86400.0, body, &before) == 0);
        REQUIRE(mdcPlanetLongitudeRate(when + 86400.0, body, &after) == 0);
        CHECK((kind == 1 ? before > 0 && after < 0 : before < 0 && after > 0));
        double next = 0;
        int kind2 = 0;
        REQUIRE(mdcNextPlanetStation(when + 60.0, body, &next, &kind2) == 0);
        CHECK(next > when + 60.0);
        CHECK(kind2 != kind); // stations alternate
        REQUIRE(mdcNextRetrogradeCycle(t, body, &c) == 0);
        CHECK(c.stationRetrograde > t);
        // Invalid input.
        CHECK(mdcPlanetEcliptic(nan, body, &lon, &lat, &dist) == 5);
        CHECK(mdcPlanetEcliptic(1e30, body, &lon, &lat, &dist) == 5);
        CHECK(mdcPlanetEcliptic(t, body, nullptr, &lat, &dist) == 5);
        CHECK(mdcPlanetEcliptic(t, body, &lon, nullptr, &dist) == 5);
        CHECK(mdcPlanetEcliptic(t, body, &lon, &lat, nullptr) == 5);
        CHECK(mdcPlanetLongitudeRate(t, body, nullptr) == 5);
        CHECK(mdcNextPlanetStation(t, body, nullptr, &kind) == 5);
        CHECK(mdcNextPlanetStation(t, body, &when, nullptr) == 5);
        CHECK(mdcNextRetrogradeCycle(t, body, nullptr) == 5);
        CHECK(mdcNextPlanetStation(std::numeric_limits<double>::infinity(), body, &when, &kind) == 5);
        // The data covers the whole supported domain, light time and the rate's half-step included; a
        // station past its end is ArgumentRange.
        for (double edge : {mdc::kMinSupportedTimeSeconds, mdc::kMaxSupportedTimeSeconds}) {
            CHECK(mdcPlanetEcliptic(edge, body, &lon, &lat, &dist) == 0);
            CHECK(mdcPlanetLongitudeRate(edge, body, &rate) == 0);
        }
        CHECK(mdcPlanetEcliptic(mdc::kMinSupportedTimeSeconds - 1.0, body, &lon, &lat, &dist) == 5);
        CHECK(mdcPlanetEcliptic(mdc::kMaxSupportedTimeSeconds + 1.0, body, &lon, &lat, &dist) == 5);
        CHECK(mdcNextPlanetStation(mdc::kMinSupportedTimeSeconds, body, &when, &kind) == 0);
        CHECK(mdcNextPlanetStation(mdc::kMaxSupportedTimeSeconds - 1.0, body, &when, &kind) == 5);
    }
    for (int body : {-1, 0, 3, 10, 199, 301, 399}) {
        CHECK(mdcPlanetEcliptic(t, body, &lon, &lat, &dist) == 5);
        CHECK(mdcPlanetLongitudeRate(t, body, &rate) == 5);
        CHECK(mdcNextPlanetStation(t, body, &when, &kind) == 5);
        CHECK(mdcNextRetrogradeCycle(t, body, &c) == 5);
    }
}

// --- Chiron: JPL's small-body solution over its integration span, 1600-2500 (_analysis/16 section 23).

namespace {

constexpr double kChironDminAu = 7.4;

double Separation(const mdc::Vector3& v, double raDeg, double decDeg) {
    const double ra = raDeg / 180.0 * M_PI, dec = decDeg / 180.0 * M_PI;
    const mdc::Vector3 u{std::cos(dec) * std::cos(ra), std::cos(dec) * std::sin(ra), std::sin(dec)};
    const double cx = v.y * u.z - v.z * u.y, cy = v.z * u.x - v.x * u.z, cz = v.x * u.y - v.y * u.x;
    return std::atan2(std::sqrt(cx * cx + cy * cy + cz * cz), v.x * u.x + v.y * u.y + v.z * u.z) * kArcsecPerRad;
}

} // namespace

TEST_CASE("chiron_packed_series_reproduce_horizons", "[planets]") {
    // The series against its own source, Horizons' daily vectors, at 400 of the days.
    double worst = 0;
    for (const auto& v : horizons_chiron::kVectors) {
        mdc::Vector3 p;
        REQUIRE(mdc::planets::Barycentric(mdc::planets::kChiron, v.jdTdb, p));
        worst = std::fmax(worst, std::sqrt((p.x - v.x) * (p.x - v.x) + (p.y - v.y) * (p.y - v.y) + (p.z - v.z) * (p.z - v.z)));
    }
    WARN(Str("worst %.3e au = %.4f\" at %.1f au", worst, worst / kChironDminAu * kArcsecPerRad, kChironDminAu));
    CHECK(worst <= 0.005 / kArcsecPerRad * kChironDminAu); // the generator's tolerance
}

TEST_CASE("chiron_places_match_horizons", "[planets]") {
    // Astrometric ICRF over 1600-2500 (light time only: the data and the light-time chain) and the
    // apparent ecliptic of date over 1962-2026 (Horizons' frame: its 0.04" equinox, as for the planets).
    double s = 0, sd = 0, worst = 0;
    long n = 0;
    for (const auto& r : horizons_chiron::kAstrometric) {
        mdc::Vector3 v;
        REQUIRE(mdc::planets::Astrometric(mdc::planets::kChiron, r.jdTt - 2451545.0, v));
        const double sep = Separation(v, r.aDeg, r.bDeg);
        const double dist = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
        s += sep * sep;
        sd += (dist - r.distAu) * (dist - r.distAu) * kAuKm * kAuKm;
        worst = std::fmax(worst, sep);
        ++n;
    }
    WARN(Str("astrometric: n %ld, RMS %.4f\" worst %.4f\", distance RMS %.1f km", n, std::sqrt(s / n), worst,
             std::sqrt(sd / n)));
    CHECK(n > 800);
    CHECK(std::sqrt(s / n) <= 0.013);
    CHECK(worst <= 0.06);
    CHECK(std::sqrt(sd / n) <= 30.0);
    double sl = 0, sb = 0, wl = 0, wb = 0;
    n = 0;
    for (const auto& r : horizons_chiron::kApparent) {
        mdc::planets::Apparent a{};
        REQUIRE(mdc::planets::ApparentEcliptic(mdc::planets::kChiron, r.jdTt - 2451545.0, a));
        const double dl = std::remainder(a.lonRad - r.aDeg / 180.0 * M_PI, 2 * M_PI) * kArcsecPerRad *
                          std::cos(r.bDeg / 180.0 * M_PI);
        const double db = (a.latRad - r.bDeg / 180.0 * M_PI) * kArcsecPerRad;
        sl += dl * dl;
        sb += db * db;
        wl = std::fmax(wl, std::fabs(dl));
        wb = std::fmax(wb, std::fabs(db));
        ++n;
    }
    WARN(Str("apparent: n %ld, lon RMS %.4f\" worst %.4f\", lat RMS %.4f\" worst %.4f\"", n, std::sqrt(sl / n), wl,
             std::sqrt(sb / n), wb));
    CHECK(n > 600);
    CHECK(std::sqrt(sl / n) <= 0.05);
    CHECK(wl <= 0.06);
    CHECK(std::sqrt(sb / n) <= 0.03);
    CHECK(wb <= 0.05);
}

TEST_CASE("chiron_stations_match_horizons", "[planets]") {
    // Stations timed from Horizons' hourly apparent longitudes in three windows: 1600-1607, 2019-2026,
    // 2492-2499 (tests/gen_horizons_chiron.py).
    double worst = 0, sum = 0;
    int n = 0;
    for (const auto& h : horizons_chiron::kStations) {
        double when = 0;
        int kind = 0;
        REQUIRE(mdcNextPlanetStation(EngineOfTt(h.jdTt - 2.0 - 2451545.0), 2002060, &when, &kind) == 0);
        CHECK(kind == h.kind);
        const double dt = (TtOf(when) + 2451545.0 - h.jdTt) * 86400.0;
        worst = std::fmax(worst, std::fabs(dt));
        sum += dt * dt;
        ++n;
    }
    WARN(Str("%d stations, RMS %.1f s, worst %.1f s", n, std::sqrt(sum / n), worst));
    CHECK(n >= 40);
    CHECK(worst <= 30.0);
}

TEST_CASE("chiron_api_contract", "[planets]") {
    constexpr int kChironNaif = 2002060;
    const double t = 26.8 * 365.25 * 86400.0; // 2026-10
    double lon = 0, lat = 0, dist = 0, rate = 0, when = 0;
    int kind = 0;
    REQUIRE(mdcPlanetEcliptic(t, kChironNaif, &lon, &lat, &dist) == 0);
    CHECK(dist > 7.0 * kAuKm);
    REQUIRE(mdcPlanetLongitudeRate(t, kChironNaif, &rate) == 0);
    REQUIRE(mdcNextPlanetStation(t, kChironNaif, &when, &kind) == 0);
    double before = 0, after = 0;
    REQUIRE(mdcPlanetLongitudeRate(when - 86400.0, kChironNaif, &before) == 0);
    REQUIRE(mdcPlanetLongitudeRate(when + 86400.0, kChironNaif, &after) == 0);
    CHECK((kind == 1 ? before > 0 && after < 0 : before < 0 && after > 0));
    MdcRetrogradeCycle c{};
    REQUIRE(mdcNextRetrogradeCycle(t, kChironNaif, &c) == 0);
    CHECK(c.stationRetrograde > t);
    CHECK(c.shadowStart < c.stationRetrograde);
    CHECK(c.stationRetrograde < c.stationDirect);
    CHECK(c.stationDirect < c.shadowEnd);
    CheckCycleDefinition(kChironNaif, c);
    // JPL's integration span, 1600-01-01 .. 2500-01-01 TDB: a day inside works, a day outside is
    // ArgumentRange, and so is a station search that would run past the end.
    const double start = 2305447.5 - 2451545.0, end = 2634166.5 - 2451545.0;
    CHECK(mdcPlanetEcliptic(EngineOfTt(start + 1.0), kChironNaif, &lon, &lat, &dist) == 0);
    CHECK(mdcPlanetEcliptic(EngineOfTt(end - 1.0), kChironNaif, &lon, &lat, &dist) == 0);
    CHECK(mdcPlanetEcliptic(EngineOfTt(start - 1.0), kChironNaif, &lon, &lat, &dist) == 5);
    CHECK(mdcPlanetEcliptic(EngineOfTt(end + 1.0), kChironNaif, &lon, &lat, &dist) == 5);
    CHECK(mdcPlanetLongitudeRate(EngineOfTt(start - 1.0), kChironNaif, &rate) == 5);
    CHECK(mdcNextPlanetStation(EngineOfTt(end - 1.0), kChironNaif, &when, &kind) == 5);
    CHECK(mdcNextRetrogradeCycle(EngineOfTt(end - 30.0), kChironNaif, &c) == 5);
}
