// Check phase enumeration and compare event times with USNO's published UT minutes.
// For 2020–2030, check individual raw errors, their mean and RMS, and the outlier count.
// See “US Naval Observatory” in docs/accuracy.md for the full almanac comparison.
// Also check mdcPhaseUsno, USNO's day name, against USNO's one-day answers, mdcDayPhase against
// USNO's list of phases, mdcTithi against the tithi ends printed in the Indian Astronomical
// Ephemeris 2024-2027, and the Moon-Sun angle searches against JPL Horizons and the phase calls.
#include "testing.h"
#include "../src/mdc.h"
#include "../src/math/utils.h"
#include "../src/math/deltat.h"
#include "goldens/horizons_aspects.h"
#include "goldens/phase_angle.h"
#include "goldens/iae_tithi.h"
#include "goldens/usno_daynames.h"
#include "goldens/nasa_phases.h"
#include "goldens/usno_phases.h"
#include <algorithm>
#include <cmath>
#include <iterator>
#include <vector>

using Catch::Matchers::WithinAbs;

TEST_CASE("physical_phase_uses_horizons_43_at_earth_centre", "[phase]") {
    // TT is printed in the observer table. Recover the library input clock.
    // Both limits round the measured native and WebAssembly differences
    // on this direct sample up to the next thousandth of an arcsecond.
    double sum = 0, worstLit = 0;
    int n = 0;
    bool full = false, dark = false, quarter = false;
    for (const auto& row : phase_angle::kRows) {
        CAPTURE(row.jdTT, row.phiDeg, row.stoDeg);
        const double tt = row.jdTT - 2451545.;
        double ut = tt;
        for (int j=0; j<5; ++j) ut = tt - mdc::DeltaTSeconds(ut)/86400;
        REQUIRE(std::abs(mdc::TerrestrialTimeDays(ut) - tt)*86400 < .001);
        double angle;
        REQUIRE(mdcMoonPhaseAngle(ut*86400 + mdc::kEngineEpochToUtSeconds,&angle) == 0);
        REQUIRE((angle >= 0 && angle <= kPi));
        const double error = (angle/kDeg - row.phiDeg)*3600;
        CHECK(std::abs(error) < .668);
        // mdcPhaseInfo's lit fraction against the percent Horizons prints beside the angle.
        double turn, lit;
        REQUIRE(mdcPhaseInfo(ut*86400 + mdc::kEngineEpochToUtSeconds, &turn, &lit) == 0);
        worstLit = std::fmax(worstLit, std::abs(100*lit - row.percent));
        sum += error * error;
        ++n;
        full |= angle < kDeg;
        dark |= angle > 179*kDeg;
        quarter |= std::abs(angle-kPi/2) < kDeg;
    }
    CHECK((full && dark && quarter));
    CHECK(std::sqrt(sum/n) < .195);
    WARN(Str("lit percent against Horizons: worst %.5f points", worstLit));
    CHECK(worstLit < .0025);
}

TEST_CASE("physical_phase_covers_both_ends_and_checks_arguments", "[phase]") {
    double angle;
    for (double t : {mdc::kMinSupportedTimeSeconds, 0., mdc::kMaxSupportedTimeSeconds}) {
        REQUIRE(mdcMoonPhaseAngle(t,&angle) == 0);
        CHECK((angle >= 0 && angle <= kPi));
    }
    CHECK(mdcMoonPhaseAngle(0,nullptr) == 5);
    for (double t : {std::nan(""), mdc::kMinSupportedTimeSeconds-1, mdc::kMaxSupportedTimeSeconds+1})
        CHECK(mdcMoonPhaseAngle(t,&angle) == 5);
}

struct Event {
    double when;
    int kind;
};

// Enumerate once, padding the 2020–2030 sample at both ends.
static const std::vector<Event>& EngineEvents() {
    static std::vector<Event> ev = [] {
        std::vector<Event> v;
        for (const MdcPhaseEvent& e : PhasesInRange(Eng(2019, 12, 1), Eng(2031, 1, 31)))
            v.push_back({e.when, e.kind});
        return v;
    }();
    return ev;
}

static double UsnoEng(const UsnoPhase& p) {
    return Eng(p.year, p.month, p.day, p.hour, p.minute);
}

// Engine event matching a USNO row (same kind within 1 day), or nullptr.
static const Event* Match(const UsnoPhase& p) {
    const double t = UsnoEng(p);
    for (const auto& e : EngineEvents())
        if (e.kind == p.kind && std::fabs(e.when - t) < 86400.0) return &e;
    return nullptr;
}

TEST_CASE("phase_usno_2020_2030_raw_error_within_90_seconds", "[phase]") {
    // Allow ±1.5 minutes for the unrounded engine time minus the published USNO minute. USNO's
    // minute rounding alone contributes up to 30 s ("Published almanacs" in docs/accuracy.md).
    int matched = 0;
    for (int i = 0; i < kUsnoPhaseCount; ++i) {
        const UsnoPhase& p = kUsnoPhases[i];
        if (p.year < 2020) continue;
        INFO(Str("USNO %04d-%02d-%02d %02d:%02d kind %d", p.year, p.month, p.day, p.hour, p.minute, p.kind));
        const Event* e = Match(p);
        CHECK(e != nullptr);
        if (!e) continue;
        ++matched;
        const double errMin = (e->when - UsnoEng(p)) / 60.0;
        CHECK_THAT(errMin, InRange(-1.5, 1.5));
    }
    CHECK(matched == 545);
}

TEST_CASE("phase_usno_2020_2030_raw_error_statistics", "[phase]") {
    // Report the signed mean, RMS and number of raw errors exceeding five minutes in magnitude.
    double sum = 0, sumSq = 0;
    int n = 0, over5 = 0;
    for (int i = 0; i < kUsnoPhaseCount; ++i) {
        const UsnoPhase& p = kUsnoPhases[i];
        if (p.year < 2020) continue;
        const Event* e = Match(p);
        if (!e) continue;
        const double err = (e->when - UsnoEng(p)) / 60.0;
        sum += err;
        sumSq += err * err;
        ++n;
        if (std::fabs(err) > 5.0) ++over5;
    }
    CHECK(n == 545);
    const double mean = sum / n, rms = std::sqrt(sumSq / n);
    WARN(Str("phase err vs USNO: mean %+.2f min, RMS %.2f min, >5min: %d/%d", mean, rms, over5, n));

    // Regression limits for the sample, with mean and RMS in minutes.
    CHECK_THAT(mean, InRange(-0.2, 0.2));
    CHECK_THAT(rms, InRange(0.0, 0.45));
    CHECK(over5 == 0);
}

