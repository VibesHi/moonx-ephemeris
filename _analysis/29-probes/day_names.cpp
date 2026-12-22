// Published phase names of whole months against four ways to name a day.
// Build from the repository root:
//   . tests/sources.sh && clang++ -std=c++17 -O2 -I. $MDC_CORE_SRCS _analysis/29-probes/day_names.cpp -o /tmp/day_names
// The names were read on 2026-12-22, numbered 0-7 as in mdcPhaseOctant:
//   Apple Weather, macOS 27.2, Moon calendar, UTC+3: the icons of December 2026 and January 2027. The zone
//     follows from the Moon distance that the app prints for 23:00 on 15 January 2027, 382 299 km.
//   Old Farmer's Almanac, December 2026, New York: almanac.com/astronomy/moon/calendar/ny/new-york/2026-12
//   Astro-Seek, December 2026, UT: mooncalendar.astro-seek.com/moon-phases-calendar-december-2026
#include "src/mdc.h"
#include <cmath>
#include <cstdio>
#include <ctime>

struct Month
{
    const char* source;
    int year, month;
    double utcOffset;
    int name[31];
};

static const Month kMonths[] = {
    {"Apple Weather, December 2026", 2026, 12, 3,
     {6,7,7,7,7,7,7,7,0,1,1,1,1,1,1,1,2,3,3,3,3,3,3,4,5,5,5,5,5,6,7}},
    {"Apple Weather, January 2027", 2027, 1, 3,
     {7,7,7,7,7,7,0,1,1,1,1,1,1,1,2,3,3,3,3,3,3,4,5,5,5,5,5,5,6,7,7}},
    {"Old Farmer's Almanac, December 2026", 2026, 12, -5,
     {6,7,7,7,7,7,7,0,1,1,1,1,1,1,1,1,2,3,3,3,3,3,4,5,5,5,5,5,5,6,7}},
    {"Astro-Seek, December 2026", 2026, 12, 0,
     {6,7,7,7,7,7,7,7,0,1,1,1,1,1,1,1,2,3,3,3,3,3,3,4,5,5,5,5,5,6,7}},
};

int main()
{
    for (const Month& m : kMonths)
    {
        int event = 0, stage = 0, usno = 0, centred = 0;
        for (int d = 1; d <= 31; ++d)
        {
            tm t{};
            t.tm_year = m.year - 1900;
            t.tm_mon = m.month - 1;
            t.tm_mday = d;
            const double from = (double)timegm(&t) - 946727936.0 - m.utcOffset * 3600, noon = from + 43200;
            int a = -1, b = -1, c = -1, percent = 0;
            double turn = 0, lit = 0;
            if (mdcDayPhase(from, from + 86400, MDC_DAY_PHASE_ASTRONOMICAL, &a) ||
                mdcDayPhase(from, from + 86400, MDC_DAY_PHASE_ASTROLOGICAL, &b) ||
                mdcPhaseUsno(noon, &c, &percent) || mdcPhaseInfo(noon, &turn, &lit))
                return 1;
            event += a != m.name[d - 1];
            stage += b != m.name[d - 1];
            usno += c != m.name[d - 1];
            centred += (int)std::floor(turn * 8 + 0.5) % 8 != m.name[d - 1];
        }
        printf("%-36s days that differ of 31: day of the phase %d, 45-degree stage %d, USNO percent %d, "
               "eighths centred on the phases %d\n", m.source, event, stage, usno, centred);
    }
    double lon = 0, lat = 0, km = 0;
    mdcMoonEcliptic(1800043200.0 - 946727936.0, &lon, &lat, &km);   // 2027-01-15 20:00 UTC, 23:00 at UTC+3
    printf("Moon distance on 2027-01-15 at 23:00 UTC+3: %.0f km\n", km);
}
