// Probe for _analysis/25 (Sun twilight altitude, Moon upper transit): what the EXISTING calls give, against the
// cached USNO one-day answers, before any library change.
//
//   python3 -I _analysis/25-probes/usno_day_extract.py > "$TMPDIR/usno_day.txt"
//   bash -c '. tests/sources.sh; clang++ -std=c++17 -O2 -I. _analysis/25-probes/usno_day_events.cpp \
//       $MDC_CORE_SRCS -o "$TMPDIR/usno_day_events"'
//   "$TMPDIR/usno_day_events" "$TMPDIR/usno_day.txt"
//
// Part 1, against USNO (UTC days, minutes):
//   civil twilight  = the Sun's centre at -6 deg geometric altitude (mdcSunHorizontal: no refraction),
//                     found on a 60 s scan + bisection;
//   upper transit   = the meridian crossing, sin(azimuth) going + to - (mdcSunHorizontal /
//                     mdcMoonHorizontal), the same scan; kept, as USNO lists it, only when the body is
//                     above the rise/set altitude (-50') then;
//   Moon's highest  = the maximum of mdcMoonHorizontal's altitude near the transit (golden section);
//                     reported as its offset from the transit.
// Part 2, no oracle: how much a coarse scan step misses. Astronomical twilight (-18 deg) at 44-56 N in
//   June-July 2026 on the 3-hour step that mdcSunRiseSet uses below 63 deg, against a 60 s scan.
// Part 3, no oracle: highest point minus transit over 2026, daily, at 0, 30, 50, 60 and 70 deg N.
#include "src/mdc.h"

#include <cmath>
#include <cstdio>
#include <map>
#include <string>
#include <vector>