TEST_CASE("phase_range_first_matches_next_phase_before_anchor", "[phase]") {
    // Compare the first event in each range with the single-event lookup for starts
    // in 1960–1999, before the 2000-01-06 grid anchor. Both APIs call core::NextPhaseAfter.
    int checked = 0, mismatches = 0;
    for (int y = 1960; y < 2000; y += 3) {
        for (int mo = 1; mo <= 12; ++mo) {
            for (int d : {3, 11, 19, 27}) {
                const double start = Eng(y, mo, d, 7);
                double w2 = 0;
                int k2 = -1;
                if (mdcNextPhaseAfter(start, &w2, &k2) != 0) continue;
                const auto evs = PhasesInRange(start, start + 60 * 86400.0);
                if (evs.empty()) continue;
                const double w1 = evs.front().when;
                const int k1 = evs.front().kind;
                ++checked;
                INFO(Str("start %s: range-first kind %d at %s, next-after kind %d at %s",
                         FmtUtc(start).c_str(), k1, FmtUtc(w1).c_str(), k2, FmtUtc(w2).c_str()));
                const bool ok = (k1 == k2) && std::fabs(w1 - w2) < 120.0;
                CHECK(ok);
                if (!ok) ++mismatches;
            }
        }
    }
    CHECK(checked >= 600);
    CHECK(mismatches == 0);
}

TEST_CASE("phase_pre2000_enumeration_1997", "[phase]") {
    std::vector<Event> got;
    for (const MdcPhaseEvent& e : PhasesInRange(Eng(1997, 9, 1), Eng(1997, 12, 1)))
        got.push_back({e.when, e.kind});
    int checked = 0;
    for (int i = 0; i < kUsnoPhaseCount; ++i) {
        const UsnoPhase& p = kUsnoPhases[i];
        if (p.year != 1997 || p.month < 9 || p.month > 11) continue;
        const double t = UsnoEng(p);
        bool found = false;
        for (const auto& e : got)
            if (e.kind == p.kind && std::fabs(e.when - t) <= 90.0) {
                found = true;
                break;
            }
        INFO(Str("1997 phase %02d-%02d %02d:%02d kind %d", p.month, p.day, p.hour, p.minute, p.kind));
        CHECK(found);
        ++checked;
    }
    CHECK(checked == 13); // USNO lists 13 phases in Sep-Nov 1997
}

TEST_CASE("phase_kinds_cycle_and_spacing", "[phase]") {
    const auto& ev = EngineEvents();
    CHECK(ev.size() >= 545);
    for (size_t i = 1; i < ev.size(); ++i) {
        CHECK((ev[i].kind - ev[i - 1].kind + 4) % 4 == 1);
        CHECK_THAT((ev[i].when - ev[i - 1].when) / 86400.0, InRange(6.4, 8.4));
    }
}

TEST_CASE("phase_solver_converges_on_engine_elongation", "[phase]") {
    // For early 2026, check that the engine's elongation at each event is within
    // 0.01° of the phase target, accounting for wraparound at 360°. This checks the root finder
    // against the library's own positions, separately from any published almanac.
    int n = 0;
    for (const auto& e : EngineEvents()) {
        if (e.when < Eng(2026, 1, 1) || e.when > Eng(2026, 4, 1)) continue;
        CHECK_THAT(std::remainder(ElongationDegAt(e.when) - e.kind * 90.0, 360.0), WithinAbs(0.0, 0.01));
        ++n;
    }
    CHECK(n >= 11);
}

// ---- First event by start time ----------------------------------------------------------

// Group starts by the nearest mean quarter on an eight-quarter grid.
// With the anchor at index 0, index 4 marks every other mean new moon.
static int SeedIndexMod8(double start) {
    const double m = (start - kFirstNewMoonEng) / kSynodicMonthSec;
    return (int)std::abs(std::lround(4 * m) % 8);
}

TEST_CASE("phase_first_event_for_seed_indices_other_than_4", "[phase]") {
    // Compare the first event from each sampled start with the full enumeration.
    const auto& ev = EngineEvents();
    int checked = 0;
    for (size_t i = 0; i < ev.size(); i += 7) {
        for (double off : {60.0, 6 * 3600.0, 2 * 86400.0}) {
            const double start = ev[i].when - off;
            if (SeedIndexMod8(start) == 4) continue; // Sample index 4 separately.
            const Event* expect = nullptr;
            for (const auto& e : ev)
                if (e.when >= start) {
                    expect = &e;
                    break;
                }
            if (!expect) continue;
            const auto evs = PhasesInRange(start, start + 40 * 86400.0);
            REQUIRE_FALSE(evs.empty());
            const double when = evs.front().when;
            const int kind = evs.front().kind;
            INFO(Str("start %s: got kind %d %s, expected kind %d %s", FmtUtc(start).c_str(), kind,
                     FmtUtc(when).c_str(), expect->kind, FmtUtc(expect->when).c_str()));
            CHECK((std::fabs(when - expect->when) < 90 && kind == expect->kind));
            ++checked;
        }
    }
    CHECK(checked >= 150);
}

TEST_CASE("phase_new_moon_is_first_for_seed_index_4", "[phase]") {
    // Start one minute before each new moon and keep starts with seed index 4.
    // The first event in each range should be that same new moon.
    const auto& ev = EngineEvents();
    int checked = 0;
    for (const auto& e : ev) {
        if (e.kind != 0) continue;
        const double start = e.when - 60.0;
        if (SeedIndexMod8(start) != 4) continue;
        const auto evs = PhasesInRange(start, start + 40 * 86400.0);
        REQUIRE_FALSE(evs.empty());
        const double when = evs.front().when;
        const int kind = evs.front().kind;
        INFO(Str("start %s -> kind %d at %s", FmtUtc(start).c_str(), kind, FmtUtc(when).c_str()));
        CHECK(kind == 0);
        CHECK_THAT(when, WithinAbs(e.when, 90.0));
        ++checked;
    }
    CHECK(checked >= 30);
}

// Sample four offsets before every third event without filtering by seed index.
TEST_CASE("phase_first_event_is_always_the_next_one", "[phase]") {
    const auto& ev = EngineEvents();
    int checked = 0;
    for (size_t i = 0; i < ev.size(); i += 3) {
        for (double off : {60.0, 3 * 3600.0, 1.5 * 86400.0, 6.0 * 86400.0}) {
            const double start = ev[i].when - off;
            const Event* expect = nullptr;
            for (const auto& e : ev)
                if (e.when >= start) { expect = &e; break; }
            if (!expect) continue;
            const auto evs = PhasesInRange(start, start + 40 * 86400.0);
            REQUIRE_FALSE(evs.empty());
            const double when = evs.front().when;
            const int kind = evs.front().kind;
            INFO(Str("start %s: got kind %d %s, expected kind %d %s", FmtUtc(start).c_str(), kind,
                     FmtUtc(when).c_str(), expect->kind, FmtUtc(expect->when).c_str()));
            CHECK(kind == expect->kind);
            CHECK_THAT(when, WithinAbs(expect->when, 90.0));
            ++checked;
        }
    }
    CHECK(checked >= 400);
}

