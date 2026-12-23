// Perigees and apogees of the Moon (mdcNextMoonApsis, mdcMostRecentMoonApsis) against the lists of
// IMCCE's OPALE service and NAOJ (goldens/moon_apsides.h, tests/gen_moon_apsides.py), and the
// contract: one time for each event, the distance of mdcMoonEcliptic, and the limits.
#include "testing.h"
#include "../src/math/deltat.h"
#include "../src/math/utils.h"
#include "goldens/moon_apsides.h"
#include <cmath>
#include <vector>

namespace {

constexpr double kDay = 86400;

struct Apsis {
    double when, km;
    int kind;
    bool operator==(const Apsis& o) const { return when == o.when && km == o.km && kind == o.kind; }
};

Apsis Next(double from) {
    Apsis e{};
    REQUIRE(mdcNextMoonApsis(from, &e.when, &e.kind, &e.km) == 0);
    return e;
}

Apsis Previous(double before) {
    Apsis e{};
    REQUIRE(mdcMostRecentMoonApsis(before, &e.when, &e.kind, &e.km) == 0);
    return e;
}

double Distance(double t) {
    double lon, lat, km = 0;
    REQUIRE(mdcMoonEcliptic(t, &lon, &lat, &km) == 0);
    return km;
}

double EngineOfTt(double seconds) {
    double ut = seconds / kDay;
    for (int i = 0; i < 5; ++i) ut = seconds / kDay - mdc::DeltaTSeconds(ut) / kDay;
    return ut * kDay + mdc::kEngineEpochToUtSeconds;
}

struct Fit {
    double sum[2] = {}, worst[2] = {};
    int n[2] = {};
    void add(int kind, double v) {
        sum[kind] += v * v;
        worst[kind] = std::fmax(worst[kind], std::fabs(v));
        ++n[kind];
    }
    double rms(int kind) const { return std::sqrt(sum[kind] / n[kind]); }
};

} // namespace

// Each printed event from a day before with the next search and a day after with the previous one.
// The limits are the measured values rounded up. NAOJ prints whole minutes, which alone gives 17.3 s RMS.
TEST_CASE("moon_apsis_matches_imcce_and_naoj_in_both_directions", "[moon-apsis]") {
    const auto compare = [](const auto& rows, Fit& time, Fit& distance) {
        for (const auto& r : rows) {
            const double t = EngineOfTt(r.tt);
            CAPTURE(r.kind, r.tt, FmtUtc(t));
            const Apsis e = Next(t - kDay);
            REQUIRE(e.kind == r.kind);
            CHECK(Previous(t + kDay) == e);
            time.add(r.kind, e.when - t);
            distance.add(r.kind, e.km - r.km);
        }
    };
    Fit time, distance, minute, none;
    compare(moon_apsides::kOpale, time, distance);
    compare(moon_apsides::kNaoj, minute, none);
    for (int k : {0, 1})
        WARN(Str("%s: OPALE %d events, %.3f / %.3f s and %.4f / %.4f km, NAOJ %d events, %.2f / %.2f s",
                 k ? "apogee" : "perigee", time.n[k], time.rms(k), time.worst[k], distance.rms(k),
                 distance.worst[k], minute.n[k], minute.rms(k), minute.worst[k]));
    CHECK((time.n[0] == 346 && time.n[1] == 346 && minute.n[0] == 264 && minute.n[1] == 262));
    CHECK((time.rms(0) < 8.76 && time.worst[0] < 39.75 && distance.rms(0) < .198 && distance.worst[0] < .657));
    CHECK((time.rms(1) < 7.22 && time.worst[1] < 29.57 && distance.rms(1) < .157 && distance.worst[1] < .466));
    CHECK((minute.rms(0) < 20.9 && minute.worst[0] < 59));
    CHECK((minute.rms(1) < 18.6 && minute.worst[1] < 42.3));
}

// The two searches from any start: strictly after or before it, the same event for every start between two
// events, alternating kinds, and the walk in both directions continued from the exact returned time.
TEST_CASE("moon_apsis_walks_list_the_same_events_both_ways", "[moon-apsis]") {
    const double first = mdc::kMinSupportedTimeSeconds;
    for (double begin : {first, Eng(-500, 1, 1) - 30 * kDay, Eng(500, 1, 1), Eng(1600, 1, 1) - 30 * kDay,
                         Eng(2004, 12, 1), Eng(2026, 1, 1), Eng(2997, 6, 1)}) {
        CAPTURE(begin);
        std::vector<Apsis> events;
        for (double t = begin; events.size() < 60; t = events.back().when) {
            const Apsis e = Next(t);
            CAPTURE(t, e.when);
            REQUIRE(e.when > t);
            if (!events.empty()) {
                const Apsis& last = events.back();
                REQUIRE(e.kind == 1 - last.kind);
                REQUIRE_THAT((e.when - t) / kDay, InRange(11.7, 16.1));
                for (double part : {1e-9, .1, .37, .5, .81, 1 - 1e-9}) {
                    const double start = last.when + part * (e.when - last.when);
                    REQUIRE(Next(start) == e);
                    REQUIRE(Previous(start) == last);
                }
                REQUIRE(Next(std::nextafter(e.when, begin)) == e);
                REQUIRE(Previous(e.when) == last);
                REQUIRE(Previous(std::nextafter(e.when, INFINITY)) == e);
            }
            events.push_back(e);
        }
    }
}

