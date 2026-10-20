// Greatest lunar eclipse straight from JPL DE441, against mdcNextLunarEclipse and NASA's canon
// (_analysis/16 section 21.4): the instant the geometric Moon's centre is closest to the axis through
// the Earth's centre opposite the APPARENT Sun (NASA's definition and this library's convention: Sun
// with light time and aberration, Horizons VEC_CORR='LT+S'). A distance from an axis, so frame-free.
// Also prints each body's offset from DE441 at that minute, through the library's frames.
//
// Inputs: Horizons vector tables, geocentric (500@399), ICRF, TT, km, 1-minute steps, from
//   https://ssd.jpl.nasa.gov/api/horizons.api?format=text&EPHEM_TYPE=VECTORS&VEC_TABLE='1'&OUT_UNITS='KM-S'
//   &CSV_FORMAT=YES&VEC_LABELS=NO&CAL_FORMAT=JD&REF_SYSTEM='ICRF'&REF_PLANE='FRAME'&CENTER='500@399'
//   &TIME_TYPE='TT'&STEP_SIZE='1 m'  plus COMMAND / VEC_CORR / START_TIME / STOP_TIME:
//   moon_a.txt   '301' 'NONE'  JD994377.75 .. JD994378.08   (NASA -1990-06-17 total)
//   sunapp_a.txt '10'  'LT+S'  same span
//   moon_b.txt   '301' 'NONE'  JD994910.06 .. JD994910.39   (NASA -1989-12-01 penumbral)
//   sunapp_b.txt '10'  'LT+S'  same span
// SHA-256 of the 2026-10-20 fetch: moon_a 3ba9b6b9…cd63d, sunapp_a 27780424…63a04, moon_b e8591551…d4bf,
// sunapp_b b5147d5c…c1a90 (full values in _analysis/16-probes/DOWNLOADS.sha256).
// usage: ./eclipse_de441_check moon_a.txt sunapp_a.txt 994377.916574 (the third argument: NASA's JD, TD)
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>
#include "src/mdc_astro.h"
#include "src/math/deltat.h"
#include "src/math/frames.h"
#include "src/math/nutation.h"
#include "src/moon/lunar_series.h"
#include "src/sun/solar_series.h"
struct R { double jd, x, y, z; };
static std::vector<R> Load(const char* p) {
    std::vector<R> v; FILE* f = std::fopen(p, "r"); char line[512]; bool in = false; char cal[64];
    while (std::fgets(line, sizeof line, f)) {
        if (!std::strncmp(line, "$$SOE", 5)) { in = true; continue; }
        if (!std::strncmp(line, "$$EOE", 5)) break;
        R r; if (in && std::sscanf(line, " %lf, %63[^,], %lf, %lf, %lf", &r.jd, cal, &r.x, &r.y, &r.z) == 5) v.push_back(r);
    }
    std::fclose(f); return v;
}
static double EngineOfJdTd(double jdTd) { const double tt = jdTd - 2451545.0; double ut = tt; for (int i = 0; i < 4; ++i) ut = tt - (mdc::TerrestrialTimeDays(ut) - ut); return ut * 86400.0 + 64.0; }
static double JdTdOf(double t) { return mdc::TerrestrialTimeDays((t - 64.0) / 86400.0) + 2451545.0; }
int main(int argc, char** argv) {
    const std::vector<R> m = Load(argv[1]), s = Load(argv[2]); const double nasa = std::atof(argv[3]);
    std::vector<double> d(m.size());
    for (std::size_t i = 0; i < m.size(); ++i) {
        const double n = std::sqrt(s[i].x * s[i].x + s[i].y * s[i].y + s[i].z * s[i].z);
        const double u[3] = {-s[i].x / n, -s[i].y / n, -s[i].z / n};
        const double c[3] = {m[i].y * u[2] - m[i].z * u[1], m[i].z * u[0] - m[i].x * u[2], m[i].x * u[1] - m[i].y * u[0]};
        d[i] = std::sqrt(c[0] * c[0] + c[1] * c[1] + c[2] * c[2]);
    }
    std::size_t k = 1; for (std::size_t i = 1; i + 1 < d.size(); ++i) if (d[i] < d[k]) k = i;
    const double a = d[k - 1], b = d[k], c = d[k + 1], off = 0.5 * (a - c) / (a - 2 * b + c);  // parabola vertex, in steps
    const double jpl = m[k].jd + off / 1440.0;
    { // each body at sample k: ours vs DE441 through the library's frames, arcsec
        const double tt = m[k].jd - 2451545.0;
        auto ect = [&](double x, double y, double z) { mdc::Vector3 q; q.x = x; q.y = y; q.z = z;
            return mdc::EquatorialToEcliptic(mdc::Nutate(mdc::Precess(q, tt, mdc::PrecessDir::From2000), tt, mdc::PrecessDir::From2000), mdc::EarthTiltAt(tt).tobl); };
        const mdc::EclipticCoords jm = ect(m[k].x, m[k].y, m[k].z), js = ect(s[k].x, s[k].y, s[k].z);
        const mdc::MoonEcliptic om = mdc::EclipticGeoMoon(tt);
        double ut = tt; for (int i = 0; i < 4; ++i) ut = tt - (mdc::TerrestrialTimeDays(ut) - ut);
        const mdc::SolarEcliptic os = mdc::ApparentSunEcliptic(ut);
        std::printf("  Moon dlon %+6.2f dlat %+6.2f   Sun dlon %+6.2f dlat %+6.2f (arcsec)\n", std::remainder(om.lonDeg - jm.elon, 360) * 3600, (om.latDeg - jm.elat) * 3600, std::remainder(os.lonDeg - js.elon, 360) * 3600, (os.latDeg - js.elat) * 3600);
    }
    double peak = 0; int kind = 0; mdcNextLunarEclipse(EngineOfJdTd(nasa - 1.0), &peak, &kind);
    std::printf("DE441 greatest %.6f   ours %.6f (kind %d)   NASA %.6f   ours-DE441 %+7.1f s   NASA-DE441 %+7.1f s   min axis distance %.0f km\n",
                jpl, JdTdOf(peak), kind, nasa, (JdTdOf(peak) - jpl) * 86400, (nasa - jpl) * 86400, b);
}
