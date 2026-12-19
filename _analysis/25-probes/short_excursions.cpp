// The five far-north days on which 3.3.0's mdcMoonRiseSet missed a short Moon appearance, as listed by
// a client migration analysis (UTC day window), and what each version returns. Print-only; build as
// v330_v340_compare.cpp (both trees). Times are UTC, hh:mm:ss, or "none".
#include "src/mdc.h"

#include <cmath>
#include <cstdio>

namespace
{
constexpr double kUnixAtEngineZero = 946727936.0, kPi = 3.14159265358979323846;
double unixOf(int y, int m, int d) // 00:00 UTC, proleptic Gregorian
{
    const int a = (14 - m) / 12, yy = y + 4800 - a, mm = m + 12 * a - 3;
    const long jdn = d + (153 * mm + 2) / 5 + 365L * yy + yy / 4 - yy / 100 + yy / 400 - 32045;
    return double(jdn - 2440588) * 86400.0;
}
void show(const char* label, double engine)
{
    if (std::isnan(engine)) { std::printf("%s none", label); return; }
    const double u = engine + kUnixAtEngineZero;
    const long s = long(std::floor(u)) % 86400;
    std::printf("%s %02ld:%02ld:%02ld", label, s / 3600, s / 60 % 60, s % 60);
}
struct Case { const char* place; double lat, lon; int y, m, d; };
} // namespace

int main()
{
    const Case cases[] = {{"Anchorage", 61.2181, -149.9003, 2024, 10, 9}, {"Anchorage", 61.2181, -149.9003, 2025, 2, 22},
                          {"Anchorage", 61.2181, -149.9003, 2025, 3, 22}, {"Arkhangelsk", 64.5401, 40.5433, 2027, 1, 31},
                          {"Tromso", 69.6496, 18.956, 2027, 8, 23}, {"Reykjavik", 64.1466, -21.9426, 2025, 6, 10}};
    for (const Case& c : cases)
    {
        double rise = 0, set = 0, next = 0;
        const double day = unixOf(c.y, c.m, c.d) - kUnixAtEngineZero;
        mdcMoonRiseSet(day, c.lon * kPi / 180, c.lat * kPi / 180, &rise, &set);
        mdcMoonNextRise(day - 1, c.lon * kPi / 180, c.lat * kPi / 180, &next);
        std::printf("%-11s %04d-%02d-%02d  ", c.place, c.y, c.m, c.d);
        show("rise", rise); std::printf("  "); show("set", set); std::printf("  "); show("next-rise-after-day-start-1s", next);
        std::printf("\n");
    }
}
