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
    double a = 0, b = 0;
    int i = 0;
    CHECK(mdcElongation(std::nan(""), &a) == 5);              // non-finite time (native D16 fix)
    CHECK(mdcElongation(INFINITY, &a) == 5);
    CHECK(mdcElongation(Eng(2026, 1, 1), nullptr) == 5);      // null out-param
    CHECK(mdcMoonHorizontal(Eng(2026, 1, 1), 0.0, 2.0, &a, &b) == 5);   // |lat| > pi/2
    CHECK(mdcMoonHorizontal(Eng(2026, 1, 1), std::nan(""), 0.5, &a, &b) == 5);
    CHECK(mdcPhaseInfo(Eng(2026, 1, 1), &a, nullptr) == 5);
    CHECK(mdcMoonAge(Eng(2026, 1, 1), nullptr) == 5);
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
        CHECK(mdcPhaseInfo(t, &ph2, &lum2) == 0);
        CHECK(mdcMoonAge(t, &age2) == 0);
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
        //    (USNO's definition). They differ by 18.46 h across a single lunation, and by up to
        //    22.64 h sampled hourly over 2020-2030.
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
        CHECK(mdcPhaseInfo(t, &ph, &lum) == 0);
        CHECK(mdcMoonAge(t, &age) == 0);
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

// ---------------------------------------------------------------------------------------------
// ADDED 2026-09-02 — the gaps this phase's own delivery audit found (G38, G39) plus the new
// behaviour that deserves pinning. Everything below carries a measurement date and a measured
// number; nothing here is a smoke test.
// ---------------------------------------------------------------------------------------------

TEST_CASE("v2_sun_ecliptic_truth_at_usno_cardinal_instants", "[v2]") {
    // Audit G38: mdcSunEcliptic shipped for a whole phase with ZERO tests — a public v2 function
    // the suite never called once, hidden by a coverage report that was not reading it. Truth
    // oracle and band are the same ones position_tests.cpp uses for the v1/internal path: at USNO's
    // 2026 equinox/solstice instants the Sun's apparent longitude is exactly k·90°, and the
    // measured residual over the four is −1.57″…+0.99″ (2026-09-02), of which ±1″ is USNO's own
    // minute-rounded instant — the Sun moves ~2.5″ per minute.
    struct {
        double t, targetDeg;
        const char* name;
    } cases[] = {
        {Eng(2026, 3, 20, 14, 46), 0, "March equinox"},
        {Eng(2026, 6, 21, 8, 25), 90, "June solstice"},
        {Eng(2026, 9, 23, 0, 5), 180, "September equinox"},
        {Eng(2026, 12, 21, 20, 50), 270, "December solstice"},
    };
    for (auto& c : cases) {
        double lonRad = -1, distKm = -1;
        CHECK(mdcSunEcliptic(c.t, &lonRad, &distKm) == 0);
        const double errArcsec = std::remainder(lonRad / kDeg - c.targetDeg, 360.0) * 3600.0;
        INFO(Str("%s: lon=%.9f deg err=%+.4f arcsec dist=%.1f km", c.name, lonRad / kDeg, errArcsec, distKm));
        CHECK_THAT(errArcsec, InRange(-2.5, 2.5));   // measured worst 1.57″
        CHECK_THAT(lonRad, InRange(0.0, 2 * kPi));   // documented half-open range
        // and the distance is a real Sun distance at every one of them, not a stray AU value
        CHECK_THAT(distKm, InRange(147.0e6, 152.2e6));
    }
}

