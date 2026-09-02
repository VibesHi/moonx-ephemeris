// v2 (mdc.h) surface tests: input validation, bit-equivalence to v1 where quirk-free,
// window semantics, no-D7 proof, and truth tests for the two corrected functions.
#include "testing.h"
#include "../src/mdc.h"
#include "goldens/usno_phases.h"
#include "goldens/usno_riseset.h"
#include <array>
#include <cmath>
#include <vector>

using Catch::Matchers::IsNaN;
using Catch::Matchers::WithinAbs;

namespace
{
constexpr double kV1Pi = 3.14159265358979323846;  // v1's constant, for identical deg->rad inputs
double V1Rad(double deg) { return deg / 180 * kV1Pi; }  // exactly v1 SetLocation's conversion
// Engine time of the UTC midnight starting the day that contains `engSec`. The engine epoch sits
// 43136 s after a UTC midnight (2000-01-01T11:58:56Z = midnight + 11h58m56s), so UTC day starts are
// congruent to -43136 mod 86400. Updated 2026-09-02: this used to subtract 43200, matching v1's
// old NOON-anchored window (defect D4), which is now the local civil day.
constexpr double kEpochFromUtcMidnight = 12 * 3600.0 - 64.0;   // 43136
double UtcDayStart(double engSec) {
    return std::floor((engSec + kEpochFromUtcMidnight) / 86400.0) * 86400.0 - kEpochFromUtcMidnight;
}
} // namespace

TEST_CASE("v2_version_matches_header", "[v2]") {
    int maj = -1, min = -1, pat = -1;
    CHECK(mdcVersion(&maj, &min, &pat) == 0);
    CHECK(maj == MDC_VERSION_MAJOR);
    CHECK(min == MDC_VERSION_MINOR);
    CHECK(pat == MDC_VERSION_PATCH);
    CHECK(mdcVersion(nullptr, &min, &pat) == 5);
}

TEST_CASE("v2_validation_rejects_bad_inputs", "[v2]") {
    double a = 0, b = 0, c = 0;
    int i = 0;
    CHECK(mdcElongation(std::nan(""), &a) == 5);              // non-finite time (native D16 fix)
    CHECK(mdcElongation(INFINITY, &a) == 5);
    CHECK(mdcElongation(Eng(2026, 1, 1), nullptr) == 5);      // null out-param
    CHECK(mdcMoonHorizontal(Eng(2026, 1, 1), 0.0, 2.0, &a, &b) == 5);   // |lat| > pi/2
    CHECK(mdcMoonHorizontal(Eng(2026, 1, 1), std::nan(""), 0.5, &a, &b) == 5);
    CHECK(mdcPhaseInfo(Eng(2026, 1, 1), &a, &b, nullptr) == 5);
    MdcPhaseEvent ev[4];
    CHECK(mdcPhasesInRange(1000.0, 1000.0, ev, 4, &i) == 3);  // empty range -> InvalidDate
    CHECK(mdcPhasesInRange(0.0, 1.0, nullptr, 4, &i) == 5);
    CHECK(mdcLunarDayNumber(Eng(2026, 1, 1), 0.0, 0.9, nullptr) == 5);
}

