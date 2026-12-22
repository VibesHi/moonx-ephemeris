// ASTRO module eclipses (mdcNextLunarEclipse, mdcNextSolarEclipse) against NASA's Five Millennium
// Canons (goldens/nasa_eclipses.h, tests/gen_nasa_eclipses.py): complete lists in 1900-2100 and in
// 20-year windows across the domain, compared in TD so Delta-T drops out.
#include "testing.h"
#include "../src/mdc_astro.h"
#include "../src/math/deltat.h"
#include "goldens/nasa_eclipses.h"
#include "goldens/solar_local.h"
#include <algorithm>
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

TEST_CASE("lunar_details_match_nasa_durations_and_magnitudes", "[astro][lunar-details]") {
    using namespace nasa_eclipses;
    static_assert(std::size(kLunarDetails) == std::size(kLunar));
    for (std::size_t i = 0; i < std::size(kLunar); ++i) {
        const auto& row = kLunar[i];
        const auto& want = kLunarDetails[i];
        const bool ancient = row.jdTd < kWindows[3].jdStart; // the three windows before AD 500
        CAPTURE(row.date);
        const double t = EngineOfJdTd(row.jdTd);
        MdcLunarEclipse e{};
        REQUIRE(mdcLunarEclipseDetails(t, &e) == 0);
        CHECK(std::fabs(e.gamma - want.gamma) <= (ancient ? .00215 : .000163));
        CHECK(std::fabs(e.penumbralMagnitude - want.penumbral) <= (ancient ? .00406 : .000394));
        CHECK(std::fabs(e.umbralMagnitude - want.umbral) <= (ancient ? .00402 : .000392));
        const auto duration = [&](double a, double b, double minutes, double limit) {
            if (minutes < 0) {
                CHECK(std::isnan(a));
                CHECK(std::isnan(b));
                return;
            }
            CHECK(a < e.greatest);
            CHECK(b > e.greatest);
            CHECK(std::fabs((JdTdOf(b) - JdTdOf(a)) * 86400 - minutes * 60) <= limit);
        };
        duration(e.p1, e.p4, want.penMin, ancient ? 78.62 : 34.04);
        duration(e.u1, e.u4, want.partialMin, ancient ? 85.74 : 6.36);
        duration(e.u2, e.u3, want.totalMin, ancient ? 110.34 : 17.82);
        if (row.kind >= 2) {
            CHECK(e.p1 < e.u1);
            CHECK(e.u4 < e.p4);
        }
        if (row.kind == 4) {
            CHECK(e.u1 < e.u2);
            CHECK(e.u3 < e.u4);
        }
        MdcLunarLocal local{};
        REQUIRE(mdcLunarEclipseLocal(t, -1.2, .7, &local) == 0);
        int j = 0;
        for (double contact : {e.p1, e.u1, e.u2, e.greatest, e.u3, e.u4, e.p4}) {
            const bool visible = (local.visibleMask & (1 << j)) != 0;
            const double alt = local.altitude[j++];
            if (std::isnan(contact)) {
                CHECK_FALSE(visible);
                CHECK(std::isnan(alt));
                continue;
            }
            double a, az, rise, set;
            REQUIRE(mdcMoonHorizontal(contact, -1.2, .7, &a, &az) == 0);
            CHECK(a == alt);
            REQUIRE(mdcMoonRiseSet(contact, -1.2, .7, &rise, &set) == 0);
            REQUIRE((std::isfinite(rise) || std::isfinite(set)));
            CHECK(visible == (!std::isfinite(rise) || set < rise));
        }
    }
}