TEST_CASE("v2_sun_ecliptic_distance_spans_perihelion_to_aphelion", "[v2]") {
    // The kilometre conversion is the only arithmetic mdcSunEcliptic adds over the core, so it gets
    // an external truth check rather than a round-trip: swept daily across 2026 the extremes must
    // be the published perihelion and aphelion distances, at the right times of year.
    // Measured 2026-09-02: min 147 099 842 km on day 3 (Jan 4), max 152 088 043 km on day 187
    // (Jul 7); published values 147.098e6 km and 152.098e6 km. Over a 1997-2030 five-day sweep the
    // extremes widen only to 147 091 839 / 152 104 422 km.
    double mn = 1e30, mx = 0, slowest = 99, fastest = -99, prevLon = -1;
    int mnDay = -1, mxDay = -1, slowestDay = -1, fastestDay = -1;
    for (int d = 0; d <= 365; ++d) {
        double lonRad = 0, distKm = 0;
        CHECK(mdcSunEcliptic(Eng(2026, 1, 1) + d * 86400.0, &lonRad, &distKm) == 0);
        if (distKm < mn) {
            mn = distKm;
            mnDay = d;
        }
        if (distKm > mx) {
            mx = distKm;
            mxDay = d;
        }
        if (prevLon >= 0) {
            const double stepDeg = std::remainder(lonRad - prevLon, 2 * kPi) / kDeg;
            if (stepDeg < slowest) {
                slowest = stepDeg;
                slowestDay = d;
            }
            if (stepDeg > fastest) {
                fastest = stepDeg;
                fastestDay = d;
            }
        }
        prevLon = lonRad;
    }
    INFO(Str("dist min %.0f km day %d, max %.0f km day %d; step %.6f deg/d day %d .. %.6f deg/d day %d",
             mn, mnDay, mx, mxDay, slowest, slowestDay, fastest, fastestDay));
    CHECK_THAT(mn, InRange(147.05e6, 147.15e6));
    CHECK_THAT(mx, InRange(152.05e6, 152.15e6));
    CHECK_THAT(mnDay, InRange(0, 8));       // perihelion in early January
    CHECK_THAT(mxDay, InRange(180, 190));   // aphelion in early July
    // Kepler's second law ties the distance output to the longitude output: the Sun's apparent
    // daily motion is fastest at perihelion and slowest at aphelion, with the published range
    // 0.9533°–1.0193° per day. Measured 2026-09-02: slowest 0.953228°/d on day 183 (early July),
    // fastest 1.019175°/d on day 365 (early January) — the same days as the distance extremes,
    // which a wrong distance scale could not reproduce.
    CHECK_THAT(slowest, WithinAbs(0.9533, 0.002));
    CHECK_THAT(fastest, WithinAbs(1.0193, 0.002));
    CHECK_THAT(slowestDay, InRange(178, 192));
    CHECK((fastestDay <= 10 || fastestDay >= 358));
}

TEST_CASE("v2_sun_ecliptic_validation_contract", "[v2]") {
    // The other half of G38: the shipped-untested function must honour the same validation contract
    // as the rest of the v2 surface — non-finite time, out-of-domain time and any null out-param
    // are ArgumentRange (5), and nothing is written through a null pointer.
    double lonRad = -1, distKm = -1;
    const double t = Eng(2026, 1, 1);
    constexpr double kCentury = 86400.0 * 36525.0;   // the domain is −40…+10 of these, see below
    CHECK(mdcSunEcliptic(std::nan(""), &lonRad, &distKm) == 5);
    CHECK(mdcSunEcliptic(INFINITY, &lonRad, &distKm) == 5);
    CHECK(mdcSunEcliptic(-INFINITY, &lonRad, &distKm) == 5);
    CHECK(mdcSunEcliptic(std::nextafter(-40.0 * kCentury, -INFINITY), &lonRad, &distKm) == 5);
    CHECK(mdcSunEcliptic(std::nextafter(10.0 * kCentury, INFINITY), &lonRad, &distKm) == 5);
    CHECK(mdcSunEcliptic(t, nullptr, &distKm) == 5);
    CHECK(mdcSunEcliptic(t, &lonRad, nullptr) == 5);
    CHECK(lonRad == -1);   // a rejected call writes nothing
    CHECK(distKm == -1);
    CHECK(mdcSunEcliptic(t, &lonRad, &distKm) == 0);
    CHECK(lonRad != -1);
}

