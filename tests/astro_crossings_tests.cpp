// ASTRO module longitude crossings: mdcNextSunLongitude against USNO's equinoxes and solstices
// 1700-2100 (goldens/usno_seasons.h, tests/gen_usno_seasons.py), and the sidereal crossings of the
// Sun and the Moon by their defining residual. Design and measurements: _analysis/16 section 16.
#include "testing.h"
#include "../src/mdc_astro.h"
#include "goldens/usno_seasons.h"
#include <cmath>
#include <iterator>
#include <limits>
#include <string>

namespace {
constexpr double kTwoPiT = 6.283185307179586476925287;
double WrapPi(double r) {
    return std::remainder(r, kTwoPiT);
}
double EngineOfJdUt(double jdUt) { // the library's bridge: UT = (t - 64)/86400 days from J2000.0
    return (jdUt - 2451545.0) * 86400.0 + 64.0;
}
double SunLon(double t) {
    double lon, km;
    mdcSunEcliptic(t, &lon, &km);
    return lon;
}
double MoonLon(double t) {
    double lon, lat, km;
    mdcMoonEcliptic(t, &lon, &lat, &km);
    return lon;
}
double Ayanamsa(double t) {
    double a;
    mdcAyanamsa(t, 0, &a);
    return a;
}
} // namespace

TEST_CASE("astro_sun_crossings_match_usno_seasons", "[astro]") {
    // Current state: every USNO equinox and solstice 1700-2100 (UT, printed to the minute), searched
    // from 10 days before. RAW = ours - printed minute; ROUNDED = ours rounded to the minute - printed
    // (the two methods of docs/accuracy.md section 2). Measured 2026-10-20: _analysis/16 section 16.
    double sum = 0, sum2 = 0, worst = 0;
    int exact = 0, n = 0;
    for (const auto& r : usno_seasons::kRows) {
        double when = 0;
        const double printed = EngineOfJdUt(r.jdUt);
        REQUIRE(mdcNextSunLongitude(printed - 10 * 86400.0, r.kind * kTwoPiT / 4, &when) == 0);
        const double rawMin = (when - printed) / 60.0;
        const double roundedMin = std::round((when - 64.0) / 60.0) - std::round((printed - 64.0) / 60.0);
        INFO(Str("%s: ours %+.3f min (RAW)", r.when, rawMin));
        // Up to ~2055 the bound is USNO's rounding plus the Sun's arcsecond (24 s of time per 1");
        // beyond it the library's Delta-T model leaves USNO's (docs/conventions.md section 3).
        CHECK(std::fabs(rawMin) < (r.jdUt < 2472000.5 ? 1.5 : 2.5));
        sum += rawMin;
        sum2 += rawMin * rawMin;
        worst = std::fmax(worst, std::fabs(rawMin));
        exact += roundedMin == 0.0;
        ++n;
    }
    WARN(Str("Sun crossings vs USNO seasons 1700-2100 (n=%d): RAW mean %+.4f min, RMS %.4f, worst %.3f; "
             "ROUNDED minute-exact %.1f %%",
             n, sum / n, std::sqrt(sum2 / n), worst, 100.0 * exact / n));
}