TEST_CASE("lunar_details_validate_peak_and_location", "[astro][lunar-details]") {
    double peak = 0;
    int kind = 0;
    REQUIRE(mdcNextLunarEclipse(0, &peak, &kind) == 0);
    MdcLunarEclipse d{};
    MdcLunarLocal l{};
    for (double offset : {-3600., 0., 3600.}) {
        REQUIRE(mdcLunarEclipseDetails(peak + offset, &d) == 0);
        CHECK(d.greatest == peak);
        CHECK(mdcLunarEclipseLocal(peak + offset, 0, 0, &l) == 0);
    }
    for (double t : {peak - 3601, peak + 3601, 0., 1e15, std::nan("")}) {
        CHECK(mdcLunarEclipseDetails(t, &d) == 5);
        CHECK(mdcLunarEclipseLocal(t, 0, 0, &l) == 5);
    }
    CHECK(mdcLunarEclipseDetails(peak, nullptr) == 5);
    CHECK(mdcLunarEclipseLocal(peak, 0, 0, nullptr) == 5);
    CHECK(mdcLunarEclipseLocal(peak, -4, 0, &l) == 5);
    CHECK(mdcLunarEclipseLocal(peak, 0, 2, &l) == 5);
    CHECK(mdcLunarEclipseLocal(peak, std::nan(""), 0, &l) == 5);
}

TEST_CASE("solar_local_matches_visible_usno_events_and_nasa_elements", "[astro][solar-local]") {
    constexpr double rad = 3.14159265358979323846 / 180;
    const auto compare = [&](const solar_local::Row& r, bool usno) {
        const std::string date = r.date;
        CAPTURE(date, r.lon, r.lat);
        const bool night = !usno && std::isfinite(r.alt[2]) && r.alt[2] < -5;
        const bool modern = date >= "1900" && date < "2101";
        const double lon = r.lon * rad, lat = r.lat * rad;
        MdcSolarLocal s{};
        REQUIRE(mdcSolarEclipseLocal(r.peak, lon, lat, &s) == 0);
        const double times[] = {s.c1, s.c2, s.maximum, s.c3, s.c4};
        const double timeLimit = usno ? 3.955 : night ? .408 : modern ? 5.304 : 201.054;
        const double magLimit = usno ? .000840 : night ? .000456 : modern ? .000524 : .009751;
        const double areaLimit = usno ? .001134 : night ? .001262 : modern ? .001510 : .011823;
        CHECK(std::fabs(s.magnitude - r.mag) <= magLimit);
        CHECK(std::fabs(s.obscuration - r.area) <= areaLimit);
        CHECK(s.obscuration >= 0);
        CHECK(s.obscuration <= 1);
        // The two skies place these three observers on opposite sides of the
        // inner-contact boundary. Retain the outer and maximum comparisons.
        const bool lostInner = !usno && (date == "-1800-04-03" || date == "-1500-02-17" ||
                                         date == "1986-10-03");
        int printed = 0;
        for (int j = 0; j < 5; ++j) {
            CAPTURE(j);
            const bool inner = j == 1 || j == 3;
            if (std::isfinite(r.times[j])) printed |= 1 << j;
            if (!usno)
                CHECK(std::isfinite(times[j]) == (std::isfinite(r.times[j]) && !(inner && lostInner)));
            if (std::isfinite(r.times[j]) && !(inner && lostInner)) {
                CHECK(std::fabs(times[j] - r.times[j]) <= timeLimit);
                if (usno) {
                    CHECK(std::fabs(s.altitude[j] / rad - r.alt[j]) <= .055);
                    CHECK(std::fabs(std::remainder(s.azimuth[j] / rad - r.az[j], 360)) <= .085);
                }
            }
            if (!std::isfinite(times[j])) {
                CHECK(std::isnan(s.altitude[j]));
                CHECK(std::isnan(s.azimuth[j]));
                CHECK((s.visibleMask & (1 << j)) == 0);
                continue;
            }
            double a, az, rise, set;
            REQUIRE(mdcSunHorizontal(times[j], lon, lat, &a, &az) == 0);
            CHECK(s.altitude[j] == a);
            CHECK(s.azimuth[j] == az);
            REQUIRE(mdcSunRiseSet(times[j], lon, lat, &rise, &set) == 0);
            if (std::isfinite(rise) || std::isfinite(set))
                CHECK(((s.visibleMask & (1 << j)) != 0) == (!std::isfinite(rise) || set < rise));
        }
        if (usno) {
            // C3 is above the sunset threshold on 2014-04-29, and absent in the USNO table.
            CHECK(s.visibleMask == (date == "2014-04-29" ? printed | 8 : printed));
        }
        if (night) CHECK(s.visibleMask == 0);
        if (std::isnan(r.times[2]) && !usno) {
            CHECK(s.magnitude == 0);
            CHECK(s.obscuration == 0);
            CHECK(s.visibleMask == 0);
        } else {
            CHECK(s.c1 <= s.maximum);
            CHECK(s.maximum <= s.c4);
            if (std::isfinite(s.c2)) {
                CHECK(s.c1 < s.c2);
                CHECK(s.c2 <= s.maximum);
                CHECK(s.maximum <= s.c3);
                CHECK(s.c3 < s.c4);
            }
        }
    };
    for (const auto& r : solar_local::kUsno) compare(r, true);
    for (const auto& r : solar_local::kNasa) compare(r, false);
}

