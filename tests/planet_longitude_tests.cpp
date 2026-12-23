// When a planet or small body reaches one of a list of longitudes (mdcNextPlanetLongitude,
// mdcMostRecentPlanetLongitude): against JPL's longitudes and exact DE441 sign changes, against a separate
// scan of the positions, and the contract at turning points, close targets, Delta T steps and limits.
#include "testing.h"
#include "../src/math/deltat.h"
#include "../src/math/utils.h"
#include "../src/mdc_planets.h"
#include "../src/planets/apparent.h"
#include "../src/planets/planet_data.h"
#include "goldens/de441_ingress.h"
#include "goldens/horizons_asteroids.h"
#include "goldens/horizons_chiron.h"
#include "goldens/horizons_planets.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

namespace {

constexpr double kDay = 86400, kYear = 365.25 * kDay, kTurn = 2 * M_PI, kArcsecPerRad = 206264.80624709636;
constexpr double kJ2000 = 2451545;
constexpr int kBodies[] = {1, 2, 4, 5, 6, 7, 8, 9, 2002060, 2000001, 2000002, 2000003, 2000004};
constexpr int kSeriesBody[] = {1, 2, 0, 4, 5, 6, 7, 8, 9, 2002060, 2000001, 2000002, 2000003, 2000004}; // 0: Earth

struct Passage {
    double when;
    int target, retrograde;
    bool operator==(const Passage& o) const {
        return when == o.when && target == o.target && retrograde == o.retrograde;
    }
};
using Targets = std::vector<double>;

int Next(double from, int body, const Targets& targets, Passage& p) {
    return mdcNextPlanetLongitude(from, body, targets.data(), static_cast<int>(targets.size()), &p.when, &p.target,
                                  &p.retrograde);
}

int Previous(double before, int body, const Targets& targets, Passage& p) {
    return mdcMostRecentPlanetLongitude(before, body, targets.data(), static_cast<int>(targets.size()), &p.when,
                                        &p.target, &p.retrograde);
}

// Every passage strictly between a and b, resuming at each returned time.
std::vector<Passage> Forward(int body, const Targets& targets, double a, double b) {
    std::vector<Passage> out;
    Passage p{};
    for (double t = a; Next(t, body, targets, p) == 0 && p.when < b; t = p.when) {
        REQUIRE(p.when > t);
        out.push_back(p);
    }
    return out;
}

std::vector<Passage> Backward(int body, const Targets& targets, double a, double b) {
    std::vector<Passage> out;
    Passage p{};
    for (double t = b; Previous(t, body, targets, p) == 0 && p.when > a; t = p.when) {
        REQUIRE(p.when < t);
        out.push_back(p);
    }
    std::reverse(out.begin(), out.end());
    return out;
}

double TtOf(double t) { return mdc::TerrestrialTimeDays((t - mdc::kEngineEpochToUtSeconds) / kDay); }

double EngineOfTt(double tt) {
    double ut = tt;
    for (int i = 0; i < 4; ++i) ut -= mdc::TerrestrialTimeDays(ut) - tt;
    return ut * kDay + mdc::kEngineEpochToUtSeconds;
}

double Lon(double t, int body) {
    double lon = 0, lat, km;
    REQUIRE(mdcPlanetEcliptic(t, body, &lon, &lat, &km) == 0);
    return lon;
}

double Rate(double t, int body) {
    double rate = 0;
    REQUIRE(mdcPlanetLongitudeRate(t, body, &rate) == 0);
    return rate;
}

double Wrap(double x) { return std::remainder(x, kTurn); }

// `count` longitudes spread over the accepted range [-pi, 2*pi].
Targets Spread(int count) {
    Targets out;
    for (int j = 1; j <= count; ++j) out.push_back(std::fmod(j * .6180339887498949, 1) * 3 * M_PI - M_PI);
    return out;
}

Targets Signs() {
    Targets out;
    for (int j = 0; j < 12; ++j) out.push_back(j * (M_PI / 6));
    return out;
}

// The first and the last time at which the body has a position.
struct Range {
    double first, last;
};
Range RangeOf(int body) {
    Range r{mdc::kMinSupportedTimeSeconds, mdc::kMaxSupportedTimeSeconds};
    if (body < 10) return r;
    for (double* edge : {&r.first, &r.last}) {
        double inside = 0, lon, lat, km;
        for (double mid; mid = (inside + *edge) / 2, mid != inside && mid != *edge;)
            (mdcPlanetEcliptic(mid, body, &lon, &lat, &km) == 0 ? inside : *edge) = mid;
        *edge = inside;
    }
    return r;
}

struct Fit {
    double sum = 0, worst = 0;
    int n = 0;
    void add(double v) {
        sum += v * v;
        worst = std::fmax(worst, std::fabs(v));
        ++n;
    }
    double rms() const { return std::sqrt(sum / n); }
};

} // namespace

