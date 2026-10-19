// Frame check against AUTHORITIES (not astronomy-engine):
//  (1) USNO AA sidereal-time API (GMST, GAST, eq. of equinoxes; UT1 input; 0.0001 s), 1800-2050 —
//      vs mdcGmst and a library-native GAST = mdcGmst + dpsi(IAU 2000B, 5 terms) cos(eps_true, IAU 2006).
//  (2) IAU SOFA validation values, as published in ERFA's t_erfa_c.c (github.com/liberfa/erfa, which
//      states numerical identity with SOFA 2023-10-11): Nut00a, Ee06a, Gmst06, Gst06a, Obl06.
#include <cstdio>
#include <cmath>
#include "src/mdc.h"
#include "src/math/nutation.h"
static double hms(int h, int m, double s) { return h * 3600.0 + m * 60.0 + s; }
int main() {
  struct { double jd0; double gmst, gast, eqe; const char* d; } u[] = {
    {2378496.5, hms(6,41,36.1645), hms(6,41,35.6431), -0.5214, "1800-01-01"},
    {2396923.5, hms(17,31,41.7561), hms(17,31,41.0339), -0.7222, "1850-06-15"},
    {2415079.5, hms(10,33,20.8917), hms(10,33,21.9892), 1.0975, "1900-03-01"},
    {2433547.5, hms(0,5,5.3470), hms(0,5,5.3936), 0.0466, "1950-09-23"},
    {2451544.5, hms(6,39,52.2717), hms(6,39,51.4197), -0.8520, "2000-01-01"},
    {2453736.5, hms(6,42,1.6374), hms(6,42,1.5159), -0.1215, "2006-01-01"},
    {2461332.5, hms(1,49,56.2145), hms(1,49,56.7184), 0.5038, "2026-10-19"},
    {2470171.5, hms(6,38,29.1245), hms(6,38,29.8353), 0.7108, "2050-12-31"}};
  printf("(1) vs USNO AA sidereal-time API, seconds of time (ours - USNO)\n");
  for (auto& k : u) {
    const double ut = k.jd0 - 2451545.0, tsec = ut * 86400.0 + 64.0;
    double gmst; mdcGmst(tsec, &gmst);
    double tt = ut + 69.0 / 86400.0;  // nutation/obliquity argument; a minute of TT is immaterial here
    mdc::EarthTilt et = mdc::EarthTiltAt(tt);
    const double eqe = et.dpsi * cos(et.tobl * M_PI / 180) / 15.0;    // arcsec -> seconds of time
    double dg = fmod(gmst - k.gmst + 129600.0, 86400.0) - 43200.0;
    double da = fmod(gmst + eqe - k.gast + 129600.0, 86400.0) - 43200.0;
    printf("  %s  GMST %+8.4f s   GAST(native) %+8.4f s   EqE ours %+7.4f USNO %+7.4f (diff %+7.4f s = %+6.3f\")\n",
           k.d, dg, da, eqe, k.eqe, eqe - k.eqe, (eqe - k.eqe) * 15);
  }
  printf("(2) vs IAU SOFA validation values (via ERFA t_erfa_c.c)\n");
  {  // eraNut00a(2400000.5, 53736.0): dpsi -0.9630909107115518431e-5, deps 0.4063239174001678710e-4 rad (IAU 2000A)
    double dp, de; mdc::Nutation2000B(2400000.5 + 53736.0 - 2451545.0, dp, de);
    const double r = M_PI / 648000.0;
    printf("  Nut00a  dpsi: ours(2000B,5 terms) - SOFA(2000A) = %+8.4f\"   deps: %+8.4f\"\n",
           (dp * r - (-0.9630909107115518431e-5)) / r, (de * r - 0.4063239174001678710e-4) / r);
    mdc::EarthTilt et = mdc::EarthTiltAt(2400000.5 + 53736.0 - 2451545.0);
    const double ee = dp * r * cos(et.tobl * M_PI / 180);
    printf("  Ee06a   eq. of equinoxes: ours - SOFA = %+8.4f\" (SOFA -0.8834195072043790156e-5 rad)\n", (ee - (-0.8834195072043790156e-5)) / r);
    const double ob = mdc::MeanObliquityDeg(2400000.5 + 54388.0 - 2451545.0) * M_PI / 180;
    printf("  Obl06   mean obliquity: ours - SOFA = %+.3e\" (SOFA 0.4090749229387258204 rad)\n", (ob - 0.4090749229387258204) / r);
    double g; mdcGmst((2400000.5 + 53736.0 - 2451545.0) * 86400.0 + 64.0, &g);
    const double gr = g / 86400.0 * 2 * M_PI;
    printf("  Gmst06  ours(IAU 1982 GMST) - SOFA Gmst06 = %+8.4f\"   (ours+EqE) - SOFA Gst06a = %+8.4f\"\n",
           remainder(gr - 1.754174971870091203, 2*M_PI) / r, remainder(gr + ee - 1.754166137675019159, 2*M_PI) / r);
  }
}