TEST_CASE("v2_every_out_param_is_null_checked", "[v2]") {
    // Audit G39. mdc.cpp's branch coverage sat at 55 % because most of these arms had never been
    // taken: the surface's whole job is validation, so every null-pointer arm of every entry point
    // is exercised here rather than the two or three that happened to be sampled.
    const double t = Eng(2026, 1, 20, 12);
    const double lon = V1Rad(0.0), lat = V1Rad(51.48);
    double a = 0, b = 0, c = 0;
    int i = 0;
    MdcPhaseEvent ev[4];

    CHECK(mdcVersion(nullptr, &i, &i) == 5);
    CHECK(mdcVersion(&i, nullptr, &i) == 5);
    CHECK(mdcVersion(&i, &i, nullptr) == 5);

    CHECK(mdcMoonEcliptic(t, nullptr, &b, &c) == 5);
    CHECK(mdcMoonEcliptic(t, &a, nullptr, &c) == 5);
    CHECK(mdcMoonEcliptic(t, &a, &b, nullptr) == 5);
    CHECK(mdcMoonEquatorial(t, nullptr, &b, &c) == 5);
    CHECK(mdcMoonEquatorial(t, &a, nullptr, &c) == 5);
    CHECK(mdcMoonEquatorial(t, &a, &b, nullptr) == 5);

    CHECK(mdcElongationPrecise(t, nullptr) == 5);
    CHECK(mdcPhaseInfo(t, nullptr, &c) == 5);
    CHECK(mdcPhaseInfo(t, &a, nullptr) == 5);
    CHECK(mdcMoonAge(t, nullptr) == 5);
    CHECK(mdcEarthshine(t, nullptr) == 5);
    CHECK(mdcGmst(t, nullptr) == 5);
    CHECK(mdcMostRecentNewMoon(t, nullptr) == 5);

    CHECK(mdcMoonHorizontal(t, lon, lat, nullptr, &b) == 5);
    CHECK(mdcMoonHorizontal(t, lon, lat, &a, nullptr) == 5);
    CHECK(mdcSunHorizontal(t, lon, lat, nullptr, &b) == 5);
    CHECK(mdcSunHorizontal(t, lon, lat, &a, nullptr) == 5);
    CHECK(mdcMoonBrightLimbAngle(t, lon, lat, nullptr) == 5);

    CHECK(mdcMoonRiseSet(t, lon, lat, nullptr, &b) == 5);
    CHECK(mdcMoonRiseSet(t, lon, lat, &a, nullptr) == 5);
    CHECK(mdcSunRiseSet(t, lon, lat, nullptr, &b) == 5);
    CHECK(mdcSunRiseSet(t, lon, lat, &a, nullptr) == 5);
    CHECK(mdcMoonNextRise(t, lon, lat, nullptr) == 5);

    CHECK(mdcNextPhaseAfter(t, nullptr, &i) == 5);
    CHECK(mdcNextPhaseAfter(t, &a, nullptr) == 5);
    CHECK(mdcPhasesInRange(t, t + 86400.0, ev, 4, nullptr) == 5);
    CHECK(mdcNextZodiacIngress(t, nullptr, &b) == 5);
    CHECK(mdcNextZodiacIngress(t, &a, nullptr) == 5);
    CHECK(mdcNextLunarDayStart(t, lon, lat, nullptr) == 5);

    // ...and the non-finite/out-of-domain time arm of every one of them, which is the other half of
    // the same guard expression. Out-of-domain uses the documented −40…+10 Julian centuries.
    constexpr double kCentury = 86400.0 * 36525.0;
    const double inf = INFINITY;   // INFINITY is a float; the list below must deduce double
    const double tooEarly = std::nextafter(-40.0 * kCentury, -inf);
    const double tooLate = std::nextafter(10.0 * kCentury, inf);
    for (double bad : {std::nan(""), inf, -inf, tooEarly, tooLate}) {
        INFO(Str("bad time %.6g", bad));
        CHECK(mdcMoonEcliptic(bad, &a, &b, &c) == 5);
        CHECK(mdcMoonEquatorial(bad, &a, &b, &c) == 5);
        CHECK(mdcElongationPrecise(bad, &a) == 5);
        CHECK(mdcPhaseInfo(bad, &a, &b) == 5);
        CHECK(mdcMoonAge(bad, &c) == 5);
        CHECK(mdcEarthshine(bad, &a) == 5);
        CHECK(mdcGmst(bad, &a) == 5);
        CHECK(mdcMostRecentNewMoon(bad, &a) == 5);
        CHECK(mdcMoonHorizontal(bad, lon, lat, &a, &b) == 5);
        CHECK(mdcSunHorizontal(bad, lon, lat, &a, &b) == 5);
        CHECK(mdcMoonBrightLimbAngle(bad, lon, lat, &a) == 5);
        CHECK(mdcMoonRiseSet(bad, lon, lat, &a, &b) == 5);
        CHECK(mdcSunRiseSet(bad, lon, lat, &a, &b) == 5);
        CHECK(mdcMoonNextRise(bad, lon, lat, &a) == 5);
        CHECK(mdcNextPhaseAfter(bad, &a, &i) == 5);
        CHECK(mdcNextZodiacIngress(bad, &a, &b) == 5);
        CHECK(mdcLunarDayNumber(bad, lon, lat, &i) == 5);
        CHECK(mdcNextLunarDayStart(bad, lon, lat, &a) == 5);
        CHECK(mdcPhasesInRange(bad, t, ev, 4, &i) == 5);   // t0 and t1 are checked separately
        CHECK(mdcPhasesInRange(t, bad, ev, 4, &i) == 5);
    }
}

