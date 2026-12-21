// Check IAU constellation lookups (Delporte 1930) against Roman's worked examples (CDS VI/42 ReadMe)
// and zodiac starts against Davenhall and Leggett's J2000 boundaries (CDS VI/49 bound_20.dat).
// Compare the closed-form starts with Roman's search along the ecliptic and the Sun and Moon
// crossing times with scans of mdcZodiacConstellation. See docs/references.md for the catalogues.
#include "testing.h"
#include "../src/mdc_astro.h"
#include "../src/astro/constellations.h"
#include "../src/math/deltat.h"
#include "../src/math/utils.h"
#include "../src/math/nutation.h"
#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace {
// kPi, kDeg: test_helpers.h
using mdc::astro::kConstellationAbbrev;
using mdc::astro::kZodiacConstellation;
using mdc::astro::kZodiacSignCount;

double TtOf(double t) {
    return mdc::TerrestrialTimeDays((t - mdc::kEngineEpochToUtSeconds) / 86400.0);
}

double Wrap(double r) {
    r = std::fmod(r, 2 * kPi);
    return r < 0 ? r + 2 * kPi : r;
}

std::string Name(int index) {
    return index >= 0 && index < mdc::astro::kConstellationCount ? kConstellationAbbrev[index] : "?";
}

// The sign holding mean longitude `lon` given the 13 mean starts: the start least far behind it.
int SignByStarts(const double* starts, double lon) {
    int best = 0;
    double bestOffset = 2 * kPi;
    for (int k = 0; k < kZodiacSignCount; ++k) {
        const double o = Wrap(lon - starts[k]);
        if (o < bestOffset) best = k, bestOffset = o;
    }
    return best;
}

// Deterministic pseudo-random numbers in [0, 1).
struct Lcg {
    std::uint64_t s = 0x9E3779B97F4A7C15ull;
    double Next() {
        s = s * 6364136223846793005ull + 1442695040888963407ull;
        return (double)(s >> 11) / 9007199254740992.0;
    }
};
} // namespace

TEST_CASE("astro_constellation_roman_worked_examples", "[astro]") {
    // Treat the eight positions in Roman's CDS VI/42 ReadMe as relative to the mean equator and
    // equinox of B1950.0. Convert them to the mean ecliptic of date for lookup in the B1875.0 bands.
    const double tt1950 = 2433282.42345905 - 2451545.0;
    const mdc::astro::Frame1875 f = mdc::astro::MeanEclipticToB1875(tt1950);
    const double eps = mdc::MeanObliquityDeg(tt1950) * kDeg;
    struct Example {
        double raHours, decDeg;
        const char* want;
    };
    const Example examples[] = {{9.0, 65.0, "UMa"},        {23.5, -20.0, "Aqr"},     {5.12, 9.12, "Ori"},
                                {9.4555, -19.9, "Hya"},    {12.8888, 22.0, "Com"},   {15.6687, -12.1234, "Lib"},
                                {19.0, -40.0, "CrA"},      {6.2222, -81.1234, "Men"}};
    for (const Example& e : examples) {
        INFO(Str("RA %.4f h, Dec %+.4f deg", e.raHours, e.decDeg));
        const double a = e.raHours * 15 * kDeg, d = e.decDeg * kDeg;
        const double x = std::cos(d) * std::cos(a), y = std::cos(d) * std::sin(a), z = std::sin(d);
        const double lon = std::atan2(y * std::cos(eps) + z * std::sin(eps), x);
        const double lat = std::asin(-y * std::sin(eps) + z * std::cos(eps));
        CHECK(Name(mdc::astro::ConstellationOfMeanEcliptic(f, lon, lat)) == e.want);
    }
}

