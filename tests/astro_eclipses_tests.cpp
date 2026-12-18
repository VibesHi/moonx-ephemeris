// ASTRO module eclipses (mdcNextLunarEclipse, mdcNextSolarEclipse) against NASA's Five Millennium
// Canons (goldens/nasa_eclipses.h, tests/gen_nasa_eclipses.py): complete lists in 1900-2100 and in
// 20-year windows across the domain, compared in TD so Delta-T drops out.
#include "testing.h"
#include "../src/mdc_astro.h"
#include "../src/math/deltat.h"
#include "goldens/nasa_eclipses.h"
#include <cmath>
#include <iterator>
#include <limits>
#include <string>
#include <vector>

namespace {
double JdTdOf(double t) { // the library's TT of an engine instant, as a Julian date
    return mdc::TerrestrialTimeDays((t - 64.0) / 86400.0) + 2451545.0;
}
double EngineOfJdTd(double jdTd) { // its inverse (the library's Delta-T inverted)
    const double tt = jdTd - 2451545.0;
    double ut = tt;
    for (int i = 0; i < 4; ++i)
        ut = tt - (mdc::TerrestrialTimeDays(ut) - ut);
    return ut * 86400.0 + 64.0;
}

struct WindowResult {
    int nasa = 0, ours = 0, missing = 0, extra = 0, kindMismatches = 0;
    double rms = 0, worst = 0;
    std::string notes;
};

template <typename Rows, typename Next>
WindowResult Compare(const nasa_eclipses::Window& w, const Rows& rows, Next next) {
    std::vector<const nasa_eclipses::Row*> theirs;
    for (const auto& r : rows)
        if (r.jdTd >= w.jdStart && r.jdTd < w.jdEnd) theirs.push_back(&r);
    WindowResult res;
    res.nasa = (int)theirs.size();
    std::vector<bool> matched(theirs.size(), false);
    double sum2 = 0;
    int n = 0;
    for (double t = EngineOfJdTd(w.jdStart);;) {
        double peak = 0;
        int kind = 0;
        REQUIRE(next(t, &peak, &kind) == 0);
        const double jd = JdTdOf(peak);
        if (!(jd < w.jdEnd)) break;
        t = peak + 60.0;
        ++res.ours;
        int best = -1;
        for (int i = 0; i < (int)theirs.size(); ++i)
            if (std::fabs(theirs[i]->jdTd - jd) < 2.0 &&
                (best < 0 || std::fabs(theirs[i]->jdTd - jd) < std::fabs(theirs[best]->jdTd - jd)))
                best = i;
        if (best < 0 || matched[best]) { // nothing of NASA's near it, or that eclipse found again
            ++res.extra;
            res.notes += Str(" extra(JD %.3f kind %d)", jd, kind);
            continue;
        }
        matched[best] = true;
        const double dt = (jd - theirs[best]->jdTd) * 86400.0;
        sum2 += dt * dt;
        ++n;
        res.worst = std::fmax(res.worst, std::fabs(dt));
        if (kind != theirs[best]->kind) {
            ++res.kindMismatches;
            res.notes += Str(" %s:NASA %s ours %d", theirs[best]->date, theirs[best]->type, kind);
        }
    }
    for (std::size_t i = 0; i < theirs.size(); ++i)
        if (!matched[i]) {
            ++res.missing;
            res.notes += Str(" missing(%s %s)", theirs[i]->date, theirs[i]->type);
        }
    res.rms = n ? std::sqrt(sum2 / n) : 0;
    return res;
}
} // namespace

TEST_CASE("astro_eclipses_match_the_nasa_canons", "[astro]") {
    // The canons use VSOP87 and ELP-2000/82. Their TT peaks can differ from DE441 by
    // several minutes in antiquity. Require an exact event and kind match in each window.
    // For lunar peaks in [1000, 1020), the first term allows for the difference
    // between NASA and DE441. The added second allows for the library's peak error
    // and rounding the fixture's Julian dates to six decimal places (up to 0.0432 s).
    struct Band {
        int firstYear;
        double lunarSec, solarSec;
    };
    const Band bands[] = {
        {-1990, 400, 400}, {-1000, 160, 160}, {0, 45, 40},     {1000, 13.8 + 1.0, 6},
        {1500, 12, 5.5},   {1900, 18, 7.5},   {2500, 15, 7.5}, {2970, 33, 23},
    };
    for (const auto& w : nasa_eclipses::kWindows)
        for (int solar : {0, 1}) {
            const WindowResult r = solar ? Compare(w, nasa_eclipses::kSolar, mdcNextSolarEclipse)
                                         : Compare(w, nasa_eclipses::kLunar, mdcNextLunarEclipse);
            const std::string summary =
                Str("%s %d..%d: NASA %d, ours %d, missing %d, extra %d, kind mismatches %d; dt(TD) RMS %.1f "
                    "s, worst "
                    "%.1f s;%s",
                    solar ? "solar" : "lunar", w.firstYear, w.endYear, r.nasa, r.ours, r.missing, r.extra,
                    r.kindMismatches, r.rms, r.worst, r.notes.c_str());
            INFO(summary);
            if (w.firstYear == 1900) WARN(summary);
            const Band* b = nullptr;
            for (const Band& c : bands)
                if (c.firstYear == w.firstYear) b = &c;
            REQUIRE(b != nullptr);
            CHECK(r.worst <= (solar ? b->solarSec : b->lunarSec));
            CHECK(r.missing == 0);
            CHECK(r.extra == 0);
            CHECK(r.kindMismatches == 0);
            CHECK(r.ours == r.nasa);
        }
}

