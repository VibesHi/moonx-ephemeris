// What the contract and the documentation of the planet longitude searches rest on, per body:
// 1. In each step of the search the longitude moves one way, or turns once at the station that the rates
//    at the two ends show, and never faster than the table in src/planets/stations.cpp allows.
// 2. The largest step of the longitude where two stretches of ephemeris data join.
// 3. Walks with 288 longitudes over all times give one list in both directions.
// 4. The longest wait for one longitude, over every whole degree.
// 5. What a target close to the longitude of a station gives: none, one or two passages.
//
// Build and run from the repository root:
//   . tests/sources.sh
//   clang++ -std=c++17 -O2 -I. _analysis/30-probes/planet_longitude.cpp $MDC_SRCS -o tests/.build/probe
//   tests/.build/probe
#include "src/core.h"
#include "src/math/deltat.h"
#include "src/math/utils.h"
#include "src/mdc.h"
#include "src/mdc_planets.h"
#include "src/planets/apparent.h"
#include "src/planets/planet_data.h"
#include "src/planets/stations.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <thread>
#include <vector>

using namespace mdc::planets;

constexpr double kDay = 86400, kTurn = 2 * M_PI, kDeg = M_PI / 180;
constexpr int kBody[] = {1, 2, 0, 4, 5, 6, 7, 8, 9, 2002060, 2000001, 2000002, 2000003, 2000004};
// The two tables of src/planets/stations.cpp.
constexpr double kStep[] = {4, 8, 0, 10, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20};
constexpr double kFastest[] = {2.32, 1.33, 0, .84, .26, .14, .068, .043, .043, .156, .49, .65, .63, .58};

struct Passage {
    double when;
    int target, retrograde;
};

double ttOf(double t) { return mdc::TerrestrialTimeDays((t - mdc::kEngineEpochToUtSeconds) / kDay); }

double lon(int index, double tt) {
    Apparent a{};
    return ApparentEcliptic(index, tt, a) ? a.lonRad : NAN;
}

double rate(int index, double tt) {
    double r;
    return LongitudeRate(index, tt, r) ? r : NAN;
}

double wrap(double x) { return std::remainder(x, kTurn); }

template <class Search>
std::vector<Passage> walk(Search search, int body, const std::vector<double>& targets, double from, double to) {
    std::vector<Passage> out;
    Passage p{};
    for (double t = from; search(t, body, targets.data(), int(targets.size()), &p.when, &p.target, &p.retrograde) == 0 &&
                          (from < to ? p.when < to : p.when > to);
         t = p.when)
        out.push_back(p);
    return out;
}

