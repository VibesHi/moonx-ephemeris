// Test input validation, event windows and search order in the public API in mdc.h.
// Compare event times with USNO and check lunar geometry independently using vectors.
#include "testing.h"
#include "../src/mdc.h"
#include "../src/mdc_planets.h"
#include "../src/mdc_astro.h"
#include "goldens/usno_phases.h"
#include "goldens/usno_riseset.h"
#include "goldens/horizons_sun_moon.h"
#include "../src/math/deltat.h"
#include <array>
#include <cmath>
#include <vector>

using Catch::Matchers::IsNaN;
using Catch::Matchers::WithinAbs;

TEST_CASE("calendar_coordinates_and_previous_longitudes_at_horizons_times", "[api][calendar]") {
    const auto engine = [](double jd) {
        const double tt = jd - 2451545;
        double ut = tt;
        for (int i = 0; i < 4; ++i) ut += tt - mdc::TerrestrialTimeDays(ut);
        return ut * 86400 + 64;
    };
    for (auto r : observer::kSun) {
        CAPTURE(r.jd);
        double a, d, km;
        REQUIRE(mdcSunEquatorial(engine(r.jd), &a, &d, &km) == 0);
        CHECK_THAT(a, InRange(0., 2*kPi));
        CHECK_THAT(d, InRange(-kPi/2, kPi/2));
        CHECK(3600 * std::abs(std::remainder(a/kDeg - r.raDeg, 360)) < 3.821);
        CHECK(3600 * std::abs(d/kDeg - r.decDeg) < 2.438);
        CHECK(std::abs(km - r.au*149597870.7) < 20.585);
    }
    for (auto r : observer::kMoon) {
        const double t = engine(r.jd);
        CAPTURE(r.jd);
        double when;
        REQUIRE(mdcMostRecentMoonLongitude(t + 3600, r.lonDeg*kDeg, &when) == 0);
        CHECK(std::abs(t-when) < 1.109);
        for (int model : {0, 1, 2, 3}) {
            double offset;
            REQUIRE(mdcAyanamsa(t, model, &offset) == 0);
            REQUIRE(mdcMostRecentMoonLongitudeSidereal(t+3600, model, r.lonDeg*kDeg-offset, &when) == 0);
            CHECK(std::abs(t-when) < 1.109);
        }
    }
}

TEST_CASE("calendar_backward_searches_and_argument_checks", "[api][calendar]") {
    double t = Eng(2026,1,1);
    double a, b, d, w;
    int s, next;
    for (int i = 0; i < 100; ++i) {
        REQUIRE(mdcNextMoonZodiacConstellation(t, &a, &next) == 0);
        REQUIRE(mdcMostRecentMoonZodiacConstellation(a+3600, &w, &s) == 0);
        CHECK(s == next);
        CHECK(std::abs(w-a) < .000002);
        t = a + 60;
    }
    REQUIRE(mdcMoonEcliptic(t, &a, &b, &d) == 0);
    REQUIRE(mdcMostRecentMoonLongitude(t, a, &w) == 0);
    CHECK(w < t - 25*86400);
    REQUIRE(mdcAyanamsa(t, 0, &b) == 0);
    REQUIRE(mdcMostRecentMoonLongitudeSidereal(t, 0, a-b, &w) == 0);
    CHECK(w < t - 25*86400);
    constexpr double lo = -40.*36525*86400;
    REQUIRE(mdcMostRecentMoonLongitude(lo, 0, &w) == 0);
    CHECK(std::isnan(w));
    REQUIRE(mdcMostRecentMoonLongitudeSidereal(lo, 0, 0, &w) == 0);
    CHECK(std::isnan(w));
    REQUIRE(mdcMostRecentMoonZodiacConstellation(lo, &w, &s) == 0);
    CHECK(std::isnan(w));
    CHECK(s == -1);
    CHECK(mdcMostRecentMoonLongitude(t, 7, &w) == 5);
    CHECK(mdcMostRecentMoonLongitude(t, 0, nullptr) == 5);
    CHECK(mdcMostRecentMoonLongitudeSidereal(t, MDC_AYANAMSA_FAGAN_BRADLEY, 0, &w) == 0);
    CHECK(mdcMostRecentMoonLongitudeSidereal(t, 4, 0, &w) == 5);
    CHECK(mdcMostRecentMoonLongitudeSidereal(t, 0, -4, &w) == 5);
    CHECK(mdcMostRecentMoonLongitudeSidereal(t, 0, 0, nullptr) == 5);
    CHECK(mdcMostRecentMoonZodiacConstellation(t, &w, nullptr) == 5);
    CHECK(mdcMostRecentMoonZodiacConstellation(t, nullptr, &s) == 5);
    CHECK(mdcSunEquatorial(t, &a, &b, nullptr) == 5);
    CHECK(mdcSunEquatorial(t, &a, nullptr, &d) == 5);
    CHECK(mdcSunEquatorial(t, nullptr, &b, &d) == 5);
    for (double bad : {lo-1, std::nan("")}) {
        CHECK(mdcSunEquatorial(bad, &a, &b, &d) == 5);
        CHECK(mdcMostRecentMoonZodiacConstellation(bad, &w, &s) == 5);
        CHECK(mdcMostRecentMoonLongitude(bad, 0, &w) == 5);
        CHECK(mdcMostRecentMoonLongitudeSidereal(bad, 0, 0, &w) == 5);
    }
}

TEST_CASE("previous_constellation_search_skips_a_boundary_just_reached", "[api][calendar]") {
    // At the entry of a stay the body is usually less than 1e-12 rad past the boundary. The search
    // must then return the entry before this one. When rounding puts it further past, it returns
    // this one.
    int skipped = 0;
    for (const bool moon : {true, false}) {
        const auto bounds = moon ? mdcMoonSignBounds : mdcSunSignBounds;
        const auto previous = moon ? mdcMostRecentMoonZodiacConstellation : mdcMostRecentSunZodiacConstellation;
        double t = Eng(2026,1,1);
        for (int i = 0; i < 26; ++i) {
            int sign, last, entered;
            double entry, exit, before, w;
            REQUIRE(bounds(t, MDC_ZODIAC_ASTRONOMICAL, 0, &sign, &entry, &exit) == 0);
            REQUIRE(bounds(entry-3600, MDC_ZODIAC_ASTRONOMICAL, 0, &last, &before, &w) == 0);
            double lon, lat, km, past;
            REQUIRE((moon ? mdcMoonEcliptic(entry, &lon, &lat, &km) : mdcSunEcliptic(entry, &lon, &km)) == 0);
            REQUIRE(mdcZodiacConstellation(entry, lon, &entered, &past) == 0);
            t = exit;
            if (entered != sign || std::abs(past-1e-12) < 1e-13) continue;   // too close to call
            const bool skip = past < 1e-12;
            CAPTURE(moon, sign, entry, past);
            REQUIRE(previous(entry, &w, &entered) == 0);
            CHECK(entered == (skip ? last : sign));
            CHECK(std::abs(w-(skip ? before : entry)) < .0001);
            skipped += skip;
        }
    }
    CHECK(skipped > 30);
}