TEST_CASE("v2_positions_bit_equal_v1", "[v2]") {
    for (double t : {Eng(2026, 9, 2, 8, 30), Eng(1997, 10, 10, 19, 45, 36), Eng(2126, 6, 15)}) {
        Mc mc;
        (void)mcSetTime(mc, t, 0);
        double lam1, bet1, dist1, ra1, dec1, d1b, e1, ep1, ph1, age1, lum1, g1;
        (void)mcGetEclipticPosition(mc, lam1, bet1, dist1);
        (void)mcGetEquatorialPosition(mc, ra1, dec1, d1b);
        (void)mcGetElongation(mc, e1);
        (void)mcGetElongationPrecise(mc, ep1);
        (void)mcGetPhaseInformation(mc, ph1, age1, lum1);
        (void)mcGetGlobalStellarTime(mc, g1);

        double lam2, bet2, distKm, ra2, dec2, dKm2, e2, ep2, ph2, age2, lum2, g2;
        CHECK(mdcMoonEcliptic(t, &lam2, &bet2, &distKm) == 0);
        CHECK(mdcMoonEquatorial(t, &ra2, &dec2, &dKm2) == 0);
        CHECK(mdcElongation(t, &e2) == 0);
        CHECK(mdcElongationPrecise(t, &ep2) == 0);
        CHECK(mdcPhaseInfo(t, &ph2, &age2, &lum2) == 0);
        CHECK(mdcGmst(t, &g2) == 0);

        CHECK(lam1 == lam2);
        CHECK(bet1 == bet2);
        CHECK(distKm == dist1 * 384400.0);   // same multiply, bit-equal
        CHECK(ra1 == ra2);
        CHECK(dec1 == dec2);
        CHECK(e1 == e2);
        CHECK(ep1 == ep2);
        CHECK(ph1 == ph2);
        CHECK(g1 == g2);
        // DELIBERATE v1/v2 differences since 2026-09-02 (audit G12/G13, owner decision):
        //  - age: v1 returns phaseFraction x 29.53 mean days, an elongation rescaling that its own
        //    docs describe as a mean age; v2 returns the real elapsed time since the new moon
        //    (USNO's definition). They differ by up to 22.4 h across a lunation.
        //  - illuminated fraction: v1 keeps sin^2(elongation/2), the formula its docs state
        //    verbatim; v2 computes it from the true phase angle, up to 0.21 pp different.
        // v1 is deprecated and removed at 3.0.0, and its documented contract defines these two by
        // formula, so they stay as documented rather than changing under existing embedders.
        CHECK(age1 != age2);
        CHECK_THAT(lum1, WithinAbs(lum2, 0.003));   // same quantity, better formula
    }
}

TEST_CASE("v2_horizontal_bit_equal_v1", "[v2]") {
    const double t = Eng(2026, 3, 10, 12);
    Mc mc;
    (void)mcSetLocation(mc, 27.5590, 53.9006);
    (void)mcSetTime(mc, t, 3);
    double alt1, az1, pa1, sAlt1, sAz1, sDist1;
    (void)mcGetMoonHorizontalPosition(mc, alt1, az1, pa1);
    (void)mcGetSunHorizontalPosition(mc, sAlt1, sAz1, sDist1);

    double alt2, az2, sAlt2, sAz2;
    CHECK(mdcMoonHorizontal(t, V1Rad(27.5590), V1Rad(53.9006), &alt2, &az2) == 0);
    CHECK(mdcSunHorizontal(t, V1Rad(27.5590), V1Rad(53.9006), &sAlt2, &sAz2) == 0);
    CHECK(alt1 == alt2);
    CHECK(az1 == az2);
    CHECK(sAlt1 == sAlt2);
    CHECK(sAz1 == sAz2);
}

TEST_CASE("v2_riseset_bit_equal_v1_on_matching_window", "[v2]") {
    // With D4 fixed, v1's tz=0 window IS the UTC civil day for a query at any hour; feed v2 that
    // same window start -> identical scan -> bit-equal events. (Before the fix this equivalence
    // only held for afternoon queries, which is what D4 was.)
    const double q = Eng(2026, 3, 10, 18);
    Mc mc;
    (void)mcSetLocation(mc, 0.0, 51.48);
    (void)mcSetTime(mc, q, 0.0);
    double mr1, ms1, sr1, ss1;
    (void)mcMoonGetRiseSet(mc, mr1, ms1);
    (void)mcGetSunRiseSet(mc, sr1, ss1);

    const double dayStart = UtcDayStart(q);
    double mr2, ms2, sr2, ss2;
    CHECK(mdcMoonRiseSet(dayStart, V1Rad(0.0), V1Rad(51.48), &mr2, &ms2) == 0);
    CHECK(mdcSunRiseSet(dayStart, V1Rad(0.0), V1Rad(51.48), &sr2, &ss2) == 0);
    CHECK(mr1 == mr2);
    CHECK(ms1 == ms2);
    CHECK(sr1 == sr2);
    CHECK(ss1 == ss2);
}

