#include <chrono>
#include <cstdio>
#include <algorithm>
extern "C" {
#include "astronomy.h"
}
static volatile double sink;
template <class F> double bestUs(F f, int n) { double best = 1e30; f(n / 5 + 1);
  for (int r = 0; r < 5; ++r) { auto a = std::chrono::steady_clock::now(); f(n); auto b = std::chrono::steady_clock::now();
    best = std::min(best, std::chrono::duration<double, std::micro>(b - a).count() / n); } return best; }
int main() {
  double lu = bestUs([](int n){ double s=0; for (int k=0;k<n;++k) s += Astronomy_SearchLunarEclipse(Astronomy_TimeFromDays(9000.0 + k*13.7)).peak.ut; sink=s; }, 400);
  double su = bestUs([](int n){ double s=0; for (int k=0;k<n;++k) s += Astronomy_SearchGlobalSolarEclipse(Astronomy_TimeFromDays(9000.0 + k*13.7)).peak.ut; sink=s; }, 400);
  printf("AE SearchLunarEclipse      %8.1f us/call\nAE SearchGlobalSolarEclipse %8.1f us/call\n", lu, su);
  // Print the kind and peak time (Julian date in UT) for lunar eclipses in 2026 and 2027.
  astro_lunar_eclipse_t l = Astronomy_SearchLunarEclipse(Astronomy_TimeFromDays(26.0*365.25-1));
  for (int i=0;i<5;++i){ printf("  lunar kind %d peak UT JD %.5f\n", l.kind, l.peak.ut + 2451545.0); l = Astronomy_NextLunarEclipse(l.peak); }
}