namespace {
// The closest approach of the centres near `t`, from the public horizontal directions: the vertex
// of a parabola through the squared chord at three times, taken twice.
double ClosestApproach(double t, double lon, double lat) {
    const auto chordSquared = [&](double u) {
        double mh, ma, sh, sa;
        REQUIRE(mdcMoonHorizontal(u, lon, lat, &mh, &ma) == 0);
        REQUIRE(mdcSunHorizontal(u, lon, lat, &sh, &sa) == 0);
        const double x = std::sin((mh-sh)/2), y = std::sin((ma-sa)/2);
        return 4*(x*x + std::cos(mh)*std::cos(sh)*y*y);
    };
    constexpr double h = 2;
    for (int i = 0; i < 2; ++i) {
        const double left = chordSquared(t-h), right = chordSquared(t+h);
        t += 0.5*h*(left-right)/(left+right-2*chordSquared(t));
    }
    return t;
}
MdcSolarLocal LocalAt(int year, int month, int day, double lonDeg, double latDeg) {
    double peak;
    int kind;
    MdcSolarLocal s{};
    REQUIRE(mdcNextSolarEclipse(Eng(year, month, day)-86400, &peak, &kind) == 0);
    REQUIRE(mdcSolarEclipseLocal(peak, lonDeg*kDeg, latDeg*kDeg, &s) == 0);
    return s;
}
} // namespace

TEST_CASE("solar_local_maximum_is_closest_approach_held_between_contacts", "[astro][solar-local][graze]") {
    // The discs change size during an eclipse. At the edge of the path a short phase can therefore
    // begin after the centres are closest, or end before. Maximum is then the nearer contact.
    struct Site { int year, month, day; double lat, lon; bool inner; };
    const Site sites[] = {
        {2023, 10, 14, 34.029786636, -106.6, true},
        {2023, 10, 14, 34.02978806, -106.6, true},
        {2023, 10, 14, 34.0299, -106.6, true},
        {2024, 4, 8, -13.188231033840459, -96.8, false},
        {2017, 8, 21, -0.14414680593810905, -87.5, false},
        {1999, 2, 16, -13.2764748, 40, false},
        {1999, 8, 11, 16.74810351, -20, false},
        {2023, 10, 14, -11.735159675715192, -106.6, false},
        {2023, 10, 14, -11.73, -106.6, false},
    };
    int held = 0;
    for (const auto& site : sites) {
        CAPTURE(site.year, site.lat);
        const auto s = LocalAt(site.year, site.month, site.day, site.lon, site.lat);
        REQUIRE(std::isfinite(s.c2) == site.inner);
        REQUIRE(std::isfinite(s.c3) == site.inner);
        const double first = site.inner ? s.c2 : s.c1, last = site.inner ? s.c3 : s.c4;
        const double closest = ClosestApproach(s.maximum, site.lon*kDeg, site.lat*kDeg);
        INFO(Str("closest approach %+.4f s from first and %+.4f s from last contact", closest-first, closest-last));
        CHECK(first <= s.maximum);
        CHECK(s.maximum <= last);
        // The library and this parabola agree on closest approach within 0.02 s.
        CHECK(std::abs(s.maximum-std::clamp(closest, first, last)) < .02);
        const bool outside = closest < first-.02 || closest > last+.02;
        if (outside) CHECK(s.maximum == (closest < first ? first : last));
        held += outside;
        // At an outer contact the discs only touch, so the magnitude is zero to rounding.
        const bool touching = !site.inner && (s.maximum == first || s.maximum == last);
        INFO(s.magnitude);
        CHECK((s.magnitude < 1e-11) == touching);
        double alt, az;
        REQUIRE(mdcSunHorizontal(s.maximum, site.lon*kDeg, site.lat*kDeg, &alt, &az) == 0);
        CHECK(s.altitude[2] == alt);
        CHECK(s.azimuth[2] == az);
    }
    CHECK(held == 3); // the first site, 2024 and 2017
}