TEST_CASE("v2_riseset_usno_grid_same_bands_as_v1", "[v2]") {
    for (int i = 0; i < kUsnoRiseSetCount; ++i) {
        const UsnoRiseSetDay& r = kUsnoRiseSet[i];
        const double dayStart = Eng(r.year, r.month, r.day);
        double sr, ss, mr, ms;
        CHECK(mdcSunRiseSet(dayStart, V1Rad(r.lonDeg), V1Rad(r.latDeg), &sr, &ss) == 0);
        CHECK(mdcMoonRiseSet(dayStart, V1Rad(r.lonDeg), V1Rad(r.latDeg), &mr, &ms) == 0);
        struct { double got; short want; double lo, hi; } evs[] = {   // tightened with D10/G20
            {sr, r.sunRise, -1.0, +1.0}, {ss, r.sunSet, -1.0, +1.0},
            {mr, r.moonRise, -1.0, +1.0}, {ms, r.moonSet, -1.0, +1.0},
        };
        for (auto& e : evs) {
            if (std::isnan(e.got) || e.want < 0) continue;   // presence parity covered by the v1 test
            const double errMin = (e.got - dayStart) / 60.0 - e.want;
            INFO(Str("%s %04d-%02d-%02d", r.location, r.year, r.month, r.day));
            CHECK_THAT(errMin, InRange(e.lo, e.hi));
        }
    }
}

TEST_CASE("v2_phase_events_match_v1_enumerator", "[v2]") {
    // v1 padded enumeration vs v2 batch over 2026: same events (Newton converges to the same
    // roots from either seeding), within the 60 s solver tolerance on each side.
    Mc mc;
    (void)mcEnumeratePhases(mc, Eng(2025, 12, 1), Eng(2027, 1, 15));
    std::vector<double> whens1;
    std::vector<int> kinds1;
    for (;;) {
        double when = 0;
        int kind = -1;
        if (mcNextPhase(mc, when, kind) != 0) break;
        if (when >= Eng(2026, 1, 1) && when < Eng(2027, 1, 1)) {
            whens1.push_back(when);
            kinds1.push_back(kind);
        }
    }
    MdcPhaseEvent ev[64];
    int n = 0;
    CHECK(mdcPhasesInRange(Eng(2026, 1, 1), Eng(2027, 1, 1), ev, 64, &n) == 0);
    CHECK((size_t)n == whens1.size());
    for (int i = 0; i < n && i < (int)whens1.size(); ++i) {
        CHECK(ev[i].kind == kinds1[i]);
        CHECK_THAT(ev[i].when, WithinAbs(whens1[i], 120.0));
    }
}

TEST_CASE("v2_next_phase_has_no_seed_skip", "[v2]") {
    // The D7 proof: for every start where v1's enumerator SKIPS ~3 events, v2 returns the
    // immediate next event (the new moon just after the start).
    int proved = 0;
    for (int i = 0; i < kUsnoPhaseCount && proved < 12; ++i) {
        const UsnoPhase& p = kUsnoPhases[i];
        if (p.kind != 0 || p.year < 2020) continue;
        const double usnoNm = Eng(p.year, p.month, p.day, p.hour, p.minute);
        const double start = usnoNm - 3600.0;   // just before a new moon, wherever it falls
        double when = 0;
        int kind = -1;
        CHECK(mdcNextPhaseAfter(start, &when, &kind) == 0);
        INFO(Str("start %s -> kind %d at %s", FmtUtc(start).c_str(), kind, FmtUtc(when).c_str()));
        CHECK(kind == 0);                                   // never the D7 last-quarter jump
        CHECK_THAT(when, WithinAbs(usnoNm, 10 * 60.0));     // the very next new moon
        ++proved;
    }
    CHECK(proved == 12);
}

TEST_CASE("v2_phase_accuracy_same_as_v1_baseline", "[v2]") {
    // Same core, new surface: USNO stats must stay inside the documented v1 bands. Retuned
    // 2026-09-02 with the position swap; measured mean over this 2024+2026 subset: +0.102 min.
    double sum = 0;
    int n = 0;
    for (int i = 0; i < kUsnoPhaseCount; ++i) {
        const UsnoPhase& p = kUsnoPhases[i];
        if (p.year != 2024 && p.year != 2026) continue;
        const double tu = Eng(p.year, p.month, p.day, p.hour, p.minute);
        double when = 0;
        int kind = -1;
        CHECK(mdcNextPhaseAfter(tu - 12 * 3600.0, &when, &kind) == 0);
        CHECK(kind == p.kind);
        const double errMin = (when - tu) / 60.0;
        CHECK_THAT(errMin, InRange(-1.5, 1.5));
        sum += errMin;
        ++n;
    }
    CHECK(n >= 98);
    CHECK_THAT(sum / n, InRange(-0.25, 0.25));
}