TEST_CASE("v2_location_range_contract", "[v2]") {
    // v2 takes RADIANS and accepts only physical values — unlike v1, whose degree range wrapped
    // 180…360 back onto the western hemisphere. Documented in mdc.h: longitude [−π, 2π] inclusive
    // (the radian mirror of v1's historical range), latitude [−π/2, +π/2] with BOTH poles valid.
    // Every boundary is checked from both sides, one ulp apart.
    const double t = Eng(2026, 1, 20, 12);
    double a = 0, b = 0;
    CHECK(mdcMoonHorizontal(t, -kPi, 0.5, &a, &b) == 0);                             // lower edge in
    CHECK(mdcMoonHorizontal(t, std::nextafter(-kPi, -10.0), 0.5, &a, &b) == 5);      // …one ulp out
    CHECK(mdcMoonHorizontal(t, 2 * kPi, 0.5, &a, &b) == 0);                          // upper edge in
    CHECK(mdcMoonHorizontal(t, std::nextafter(2 * kPi, 10.0), 0.5, &a, &b) == 5);    // …one ulp out
    CHECK(mdcMoonHorizontal(t, 0.0, kPi / 2, &a, &b) == 0);                          // north pole
    CHECK(mdcMoonHorizontal(t, 0.0, -kPi / 2, &a, &b) == 0);                         // south pole
    CHECK(mdcMoonHorizontal(t, 0.0, std::nextafter(kPi / 2, 10.0), &a, &b) == 5);
    CHECK(mdcMoonHorizontal(t, 0.0, std::nextafter(-kPi / 2, -10.0), &a, &b) == 5);
    CHECK(mdcMoonHorizontal(t, 0.0, std::nan(""), &a, &b) == 5);                     // non-finite lat
    CHECK(mdcMoonHorizontal(t, std::nan(""), 0.5, &a, &b) == 5);                     // non-finite lon
    CHECK(mdcMoonHorizontal(t, INFINITY, 0.5, &a, &b) == 5);
    // the same predicate guards every location-taking entry point
    int day = 0;
    CHECK(mdcSunHorizontal(t, 0.0, std::nan(""), &a, &b) == 5);
    CHECK(mdcMoonBrightLimbAngle(t, 0.0, std::nan(""), &a) == 5);
    CHECK(mdcMoonRiseSet(t, 0.0, std::nan(""), &a, &b) == 5);
    CHECK(mdcSunRiseSet(t, 0.0, std::nan(""), &a, &b) == 5);
    CHECK(mdcMoonNextRise(t, 0.0, std::nan(""), &a) == 5);
    CHECK(mdcLunarDayNumber(t, 0.0, std::nan(""), &day) == 5);
    CHECK(mdcNextLunarDayStart(t, 0.0, std::nan(""), &a) == 5);
}

TEST_CASE("v2_supported_time_domain_boundaries", "[v2]") {
    // NEW CONTRACT, pinned 2026-09-02 (audit G47). The ephemeris runs on the Espenak/Meeus ΔT
    // model, whose published coverage is the "Five Millennium Canon of Solar Eclipses"
    // (−1999…+3000); the library implements that as −40…+10 Julian centuries from its epoch and
    // rejects anything outside with ArgumentRange. This matters because the ephemeris will NOT
    // self-report a limit — verified this phase that it returns Success with plausible-looking
    // values from year −3000 to +10000 and finite garbage at t = 1e30 — so the boundary is ours to
    // enforce and ours to test. The constants below are recomputed from the DOCUMENTED centuries
    // rather than read from the header, so a silent change to the header fails here.
    constexpr double kCentury = 86400.0 * 36525.0;
    constexpr double kMin = -40.0 * kCentury;
    constexpr double kMax = 10.0 * kCentury;
    double a = 0;
    // exactly on the boundary: accepted, and it really computes (no NaN slipping through)
    CHECK(mdcElongation(kMin, &a) == 0);
    CHECK(std::isfinite(a));
    CHECK(mdcElongation(kMax, &a) == 0);
    CHECK(std::isfinite(a));
    CHECK(mdcGmst(kMin, &a) == 0);
    CHECK_THAT(a, InRange(0.0, 86400.0));
    CHECK(mdcGmst(kMax, &a) == 0);
    CHECK_THAT(a, InRange(0.0, 86400.0));
    // one ulp past either end: rejected
    CHECK(mdcElongation(std::nextafter(kMin, -INFINITY), &a) == 5);
    CHECK(mdcElongation(std::nextafter(kMax, INFINITY), &a) == 5);
    // and the published coverage the boundary was chosen for is inside it
    CHECK(mdcElongation(Eng(-1999, 1, 1), &a) == 0);
    CHECK(mdcElongation(Eng(3000, 1, 1), &a) == 0);
    CHECK(mdcElongation(Eng(-2100, 1, 1), &a) == 5);
    CHECK(mdcElongation(Eng(3100, 1, 1), &a) == 5);
}

