// ASTRO module aspects (mdcAspects): checked against the DEFINITION of an orb — two points are in
// aspect when the shorter arc between their longitudes is within the orb of the aspect angle,
// |separation - angle| <= orb — with the default rule set of _analysis/16 section 12. There is no
// ephemeris here, so there is no external oracle: every expectation below is the definition.
// Design: _analysis/16 section 17.
#include "testing.h"
#include "../src/mdc_astro.h"
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <vector>

namespace {
// kPi, kDeg: test_helpers.h
std::vector<MdcAspect> Aspects(const std::vector<double>& lonDeg, const MdcAspectRule* rules = nullptr,
                               int ruleCount = 0) {
    std::vector<double> lon;
    for (double d : lonDeg)
        lon.push_back(d * kDeg);
    std::vector<MdcAspect> out(lon.size() * lon.size() + 1);
    int found = -1;
    REQUIRE(mdcAspects(lon.data(), (int)lon.size(), rules, ruleCount, out.data(), (int)out.size(), &found) ==
            0);
    out.resize(found);
    return out;
}
} // namespace

TEST_CASE("astro_aspects_default_set_by_the_orb_definition", "[astro]") {
    // TRUTH: each default window is [angle - orb, angle + orb], inclusive; nothing else is an aspect.
    struct Case {
        double sepDeg;
        int rule; // -1: no aspect
    };
    const Case cases[] = {
        {0.0, 0},      {9.999, 0}, {10.0, 0},  {10.001, -1},
        {10.9, -1}, // 10.9: no (whole-degree truncation would say conjunction)
        {53.999, -1},  {54.0, 4},  {66.0, 4},  {66.001, -1},  // sextile 60 +- 6
        {70.999, -1},  {71.0, 5},  {73.0, 5},  {73.001, -1},  // quintile 72 +- 1
        {84.999, -1},  {85.0, 3},  {95.0, 3},  {95.001, -1},  // square 90 +- 5
        {111.999, -1}, {112.0, 2}, {128.0, 2}, {128.001, -1}, // trine 120 +- 8
        {169.999, -1}, {170.0, 1}, {180.0, 1},                // opposition 180 +- 10
    };
    for (const Case& c : cases) {
        INFO(Str("separation %.3f deg", c.sepDeg));
        const auto found = Aspects({100.0, 100.0 + c.sepDeg});
        if (c.rule < 0) {
            CHECK(found.empty());
            continue;
        }
        REQUIRE(found.size() == 1);
        CHECK(found[0].a == 0);
        CHECK(found[0].b == 1);
        CHECK(found[0].rule == c.rule);
    }
}

TEST_CASE("astro_aspects_use_the_shorter_arc_and_a_signed_orb", "[astro]") {
    // TRUTH: separation is the shorter arc, across 0/360 too; the orb is separation - angle.
    auto f = Aspects({355.0, 2.0}); // 7 deg apart across Aries 0
    REQUIRE(f.size() == 1);
    CHECK(f[0].rule == 0);
    CHECK_THAT(f[0].orbRad / kDeg, Catch::Matchers::WithinAbs(7.0, 1e-12));
    f = Aspects({5.0, 186.0}); // 181 apart one way, 179 the other: an opposition 1 deg short of exact
    REQUIRE(f.size() == 1);
    CHECK(f[0].rule == 1);
    CHECK_THAT(f[0].orbRad / kDeg, Catch::Matchers::WithinAbs(-1.0, 1e-12));
    f = Aspects({-30.0, 88.0}); // a negative longitude (-30 = 330), then a trine 2 short
    REQUIRE(f.size() == 1);
    CHECK(f[0].rule == 2);
    CHECK_THAT(f[0].orbRad / kDeg, Catch::Matchers::WithinAbs(-2.0, 1e-12));
}

TEST_CASE("astro_aspects_custom_rules_closest_wins", "[astro]") {
    // TRUTH: overlapping windows — the rule nearest exact wins, the first listed on a tie; a client's
    // own set replaces the default entirely.
    const MdcAspectRule rules[] = {
        {45.0 * kDeg, 10.0 * kDeg}, {50.0 * kDeg, 10.0 * kDeg}, {47.5 * kDeg, 2.5 * kDeg}};
    auto f = Aspects({0.0, 49.0}, rules, 3); // 4 from 45, 1 from 50, 1.5 from 47.5
    REQUIRE(f.size() == 1);
    CHECK(f[0].rule == 1);
    f = Aspects({0.0, 47.5}, rules, 2); // 2.5 from both: the first listed
    REQUIRE(f.size() == 1);
    CHECK(f[0].rule == 0);
    CHECK(Aspects({0.0, 0.0}, rules, 3).empty()); // no conjunction in this set
    const MdcAspectRule none[] = {{0.0, 0.0}};
    CHECK(Aspects({10.0, 20.0}, none, 0).empty()); // an empty client set finds nothing
}