TEST_CASE("phase_padded_range_finds_new_moon_after_original_start", "[phase]") {
    // Begin enumeration 40 days early and discard events before the original start.
    // The first remaining event should be the selected new moon.
    const auto& ev = EngineEvents();
    int checked = 0;
    for (const auto& e : ev) {
        if (e.kind != 0 || checked >= 5) continue;
        const double start = e.when - 60.0;
        if (SeedIndexMod8(start) != 4) continue;
        const double m = (start - kFirstNewMoonEng) / kSynodicMonthSec;
        // Keep index 4 starts in the first half of a mean lunation, where m rounds down.
        if (std::floor(m) != (double)std::lround(m)) continue;
        double firstAtOrAfter = 0;
        int kindAtOrAfter = -1;
        for (const MdcPhaseEvent& e : PhasesInRange(start - 40 * 86400.0, start + 40 * 86400.0)) {
            if (e.when >= start && kindAtOrAfter < 0) {
                firstAtOrAfter = e.when;
                kindAtOrAfter = e.kind;
            }
        }
        CHECK(kindAtOrAfter == 0);
        CHECK_THAT(firstAtOrAfter, WithinAbs(e.when, 1.0));
        ++checked;
    }
    CHECK(checked == 5);
}

// ---- contract ---------------------------------------------------------------------------

TEST_CASE("phase_enumerate_rejects_empty_range", "[phase]") {
    // With otherwise valid arguments, equal or reversed endpoints give InvalidDate.
    // tests/api_tests.cpp checks that a full buffer gives count == capacity.
    MdcPhaseEvent buf[4];
    int count = -1;
    CHECK(mdcPhasesInRange(1000.0, 1000.0, buf, 4, &count) == 3);
    CHECK(mdcPhasesInRange(1000.0, 999.0, buf, 4, &count) == 3);
}

// Compare predicted phase times with USNO for 2055, 2070, 2085 and 2100.
// The library uses the Espenak–Meeus ΔT. The growing difference comes from the predicted clock,
// not the sky: DE441 on the same clock differs from USNO by about the same amount. USNO does not
// publish the effective ΔT for these tables. See “ΔT and calendar time” in docs/accuracy.md.
TEST_CASE("phase_usno_far_year_mean_error_and_minute_matches", "[phase]") {
    // For each year, bound the signed mean difference in seconds (engine minus USNO)
    // and set a minimum percentage of differences that round to zero minutes.
    struct Era { int year; double meanLo, meanHi; double minExactLo; };
    const Era eras[] = {
        {2055, -20.0, +10.0, 70.0},
        {2070, -55.0, -15.0, 10.0},
        {2085, -80.0, -30.0,  0.0},
        {2100, -110.0, -65.0, 0.0},
    };
    for (const Era& era : eras) {
        std::vector<double> errs;
        for (int i = 0; i < kUsnoPhaseFarCount; ++i) {
            const UsnoPhase& p = kUsnoPhasesFar[i];
            if (p.year != era.year) continue;
            const double want = Eng(p.year, p.month, p.day, p.hour, p.minute);
            double when = 0;
            int kind = -1;
            REQUIRE(mdcNextPhaseAfter(want - 6 * 3600.0, &when, &kind) == 0);
            if (kind != p.kind || std::fabs(when - want) > 3600.0) continue;
            errs.push_back(when - want);
        }
        REQUIRE(errs.size() > 40);
        double mean = 0;
        int exact = 0;
        for (double e : errs) {
            mean += e;
            if (std::fabs(std::round(e / 60.0)) < 0.5) ++exact;
        }
        mean /= (double)errs.size();
        const double pct = 100.0 * exact / (double)errs.size();
        INFO(Str("year %d: mean %+.1f s over %zu events, %.1f%% minute-exact", era.year, mean,
                 errs.size(), pct));
        CHECK(mean > era.meanLo);
        CHECK(mean < era.meanHi);
        CHECK(pct >= era.minExactLo);
    }
}

// Every phase of 1900-2100 against the UT minute NASA prints, the comparison published in docs/accuracy.md
// ("NAOJ, IMCCE and NASA phases"): 18.15 s RMS, 47.85 s at most, and 9,291 of 9,945 round to that minute.
// The rounding to a minute alone gives 17.3 s RMS.
TEST_CASE("phase_nasa_1900_2100_within_a_minute_of_the_printed_time", "[phase]") {
    const double start = Eng(1900, 1, 1);
    double t = start, square = 0, worst = 0;
    int kind = nasa_phases::kFirstKind, sameMinute = 0;
    for (const int minutes : nasa_phases::kMinutes) {
        double when = 0;
        int found = -1;
        REQUIRE(mdcNextPhaseAfter(t, &when, &found) == 0);
        const double late = when - (start + minutes * 60.0);
        INFO(Str("phase %d printed at minute %d of 1900-2100, library %+.2f s later", kind, minutes, late));
        REQUIRE(found == kind); // no phase is missing or extra
        REQUIRE(std::fabs(late) < 60.0);
        square += late * late;
        worst = std::max(worst, std::fabs(late));
        sameMinute += late >= -30.0 && late < 30.0;
        kind = (kind + 1) % 4;
        t = when + 60.0;
    }
    const double count = (double)std::size(nasa_phases::kMinutes);
    CHECK(count == 9945);
    CHECK_THAT(std::sqrt(square / count), InRange(18.14, 18.16));
    CHECK_THAT(worst, InRange(47.84, 47.86));
    CHECK(sameMinute == 9291);
}

// USNO's day names come from the lit percent at local noon. Every row of the generated file is
// one USNO answer. The library's name must match on every row. Its percent must match too, except
// where its unrounded percent lies within kBoundaryBand percentage points of a rounding boundary:
// 1842-02-15 gives 21.5001 against USNO's 21, the only such day among the 1,694 (measured).
TEST_CASE("phase_usno_day_names_match_usno", "[phase]") {
    constexpr double kBoundaryBand = 0.001;
    int wrongPercent = 0, wrongName = 0;
    for (int i = 0; i < kUsnoDayNameCount; ++i) {
        const UsnoDayName& r = kUsnoDayNames[i];
        // Local noon of the civil day at its UTC offset.
        const double noon = Eng(r.year, r.month, r.day, 12) - r.utcOffset * 3600.0;
        int phase = -1, percent = -1;
        double fraction = 0, lit = 0;
        REQUIRE(mdcPhaseUsno(noon, &phase, &percent) == 0);
        REQUIRE(mdcPhaseInfo(noon, &fraction, &lit) == 0);
        INFO(Str("%04d-%02d-%02d at UTC%+d: USNO %d%% name %d, library %d%% (%.6f) name %d", r.year,
                 r.month, r.day, r.utcOffset, r.percent, r.name, percent, lit * 100, phase));
        if (percent != r.percent) {
            ++wrongPercent;
            CHECK(std::fabs(lit * 100 - r.percent) <= 0.5 + kBoundaryBand);
        }
        wrongName += phase != r.name;
    }
    CHECK(kUsnoDayNameCount == 1694);
    CHECK(wrongPercent <= 1);
    CHECK(wrongName == 0);
}

