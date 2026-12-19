// What changed in 3.4.0 for lunar days and far-north rise/set, measured on the same inputs by building
// this file once against the v3.3.0 sources and once against the current ones. It only prints; compare
// the two outputs with the awk lines in the plan note (section 6).
//
// Build (repo root, bash). Current tree:
//   . tests/sources.sh
//   clang++ -std=c++17 -O2 -I. _analysis/25-probes/v330_v340_compare.cpp $MDC_SRCS -o tests/.build/cmp_340
// v3.3.0 tree (extract only src/ and tests/sources.sh: `git archive v3.3.0 src tests/sources.sh`):
//   (cd tests/.build/v330 && . tests/sources.sh && clang++ -std=c++17 -O2 -I. \
//      ../../../_analysis/25-probes/v330_v340_compare.cpp $MDC_SRCS -o ../cmp_330)
//
// Output, one line per quantity:
//   lunarday <site> <i> <day>            mdcLunarDayNumber at 4,000 pseudo-random instants 1900-2100 per site
//   riseset-days <place> days= rise= set=  UTC days 2024-2030 on which mdcMoonRiseSet found a rise / a set
//   nextrise-nan Tromso 2000 <n>         mdcMoonNextRise returning NaN from 2,000 random starts
//   solar-eclipse-after-1935-01-01       first solar eclipse after 1935-01-01 (unix seconds, kind)
//   reykjavik-2025-06-10                 moonrise and moonset of that UTC day (unix seconds, NaN if none)
#include "src/mdc.h"
#include "src/mdc_astro.h"

#include <cmath>
#include <cstdio>

namespace
{
constexpr double kUnixAtEngineZero = 946727936.0, kDay = 86400.0, kPi = 3.14159265358979323846;
double unixOfYear(int year)
{
    const int y = year - 1;
    const long days = 365L * (year - 1970) + (y / 4 - 1969 / 4) - (y / 100 - 1969 / 100) + (y / 400 - 1969 / 400);
    return double(days) * kDay;
}
struct Site
{
    const char* name;
    double lat, lon;
};
const Site kSites[] = {{"New_York", 40.7128, -74.006}, {"Greenwich", 51.48, 0.0}, {"Tromso", 69.6496, 18.956},
                       {"Quito", -0.1807, -78.4678}, {"Sydney", -33.8688, 151.2093}};
unsigned long long gState = 88172645463325252ull; // xorshift64, fixed seed: both builds see the same inputs
double u01()
{
    gState ^= gState << 13;
    gState ^= gState >> 7;
    gState ^= gState << 17;
    return double(gState >> 11) / 9007199254740992.0;
}
} // namespace

int main()
{
    const double t0 = unixOfYear(1900) - kUnixAtEngineZero, t1 = unixOfYear(2100) - kUnixAtEngineZero;
    for (const Site& st : kSites)
        for (int i = 0; i < 4000; ++i)
        {
            const double t = t0 + u01() * (t1 - t0);
            int day = -1;
            mdcLunarDayNumber(t, st.lon * kPi / 180, st.lat * kPi / 180, &day);
            std::printf("lunarday %s %d %d\n", st.name, i, day);
        }
    const Site north[] = {{"Reykjavik", 64.15, -21.94}, {"Murmansk", 69.0, 33.1}, {"Tromso", 69.6496, 18.956},
                          {"Fairbanks", 64.84, -147.72}};
    const double d0 = unixOfYear(2024) - kUnixAtEngineZero, d1 = unixOfYear(2031) - kUnixAtEngineZero;
    for (const Site& st : north)
    {
        int days = 0, withRise = 0, withSet = 0;
        for (double d = d0; d < d1; d += kDay, ++days)
        {
            double rise = 0, set = 0;
            mdcMoonRiseSet(d, st.lon * kPi / 180, st.lat * kPi / 180, &rise, &set);
            withRise += !std::isnan(rise);
            withSet += !std::isnan(set);
        }
        std::printf("riseset-days %s days=%d rise=%d set=%d\n", st.name, days, withRise, withSet);
    }
    int nan = 0;
    for (int i = 0; i < 2000; ++i)
    {
        double r = 0;
        mdcMoonNextRise(t0 + u01() * (t1 - t0), 18.956 * kPi / 180, 69.6496 * kPi / 180, &r);
        nan += std::isnan(r);
    }
    std::printf("nextrise-nan Tromso 2000 %d\n", nan);
    double peak = 0;
    int kind = 0;
    mdcNextSolarEclipse(unixOfYear(1935) - kUnixAtEngineZero, &peak, &kind);
    std::printf("solar-eclipse-after-1935-01-01 unix=%.0f kind=%d\n", peak + kUnixAtEngineZero, kind);
    double rise = 0, set = 0;
    mdcMoonRiseSet(unixOfYear(2025) + 160 * kDay - kUnixAtEngineZero, -21.94 * kPi / 180, 64.15 * kPi / 180, &rise,
                   &set);
    std::printf("reykjavik-2025-06-10 rise_unix=%.0f set_unix=%.0f\n", rise + kUnixAtEngineZero,
                set + kUnixAtEngineZero);
}