namespace
{
constexpr double kPi = 3.14159265358979323846;
constexpr double kDeg = kPi / 180;
constexpr double kUnixAtEpoch = 946727936.0;

long DaysFromCivil(long y, long m, long d)
{
    y -= m <= 2;
    const long era = (y >= 0 ? y : y - 399) / 400;
    const long yoe = y - era * 400;
    const long doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    const long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

double EngineAtUtcMidnight(const std::string& ymd)
{
    long y = 0, m = 0, d = 0;
    std::sscanf(ymd.c_str(), "%ld-%ld-%ld", &y, &m, &d);
    return DaysFromCivil(y, m, d) * 86400.0 - kUnixAtEpoch;
}

double SunAlt(double t, double lon, double lat)
{
    double alt = 0, az = 0;
    mdcSunHorizontal(t, lon, lat, &alt, &az);
    return alt;
}
double SunSinAz(double t, double lon, double lat)
{
    double alt = 0, az = 0;
    mdcSunHorizontal(t, lon, lat, &alt, &az);
    return std::sin(az);
}
double MoonAlt(double t, double lon, double lat)
{
    double alt = 0, az = 0;
    mdcMoonHorizontal(t, lon, lat, &alt, &az);
    return alt;
}
double MoonSinAz(double t, double lon, double lat)
{
    double alt = 0, az = 0;
    mdcMoonHorizontal(t, lon, lat, &alt, &az);
    return std::sin(az);
}

// Sign changes of f over [t0, t0 + 86400) on a fixed step, each refined by bisection to 0.01 s.
// up: crossings from - to +; down: from + to -.
template <typename F> void Crossings(F f, double t0, double step, std::vector<double>& up, std::vector<double>& down)
{
    double a = t0, fa = f(a);
    for (double b = t0 + step; b <= t0 + 86400 + 1e-9; b += step)
    {
        const double fb = f(b);
        if ((fa < 0) != (fb < 0))
        {
            double lo = a, hi = b, flo = fa;
            while (hi - lo > 0.01)
            {
                const double mid = (lo + hi) / 2, fm = f(mid);
                if ((fm < 0) == (flo < 0)) { lo = mid; flo = fm; } else hi = mid;
            }
            const double x = (lo + hi) / 2;
            if (x < t0 + 86400) (fa < 0 ? up : down).push_back(x);
        }
        a = b;
        fa = fb;
    }
}

template <typename F> double ArgMax(F f, double a, double b)
{
    const double g = (std::sqrt(5.0) - 1) / 2;
    double c = b - g * (b - a), d = a + g * (b - a);
    while (b - a > 0.01)
    {
        if (f(c) > f(d)) { b = d; } else { a = c; }
        c = b - g * (b - a);
        d = a + g * (b - a);
    }
    return (a + b) / 2;
}

struct Stats
{
    int n = 0, exact = 0, presence = 0;
    double sum = 0, sum2 = 0, worst = 0;
    void Add(double ours, double usnoMinuteOfDay, double t0)
    {
        const double raw = (ours - t0) / 60.0 - usnoMinuteOfDay;   // minutes, ours - USNO
        const double rounded = std::round((ours - t0) / 60.0) - usnoMinuteOfDay;
        ++n;
        sum += raw;
        sum2 += raw * raw;
        if (std::fabs(raw) > std::fabs(worst)) worst = raw;
        if (rounded == 0) ++exact;
    }
    void Print(const char* name) const
    {
        if (n == 0) { std::printf("%-22s n=0, presence disagreements %d\n", name, presence); return; }
        std::printf("%-22s n=%2d  RAW mean %+.3f min  RMS %.3f  worst %+.3f  minute-exact %d/%d  "
                    "presence disagreements %d\n",
                    name, n, sum / n, std::sqrt(sum2 / n), worst, exact, n, presence);
    }
};

struct Day
{
    double lat = 0, lon = 0;
    std::map<std::string, double> sun, moon;   // phen -> USNO minute of the UTC day
};

std::string gKey;   // the site-day being compared, for the presence report

double Minute(const char* hhmm)
{
    int h = 0, m = 0;
    return std::sscanf(hhmm, "%d:%d", &h, &m) == 2 ? h * 60.0 + m : NAN;
}

// One expected-vs-found comparison: USNO lists the event or not; we found 0 or 1 in the window.
void Compare(Stats& s, const std::map<std::string, double>& usno, const char* phen, const std::vector<double>& ours,
             double t0)
{
    const auto it = usno.find(phen);
    const bool listed = it != usno.end();
    if (listed != !ours.empty() || ours.size() > 1)
    {
        ++s.presence;
        std::printf("  presence: %s %s USNO %s, ours %zu event(s)%s\n", gKey.c_str(), phen,
                    listed ? "lists it" : "does not", ours.size(),
                    ours.empty() ? "" : (" at minute " + std::to_string((ours[0] - t0) / 60)).c_str());
        return;
    }
    if (listed) s.Add(ours[0], it->second, t0);
}
} // namespace

int main(int argc, char** argv)
{
    if (argc < 2) { std::fprintf(stderr, "usage: %s usno_day.txt\n", argv[0]); return 2; }
    std::FILE* in = std::fopen(argv[1], "r");
    if (!in) { std::perror(argv[1]); return 2; }
    std::map<std::string, Day> days;   // "site date"
    char site[64], date[16], body[8], phen[64], time[16];
    double lat = 0, lon = 0;
    while (std::fscanf(in, "%63s %lf %lf %15s %7s %63s %15s", site, &lat, &lon, date, body, phen, time) == 7)
    {
        Day& d = days[std::string(site) + " " + date];
        d.lat = lat * kDeg;
        d.lon = lon * kDeg;
        if (std::string(phen) != "none") (std::string(body) == "sun" ? d.sun : d.moon)[phen] = Minute(time);
    }
    std::fclose(in);

    std::printf("Part 1: %zu site-days against USNO (ours - USNO; USNO prints whole minutes)\n", days.size());
    Stats bct, ect, sunTr, moonTr;
    double worstHigh = 0;
    for (const auto& entry : days)
    {
        const std::string& key = entry.first;
        const Day& d = entry.second;
        const double t0 = EngineAtUtcMidnight(key.substr(key.find(' ') + 1));
        gKey = key;
        std::vector<double> up, down, trUp, trDown, mUp, mDown;
        Crossings([&](double t) { return SunAlt(t, d.lon, d.lat) + 6 * kDeg; }, t0, 60, up, down);
        Compare(bct, d.sun, "Begin_Civil_Twilight", up, t0);
        Compare(ect, d.sun, "End_Civil_Twilight", down, t0);
        // USNO lists no upper transit on a day the body stays below the horizon ("Object continuously
        // below the Horizon"); apply that listing rule: drop a transit below the rise/set altitude.
        const auto aboveHorizon = [](std::vector<double>& v, auto alt)
        {
            std::vector<double> kept;
            for (double t : v)
                if (alt(t) > -50.0 / 60 * kDeg) kept.push_back(t);
            v = kept;
        };
        Crossings([&](double t) { return SunSinAz(t, d.lon, d.lat); }, t0, 60, trUp, trDown);
        aboveHorizon(trDown, [&](double t) { return SunAlt(t, d.lon, d.lat); });
        Compare(sunTr, d.sun, "Upper_Transit", trDown, t0);
        Crossings([&](double t) { return MoonSinAz(t, d.lon, d.lat); }, t0, 60, mUp, mDown);
        aboveHorizon(mDown, [&](double t) { return MoonAlt(t, d.lon, d.lat); });
        Compare(moonTr, d.moon, "Upper_Transit", mDown, t0);
        for (double tr : mDown)
        {
            const double high = ArgMax([&](double t) { return MoonAlt(t, d.lon, d.lat); }, tr - 7200, tr + 7200);
            if (std::fabs(high - tr) > std::fabs(worstHigh)) worstHigh = high - tr;
        }
    }
    bct.Print("begin civil twilight");
    ect.Print("end civil twilight");
    sunTr.Print("Sun upper transit");
    moonTr.Print("Moon upper transit");
    std::printf("Moon highest point - upper transit, these days: worst %+.1f min\n\n", worstHigh / 60);

    std::printf("Part 2: astronomical twilight (-18 deg) events, 2026-06-01..07-15, lon 0, 60 s scan vs 3 h scan\n");
    const double june1 = EngineAtUtcMidnight("2026-06-01");
    for (double latDeg = 44; latDeg <= 56.01; latDeg += 1)
    {
        int fine = 0, coarse = 0;
        for (int day = 0; day < 45; ++day)
        {
            const double t0 = june1 + day * 86400.0;
            auto f = [&](double t) { return SunAlt(t, 0, latDeg * kDeg) + 18 * kDeg; };
            std::vector<double> u1, d1, u2, d2;
            Crossings(f, t0, 60, u1, d1);
            Crossings(f, t0, 3 * 3600, u2, d2);
            fine += (int)(u1.size() + d1.size());
            coarse += (int)(u2.size() + d2.size());
        }
        std::printf("  %4.1f N: events %3d on 60 s, %3d on 3 h (missed %d)\n", latDeg, fine, coarse, fine - coarse);
    }

    std::printf("\nPart 3: Moon highest point - upper transit, daily 2026, lon 0\n");
    const double jan1 = EngineAtUtcMidnight("2026-01-01");
    for (double latDeg : {0.0, 30.0, 50.0, 60.0, 70.0})
    {
        double worst = 0, sum2 = 0;
        int n = 0;
        for (int day = 0; day < 365; ++day)
        {
            std::vector<double> up, down;
            Crossings([&](double t) { return MoonSinAz(t, 0, latDeg * kDeg); }, jan1 + day * 86400.0, 600, up, down);
            for (double tr : down)
            {
                const double high = ArgMax([&](double t) { return MoonAlt(t, 0, latDeg * kDeg); }, tr - 7200, tr + 7200);
                const double diff = (high - tr) / 60;
                sum2 += diff * diff;
                ++n;
                if (std::fabs(diff) > std::fabs(worst)) worst = diff;
            }
        }
        std::printf("  %4.1f N: n=%d  RMS %.2f min  worst %+.2f min\n", latDeg, n, std::sqrt(sum2 / n), worst);
    }
    return 0;
}