// The percent is mdcPhaseInfo's lit fraction rounded, and the name follows it and the side of
// the elongation, whatever the instant.
TEST_CASE("phase_usno_name_follows_percent_and_side", "[phase]") {
    int seen[8] = {};
    for (int i = 0; i < 20000; ++i) {
        const double t = Eng(2000, 1, 1) + i * 7919.0;   // 20,000 instants 2.2 h apart, about 5 years
        int phase = -1, percent = -1;
        double fraction = 0, lit = 0;
        REQUIRE(mdcPhaseUsno(t, &phase, &percent) == 0);
        REQUIRE(mdcPhaseInfo(t, &fraction, &lit) == 0);
        const bool waxing = fraction < 0.5;
        INFO(Str("t %.1f: %d%% name %d, lit %.6f fraction %.6f", t, percent, phase, lit, fraction));
        REQUIRE(percent == (int)std::lround(lit * 100));
        int want;
        if (percent == 0) want = 0;
        else if (percent == 100) want = 4;
        else if (percent == 50) want = waxing ? 2 : 6;
        else if (percent < 50) want = waxing ? 1 : 7;
        else want = waxing ? 3 : 5;
        REQUIRE(phase == want);
        ++seen[phase];
    }
    for (int k = 0; k < 8; ++k) CHECK(seen[k] > 0);
}

// At the four principal phases the percent is where the definition puts it, and the name is a
// neighbour of the phase: a quarter is at 50 percent only to the rounding, so its day can be
// named a crescent or a gibbous instead.
TEST_CASE("phase_usno_name_at_principal_phases", "[phase]") {
    for (const MdcPhaseEvent& e : PhasesInRange(Eng(2026, 1, 1), Eng(2028, 1, 1))) {
        int phase = -1, percent = -1;
        REQUIRE(mdcPhaseUsno(e.when, &phase, &percent) == 0);
        INFO(Str("%s: %d%% name %d", FmtUtc(e.when).c_str(), percent, phase));
        if (e.kind == 0) {
            CHECK(percent == 0);
            CHECK(phase == 0);
        } else if (e.kind == 2) {
            CHECK(percent >= 99);
            CHECK((phase == 4 || phase == 3 || phase == 5));
        } else {
            CHECK(percent >= 49);
            CHECK(percent <= 51);
            if (e.kind == 1) CHECK((phase >= 1 && phase <= 3));
            else CHECK((phase >= 5 && phase <= 7));
        }
    }
}

static int DayPhase(double from, double to, int system) {
    int phase = -1;
    REQUIRE(mdcDayPhase(from, to, system, &phase) == 0);
    return phase;
}

// Local calendar days around the phases of December 2026: first quarter 17 Dec 05:42 UTC, full
// moon 24 Dec 01:28 UTC and last quarter 30 Dec 18:59 UTC. The last column is mdcPhaseOctant at
// local noon, the phase of a moment, which can differ from both names of the day.
TEST_CASE("day_phase_names_local_days", "[phase]") {
    struct Row {
        const char* place;
        int utcOffset, year, month, day, astronomical, astrological, octantAtNoon;
    };
    const Row rows[] = {
        {"Los Angeles", -8, 2026, 12, 16, 2, 2, 1}, {"New York", -5, 2026, 12, 17, 2, 2, 2},
        {"London", 0, 2026, 12, 20, 3, 3, 2},       {"New York", -5, 2026, 12, 23, 4, 4, 3},
        {"London", 0, 2026, 12, 23, 3, 3, 3},       {"London", 0, 2026, 12, 24, 4, 4, 4},
        {"London", 0, 2026, 12, 26, 5, 4, 4},       {"London", 0, 2026, 12, 28, 5, 5, 5},
        {"Tokyo", 9, 2026, 12, 31, 6, 6, 6},        {"London", 0, 2027, 1, 5, 7, 7, 7},
    };
    for (const Row& r : rows) {
        const double from = Eng(r.year, r.month, r.day) - r.utcOffset * 3600.0, to = from + 86400;
        int octant = -1;
        REQUIRE(mdcPhaseOctant(from + 43200, &octant) == 0);
        INFO(Str("%s %04d-%02d-%02d", r.place, r.year, r.month, r.day));
        CHECK(DayPhase(from, to, MDC_DAY_PHASE_ASTRONOMICAL) == r.astronomical);
        CHECK(DayPhase(from, to, MDC_DAY_PHASE_ASTROLOGICAL) == r.astrological);
        CHECK(octant == r.octantAtNoon);
    }
}

// Every UT day of 2020-2030 against USNO's list of phases: the day of a printed phase has its
// name in both systems, and in the astronomical one every other day is the crescent or gibbous
// before the next printed phase.
TEST_CASE("day_phase_follows_usno_phase_list", "[phase]") {
    int next = 0, eventDays = 0, days = 0;
    while (kUsnoPhases[next].year < 2020) ++next;
    for (double from = Eng(2020, 1, 1); next < kUsnoPhaseCount; from += 86400) {
        const UsnoPhase& p = kUsnoPhases[next];
        const bool eventDay = from == Eng(p.year, p.month, p.day);
        INFO(Str("%s, next USNO phase %04d-%02d-%02d kind %d", FmtUtc(from).c_str(), p.year, p.month, p.day, p.kind));
        REQUIRE(from <= Eng(p.year, p.month, p.day));
        const int astronomical = DayPhase(from, from + 86400, 0), astrological = DayPhase(from, from + 86400, 1);
        REQUIRE(astronomical == (2 * p.kind + (eventDay ? 0 : 7)) % 8);
        if (eventDay) {
            REQUIRE(astrological == 2 * p.kind);
            ++eventDays;
            ++next;
        }
        ++days;
    }
    CHECK(eventDays == 545);
    CHECK(days > 4000);
}

