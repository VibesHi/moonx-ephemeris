// Regression lock: recompute every characterization scenario and compare against the checked-in
// snapshot within cross-build last-bit drift (CharClose and the bounds below). Any real change means
// engine behavior changed — regenerate deliberately with tests/regen_characterization.sh and review
// the diff like code.
#include "testing.h"
#include "characterization_common.h"
#include "goldens/engine_characterization.h"
#include <cmath>
#include <iterator>
#include <utility>

static double fitTol(double want) {
    return 1e-10 * std::fmax(1.0, std::fabs(want));
}

TEST_CASE("characterization_scenarios_match_snapshot", "[char]") {
    for (const CharScenario& want : kCharScenarios) {
        CharScenario got = {};
        got.name = want.name;
        got.t = want.t;
        got.lonDeg = want.lonDeg;
        got.latDeg = want.latDeg;
        got.tz = want.tz;
        ComputeScenario(got);
        // CharClose takes the larger of 1e-12 * max(1, |got|, |want|) and the supplied floor.
        // CMP uses fitTol for values derived from the Sun and Moon fits. For rise, set and new
        // moon times, the 1e-4 s floor in CMP_INSTANT sets the tolerance when both times are
        // within 1e8 s of the engine epoch. These tolerances admit last-bit differences between
        // builds (native and WebAssembly), while any real change still fails.
        constexpr double kInstantTol = 1e-4;
#define CMP(field)                                                                                           \
    do {                                                                                                     \
        INFO(Str("%s." #field ": got %.17g want %.17g", want.name, (double)got.field, (double)want.field));  \
        CHECK(CharClose(got.field, want.field, fitTol(want.field)));                                         \
    } while (0)
#define CMP_INSTANT(field)                                                                                   \
    do {                                                                                                     \
        INFO(Str("%s." #field ": got %.17g want %.17g", want.name, (double)got.field, (double)want.field));  \
        CHECK(CharClose(got.field, want.field, kInstantTol));                                                \
    } while (0)
        CMP(moonLon);
        CMP(moonLat);
        CMP(moonDistKm);
        CMP(moonRa);
        CMP(moonDec);
        CMP(sunLon);
        CMP(sunDistKm);
        CMP(elong);
        CMP(elongPrecise);
        CMP(phaseFraction);
        CMP(illumFraction);
        CMP(ageDays);
        CMP(earthshine);
        CHECK(CharClose(got.gmst, want.gmst)); // the clock does not use the fits
        CHECK(CharClose(got.lmst, want.lmst));
        CMP(sunAlt);
        CMP(sunAz);
        CMP(moonAlt);
        CMP(moonAz);
        CMP(brightLimb);
        CMP_INSTANT(sunRise);
        CMP_INSTANT(sunSet);
        CMP_INSTANT(moonRise);
        CMP_INSTANT(moonSet);
        CMP_INSTANT(newMoon);
        CMP(moonSemidiam);
        CMP(sunSemidiam);
        CMP_INSTANT(tithiStart);   // phase events found to within 0.01 s, like newMoon
        CMP_INSTANT(tithiEnd);
        CMP_INSTANT(civilBegin);
        CMP_INSTANT(civilEnd);
        CMP_INSTANT(upperTransit);
        CMP_INSTANT(lowerTransit);
#undef CMP
#undef CMP_INSTANT
        INFO(Str("%s.lunarDay: got %d want %d", want.name, got.lunarDay, want.lunarDay));
        CHECK(got.lunarDay == want.lunarDay);
        INFO(Str("%s.octant: got %d want %d", want.name, got.octant, want.octant));
        CHECK(got.octant == want.octant);
        INFO(Str("%s.usnoName: got %d want %d", want.name, got.usnoName, want.usnoName));
        CHECK(got.usnoName == want.usnoName);
        INFO(Str("%s.usnoPercent: got %d want %d", want.name, got.usnoPercent, want.usnoPercent));
        CHECK(got.usnoPercent == want.usnoPercent);
        INFO(Str("%s.tithi: got %d want %d", want.name, got.tithi, want.tithi));
        CHECK(got.tithi == want.tithi);
        INFO(Str("%s.dayAstronomical: got %d want %d", want.name, got.dayAstronomical, want.dayAstronomical));
        CHECK(got.dayAstronomical == want.dayAstronomical);
        INFO(Str("%s.dayAstrological: got %d want %d", want.name, got.dayAstrological, want.dayAstrological));
        CHECK(got.dayAstrological == want.dayAstrological);
    }
}

TEST_CASE("characterization_phase_sequence_matches_snapshot", "[char]") {
    constexpr int n = (int)(sizeof(kCharPhasesFrom2026) / sizeof(kCharPhasesFrom2026[0]));
    CharPhaseEvent got[n];
    CHECK(ComputePhaseSequence(Eng(2026, 1, 1), n, got) == n);
    for (int i = 0; i < n; ++i) {
        INFO(Str("phase[%d].when: got %.17g want %.17g", i, got[i].when, kCharPhasesFrom2026[i].when));
        CHECK(CharClose(got[i].when, kCharPhasesFrom2026[i].when));
        CHECK(got[i].kind == kCharPhasesFrom2026[i].kind);
    }
}

TEST_CASE("characterization_zodiac_sequence_matches_snapshot", "[char]") {
    constexpr int n = (int)(sizeof(kCharZodiacFromMar2026) / sizeof(kCharZodiacFromMar2026[0]));
    CharZodiacEvent got[n];
    CHECK(ComputeZodiacSequence(Eng(2026, 3, 1), n, got) == n);
    for (int i = 0; i < n; ++i) {
        INFO(Str("zodiac[%d].when: got %.17g want %.17g", i, got[i].when, kCharZodiacFromMar2026[i].when));
        CHECK(CharClose(got[i].when, kCharZodiacFromMar2026[i].when));
        CHECK(CharClose(got[i].lonDeg, kCharZodiacFromMar2026[i].lonDeg));
    }
}

TEST_CASE("characterization_octant_sequence_matches_snapshot", "[char]") {
    constexpr int n = (int)(sizeof(kCharOctantsFrom2026) / sizeof(kCharOctantsFrom2026[0]));
    CharOctantEvent got[n];
    CHECK(ComputeOctantSequence(Eng(2026, 1, 1), n, got) == n);
    for (int i = 0; i < n; ++i) {
        INFO(Str("octant[%d].when: got %.17g want %.17g", i, got[i].when, kCharOctantsFrom2026[i].when));
        CHECK(CharClose(got[i].when, kCharOctantsFrom2026[i].when));
        CHECK(got[i].octant == kCharOctantsFrom2026[i].octant);
    }
    double when = 0;
    CHECK(mdcNextMoonLongitude(Eng(2026, 2, 1), 123.456 * kDeg, &when) == 0);
    CHECK(CharClose(when, kCharCrossing123p456From2026Feb));
}

TEST_CASE("characterization_nextrise_daystart_match_snapshot", "[char]") {
    {
        double nr = 0, ds = 0;
        CHECK(mdcMoonNextRise(Eng(2026, 1, 20, 12), 0.0, 51.48 * kDeg, &nr) == 0);
        CHECK(mdcNextLunarDayStart(Eng(2026, 1, 20, 12), 0.0, 51.48 * kDeg, &ds) == 0);
        CHECK(CharClose(nr, kCharNextRiseGreenwich));
        CHECK(CharClose(ds, kCharDayStartGreenwich));
    }
    {
        double nr = 0, ds = 0;
        CHECK(mdcMoonNextRise(Eng(2026, 1, 1, 12), 18.9560 * kDeg, 69.6496 * kDeg, &nr) == 0);
        CHECK(mdcNextLunarDayStart(Eng(2026, 1, 1, 12), 18.9560 * kDeg, 69.6496 * kDeg, &ds) == 0);
        CHECK(CharClose(nr, kCharNextRiseTromsoJan));
        CHECK(CharClose(ds, kCharDayStartTromsoJan));
    }
}

TEST_CASE("characterization_astro_matches_snapshot", "[char][astro]") {
    // The rows of kCharAstro follow the order of kCharScenarios.
    static_assert(std::size(kCharAstro) == std::size(kCharScenarios), "one astro row per scenario");
    for (std::size_t i = 0; i < std::size(kCharScenarios); ++i) {
        const CharScenario& s = kCharScenarios[i];
        const CharAstro& want = kCharAstro[i];
        CharAstro got{};
        ComputeAstro(s, got);
        INFO(s.name);
        for (auto [g, w] :
             {std::pair{got.gast, want.gast}, std::pair{got.dpsi, want.dpsi}, std::pair{got.deps, want.deps},
              std::pair{got.trueObl, want.trueObl}, std::pair{got.ramc, want.ramc},
              std::pair{got.asc, want.asc}, std::pair{got.mc, want.mc}}) {
            INFO(Str("got %.17g want %.17g", g, w));
            CHECK(CharClose(g, w));
        }
        for (std::size_t k = 0; k < 12; ++k) {
            INFO(Str("cusp %zu", k + 1));
            CHECK(CharClose(got.placidus[k], want.placidus[k]));
            CHECK(CharClose(got.porphyry[k], want.porphyry[k]));
            CHECK(CharClose(got.wholeSign[k], want.wholeSign[k]));
        }
        CHECK(got.placidusUsed == want.placidusUsed);
    }
}

TEST_CASE("characterization_astro_points_match_snapshot", "[char][astro]") {
    static_assert(std::size(kCharAstroPoints) == std::size(kCharScenarios), "one row per scenario");
    for (std::size_t i = 0; i < std::size(kCharScenarios); ++i) {
        const CharAstroPoints& want = kCharAstroPoints[i];
        CharAstroPoints got{};
        ComputeAstroPoints(kCharScenarios[i], got);
        INFO(Str("%s: true node got %.17g want %.17g, rate got %.17g want %.17g", kCharScenarios[i].name,
                 got.trueNode, want.trueNode, got.trueNodeRate, want.trueNodeRate));
        CHECK(CharClose(got.ayanamsa, want.ayanamsa));
        CHECK(CharClose(got.meanNode, want.meanNode));
        CHECK(CharClose(got.meanNodeRate, want.meanNodeRate));
        // The Moon's orbital plane normal h = r x v determines the true node's longitude.
        // The longitude rate uses both h and its derivative dh/dt = r x a. Central differences
        // for v and a can amplify rounding differences between builds.
        CHECK(CharClose(got.trueNode, want.trueNode, 1e-9));
        CHECK(CharClose(got.trueNodeRate, want.trueNodeRate, 1e-7));
        CHECK(CharClose(got.meanApogee, want.meanApogee));
        CHECK(CharClose(got.meanApogeeRate, want.meanApogeeRate, 1e-10));
        CHECK(CharClose(got.osculatingApogee, want.osculatingApogee, 1e-8));
        CHECK(CharClose(got.osculatingApogeeRate, want.osculatingApogeeRate, 1e-6));
    }
}

TEST_CASE("characterization_astro_crossings_match_snapshot", "[char][astro]") {
    std::array<double, 16> got{};
    ComputeAstroCrossings(Eng(2026, 1, 1), got);
    static_assert(std::size(kCharAstroCrossingsFrom2026) == 16, "one value per crossing");
    for (std::size_t k = 0; k < got.size(); ++k) {
        INFO(Str("crossing %zu: got %.17g want %.17g", k, got[k], kCharAstroCrossingsFrom2026[k]));
        CHECK(CharClose(got[k], kCharAstroCrossingsFrom2026[k]));
    }
}

TEST_CASE("characterization_moon_transits", "[char]") {
    std::array<double, 11> got{};
    REQUIRE(ComputeMoonTransits(got));
    static_assert(std::size(kCharMoonTransits) == got.size());
    for (std::size_t k = 0; k < got.size(); ++k) {
        CAPTURE(k);
        CHECK(CharClose(got[k], kCharMoonTransits[k]));
    }
}

TEST_CASE("characterization_fagan_bradley", "[char]") {
    std::array<double, 57> got{};
    REQUIRE(ComputeFagan(got));
    static_assert(std::size(kCharFagan) == got.size());
    for (std::size_t i=0; i<got.size(); ++i) {
        CAPTURE(i);
        const auto j=i%19;
        if (j==1 || j==8 || j==11 || j>=16) CHECK(got[i]==kCharFagan[i]);
        else CHECK(CharClose(got[i],kCharFagan[i],j<4 ? 1e-12 : 1e-4));
    }
}

TEST_CASE("characterization_lot_of_fortune", "[char]") {
    std::array<double, 12> got{};
    REQUIRE(ComputeFortune(got));
    static_assert(std::size(kCharFortune) == got.size());
    for (std::size_t i=0; i<got.size(); i+=2) {
        CAPTURE(i);
        // Use the same fit tolerance as CMP for the Sun and Moon longitudes.
        CHECK(CharClose(got[i],kCharFortune[i],fitTol(kCharFortune[i])));
        CHECK(got[i+1]==kCharFortune[i+1]);
    }
}

TEST_CASE("characterization_house_numbers", "[char]") {
    std::array<int, 8> got{};
    REQUIRE(ComputeHouseNumbers(got));
    static_assert(std::size(kCharHouseNumbers) == got.size());
    for (std::size_t i=0; i<got.size(); ++i) CHECK(got[i]==kCharHouseNumbers[i]);
}

TEST_CASE("characterization_void_intervals", "[char]") {
    std::array<double, 20> got{};
    REQUIRE(ComputeVoidIntervals(got));
    static_assert(std::size(kCharVoidIntervals) == got.size());
    for (std::size_t i=0; i<got.size(); ++i) {
        CAPTURE(i);
        const double want=kCharVoidIntervals[i];
        if (i%5<2) CHECK(CharClose(got[i],want,1e-4));
        else CHECK(got[i]==want);
    }
}

TEST_CASE("characterization_sign_intervals", "[char]") {
    std::array<double, 57> got{};
    REQUIRE(ComputeSignIntervals(got));
    static_assert(std::size(kCharSignIntervals) == got.size());
    for (std::size_t i=0; i<got.size(); ++i) {
        CAPTURE(i);
        const double want=kCharSignIntervals[i];
        if (i%3==0) CHECK(got[i]==want);
        else if (i<45 && i%9<3) CHECK(CharClose(got[i],want));
        else CHECK(CharClose(got[i],want,1e-4)); // CMP_INSTANT
    }
}

TEST_CASE("characterization_previous_sun_crossings", "[char]") {
    std::array<double, 18> got{};
    REQUIRE(ComputePreviousSunCrossings(got));
    static_assert(std::size(kCharPreviousSunCrossings) == got.size());
    for (std::size_t k = 0; k < got.size(); ++k) {
        CAPTURE(k);
        const double want = kCharPreviousSunCrossings[k];
        if (k % 6 == 5) CHECK(got[k] == want);
        else CHECK(CharClose(got[k], want, 1e-4)); // CMP_INSTANT
    }
}

TEST_CASE("characterization_apogee_directions", "[char]") {
    std::array<double, 18> got{};
    REQUIRE(ComputeApogeeDirections(got));
    static_assert(std::size(kCharApogeeDirections) == got.size());
    for (std::size_t k = 0; k < got.size(); ++k) {
        CAPTURE(k);
        const double want = kCharApogeeDirections[k];
        REQUIRE(std::isfinite(got[k]));
        // The osculating state uses a velocity from differenced fitted
        // positions. Use the same floors as the apogee elements above for
        // the position and the further centred difference for rate.
        const double floor = (k % 6 < 3) ? (k % 6 == 2 ? 1e-10 : 0.) :
                             (k % 6 == 5 ? 1e-6 : 1e-8);
        CHECK(CharClose(got[k], want, floor));
    }
}

TEST_CASE("characterization_moon_phase_angles", "[char]") {
    std::array<double, 4> got{};
    REQUIRE(ComputeMoonPhaseAngles(got));
    static_assert(std::size(kCharMoonPhaseAngles) == got.size());
    for (std::size_t k = 0; k < got.size(); ++k) {
        CAPTURE(k);
        // The physical angle uses the fitted Sun and Moon, as in CMP.
        REQUIRE(std::isfinite(got[k]));
        CHECK(CharClose(got[k], kCharMoonPhaseAngles[k], fitTol(kCharMoonPhaseAngles[k])));
    }
}

TEST_CASE("characterization_moon_orientation", "[char]") {
    std::array<double, 18> got{};
    REQUIRE(ComputeMoonOrientation(got));
    static_assert(std::size(kCharMoonOrientation) == got.size());
    for (std::size_t k = 0; k < got.size(); ++k) {
        CAPTURE(k);
        // The four subpoint coordinates and ordinary-site angle use the
        // same fitTol as CMP for fitted Sun and Moon positions. The sixth
        // field is the angle at the sublunar point, which must be NaN.
        const double want = kCharMoonOrientation[k];
        if (k % 6 == 5) {
            CHECK(std::isnan(want));
            CHECK(std::isnan(got[k]));
        } else {
            REQUIRE(std::isfinite(want));
            REQUIRE(std::isfinite(got[k]));
            CHECK(CharClose(got[k], want, fitTol(want)));
        }
    }
}

TEST_CASE("characterization_complete_lunar_days", "[char]") {
    std::array<double, 9> got{};
    REQUIRE(ComputeLunarIntervals(got));
    static_assert(std::size(kCharLunarIntervals) == got.size());
    for (std::size_t k = 0; k < got.size(); ++k) {
        CAPTURE(k);
        CHECK(CharClose(got[k], kCharLunarIntervals[k], k%3 == 0 ? 0.0 : 1e-11));
    }
}

TEST_CASE("characterization_moon_elongations", "[char]") {
    std::array<double, 20> got{};
    ComputeMoonElongations(got);
    static_assert(std::size(kCharMoonElongations) == got.size());
    for (std::size_t k = 0; k < got.size(); ++k) {
        CAPTURE(k);
        CHECK(CharClose(got[k], kCharMoonElongations[k]));
    }
}

TEST_CASE("characterization_moon_apsides", "[char]") {
    std::array<double, 36> got{};
    ComputeMoonApsides(got);
    static_assert(std::size(kCharMoonApsides) == got.size());
    for (std::size_t k = 0; k < got.size(); ++k) {
        CAPTURE(k);
        // The distance is flat at its extreme, so rounding moves the time by up to 5 ms between builds.
        CHECK(CharClose(got[k], kCharMoonApsides[k], k % 3 == 0 ? .02 : k % 3 == 1 ? 0.0 : 5e-6));
    }
}

TEST_CASE("characterization_calendar", "[char]") {
    std::array<double, 32> got{};
    ComputeCalendar(got);
    static_assert(std::size(kCharCalendar) == got.size());
    for (std::size_t k = 0; k < got.size(); ++k) {
        CAPTURE(k);
        CHECK(CharClose(got[k], kCharCalendar[k], 1e-11));
    }
}

TEST_CASE("characterization_local_solar_eclipses", "[char][astro]") {
    std::array<double, 72> got{};
    ComputeSolarLocal(got);
    static_assert(std::size(kCharSolarLocal) == got.size());
    for (std::size_t k = 0; k < got.size(); ++k) {
        CAPTURE(k);
        CHECK(CharClose(got[k], kCharSolarLocal[k], 1e-8));
    }
}

TEST_CASE("characterization_lunar_contacts_and_visibility", "[char][astro]") {
    std::array<double, 54> got{};
    ComputeLunarDetails(got);
    static_assert(std::size(kCharLunarDetails) == got.size());
    for (std::size_t k = 0; k < got.size(); ++k) {
        CAPTURE(k);
        CHECK(CharClose(got[k], kCharLunarDetails[k], k % 18 < 3 ? 1e-9 : 1e-8));
    }
}

TEST_CASE("characterization_astro_eclipses_match_snapshot", "[char][astro]") {
    std::array<double, 16> got{};
    ComputeAstroEclipses(Eng(2026, 1, 1), got);
    static_assert(std::size(kCharAstroEclipsesFrom2026) == 16, "four lunar and four solar (peak, kind)");
    for (std::size_t k = 0; k < got.size(); ++k) {
        INFO(Str("value %zu: got %.17g want %.17g", k, got[k], kCharAstroEclipsesFrom2026[k]));
        CHECK(CharClose(got[k], kCharAstroEclipsesFrom2026[k]));
    }
}

TEST_CASE("characterization_planets_match_snapshot", "[char][planets]") {
    std::array<double, 144> got{};
    ComputePlanets(got);
    static_assert(std::size(kCharPlanets) == 144, "16 values per body, 9 bodies");
    for (std::size_t k = 0; k < got.size(); ++k) {
        INFO(Str("body %zu value %zu: got %.17g want %.17g", k / 16, k % 16, got[k], kCharPlanets[k]));
        // Values 8 and 10-13 are instants the solvers bracket to 1 s (stations, shadow crossings):
        // another build stops at another point of that bracket.
        const std::size_t v = k % 16;
        const bool instant = v == 8 || (v >= 10 && v <= 13);
        CHECK(CharClose(got[k], kCharPlanets[k], instant ? 1.0 : 0.0));
    }
}

TEST_CASE("characterization_asteroids_match_snapshot", "[char][planets][asteroids]") {
    std::array<double, 72> got{};
    ComputeAsteroids(got);
    static_assert(std::size(kCharAsteroids) == 72);
    for (std::size_t k = 0; k < got.size(); ++k) {
        const auto i = k % 18;
        const bool station = i == 4 || i == 6 || (i >= 9 && i <= 12);
        const double tol = station ? 1.0 : (i == 15 || i == 16) ? 0.0001 : 0.;
        CHECK(CharClose(got[k], kCharAsteroids[k], tol));
    }
}

TEST_CASE("characterization_annual_offsets_match_snapshot", "[char][astro]") {
    std::array<double, 18> got{};
    ComputeAnnualOffsets(got);
    static_assert(std::size(kCharAnnualOffsets) == 18);
    for (std::size_t k = 0; k < got.size(); ++k)
        CHECK(CharClose(got[k], kCharAnnualOffsets[k], k % 3 == 0 ? 0 : 0.0001));
}

TEST_CASE("characterization_moon_aspects_match_snapshot", "[char][planets]") {
    std::array<double, 12> got{};
    ComputeMoonAspects(got);
    static_assert(std::size(kCharMoonAspects) == 12);
    for (std::size_t k = 0; k < got.size(); ++k)
        CHECK(CharClose(got[k], kCharMoonAspects[k], k % 3 == 0 ? 0.0001 : 0.0));
}

TEST_CASE("characterization_planet_ingress_match_snapshot", "[char][planets]") {
    std::array<double, 108> got{};
    ComputePlanetIngress(got);
    static_assert(std::size(kCharPlanetIngress) == 108, "9 bodies x 2 starts x 2 crossings x 3 values");
    for (std::size_t k = 0; k < got.size(); ++k) {
        INFO(Str("crossing %zu value %zu: got %.17g want %.17g", k / 3, k % 3, got[k], kCharPlanetIngress[k]));
        // Value 0 of each is an instant the solver brackets to 1 s; the sign and direction are exact.
        CHECK(CharClose(got[k], kCharPlanetIngress[k], k % 3 == 0 ? 1.0 : 0.0));
    }
}

TEST_CASE("characterization_planet_longitudes_match_snapshot", "[char][planets]") {
    std::array<double, 156> got{};
    ComputePlanetLongitudes(got);
    static_assert(std::size(kCharPlanetLongitudes) == got.size());
    for (std::size_t k = 0; k < got.size(); ++k) {
        CAPTURE(k);
        // Times are solved to 0.01 s.
        CHECK(CharClose(got[k], kCharPlanetLongitudes[k], k % 3 == 0 ? .02 : 0.0));
    }
}

TEST_CASE("characterization_sky_matches_snapshot", "[char][astro]") {
    static_assert(std::size(kCharSky) == std::size(kCharScenarios), "one sky row per scenario");
    for (std::size_t i = 0; i < std::size(kCharScenarios); ++i) {
        const auto& s = kCharScenarios[i];
        const auto& want = kCharSky[i];
        CharSky got{};
        INFO(s.name);
        REQUIRE(ComputeSky(s, got));
        CHECK(CharClose(got.last, want.last));
        CHECK(CharClose(got.nextRise, want.nextRise, 1e-4));
        CHECK(CharClose(got.nextDayStart, want.nextDayStart, 1e-4));
        CHECK(got.constellation == want.constellation);
        CHECK(got.sign == want.sign);
        CHECK(CharClose(got.offset, want.offset));
    }
}

TEST_CASE("characterization_zodiac_crossings_match_snapshot", "[char][astro]") {
    static_assert(std::size(kCharZodiacCrossings) == std::size(kCharZodiacDates), "one row per date");
    for (std::size_t i = 0; i < std::size(kCharZodiacDates); ++i) {
        const auto& want = kCharZodiacCrossings[i];
        CharZodiacCrossings got{};
        INFO(FmtUtc(kCharZodiacDates[i]));
        REQUIRE(ComputeZodiacCrossings(kCharZodiacDates[i], got));
        for (std::size_t k = 0; k < got.starts.size(); ++k) {
            INFO(Str("sign %zu", k));
            CHECK(CharClose(got.starts[k], want.starts[k]));
        }
        CHECK(CharClose(got.moon120, want.moon120));
        CHECK(CharClose(got.moonWhen, want.moonWhen));
        CHECK(got.moonSign == want.moonSign);
        CHECK(CharClose(got.sunWhen, want.sunWhen));
        CHECK(got.sunSign == want.sunSign);
    }
}

TEST_CASE("characterization_aspects_match_snapshot", "[char][astro]") {
    std::array<MdcAspect, 66> got{};
    int found = 0;
    REQUIRE(ComputeAspects(got, found));
    REQUIRE(found == static_cast<int>(std::size(kCharAspects)));
    for (int i = 0; i < found; ++i) {
        const auto& want = kCharAspects[i];
        INFO(Str("aspect %d", i));
        CHECK(got[i].a == want.a);
        CHECK(got[i].b == want.b);
        CHECK(got[i].rule == want.rule);
        CHECK(CharClose(got[i].orbRad, want.orbRad));
    }
}

TEST_CASE("characterization_phase_ranges_match_snapshot", "[char]") {
    CharPhaseRange ranges[2]{};
    static_assert(std::size(kCharPhaseRanges) == std::size(ranges), "month and open interval");
    REQUIRE(ComputePhaseRanges(ranges[0], ranges[1]));
    for (std::size_t i = 0; i < std::size(ranges); ++i) {
        const auto& got = ranges[i];
        const auto& want = kCharPhaseRanges[i];
        INFO(Str("range %zu", i));
        REQUIRE(got.count == want.count);
        for (int k = 0; k < got.count; ++k) {
            INFO(Str("phase %d", k));
            CHECK(CharClose(got.events[k].when, want.events[k].when));
            CHECK(got.events[k].kind == want.events[k].kind);
        }
    }
}
