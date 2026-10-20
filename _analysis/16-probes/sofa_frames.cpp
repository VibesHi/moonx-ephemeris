// The library's frame layer against IAU SOFA 2023-10-11 (the IAU's own reference implementation,
// built test-side from the downloaded release; its t_sofa_c validation passes), every 30 days over
// the whole domain. Arcseconds (sidereal quantities converted at 15"/s).
//   GMST : mdcGmst (IAU 1982)                      vs iauGmst06 (IAU 2006, ERA-based)
//   EqE  : 5-term IAU 2000B dpsi * cos(eps_true)   vs iauEe06a (IAU 2000A/2006)
//   GAST : mdcGmst + EqE                            vs iauGst06a
//   nutation: library 5-term vs iauNut06a; and SOFA's own full IAU 2000B (iauNut00b) vs iauNut06a
//   obliquity: library vs iauObl06
//   mean ecliptic of date: library (P03 precession + IAU 2006 mean obliquity) vs iauEcm06, and the
//   IAU 2006 polynomial model vs SOFA's long-term model iauLtecm (Vondrak et al. 2011) — how far the
//   tropical longitude itself is model-dependent at the domain edges.
// UT1 is taken = the library's UT (the engine bridge); TT = UT + the library's Delta-T (Espenak/Meeus).
#include <cstdio>
#include <cmath>
#include <map>
#include "src/mdc.h"
#include "src/math/nutation.h"
#include "src/math/deltat.h"
#include "src/math/frames.h"
extern "C" {
#include "sofa.h"
}
static const double R2AS = 206264.80624709636;
struct Acc { double s2 = 0, mx = 0; long n = 0; void add(double v) { s2 += v * v; n++; if (fabs(v) > fabs(mx)) mx = v; } };
static double lonOf(const double m[3][3], const double v[3]) { double x = 0, y = 0; for (int j = 0; j < 3; ++j) { x += m[0][j] * v[j]; y += m[1][j] * v[j]; } return atan2(y, x); }
int main() {
  std::map<int, Acc> gmst, eqe, gast, dpsi, deps, dpsiB, obl, ecl, ltp;
  for (double ut = -36525.0 * 40 + 1; ut <= 36525.0 * 10 - 1; ut += 30.0) {
    const int bin = (int)floor((2000.0 + ut / 365.25 + 2000.0) / 500.0) * 500 - 2000;
    const double tt = mdc::TerrestrialTimeDays(ut);
    const double tsec = ut * 86400.0 + 64.0;
    double g; mdcGmst(tsec, &g);
    const double gR = g / 86400.0 * 2 * M_PI;
    const double sGmst = iauGmst06(2451545.0, ut, 2451545.0, tt);
    gmst[bin].add(remainder(gR - sGmst, 2 * M_PI) * R2AS);
    mdc::EarthTilt et = mdc::EarthTiltAt(tt);
    const double ee = et.dpsi / R2AS * cos(et.tobl * M_PI / 180);
    eqe[bin].add((ee - iauEe06a(2451545.0, tt)) * R2AS);
    gast[bin].add(remainder(gR + ee - iauGst06a(2451545.0, ut, 2451545.0, tt), 2 * M_PI) * R2AS);
    double dpA, deA, dpB, deB; iauNut06a(2451545.0, tt, &dpA, &deA); iauNut00b(2451545.0, tt, &dpB, &deB);
    dpsi[bin].add(et.dpsi - dpA * R2AS); deps[bin].add(et.deps - deA * R2AS); dpsiB[bin].add((dpB - dpA) * R2AS);
    obl[bin].add((et.mobl * M_PI / 180 - iauObl06(2451545.0, tt)) * R2AS);
    // mean ecliptic longitude of date of points on the J2000 ecliptic: library vs Ecm06 vs Ltecm
    double ecm[3][3], lte[3][3]; iauEcm06(2451545.0, tt, ecm); iauLtecm(2000.0 + tt / 365.25, lte);
    double wl = 0, wt = 0;
    for (int k = 0; k < 360; k += 30) {
      const double a = k * M_PI / 180, e0 = 84381.406 / R2AS;
      const double v[3] = {cos(a), sin(a) * cos(e0), sin(a) * sin(e0)};
      mdc::Vector3 eqm = mdc::Precess({v[0], v[1], v[2]}, tt, mdc::PrecessDir::From2000);
      const double mo = et.mobl * M_PI / 180;
      const double lLib = atan2(cos(mo) * eqm.y + sin(mo) * eqm.z, eqm.x);
      const double d1 = remainder(lLib - lonOf(ecm, v), 2 * M_PI) * R2AS, d2 = remainder(lonOf(ecm, v) - lonOf(lte, v), 2 * M_PI) * R2AS;
      if (fabs(d1) > fabs(wl)) wl = d1; if (fabs(d2) > fabs(wt)) wt = d2;
    }
    ecl[bin].add(wl); ltp[bin].add(wt);
  }
  printf("%-11s | %-15s | %-15s | %-15s | %-15s | %-15s | %-15s | %-12s | %-15s | %-15s\n", "era", "GMST82-06", "EqE 5t-06A", "GAST nat-06A",
         "dpsi 5t-06A", "deps 5t-06A", "dpsi 00B-06A", "obl", "eclLon lib-06", "eclLon 06-LTP");
  for (auto& [b, a] : gmst) {
    auto f = [&](std::map<int, Acc>& m) { static char s[8][40]; static int i = 0; i = (i + 1) % 8;
      snprintf(s[i], 40, "%6.3f/%+8.3f", sqrt(m[b].s2 / m[b].n), m[b].mx); return s[i]; };
    printf("%5d..%-5d | %s | %s | %s | %s | %s | %s | %+.1e | %s | %s\n", b, b + 500, f(gmst), f(eqe), f(gast), f(dpsi), f(deps), f(dpsiB),
           obl[b].mx, f(ecl), f(ltp));
  }
  printf("(cells: RMS/worst, arcsec; ~6 090 epochs per era)\n");
}