// A phase or sector that begins exactly at midnight belongs to the day it starts, whatever the
// day's length, and one in the extra hour of a 25-hour day still names that day.
TEST_CASE("day_phase_counts_each_start_in_one_day", "[phase]") {
    int starts = 0;
    for (double from = Eng(2026, 1, 1); from < Eng(2036, 1, 1);) {
        double when = 0;
        int octant = -1;
        REQUIRE(mdcNextOctantAfter(from, &when, &octant) == 0);
        const int before = (octant + 7) % 8;
        const bool mainPhase = octant % 2 == 0;
        INFO(Str("octant %d begins %s", octant, FmtUtc(when).c_str()));
        for (double length : {1.0, 82800.0, 86400.0, 90000.0, 172800.0}) {
            REQUIRE(DayPhase(when - length, when, 1) == before);
            REQUIRE(DayPhase(when, when + length, 1) == octant);
            REQUIRE(DayPhase(when - length / 2, std::nextafter(when, INFINITY), 1) == octant);
            if (!mainPhase) continue;
            REQUIRE(DayPhase(when - length, when, 0) == before);
            REQUIRE(DayPhase(when, when + length, 0) == octant);
            REQUIRE(DayPhase(when - length / 2, std::nextafter(when, INFINITY), 0) == octant);
            REQUIRE(DayPhase(std::nextafter(when, INFINITY), when + length, 0) == octant + 1);
        }
        if (mainPhase) {
            const double midnight = when - 88200;   // 24.5 hours before
            for (int system : {0, 1}) {
                REQUIRE(DayPhase(midnight, midnight + 90000, system) == octant);
                REQUIRE(DayPhase(midnight + 90000, midnight + 176400, 0) == octant + 1);
            }
        }
        ++starts;
        from = when + 60;
    }
    CHECK(starts > 980);
}

// 20,000 windows of 1 second to 48 hours over all supported times. The expected names come from
// other calls: the phases listed in and around the window with the quarter of the cycle at its
// middle, and the sector in which the window ends.
TEST_CASE("day_phase_agrees_with_phase_calls_over_supported_times", "[phase]") {
    const double first = mdc::kMinSupportedTimeSeconds, last = mdc::kMaxSupportedTimeSeconds;
    int withPhase = 0, edge = 0;
    for (int i = 0; i < 20000; ++i) {
        const double length = 1 + std::fmod(i * 7919.0, 172800.0);
        const double from = first + 120 + (last - first - 172800 - 240) * (i + 0.5) / 20000, to = from + length;
        int expected = -1;
        for (const MdcPhaseEvent& e : PhasesInRange(from - 60, to + 60))
            if (e.when >= from && e.when < to) expected = 2 * e.kind;
        const bool mainPhase = expected >= 0;
        if (!mainPhase) {
            double turn = 0, lit = 0;
            REQUIRE(mdcPhaseInfo(from + length / 2, &turn, &lit) == 0);
            expected = 2 * (int)(turn * 4) + 1;
        }
        withPhase += mainPhase;
        INFO(Str("window %.3f + %.0f s", from, length));
        REQUIRE(DayPhase(from, to, 0) == expected);
        if (mainPhase) REQUIRE(DayPhase(from, to, 1) == expected);
        int atEnd = -1, after = -1;
        REQUIRE(mdcPhaseOctant(to - 0.3, &atEnd) == 0);
        REQUIRE(mdcPhaseOctant(to + 0.3, &after) == 0);
        if (atEnd != after) {   // the end of the window falls on the boundary itself
            ++edge;
            continue;
        }
        REQUIRE(DayPhase(from, to, 1) == atEnd);
    }
    CHECK(withPhase > 2000);
    CHECK(edge <= 1);
}

TEST_CASE("day_phase_accepts_days_at_the_limits_and_checks_arguments", "[phase]") {
    const double first = mdc::kMinSupportedTimeSeconds, last = mdc::kMaxSupportedTimeSeconds;
    int phase = -1;
    for (int system : {0, 1}) {
        for (double length : {1.0, 86400.0, 172800.0}) {
            REQUIRE(mdcDayPhase(first, first + length, system, &phase) == 0);
            CHECK((phase >= 0 && phase <= 7));
            REQUIRE(mdcDayPhase(last - length, last, system, &phase) == 0);
            CHECK((phase >= 0 && phase <= 7));
        }
        phase = 99;
        CHECK(mdcDayPhase(0, 0, system, &phase) == 5);
        CHECK(mdcDayPhase(86400, 0, system, &phase) == 5);
        CHECK(mdcDayPhase(0, 172801, system, &phase) == 5);
        CHECK(mdcDayPhase(0, 86400, system, nullptr) == 5);
        for (double bad : {std::nan(""), (double)INFINITY, -(double)INFINITY, first - 1, last + 1}) {
            CHECK(mdcDayPhase(bad, 86400, system, &phase) == 5);
            CHECK(mdcDayPhase(0, bad, system, &phase) == 5);
        }
    }
    for (int system : {-1, 2}) CHECK(mdcDayPhase(0, 86400, system, &phase) == 5);
    CHECK(phase == 99);   // a rejected call writes nothing
}

// The Indian Astronomical Ephemeris prints, for each day, the tithi that ends in it and the end in
// IST to 0.1 minute (the generated file has 1,416 of them in 2024-2027). The library's end of the
// same tithi, asked an hour before the print, must agree to a few seconds. Measured: 1,415 ends
// give -4.70 s mean and 5.75 s RMS (library minus print), -16.4 s to +20.4 s, drifting from -3.7 s
// in 2024 to -5.5 s in 2027. One print, the end of tithi 28 on 2024-07-04, is an hour later than the
// library's end of that tithi (the printed end of tithi 27, the day before, differs from the library's
// by -3.5 s); it is checked apart.
TEST_CASE("phase_tithi_matches_iae_ends", "[phase]") {
    const iae_tithi::Row* misprint = nullptr;
    std::vector<double> diffs;
    for (int i = 0; i < iae_tithi::kCount; ++i) {
        const iae_tithi::Row& r = iae_tithi::kRows[i];
        const double printed = Eng(r.year, r.month, r.day) + r.hour * 3600.0 + r.minuteTenths * 6.0 - 5.5 * 3600.0;
        int tithi = 0;
        double start = 0, end = 0;
        REQUIRE(mdcTithi(printed - 3600.0, &tithi, &start, &end) == 0);
        INFO(Str("%04d-%02d-%02d: printed tithi %d ends %s UTC; library tithi %d ends %s", r.year, r.month,
                 r.day, r.tithi, FmtUtc(printed).c_str(), tithi, FmtUtc(end).c_str()));
        if (tithi != r.tithi) {
            REQUIRE(misprint == nullptr);   // only one print may differ, and it must be this one
            misprint = &r;
            REQUIRE(r.year == 2024);
            REQUIRE(r.month == 7);
            REQUIRE(r.day == 4);
            REQUIRE(mdcTithi(printed - 7200.0, &tithi, &start, &end) == 0);
            CHECK(tithi == r.tithi);
            CHECK_THAT(end - printed, WithinAbs(-3600.0, 10.0));
            continue;
        }
        CHECK(start <= printed - 3600.0);
        CHECK(std::fabs(end - printed) < 20.41);
        diffs.push_back(end - printed);
    }
    CHECK(misprint != nullptr);
    REQUIRE(diffs.size() == 1415);
    double mean = 0;
    for (double d : diffs) mean += d;
    mean /= (double)diffs.size();
    CHECK_THAT(mean, WithinAbs(-4.70, .01));
}

