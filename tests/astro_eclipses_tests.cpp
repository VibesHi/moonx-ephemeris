// ASTRO module eclipses (mdcNextLunarEclipse, mdcNextSolarEclipse) against NASA's Five Millennium
// Canons (goldens/nasa_eclipses.h, tests/gen_nasa_eclipses.py): complete lists in 1900-2100 and in
// 20-year windows across the domain, compared in TD so Delta-T drops out. Design and measurements:
// _analysis/16 section 18.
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
    // Current state per window, measured 2026-10-20 (_analysis/16 sections 18, 19, 21): the worst |dt| (TD)
    // of greatest eclipse, and the counts of missing, extra and differently-typed eclipses. With the core
    // Moon's and Sun's DE441 corrections every window agrees with NASA in count and type, except two
    // grazing partials missed (NASA "Pe" 1935-01-05, magnitude 0.0013; "Pb" 1512-04-16). Timing is seconds
    // from 500 AD on. Before that NASA's instants run steadily early, to ~330 s at -1990: that is NASA's
    // ephemeris (the canons' VSOP87 / ELP-2000/82) against DE441, not ours. Checked directly on two -1990s
    // lunar eclipses, against DE441's own greatest eclipse: ours +5.6 s and +9.1 s, NASA -351 s and
    // -338 s (_analysis/16-probes/eclipse_de441_check.cpp). Bands may only tighten.
    struct Band {
        int firstYear;
        bool solar;
        double worstSec;
        int missing, extra, kinds;
    };
    const Band bands[] = {
        {-1990, false, 400, 0, 0, 0}, {-1990, true, 400, 0, 0, 0}, {-1000, false, 160, 0, 0, 0},
        {-1000, true, 160, 0, 0, 0},  {0, false, 45, 0, 0, 0},     {0, true, 40, 0, 0, 0},
        {1000, false, 13, 0, 0, 0},   {1000, true, 6, 0, 0, 0},    {1500, false, 12, 0, 0, 0},
        {1500, true, 5.5, 1, 0, 0},   {1900, false, 18, 0, 0, 0},  {1900, true, 7.5, 1, 0, 0},
        {2500, false, 15, 0, 0, 0},   {2500, true, 7.5, 0, 0, 0},  {2970, false, 33, 0, 0, 0},
        {2970, true, 23, 0, 0, 0},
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
                if (c.firstYear == w.firstYear && c.solar == (solar == 1)) b = &c;
            REQUIRE(b != nullptr);
            CHECK(r.worst <= b->worstSec);
            CHECK(r.missing <= b->missing);
            CHECK(r.extra <= b->extra);
            CHECK(r.kindMismatches <= b->kinds);
            CHECK(r.ours == r.nasa - r.missing + r.extra); // every eclipse we report is accounted for
        }
}

TEST_CASE("astro_eclipses_api_contract", "[astro]") {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double t = 26.8 * 365.25 * 86400.0;
    double peak = 0;
    int kind = 0;
    for (auto* f : {&mdcNextLunarEclipse, &mdcNextSolarEclipse}) {
        REQUIRE(f(t, &peak, &kind) == 0);
        CHECK(peak > t);
        CHECK((peak - t) / 86400.0 < 200.0); // eclipse seasons recur every ~173 days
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