// Each longitude that Horizons gives for a date is a target, and the body must reach it at that date.
// The time difference times the rate is a longitude difference, so the limits are those of the
// positions: Horizons uses an older ecliptic of date (docs/accuracy.md), which the asteroids' longer
// span shows most. Two kinds of rows are left out: motion below `slowest` arcseconds a day, which turns
// a small longitude difference into a long time, and planets behind or in front of the Sun, where the
// library keeps the bending of light (planets_apparent_places_match_horizons).
TEST_CASE("planet_longitude_reaches_horizons_longitudes_on_their_dates", "[planets][planet-longitude]") {
    Fit planets, chiron, rocks;
    const auto check = [](Fit& fit, int body, double jd, double degrees, double lat, double slowest) {
        const double t = EngineOfTt(jd - kJ2000), rate = Rate(t, body) * kArcsecPerRad;
        double sun = 0, km = 0;
        REQUIRE(mdcSunEcliptic(t, &sun, &km) == 0);
        const double fromSun = std::hypot(Wrap(degrees * (M_PI / 180) - sun) * (180 / M_PI), lat);
        if (std::fabs(rate) < slowest || fromSun < .3) return;
        CAPTURE(body, jd);
        const Targets target{degrees * (M_PI / 180)};
        Passage next{}, previous{};
        REQUIRE(Next(t - 1800, body, target, next) == 0);
        REQUIRE(Previous(t + 1800, body, target, previous) == 0);
        CHECK(next == previous);
        CHECK(next.target == 0);
        CHECK(next.retrograde == (rate < 0));
        fit.add((TtOf(next.when) + kJ2000 - jd) * rate);
    };
    for (const auto& r : horizons_planets::kApparent) check(planets, r.body, r.jdTt, r.aDeg, r.bDeg, 20);
    for (const auto& r : horizons_chiron::kApparent) check(chiron, 2002060, r.jdTt, r.aDeg, r.bDeg, 20);
    for (const auto& r : asteroids::positions) check(rocks, r.body, r.jd, r.lon, r.lat, 300);
    for (const Fit* f : {&planets, &chiron, &rocks})
        WARN(Str("%d longitudes: RMS %.4f\", worst %.4f\"", f->n, f->rms(), f->worst));
    CHECK((planets.n > 4000 && chiron.n > 500 && rocks.n > 3000));
    CHECK(planets.rms() < .06);
    CHECK(planets.worst < .42);
    CHECK(chiron.rms() < .05);
    CHECK(chiron.worst < .06);
    CHECK(rocks.rms() < .75);
    CHECK(rocks.worst < 1.6);
}