TEST_CASE("astro_constellation_every_band_and_the_poles", "[astro]") {
    // Roman's bands are ordered by southern declination, highest first. Each southern edge lies
    // on a whole arcminute, so sample half an arcminute above it at the midpoint of the RA range
    // and expect that band's constellation.
    for (const mdc::astro::ConstellationBand& b : mdc::astro::kConstellationBands) {
        const double raHours = 0.5 * (b.raLo + b.raHi) / 3600.0, decDeg = (b.decLo + 0.5) / 60.0;
        INFO(Str("band %s RA %d..%d s, Dec >= %d'", Name(b.index).c_str(), b.raLo, b.raHi, b.decLo));
        CHECK(mdc::astro::ConstellationB1875(raHours, decDeg) == b.index);
    }
    CHECK(Name(mdc::astro::ConstellationB1875(7.0, 90.0)) == "UMi");
    CHECK(Name(mdc::astro::ConstellationB1875(7.0, -90.0)) == "Oct");
    CHECK(Name(mdc::astro::ConstellationB1875(24.0, 0.0)) == Name(mdc::astro::ConstellationB1875(0.0, 0.0)));
    CHECK(mdc::astro::ConstellationB1875(1.0, 90.5) == -1);
    // The ecliptic poles: the north one is in Draco, the south one in Dorado.
    int index = -1;
    REQUIRE(mdcConstellation(Eng(2000, 1, 1, 12), 0.0, kPi / 2, &index) == 0);
    CHECK(Name(index) == "Dra");
    REQUIRE(mdcConstellation(Eng(2000, 1, 1, 12), 0.0, -kPi / 2, &index) == 0);
    CHECK(Name(index) == "Dor");
}

TEST_CASE("astro_zodiac_constellation_starts_j2000_against_vi49", "[astro]") {
    // The reference starts come from the J2000 boundaries in CDS VI/49 bound_20.dat. To find each
    // crossing, interpolate between the nearest boundary points on either side of the J2000.0 mean
    // ecliptic, accounting for curvature where the boundary follows a parallel of declination.
    // VI/49 is an independent digitization, precessed to J2000 by its authors; the 0.7" limit
    // allows for that sub-arcsecond difference. The library does not model the FK4 frame of the
    // 1875 coordinates (docs/conventions.md). tools/accuracy/run.sh ... tests prints these starts
    // (see tools/accuracy/README.md).
    const double vi49Deg[kZodiacSignCount] = {28.686967,  53.417129,  90.140013,  117.987935, 138.038413,
                                              173.850818, 217.810105, 241.047314, 247.637789, 266.237651,
                                              299.656099, 327.487634, 351.650106};
    std::array<double, kZodiacSignCount> starts;
    mdc::astro::ZodiacStartsMean(mdc::astro::MeanEclipticToB1875(0.0), starts);
    for (int k = 0; k < kZodiacSignCount; ++k) {
        INFO(Str("sign %d (%s)", k, Name(kZodiacConstellation[k]).c_str()));
        const double diffArcsec = std::remainder(starts[k] - vi49Deg[k] * kDeg, 2 * kPi) / kDeg * 3600.0;
        CHECK(std::fabs(diffArcsec) < 0.7);
    }
}

TEST_CASE("astro_zodiac_constellation_starts_are_where_romans_search_changes", "[astro]") {
    // Every 25 years from -2000 through 3000, check that Roman's search gives the previous sign
    // 1e-9 rad before each closed-form start and the new sign 1e-9 rad after it, and that each
    // sign is more than 6 and less than 45 deg wide.
    // Separately, compare the search with the sign given by the starts every 0.1 deg along the
    // ecliptic, skipping points less than 1e-9 rad from any start.
    double narrowest = 2 * kPi, widest = 0;
    for (int year = -2000; year <= 3000; year += 25) {
        const double tt = (year - 2000) * 365.25;
        const mdc::astro::Frame1875 f = mdc::astro::MeanEclipticToB1875(tt);
        std::array<double, kZodiacSignCount> starts;
        mdc::astro::ZodiacStartsMean(f, starts);
        for (int k = 0; k < kZodiacSignCount; ++k) {
            INFO(Str("year %d, start of sign %d", year, k));
            const int prev = kZodiacConstellation[(k + kZodiacSignCount - 1) % kZodiacSignCount];
            CHECK(mdc::astro::ConstellationOfMeanEcliptic(f, starts[k] - 1e-9, 0.0) == prev);
            CHECK(mdc::astro::ConstellationOfMeanEcliptic(f, starts[k] + 1e-9, 0.0) == kZodiacConstellation[k]);
            const double width = Wrap(starts[(k + 1) % kZodiacSignCount] - starts[k]);
            narrowest = std::fmin(narrowest, width);
            widest = std::fmax(widest, width);
        }
        int wrong = 0;
        for (int i = 0; i < 3600; ++i) {
            const double lon = i * 0.1 * kDeg;
            bool nearStart = false;
            for (double s : starts)
                nearStart = nearStart || std::fabs(std::remainder(lon - s, 2 * kPi)) < 1e-9;
            if (nearStart) continue;
            wrong += mdc::astro::ConstellationOfMeanEcliptic(f, lon, 0.0) !=
                     kZodiacConstellation[SignByStarts(starts.data(), lon)];
        }
        INFO(Str("year %d", year));
        CHECK(wrong == 0);
    }
    CHECK(narrowest > 6.0 * kDeg);
    CHECK(widest < 45.0 * kDeg);
}