TEST_CASE("tithi_matches_archive_second_ends_and_panchang", "[phase]") {
    // Keep distinct limits for the two print resolutions and the short second ends.
    const auto check = [](const auto& rows, double limit) {
        for (const auto& r : rows) {
            CAPTURE(r.year, r.month, r.day, r.tithi);
            const double printed = Eng(r.year, r.month, r.day, r.hour) + r.minuteTenths * 6 - 19800;
            double start, end;
            int n;
            REQUIRE(mdcTithi(printed - 7200, &n, &start, &end) == 0);
            REQUIRE(n == r.tithi);
            if (r.year == 2019 && r.month == 10 && r.day == 21 && n == 23) {
                // The second time on p. 406 reads 29 h 52.5 min IST.
                CHECK_THAT(end - printed, WithinAbs(-1620, 0.57));
            } else {
                CHECK(std::abs(end - printed) < limit);
            }
        }
    };
    check(iae_tithi::kArchive, 27.49);
    check(iae_tithi::kSecond, 8.74);
    check(iae_tithi::kPanchang, 27.01);
}

// A tithi is a 30th of the lunation in elongation: 12 degrees, numbered from the new moon. Its
// bounds follow each other, contain the instant, and last between 18 and 28 hours (over the supported
// times the range is 20.02 to 26.82).
TEST_CASE("phase_tithi_partitions_the_elongation", "[phase]") {
    int seen[31] = {};
    double previousStart = 0, previousEnd = 0;
    int previousTithi = 0;
    for (int i = 0; i < 20000; ++i) {
        const double t = Eng(2000, 1, 1) + i * 7919.0;   // 20,000 instants 2.2 h apart, about 5 years
        int tithi = 0;
        double start = 0, end = 0, fraction = 0, lit = 0;
        REQUIRE(mdcTithi(t, &tithi, &start, &end) == 0);
        REQUIRE(mdcPhaseInfo(t, &fraction, &lit) == 0);
        INFO(Str("t %.1f: tithi %d [%.3f, %.3f), phase fraction %.6f", t, tithi, start, end, fraction));
        REQUIRE(tithi >= 1);
        REQUIRE(tithi <= 30);
        REQUIRE(tithi == (int)std::floor(fraction * 30.0) + 1);
        REQUIRE(start <= t);
        REQUIRE(t < end);
        REQUIRE(end - start > 18 * 3600.0);
        REQUIRE(end - start < 28 * 3600.0);
        if (previousTithi) {
            // The instants are closer than any tithi is long: the same tithi again, with the same
            // bounds to within the refinement, or the next one, which starts where the last ended.
            if (tithi == previousTithi) {
                REQUIRE(std::fabs(start - previousStart) < 0.05);
                REQUIRE(std::fabs(end - previousEnd) < 0.05);
            } else {
                REQUIRE(tithi == previousTithi % 30 + 1);
                REQUIRE(std::fabs(start - previousEnd) < 0.05);
            }
        }
        previousStart = start;
        previousEnd = end;
        previousTithi = tithi;
        ++seen[tithi];
    }
    for (int k = 1; k <= 30; ++k) CHECK(seen[k] > 0);
}

// At each new and full moon of 2026-2027 the tithi turns over: 30 to 1 at the new moon, and 15 to
// 16 at the full moon.
TEST_CASE("phase_tithi_turns_at_new_and_full_moon", "[phase]") {
    int checked = 0;
    for (const MdcPhaseEvent& e : PhasesInRange(Eng(2026, 1, 1), Eng(2028, 1, 1))) {
        if (e.kind != 0 && e.kind != 2) continue;
        int before = 0, after = 0;
        double start = 0, end = 0;
        REQUIRE(mdcTithi(e.when - 1.0, &before, &start, &end) == 0);
        CHECK_THAT(end - e.when, WithinAbs(0.0, 0.05));   // the refinement stops within 0.01 s
        REQUIRE(mdcTithi(e.when + 1.0, &after, &start, &end) == 0);
        CHECK_THAT(start - e.when, WithinAbs(0.0, 0.05));
        INFO(Str("%s: tithi %d then %d", FmtUtc(e.when).c_str(), before, after));
        CHECK(before == (e.kind == 0 ? 30 : 15));
        CHECK(after == (e.kind == 0 ? 1 : 16));
        ++checked;
    }
    CHECK(checked == 50);
}

TEST_CASE("tithi_bounds_can_be_reused_exactly", "[phase][continuation]") {
    for (int year : {-1999, 0, 1700, 2000, 2020, 2026, 2999}) {
        double t = Eng(year, 1, 1);
        for (int i = 0; i < 60; ++i) {
            double start, end, a, b;
            int n, m;
            CAPTURE(year, i, t);
            REQUIRE(mdcTithi(t, &n, &start, &end) == 0);
            REQUIRE(mdcTithi(start, &m, &a, &b) == 0);
            REQUIRE(m == n);
            REQUIRE(a == start);
            REQUIRE(b == end);
            REQUIRE(mdcTithi(std::nextafter(end, start), &m, &a, &b) == 0);
            REQUIRE(m == n);
            REQUIRE(b == end);
            REQUIRE(mdcTithi(end, &m, &a, &b) == 0);
            REQUIRE(m == n % 30 + 1);
            REQUIRE(a == end);
            REQUIRE(b > end);
            const double nextEnd = b;
            REQUIRE(mdcTithi(std::nextafter(end, nextEnd), &m, &a, &b) == 0);
            CHECK(m == n % 30 + 1);
            CHECK(a == end);
            CHECK(b == nextEnd);
            t = end;
        }
    }
}

TEST_CASE("new_and_full_moons_begin_the_next_tithi", "[phase][continuation]") {
    for (const MdcPhaseEvent& e : PhasesInRange(Eng(2020, 1, 1), Eng(2030, 1, 1))) {
        if (e.kind != 0 && e.kind != 2) continue;
        double start, end;
        int n;
        REQUIRE(mdcTithi(e.when, &n, &start, &end) == 0);
        REQUIRE(n == (e.kind == 0 ? 1 : 16));
        REQUIRE(start == e.when);
        const double nextEnd = end;
        REQUIRE(mdcTithi(std::nextafter(e.when, nextEnd), &n, &start, &end) == 0);
        CHECK(n == (e.kind == 0 ? 1 : 16));
        CHECK(start == e.when);
        CHECK(end == nextEnd);
        REQUIRE(mdcTithi(std::nextafter(e.when, e.when-1), &n, &start, &end) == 0);
        CHECK(n == (e.kind == 0 ? 30 : 15));
        CHECK(end == e.when);
    }
}