TEST_CASE("astro_aspects_match_a_brute_force_reading_of_the_definition", "[astro]") {
    // TRUTH: 200 sets of 14 deterministic pseudo-random longitudes, the API against the definition
    // evaluated pair by pair in the test.
    std::uint64_t s = 0x9E3779B97F4A7C15ull;
    const auto next = [&] {
        s = s * 6364136223846793005ull + 1442695040888963407ull;
        return (double)(s >> 11) / 9007199254740992.0;
    };
    const double angle[] = {0, 180, 120, 90, 60, 72}, orb[] = {10, 10, 8, 5, 6, 1};
    int mismatches = 0, total = 0;
    for (int set = 0; set < 200; ++set) {
        std::vector<double> lon(14);
        for (double& l : lon)
            l = next() * 360.0;
        const auto got = Aspects(lon);
        std::size_t g = 0;
        for (int a = 0; a < 14; ++a)
            for (int b = a + 1; b < 14; ++b) {
                const double sep = std::fabs(std::remainder(lon[a] - lon[b], 360.0));
                int best = -1;
                for (int k = 0; k < 6; ++k) // (no default windows overlap, so no tie can arise)
                    if (std::fabs(sep - angle[k]) <= orb[k] &&
                        (best < 0 || std::fabs(sep - angle[k]) < std::fabs(sep - angle[best])))
                        best = k;
                if (best < 0) continue;
                ++total;
                const bool same = g < got.size() && got[g].a == a && got[g].b == b && got[g].rule == best &&
                                  std::fabs(got[g].orbRad / kDeg - (sep - angle[best])) < 1e-9;
                mismatches += !same;
                ++g;
            }
        mismatches += g != got.size();
    }
    INFO(Str("%d aspects in 200 sets", total));
    CHECK(mismatches == 0);
    CHECK(total > 1000);
}

TEST_CASE("astro_aspects_api_contract", "[astro]") {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    std::array<double, 4> lon = {0.0, 1.0, 2.0, 3.0}; // radians, 57.3 deg apart: sextiles, trines, an opposition
    std::array<MdcAspect, 8> out{};
    int found = -1;
    // capacity: the total is reported even when it exceeds what was written; 0 = count only
    REQUIRE(mdcAspects(lon.data(), 4, nullptr, 0, out.data(), 8, &found) == 0);
    const int total = found;
    REQUIRE(total >= 2);
    REQUIRE(mdcAspects(lon.data(), 4, nullptr, 0, out.data(), 1, &found) == 0);
    CHECK(found == total);
    REQUIRE(mdcAspects(lon.data(), 4, nullptr, 0, nullptr, 0, &found) == 0);
    CHECK(found == total);
    REQUIRE(mdcAspects(nullptr, 0, nullptr, 0, nullptr, 0, &found) == 0);
    CHECK(found == 0);
    REQUIRE(mdcAspects(lon.data(), 1, nullptr, 0, out.data(), 8, &found) == 0);
    CHECK(found == 0);
    // validation: the surface rules of docs/api.md
    const MdcAspectRule good[] = {{1.0, 0.1}};
    const MdcAspectRule badAngle[] = {{3.2, 0.1}}, badOrb[] = {{1.0, -0.1}}, wideOrb[] = {{1.0, 3.2}},
                        nanRule[] = {{nan, 0.1}};
    CHECK(mdcAspects(lon.data(), -1, nullptr, 0, out.data(), 8, &found) == 5);
    CHECK(mdcAspects(lon.data(), 65537, nullptr, 0, out.data(), 8, &found) == 5);
    CHECK(mdcAspects(nullptr, 2, nullptr, 0, out.data(), 8, &found) == 5);
    CHECK(mdcAspects(lon.data(), 4, nullptr, 1, out.data(), 8, &found) == 5); // NULL rules need ruleCount 0
    CHECK(mdcAspects(lon.data(), 4, good, -1, out.data(), 8, &found) == 5);
    CHECK(mdcAspects(lon.data(), 4, badAngle, 1, out.data(), 8, &found) == 5);
    CHECK(mdcAspects(lon.data(), 4, badOrb, 1, out.data(), 8, &found) == 5);
    CHECK(mdcAspects(lon.data(), 4, wideOrb, 1, out.data(), 8, &found) == 5);
    CHECK(mdcAspects(lon.data(), 4, nanRule, 1, out.data(), 8, &found) == 5);
    CHECK(mdcAspects(lon.data(), 4, nullptr, 0, out.data(), -1, &found) == 5);
    CHECK(mdcAspects(lon.data(), 4, nullptr, 0, nullptr, 8, &found) == 5);
    CHECK(mdcAspects(lon.data(), 4, nullptr, 0, out.data(), 8, nullptr) == 5);
    lon[2] = nan;
    CHECK(mdcAspects(lon.data(), 4, nullptr, 0, out.data(), 8, &found) == 5);
    lon[2] = 7.0;
    CHECK(mdcAspects(lon.data(), 4, nullptr, 0, out.data(), 8, &found) == 5);
    lon[2] = -kPi; // the longitude range's ends are accepted
    lon[3] = 2 * kPi;
    CHECK(mdcAspects(lon.data(), 4, nullptr, 0, out.data(), 8, &found) == 0);
}