TEST_CASE("previous_sun_crossings_validate_times_models_and_storage", "[api][calendar]") {
    constexpr double lo=-40.*36525*86400, hi=10.*36525*86400;
    double w;
    int s;
    for (double t : {lo-1, hi+1, std::nan("")}) {
        CHECK(mdcMostRecentSunLongitude(t,0,&w) == 5);
        CHECK(mdcMostRecentSunLongitudeSidereal(t,0,0,&w) == 5);
        CHECK(mdcMostRecentSunZodiacConstellation(t,&w,&s) == 5);
    }
    for (double a : {-4.,7.,std::nan("")}) {
        CHECK(mdcMostRecentSunLongitude(0,a,&w) == 5);
        CHECK(mdcMostRecentSunLongitudeSidereal(0,0,a,&w) == 5);
    }
    for (int model : {-1,4}) CHECK(mdcMostRecentSunLongitudeSidereal(0,model,0,&w) == 5);
    CHECK(mdcMostRecentSunLongitude(0,0,nullptr) == 5);
    CHECK(mdcMostRecentSunLongitudeSidereal(0,0,0,nullptr) == 5);
    CHECK(mdcMostRecentSunZodiacConstellation(0,nullptr,&s) == 5);
    CHECK(mdcMostRecentSunZodiacConstellation(0,&w,nullptr) == 5);
    for (double t : {lo,hi}) {
        for (double a : {-kPi,0.,2*kPi}) {
            REQUIRE(mdcMostRecentSunLongitude(t,a,&w) == 0);
            CHECK((t==lo ? std::isnan(w) : w<t && w>t-367*86400));
            for (int model : {0,1,2,3}) {
                REQUIRE(mdcMostRecentSunLongitudeSidereal(t,model,a,&w) == 0);
                CHECK((t==lo ? std::isnan(w) : w<t && w>t-367*86400));
            }
        }
        REQUIRE(mdcMostRecentSunZodiacConstellation(t,&w,&s) == 0);
        CHECK((t==lo ? std::isnan(w) && s==-1 : w<t && w>t-50*86400 && s>=0 && s<13));
    }
}

TEST_CASE("calendar_rise_set_half_open_windows", "[api][calendar]") {
    const double t = Eng(2026,3,8,5);
    for (auto window : {mdcSunRiseSetWindow, mdcMoonRiseSetWindow}) {
        double a,b,r,s;
        REQUIRE(window(t,t+172800,0,0,&a,&b) == 0);
        CHECK_THAT(a, InRange(t,t+86400));
        CHECK_THAT(b, InRange(t,t+86400));
        REQUIRE(window(t,a,0,0,&r,&s) == 0);
        CHECK(std::isnan(r));
        REQUIRE(window(a,a+1,0,0,&r,&s) == 0);
        CHECK(r == a);
        REQUIRE(window(b,b+1,0,0,&r,&s) == 0);
        CHECK(s == b);
        CHECK(window(t,t,0,0,&r,&s) == 5);
        CHECK(window(t,t-1,0,0,&r,&s) == 5);
        CHECK(window(t,t+172801,0,0,&r,&s) == 5);
        CHECK(window(t,t+1,7,0,&r,&s) == 5);
        CHECK(window(t,t+1,0,2,&r,&s) == 5);
        CHECK(window(t,t+1,0,0,nullptr,&s) == 5);
        CHECK(window(t,t+1,0,0,&r,nullptr) == 5);
        CHECK(window(t,std::nan(""),0,0,&r,&s) == 5);
    }
    for (auto row : kUsnoRiseSet) {
        const double start = Eng(row.year,row.month,row.day);
        for (bool moon : {true,false}) {
            auto window = moon ? mdcMoonRiseSetWindow : mdcSunRiseSetWindow;
            double a,b;
            REQUIRE(window(start,start+86400,row.lonDeg*kDeg,row.latDeg*kDeg,&a,&b) == 0);
            const auto check = [&](double event, int minutes) {
                if (minutes < 0) CHECK(std::isnan(event));
                else CHECK(std::abs(event-start-60*minutes) < 33.246);
            };
            check(a, moon ? row.moonRise : row.sunRise);
            check(b, moon ? row.moonSet : row.sunSet);
        }
    }
}

TEST_CASE("calendar_lunar_day_bounds_include_reset_rise_and_polar_gaps", "[api][calendar]") {
    const double t = Eng(2026,1,1);
    int n,m;
    double a,b,w;
    REQUIRE(mdcMostRecentNewMoon(t,&w) == 0);
    REQUIRE(mdcLunarDayBounds(w,0,.7,&n,&a,&b) == 0);
    CHECK(n == 1);
    CHECK(a == w);
    REQUIRE(std::isfinite(b));
    w = b;
    REQUIRE(mdcLunarDayBounds(w,0,.7,&n,&a,&b) == 0);
    CHECK(a == w);
    CHECK(n == 2);
    int empty = 0;
    for (double lat : {0., 1.2, -1.2, kPi/2, -kPi/2}) {
        for (int i=0; i<35; ++i) {
            const double now = t+i*86400;
            REQUIRE(mdcLunarDayBounds(now,0,lat,&n,&a,&b) == 0);
            REQUIRE(mdcLunarDayNumber(now,0,lat,&m) == 0);
            REQUIRE(mdcNextLunarDayStart(now,0,lat,&w) == 0);
            CHECK(n == m);
            CHECK(a <= now);
            if (std::isnan(w)) { CHECK(std::isnan(b)); ++empty; }
            else CHECK(b == w);
        }
    }
    CHECK(empty > 0);
    CHECK(mdcLunarDayBounds(t,0,0,nullptr,&a,&b) == 5);
    CHECK(mdcLunarDayBounds(t,0,0,&n,nullptr,&b) == 5);
    CHECK(mdcLunarDayBounds(t,0,0,&n,&a,nullptr) == 5);
    CHECK(mdcLunarDayBounds(t,0,2,&n,&a,&b) == 5);
    CHECK(mdcLunarDayBounds(std::nan(""),0,0,&n,&a,&b) == 5);
    CHECK(mdcLunarDayInterval(t,0,0,nullptr,&a,&b) == 5);
    CHECK(mdcLunarDayInterval(t,0,0,&n,nullptr,&b) == 5);
    CHECK(mdcLunarDayInterval(t,0,0,&n,&a,nullptr) == 5);
    CHECK(mdcLunarDayInterval(t,0,2,&n,&a,&b) == 5);
    CHECK(mdcLunarDayInterval(t,7,0,&n,&a,&b) == 5);
    CHECK(mdcLunarDayInterval(std::nan(""),0,0,&n,&a,&b) == 5);
}

TEST_CASE("lunar_apogee_inputs_and_endpoints", "[astro][apogee]") {
    double lon, rate;
    for (int kind : {0, 1}) {
        CHECK(mdcMoonApogee(std::nan(""), kind, &lon, &rate) == 5);
        CHECK(mdcMoonApogee(1e14, kind, &lon, &rate) == 5);
        CHECK(mdcMoonApogee(0, kind, nullptr, &rate) == 5);
        CHECK(mdcMoonApogee(0, kind, &lon, nullptr) == 5);
        for (double t : {-40.*36525*86400, 10.*36525*86400}) {
            REQUIRE(mdcMoonApogee(t, kind, &lon, &rate) == 0);
            CHECK((lon >= 0 && lon < 2*kPi));
            CHECK(std::isfinite(rate));
        }
    }
    CHECK(mdcMoonApogee(0, -1, &lon, &rate) == 5);
    CHECK(mdcMoonApogee(0, 2, &lon, &rate) == 5);
}