// The golden sign changes come from exact DE441 (tools/planets/gen_ingresses.cpp). The limits are those of
// planets_zodiac_ingress_matches_exact_de441.
TEST_CASE("planet_longitude_matches_exact_de441_sign_changes", "[planets][planet-longitude]") {
    constexpr double limits[9][2] = {{.035, .22}, {.038, .43}, {}, {.023, .13}, {.017, .081},
                                     {.0095, .05}, {.0055, .017}, {.004, .0085}, {.004, .011}};
    for (int series = 0; series < 9; ++series) {
        if (series == 2) continue;
        CAPTURE(series);
        Fit fit;
        for (const auto& w : de441_ingress::kWindows) {
            const auto got =
                Forward(kSeriesBody[series], Signs(), EngineOfTt(w[0] - kJ2000), EngineOfTt(w[1] - kJ2000));
            std::size_t i = 0;
            for (const auto& g : de441_ingress::kIngresses) {
                if (g.series != series || g.jdTt < w[0] || g.jdTt >= w[1]) continue;
                REQUIRE(i < got.size());
                const Passage& p = got[i++];
                CHECK(p.retrograde == g.retrograde);
                CHECK(p.target == (g.sign + g.retrograde) % 12);
                fit.add((TtOf(p.when) + kJ2000 - g.jdTt) * g.rateArcsecPerDay);
            }
            CHECK(i == got.size());
        }
        WARN(Str("series %d: %d passages, RMS %.4f\", worst %.4f\"", series, fit.n, fit.rms(), fit.worst));
        CHECK(fit.rms() <= limits[series][0]);
        CHECK(fit.worst <= limits[series][1]);
    }
}

// The two searches solve a sign change separately, mdcNextPlanetZodiacIngress to half a second.
TEST_CASE("planet_longitude_agrees_with_the_sign_change_search", "[planets][planet-longitude]") {
    for (int body : kBodies) {
        CAPTURE(body);
        const double a = Eng(1900, 1, 1), b = Eng(2100, 1, 1);
        double from = a;
        for (const Passage& p : Forward(body, Signs(), a, b)) {
            CAPTURE(p.when);
            double when = 0;
            int sign = 0, retrograde = 0;
            REQUIRE(mdcNextPlanetZodiacIngress(from, body, &when, &sign, &retrograde) == 0);
            CHECK(std::fabs(when - p.when) < 1);
            CHECK(retrograde == p.retrograde);
            CHECK((sign + retrograde) % 12 == p.target);
            from = when + 60;
        }
        double when = 0;
        int sign = 0, retrograde = 0;
        REQUIRE(mdcNextPlanetZodiacIngress(from, body, &when, &sign, &retrograde) == 0);
        CHECK(when > b - 1);
    }
}

// The scan splits the motion at the stations, samples it at least every five days and halves the time around
// each target, with the position calls only.
TEST_CASE("planet_longitude_lists_every_passage_in_both_directions", "[planets][planet-longitude]") {
    for (int body : kBodies) {
        const double a = Eng(1990, 1, 1), b = a + (body <= 4 ? 4 : body < 10 ? 60 : 15) * kYear;
        for (int count : {1, 12, 288}) {
            CAPTURE(body, count);
            const Targets targets = Spread(count);
            std::vector<Passage> want;
            double station = 0;
            int kind = 0;
            REQUIRE(mdcNextPlanetStation(a, body, &station, &kind) == 0);
            for (double t = a; t < b;) {
                const double end = std::min({t + 5 * kDay, station, b}), from = Lon(t, body), to = Lon(end, body);
                const int sense = Wrap(to - from) < 0 ? -1 : 1;
                for (int j = 0; j < count; ++j) {
                    if (sense * Wrap(from - targets[j]) >= 0 || sense * Wrap(to - targets[j]) < 0) continue;
                    double lo = t, hi = end;
                    while (hi - lo > .01)
                        (sense * Wrap(Lon((lo + hi) / 2, body) - targets[j]) < 0 ? lo : hi) = (lo + hi) / 2;
                    want.push_back({hi, j, sense < 0});
                }
                if (end == station) REQUIRE(mdcNextPlanetStation(station + 60, body, &station, &kind) == 0);
                t = end;
            }
            std::sort(want.begin(), want.end(), [](const Passage& x, const Passage& y) { return x.when < y.when; });
            const auto got = Forward(body, targets, a, b);
            REQUIRE(got.size() == want.size());
            for (std::size_t i = 0; i < got.size(); ++i) {
                CAPTURE(i, got[i].when);
                CHECK(std::fabs(got[i].when - want[i].when) < .05);
                CHECK(got[i].target == want[i].target);
                CHECK(got[i].retrograde == want[i].retrograde);
            }
            CHECK(Backward(body, targets, a, b) == got);
            // Any start between two passages gives the same two.
            for (std::size_t i = 1; i < got.size(); i += 1 + got.size() / 200) {
                Passage p{};
                const double mid = got[i - 1].when + .37 * (got[i].when - got[i - 1].when);
                REQUIRE(Next(mid, body, targets, p) == 0);
                CHECK(p == got[i]);
                REQUIRE(Previous(mid, body, targets, p) == 0);
                CHECK(p == got[i - 1]);
            }
        }
    }
}

