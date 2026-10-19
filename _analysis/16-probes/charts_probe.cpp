// The London sample chart, recomputed: library Sun/Moon, AE planets, library-native angles/node.
#include <cstdio>
#include <cmath>
#include "src/mdc.h"
#include "src/math/nutation.h"
#include "src/math/deltat.h"
extern "C" {
#include "astronomy.h"
}
static const double RAD = M_PI/180;
static double n360(double d){ d=fmod(d,360); return d<0?d+360:d; }
static double aeApp(astro_body_t b, astro_time_t t){ astro_rotation_t r=Astronomy_Rotation_EQJ_ECT(&t);
  return n360(Astronomy_SphereFromVector(Astronomy_RotateVector(r, Astronomy_GeoVector(b,t,ABERRATION))).lon); }
static void chart(const char* name, double utJd, double latDeg, double lonDeg) {
  const double ut = utJd - 2451545.0, tsec = ut*86400 + 64.0;
  astro_time_t at = Astronomy_TimeFromDays(ut);
  double sl, sd, ml, mb, md; mdcSunEcliptic(tsec, &sl, &sd); mdcMoonEcliptic(tsec, &ml, &mb, &md);
  const double tt = mdc::TerrestrialTimeDays(ut); mdc::EarthTilt et = mdc::EarthTiltAt(tt);
  double lmst; mdcLmst(tsec, lonDeg*RAD, &lmst);
  const double ramc = n360(lmst/240.0 + (et.dpsi/3600)*cos(et.tobl*RAD)), e = et.tobl*RAD, p = latDeg*RAD;
  const double asc = n360(atan2(cos(ramc*RAD), -(sin(ramc*RAD)*cos(e) + tan(p)*sin(e)))/RAD);
  const double mc = n360(atan2(sin(ramc*RAD), cos(ramc*RAD)*cos(e))/RAD);
  const double node = n360((450160.398036 - (tt/36525.0)*6962890.5431)/3600.0 + et.dpsi/3600);
  printf("%s  (UT JD %.6f)\n", name, utJd);
  const char* nm[] = {"sun","moon","mercury","venus","mars","jupiter","saturn","uranus","neptune","pluto"};
  astro_body_t bd[] = {BODY_SUN,BODY_MOON,BODY_MERCURY,BODY_VENUS,BODY_MARS,BODY_JUPITER,BODY_SATURN,BODY_URANUS,BODY_NEPTUNE,BODY_PLUTO};
  for (int i=0;i<10;++i){ double v = i==0? n360(sl/RAD) : i==1? n360(ml/RAD) : aeApp(bd[i],at); printf("  %-9s %.7f\n", nm[i], v); }
  printf("  %-9s %.7f\n  %-9s %.7f\n  %-9s %.7f\n", "ascendant", asc, "midheaven", mc, "northnode", node);
}
int main(){ chart("SAMPLE 1992-11-20 08:00 UT London", 2448946.8333333333, 51.5074, -0.1278);
}
