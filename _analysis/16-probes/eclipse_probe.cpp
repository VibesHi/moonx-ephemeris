// NASA's eclipse definitions (Five Millennium Canons, Espenak & Meeus) applied to THIS library's
// existing Sun and Moon, at each catalogued eclipse — the measurement of what the library's
// ephemeris would deliver, before any eclipse code is written.
//   greatest eclipse: solar = minimum distance of the Moon's shadow axis from the Earth's centre;
//                     lunar = minimum distance of the Moon's centre from the Earth's shadow axis.
//   gamma: that distance in Earth equatorial radii (6378.137 km), + when north (toward the
//          celestial pole's projection on the fundamental plane).
//   solar T/A at greatest eclipse: umbral vertex (k = 0.272281, NASA's umbral value; Sun 959.63"
//          at 1 au) beyond the sub-axis surface point = total, short of it = annular. Spherical Earth.
//   lunar magnitudes: Danjon (NASA LEcat5/shadow.html), rho_u = 1.01 pi_m - s_s + pi_s,
//          rho_p = 1.01 pi_m + s_s + pi_s; Moon radius k = 0.2725076.
// Input lines: "S|L jdTD". Output: kind jdNASA jdOurs gamma [solar: central TA(1 total/2 annular/0)]
// [lunar: penMag umMag].
#include <cstdio>
#include <cmath>
#include "src/moon/lunar_series.h"
#include "src/sun/solar_series.h"
#include "src/math/deltat.h"
#include "src/math/nutation.h"
static const double AU = 149597870.7, RE = 6378.137 / AU, D2R = M_PI / 180;
struct V { double x, y, z; };
static V sub(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
static double dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static V scl(V a, double s) { return {a.x * s, a.y * s, a.z * s}; }
static double nrm(V a) { return sqrt(dot(a, a)); }
static V sph(double lonDeg, double latDeg, double r) { return {r * cos(latDeg * D2R) * cos(lonDeg * D2R), r * cos(latDeg * D2R) * sin(lonDeg * D2R), r * sin(latDeg * D2R)}; }
struct Geo { V m, s, pole; };
static Geo at(double tt) {
  Geo g; mdc::MoonEcliptic mo = mdc::EclipticGeoMoon(tt); g.m = sph(mo.lonDeg, mo.latDeg, mo.distAu);
  double ut = tt; for (int i = 0; i < 6; ++i) ut = tt - mdc::DeltaTSeconds(ut) / 86400.0;
  mdc::SolarEcliptic su = mdc::ApparentSunEcliptic(ut); g.s = {su.vecAu.x, su.vecAu.y, su.vecAu.z};
  const double eps = mdc::EarthTiltAt(tt).tobl * D2R; g.pole = {0, sin(eps), cos(eps)};   // celestial pole in ECT
  return g;
}
// signed distance (Earth radii) of the closest approach between the axis through `o` along `u` and point `q`
static double signedDist(V o, V u, V q, V pole) {
  V w = sub(q, o); V p = sub(w, scl(u, dot(w, u)));                 // from axis to q, perpendicular
  V np = sub(pole, scl(u, dot(pole, u)));
  return nrm(p) / RE * (dot(p, np) >= 0 ? 1 : -1);
}
static double solarF(double tt) { Geo g = at(tt); V u = sub(g.m, g.s); u = scl(u, 1 / nrm(u)); return -signedDist(g.m, u, {0, 0, 0}, g.pole); }
static double lunarF(double tt) { Geo g = at(tt); V u = scl(g.s, -1 / nrm(g.s)); return signedDist({0, 0, 0}, u, g.m, g.pole); }
template <class F> static double argminAbs(F f, double a, double b) {   // golden section on |f|
  const double r = 0.6180339887498949; double c = b - r * (b - a), d = a + r * (b - a);
  for (int i = 0; i < 70; ++i) { if (fabs(f(c)) < fabs(f(d))) b = d; else a = c; c = b - r * (b - a); d = a + r * (b - a); }
  return 0.5 * (a + b);
}
int main() {
  char k; double jd;
  while (scanf(" %c %lf", &k, &jd) == 2) {
    const double tt0 = jd - 2451545.0;
    if (k == 'S') {
      // coarse scan +-8 h for the minimum, then golden section
      double best = tt0, bv = 1e9; for (int i = -32; i <= 32; ++i) { double t = tt0 + i / 96.0, v = fabs(solarF(t)); if (v < bv) { bv = v; best = t; } }
      const double t = argminAbs(solarF, best - 1 / 96.0, best + 1 / 96.0);
      const double gam = solarF(t);
      Geo g = at(t); V u = sub(g.m, g.s); const double ms = nrm(u); u = scl(u, 1 / ms);
      int ta = 0;
      if (fabs(gam) < 0.997) {
        const double rm = 0.272281 * RE, rs = 959.63 / 206264.806;   // sun radius in au (959.63" at 1 au)
        const double L = rm * ms / (rs - rm);                        // umbral vertex distance from the Moon (similar triangles)
        const double b = dot(g.m, u), c = dot(g.m, g.m) - RE * RE, disc = b * b - c;
        if (disc > 0) { const double lam = -b - sqrt(disc); ta = (lam < L) ? 1 : 2; }
      }
      printf("S %.6f %.6f %+.5f %d\n", jd, t + 2451545.0, gam, ta);
    } else {
      double best = tt0, bv = 1e9; for (int i = -32; i <= 32; ++i) { double t = tt0 + i / 96.0, v = fabs(lunarF(t)); if (v < bv) { bv = v; best = t; } }
      const double t = argminAbs(lunarF, best - 1 / 96.0, best + 1 / 96.0);
      const double gam = lunarF(t);
      Geo g = at(t); const double dm = nrm(g.m), ds = nrm(g.s);
      const double pim = asin(RE / dm), pis = asin(RE / ds), ss = asin((959.63 / 206264.806) / ds), sm = asin(0.2725076 * RE / dm);
      const double delta = asin(fabs(gam) * RE / dm);
      const double ru = 1.01 * pim - ss + pis, rp = 1.01 * pim + ss + pis;
      printf("L %.6f %.6f %+.5f %.4f %.4f\n", jd, t + 2451545.0, gam, (rp - delta + sm) / (2 * sm), (ru - delta + sm) / (2 * sm));
    }
  }
}