TEST_CASE("planet_longitude_close_targets", "[planets][planet-longitude]") {
    // Two targets reached less than 60 seconds apart are both found, in the order of motion.
    for (int body : kBodies) {
        for (double seconds : {50., 5., .5, .05}) {
            for (double year : {1995.3, 2004.8, 2011.1, 2026.6}) {
                const double t = (year - 2000) * kYear, first = Lon(t, body), second = Lon(t + seconds, body);
                CAPTURE(body, seconds, year);
                if (std::fabs(Rate(t, body)) * kArcsecPerRad < 20) continue;
                const Targets both{second, first};
                const auto got = Forward(body, both, t - 30, t + seconds + 30);
                REQUIRE(got.size() == 2);
                CHECK((got[0].target == 1 && got[1].target == 0));
                CHECK(std::fabs(got[0].when - t) < .02);
                CHECK(std::fabs(got[1].when - t - seconds) < .02);
                CHECK(Backward(body, both, t - 30, t + seconds + 30) == got);
            }
        }
    }
    // Two neighbouring numbers can come out at one time. That is one event, with the lower index
    // whichever is reached first.
    int same = 0;
    for (int body : kBodies) {
        for (int year = 1960; year < 2060; year += 5) {
            CAPTURE(body, year);
            const double t = Eng(year, 7, 1), lon = Lon(t, body);
            if (std::fabs(Rate(t, body)) * kArcsecPerRad < 20) continue;
            for (const Targets& pair : {Targets{lon, std::nextafter(lon, 7)}, Targets{std::nextafter(lon, 7), lon}}) {
                const auto got = Forward(body, pair, t - 60, t + 60);
                REQUIRE((got.size() == 1 || got.size() == 2));
                CHECK((got.size() == 2 || got[0].target == 0));
                CHECK(Backward(body, pair, t - 60, t + 60) == got);
                same += got.size() == 1;
            }
        }
    }
    CHECK(same > 20);
    // One longitude given several times is one event with the lowest index.
    for (int body : kBodies) {
        CAPTURE(body);
        const double a = Eng(1650, 1, 1), b = Eng(2050, 1, 1);
        for (const Targets& same : {Targets{2 * M_PI, 0, 2 * M_PI}, Targets{-M_PI, M_PI}, Targets{1.25, 1.25}}) {
            const auto one = Forward(body, {same[0]}, a, b), all = Forward(body, same, a, b);
            CHECK(!one.empty());
            CHECK(all.size() == one.size());
            for (const Passage& p : all) CHECK(p.target == 0);
            CHECK(Backward(body, same, a, b) == all);
        }
    }
}