TEST_CASE("v2_most_recent_new_moon_bit_equal_v1", "[v2]") {
    for (double t : {Eng(2026, 1, 25, 12), Eng(1997, 10, 10, 19, 45, 36)}) {
        Mc mc;
        (void)mcSetTime(mc, t, 0);
        double nm1 = 0, nm2 = 0;
        (void)mcGetNewMoon(mc, nm1);
        CHECK(mdcMostRecentNewMoon(t, &nm2) == 0);
        CHECK(nm1 == nm2);
    }
}

TEST_CASE("v2_zodiac_and_lunar_day_equal_v1", "[v2]") {
    const double from = Eng(2026, 1, 1);
    Mc mc;
    double w1 = 0, lon1 = 0;
    (void)mcGetNextMoonZodiacLon(mc, from, w1, lon1);
    double w2 = 0, lon2 = 0;
    CHECK(mdcNextZodiacIngress(from, &w2, &lon2) == 0);
    CHECK(w1 == w2);
    CHECK(lon1 == lon2);

    Mc mc2;
    (void)mcSetLocation(mc2, 0.0, 51.48);
    (void)mcSetTime(mc2, Eng(2026, 1, 20, 12), 0.0);
    int day1 = -1, day2 = -1;
    (void)mcGetRiseCount(mc2, day1);
    CHECK(mdcLunarDayNumber(Eng(2026, 1, 20, 12), V1Rad(0.0), V1Rad(51.48), &day2) == 0);
    CHECK(day1 == day2);

    double ds1 = 0, ds2 = 0, nr1 = 0, nr2 = 0;
    (void)mcGetNextMoonDayStart(mc2, Eng(2026, 1, 20, 12), ds1);
    (void)mcMoonGetNextRise(mc2, Eng(2026, 1, 20, 12), nr1);
    CHECK(mdcNextLunarDayStart(Eng(2026, 1, 20, 12), V1Rad(0.0), V1Rad(51.48), &ds2) == 0);
    CHECK(mdcMoonNextRise(Eng(2026, 1, 20, 12), V1Rad(0.0), V1Rad(51.48), &nr2) == 0);
    CHECK(ds1 == ds2);
    CHECK(nr1 == nr2);
}

TEST_CASE("v2_polar_nan_semantics", "[v2]") {
    const double dayStart = UtcDayStart(Eng(2026, 1, 1, 12));
    double r = 0, s = 0, nr = 0, ds = 0;
    CHECK(mdcMoonRiseSet(dayStart, V1Rad(18.9560), V1Rad(69.6496), &r, &s) == 0);
    CHECK_THAT(r, IsNaN());
    CHECK_THAT(s, IsNaN());
    CHECK(mdcMoonNextRise(Eng(2026, 1, 1, 12), V1Rad(18.9560), V1Rad(69.6496), &nr) == 0);
    CHECK_THAT(nr, IsNaN());
    CHECK(mdcNextLunarDayStart(Eng(2026, 1, 1, 12), V1Rad(18.9560), V1Rad(69.6496), &ds) == 0);
    CHECK_THAT(ds, IsNaN());
}

TEST_CASE("v2_earthshine_truths", "[v2]") {
    // cos^2(e/2): complementary to the Moon's illuminated fraction, max at new moon, min at full.
    for (double t = Eng(2026, 1, 1); t < Eng(2026, 3, 1); t += 6 * 3600.0) {
        double es = -1, ph, age, lum;
        CHECK(mdcEarthshine(t, &es) == 0);
        CHECK(mdcPhaseInfo(t, &ph, &age, &lum) == 0);
        CHECK_THAT(es, InRange(0.0, 1.0));
        CHECK_THAT(es + lum, WithinAbs(1.0, 1e-12));
    }
    double esNew, esFull;
    (void)mdcEarthshine(Eng(2026, 1, 18, 19, 52), &esNew);    // USNO new moon
    (void)mdcEarthshine(Eng(2026, 1, 3, 10, 3), &esFull);     // USNO full moon
    // Bands widened 2026-09-02 with the phase-angle correction (audit G12/G14): the extremes are
    // no longer exactly 1 and 0. A "full moon" is defined by ecliptic LONGITUDE opposition, at
    // which the true phase angle is a few degrees off 0 (the Moon is normally above or below the
    // ecliptic and the Sun is at finite distance), so the Moon is not quite 100 % lit and Earth
    // seen from it is not quite 0 % lit. That difference is the defect this fix corrects.
    CHECK(esNew > 0.995);
    CHECK(esFull < 0.005);
}