TEST_CASE("tithi_membership_at_the_limits_only_needs_one_in_range_bound", "[phase][continuation]") {
    for (double t : {mdc::kMinSupportedTimeSeconds, mdc::kMaxSupportedTimeSeconds}) {
        int n, m;
        double start, end, a, b;
        REQUIRE(mdcTithi(t, &n, &start, &end) == 0);
        REQUIRE(start <= t);
        REQUIRE(t < end);
        if (t < 0) {
            CHECK(mdcTithi(start, &m, &a, &b) == 5);
            REQUIRE(mdcTithi(end, &m, &a, &b) == 0);
            CHECK(a == end);
            CHECK(m == n % 30 + 1);
        } else {
            CHECK(mdcTithi(end, &m, &a, &b) == 5);
            REQUIRE(mdcTithi(start, &m, &a, &b) == 0);
            CHECK(m == n);
            CHECK(a == start);
            CHECK(b == end);
        }
    }
}

// Whatever the instant, the bounds returned contain it, including within milliseconds of a
// boundary, where the refined bound can fall on either side of the instant.
TEST_CASE("phase_tithi_bounds_contain_the_instant_at_boundaries", "[phase]") {
    double t = Eng(2020, 1, 1);
    for (int i = 0; i < 400; ++i) {
        int tithi = 0;
        double start = 0, end = 0;
        REQUIRE(mdcTithi(t, &tithi, &start, &end) == 0);
        const double boundary = end;
        for (const double offset : {-0.02, -0.005, -0.001, 0.0, 0.001, 0.005, 0.02}) {
            int next = 0;
            double s = 0, e = 0;
            REQUIRE(mdcTithi(boundary + offset, &next, &s, &e) == 0);
            INFO(Str("boundary %.4f %+g s: tithi %d [%.4f, %.4f)", boundary, offset, next, s, e));
            REQUIRE(s <= boundary + offset);
            REQUIRE(boundary + offset < e);
            if (offset < -0.015) CHECK(next == tithi);
            if (offset > 0.015) CHECK(next == tithi % 30 + 1);
        }
        t = boundary + 3600.0;   // the following tithi
    }
}

static double NextAngle(double from, double target) {
    double when = 0;
    REQUIRE(mdcNextMoonElongation(from, target, &when) == 0);
    return when;
}

static double PreviousAngle(double before, double target) {
    double when = 0;
    REQUIRE(mdcMostRecentMoonElongation(before, target, &when) == 0);
    return when;
}

// The 240 Moon-Sun rows of the Horizons aspect table, eight angles in eight years of 1900-2100.
// Both searches return the same instant, from an hour before and an hour after.
TEST_CASE("moon_elongation_matches_horizons_in_both_directions", "[phase][moon-elongation]") {
    int n = 0;
    double squares = 0, worst = 0;
    for (const auto& r : horizons_aspects::events) {
        if (r.body != 10) continue;
        const double tt = r.jdTt - 2451545.;
        double ut = tt;
        for (int j = 0; j < 5; ++j) ut = tt - mdc::DeltaTSeconds(ut) / 86400;
        const double t = ut * 86400 + mdc::kEngineEpochToUtSeconds, target = r.angleDeg * kDeg;
        CAPTURE(r.jdTt, r.angleDeg);
        const double when = NextAngle(t - 3600, target);
        CHECK(PreviousAngle(t + 3600, target) == when);
        CHECK(NextAngle(t - 3600, target > kPi ? target - 2 * kPi : target) == when);
        worst = std::fmax(worst, std::abs(when - t));
        squares += (when - t) * (when - t);
        ++n;
    }
    REQUIRE(n == 240);
    WARN(Str("Moon-Sun angle against Horizons: RMS %.3f s, worst %.3f s", std::sqrt(squares / n), worst));
    CHECK(std::sqrt(squares / n) < .262);
    CHECK(worst < .94);
}

// The phases, the 45-degree boundaries and the tithis are the same events under other names:
// 6,000 starts over all supported times, the last of them within a lunation of the upper limit,
// where a result can lie past it. The calls start their solvers from differently rounded times, so
// builds without fused multiply-add give octants up to 0.046 ms apart (200,000 starts) in the
// earliest centuries, where neighbouring doubles are 0.015 ms apart.
TEST_CASE("moon_elongation_agrees_with_phases_octants_and_tithis", "[phase][moon-elongation]") {
    const double first = mdc::kMinSupportedTimeSeconds, last = mdc::kMaxSupportedTimeSeconds;
    int past = 0;
    for (int i = 0; i < 6000; ++i) {
        const double t = i < 5900 ? first + (last - first) * (i + 0.5) / 5900 : last - (i - 5900) * 25000.;
        CAPTURE(t);
        double when, start, end;
        int kind, octant, tithi;
        REQUIRE(mdcNextPhaseAfter(t, &when, &kind) == 0);
        REQUIRE_THAT(NextAngle(t, kind * kPi / 2), WithinAbs(when, 1e-4));
        past += when > last;
        REQUIRE(mdcNextOctantAfter(t, &when, &octant) == 0);
        REQUIRE_THAT(NextAngle(t, octant * kPi / 4), WithinAbs(when, 1e-4));
        REQUIRE(mdcMostRecentNewMoon(t, &when) == 0);
        if (when >= first) REQUIRE_THAT(PreviousAngle(t, 0), WithinAbs(when, 1e-4));
        REQUIRE(mdcTithi(t, &tithi, &start, &end) == 0);
        REQUIRE_THAT(NextAngle(t, tithi * 12 * kDeg), WithinAbs(end, 1e-4));
        if (start >= first) REQUIRE_THAT(PreviousAngle(t, (tithi - 1) * 12 * kDeg), WithinAbs(start, 1e-4));
    }
    CHECK(past >= 5);
}

// One event a lunation, the same list in both directions, each search continued from the exact
// time it returned.
TEST_CASE("moon_elongation_walks_list_the_same_events_both_ways", "[phase][moon-elongation]") {
    for (int year : {-1999, -500, 1000, 1700, 2005, 2026, 2990}) {
        for (double degrees : {0., .5, 47.3, 90., 123.456, 180., 266.6, 359.5}) {
            CAPTURE(year, degrees);
            const double begin = Eng(year, 1, 1);
            std::vector<double> events;
            for (double t = begin; events.size() < 60; t = events.back()) {
                const double when = NextAngle(t, degrees * kDeg);
                REQUIRE(when > t);
                if (!events.empty()) REQUIRE_THAT((when - t) / 86400, InRange(29.1, 30.0));
                REQUIRE_THAT(std::remainder(ElongationDegAt(when) - degrees, 360), WithinAbs(0, 2e-6));
                events.push_back(when);
            }
            double t = events.back();
            for (std::size_t i = events.size() - 1; i-- > 0; t = events[i])
                REQUIRE(PreviousAngle(t, degrees * kDeg) == events[i]);
            CHECK(PreviousAngle(std::nextafter(events[0], INFINITY), degrees * kDeg) == events[0]);
            CHECK(NextAngle(std::nextafter(events[0], begin), degrees * kDeg) == events[0]);
        }
    }
}