// Around a station the body reaches a longitude it is about to turn at twice, and one just past it never.
// At the turning longitude itself, to the solver's error, two passages, one or none may come back, the
// same in both directions.
TEST_CASE("planet_longitude_around_a_station", "[planets][planet-longitude]") {
    int found[3] = {};
    for (int body : kBodies) {
        double from = Eng(1980, 1, 1), station = 0;
        int kind = 0;
        for (int i = 0; i < 30; ++i) {
            REQUIRE(mdcNextPlanetStation(from, body, &station, &kind) == 0);
            from = station + 60;
            const double turn = Lon(station, body), ahead = kind == 1 ? 1 : -1;
            const double a = station - 5 * kDay, b = station + 5 * kDay;
            for (double off : {1e-8, 1e-6, 1e-5}) {
                CAPTURE(body, station, off);
                const Targets inside{Wrap(turn - ahead * off)}, outside{Wrap(turn + ahead * off)};
                const auto two = Forward(body, inside, a, b);
                REQUIRE(two.size() == 2);
                CHECK((two[0].when < station + 1 && two[1].when > station - 1));
                CHECK((two[0].retrograde == (kind == 2) && two[1].retrograde == (kind == 1)));
                CHECK(Backward(body, inside, a, b) == two);
                CHECK(Forward(body, outside, a, b).empty());
                CHECK(Backward(body, outside, a, b).empty());
            }
            const auto at = Forward(body, {turn}, a, b);
            REQUIRE(at.size() <= 2);
            ++found[at.size()];
            CHECK(Backward(body, {turn}, a, b) == at);
        }
    }
    WARN(Str("at the turning longitude: none %d, one %d, two %d", found[0], found[1], found[2]));
}

// Where the Delta T model steps back, a passage in the repeated stretch is reported once, at the
// earlier engine time, from both sides and from inside the step.
TEST_CASE("planet_longitude_once_at_a_delta_t_step", "[planets][planet-longitude]") {
    int repeated = 0;
    for (int year : {-500, 500, 1600, 1700, 1800, 1900, 2005, 2050}) {
        const double join = ((year - 2000) * 365.24217 + 14) * kDay + mdc::kEngineEpochToUtSeconds;
        const double step = (TtOf(join - 1e-4) - TtOf(join + 1e-4)) * kDay;
        for (int body : kBodies) {
            if (body > 10 && year < 1700) continue;
            for (double part : {-1.5, -.8, -.5, -.2, .2, .5, .8, 1.5}) {
                CAPTURE(year, body, part);
                const double t = join + part * step;
                const Targets target{Lon(t, body)};
                Passage p{}, q{};
                REQUIRE(Next(join - 300, body, target, p) == 0);
                // The longitude at t inside the step was already reached one step earlier.
                CHECK(std::fabs(p.when - (part > 0 && part < 1 ? t - step : t)) < .03);
                repeated += p.when < join && t > join;
                REQUIRE(Previous(join + 300, body, target, q) == 0);
                CHECK(q == p);
                CHECK(Forward(body, target, p.when, join + 300).empty());
                for (double s : {-.9, -.4, -.1, .1, .4, .9}) {
                    const double start = join + s * step;
                    if (start == p.when) continue;
                    const auto& search = start < p.when ? Next : Previous;
                    REQUIRE(search(start, body, target, q) == 0);
                    CHECK(q == p);
                }
            }
        }
    }
    CHECK(repeated > 200);
}

