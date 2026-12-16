// ASTRO module constellations (mdcConstellation, mdcZodiacConstellation, mdcZodiacConstellationStarts;
// src/astro/constellations.h): the IAU boundaries (Delporte 1930) found by Roman's (1987) method.
// Oracles: Roman's eight worked examples (CDS VI/42 ReadMe); Davenhall & Leggett's J2000 boundaries
// (CDS VI/49 bound_20.dat), an independent digitization precessed with other software; and, for the
// closed-form zodiac starts, the method itself: Roman's search along the ecliptic.
// Design and measurements: _analysis/22-constellations.md.
#include "testing.h"
#include "../src/mdc_astro.h"
#include "../src/astro/constellations.h"
#include "../src/math/deltat.h"
#include "../src/math/utils.h"
#include "../src/math/nutation.h"
#include <cmath>
#include <cstdint>
#include <string>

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
    // TRUTH: the eight examples of Roman's ReadMe (CDS VI/42), positions for the equinox 1950.0, taken
    // here as mean equator and equinox of B1950.0 (JD 2433282.42345905 TT) and run through the
    // library's own chain: mean ecliptic of date -> B1875.0 -> the bands.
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
    // TRUTH: the table's own structure. Roman's bands are sorted by southern declination, highest first,
    // and every value is a whole second or arcminute, so a point half an arcminute above a band's
    // southern edge, mid-way across its RA range, is that band's constellation.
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
    // TRUTH: CDS VI/49 bound_20.dat (Davenhall & Leggett; the 2024 version), the boundaries precessed to
    // J2000 with the SCAR/Starlink software: where the mean ecliptic of J2000.0 crosses them, interpolated
    // between VI/49's points either side of it (the curvature of the two parallels removed; probe
    // _analysis/22-probes/j2000_vs_vi49.cpp). Measured 2026-12-16: ours is 0.23" to 0.64" short of every
    // one, the old FK4 frame VI/49 converted from, which the library does not model (_analysis/22 R4).
    const double vi49Deg[kZodiacSignCount] = {28.686967,  53.417129,  90.140013,  117.987935, 138.038413,
                                              173.850818, 217.810105, 241.047314, 247.637789, 266.237651,
                                              299.656099, 327.487634, 351.650106};
    double starts[kZodiacSignCount];
    mdc::astro::ZodiacStartsMean(mdc::astro::MeanEclipticToB1875(0.0), starts);
    for (int k = 0; k < kZodiacSignCount; ++k) {
        INFO(Str("sign %d (%s)", k, Name(kZodiacConstellation[k]).c_str()));
        const double diffArcsec = std::remainder(starts[k] - vi49Deg[k] * kDeg, 2 * kPi) / kDeg * 3600.0;
        CHECK(std::fabs(diffArcsec) < 0.7);
    }
}

TEST_CASE("astro_zodiac_constellation_starts_are_where_romans_search_changes", "[astro]") {
    // TRUTH: Roman's search itself, walked along the ecliptic. Every 25 years over the whole domain:
    // just before each closed-form start the search gives the previous sign, just after it this one,
    // and at every 0.1 deg in between, the sign the starts say: the ecliptic crosses no boundary but
    // these 13 and enters no constellation outside the zodiac's 13 (a 0.001 deg scan found the same,
    // _analysis/22 R1). Signs are 6 to 45 deg wide.
    double narrowest = 2 * kPi, widest = 0;
    for (int year = -2000; year <= 3000; year += 25) {
        const double tt = (year - 2000) * 365.25;
        const mdc::astro::Frame1875 f = mdc::astro::MeanEclipticToB1875(tt);
        double starts[kZodiacSignCount];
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
                     kZodiacConstellation[SignByStarts(starts, lon)];
        }
        INFO(Str("year %d", year));
        CHECK(wrong == 0);
    }
    CHECK(narrowest > 6.0 * kDeg);
    CHECK(widest < 45.0 * kDeg);
}

TEST_CASE("astro_zodiac_constellation_public_functions_agree", "[astro]") {
    // TRUTH: the definitions. The sign is the constellation of the ecliptic point (latitude 0); the offset
    // is the distance past that sign's start; the starts are the mean ones moved by mdcNutation's dpsi.
    Lcg rng;
    for (int i = 0; i < 2000; ++i) {
        const double t = mdc::kMinSupportedTimeSeconds +
                         rng.Next() * (mdc::kMaxSupportedTimeSeconds - mdc::kMinSupportedTimeSeconds);
        const double lon = rng.Next() * 2 * kPi;
        INFO(Str("t %.0f, lon %.9f", t, lon));
        double starts[kZodiacSignCount], mean[kZodiacSignCount];
        REQUIRE(mdcZodiacConstellationStarts(t, starts) == 0);
        mdc::astro::ZodiacStartsMean(mdc::astro::MeanEclipticToB1875(TtOf(t)), mean);
        double dpsi, deps, mobl, tobl;
        REQUIRE(mdcNutation(t, &dpsi, &deps, &mobl, &tobl) == 0);
        for (int k = 0; k < kZodiacSignCount; ++k)
            CHECK(std::fabs(std::remainder(starts[k] - mean[k] - dpsi, 2 * kPi)) < 1e-12);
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
}
