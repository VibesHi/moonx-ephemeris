// Phase 2 step 1 measurement: the astro module's nutation and sidereal time against IAU SOFA
// 2023-10-11 (test-side build), every 30 days over the domain; plus SOFA's own t_sofa_c values.
#include <cstdio>
#include <cmath>
#include <map>
#include "src/astro/nutation2000b.h"
#include "src/astro/sidereal.h"
extern "C" {
#include "sofa.h"
}
static const double AS = 206264.80624709636;
struct Acc { double s2 = 0, mx = 0; long n = 0; void add(double v) { s2 += v * v; n++; if (fabs(v) > fabs(mx)) mx = v; } };
int main() {
  std::map<int, Acc> nb, na, eo, gs, gs00b;
  for (double ut = -36525.0 * 40 + 1; ut <= 36525.0 * 10 - 1; ut += 30.0) {
    const double tt = ut + 0.0008;
    const int b = (int)floor((2000.0 + ut / 365.25 + 2000.0) / 500.0) * 500 - 2000;
    double dp, de, sp, se, ap, ae;
    mdc::astro::Nutation2000BFull(tt, dp, de); iauNut00b(2451545.0, tt, &sp, &se); iauNut06a(2451545.0, tt, &ap, &ae);
    nb[b].add(std::max(fabs(dp - sp * AS), fabs(de - se * AS)));
    na[b].add(std::max(fabs(dp - ap * AS), fabs(de - ae * AS)));
    eo[b].add(remainder(mdc::astro::EquationOfOrigins(tt) - iauEo06a(2451545.0, tt), 2 * M_PI) * AS);
    gs[b].add(remainder(mdc::astro::Gast2006(ut, tt) - iauGst06a(2451545.0, ut, 2451545.0, tt), 2 * M_PI) * AS);
  }
  printf("%-11s | %-19s | %-19s | %-19s | %-19s\n", "era", "nut2000B vs Nut00b", "nut2000B vs Nut06a", "EO vs Eo06a", "GAST vs Gst06a");
  for (auto& kv : nb) { int b = kv.first;
    auto f = [&](std::map<int, Acc>& m) { static char s[5][48]; static int i = 0; i = (i + 1) % 5; snprintf(s[i], 48, "%.2e/%+.2e", sqrt(m[b].s2 / m[b].n), m[b].mx); return s[i]; };
    printf("%5d..%-5d | %s | %s | %s | %s\n", b, b + 500, f(nb), f(na), f(eo), f(gs)); }
  printf("(arcsec, RMS/worst; nut = max of |ddpsi|,|ddeps|)\n");
  const double d = 2400000.5 + 53736.0 - 2451545.0;
  printf("t_sofa Gst06a(UT1=TT=MJD 53736): SOFA %.18f ours %.18f diff %+.3e\"\n", 1.754166137675019159, mdc::astro::Gast2006(d, d), (mdc::astro::Gast2006(d, d) - 1.754166137675019159) * AS);
}