TEST_CASE("v2_bright_limb_angle_vector_crosscheck", "[v2]") {
    // Independent derivation: reconstruct the pre-parallax lunar altitude, build ENU unit
    // vectors, project the Sun direction onto the Moon's tangent plane, and measure the angle
    // from the local-zenith direction toward increasing azimuth. Pure vector algebra — no
    // shared spherical-trig with the implementation. Must agree everywhere the Moon is up.
    const double lon = V1Rad(27.5590), lat = V1Rad(53.9006);
    int checked = 0;
    for (double t = Eng(2026, 3, 8); t < Eng(2026, 3, 22); t += 7200.0) {
        double altM, azM, altS, azS, chi, distKm;
        double lamTmp, betTmp;
        (void)mdcMoonHorizontal(t, lon, lat, &altM, &azM);
        (void)mdcSunHorizontal(t, lon, lat, &altS, &azS);
        (void)mdcMoonEcliptic(t, &lamTmp, &betTmp, &distKm);
        if (altM < 0.1) continue;   // meaningful when the Moon is clearly up
        CHECK(mdcMoonBrightLimbAngle(t, lon, lat, &chi) == 0);

        // undo the parallax correction to recover the geometric altitude the formula used
        double altGeom = altM;
        for (int i = 0; i < 4; ++i)
            altGeom = altM + std::asin(6378.0 / distKm) * std::cos(altGeom);

        auto enu = [](double alt, double az) {
            return std::array<double, 3>{std::cos(alt) * std::sin(az), std::cos(alt) * std::cos(az),
                                         std::sin(alt)};
        };
        const auto um = enu(altGeom, azM);
        const auto us = enu(altS, azS);
        // tangent-frame basis at the Moon: toward zenith (increasing altitude) and increasing azimuth
        const std::array<double, 3> eAlt = {-std::sin(altGeom) * std::sin(azM),
                                            -std::sin(altGeom) * std::cos(azM), std::cos(altGeom)};
        const std::array<double, 3> eAz = {std::cos(azM), -std::sin(azM), 0.0};
        // Sun direction projected onto the tangent plane
        const double dot = us[0] * um[0] + us[1] * um[1] + us[2] * um[2];
        const std::array<double, 3> d = {us[0] - dot * um[0], us[1] - dot * um[1], us[2] - dot * um[2]};
        const double chiVec = std::atan2(d[0] * eAz[0] + d[1] * eAz[1] + d[2] * eAz[2],
                                         d[0] * eAlt[0] + d[1] * eAlt[1] + d[2] * eAlt[2]);
        INFO(Str("t=%s chi=%.9f chiVec=%.9f", FmtUtc(t).c_str(), chi, chiVec));
        // tolerance bounded by the test's own fixed-point parallax inversion (~1e-9),
        // not by the formula: a wrong formula would disagree at the 1e-3+ scale
        CHECK_THAT(std::remainder(chi - chiVec, 2 * kPi), WithinAbs(0.0, 5e-8));
        ++checked;
    }
    CHECK(checked >= 40);
}

TEST_CASE("v2_bright_limb_angle_geometry_sanity", "[v2]") {
    // Waxing crescent, evening, northern mid-latitudes: the Sun sits below and azimuth-ahead of
    // the Moon, so the lit limb points down-and-westward: chi in (pi/2, pi).
    const double t = Eng(2026, 1, 22, 17, 0);   // ~4 days after new moon, Minsk evening
    const double lon = V1Rad(27.5590), lat = V1Rad(53.9006);
    double altM, azM, altS, azS, chi;
    (void)mdcMoonHorizontal(t, lon, lat, &altM, &azM);
    (void)mdcSunHorizontal(t, lon, lat, &altS, &azS);
    CHECK(altM > 0);        // moon up
    CHECK(altS < altM);     // sun below the moon
    CHECK(mdcMoonBrightLimbAngle(t, lon, lat, &chi) == 0);
    INFO(Str("altM=%.3f altS=%.3f azM=%.3f azS=%.3f chi=%.3f", altM, altS, azM, azS, chi));
    CHECK_THAT(chi, InRange(kPi / 2, kPi));
}