// The longitude can step by up to a microradian where one stretch of the ephemeris data gives way to the
// next, for the Earth at the date and for the body at emission. Targets inside such a step are each found
// once, and every start around it gives the same list. Two that come out at one time are one event with
// the lower index.
TEST_CASE("planet_longitude_where_the_data_join", "[planets][planet-longitude]") {
    using namespace mdc::planets;
    int joins = 0;
    double widest = 0;
    for (int index = 0; index < kSeriesCount; ++index) {
        if (index == kEarthMoonBarycentre) continue;
        const int body = kSeriesBody[index];
        const Range range = RangeOf(body);
        const double first = TtOf(range.first) + 1, last = TtOf(range.last) - 1;
        for (int which : {static_cast<int>(kEarthMoonBarycentre), index}) {
            const Series& s = SeriesAt(which);
            for (int k = 1; k < s.segments; k += 1 + s.segments / 120) {
                double tt = s.jd0 - kJ2000 + k * s.segmentDays;
                if (tt < first || tt > last) continue;
                Apparent before{}, after{};
                if (which == index) { // the body's data join one light time earlier
                    REQUIRE(ApparentEcliptic(index, tt, before));
                    tt += before.distKm / 299792.458 / kDay;
                }
                const double h = 1e-3;
                REQUIRE((ApparentEcliptic(index, tt - h, before) && ApparentEcliptic(index, tt + h, after)));
                const double t = EngineOfTt(tt), rate = Rate(t, body);
                if (std::fabs(rate) * kArcsecPerRad < 100) continue;
                CAPTURE(body, which, k);
                widest = std::fmax(widest, std::fabs(Wrap(after.lonRad - before.lonRad) - 2 * h * rate));
                const double middle = before.lonRad + Wrap(after.lonRad - before.lonRad) / 2;
                Targets targets;
                for (int j = -2; j <= 2; ++j) targets.push_back(Wrap(middle + j * 1.6e-7));
                const auto all = Forward(body, targets, t - kDay / 20, t + kDay / 20);
                REQUIRE(all.size() <= targets.size());
                for (int j = 0; j < static_cast<int>(targets.size()); ++j) {
                    if (std::any_of(all.begin(), all.end(), [j](const Passage& p) { return p.target == j; })) continue;
                    const auto alone = Forward(body, {targets[j]}, t - kDay / 20, t + kDay / 20);
                    REQUIRE(alone.size() == 1);
                    CHECK(std::any_of(all.begin(), all.end(), [&](const Passage& p) {
                        return p.target < j && std::fabs(p.when - alone[0].when) < .02;
                    }));
                }
                CHECK(Backward(body, targets, t - kDay / 20, t + kDay / 20) == all);
                for (std::size_t i = 1; i < all.size(); ++i) {
                    Passage p{};
                    REQUIRE(Next((all[i - 1].when + all[i].when) / 2, body, targets, p) == 0);
                    CHECK(p == all[i]);
                    REQUIRE(Previous((all[i - 1].when + all[i].when) / 2, body, targets, p) == 0);
                    CHECK(p == all[i - 1]);
                }
                ++joins;
            }
        }
    }
    WARN(Str("%d joins, widest step %.2e rad", joins, widest));
    CHECK(joins > 1500);
}

// The search works in steps of 4 to 20 days of Terrestrial Time from J2000. A longitude reached exactly
// where two steps meet is one passage.
TEST_CASE("planet_longitude_where_two_search_steps_meet", "[planets][planet-longitude]") {
    using namespace mdc::planets;
    for (int index = 0; index < kSeriesCount; ++index) {
        if (index == kEarthMoonBarycentre) continue;
        for (int k = -200; k <= 200; k += 25) {
            const int body = kSeriesBody[index];
            const double tt = k * 40, t = EngineOfTt(tt);
            CAPTURE(body, k);
            Apparent place{};
            REQUIRE(ApparentEcliptic(index, tt, place));
            if (std::fabs(Rate(t, body)) * kArcsecPerRad < 20) continue;
            const Targets target{place.lonRad};
            const auto got = Forward(body, target, t - 600, t + 600);
            REQUIRE(got.size() == 1);
            CHECK(std::fabs(got[0].when - t) < .02);
            CHECK(Backward(body, target, t - 600, t + 600) == got);
        }
    }
}