// The way docs/phases-and-new-moon.md gives to map a cycle: 0 degrees is the new moon that starts
// it, 360 degrees the next one, and every angle between comes from the start.
TEST_CASE("moon_elongation_maps_a_whole_cycle", "[phase][moon-elongation]") {
    for (int year : {-1999, 500, 1600, 1986, 2026, 2500}) {
        for (int month = 1; month <= 12; ++month) {
            double start, end;
            int kind;
            REQUIRE(mdcMostRecentNewMoon(Eng(year, month, 28), &start) == 0);
            end = NextAngle(start, 2 * kPi);
            CAPTURE(year, month, start, end);
            CHECK(NextAngle(start, 0) == end);
            double previous = start;
            for (int degrees = 1; degrees < 360; ++degrees) {
                const double when = NextAngle(start, degrees * kDeg);
                REQUIRE(when > previous + 5400);   // the Moon gains a degree in 1.6 to 2.3 hours
                REQUIRE(when < previous + 9000);
                previous = when;
            }
            REQUIRE(end > previous);
            REQUIRE(NextAngle(start, 2e-9) - start < .001);
            double phase;
            REQUIRE(mdcNextPhaseAfter(previous, &phase, &kind) == 0);
            CHECK((phase == end && kind == 0));
        }
    }
}

// A target the caller read from mdcElongation at the start is the one exception: rounding decides
// between that instant and the next lunation. From 1e-9 rad on, the nearest event is never lost.
TEST_CASE("moon_elongation_near_the_present_angle", "[phase][moon-elongation]") {
    for (int i = 0; i < 4000; ++i) {
        const double t = Eng(-1990, 1, 1) + i * 39e6 + i * 7919.;
        double present;
        REQUIRE(mdcElongation(t, &present) == 0);
        CAPTURE(t, present);
        const double same = NextAngle(t, present);
        REQUIRE((same - t < .001 || same - t > 29 * 86400.));
        const auto turn = [](double a) { return a < 0 ? a + 2 * kPi : a >= 2 * kPi ? a - 2 * kPi : a; };
        REQUIRE(NextAngle(t, turn(present + 1e-9)) - t < .001);
        REQUIRE(t - PreviousAngle(t, turn(present - 1e-9)) < .001);
        REQUIRE(NextAngle(t, turn(present - 1e-9)) - t > 29 * 86400.);
        REQUIRE(t - PreviousAngle(t, turn(present + 1e-9)) > 29 * 86400.);
    }
}

// Where Delta T steps back, engine times on the two sides share one Terrestrial Time. The event
// between them is reported once, at the earlier time, whatever the start and the direction.
TEST_CASE("moon_elongation_counts_repeated_tt_once_at_the_earlier_time", "[phase][moon-elongation]") {
    for (int year : {-500, 500, 1600, 1700, 1800, 1900, 2005, 2050}) {
        // The model's step lies at this decimal year, within rounding of a few microseconds.
        const double join = ((year - 2000) * 365.24217 + 14) * 86400 + mdc::kEngineEpochToUtSeconds;
        const auto deltaT = [](double t) { return mdc::DeltaTSeconds((t - mdc::kEngineEpochToUtSeconds) / 86400); };
        const double size = deltaT(join - 1e-4) - deltaT(join + 1e-4);
        CAPTURE(year, join, size);
        REQUIRE((size > .0009 && size < .26));
        for (double part : {.2, .5, .8}) {
            const double later = join + part * size, earlier = later - size;
            double target;
            REQUIRE(mdcElongation(later, &target) == 0);
            const double when = NextAngle(join - 100, target);
            CHECK_THAT(when, WithinAbs(earlier, 1e-4));
            CHECK(when < join);
            for (double start : {join, later + 1e-4, join + size, join + 100})
                CHECK(PreviousAngle(start, target) == when);
            for (double start : {when, join, later - 1e-4, later + 1e-4, join + 100})
                CHECK(NextAngle(start, target) > join + 29 * 86400.);
            CHECK(PreviousAngle(when, target) < join - 29 * 86400.);
        }
        // Just past the repeated stretch an event has one engine time again. The step of 2050, 1 ms,
        // is within the 0.01 s at which the search stops.
        double target;
        REQUIRE(mdcElongation(join + 1.5 * size, &target) == 0);
        const double when = NextAngle(join - 100, target);
        CHECK_THAT(when, WithinAbs(join + 1.5 * size, size < .01 ? .01 : 1e-4));
        CHECK(PreviousAngle(join + 100, target) == when);
    }
}

TEST_CASE("moon_elongation_at_the_limits_and_arguments", "[phase][moon-elongation]") {
    const double first = mdc::kMinSupportedTimeSeconds, last = mdc::kMaxSupportedTimeSeconds;
    int missing = 0, found = 0;
    for (int degrees = 0; degrees < 360; ++degrees) {
        CAPTURE(degrees);
        const double next = NextAngle(first, degrees * kDeg);
        CHECK_THAT(next, InRange(first, first + 30 * 86400.));
        CHECK(std::isnan(PreviousAngle(first, degrees * kDeg)));
        CHECK(std::isnan(PreviousAngle(next, degrees * kDeg)));
        CHECK_THAT(NextAngle(last, degrees * kDeg), InRange(last, last + 30 * 86400.));
        CHECK_THAT(PreviousAngle(last, degrees * kDeg), InRange(last - 30 * 86400., last));
        const double early = PreviousAngle(first + 15 * 86400., degrees * kDeg);
        missing += std::isnan(early);
        found += early >= first;
    }
    CHECK(missing + found == 360);
    CHECK((missing > 100 && found > 100));

    double w = 0;
    for (auto search : {mdcNextMoonElongation, mdcMostRecentMoonElongation}) {
        for (double bad : {std::nan(""), (double)INFINITY, (double)-INFINITY, std::nextafter(first, -INFINITY),
                           std::nextafter(last, INFINITY)}) {
            CHECK(search(bad, 1, &w) == 5);
            CHECK(search(0, bad, &w) == 5);
        }
        CHECK(search(0, std::nextafter(-kPi, -4), &w) == 5);
        CHECK(search(0, std::nextafter(2 * kPi, 7), &w) == 5);
        CHECK(search(0, 1, nullptr) == 5);
        double a = 0, b = 0;
        REQUIRE(search(0, -kPi, &a) == 0);
        REQUIRE(search(0, kPi, &b) == 0);
        CHECK(a == b);
        REQUIRE(search(0, 0, &a) == 0);
        REQUIRE(search(0, 2 * kPi, &b) == 0);
        CHECK(a == b);
    }
}
