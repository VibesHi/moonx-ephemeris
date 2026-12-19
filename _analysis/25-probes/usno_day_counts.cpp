// How many civil days carry each principal USNO name around each principal phase event?
// USNO rule (aa.usno.navy.mil one-day data, "curphase"): the lit fraction at local noon rounded to a
// whole percent; 0 New, 50 First/Last Quarter, 100 Full, otherwise crescent/gibbous. Verified on
// 485 cached USNO days in usno_phase_golden.txt (usno_phase_check.cpp).
// Build (repo root, bash): . tests/sources.sh
//   clang++ -std=c++17 -O2 -I. _analysis/25-probes/usno_day_counts.cpp $MDC_CORE_SRCS -o tests/.build/usno_day_counts
// Run: tests/.build/usno_day_counts   (1950-01-01 .. 2050-12-31 UTC, offsets 0, -5, +3, +9 hours)
#include "src/mdc.h"
#include <cmath>
#include <cstdio>
#include <vector>
namespace
{
constexpr double kUnixAtEngineZero = 946727936.0;
constexpr double kDay = 86400.0;
double unixOfYear(int year)
{
    const int y = year - 1;
    const long days = 365L * (year - 1970) + (y / 4 - 1969 / 4) - (y / 100 - 1969 / 100) + (y / 400 - 1969 / 400);
    return double(days) * kDay;
}
int pctAtNoon(double engineNoon)
{
    double frac = 0, lit = 0;
    mdcPhaseInfo(engineNoon, &frac, &lit);
    return int(std::lround(100.0 * lit));
}
} // namespace
int main()
{
    const double t0 = unixOfYear(1950) - kUnixAtEngineZero, t1 = unixOfYear(2051) - kUnixAtEngineZero;
    std::vector<MdcPhaseEvent> ev;
    double from = t0;
    for (;;)
    {
        double when = 0;
        int kind = -1;
        mdcNextPhaseAfter(from, &when, &kind);
        if (!(when < t1))
            break;
        ev.push_back({when, kind});
        from = when + 60;
    }
    std::printf("events %zu (1950-2050)\n", ev.size());
    const int offsets[] = {0, -5, 3, 9};
    const char* names[] = {"New", "First quarter", "Full", "Last quarter"};
    for (int tz : offsets)
    {
        long hist[4][6] = {};
        for (const auto& e : ev)
        {
            // civil days of the local calendar around the event, counted in Unix time (the engine's
            // zero is 11:58:56 UTC, so engine seconds cannot be divided into civil days directly)
            const double localEvent = e.when + kUnixAtEngineZero + tz * 3600.0;
            const double dayStart = std::floor(localEvent / kDay) * kDay; // local midnight, as a local clock reading
            int n = 0;
            for (int k = -3; k <= 3; ++k)
            {
                const double noonLocal = dayStart + k * kDay + 12 * 3600.0;
                const int pct = pctAtNoon(noonLocal - tz * 3600.0 - kUnixAtEngineZero);
                const int want = (e.kind == 0) ? 0 : (e.kind == 2) ? 100 : 50;
                if (pct == want)
                    ++n;
            }
            if (n > 5)
                n = 5;
            ++hist[e.kind][n];
        }
        std::printf("UTC%+d  days named per event: 0 / 1 / 2 / 3+\n", tz);
        for (int k = 0; k < 4; ++k)
        {
            long total = 0;
            for (int n = 0; n < 6; ++n)
                total += hist[k][n];
            std::printf("  %-14s %5ld events: none %5ld   one %5ld   two %5ld   three+ %3ld\n", names[k], total, hist[k][0],
                        hist[k][1], hist[k][2], hist[k][3] + hist[k][4] + hist[k][5]);
        }
    }
}