std::string measure(int index) {
    const int body = kBody[index];
    const Series &own = SeriesAt(index), &earth = SeriesAt(kEarthMoonBarycentre);
    const bool planet = body < 10;
    const double first = planet ? ttOf(mdc::kMinSupportedTimeSeconds) : own.jd0 - 2451545 + 1;
    const double last = planet ? ttOf(mdc::kMaxSupportedTimeSeconds) : own.jd0 - 2451545 + own.segments * own.segmentDays - 1;

    // 1. Sixteen samples a step, and one every 15 minutes near the Sun, where the bending of light changes fast.
    const double step = kStep[index];
    long steps = 0, turns = 0;
    double backward = 0, fastest = 0;
    for (int k = int(std::ceil(first / step)); (k + 1) * step <= last; ++k) {
        const double a = k * step;
        const int way = rate(index, a) > 0 ? 1 : -1;
        const bool turn = way != (rate(index, a + step) > 0 ? 1 : -1);
        double sun = 0, km;
        (void)mdcSunEcliptic(mdc::core::TimeOfTt(a), &sun, &km);
        const bool close = std::fabs(wrap(lon(index, a) - sun)) < (kFastest[index] + 1.1) * step * kDeg;
        const int n = close ? int(step * 96) : 16;
        double before = lon(index, a), way1 = way;
        for (int j = 1; j <= n; ++j) {
            const double now = lon(index, a + step * j / n), move = wrap(now - before);
            fastest = std::max(fastest, std::fabs(move) / kDeg / (step / n));
            if (move * way1 < 0) {
                if (turn && way1 == way) way1 = -way;   // the one turn
                else backward = std::max(backward, std::fabs(move));
            }
            before = now;
        }
        ++steps;
        turns += turn;
    }

    // 2.
    double jump = 0;
    const auto join = [&](double tt) {
        const double h = 1e-6;
        if (tt - h > first && tt + h < last)
            jump = std::max(jump, std::fabs(wrap(lon(index, tt + h) - lon(index, tt - h)) - 2 * h * rate(index, tt)));
    };
    for (int k = 1; k < earth.segments; ++k) join(earth.jd0 - 2451545 + k * earth.segmentDays);
    for (int k = 1; k < own.segments; ++k) {
        const double emitted = own.jd0 - 2451545 + k * own.segmentDays;
        double tt = emitted;
        for (int i = 0; i < 4 && emitted > first && emitted < last; ++i) {
            Apparent a{};
            if (ApparentEcliptic(index, tt, a)) tt = emitted + a.distKm / 299792.458 / kDay;
        }
        join(tt);
    }

    // 3.
    std::vector<double> targets;
    for (int j = 1; j <= 288; ++j) targets.push_back(std::fmod(j * .6180339887498949, 1) * 3 * M_PI - M_PI);
    const double from = planet ? mdc::kMinSupportedTimeSeconds : -146090 * kDay;
    const double to = planet ? mdc::kMaxSupportedTimeSeconds : 182610 * kDay;
    const auto next = walk(mdcNextPlanetLongitude, body, targets, from, to);
    auto previous = walk(mdcMostRecentPlanetLongitude, body, targets, to, from);
    std::reverse(previous.begin(), previous.end());
    const bool same = std::equal(next.begin(), next.end(), previous.begin(), previous.end(), [](const Passage& x, const Passage& y) {
        return x.when == y.when && x.target == y.target && x.retrograde == y.retrograde;
    });

    // 4.
    double wait = 0;
    for (int degree = 0; degree < 360; ++degree) {
        const auto all = walk(mdcNextPlanetLongitude, body, {degree * kDeg}, from, to);
        for (std::size_t i = 1; i < all.size(); ++i) wait = std::max(wait, all[i].when - all[i - 1].when);
    }

    // 5. The passages within five days of 100 stations. A positive offset lies beyond the turn.
    std::string near;
    for (double offset : {-1e-9, -1e-11, 0., 1e-11, 1e-9}) {
        int found[3] = {};
        double t = -3e9;
        for (int i = 0; i < 100; ++i) {
            double station, l, b, km;
            int kind;
            if (mdcNextPlanetStation(t, body, &station, &kind) || mdcPlanetEcliptic(station, body, &l, &b, &km)) break;
            const std::vector<double> target{wrap(l + (kind == 1 ? offset : -offset))};
            ++found[std::min<std::size_t>(2, walk(mdcNextPlanetLongitude, body, target, station - 5 * kDay, station + 5 * kDay).size())];
            t = station + 60;
        }
        near += " " + std::to_string(found[0]) + "/" + std::to_string(found[1]) + "/" + std::to_string(found[2]);
    }

    char line[400];
    std::snprintf(line, sizeof line, "%7d %7ld %6ld %8.1e %6.3f %5.3f  %7.1e  %8zu %-4s %6.1f %s\n", body, steps, turns, backward,
                  fastest, kFastest[index], jump, next.size(), same ? "same" : "DIFFER", wait / kDay / 365.25, near.c_str());
    return line;
}

int main() {
    std::printf("body, steps, stations, largest motion the wrong way (rad), fastest and allowed (deg/day), largest step\n"
                "at a join (rad), passages of 288 longitudes and whether both directions agree, longest wait (years),\n"
                "none/one/two passages for targets -1e-9, -1e-11, 0, 1e-11 and 1e-9 rad beyond the turn\n");
    std::string lines[14];
    std::vector<std::thread> threads;
    for (int i = 0; i < 14; ++i)
        if (i != kEarthMoonBarycentre) threads.emplace_back([i, &lines] { lines[i] = measure(i); });
    for (auto& t : threads) t.join();
    for (const auto& l : lines) std::fputs(l.c_str(), stdout);
}
