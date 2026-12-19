#include "ayanamsa.h"
#include <cmath>

namespace mdc::astro
{

namespace
{
#include "ayanamsa_tables.inc"

// Days from J2000 TT to January 1, 00:00 TT, proleptic Gregorian calendar.
double JanuaryFirst(int year)
{
    const double y = year - 1;
    return 365 * y + std::floor(y / 4) - std::floor(y / 100) + std::floor(y / 400) - 730119.5;
}

double CalendarYear(double tt)
{
    int year = static_cast<int>(std::floor(2000 + (tt + .5) / 365.2425));
    if (tt < JanuaryFirst(year)) --year;
    else if (tt >= JanuaryFirst(year + 1)) ++year;
    const double start = JanuaryFirst(year);
    return year + (tt - start) / (JanuaryFirst(year + 1) - start);
}
} // namespace

double GeneralPrecessionArcsec(double tt)
{
    const double t = tt / 36525.0;
    return ((((-0.0000000383 * t - 0.000023857) * t + 0.00007964) * t + 1.1054348) * t + 5028.796195) * t;
}

double LahiriMeanArcsec(double tt)
{
    return 85885.53 + GeneralPrecessionArcsec(tt); // 23 deg 51' 25.53"
}

double AnnualMeanArcsec(double tt, int model)
{
    constexpr double base = 20 * 3600;
    if (model == 2 && tt < JanuaryFirst(1840))
        return base + kKrishnamurti[0] + (GeneralPrecessionArcsec(tt) - GeneralPrecessionArcsec(JanuaryFirst(1840)));

    const unsigned short* rows = model == 2 ? kKrishnamurti : kRaman;
    const double years = CalendarYear(tt) - (model == 2 ? 1840 : 1880);
    const int last = model == 2 ? 2001 - 1840 : 2000 - 1880;
    const double rate = model == 2 ? 50.2388475 : 151.0 / 3;
    if (years < 0) return base + rows[0] + years * rate;
    if (years >= last) return base + rows[last] + (years - last) * rate;
    const int i = static_cast<int>(years);
    return base + rows[i] + (years - i) * (rows[i+1] - rows[i]);
}

} // namespace mdc::astro