TEST_CASE("v2_mid_band_latitudes_scan_the_v2_core", "[v2]") {
    // Audit G39: the rise/set scan picks its coarse step from latitude, and the MIDDLE band of both
    // scans had never been entered through the v2 core — Moon 58°–62° (1 h step) and Sun 63°–66°
    // (1 h step). riseset_tests.cpp exercises them through v1's own copy of the selection in
    // mcobject.cpp; that is a different function and left these lines dark. Same two cities, same
    // window, so the two paths can be compared directly.
    const double dayStart = Eng(2026, 3, 10);
    {
        // Helsinki 60.17°N — Moon mid band. Cross-checked BITWISE against v1 (D4 is fixed, so v1's
        // tz=0 window is exactly this UTC civil day), then against the physical event definition.
        const double lon = V1Rad(24.94), lat = V1Rad(60.17);
        double rise = 0, set = 0, nextRise = 0;
        CHECK(mdcMoonRiseSet(dayStart, lon, lat, &rise, &set) == 0);
        CHECK(mdcMoonNextRise(Eng(2026, 3, 10, 12), lon, lat, &nextRise) == 0);
        Mc mc;
        (void)mcSetLocation(mc, 24.94, 60.17);
        (void)mcSetTime(mc, dayStart + 18 * 3600.0, 0.0);
        double rise1 = 0, set1 = 0, nextRise1 = 0;
        (void)mcMoonGetRiseSet(mc, rise1, set1);
        (void)mcMoonGetNextRise(mc, Eng(2026, 3, 10, 12), nextRise1);
        INFO(Str("moon rise %s set %s nextRise %s", FmtUtc(rise).c_str(), FmtUtc(set).c_str(),
                 FmtUtc(nextRise).c_str()));
        CHECK(rise == rise1);
        CHECK(set == set1);
        CHECK(nextRise == nextRise1);
        CHECK_THAT(rise - dayStart, InRange(0.0, 86400.0));
        CHECK_THAT(set - dayStart, InRange(0.0, 86400.0));
        // Physical check, same convention and band as riseset_tests.cpp: at a reported event the
        // topocentric CENTRE sits −(34′ refraction + the Moon's 14.7′–16.8′ semidiameter) below the
        // horizon. Measured here 2026-09-02: −0.8150° at rise, −0.8141° at set, −0.8157° at the
        // next rise, against targets of −0.8129°/−0.8129° — the 15 s bisection bracket accounts
        // for the rest.
        for (double when : {rise, set, nextRise}) {
            double alt = 0, az = 0;
            (void)mdcMoonHorizontal(when, lon, lat, &alt, &az);
            INFO(Str("event %s alt=%.6f deg", FmtUtc(when).c_str(), alt / kDeg));
            CHECK_THAT(alt / kDeg, InRange(-0.93, -0.73));
        }
        // and the Moon really is climbing through the horizon at the reported next rise
        double altBefore = 0, altAfter = 0, azTmp = 0;
        (void)mdcMoonHorizontal(nextRise - 1800.0, lon, lat, &altBefore, &azTmp);
        (void)mdcMoonHorizontal(nextRise + 1800.0, lon, lat, &altAfter, &azTmp);
        CHECK(altBefore < altAfter);
        CHECK(altBefore < 0);
    }
    {
        // Skellefteå 64.75°N — Sun mid band (the Moon takes the 15 min band at this latitude).
        const double lon = V1Rad(20.95), lat = V1Rad(64.75);
        double rise = 0, set = 0;
        CHECK(mdcSunRiseSet(dayStart, lon, lat, &rise, &set) == 0);
        Mc mc;
        (void)mcSetLocation(mc, 20.95, 64.75);
        (void)mcSetTime(mc, dayStart + 18 * 3600.0, 0.0);
        double rise1 = 0, set1 = 0;
        (void)mcGetSunRiseSet(mc, rise1, set1);
        INFO(Str("sun rise %s set %s", FmtUtc(rise).c_str(), FmtUtc(set).c_str()));
        CHECK(rise == rise1);
        CHECK(set == set1);
        CHECK_THAT((set - rise) / 3600.0, InRange(10.5, 11.7));   // measured 11.121 h near equinox
        // Sun's centre exactly 50′ below the horizon at the event (34′ refraction + 16′
        // semidiameter). Measured 2026-09-02: −0.8451° at rise, −0.8214° at set.
        for (double when : {rise, set}) {
            double alt = 0, az = 0;
            (void)mdcSunHorizontal(when, lon, lat, &alt, &az);
            INFO(Str("event %s alt=%.6f deg", FmtUtc(when).c_str(), alt / kDeg));
            CHECK_THAT(alt / kDeg, WithinAbs(-50.0 / 60.0, 0.08));
        }
    }
}

TEST_CASE("v2_phases_in_range_capacity_contract", "[v2]") {
    // Audit G39: the capacity-exhausted exit of mdcPhasesInRange had never been taken — every
    // existing call had room to spare, so the loop only ever left through the "past t1" break. The
    // header documents a continuation protocol for exactly this case; it is asserted here.
    MdcPhaseEvent all[64];
    int nAll = 0;
    CHECK(mdcPhasesInRange(Eng(2026, 1, 1), Eng(2027, 1, 1), all, 64, &nAll) == 0);
    CHECK(nAll >= 48);   // ~4 events per lunation x 12.4 lunations

    // A short buffer fills exactly and stops: *count == capacity is the "there may be more" signal.
    MdcPhaseEvent page[4];
    int n = -1;
    CHECK(mdcPhasesInRange(Eng(2026, 1, 1), Eng(2027, 1, 1), page, 4, &n) == 0);
    CHECK(n == 4);
    for (int i = 0; i < 4; ++i) {
        CHECK(page[i].when == all[i].when);
        CHECK(page[i].kind == all[i].kind);
    }
    // The documented continuation — t0 = last.when + 60, past the 60 s solver tolerance — resumes
    // exactly where the page ended, with no gap and no repeat.
    MdcPhaseEvent next[4];
    int n2 = -1;
    CHECK(mdcPhasesInRange(page[3].when + 60, Eng(2027, 1, 1), next, 4, &n2) == 0);
    CHECK(n2 == 4);
    CHECK(next[0].when == all[4].when);
    CHECK(next[0].kind == all[4].kind);
    // Zero capacity is a legal request for nothing, not an error; a negative one is ArgumentRange.
    int nZero = -1;
    CHECK(mdcPhasesInRange(Eng(2026, 1, 1), Eng(2027, 1, 1), page, 0, &nZero) == 0);
    CHECK(nZero == 0);
    int nNeg = -1;
    CHECK(mdcPhasesInRange(Eng(2026, 1, 1), Eng(2027, 1, 1), page, -1, &nNeg) == 5);
    CHECK(mdcPhasesInRange(Eng(2027, 1, 1), Eng(2026, 1, 1), page, 4, &nNeg) == 3);   // reversed range
}