TEST_CASE("astro_eclipses_grazing_contacts_and_peaks_match_de441", "[astro]") {
    // The TT JDs and kinds below, including the near miss, come from the independent DE
    // calculation summarized in docs/accuracy.md (Eclipses): JPL DE441 with IAU SOFA apparent
    // geocentric positions, minimizing the squared distance to the shadow axis in TT. The solar
    // cases use the canon's two lunar radii. tools/accuracy/run.sh ... tests prints them (see
    // tools/accuracy/README.md).
    const auto check = [](auto next, double jdTt, int expectedKind) {
        CAPTURE(jdTt);
        double peak = 0;
        int kind = 0;
        REQUIRE(next(EngineOfJdTd(jdTt - 1), &peak, &kind) == 0);
        CHECK(kind == expectedKind);
        CHECK(std::fabs(JdTdOf(peak) - jdTt) * 86400.0 < 1.0);
    };
    check(mdcNextSolarEclipse, 1450374.264772264, 2); // -742-11-28, absent from the canon
    check(mdcNextSolarEclipse, 2150515.165111555, 2); // 1175-10-16
    check(mdcNextSolarEclipse, 2273421.765556703, 2); // 1512-04-16
    check(mdcNextSolarEclipse, 2319695.705763959, 2); // 1639-01-04
    check(mdcNextSolarEclipse, 2427807.733168141, 2); // 1935-01-05
    check(mdcNextSolarEclipse, 2629029.001356916, 3); // 2485-12-07, noncentral annular
    check(mdcNextSolarEclipse, 2774289.429955187, 2); // 2883-08-23
    check(mdcNextSolarEclipse, 2778069.779076269, 2); // 2893-12-29
    // The two extremes in the lunar window [1000, 1020).
    check(mdcNextLunarEclipse, 2086418.949597334, 1); // 1000-04-21, largest NASA - DE441 offset
    check(mdcNextLunarEclipse, 2089519.968668137, 2); // 1008-10-17, largest library - DE441 offset

    // 0050-10-04. The penumbra narrowly misses Earth.
    constexpr double miss = 1739597.339133178;
    double peak = 0;
    int kind = 0;
    REQUIRE(mdcNextSolarEclipse(EngineOfJdTd(miss - 1), &peak, &kind) == 0);
    CHECK(JdTdOf(peak) > miss + 1);
}

TEST_CASE("astro_eclipses_api_contract", "[astro]") {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double t = 26.8 * 365.25 * 86400.0;
    double peak = 0;
    int kind = 0;
    for (auto* f : {&mdcNextLunarEclipse, &mdcNextSolarEclipse}) {
        REQUIRE(f(t, &peak, &kind) == 0);
        CHECK(peak > t);
        CHECK((peak - t) / 86400.0 < 200.0); // eclipse seasons recur about every 173 days
        CHECK(kind >= 1);
        CHECK(kind <= 5);
        double again = 0;
        int kind2 = 0;
        REQUIRE(f(peak + 60.0, &again, &kind2) == 0); // enumeration: the next one, strictly after
        CHECK(again > peak + 60.0);
        CHECK(f(nan, &peak, &kind) == 5);
        CHECK(f(1e30, &peak, &kind) == 5);
        CHECK(f(t, nullptr, &kind) == 5);
        CHECK(f(t, &peak, nullptr) == 5);
        const double lo = -40.0 * 36525.0 * 86400.0, hi = 10.0 * 36525.0 * 86400.0;
        CHECK(f(lo, &peak, &kind) == 0);
        CHECK(f(hi, &peak, &kind) == 0); // the answer may lie past the domain top
        CHECK(std::isfinite(peak));
    }
    // Lunar kinds are 1, 2, 4 only; solar 2..5.
    REQUIRE(mdcNextLunarEclipse(t, &peak, &kind) == 0);
    CHECK((kind == 1 || kind == 2 || kind == 4));
}