TEST_CASE("astro_sun_crossings_land_on_their_target_strictly_next", "[astro]") {
    // TRUTH over the whole domain: the Sun's longitude equals the target at the answer, the answer is
    // after `from` by the advance r0 at a rate inside the measured envelope (so no crossing was
    // skipped); continuing from the answer + 60 s (the library's enumeration idiom — the answer may
    // sit a fraction of a millisecond before the exact crossing) finds the next one a year out; and a
    // target equal to the current longitude answers one year out (strictly next). Asserted once, on
    // the first violation, so the assertion count stays meaningful.
    double worstResidual = 0;
    int cases = 0, violations = 0;
    std::string first;
    for (double years = -1999.0; years <= 2998.0; years += 37.3)
        for (double targetDeg = 0.0; targetDeg < 360.0; targetDeg += 29.7) {
            const double from = (years - 2000.0) * 365.25 * 86400.0, target = targetDeg * kTwoPiT / 360.0;
            double when = 0, again = 0, strict = 0;
            const bool ok = mdcNextSunLongitude(from, target, &when) == 0 &&
                            mdcNextSunLongitude(when + 60.0, target, &again) == 0 &&
                            mdcNextSunLongitude(from, SunLon(from), &strict) == 0;
            double r0 = std::fmod(target - SunLon(from), kTwoPiT);
            if (r0 <= 0) r0 += kTwoPiT;
            const double days = (when - from) / 86400.0, deg = r0 * 360 / kTwoPiT;
            const bool good = ok && days > 0 && days * 0.95 <= deg && days * 1.023 >= deg &&
                              (again - when) / 86400.0 > 365.0 && (again - when) / 86400.0 < 366.5 &&
                              (strict - from) / 86400.0 > 365.0 && (strict - from) / 86400.0 < 366.5;
            ++cases;
            if (!good && violations++ == 0)
                first = Str("year %.1f target %.1f: %.3f days for %.2f deg; next %.3f d; strict %.3f d",
                            years, targetDeg, days, deg, (again - when) / 86400.0, (strict - from) / 86400.0);
            worstResidual = std::fmax(worstResidual, std::fabs(WrapPi(SunLon(when) - target)));
        }
    INFO(first);
    CHECK(violations == 0);
    INFO(Str("worst residual %.3e rad over %d searches", worstResidual, cases));
    CHECK(worstResidual < 1e-9);
}

TEST_CASE("astro_sidereal_crossings_land_on_their_target", "[astro]") {
    // TRUTH: (longitude - mdcAyanamsa) equals the sidereal target at the answer; and the sidereal Moon
    // crossing is the core's tropical crossing of target + ayanamsa(answer).
    double worstSun = 0, worstMoon = 0, worstAgree = 0;
    int violations = 0;
    for (double years = -1999.0; years <= 2998.0; years += 61.7)
        for (double targetDeg = 3.0; targetDeg < 360.0; targetDeg += 47.3) {
            const double from = (years - 2000.0) * 365.25 * 86400.0, target = targetDeg * kTwoPiT / 360.0;
            double ws = 0, wm = 0, wt = 0;
            const bool ok =
                mdcNextSunLongitudeSidereal(from, 0, target, &ws) == 0 &&
                mdcNextMoonLongitudeSidereal(from, 0, target, &wm) == 0 && ws > from && wm > from &&
                (ws - from) / 86400.0 < 366.5 && (wm - from) / 86400.0 < 28.0 &&
                mdcNextMoonLongitude(from, std::fmod(target + Ayanamsa(wm) + 2 * kTwoPiT, kTwoPiT), &wt) == 0;
            violations += !ok;
            worstSun = std::fmax(worstSun, std::fabs(WrapPi(SunLon(ws) - Ayanamsa(ws) - target)));
            worstMoon = std::fmax(worstMoon, std::fabs(WrapPi(MoonLon(wm) - Ayanamsa(wm) - target)));
            worstAgree = std::fmax(worstAgree, std::fabs(wt - wm));
        }
    INFO(Str("residuals: Sun %.3e rad, Moon %.3e rad; vs the tropical Moon search %.3f s", worstSun,
             worstMoon, worstAgree));
    // Measured 2026-10-20 over a denser grid (42 880 searches): Sun 1.8e-11 rad, Moon 1.4e-8 rad — the
    // Moon's final linear polish, 5 ms of its motion. Another grid (43 776 searches, 2026-12-03) gave
    // Sun 4.1e-10 rad and, once, Moon 9.4e-8 rad (median 1.5e-11): the Moon's worst depends on the grid.
    CHECK(violations == 0);
    CHECK(worstSun < 1e-9);
    CHECK(worstMoon < 1e-7);
    CHECK(worstAgree < 0.5);
}