TEST_CASE("v2_zodiac_ingress_wraps_through_zero_aries", "[v2]") {
    // Audit G39: the 360°→0° boundary rewrite in the ingress search had never been taken through
    // the v2 core — every sampled start had the Moon below 330°, so the "next multiple of 30" never
    // came out as 360. This is also the branch the norm() clamp (G54) protects: with the old
    // unclamped norm a longitude an ulp below 0° Aries reported as 360°, and the search returned the
    // ingress AFTER the imminent one, ~2.3 days late.
    // Measured 2026-09-02: from 2026-01-21 07:00 UT the Moon is at 330.094°, and the next ingress is
    // 0° Aries at 2026-01-23 13:25 UT, 2.267 days later.
    const double from = Eng(2026, 1, 21, 7, 0);
    double moonLon = 0, moonLat = 0, moonKm = 0;
    CHECK(mdcMoonEcliptic(from, &moonLon, &moonLat, &moonKm) == 0);
    CHECK_THAT(moonLon / kDeg, InRange(330.0, 360.0));   // premise: in the last sign before Aries

    double when = 0, boundary = -1;
    CHECK(mdcNextZodiacIngress(from, &when, &boundary) == 0);
    INFO(Str("from %s (lon %.4f deg) -> %s at %.6f deg", FmtUtc(from).c_str(), moonLon / kDeg,
             FmtUtc(when).c_str(), boundary / kDeg));
    CHECK(boundary == 0.0);   // 360 rewritten to 0, not returned as 360
    CHECK_THAT((when - from) / 86400.0, InRange(1.9, 2.9));
    // and the Moon really is on 0° Aries there, within the search's 60 s bisection
    double lonAt = 0, latAt = 0, kmAt = 0;
    CHECK(mdcMoonEcliptic(when, &lonAt, &latAt, &kmAt) == 0);
    CHECK_THAT(std::remainder(lonAt, 2 * kPi) / kDeg, WithinAbs(0.0, 0.02));
    // the same wrap two lunations later, so this is the rule and not one lucky instant
    for (double f : {Eng(2026, 2, 17, 15, 0), Eng(2026, 3, 17, 0, 0)}) {
        double w = 0, bnd = -1;
        CHECK(mdcNextZodiacIngress(f, &w, &bnd) == 0);
        INFO(Str("from %s -> %.6f deg", FmtUtc(f).c_str(), bnd / kDeg));
        CHECK(bnd == 0.0);
    }
}

TEST_CASE("v2_lunar_day_start_takes_the_new_moon_branch", "[v2]") {
    // Audit G39: mdcNextLunarDayStart returns the EARLIER of the next new moon and the next
    // moonrise, and only the moonrise arm had ever been taken through the v2 core. Day 1 of the
    // traditional count starts at the new moon, so the other arm is the one that defines the cycle.
    // Measured 2026-09-02 at Greenwich/51.48°N: from 2026-02-17 09:00 UT the boundary is the new
    // moon at 12:01:06 UT (USNO publishes 12:01), while the next moonrise is not until
    // 2026-02-18 07:32 UT — 19.5 h later.
    const double lon = V1Rad(0.0), lat = V1Rad(51.48);
    struct {
        double from, usnoNewMoon;
    } cases[] = {
        {Eng(2026, 2, 17, 9, 0), Eng(2026, 2, 17, 12, 1)},
        {Eng(2026, 1, 18, 12, 0), Eng(2026, 1, 18, 19, 52)},
    };
    for (auto& c : cases) {
        double start = 0, nextRise = 0, newMoon = 0, elongAtStart = 0;
        CHECK(mdcNextLunarDayStart(c.from, lon, lat, &start) == 0);
        CHECK(mdcMoonNextRise(c.from, lon, lat, &nextRise) == 0);
        CHECK(mdcMostRecentNewMoon(c.usnoNewMoon + 3600.0, &newMoon) == 0);
        CHECK(mdcElongation(start, &elongAtStart) == 0);
        INFO(Str("from %s -> start %s (next rise %s, %.2f h later)", FmtUtc(c.from).c_str(),
                 FmtUtc(start).c_str(), FmtUtc(nextRise).c_str(), (nextRise - start) / 3600.0));
        CHECK(start > c.from);
        CHECK(start < nextRise);   // the new-moon arm, not the moonrise arm (measured 19.5 h / 12.8 h apart)
        // It IS a new moon, by the defining property rather than by bit-equality: the elongation
        // there is zero. Measured 2026-09-02: 1.3e−5° and 2.1e−5°. Bit-equality would be the wrong
        // assertion — the backward solver is seeded from `from`, so a differently seeded call
        // converges to a root up to its own 0.05 s correction tolerance away (measured 8.6 ms and
        // 45.9 ms apart here), which is far below the 60 s the events are quoted to.
        CHECK_THAT(std::remainder(elongAtStart, 2 * kPi) / kDeg, WithinAbs(0.0, 0.001));
        CHECK_THAT(start, WithinAbs(newMoon, 1.0));
        CHECK_THAT(start, WithinAbs(c.usnoNewMoon, 60.0));   // measured 6.0 s / 4.7 s from USNO
    }
}