// The Delta T model steps back at eight joins, so the first engine times after one repeat the
// Terrestrial Time of those before it. No event falls there, and a start there finds the same events.
TEST_CASE("moon_apsis_starts_at_the_delta_t_steps", "[moon-apsis]") {
    for (double year : {-500., 500., 1600., 1700., 1800., 1900., 2005., 2050.}) {
        const double join = ((year - 2000) * 365.24217 + 14) * kDay + mdc::kEngineEpochToUtSeconds;
        const Apsis after = Next(join - 1), before = Previous(join - 1);
        CAPTURE(year);
        CHECK((after.when - join > 3600 && join - before.when > 3600));
        for (double off : {-.3, -1e-4, 0., 1e-4, .1, .3}) {
            CHECK(Next(join + off) == after);
            CHECK(Previous(join + off) == before);
        }
    }
}

// The distance is the one mdcMoonEcliptic gives at that time, and the least or greatest around it.
// Ten seconds away it differs by about a centimetre, which is why the time is the less certain of the two.
TEST_CASE("moon_apsis_is_an_extreme_of_the_distance", "[moon-apsis]") {
    int seen[2] = {};
    double worst = 0;
    for (int i = 0; i < 2000; ++i) {
        const Apsis e = Next(Eng(-1990, 1, 1) + i * 78.7e6);
        const int sign = e.kind ? -1 : 1;
        CAPTURE(e.when, e.kind, e.km);
        REQUIRE(e.km == Distance(e.when));
        for (double off : {600., 3600., kDay, 5 * kDay})
            for (int side : {-1, 1}) REQUIRE(sign * (Distance(e.when + side * off) - e.km) > 0);
        for (int side : {-1, 1}) REQUIRE(std::fabs(Distance(e.when + side * 10) - e.km) < 2e-5);
        // Equal distances five minutes before and after. Rounding of the arguments leaves 1.1e-6 km
        // in the earliest centuries, and builds round differently. 2e-6 km is at most 0.06 s in time.
        const double uneven = std::fabs(Distance(e.when + 300) - Distance(e.when - 300));
        worst = std::fmax(worst, uneven);
        REQUIRE(uneven < 2e-6);
        if (e.kind) REQUIRE_THAT(e.km, InRange(404040, 406721));
        else REQUIRE_THAT(e.km, InRange(356352, 370408));
        ++seen[e.kind];
    }
    CHECK((seen[0] > 900 && seen[1] > 900));
    WARN(Str("distances five minutes before and after an event: worst difference %.2e km", worst));
}

// How a program finds the perigee and apogee nearest to a full or new moon: two calls in each
// direction give two of each kind, and the nearer one of a kind is the nearest. With them it can
// apply a rule for "supermoons" of its choice, here 90 percent of the closest approach.
TEST_CASE("moon_apsis_finds_the_perigee_and_apogee_nearest_to_a_full_moon", "[moon-apsis]") {
    std::vector<Apsis> all;
    for (double t = Eng(1899, 10, 1); t < Eng(2101, 3, 1); t = all.back().when) all.push_back(Next(t));
    int moons = 0, close = 0, beyond = 0;
    for (const MdcPhaseEvent& phase : PhasesInRange(Eng(1900, 1, 1), Eng(2101, 1, 1))) {
        if (phase.kind % 2) continue;
        const double t = phase.when;
        const Apsis after = Next(t), before = Previous(t);
        Apsis nearest[2];
        for (const Apsis& e : {after, before}) nearest[e.kind] = e;
        for (const Apsis& e : {Next(after.when), Previous(before.when)})
            if (std::fabs(e.when - t) < std::fabs(nearest[e.kind].when - t)) {
                nearest[e.kind] = e;
                ++beyond;
            }
        double best[2] = {1e18, 1e18};
        for (const Apsis& e : all) best[e.kind] = std::fmin(best[e.kind], std::fabs(e.when - t));
        CAPTURE(FmtUtc(t));
        for (int k : {0, 1}) REQUIRE(std::fabs(nearest[k].when - t) == best[k]);
        ++moons;
        close += Distance(t) <= nearest[0].km + .1 * (nearest[1].km - nearest[0].km);
    }
    CHECK(moons == 4973);
    CHECK(close == 1606);
    CHECK(beyond > 0);
}

// Outside the supported times there is no distance to give, so the event is absent: NaN, -1, NaN.
TEST_CASE("moon_apsis_is_absent_outside_the_supported_times", "[moon-apsis]") {
    const double first = mdc::kMinSupportedTimeSeconds, last = mdc::kMaxSupportedTimeSeconds;
    const auto absent = [](const Apsis& e) { return std::isnan(e.when) && e.kind == -1 && std::isnan(e.km); };
    CHECK(absent(Previous(first)));
    CHECK(absent(Next(last)));
    const Apsis earliest = Next(first), latest = Previous(last);
    CHECK_THAT((earliest.when - first) / kDay, InRange(0, 16.1));
    CHECK_THAT((last - latest.when) / kDay, InRange(0, 16.1));
    CHECK(absent(Previous(earliest.when)));
    CHECK(absent(Next(latest.when)));
    CHECK(Previous(std::nextafter(earliest.when, last)) == earliest);
    CHECK(Next(std::nextafter(latest.when, first)) == latest);

    double w = 0, km = 0;
    int kind = 0;
    for (auto search : {mdcNextMoonApsis, mdcMostRecentMoonApsis}) {
        for (double bad : {std::nan(""), (double)INFINITY, (double)-INFINITY, std::nextafter(first, -INFINITY),
                           std::nextafter(last, INFINITY)})
            CHECK(search(bad, &w, &kind, &km) == 5);
        CHECK(search(0, nullptr, &kind, &km) == 5);
        CHECK(search(0, &w, nullptr, &km) == 5);
        CHECK(search(0, &w, &kind, nullptr) == 5);
    }
}