TEST_CASE("published_starts_own_exactly_their_first_longitude", "[astro][edge]") {
    // Include the first counterexample at the supported lower limit,
    // and both sides of the wrap where an entry passes longitude zero.
    bool wraps=false;
    for (int i=0;i<=500;++i) {
        const double t=(i-400)*315576000.;
        double starts[13];
        REQUIRE(mdcZodiacConstellationStarts(t,starts)==0);
        for (int k=0;k<13;++k) {
            const int prior=(k+12)%13;
            const double a=starts[k], b=starts[prior];
            wraps |= b>a;
            double u;
            int s;
            CAPTURE(i,k,a);
            REQUIRE(mdcZodiacConstellation(t,a,&s,&u)==0);
            REQUIRE(s==k);
            CHECK(u==0);
            double width;
            REQUIRE(mdcZodiacPosition(t,a,MDC_ZODIAC_ASTRONOMICAL,0,&s,&u,&width)==0);
            CHECK((s==k && u==0 && width==Wrap(starts[(k+1)%13]-a)));
            const double before=std::nextafter(a,-1.);
            REQUIRE(mdcZodiacConstellation(t,before,&s,&u)==0);
            REQUIRE(s==prior);
            CHECK((u>=0 && u<Wrap(a-b)));
            double v;
            REQUIRE(mdcZodiacPosition(t,before,MDC_ZODIAC_ASTRONOMICAL,0,&s,&v,&width)==0);
            CHECK((s==prior && v==u && v<width));
            REQUIRE(mdcZodiacConstellation(t,std::nextafter(a,7.),&s,&u)==0);
            REQUIRE(s==k);
            CHECK(u>0);
        }
    }
    CHECK(wraps);
}

TEST_CASE("astro_zodiac_constellation_public_functions_agree", "[astro]") {
    // The sign is the constellation at zero ecliptic latitude. The offset is the longitude past
    // that sign's start. Nutation in longitude carries the mean starts to the true equinox.
    Lcg rng;
    for (int i = 0; i < 2000; ++i) {
        const double t = mdc::kMinSupportedTimeSeconds +
                         rng.Next() * (mdc::kMaxSupportedTimeSeconds - mdc::kMinSupportedTimeSeconds);
        const double lon = rng.Next() * 2 * kPi;
        INFO(Str("t %.0f, lon %.9f", t, lon));
        double starts[kZodiacSignCount];
        std::array<double, kZodiacSignCount> mean;
        REQUIRE(mdcZodiacConstellationStarts(t, starts) == 0);
        const double tt = TtOf(t);
        mdc::astro::ZodiacStartsMean(mdc::astro::MeanEclipticToB1875(tt), mean);
        double dpsi, deps;
        mdc::PositionNutation(tt, dpsi, deps);
        for (int k = 0; k < kZodiacSignCount; ++k)
            CHECK(std::fabs(std::remainder(starts[k] - mean[k] - dpsi * mdc::kArcsecToRad, 2 * kPi)) < 1e-12);
        int sign = -1, index = -1;
        double offset = -1;
        REQUIRE(mdcZodiacConstellation(t, lon, &sign, &offset) == 0);
        REQUIRE(mdcConstellation(t, lon, 0.0, &index) == 0);
        REQUIRE(sign >= 0);
        REQUIRE(sign < kZodiacSignCount);
        CHECK(std::fabs(std::remainder(offset - (lon - starts[sign]), 2 * kPi)) < 1e-12);
        CHECK(offset < Wrap(starts[(sign + 1) % kZodiacSignCount] - starts[sign]));
        CHECK(index == kZodiacConstellation[sign]);
    }
    // Longitudes on [-pi, 0) are the same directions as on [pi, 2pi).
    int a = -1, b = -1;
    double oa, ob;
    REQUIRE(mdcZodiacConstellation(Eng(1990, 6, 1), -0.5, &a, &oa) == 0);
    REQUIRE(mdcZodiacConstellation(Eng(1990, 6, 1), 2 * kPi - 0.5, &b, &ob) == 0);
    CHECK(a == b);
    CHECK(std::fabs(oa - ob) < 1e-12);
}