TEST_CASE("v2_lunar_day_number_counts_the_partial_final_hour", "[v2]") {
    // Audit G39: LunarDayNumber walks hourly from the new moon and then makes ONE extra check at
    // the queried instant, so that a moonrise in the final partial hour still counts. That last
    // arm had never fired. Measured 2026-09-02 at Greenwich/51.48°N: the new moon is
    // 2026-01-18 19:51:55 UT, so the hourly grid lands on ...:51:55; at 2026-01-19 08:50 UT the
    // last grid point (07:51:55) has the Moon 7.06° below the horizon while the query instant has
    // it 0.39° above — the moonrise at 08:40:03 falls inside the unwalked remainder.
    const double lon = V1Rad(0.0), lat = V1Rad(51.48);
    const double t = Eng(2026, 1, 19, 8, 50);
    double newMoon = 0, altGrid = 0, altNow = 0, az = 0;
    CHECK(mdcMostRecentNewMoon(t, &newMoon) == 0);
    const double lastGridPoint = newMoon + std::floor((t - newMoon) / 3600.0) * 3600.0;
    CHECK(mdcMoonHorizontal(lastGridPoint, lon, lat, &altGrid, &az) == 0);
    CHECK(mdcMoonHorizontal(t, lon, lat, &altNow, &az) == 0);
    INFO(Str("newMoon %s lastGrid %s alt %.4f deg; t alt %.4f deg", FmtUtc(newMoon).c_str(),
             FmtUtc(lastGridPoint).c_str(), altGrid / kDeg, altNow / kDeg));
    CHECK(altGrid < 0);   // premise: the walk ends with the Moon down...
    CHECK(altNow > 0);    // ...and the query instant has it up

    int day = -1, dayAnHourEarlier = -1;
    CHECK(mdcLunarDayNumber(t, lon, lat, &day) == 0);
    CHECK(mdcLunarDayNumber(t - 3600.0, lon, lat, &dayAnHourEarlier) == 0);
    CHECK(day == 2);                      // the rise inside the final hour is counted
    CHECK(dayAnHourEarlier == 1);         // and an hour earlier it has not happened yet
    // v1 carries its own copy of this walk and must agree.
    Mc mc;
    (void)mcSetLocation(mc, 0.0, 51.48);
    (void)mcSetTime(mc, t, 0.0);
    int day1 = -1;
    (void)mcGetRiseCount(mc, day1);
    CHECK(day1 == day);
}

