// How far apart are the two "mean ecliptic of date" frames at the domain edges?
//   Horizons q31: IAU 1976 precession (Lieske et al. 1977, A&A 58, 1: zeta_A, z_A, theta_A) + IAU 1980 obliquity
//   this library:  IAU 2006 precession (Capitaine et al. 2003 P03, src/math/frames.cpp)     + IAU 2006 obliquity
// Same fixed ICRF/EQJ direction in, mean ecliptic longitude of date out (nutation is periodic and left out).
#include <cstdio>
#include <cmath>
#include <initializer_list>
#include "src/math/frames.h"
#include "src/math/nutation.h"
static const double AS = M_PI / 648000.0;
static mdc::Vector3 rotz(mdc::Vector3 v, double a) { return {cos(a)*v.x + sin(a)*v.y, -sin(a)*v.x + cos(a)*v.y, v.z}; }
static mdc::Vector3 roty(mdc::Vector3 v, double a) { return {cos(a)*v.x - sin(a)*v.z, v.y, sin(a)*v.x + cos(a)*v.z}; }
static mdc::Vector3 rotx(mdc::Vector3 v, double a) { return {v.x, cos(a)*v.y + sin(a)*v.z, -sin(a)*v.y + cos(a)*v.z}; }
static double eclLonDeg(mdc::Vector3 eq, double oblRad) { mdc::Vector3 e = rotx(eq, oblRad); double l = atan2(e.y, e.x) * 180 / M_PI; return l < 0 ? l + 360 : l; }
int main() {
  for (double T : {-40.0, -30.0, -20.0, -10.0, -3.0, 0.0, 3.0, 10.0}) {
    double worst = 0;
    for (int k = 0; k < 360; k += 15) {
      const double a = k * M_PI / 180;
      const mdc::Vector3 v = {cos(a), sin(a) * cos(23.44 * M_PI / 180), sin(a) * sin(23.44 * M_PI / 180)};  // points on the J2000 ecliptic
      // Lieske 1977 (seconds of arc, T centuries from J2000)
      const double zeta = 2306.2181*T + 0.30188*T*T + 0.017998*T*T*T, z = 2306.2181*T + 1.09468*T*T + 0.018203*T*T*T,
                   theta = 2004.3109*T - 0.42665*T*T - 0.041833*T*T*T;
      mdc::Vector3 p76 = rotz(roty(rotz(v, -zeta*AS), theta*AS), -z*AS);
      const double eps80 = (84381.448 - 46.8150*T - 0.00059*T*T + 0.001813*T*T*T) * AS;
      const double l76 = eclLonDeg(p76, eps80);
      const mdc::Vector3 p06 = mdc::Precess(v, T * 36525.0, mdc::PrecessDir::From2000);
      const double l06 = eclLonDeg(p06, mdc::MeanObliquityDeg(T * 36525.0) * M_PI / 180);
      double d = fmod(l06 - l76 + 540.0, 360.0) - 180.0; if (fabs(d) > fabs(worst)) worst = d;
    }
    printf("year %6.0f: IAU2006 - IAU1976 mean ecliptic longitude of date, worst over the ecliptic: %+9.2f\"\n", 2000 + 100*T, worst*3600);
  }
}
