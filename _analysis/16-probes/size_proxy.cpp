// Size proxy (_analysis/16 §size): level 0 = what the library already ported (AE Moon + AE SunPosition,
// Earth VSOP only); level 1 adds planets (all VSOP + Pluto integrator + light-time/aberration);
// level 2 adds the lunar + global solar eclipse searches.
extern "C" {
#include "astronomy.h"
__attribute__((used)) double pxSunMoon(int which, double ut) { astro_time_t t = Astronomy_TimeFromDays(ut);
  if (which) return Astronomy_EclipticGeoMoon(t).lon; return Astronomy_SunPosition(t).elon; }
#if PX_LEVEL >= 1
__attribute__((used)) double pxPlanet(int body, double ut) { astro_time_t t = Astronomy_TimeFromDays(ut);
  astro_rotation_t r = Astronomy_Rotation_EQJ_ECT(&t);
  return Astronomy_SphereFromVector(Astronomy_RotateVector(r, Astronomy_GeoVector((astro_body_t)body, t, ABERRATION))).lon; }
#endif
#if PX_LEVEL >= 2
__attribute__((used)) double pxLunarEclipse(double ut, int* kind) { astro_lunar_eclipse_t e = Astronomy_SearchLunarEclipse(Astronomy_TimeFromDays(ut)); *kind = e.kind; return e.peak.ut; }
__attribute__((used)) double pxSolarEclipse(double ut, int* kind) { astro_global_solar_eclipse_t e = Astronomy_SearchGlobalSolarEclipse(Astronomy_TimeFromDays(ut)); *kind = e.kind; return e.peak.ut; }
#endif
}