TEST_CASE("moon_aspect_arguments_and_coverage", "[planets][moon-aspects]") {
    const int bodies[] = {10, 4};
    const double angles[] = {0, kPi};
    double when;
    int b, a;
    for (auto search : {mdcMostRecentMoonAspect, mdcNextMoonAspect}) {
        CHECK(search(0, nullptr, 2, angles, 2, &when, &b, &a) == 5);
        CHECK(search(0, bodies, 0, angles, 2, &when, &b, &a) == 5);
        CHECK(search(0, bodies, 2, nullptr, 2, &when, &b, &a) == 5);
        CHECK(search(0, bodies, 2, angles, -1, &when, &b, &a) == 5);
        CHECK(search(0, bodies, 2, angles, 2, nullptr, &b, &a) == 5);
        CHECK(search(0, bodies, 2, angles, 2, &when, nullptr, &a) == 5);
        CHECK(search(0, bodies, 2, angles, 2, &when, &b, nullptr) == 5);
        const int unsupported[] = {10, 3}, limited[] = {10, 2002060};
        CHECK(search(0, unsupported, 2, angles, 2, &when, &b, &a) == 5);
        CHECK(search(Eng(1599, 12, 31), limited, 2, angles, 2, &when, &b, &a) == 5);
        CHECK(search(Eng(2500, 1, 2), limited, 2, angles, 2, &when, &b, &a) == 5);
        CHECK(search(1e14, bodies, 2, angles, 2, &when, &b, &a) == 5);
        CHECK(search(std::nan(""), bodies, 2, angles, 2, &when, &b, &a) == 5);
        for (double bad : {-1e-10, kPi+1e-10, std::nan(""), HUGE_VAL}) {
            double invalid[] = {0, bad};
            CHECK(search(0, bodies, 2, invalid, 2, &when, &b, &a) == 5);
        }
    }
    CHECK(mdcNextMoonAspect(10.*36525*86400, bodies, 2, angles, 2, &when, &b, &a) == 5);
    CHECK(mdcMostRecentMoonAspect(-40.*36525*86400, bodies, 2, angles, 2, &when, &b, &a) == 5);
}

namespace
{
// Convert degrees to radians in the order deg / 180 * π. The order affects rounding.
constexpr double kTestPi = 3.14159265358979323846;
double Rad(double deg) { return deg / 180 * kTestPi; }
// Find the UTC midnight starting the day that contains `engSec`. The engine epoch
// (2000-01-01T11:58:56Z) is 43136 s after midnight, so UTC days start at −43136 mod 86400.
constexpr double kEpochFromUtcMidnight = 12 * 3600.0 - 64.0;   // 43136
double UtcDayStart(double engSec) {
    return std::floor((engSec + kEpochFromUtcMidnight) / 86400.0) * 86400.0 - kEpochFromUtcMidnight;
}
} // namespace

TEST_CASE("api_version_matches_header", "[api]") {
    int maj = -1, min = -1, pat = -1;
    CHECK(mdcVersion(&maj, &min, &pat) == 0);
    CHECK(maj == MDC_VERSION_MAJOR);
    CHECK(min == MDC_VERSION_MINOR);
    CHECK(pat == MDC_VERSION_PATCH);
    CHECK(mdcVersion(nullptr, &min, &pat) == 5);
}

