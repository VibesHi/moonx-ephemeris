// Cost proxy (_analysis/16 §perf): astronomy-engine v2.1.19 apparent planet positions, -O2, M4 Max.
// Method as docs/performance.md: best of 7 x N calls, time varied every call, untimed warmup.
#include <chrono>
#include <cstdio>
#include <cmath>
#include <algorithm>
extern "C" {
#include "astronomy.h"
}
static volatile double sink;
template <class F> double bestNs(F f, int n) { double best = 1e30; f(n / 10);
  for (int r = 0; r < 7; ++r) { auto a = std::chrono::steady_clock::now(); f(n); auto b = std::chrono::steady_clock::now();
    best = std::min(best, std::chrono::duration<double, std::nano>(b - a).count() / n); } return best; }
static double app(astro_body_t b, double ut) { astro_time_t t = Astronomy_TimeFromDays(ut); astro_rotation_t r = Astronomy_Rotation_EQJ_ECT(&t);
  return Astronomy_SphereFromVector(Astronomy_RotateVector(r, Astronomy_GeoVector(b, t, ABERRATION))).lon; }
int main() {
  const char* nm[] = {"Mercury","Venus","Mars","Jupiter","Saturn","Uranus","Neptune","Pluto(warm cache)","Sun","Moon"};
  astro_body_t bd[] = {BODY_MERCURY,BODY_VENUS,BODY_MARS,BODY_JUPITER,BODY_SATURN,BODY_URANUS,BODY_NEPTUNE,BODY_PLUTO,BODY_SUN,BODY_MOON};
  for (int i = 0; i < 10; ++i) {
    double ns = bestNs([&](int n){ double s = 0; for (int k = 0; k < n; ++k) s += app(bd[i], 7300.0 + k * 0.37); sink = s; }, 20000);
    printf("  %-26s %9.0f ns/call\n", nm[i], ns);
  }
  // Pluto with the cache cleared before every call: the cost of one segment build (2 x 199 GravSim steps)
  double cold = bestNs([&](int n){ double s = 0; for (int k = 0; k < n; ++k) { Astronomy_Reset(); s += app(BODY_PLUTO, 7300.0 + k * 0.37); } sink = s; }, 200);
  printf("  %-26s %9.0f ns/call\n", "Pluto(cold: segment build)", cold);
  // Pluto outside 0000..4000: the crawl from the table edge (year -1500, -2000)
  for (double y : {-500.0, -1000.0, -2000.0}) {
    double ns = bestNs([&](int n){ double s = 0; for (int k = 0; k < n; ++k) s += app(BODY_PLUTO, (y - 2000.0) * 365.25 + k); sink = s; }, 5);
    printf("  Pluto crawl at year %6.0f %12.0f ns/call\n", y, ns);
  }
}