TEST_CASE("planet_longitude_first_and_last_dates", "[planets][planet-longitude]") {
    for (int body : kBodies) {
        CAPTURE(body);
        const Range r = RangeOf(body);
        const Targets list = Spread(288);
        Passage p{}, q{};
        // A passage a minute inside each end is found from the end itself.
        const Targets early{Lon(r.first + 60, body)}, late{Lon(r.last - 60, body)};
        REQUIRE(Next(r.first, body, early, p) == 0);
        CHECK(std::fabs(p.when - r.first - 60) < 1);
        REQUIRE(Previous(r.last, body, late, q) == 0);
        CHECK(std::fabs(q.when - r.last + 60) < 1);
        // Beyond the last one and before the first one there is nothing.
        CHECK(Next(q.when, body, late, p) == 5);
        CHECK(Previous(r.first + 30, body, early, p) == 5);
        CHECK(Next(r.last, body, list, p) == 5);
        CHECK(Previous(r.first, body, list, p) == 5);
        // Outside the times or the data every search fails, also towards them.
        for (double outside : {r.first - 1, r.last + 1}) {
            CHECK(Next(outside, body, list, p) == 5);
            CHECK(Previous(outside, body, list, p) == 5);
        }
        // Whole walks to the ends meet.
        const double span = 6 * kYear;
        const auto head = Forward(body, list, r.first, r.first + span);
        const auto tail = Forward(body, list, r.last - span, r.last);
        CHECK((!head.empty() && !tail.empty()));
        CHECK(Backward(body, list, r.first, r.first + span) == head);
        CHECK(Backward(body, list, r.last - span, r.last) == tail);
    }
}

// The header gives the longest wait as 246 years. It is Pluto's, for this target from 2733.
TEST_CASE("planet_longitude_has_no_time_limit", "[planets][planet-longitude]") {
    for (int body : {7, 8, 9, 2002060}) {
        CAPTURE(body);
        const Range r = RangeOf(body);
        double longest = 0;
        for (int degree = 0; degree < 360; degree += 6) {
            const auto all = Forward(body, {degree * (M_PI / 180)}, r.first, r.last);
            for (std::size_t i = 1; i < all.size(); ++i) longest = std::fmax(longest, all[i].when - all[i - 1].when);
        }
        WARN(Str("body %d: longest wait %.1f years", body, longest / kYear));
        CHECK(longest < 247 * kYear);
        CHECK(longest > (body == 9 ? 245 : body == 8 ? 160 : body == 7 ? 80 : 48) * kYear);
    }
}

TEST_CASE("planet_longitude_contract", "[planets][planet-longitude]") {
    const double nan = std::numeric_limits<double>::quiet_NaN(), inf = std::numeric_limits<double>::infinity();
    const double t = Eng(2026, 1, 1), target = 1;
    double when = 0;
    int index = 0, retrograde = 0;
    for (auto* search : {mdcNextPlanetLongitude, mdcMostRecentPlanetLongitude}) {
        CHECK(search(t, 1, &target, 1, &when, &index, &retrograde) == 0);
        CHECK(search(t, 1, nullptr, 1, &when, &index, &retrograde) == 5);
        CHECK(search(t, 1, &target, 0, &when, &index, &retrograde) == 5);
        CHECK(search(t, 1, &target, -1, &when, &index, &retrograde) == 5);
        CHECK(search(t, 1, &target, 1, nullptr, &index, &retrograde) == 5);
        CHECK(search(t, 1, &target, 1, &when, nullptr, &retrograde) == 5);
        CHECK(search(t, 1, &target, 1, &when, &index, nullptr) == 5);
        for (double bad : {nan, inf, -inf, mdc::kMinSupportedTimeSeconds - 1, mdc::kMaxSupportedTimeSeconds + 1})
            CHECK(search(bad, 1, &target, 1, &when, &index, &retrograde) == 5);
        for (double bad : {nan, inf, -inf, std::nextafter(-M_PI, -4), std::nextafter(kTurn, 7)}) {
            const double list[] = {1, bad};
            CHECK(search(t, 1, list, 2, &when, &index, &retrograde) == 5);
            CHECK(search(t, 1, list, 1, &when, &index, &retrograde) == 0);
        }
        for (double edge : {-M_PI, kTurn}) CHECK(search(t, 1, &edge, 1, &when, &index, &retrograde) == 0);
        for (int body : {-1, 0, 3, 10, 199, 301, 399, 2000005})
            CHECK(search(t, body, &target, 1, &when, &index, &retrograde) == 5);
    }
}