TEST_CASE("solar_local_maximum_moves_smoothly_from_the_path_edges", "[astro][solar-local][graze]") {
    // The annular eclipse of 6 February 2027, walking south from a northern limit. The limits are
    // the larger of the native and WebAssembly values, rounded up. Their rounding differs by a few
    // milliseconds so close to an edge.
    constexpr double metre = 1/111200.; // degrees of latitude
    const auto at = [](double lon, double lat) { return LocalAt(2027, 2, 6, lon, lat); };
    const auto edge = [&](double lon, double out, double in, bool inner) {
        for (double middle; middle = (out+in)/2, middle != out && middle != in;) {
            const auto s = at(lon, middle);
            (std::isfinite(inner ? s.c2 : s.c1) ? in : out) = middle;
        }
        return std::make_pair(out, in);
    };
    // Edge of the partial eclipse at 90 W. The contacts separate as the square root of the distance,
    // so a step 25 times shorter moves them a fifth as far.
    const double limit = edge(-90, -12, -12.2, false).second;
    const double start = at(-90, limit).maximum;
    double before = start, worst = 0;
    for (int i = 1; i <= 120; ++i) {
        const double now = at(-90, limit-i*.25*metre).maximum;
        worst = std::fmax(worst, std::abs(now-before));
        before = now;
    }
    const double centimetre = std::abs(at(-90, limit-.01*metre).maximum-start);
    // Edge of the annular path at 30 W. C2 and C3 appear a little away from closest approach.
    const auto [partial, annular] = edge(-30, -10.6, -10.7, true);
    const double step = std::abs(at(-30, annular).maximum-at(-30, partial).maximum);
    WARN(Str("maximum moves %.4f s in 0.25 m, %.4f s in 1 cm and %.4f s across the inner edge", worst,
             centimetre, step));
    CHECK(worst < 2.252);
    CHECK(centimetre < .46);
    CHECK(step < .39);
}

TEST_CASE("solar_local_requires_global_peak_and_valid_site", "[astro][solar-local]") {
    double peak = 0;
    int kind = 0;
    REQUIRE(mdcNextSolarEclipse(0, &peak, &kind) == 0);
    MdcSolarLocal s{};
    CHECK(mdcSolarEclipseLocal(peak + 3600, 0, 0, &s) == 0);
    CHECK(mdcSolarEclipseLocal(peak - 3600, 0, 0, &s) == 0);
    CHECK(mdcSolarEclipseLocal(peak - 3601, 0, 0, &s) == 5);
    CHECK(mdcSolarEclipseLocal(peak + 3601, 0, 0, &s) == 5);
    CHECK(mdcSolarEclipseLocal(peak, 0, 0, nullptr) == 5);
    CHECK(mdcSolarEclipseLocal(peak, -4, 0, &s) == 5);
    CHECK(mdcSolarEclipseLocal(peak, 0, -2, &s) == 5);
    CHECK(mdcSolarEclipseLocal(peak, 0, std::nan(""), &s) == 5);
    CHECK(mdcSolarEclipseLocal(std::nan(""), 0, 0, &s) == 5);
    CHECK(mdcSolarEclipseLocal(1e15, 0, 0, &s) == 5);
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