TEST_CASE("v2_phase_scalars_are_true_geometry", "[v2]") {
    // The three phase-scalar corrections shipped 2026-09-02, each pinned by the property the old
    // formula broke. Window: 2026-01-01…2026-07-01, 3 h steps (1448 samples); all numbers below
    // were measured over exactly this window on 2026-09-02.
    //
    // (a) illuminatedFraction is (1 + cos i)/2 on the TRUE phase angle i — the Sun-Moon-Earth angle
    //     AT the Moon — replacing sin²(elongation/2), which used the ecliptic-LONGITUDE difference
    //     and so ignored both the Moon's latitude and the Sun's finite distance (audit G12).
    //     Checked against an INDEPENDENT reconstruction: build the geocentric Moon and Sun position
    //     vectors from the public ecliptic outputs and take the angle between the Moon→Sun and
    //     Moon→Earth directions. That is vector algebra only — it shares none of the
    //     implementation's plane-triangle identity tan i = R sin ψ/(D − R cos ψ). The Sun's
    //     ecliptic latitude is taken as zero, which is the same assumption the implementation
    //     makes (mdcSunEcliptic reports no latitude). Worst deviation measured: 4.4e−16, i.e.
    //     rounding. The superseded sin²(e/2) differs by up to 0.2109 pp over the same window —
    //     six orders of magnitude larger than the tolerance, so this really does discriminate.
    // (b) earthshine is the exact complement, (1 − cos i)/2, off the SAME phase angle: the sum is
    //     1.0 BIT-EXACTLY, not merely to 1e−12. Measured: 1448 of 1448 samples.
    // (c) ageDays is elapsed time since the ACTUAL new moon (USNO's definition), not
    //     phaseFraction x 29.53 mean days. Pinned as the identity it now satisfies and the old
    //     formula could not: ageDays == (t − mdcMostRecentNewMoon(t))/86400, bit-exact in 1448 of
    //     1448 samples. The two definitions differ by up to 18.46 h across this window.
    int n = 0, sumExact = 0, ageExact = 0, statusOr = 0;
    double worstVector = 0, worstVsOldFormula = 0, worstIllum = -1, worstAge = -1;
    for (double t = Eng(2026, 1, 1); t < Eng(2026, 7, 1); t += 3 * 3600.0) {
        double phase = 0, ageDays = 0, illum = 0, earthshine = 0, elong = 0, newMoon = 0;
        double moonLon = 0, moonLat = 0, moonKm = 0, sunLon = 0, sunKm = 0;
        // statuses are OR-ed and asserted once: 1448 iterations x 6 calls would otherwise bury the
        // measured results under nine thousand identical passing assertions
        statusOr |= mdcPhaseInfo(t, &phase, &illum);
        statusOr |= mdcMoonAge(t, &ageDays);
        statusOr |= mdcEarthshine(t, &earthshine);
        statusOr |= mdcElongation(t, &elong);
        statusOr |= mdcMostRecentNewMoon(t, &newMoon);
        statusOr |= mdcMoonEcliptic(t, &moonLon, &moonLat, &moonKm);
        statusOr |= mdcSunEcliptic(t, &sunLon, &sunKm);

        // (a) independent vector reconstruction of the phase angle
        const std::array<double, 3> moon = {moonKm * std::cos(moonLat) * std::cos(moonLon),
                                            moonKm * std::cos(moonLat) * std::sin(moonLon),
                                            moonKm * std::sin(moonLat)};
        const std::array<double, 3> toSun = {sunKm * std::cos(sunLon) - moon[0],
                                             sunKm * std::sin(sunLon) - moon[1], -moon[2]};
        const std::array<double, 3> toEarth = {-moon[0], -moon[1], -moon[2]};
        const double dot = toSun[0] * toEarth[0] + toSun[1] * toEarth[1] + toSun[2] * toEarth[2];
        const double nSun = std::sqrt(toSun[0] * toSun[0] + toSun[1] * toSun[1] + toSun[2] * toSun[2]);
        const double nEarth = std::sqrt(toEarth[0] * toEarth[0] + toEarth[1] * toEarth[1] + toEarth[2] * toEarth[2]);
        const double illumVector = (1 + std::cos(std::acos(dot / (nSun * nEarth)))) / 2;
        worstVector = std::fmax(worstVector, std::fabs(illum - illumVector));

        // (b) exact complementarity
        if (earthshine + illum == 1.0) ++sumExact;
        // (c) age is real elapsed time
        if (ageDays == (t - newMoon) / 86400.0) ++ageExact;

        const double s = std::sin(elong / 2);
        worstVsOldFormula = std::fmax(worstVsOldFormula, std::fabs(illum - s * s));
        worstIllum = std::fmax(worstIllum, std::fabs(illum - 0.5));   // must stay within [0, 1]
        worstAge = std::fmax(worstAge, ageDays);
        ++n;
    }
    CHECK(n == 1448);
    CHECK(statusOr == 0);
    INFO(Str("worstVector=%.3e sumExact=%d/%d ageExact=%d/%d vsOld=%.6f maxAge=%.4f", worstVector,
             sumExact, n, ageExact, n, worstVsOldFormula, worstAge));
    CHECK_THAT(worstVector, WithinAbs(0.0, 1e-12));   // measured 4.4e−16
    CHECK(sumExact == n);                             // bit-exact, no tolerance
    CHECK(ageExact == n);                             // bit-exact, no tolerance
    CHECK(worstVsOldFormula > 0.002);                 // measured 0.002109 — the fix is visible
    CHECK(worstIllum <= 0.5);                         // illuminated fraction never leaves [0, 1]
    CHECK_THAT(worstAge, InRange(29.0, 29.9));        // measured max 29.678 d; synodic months vary

    // The two age definitions really do diverge: measured max 18.46 h over this window, at
    // 2026-02-04 11:30 UT. (v1 keeps the old formula by owner decision; see the note above.)
    double worstAgeGap = 0;
    for (double t = Eng(2026, 1, 1); t < Eng(2026, 3, 1); t += 1800.0) {
        double phase = 0, ageDays = 0, illum = 0;
        (void)mdcPhaseInfo(t, &phase, &illum);
        (void)mdcMoonAge(t, &ageDays);
        worstAgeGap = std::fmax(worstAgeGap, std::fabs(ageDays - phase * 29.53));
    }
    CHECK_THAT(worstAgeGap * 24.0, InRange(18.0, 19.0));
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