TEST_CASE("astro_sidereal_returns_are_the_next_revolution", "[astro]") {
    // A client's own current sidereal longitude, (published longitude - mdcAyanamsa) wrapped to
    // [0, 2pi), as the target: the answer is the NEXT return, one revolution out, never `from` (the
    // natal-instant case of a solar or lunar return). Rounding puts that target within ~1e-15 rad of
    // the solver's own value, on either side.
    int sunWrong = 0, moonWrong = 0, cases = 0;
    for (double years = -1999.0; years <= 2998.0; years += 9.73) {
        const double from = (years - 2000.0) * 365.25 * 86400.0 + years * 977.0;
        const double sunTarget = std::fmod(SunLon(from) - Ayanamsa(from) + 2 * kTwoPiT, kTwoPiT);
        const double moonTarget = std::fmod(MoonLon(from) - Ayanamsa(from) + 2 * kTwoPiT, kTwoPiT);
        double ws = 0, wm = 0;
        REQUIRE(mdcNextSunLongitudeSidereal(from, 0, sunTarget, &ws) == 0);
        REQUIRE(mdcNextMoonLongitudeSidereal(from, 0, moonTarget, &wm) == 0);
        const double sunDays = (ws - from) / 86400.0, moonDays = (wm - from) / 86400.0;
        sunWrong += !(sunDays > 365.0 && sunDays < 366.5);     // a sidereal year, 365.256 d
        moonWrong += !(moonDays > 26.5 && moonDays < 28.5);    // a sidereal month, 27.32 d +- the anomaly
        ++cases;
    }
    INFO(Str("%d cases", cases));
    CHECK(sunWrong == 0);
    CHECK(moonWrong == 0);
    // A crossing closer to `from` than its last bit still answers strictly after it.
    const double from = -1.2e11, target = std::fmod(MoonLon(from) - Ayanamsa(from) + 1e-11 + 2 * kTwoPiT, kTwoPiT);
    double w = 0;
    REQUIRE(mdcNextMoonLongitudeSidereal(from, 0, target, &w) == 0);
    CHECK(w > from);
    CHECK(w - from < 1.0);
}

TEST_CASE("astro_crossings_api_contract", "[astro]") {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double t = 26.8 * 365.25 * 86400.0;
    double w = 0;
    CHECK(mdcNextSunLongitude(nan, 0.0, &w) == 5);
    CHECK(mdcNextSunLongitude(1e30, 0.0, &w) == 5);
    CHECK(mdcNextSunLongitude(t, 7.0, &w) == 5);
    CHECK(mdcNextSunLongitude(t, -3.2, &w) == 5);
    CHECK(mdcNextSunLongitude(t, nan, &w) == 5);
    CHECK(mdcNextSunLongitude(t, 0.0, nullptr) == 5);
    for (auto* f : {&mdcNextSunLongitudeSidereal, &mdcNextMoonLongitudeSidereal}) {
        CHECK(f(nan, 0, 0.0, &w) == 5);
        CHECK(f(t, 1, 0.0, &w) == 5);
        CHECK(f(t, -1, 0.0, &w) == 5);
        CHECK(f(t, 0, 7.0, &w) == 5);
        CHECK(f(t, 0, 0.0, nullptr) == 5);
        CHECK(f(t, 0, -kTwoPiT / 2, &w) == 0); // the longitude range's ends are accepted
        CHECK(f(t, 0, kTwoPiT, &w) == 0);
        CHECK(f(t, 0, nan, &w) == 5);
        CHECK(f(1e30, 0, 0.0, &w) == 5);
        CHECK(f(10.0 * 36525.0 * 86400.0, 0, 0.0, &w) == 0); // the domain's ends are accepted
        CHECK(f(-40.0 * 36525.0 * 86400.0, 0, 0.0, &w) == 0);
    }
    // the domain endpoints are accepted, like every other entry point; near the top the answer may
    // lie past it (the window-overshoot rule of docs/api.md)
    const double hi = 10.0 * 36525.0 * 86400.0;
    CHECK(mdcNextSunLongitude(hi, 0.0, &w) == 0);
    CHECK(w > hi);
    CHECK(std::isfinite(w));
}
