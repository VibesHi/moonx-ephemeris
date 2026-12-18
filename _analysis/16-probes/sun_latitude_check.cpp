// Two ways to measure the library Sun against DE441 at four epochs: the geometric direction in a fixed
// frame (Horizons VECTORS, ICRF) and the apparent longitude of date (Horizons q31, IAU76/80 frame).
// Their disagreement located the library Earth's LATITUDE error (+288" at -2000), invisible in the
// published longitude. Epoch values are the Horizons rows fetched 2026-10-20 (_analysis/16 §0.5).
// Build with src/ from commit 21337aa. The fitted Sun API no longer exposes mdc::EarthHeliocentricEqj.
#include <cstdio>
#include <cmath>
#include "src/sun/solar_series.h"
#include "src/math/deltat.h"
int main() {
  struct { double jd, hzLon, vx, vy, vz; } c[] = {
    {990600.5, 306.9195849, 9.994399307213512E-01, 3.744747559695325E-02, 1.583822913925194E-02},
    {1355000.5, 193.2851944, -5.661310006338471E-01, -7.383471362760110E-01, -3.260751908324699E-01},
    {2451545.0, 280.3681519, 1.771350992582233E-01, -8.874285223279590E-01, -3.847428990892646E-01},
    {2816700.5, 193.2621880, -1.004431002105948E+00, 1.167518234529769E-02, 5.355939944703279E-03}};
  for (auto& k : c) {
    const double tt = k.jd - 2451545.0;
    mdc::Vector3 e = mdc::EarthHeliocentricEqj(tt);           // geometric, EQJ
    double sx = -e.x, sy = -e.y, sz = -e.z;                    // geometric geocentric Sun
    double dot = sx*k.vx + sy*k.vy + sz*k.vz, n1 = sqrt(sx*sx+sy*sy+sz*sz), n2 = sqrt(k.vx*k.vx+k.vy*k.vy+k.vz*k.vz);
    double ang = acos(fmin(1.0, dot/(n1*n2))) * 206264.806;
    // apparent lon: ApparentSunEcliptic takes UT; invert tt -> ut by fixed-point on Delta-T
    double ut = tt; for (int i = 0; i < 5; ++i) ut = tt - mdc::DeltaTSeconds(ut)/86400.0;
    mdc::SolarEcliptic a = mdc::ApparentSunEcliptic(ut);
    double dl = fmod(a.lonDeg - k.hzLon + 540.0, 360.0) - 180.0;
    printf("lat ours %+8.2f\"  ", a.latDeg*3600); printf("JD %10.1f  geometric direction vs DE441 vector: %8.2f\"   apparent lon vs q31: %+8.2f\"   dist %+9.1f km\n",
           k.jd, ang, dl*3600, (n1-n2)*149597870.7);
  }
}
