// USNO's day name for a civil day, from this library: the lit fraction (mdcPhaseInfo) at local noon,
// rounded to a whole percent; 0 New, 50 First/Last Quarter, 100 Full, otherwise crescent or gibbous,
// waxing while the elongation (mdcElongation) is under 180 degrees. Prints the format of
// usno_phase_golden.txt: "YYYY-MM-DD <utc offset hours> <name> <percent>%".
// Build (repo root, bash): . tests/sources.sh
//   clang++ -std=c++17 -O2 -I. _analysis/25-probes/usno_phase_check.cpp $MDC_CORE_SRCS -o tests/.build/usno_phase_check
// Run: usno_phase_check <unix-day-of-first-day> <days> <utc-offset-hours>
//   cat <(usno_phase_check 20454 365 0) <(usno_phase_check 20850 120 -5) | cmp - usno_phase_golden.txt
#include "src/mdc.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace
{
constexpr double kPi = 3.14159265358979323846, kUnixAtEngineZero = 946727936.0, kDay = 86400.0;
// civil date from a day count since 1970-01-01 (Howard Hinnant's algorithm)
void civil(long ud, long& y, long& m, long& d)
{
    const long z = ud + 719468, era = (z >= 0 ? z : z - 146096) / 146097;
    const long doe = z - era * 146097, yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const long doy = doe - (365 * yoe + yoe / 4 - yoe / 100), mp = (5 * doy + 2) / 153;
    y = yoe + era * 400;
    d = doy - (153 * mp + 2) / 5 + 1;
    m = mp < 10 ? mp + 3 : mp - 9;
    y += m <= 2;
}
} // namespace

int main(int argc, char** argv)
{
    if (argc != 4)
        return 2;
    const long first = std::atol(argv[1]);
    const int days = std::atoi(argv[2]), tz = std::atoi(argv[3]);
    const char* const names[8] = {"New_Moon", "Waxing_Crescent", "First_Quarter", "Waxing_Gibbous",
                                  "Full_Moon", "Waning_Gibbous", "Third_Quarter", "Waning_Crescent"};
    for (int i = 0; i < days; ++i)
    {
        const double noon = (first + i) * kDay + kDay / 2 - tz * 3600.0 - kUnixAtEngineZero;
        double elong = 0, frac = 0, lit = 0;
        mdcElongation(noon, &elong);
        mdcPhaseInfo(noon, &frac, &lit);
        const long p = std::lround(lit * 100);
        const bool waxing = elong < kPi;
        const int name = p == 0 ? 0 : p == 100 ? 4 : p == 50 ? (waxing ? 2 : 6) : p < 50 ? (waxing ? 1 : 7) : (waxing ? 3 : 5);
        long y, m, d;
        civil(first + i, y, m, d);
        std::printf("%04ld-%02ld-%02ld %d %s %ld%%\n", y, m, d, tz, names[name], p);
    }
}
