// Shared helpers: engine-time conversions (no OS timezone involvement), RAII api object.
#pragma once
#include "../src/mcapi.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>

// Consumer epoch: 2000-01-01T11:58:56Z (J2000.0 in TT, rounded to the second) — see
// docs/time-and-coordinates.md
constexpr double kEpochSeconds = 946727936.0;
constexpr double kSynodicMonthSec = 29.53058812 * 86400.0;
constexpr double kFirstNewMoonEng = 454416.0; // engine's phase-grid anchor (2000-01-06)
constexpr double kPi = 3.141592653589793238462643383279502884;
constexpr double kDeg = kPi / 180.0;

enum PhaseKind { kNewMoon = 0, kFirstQuarter = 1, kFullMoon = 2, kLastQuarter = 3 };

// Howard Hinnant's civil-date algorithms — proleptic Gregorian, no OS dependencies.
inline long long DaysFromCivil(int y, unsigned m, unsigned d) {
    y -= m <= 2;
    const long long era = (y >= 0 ? y : y - 399) / 400;
    const unsigned yoe = (unsigned)(y - era * 400);
    const unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + (long long)doe - 719468;
}
inline void CivilFromDays(long long z, int& y, unsigned& m, unsigned& d) {
    z += 719468;
    const long long era = (z >= 0 ? z : z - 146096) / 146097;
    const unsigned doe = (unsigned)(z - era * 146097);
    const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const long long yy = (long long)yoe + era * 400;
    const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const unsigned mp = (5 * doy + 2) / 153;
    d = doy - (153 * mp + 2) / 5 + 1;
    m = mp + (mp < 10 ? 3 : -9);
    y = (int)(yy + (m <= 2));
}

// UTC civil date -> engine seconds ("seconds since J2000" under the consumer epoch convention).
inline double Eng(int y, int mo, int d, int hh = 0, int mm = 0, double ss = 0) {
    return DaysFromCivil(y, mo, d) * 86400.0 + hh * 3600.0 + mm * 60.0 + ss - kEpochSeconds;
}

inline std::string FmtUtc(double engSec) {
    if (std::isnan(engSec)) return "nan";
    const double u = engSec + kEpochSeconds;
    const long long day = (long long)std::floor(u / 86400.0);
    const double sod = u - day * 86400.0;
    int y;
    unsigned m, d;
    CivilFromDays(day, y, m, d);
    char b[64];
    std::snprintf(b, sizeof b, "%04d-%02u-%02u %02d:%02d:%06.3f", y, m, d, (int)(sod / 3600),
                  (int)std::fmod(sod / 60, 60), std::fmod(sod, 60));
    return b;
}

// RAII wrapper for the C API object.
struct Mc {
    void* p;
    Mc() {
        p = std::malloc((size_t)mcGetApiBufferSize());
        (void)mcInit(p);
    }
    ~Mc() {
        (void)mcDestroy(p);
        std::free(p);
    }
    Mc(const Mc&) = delete;
    Mc& operator=(const Mc&) = delete;
    operator void*() const {
        return p;
    }
};

// Engine elongation in degrees [0,360) at an engine time (fresh object; geocentric).
inline double ElongationDegAt(double t) {
    Mc mc;
    (void)mcSetTime(mc, t, 0);
    double e = 0;
    (void)mcGetElongation(mc, e);
    return e / kDeg;
}