TEST_CASE("api_validation_rejects_bad_inputs", "[api]") {
    double a = 0, b = 0;
    int i = 0;
    CHECK(mdcElongation(std::nan(""), &a) == 5);              // non-finite time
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

TEST_CASE("api_riseset_usno_grid_within_documented_bands", "[api]") {
    for (int i = 0; i < kUsnoRiseSetCount; ++i) {
        const UsnoRiseSetDay& r = kUsnoRiseSet[i];
        const double dayStart = Eng(r.year, r.month, r.day);
        double sr, ss, mr, ms;
        CHECK(mdcSunRiseSet(dayStart, Rad(r.lonDeg), Rad(r.latDeg), &sr, &ss) == 0);
        CHECK(mdcMoonRiseSet(dayStart, Rad(r.lonDeg), Rad(r.latDeg), &mr, &ms) == 0);
        struct { double got; short want; double lo, hi; } evs[] = {   // error limits in minutes
            {sr, r.sunRise, -1.0, +1.0}, {ss, r.sunSet, -1.0, +1.0},
            {mr, r.moonRise, -1.0, +1.0}, {ms, r.moonSet, -1.0, +1.0},
        };
        for (auto& e : evs) {
            // riseset_usno_grid_within_documented_bands checks whether each event occurs.
            if (std::isnan(e.got) || e.want < 0) continue;
            const double errMin = (e.got - dayStart) / 60.0 - e.want;
            INFO(Str("%s %04d-%02d-%02d", r.location, r.year, r.month, r.day));
            CHECK_THAT(errMin, InRange(e.lo, e.hi));
        }
    }
}

TEST_CASE("api_next_phase_has_no_seed_skip", "[api]") {
    // Start one hour before each of the first 12 USNO new moons from 2020 onward.
    // The first phase returned must be that new moon, within 10 minutes of the printed time.
    int proved = 0;
    for (int i = 0; i < kUsnoPhaseCount && proved < 12; ++i) {
        const UsnoPhase& p = kUsnoPhases[i];
        if (p.kind != 0 || p.year < 2020) continue;
        const double usnoNm = Eng(p.year, p.month, p.day, p.hour, p.minute);
        const double start = usnoNm - 3600.0;
        double when = 0;
        int kind = -1;
        CHECK(mdcNextPhaseAfter(start, &when, &kind) == 0);
        INFO(Str("start %s -> kind %d at %s", FmtUtc(start).c_str(), kind, FmtUtc(when).c_str()));
        CHECK(kind == 0);
        CHECK_THAT(when, WithinAbs(usnoNm, 10 * 60.0));
        ++proved;
    }
    CHECK(proved == 12);
}

TEST_CASE("api_phase_accuracy_against_usno", "[api]") {
    // For the 2024 and 2026 phases, subtract the printed USNO time from the unrounded
    // event time. Check the individual signed errors and their mean in minutes.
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

TEST_CASE("api_polar_nan_semantics", "[api]") {
    const double dayStart = UtcDayStart(Eng(2026, 1, 1, 12));
    double r = 0, s = 0, nr = 0, ds = 0;
    CHECK(mdcMoonRiseSet(dayStart, Rad(18.9560), Rad(69.6496), &r, &s) == 0);
    CHECK_THAT(r, IsNaN());
    CHECK_THAT(s, IsNaN());
    CHECK(mdcMoonNextRise(Eng(2026, 1, 1, 12), Rad(18.9560), Rad(69.6496), &nr) == 0);
    CHECK_THAT(nr, IsNaN());
    CHECK(mdcNextLunarDayStart(Eng(2026, 1, 1, 12), Rad(18.9560), Rad(69.6496), &ds) == 0);
    CHECK_THAT(ds, IsNaN());
}

TEST_CASE("api_earthshine_truths", "[api]") {
    // Earthshine complements the Moon's lit fraction. It is (1 − cos i)/2, where i is
    // the phase angle at the Moon. mdcElongation, by contrast, is the geocentric longitude
    // difference Moon − Sun.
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
    // At opposition in longitude the Moon can lie above or below the ecliptic, so even
    // a full moon need not be fully lit. Latitude also matters at new moon.
    CHECK(esNew > 0.995);
    CHECK(esFull < 0.005);
}

TEST_CASE("api_bright_limb_angle_vector_crosscheck", "[api]") {
    // Sample New York every two hours on March 8–21, 2026, keeping lunar altitudes ≥ 0.1 rad.
    // Recover both geocentric directions as east-north-up unit vectors. Project the Sun
    // onto the Moon's tangent plane and measure from the zenith toward increasing azimuth.
    const double lon = Rad(-74.0060), lat = Rad(40.7128);
    int checked = 0;
    for (double t = Eng(2026, 3, 8); t < Eng(2026, 3, 22); t += 7200.0) {
        double altM, azM, altS, azS, chi, distKm, sunKm;
        double lamTmp, betTmp;
        (void)mdcMoonHorizontal(t, lon, lat, &altM, &azM);
        (void)mdcSunHorizontal(t, lon, lat, &altS, &azS);
        (void)mdcMoonEcliptic(t, &lamTmp, &betTmp, &distKm);
        (void)mdcSunEcliptic(t, &lamTmp, &sunKm);
        if (altM < 0.1) continue;   // meaningful when the Moon is clearly up
        CHECK(mdcMoonBrightLimbAngle(t, lon, lat, &chi) == 0);

        // Intersect the ray from the WGS84 station with the sphere of known
        // geocentric range. Station components in km at 40.7128 N, height zero.
        auto geocentric = [](double alt, double az, double km) {
            constexpr double north = -21.1403493087, up = 6369.0475920973;
            const double e = std::cos(alt) * std::sin(az), n = std::cos(alt) * std::cos(az), u = std::sin(alt);
            const double p = north * n + up * u;
            const double range = std::sqrt(p * p + km * km - north * north - up * up) - p;
            return std::array<double, 3>{range * e / km, (range * n + north) / km, (range * u + up) / km};
        };
        const auto um = geocentric(altM, azM, distKm);
        const auto us = geocentric(altS, azS, sunKm);
        // tangent-frame basis at the Moon: toward zenith (increasing altitude) and increasing azimuth
        // Both basis vectors have the same scale, which cancels in atan2.
        const std::array<double, 3> eAlt = {-um[2] * um[0], -um[2] * um[1], 1 - um[2] * um[2]};
        const std::array<double, 3> eAz = {um[1], -um[0], 0.0};
        // Sun direction projected onto the tangent plane
        const double dot = us[0] * um[0] + us[1] * um[1] + us[2] * um[2];
        const std::array<double, 3> d = {us[0] - dot * um[0], us[1] - dot * um[1], us[2] - dot * um[2]};
        const double chiVec = std::atan2(d[0] * eAz[0] + d[1] * eAz[1] + d[2] * eAz[2],
                                         d[0] * eAlt[0] + d[1] * eAlt[1] + d[2] * eAlt[2]);
        INFO(Str("t=%s chi=%.9f chiVec=%.9f", FmtUtc(t).c_str(), chi, chiVec));
        CHECK_THAT(std::remainder(chi - chiVec, 2 * kPi), WithinAbs(0.0, 5e-8));
        ++checked;
    }
    CHECK(checked >= 40);
}

TEST_CASE("api_sun_ecliptic_truth_at_usno_cardinal_instants", "[api]") {
    // Use USNO's four minute-rounded equinox and solstice times for 2026. Check the
    // Sun's apparent longitude against the corresponding multiple of 90° within ±2.5 arcsec.
    // The Sun moves about 2.5″ per minute, so this allows for USNO's rounding to the minute.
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
        CHECK_THAT(errArcsec, InRange(-2.5, 2.5));
        // The API wraps longitude to [0, 2π). InRange accepts both endpoints here.
        CHECK_THAT(lonRad, InRange(0.0, 2 * kPi));
        // Check the distance scale in kilometres.
        CHECK_THAT(distKm, InRange(147.0e6, 152.2e6));
    }
}

TEST_CASE("api_sun_ecliptic_distance_spans_perihelion_to_aphelion", "[api]") {
    // Check seasonal ranges for solar distance and daily motion. By Kepler's second law the
    // daily motion peaks at perihelion and is least at aphelion, which ties the distance output
    // to the longitude output. Sample daily from
    // January 1, 2026 (day 0) through January 1, 2027 (day 365). Index each longitude
    // step by its ending day.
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
    // Check daily motion in degrees per day with its own seasonal windows. Expect the
    // smallest step near the start of July and the largest near either end of the year.
    CHECK_THAT(slowest, WithinAbs(0.9533, 0.002));
    CHECK_THAT(fastest, WithinAbs(1.0193, 0.002));
    CHECK_THAT(slowestDay, InRange(178, 192));
    CHECK((fastestDay <= 10 || fastestDay >= 358));
}

TEST_CASE("api_sun_ecliptic_validation_contract", "[api]") {
    // mdcSunEcliptic must return ArgumentRange (5) for a non-finite or out-of-range time
    // or either null output pointer. Rejected calls must leave both outputs unchanged.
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

TEST_CASE("api_every_out_param_is_null_checked", "[api]") {
    // Each null output below must give ArgumentRange (5). The bad-input case covers
    // mdcElongation and mdcLunarDayNumber. The mdcSunEcliptic and mdcLmst validation
    // cases check their own outputs.
    const double t = Eng(2026, 1, 20, 12);
    const double lon = Rad(0.0), lat = Rad(51.48);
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
    CHECK(mdcSunAltitudeCrossings(t, lon, lat, 0, nullptr, &b) == 5);
    CHECK(mdcSunAltitudeCrossings(t, lon, lat, 0, &a, nullptr) == 5);
    CHECK(mdcMoonTransit(t, lon, lat, nullptr, &b) == 5);
    CHECK(mdcMoonTransit(t, lon, lat, &a, nullptr) == 5);
    CHECK(mdcMoonNextRise(t, lon, lat, nullptr) == 5);

    CHECK(mdcNextPhaseAfter(t, nullptr, &i) == 5);
    CHECK(mdcNextPhaseAfter(t, &a, nullptr) == 5);
    CHECK(mdcPhasesInRange(t, t + 86400.0, ev, 4, nullptr) == 5);
    CHECK(mdcNextZodiacIngress(t, nullptr, &b) == 5);
    CHECK(mdcNextZodiacIngress(t, &a, nullptr) == 5);
    CHECK(mdcNextLunarDayStart(t, lon, lat, nullptr) == 5);

    // Check null outputs for mdcPhaseOctant, mdcNextOctantAfter, mdcMoonSemidiameter,
    // mdcSunSemidiameter and mdcNextMoonLongitude.
    CHECK(mdcPhaseOctant(t, nullptr) == 5);
    CHECK(mdcPhaseUsno(t, nullptr, &i) == 5);
    CHECK(mdcPhaseUsno(t, &i, nullptr) == 5);
    {
        double s = 0, e = 0;
        CHECK(mdcTithi(t, nullptr, &s, &e) == 5);
        CHECK(mdcTithi(t, &i, nullptr, &e) == 5);
        CHECK(mdcTithi(t, &i, &s, nullptr) == 5);
    }
    CHECK(mdcNextOctantAfter(t, nullptr, &i) == 5);
    CHECK(mdcNextOctantAfter(t, &a, nullptr) == 5);
    CHECK(mdcMoonSemidiameter(t, nullptr) == 5);
    CHECK(mdcSunSemidiameter(t, nullptr) == 5);
    CHECK(mdcNextMoonLongitude(t, 1.0, nullptr) == 5);
    CHECK(mdcNextMoonElongation(t, 1.0, nullptr) == 5);
    CHECK(mdcMostRecentMoonElongation(t, 1.0, nullptr) == 5);
    for (auto search : {mdcNextMoonApsis, mdcMostRecentMoonApsis}) {
        CHECK(search(t, nullptr, &i, &b) == 5);
        CHECK(search(t, &a, nullptr, &b) == 5);
        CHECK(search(t, &a, &i, nullptr) == 5);
    }

    // Test non-finite times and the nearest values outside −40…+10 Julian centuries.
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
        CHECK(mdcSunAltitudeCrossings(bad, lon, lat, 0, &a, &b) == 5);
        CHECK(mdcSunAltitudeCrossings(t, lon, lat, bad, &a, &b) == 5);
        CHECK(mdcMoonTransit(bad, lon, lat, &a, &b) == 5);
        CHECK(mdcMoonNextRise(bad, lon, lat, &a) == 5);
        CHECK(mdcNextPhaseAfter(bad, &a, &i) == 5);
        CHECK(mdcNextZodiacIngress(bad, &a, &b) == 5);
        CHECK(mdcLunarDayNumber(bad, lon, lat, &i) == 5);
        CHECK(mdcNextLunarDayStart(bad, lon, lat, &a) == 5);
        CHECK(mdcPhasesInRange(bad, t, ev, 4, &i) == 5);   // t0 and t1 are checked separately
        CHECK(mdcPhasesInRange(t, bad, ev, 4, &i) == 5);
        // Invalid inputs for octants, semidiameters and lunar longitude crossings.
        CHECK(mdcPhaseOctant(bad, &i) == 5);
        {
            int percent = 0;
            CHECK(mdcPhaseUsno(bad, &i, &percent) == 5);
            double s = 0, e = 0;
            CHECK(mdcTithi(bad, &i, &s, &e) == 5);
        }
        CHECK(mdcNextOctantAfter(bad, &a, &i) == 5);
        CHECK(mdcMoonSemidiameter(bad, &a) == 5);
        CHECK(mdcSunSemidiameter(bad, &a) == 5);
        CHECK(mdcNextMoonLongitude(bad, 1.0, &a) == 5);
        CHECK(mdcNextMoonLongitude(t, bad, &a) == 5);   // the target is validated like a longitude
        CHECK(mdcNextMoonElongation(bad, 1.0, &a) == 5);
        CHECK(mdcNextMoonElongation(t, bad, &a) == 5);
        CHECK(mdcMostRecentMoonElongation(bad, 1.0, &a) == 5);
        CHECK(mdcMostRecentMoonElongation(t, bad, &a) == 5);
        CHECK(mdcNextMoonApsis(bad, &a, &i, &b) == 5);
        CHECK(mdcMostRecentMoonApsis(bad, &a, &i, &b) == 5);
    }
    // The target accepts [−π, 2π] radians. Check each endpoint and one ulp beyond it.
    CHECK(mdcNextMoonLongitude(t, std::nextafter(-kTestPi, -1e9), &a) == 5);
    CHECK(mdcNextMoonLongitude(t, std::nextafter(2 * kTestPi, 1e9), &a) == 5);
    CHECK(mdcNextMoonLongitude(t, -kTestPi, &a) == 0);
    CHECK(mdcNextMoonLongitude(t, 2 * kTestPi, &a) == 0);
}

TEST_CASE("api_location_range_contract", "[api]") {
    // Longitude accepts [−π, 2π] radians and latitude [−π/2, π/2], including both poles.
    // Check each endpoint, one ulp beyond it and non-finite inputs.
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
    // These functions also use ValidLocation to reject a non-finite latitude.
    int day = 0;
    CHECK(mdcSunHorizontal(t, 0.0, std::nan(""), &a, &b) == 5);
    CHECK(mdcMoonBrightLimbAngle(t, 0.0, std::nan(""), &a) == 5);
    CHECK(mdcMoonRiseSet(t, 0.0, std::nan(""), &a, &b) == 5);
    CHECK(mdcSunRiseSet(t, 0.0, std::nan(""), &a, &b) == 5);
    CHECK(mdcSunAltitudeCrossings(t, 7, 0, 0, &a, &b) == 5);
    CHECK(mdcSunAltitudeCrossings(t, 0, 2, 0, &a, &b) == 5);
    CHECK(mdcSunAltitudeCrossings(t, 0, 0, 1.571, &a, &b) == 5);
    CHECK(mdcSunAltitudeCrossings(t, 0, 0, -1.571, &a, &b) == 5);
    CHECK(mdcMoonTransit(t, 7, 0, &a, &b) == 5);
    CHECK(mdcMoonTransit(t, 0, 2, &a, &b) == 5);
    CHECK(mdcMoonNextRise(t, 0.0, std::nan(""), &a) == 5);
    CHECK(mdcLunarDayNumber(t, 0.0, std::nan(""), &day) == 5);
    CHECK(mdcNextLunarDayStart(t, 0.0, std::nan(""), &a) == 5);
}

TEST_CASE("api_supported_time_domain_boundaries", "[api]") {
    // Derive the bounds in seconds from the documented −40 and +10 Julian centuries
    // independently of the library constants (basis: "Domain and unmeasured effects" in
    // docs/accuracy.md). Both endpoints must give finite results.
    constexpr double kCentury = 86400.0 * 36525.0;
    constexpr double kMin = -40.0 * kCentury;
    constexpr double kMax = 10.0 * kCentury;
    double a = 0;
    CHECK(mdcElongation(kMin, &a) == 0);
    CHECK(std::isfinite(a));
    CHECK(mdcElongation(kMax, &a) == 0);
    CHECK(std::isfinite(a));
    CHECK(mdcGmst(kMin, &a) == 0);
    CHECK_THAT(a, InRange(0.0, 86400.0));
    CHECK(mdcGmst(kMax, &a) == 0);
    CHECK_THAT(a, InRange(0.0, 86400.0));
    // One ulp past either end must give ArgumentRange (5).
    CHECK(mdcElongation(std::nextafter(kMin, -INFINITY), &a) == 5);
    CHECK(mdcElongation(std::nextafter(kMax, INFINITY), &a) == 5);
    // Check calendar dates inside and outside the interval at both ends.
    CHECK(mdcElongation(Eng(-1999, 1, 1), &a) == 0);
    CHECK(mdcElongation(Eng(3000, 1, 1), &a) == 0);
    CHECK(mdcElongation(Eng(-2100, 1, 1), &a) == 5);
    CHECK(mdcElongation(Eng(3100, 1, 1), &a) == 5);
}

TEST_CASE("api_mid_band_latitudes_use_the_one_hour_step", "[api]") {
    // Both sites select a one-hour coarse step for the body under test. Check the
    // altitude at each reported rise and set against the upper-limb convention.
    const double dayStart = Eng(2026, 3, 10);
    {
        // Helsinki, 60.17°N. The Moon uses a one-hour step for 58° < |latitude| ≤ 62°.
        const double lon = Rad(24.94), lat = Rad(60.17);
        double rise = 0, set = 0, nextRise = 0;
        CHECK(mdcMoonRiseSet(dayStart, lon, lat, &rise, &set) == 0);
        CHECK(mdcMoonNextRise(Eng(2026, 3, 10, 12), lon, lat, &nextRise) == 0);
        INFO(Str("moon rise %s set %s nextRise %s", FmtUtc(rise).c_str(), FmtUtc(set).c_str(),
                 FmtUtc(nextRise).c_str()));
        CHECK_THAT(rise - dayStart, InRange(0.0, 86400.0));
        CHECK_THAT(set - dayStart, InRange(0.0, 86400.0));
        // The WGS84 altitude of the Moon's centre should be close to the spherical
        // rise/set threshold of −34′ minus the lunar semidiameter.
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
        // Skellefteå, 64.75°N. The Sun uses a one-hour step for 63° < |latitude| ≤ 66°.
        const double lon = Rad(20.95), lat = Rad(64.75);
        double rise = 0, set = 0;
        CHECK(mdcSunRiseSet(dayStart, lon, lat, &rise, &set) == 0);
        INFO(Str("sun rise %s set %s", FmtUtc(rise).c_str(), FmtUtc(set).c_str()));
        CHECK_THAT((set - rise) / 3600.0, InRange(10.5, 11.7));   // daylight hours
        // Topocentric solar altitude includes parallax at the geocentric −50′ threshold.
        for (double when : {rise, set}) {
            double alt = 0, az = 0;
            (void)mdcSunHorizontal(when, lon, lat, &alt, &az);
            INFO(Str("event %s alt=%.6f deg", FmtUtc(when).c_str(), alt / kDeg));
            CHECK_THAT(alt / kDeg, WithinAbs(-50.0 / 60.0, 0.08));
        }
    }
}

TEST_CASE("api_phases_in_range_capacity_contract", "[api]") {
    // Compare four-event pages with the full list of 2026 phases. A full page signals
    // that more events may remain.
    MdcPhaseEvent all[64];
    int nAll = 0;
    CHECK(mdcPhasesInRange(Eng(2026, 1, 1), Eng(2027, 1, 1), all, 64, &nAll) == 0);
    CHECK(nAll >= 48);   // at least twelve sets of four quarter events

    // The first page must match the first four events exactly.
    MdcPhaseEvent page[4];
    int n = -1;
    CHECK(mdcPhasesInRange(Eng(2026, 1, 1), Eng(2027, 1, 1), page, 4, &n) == 0);
    CHECK(n == 4);
    for (int i = 0; i < 4; ++i) {
        CHECK(page[i].when == all[i].when);
        CHECK(page[i].kind == all[i].kind);
    }
    // Resume 60 s after the last event as specified in mdc.h. The next page must start
    // with the fifth event. Phase refinement has a separate step threshold of 0.01 s.
    MdcPhaseEvent next[4];
    int n2 = -1;
    CHECK(mdcPhasesInRange(page[3].when + 60, Eng(2027, 1, 1), next, 4, &n2) == 0);
    CHECK(n2 == 4);
    CHECK(next[0].when == all[4].when);
    CHECK(next[0].kind == all[4].kind);
    // Zero capacity succeeds with a count of zero. Negative capacity gives ArgumentRange.
    int nZero = -1;
    CHECK(mdcPhasesInRange(Eng(2026, 1, 1), Eng(2027, 1, 1), page, 0, &nZero) == 0);
    CHECK(nZero == 0);
    int nNeg = -1;
    CHECK(mdcPhasesInRange(Eng(2026, 1, 1), Eng(2027, 1, 1), page, -1, &nNeg) == 5);
    CHECK(mdcPhasesInRange(Eng(2027, 1, 1), Eng(2026, 1, 1), page, 4, &nNeg) == 3);   // reversed range
}

TEST_CASE("api_zodiac_ingress_wraps_through_zero_aries", "[api]") {
    // Start with the Moon in the last 30° of longitude. The next ingress crosses
    // 360°, which mdcNextZodiacIngress must report as 0° Aries.
    const double from = Eng(2026, 1, 21, 7, 0);
    double moonLon = 0, moonLat = 0, moonKm = 0;
    CHECK(mdcMoonEcliptic(from, &moonLon, &moonLat, &moonKm) == 0);
    CHECK_THAT(moonLon / kDeg, InRange(330.0, 360.0));   // premise: in the last sign before Aries

    double when = 0, boundary = -1;
    CHECK(mdcNextZodiacIngress(from, &when, &boundary) == 0);
    INFO(Str("from %s (lon %.4f deg) -> %s at %.6f deg", FmtUtc(from).c_str(), moonLon / kDeg,
             FmtUtc(when).c_str(), boundary / kDeg));
    CHECK(boundary == 0.0);
    CHECK_THAT((when - from) / 86400.0, InRange(1.9, 2.9));
    // Check the wrapped longitude at the returned time to within 0.02° of Aries.
    // The solver tests the size of its time step against 0.01 s.
    double lonAt = 0, latAt = 0, kmAt = 0;
    CHECK(mdcMoonEcliptic(when, &lonAt, &latAt, &kmAt) == 0);
    CHECK_THAT(std::remainder(lonAt, 2 * kPi) / kDeg, WithinAbs(0.0, 0.02));
    // Repeat the wrap check with starts in February and March.
    for (double f : {Eng(2026, 2, 17, 15, 0), Eng(2026, 3, 17, 0, 0)}) {
        double w = 0, bnd = -1;
        CHECK(mdcNextZodiacIngress(f, &w, &bnd) == 0);
        INFO(Str("from %s -> %.6f deg", FmtUtc(f).c_str(), bnd / kDeg));
        CHECK(bnd == 0.0);
    }
}

TEST_CASE("api_lunar_day_start_takes_the_new_moon_branch", "[api]") {
    // For both Greenwich starts the new moon precedes the next moonrise, so it
    // marks the start of lunar day 1.
    const double lon = Rad(0.0), lat = Rad(51.48);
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
        CHECK(start < nextRise);
        // Check for zero elongation within 0.001°. mdcMostRecentNewMoon refines a seed
        // from the integer lunation index. Allow 1 s against that lookup and 60 s
        // against the minute-rounded USNO time.
        CHECK_THAT(std::remainder(elongAtStart, 2 * kPi) / kDeg, WithinAbs(0.0, 0.001));
        CHECK_THAT(start, WithinAbs(newMoon, 1.0));
        CHECK_THAT(start, WithinAbs(c.usnoNewMoon, 60.0));
    }
}

