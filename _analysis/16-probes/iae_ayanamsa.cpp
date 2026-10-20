// Lahiri ayanamsa against the Indian Astronomical Ephemeris 2026 (Positional Astronomy Centre, Govt. of
// India), its own definition (IAE 2026 p. ~397): Mean = 23d51'25.53" at J2000 + the IAU 2006 general
// precession in longitude p_A (Capitaine et al. 2003; coefficients as in SOFA p06e.c — the IAE's printed
// T^4 coefficient 0.00023857 is a misprint of SOFA's -0.000023857); True = Mean + nutation in longitude.
// Table instant "5h 29m" IST = listed date 0h UT - 60 s. TT = UT + 69.184 s.
#include <cstdio>
#include <cmath>
#include <initializer_list>
#include "src/math/nutation.h"
extern "C" {
#include "sofa.h"
}
static double pA(double T) { return ((((-0.0000000383 * T - 0.000023857) * T + 0.00007964) * T + 1.1054348) * T + 5028.796195) * T; }
int main() {
  double jd0, tab; char d[16]; double s1 = 0, s2 = 0, m1 = 0, m2 = 0; int n = 0;
  while (scanf("%lf %lf %15s", &jd0, &tab, d) == 3) {
    const double jdUt = jd0 - 60.0 / 86400.0, jdTt = jdUt + 69.184 / 86400.0, T = (jdTt - 2451545.0) / 36525.0;
    const double mean = 85885.53 + pA(T);
    double dpA, deA; iauNut06a(2451545.0, jdTt - 2451545.0, &dpA, &deA);
    double dp5, de5; mdc::Nutation2000B(jdTt - 2451545.0, dp5, de5);
    const double e1 = mean + dpA * 206264.80624709636 - tab, e2 = mean + dp5 - tab;
    s1 += e1 * e1; s2 += e2 * e2;
    if (fabs(e1) > fabs(m1)) m1 = e1;
    if (fabs(e2) > fabs(m2)) m2 = e2;
    n++;
  }
  printf("IAE 2026 true ayanamsa table, n=%d entries (0.1\" resolution), model - IAE, arcsec:\n", n);
  printf("  IAE definition + IAU 2000A nutation (SOFA iauNut06a): RMS %.3f  worst %+.3f\n", sqrt(s1 / n), m1);
  printf("  IAE definition + library 5-term IAU 2000B nutation:  RMS %.3f  worst %+.3f\n", sqrt(s2 / n), m2);
  // the IAE's printed MEAN values
  for (double jd : {2461040.5, 2461405.5}) { const double T = (jd - 2451545.0) / 36525.0, a = 85885.53 + pA(T);
    printf("  mean at JD %.1f (Jan 0.0 TT): %d %02d' %.2f\"\n", jd, (int)(a / 3600), (int)fmod(a / 60, 60), fmod(a, 60)); }
  printf("  (IAE prints 24 13' 12.96\" for 2026.0 and 24 14' 03.22\" for 2027.0)\n");
  printf("  misprinted T^4 coefficient at year -2000: %+.1f\" vs SOFA's %+.1f\"\n", -0.00023857 * pow(-40.0, 4), -0.000023857 * pow(-40.0, 4));
}