TEST_CASE("astro_constellation_argument_validation", "[astro]") {
    const double t = Eng(2026, 12, 16);
    const double nan = std::nan("");
    int i = 0;
    double d = 0, starts[kZodiacSignCount];
    CHECK(mdcConstellation(nan, 0, 0, &i) == 5);
    CHECK(mdcConstellation(mdc::kMaxSupportedTimeSeconds + 1, 0, 0, &i) == 5);
    CHECK(mdcConstellation(t, nan, 0, &i) == 5);
    CHECK(mdcConstellation(t, 2 * kPi + 1e-9, 0, &i) == 5);
    CHECK(mdcConstellation(t, 0, kPi / 2 + 1e-9, &i) == 5);
    CHECK(mdcConstellation(t, 0, nan, &i) == 5);
    CHECK(mdcConstellation(t, 0, 0, nullptr) == 5);
    CHECK(mdcZodiacConstellation(nan, 0, &i, &d) == 5);
    CHECK(mdcZodiacConstellation(t, -kPi - 1e-9, &i, &d) == 5);
    CHECK(mdcZodiacConstellation(t, 0, nullptr, &d) == 5);
    CHECK(mdcZodiacConstellation(t, 0, &i, nullptr) == 5);
    CHECK(mdcZodiacConstellationStarts(nan, starts) == 5);
    CHECK(mdcZodiacConstellationStarts(t, nullptr) == 5);
    for (auto search : {mdcNextSunZodiacConstellation, mdcNextMoonZodiacConstellation}) {
        CHECK(search(nan, &d, &i) == 5);
        CHECK(search(mdc::kMaxSupportedTimeSeconds + 1, &d, &i) == 5);
        CHECK(search(t, nullptr, &i) == 5);
        CHECK(search(t, &d, nullptr) == 5);
        // A search at the upper time limit must return a finite time beyond that limit.
        REQUIRE(search(mdc::kMaxSupportedTimeSeconds, &d, &i) == 0);
        CHECK(d > mdc::kMaxSupportedTimeSeconds);
        CHECK(std::isfinite(d));
    }
}

namespace {
// kBodies sets each body's angular residual limit in radians and scan step in seconds.
// For measured timing errors, see "Phase and longitude events" in docs/accuracy.md.
struct Body {
    const char* name;
    int (*search)(double, double*, int*);
    double (*lon)(double);
    double residualRad;
    double scanStepSec;
};
double SunLon(double t) {
    double lon, au;
    mdcSunEcliptic(t, &lon, &au);
    return lon;
}
double MoonLon(double t) {
    double lon, lat, km;
    mdcMoonEcliptic(t, &lon, &lat, &km);
    return lon;
}
const Body kBodies[] = {{"Sun", mdcNextSunZodiacConstellation, SunLon, 1e-9, 6 * 3600.0},
                        {"Moon", mdcNextMoonZodiacConstellation, MoonLon, 1e-7, 600.0}};

int SignAt(const Body& b, double t) {
    int sign = -1;
    double offset;
    REQUIRE(mdcZodiacConstellation(t, b.lon(t), &sign, &offset) == 0);
    return sign;
}
} // namespace

TEST_CASE("astro_zodiac_constellation_searches_land_on_the_next_start", "[astro]") {
    // At the returned time, the body's longitude must match the next sign's start within tolerance.
    // One second earlier the body must still be in the sign it occupied at `from`. One second later
    // it must be in the next sign.
    for (const Body& b : kBodies) {
        Lcg rng;
        for (int i = 0; i < 400; ++i) {
            const double from = mdc::kMinSupportedTimeSeconds +
                                rng.Next() * (mdc::kMaxSupportedTimeSeconds - 2e7 - mdc::kMinSupportedTimeSeconds);
            INFO(Str("%s from %.0f", b.name, from));
            double when = 0;
            int sign = -1;
            REQUIRE(b.search(from, &when, &sign) == 0);
            REQUIRE(when > from);
            double starts[kZodiacSignCount];
            REQUIRE(mdcZodiacConstellationStarts(when, starts) == 0);
            CHECK(std::fabs(std::remainder(b.lon(when) - starts[sign], 2 * kPi)) < b.residualRad);
            CHECK(SignAt(b, when - 1.0) == (sign + kZodiacSignCount - 1) % kZodiacSignCount);
            CHECK(SignAt(b, when + 1.0) == sign);
            CHECK(SignAt(b, from) == (sign + kZodiacSignCount - 1) % kZodiacSignCount);
        }
    }
}