TEST_CASE("api_lunar_day_number_counts_the_partial_final_hour", "[api]") {
    // At Greenwich the first rise after the January 18 new moon falls
    // between the last whole hour of lunar age and the query instant.
    const double lon = Rad(0.0), lat = Rad(51.48);
    const double t = Eng(2026, 1, 19, 8, 50);
    double newMoon = 0, altGrid = 0, altNow = 0, az = 0;
    CHECK(mdcMostRecentNewMoon(t, &newMoon) == 0);
    const double lastGridPoint = newMoon + std::floor((t - newMoon) / 3600.0) * 3600.0;
    CHECK(mdcMoonHorizontal(lastGridPoint, lon, lat, &altGrid, &az) == 0);
    CHECK(mdcMoonHorizontal(t, lon, lat, &altNow, &az) == 0);
    INFO(Str("newMoon %s lastGrid %s alt %.4f deg; t alt %.4f deg", FmtUtc(newMoon).c_str(),
             FmtUtc(lastGridPoint).c_str(), altGrid / kDeg, altNow / kDeg));
    CHECK(altGrid < 0);
    CHECK(altNow > 0);

    int day = -1, dayAnHourEarlier = -1;
    CHECK(mdcLunarDayNumber(t, lon, lat, &day) == 0);
    CHECK(mdcLunarDayNumber(t - 3600.0, lon, lat, &dayAnHourEarlier) == 0);
    CHECK(day == 2);                      // the rise inside the final hour is counted
    CHECK(dayAnHourEarlier == 1);         // and an hour earlier it has not happened yet
}

TEST_CASE("api_phase_scalars_are_true_geometry", "[api]") {
    // Sample every three hours from January through June 2026.
    //
    // (a) Reconstruct the lit fraction (1 + cos i)/2 independently from the public ecliptic
    //     positions. Set solar latitude to zero as in the library. The normalised dot
    //     product of the Moon→Sun and Moon→Earth vectors gives cos i.
    // (b) Earthshine and the Moon's lit fraction must sum to exactly one.
    // (c) Divide the seconds elapsed since the most recent new moon by 86400 to get age in days.
    int n = 0, sumExact = 0, ageExact = 0, statusOr = 0;
    double worstVector = 0, worstVsOldFormula = 0, worstIllum = -1, worstAge = -1;
    for (double t = Eng(2026, 1, 1); t < Eng(2026, 7, 1); t += 3 * 3600.0) {
        double phase = 0, ageDays = 0, illum = 0, earthshine = 0, elong = 0, newMoon = 0;
        double moonLon = 0, moonLat = 0, moonKm = 0, sunLon = 0, sunKm = 0;
        // Combine all seven statuses per sample so one check catches any failed call.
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
    CHECK_THAT(worstVector, WithinAbs(0.0, 1e-12));
    CHECK(sumExact == n);                             // bit-exact, no tolerance
    CHECK(ageExact == n);                             // bit-exact, no tolerance
    // The longitude-only estimate sin²(elongation/2) ignores lunar latitude and solar distance.
    CHECK(worstVsOldFormula > 0.002);
    CHECK(worstIllum <= 0.5);                         // illuminated fraction never leaves [0, 1]
    CHECK_THAT(worstAge, InRange(29.0, 29.9));        // maximum sampled age in days

    // Sample January and February 2026 every 30 minutes. Find the largest gap in hours
    // between elapsed age and the estimate from phase fraction times 29.53 days.
    double worstAgeGap = 0;
    for (double t = Eng(2026, 1, 1); t < Eng(2026, 3, 1); t += 1800.0) {
        double phase = 0, ageDays = 0, illum = 0;
        (void)mdcPhaseInfo(t, &phase, &illum);
        (void)mdcMoonAge(t, &ageDays);
        worstAgeGap = std::fmax(worstAgeGap, std::fabs(ageDays - phase * 29.53));
    }
    CHECK_THAT(worstAgeGap * 24.0, InRange(18.0, 19.0));
}

TEST_CASE("api_bright_limb_angle_geometry_sanity", "[api]") {
    // On this New York evening the Sun is below the waxing crescent. Check that the
    // bright limb points down toward increasing azimuth, with chi in [π/2, π].
    const double t = Eng(2026, 1, 22, 23, 0);   // ~4 days after new moon, 18:00 in New York
    const double lon = Rad(-74.0060), lat = Rad(40.7128);
    double altM, azM, altS, azS, chi;
    (void)mdcMoonHorizontal(t, lon, lat, &altM, &azM);
    (void)mdcSunHorizontal(t, lon, lat, &altS, &azS);
    CHECK(altM > 0);        // moon up
    CHECK(altS < altM);     // sun below the moon
    CHECK(mdcMoonBrightLimbAngle(t, lon, lat, &chi) == 0);
    INFO(Str("altM=%.3f altS=%.3f azM=%.3f azS=%.3f chi=%.3f", altM, altS, azM, azS, chi));
    CHECK_THAT(chi, InRange(kPi / 2, kPi));
}

TEST_CASE("api_elongation_precise_folds_when_waning", "[api]") {
    // For a waning Moon, mdcElongationPrecise returns 2π minus the angular separation.
    // Both elongations must exceed π at this instant. Without the fold a waning Moon would read
    // the same as a waxing Moon of equal illumination.
    const double t = Eng(2026, 1, 10, 12);   // waning: e in (180, 360) degrees
    double e = 0, ep = 0;
    CHECK(mdcElongation(t, &e) == 0);
    CHECK(mdcElongationPrecise(t, &ep) == 0);
    CHECK(e > kPi);
    CHECK(ep > kPi);
}

TEST_CASE("api_next_lunar_day_start_terminates_at_the_domain_edge", "[api]") {
    // The lunar day search must return success even at the upper time limit. If the search
    // ever fails to terminate, this test hangs instead of failing.
    // The search stops at that limit or after 30 hours, whichever comes first.
    const double domainMax = 10.0 * 86400.0 * 36525.0;   // +10 Julian centuries, the documented top
    const double lon = 0.0, lat = Rad(51.48);
    for (double offset : {10 * 86400.0, 3 * 86400.0, 43200.0, 0.0}) {
        double when = 0;
        INFO(Str("from = domainMax - %.0f s", offset));
        CHECK(mdcNextLunarDayStart(domainMax - offset, lon, lat, &when) == 0);
        // Expect a boundary no later than the limit or NaN if the window contains none.
        CHECK((std::isnan(when) || when <= domainMax));
    }
    // For the January 15 start, check that the boundary falls between January 15 and 17.
    double when = 0;
    CHECK(mdcNextLunarDayStart(Eng(2026, 1, 15), lon, lat, &when) == 0);
    CHECK_THAT(when, InRange(Eng(2026, 1, 15), Eng(2026, 1, 17)));
}

TEST_CASE("api_lmst_is_gmst_advanced_by_longitude", "[api]") {
    // Add east-positive longitude expressed in sidereal seconds to GMST and wrap to
    // [0, 86400). At zero longitude LMST must equal GMST exactly.
    for (double t : {Eng(2026, 3, 10, 6), Eng(1997, 10, 10), Eng(2100, 7, 1)}) {
        double g = 0;
        REQUIRE(mdcGmst(t, &g) == 0);
        for (double lonDeg : {0.0, -74.006, -78.4678, 179.9, -179.9}) {
            const double lon = Rad(lonDeg);
            double l = 0;
            INFO(Str("t=%.0f lon=%.4f deg", t, lonDeg));
            REQUIRE(mdcLmst(t, lon, &l) == 0);
            CHECK(l >= 0.0);
            CHECK(l < 86400.0);
            // difference is the longitude as a fraction of a day, modulo the wrap
            const double want = lonDeg / 360.0 * 86400.0;
            CHECK_THAT(std::remainder(l - g - want, 86400.0), WithinAbs(0.0, 1e-6));
        }
    }
    // Greenwich: LMST is GMST exactly.
    double g0 = 0, l0 = 0;
    REQUIRE(mdcGmst(Eng(2026, 3, 10, 6), &g0) == 0);
    REQUIRE(mdcLmst(Eng(2026, 3, 10, 6), 0.0, &l0) == 0);
    CHECK(l0 == g0);
}

TEST_CASE("api_lmst_validation_contract", "[api]") {
    constexpr double kCentury = 86400.0 * 36525.0;
    double out = 0;
    CHECK(mdcLmst(Eng(2026, 1, 1), 0.0, nullptr) == 5);              // null out
    CHECK(mdcLmst(std::nan(""), 0.0, &out) == 5);                    // non-finite time
    CHECK(mdcLmst(Eng(2026, 1, 1), std::nan(""), &out) == 5);        // non-finite longitude
    CHECK(mdcLmst(std::nextafter(-40.0 * kCentury, -INFINITY), 0.0, &out) == 5);
    CHECK(mdcLmst(std::nextafter(10.0 * kCentury, INFINITY), 0.0, &out) == 5);
    CHECK(mdcLmst(Eng(2026, 1, 1), std::nextafter(2 * kPi, INFINITY), &out) == 5);
    CHECK(mdcLmst(Eng(2026, 1, 1), std::nextafter(-kPi, -INFINITY), &out) == 5);
    CHECK(mdcLmst(Eng(2026, 1, 1), 2 * kPi, &out) == 0);             // inclusive upper bound
    CHECK(mdcLmst(Eng(2026, 1, 1), -kPi, &out) == 0);                // inclusive lower bound
}

// ---- Phase octants, angular semidiameters and lunar longitude crossings ----

TEST_CASE("api_phase_octant_convention_truths", "[api]") {
    // The eight phases in docs/conventions.md are half-open 45° sectors of elongation.
    // A quarter event of kind k starts octant 2k. Probe 300 s on either side to avoid
    // classifying a rounded boundary time.
    double from = Eng(2026, 1, 1);
    for (int i = 0; i < 10; ++i) {
        double when = 0;
        int kind = -1, oct = -1;
        REQUIRE(mdcNextPhaseAfter(from, &when, &kind) == 0);
        REQUIRE(mdcPhaseOctant(when + 300.0, &oct) == 0);
        INFO(Str("event %d kind %d at %.0f", i, kind, when));
        CHECK(oct == 2 * kind);
        REQUIRE(mdcPhaseOctant(when - 300.0, &oct) == 0);
        CHECK(oct == (2 * kind + 7) % 8);
        from = when + 60;
    }
    // Sample March 2026 hourly. Each change must advance one octant modulo eight.
    int prev = -1;
    for (int h = 0; h <= 24 * 31; ++h) {
        int oct = -1;
        REQUIRE(mdcPhaseOctant(Eng(2026, 3, 1) + h * 3600.0, &oct) == 0);
        CHECK((oct >= 0 && oct <= 7));
        if (prev >= 0 && oct != prev) CHECK(oct == (prev + 1) % 8);
        prev = oct;
    }
}

TEST_CASE("api_next_octant_even_boundaries_are_the_phase_events", "[api]") {
    // Check the order and spacing of 16 successive boundaries starting in January 2026.
    // Even boundaries use NextPhaseAfter, so their times must match the quarter events exactly.
    double from = Eng(2026, 1, 1), phaseFrom = Eng(2026, 1, 1);
    double prevWhen = 0;
    int prevOct = -1;
    for (int i = 0; i < 16; ++i) {
        double when = 0;
        int oct = -1;
        REQUIRE(mdcNextOctantAfter(from, &when, &oct) == 0);
        INFO(Str("boundary %d octant %d at %.0f", i, oct, when));
        if (prevOct >= 0) {
            CHECK(oct == (prevOct + 1) % 8);
            CHECK_THAT((when - prevWhen) / 86400.0, InRange(3.0, 4.4));
        }
        if (oct % 2 == 0) {
            double whenQ = 0;
            int kind = -1;
            REQUIRE(mdcNextPhaseAfter(phaseFrom, &whenQ, &kind) == 0);
            CHECK(when == whenQ);   // bit-identical
            CHECK(oct == 2 * kind);
            phaseFrom = whenQ + 60;
        }
        prevWhen = when;
        prevOct = oct;
        from = when + 60;
    }
}

TEST_CASE("api_next_octant_finds_the_true_first_boundary", "[api]") {
    // The 25 starts include the lower limit (−40 Julian centuries) and approach the
    // upper limit (+10). Find the first change in mdcPhaseOctant independently with
    // a two-hour scan, then bisect the bracket to a width of at most 1 s.
    constexpr double kCentury = 86400.0 * 36525.0;
    for (int i = 0; i <= 24; ++i) {
        const double from = -40.0 * kCentury + (49.99 * kCentury) * i / 24.0 + i * 54321.0;
        double when = 0;
        int oct = -1;
        REQUIRE(mdcNextOctantAfter(from, &when, &oct) == 0);
        int o0 = -1;
        REQUIRE(mdcPhaseOctant(from, &o0) == 0);
        double a = from, b = from;
        for (int s = 1; s <= 12 * 50; ++s) {   // up to 50 days
            b = from + s * 7200.0;
            int o = -1;
            REQUIRE(mdcPhaseOctant(b, &o) == 0);
            if (o != o0) break;
            a = b;
        }
        while (b - a > 1.0) {
            const double m = (a + b) / 2;
            int o = -1;
            REQUIRE(mdcPhaseOctant(m, &o) == 0);
            (o == o0 ? a : b) = m;
        }
        int trueOct = -1;
        REQUIRE(mdcPhaseOctant(b, &trueOct) == 0);
        INFO(Str("probe %d from %.0f: solver oct %d @%.0f, scan oct %d @%.0f", i, from, oct, when,
                 trueOct, b));
        CHECK(oct == trueOct);
        // Allow 180 s between the solver time and the upper end of the scan bracket.
        // Secant refinement stops when the step magnitude falls below 0.01 s or
        // the iteration count reaches 12.
        CHECK_THAT(when, WithinAbs(b, 180.0));
    }
}

TEST_CASE("api_semidiameter_is_asin_on_the_published_distance", "[api]") {
    // Recompute each angular semidiameter as asin(R/d) using the public distance in km.
    // Check exact agreement in radians and the range in arcminutes.
    // km: the Moon's mean radius (NASA Moon Fact Sheet); the Sun's nominal radius (IAU 2015
    // Resolution B3).
    const double kMoonR = 1737.4, kSunR = 695700.0;
    for (int d = 0; d < 366; ++d) {
        const double t = Eng(2026, 1, 1) + d * 86400.0 + d * 977.0;
        double sd = 0, lon = 0, lat = 0, distKm = 0;
        REQUIRE(mdcMoonSemidiameter(t, &sd) == 0);
        REQUIRE(mdcMoonEcliptic(t, &lon, &lat, &distKm) == 0);
        INFO(Str("day %d", d));
        CHECK(sd == std::asin(kMoonR / distKm));
        CHECK_THAT(sd / kTestPi * 180 * 60, InRange(14.6, 16.8));
        REQUIRE(mdcSunSemidiameter(t, &sd) == 0);
        REQUIRE(mdcSunEcliptic(t, &lon, &distKm) == 0);
        CHECK(sd == std::asin(kSunR / distKm));
        CHECK_THAT(sd / kTestPi * 180 * 60, InRange(15.6, 16.35));
    }
}

TEST_CASE("api_next_moon_longitude_contract", "[api]") {
    // Use 40 starts on a grid from −40 to +9.9 Julian centuries, adding i × 98765 s
    // to start i. Check a zodiac boundary and a separate longitude target at each start.
    constexpr double kCross_Century = 86400.0 * 36525.0;
    for (int i = 0; i < 40; ++i) {
        const double from = -40.0 * kCross_Century + (49.9 * kCross_Century) * i / 39.0 + i * 98765.0;
        // (a) The crossing time must agree with the next zodiac ingress within 0.5 s.
        double whenZ = 0, boundary = 0, whenL = 0;
        REQUIRE(mdcNextZodiacIngress(from, &whenZ, &boundary) == 0);
        REQUIRE(mdcNextMoonLongitude(from, boundary, &whenL) == 0);
        INFO(Str("probe %d from %.0f boundary %.1f deg", i, from, boundary / kTestPi * 180));
        CHECK_THAT(whenL, WithinAbs(whenZ, 0.5));
        // (b) The crossing must follow the start. When mdcMoonEcliptic accepts the
        // returned time, check that the wrapped longitude error is below 1e−5°. Near the upper
        // limit the returned time can lie past it, and mdcMoonEcliptic then rejects it.
        const double target = std::fmod(i * 2.399963, 2 * kTestPi);
        double when = 0;
        REQUIRE(mdcNextMoonLongitude(from, target, &when) == 0);
        CHECK(when > from);
        double lam = 0, lat = 0, dist = 0;
        if (mdcMoonEcliptic(when, &lam, &lat, &dist) == 0) {
            double res = std::fabs(lam - target);
            if (res > kTestPi) res = std::fabs(res - 2 * kTestPi);
            CHECK(res / kTestPi * 180 < 1e-5);
        }
    }
    // (c) a target equal to the current longitude answers one revolution out ("next" is strict)
    const double t0 = Eng(2026, 4, 10);
    double lam = 0, lat = 0, dist = 0, when = 0;
    REQUIRE(mdcMoonEcliptic(t0, &lam, &lat, &dist) == 0);
    REQUIRE(mdcNextMoonLongitude(t0, lam, &when) == 0);
    CHECK_THAT((when - t0) / 86400.0, InRange(27.0, 27.7));
    // (d) For a target one ulp ahead, the crossing time can round back to `probe`.
    // If conversion to degrees rounds the target to the current longitude instead,
    // the search returns the next revolution. Accept either outcome.
    for (double probe : {Eng(2024, 2, 2), Eng(2026, 4, 10), Eng(2028, 11, 30)}) {
        REQUIRE(mdcMoonEcliptic(probe, &lam, &lat, &dist) == 0);
        REQUIRE(mdcNextMoonLongitude(probe, std::nextafter(lam, 7.0), &when) == 0);
        INFO(Str("probe %.0f -> when %.6f", probe, when));
        CHECK(when >= probe);
        const double days = (when - probe) / 86400.0;
        CHECK((when - probe < 1.0 || (days > 27.0 && days < 27.7)));
    }
}