TEST_CASE("previous_solar_constellation_returns_forward_entry_and_partition", "[astro]") {
    for (int year : {-1998,0,1700,1900,2000,2026,2999}) {
        double t=Eng(year,6,1);
        int later=-1;
        for (int i=0;i<14;++i) {
            int sign;
            double w;
            REQUIRE(mdcMostRecentSunZodiacConstellation(t,&w,&sign)==0);
            CAPTURE(year,i,w,sign);
            REQUIRE((w<t && w>t-50*86400));
            CHECK(SignAt(kBodies[0],w-1)==(sign+12)%13);
            CHECK(SignAt(kBodies[0],w+1)==sign);
            if (i) CHECK((sign+1)%13==later);
            double forward;
            int entered;
            REQUIRE(mdcNextSunZodiacConstellation(w-86400,&forward,&entered)==0);
            CHECK(entered==sign);
            CHECK(std::abs(forward-w)<.01);
            later=sign;
            t=w-60;
        }
    }
}

TEST_CASE("astro_zodiac_constellation_searches_match_a_scan", "[astro]") {
    // In six eras, sample mdcZodiacConstellation at the Sun's longitude every 6 h for two years
    // and at the Moon's every 10 min for 60 days. Search from the first sample, then resume 60 s
    // after each result. For each change in scan order, the search must return the same sign
    // and a time within the step that brackets the change.
    for (const Body& b : kBodies) {
        for (int year : {-1990, -500, 1000, 1950, 2026, 2990}) {
            const double t0 = Eng(year, 1, 1);
            const double span = b.scanStepSec > 3600 ? 2 * 365.25 * 86400 : 60 * 86400.0;
            std::vector<std::pair<double, int>> scanned; // (end of the bracketing step, sign entered)
            int prev = SignAt(b, t0);
            for (double t = t0 + b.scanStepSec; t <= t0 + span; t += b.scanStepSec) {
                const int s = SignAt(b, t);
                if (s != prev) scanned.push_back({t, s});
                prev = s;
            }
            INFO(Str("%s, year %d: %zu changes scanned", b.name, year, scanned.size()));
            REQUIRE(scanned.size() > 10);
            double from = t0;
            for (const auto& [end, sign] : scanned) {
                double when = 0;
                int entered = -1;
                REQUIRE(b.search(from, &when, &entered) == 0);
                CHECK(entered == sign);
                CHECK(when > end - b.scanStepSec);
                CHECK(when <= end);
                from = when + 60;
            }
            double when = 0;
            int entered = -1;
            REQUIRE(b.search(from, &when, &entered) == 0);
            // The search finds no change the scan missed: the next result must be strictly after
            // the start of the final scan step. It can still fall within that step.
            CHECK(when > t0 + span - b.scanStepSec);
        }
    }
}

TEST_CASE("astro_zodiac_constellation_searches_at_a_start", "[astro]") {
    // Resuming 60 s after a crossing must find the following sign's start, more than 1 h later
    // and within 50 days (Sun) or 4 days (Moon): signs are at most 44 deg wide
    // (docs/conventions.md), so never a revolution later. Searching from the
    // returned time must give a strictly later time, either the same crossing less than 1 ms later
    // or the following start. Searching from 1 ms earlier must recover the same crossing.
    for (const Body& b : kBodies) {
        INFO(b.name);
        double when = 0;
        int sign = -1;
        REQUIRE(b.search(Eng(2026, 12, 16), &when, &sign) == 0);
        double next = 0;
        int nextSign = -1;
        REQUIRE(b.search(when + 60, &next, &nextSign) == 0);
        CHECK(nextSign == (sign + 1) % kZodiacSignCount);
        CHECK(next > when + 3600);
        CHECK(next < when + (b.scanStepSec > 3600 ? 50.0 : 4.0) * 86400);
        double again = 0;
        int againSign = -1;
        REQUIRE(b.search(when, &again, &againSign) == 0);
        CHECK(again > when);
        CHECK(((againSign == sign && again - when < 1e-3) ||
               (againSign == nextSign && std::fabs(again - next) < 0.01)));
        double before = 0;
        int same = -1;
        REQUIRE(b.search(when - 0.001, &before, &same) == 0);
        CHECK(same == sign);
        CHECK(std::fabs(before - when) < 0.01);
    }
}
