// Stress-test concurrent calls to the library. Four worker threads exercise every public
// function except mdcVersion across all three modules. Run tests/run_tsan.sh to
// instrument the shipping sources with ThreadSanitizer. A reported data race fails the gate.
// Usage: thread_safety_check [PART PARTS]   make every PARTS-th round of calls, starting at PART, so
// that several processes can share the work. Each of them runs all four threads.
#include "../src/mdc.h"
#include "../src/mdc_astro.h"
#include "../src/mdc_planets.h"
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <thread>

namespace
{

void Hammer(int seed, int part, int parts)
{
    // Each worker uses a distinct sequence of times and its own output buffers.
    double a = 0, b = 0, c = 0;
    for (int i = part; i < 3000; i += parts)
    {
        const double t = 8.0e8 + (seed * 7919 + i) * 613.0;
        if (mdcMoonEcliptic(t, &a, &b, &c) == 0)
        {
            int index, sign;
            (void)mdcConstellation(t, a, b, &index);
            (void)mdcZodiacConstellation(t, a, &sign, &c);
        }
        { double starts[13]; (void)mdcZodiacConstellationStarts(t, starts); }
        (void)mdcMoonEquatorial(t, &a, &b, &c);
        (void)mdcSunEcliptic(t, &a, &b);
        (void)mdcMoonSemidiameter(t, &a);
        (void)mdcSunSemidiameter(t, &a);
        (void)mdcElongation(t, &a);
        (void)mdcElongationPrecise(t, &a);
        (void)mdcPhaseInfo(t, &a, &b);
        (void)mdcMoonPhaseAngle(t, &a);
        (void)mdcMoonAge(t, &c);
        (void)mdcEarthshine(t, &a);
        (void)mdcGmst(t, &a);
        (void)mdcLmst(t, -1.2916, &a);
        (void)mdcGast(t, &a);
        (void)mdcLast(t, -1.2916, &a);
        { double n1, n2, n3, n4; (void)mdcNutation(t, &n1, &n2, &n3, &n4); }
        { double r, as, m; (void)mdcChartAngles(t, -1.2916, 0.7106, &r, &as, &m); }
        { double lot; int flag; (void)mdcParsFortunae(t, -1.2916, 0.7106, &lot, &flag); }
        { double cu[12]; int used, house;
          if (!mdcHouseCusps(t, -1.2916, 0.7106, 0, 0.0, cu, &used))
              (void)mdcHouseOfLongitude(2.1, cu, &house); }
        { double ay, nl, nr; (void)mdcAyanamsa(t, 0, &ay); (void)mdcMoonNode(t, 0, &nl, &nr); (void)mdcMoonNode(t, 1, &nl, &nr); }
        {
            double p;
            int k;
            MdcLunarEclipse d{};
            MdcLunarLocal l{};
            (void)mdcNextLunarEclipse(t, &p, &k);
            (void)mdcLunarEclipseDetails(p, &d);
            (void)mdcLunarEclipseLocal(p, 0, .9, &l);
            (void)mdcNextSolarEclipse(t, &p, &k);
            MdcSolarLocal s{};
            (void)mdcSolarEclipseLocal(p, 0, .9, &s);
        }
        { double l[3] = {0.1, 2.2, 4.3}; MdcAspect o[3]; int n; (void)mdcAspects(l, 3, nullptr, 0, o, 3, &n); }
        { double w; (void)mdcNextSunLongitude(t, 1.0, &w); (void)mdcNextSunLongitudeSidereal(t, 0, 1.0, &w); (void)mdcNextMoonLongitudeSidereal(t, 0, 1.0, &w); }
        { static const int kBodies[] = {1, 2, 4, 5, 6, 7, 8, 9, 2002060, 2000001, 2000002, 2000003, 2000004};
          double l, la, d, r; (void)mdcPlanetEcliptic(t, kBodies[i % 13], &l, &la, &d); (void)mdcPlanetLongitudeRate(t, kBodies[(i + 4) % 13], &r); }
        (void)mdcSunEquatorial(t, &a, &b, &c);
        (void)mdcMoonHorizontal(t, -1.2916, 0.7106, &a, &b);
        (void)mdcSunHorizontal(t, -1.2916, 0.7106, &a, &b);
        (void)mdcMoonBrightLimbAngle(t, -1.2916, 0.7106, &a);
        (void)mdcMoonParallacticAngle(t, -1.2916, 0.7106, &a);
        { double lat; (void)mdcSunMoonSubpoints(t, &a, &b, &c, &lat); }
        if ((i % 200) == 0)
        {
            int number, entered;
            (void)mdcMoonRiseSetWindow(t, t+82800, 0, .9, &a, &b);
            (void)mdcSunRiseSetWindow(t, t+90000, 0, .9, &a, &b);
            (void)mdcLunarDayBounds(t, 0, .9, &number, &a, &b);
            (void)mdcLunarDayInterval(t, 0, 1.4, &number, &a, &b);
            (void)mdcMostRecentMoonLongitude(t, 2.1, &a);
            (void)mdcMostRecentMoonZodiacConstellation(t, &a, &entered);
            (void)mdcMostRecentSunLongitude(t, 2.1, &a);
            (void)mdcMostRecentSunZodiacConstellation(t, &a, &entered);
            for (int system : {0,1,2}) {
                for (int model : {0,1,2,3}) {
                    if (system!=1 && model!=0) continue;
                    (void)mdcZodiacPosition(t,2.1,system,model,&entered,&a,&b);
                    (void)mdcMoonSignBounds(t,system,model,&entered,&a,&b);
                    (void)mdcSunSignBounds(t,system,model,&entered,&a,&b);
                }
            }
            for (int model : {0, 1, 2, 3}) {
                (void)mdcMostRecentMoonLongitudeSidereal(t, model, 2.1, &a);
                (void)mdcMostRecentSunLongitudeSidereal(t, model, 2.1, &a);
            }
            for (int model : {1, 2, 3}) {
                (void)mdcAyanamsa(t, model, &a);
                (void)mdcNextSunLongitudeSidereal(t, model, 1.0, &a);
                (void)mdcNextMoonLongitudeSidereal(t, model, 1.0, &b);
            }
            (void)mdcMoonApogee(t, 0, &a, &b);
            (void)mdcMoonApogee(t, 1, &a, &b);
            (void)mdcMoonApogeeEcliptic(t, 0, &a, &b, &c);
            (void)mdcMoonApogeeEcliptic(t, 1, &a, &b, &c);
            // Sample these calls less often to limit the cost of event searches.
            { double w; int k; MdcRetrogradeCycle c; (void)mdcNextPlanetStation(t, 1, &w, &k); (void)mdcNextRetrogradeCycle(t, 4, &c); }
            { double w; int g, r; (void)mdcNextPlanetZodiacIngress(t, (i / 200) % 2 ? 9 : 2002060, &w, &g, &r); }
            {
                const double targets[] = {0.5, 3};
                double w; int j, r;
                (void)mdcNextPlanetLongitude(t, 1, targets, 2, &w, &j, &r);
                (void)mdcMostRecentPlanetLongitude(t, 2000004, targets, 2, &w, &j, &r);
            }
            {
                const int bodies[] = {10, 1, 4};
                const double angles[] = {0, 1.5};
                int body, angle;
                (void)mdcMostRecentMoonAspect(t, bodies, 3, angles, 2, &a, &body, &angle);
                (void)mdcNextMoonAspect(t, bodies, 3, angles, 2, &b, &body, &angle);
                int has;
                (void)mdcMoonVoidOfCourseInSign(t,t+2*86400.,bodies,3,angles,2,&a,&b,&has,&body,&angle);
            }
            (void)mdcMoonRiseSet(t, -1.2916, 0.7106, &a, &b);
            (void)mdcSunRiseSet(t, -1.2916, 0.7106, &a, &b);
            (void)mdcSunAltitudeCrossings(t, -1.2916, 0.7106, -0.1, &a, &b);
            (void)mdcMoonTransit(t, -1.2916, 0.7106, &a, &b);
            (void)mdcNextMoonTransit(t, -1.2916, 0.7106, seed % 2, &a);
            MdcMoonTransitEvent transits[4];
            (void)mdcMoonTransitsWindow(t, t+90000, -1.2916, 0.7106, transits, 4, &number);
            (void)mdcMoonNextRise(t, -1.2916, 0.7106, &a);
            int day;
            (void)mdcLunarDayNumber(t, -1.2916, 0.7106, &day);
            (void)mdcNextLunarDayStart(t, -1.2916, 0.7106, &a);
            int kind = 0;
            (void)mdcNextPhaseAfter(t, &a, &kind);
            MdcPhaseEvent phases[8];
            int count;
            (void)mdcPhasesInRange(t, t + 31 * 86400.0, phases, 8, &count);
            (void)mdcNextOctantAfter(t, &a, &kind);
            (void)mdcMostRecentNewMoon(t, &a);
            (void)mdcNextMoonElongation(t, 1.234, &a);
            (void)mdcMostRecentMoonElongation(t, 1.234, &a);
            (void)mdcNextMoonApsis(t, &a, &kind, &b);
            (void)mdcMostRecentMoonApsis(t, &a, &kind, &b);
            (void)mdcNextZodiacIngress(t, &a, &b);
            int sign;
            (void)mdcNextSunZodiacConstellation(t, &a, &sign);
            (void)mdcNextMoonZodiacConstellation(t, &a, &sign);
            (void)mdcNextMoonLongitude(t, 1.234, &a);
            (void)mdcPhaseOctant(t, &kind);
            int dayName, percent;
            (void)mdcPhaseUsno(t, &dayName, &percent);
            (void)mdcDayPhase(t, t + 90000, MDC_DAY_PHASE_ASTRONOMICAL, &dayName);
            (void)mdcDayPhase(t, t + 90000, MDC_DAY_PHASE_ASTROLOGICAL, &dayName);
            int tithi;
            double tithiStart, tithiEnd;
            (void)mdcTithi(t, &tithi, &tithiStart, &tithiEnd);
        }
    }
}

} // namespace

int main(int argc, char** argv)
{
    const int part = argc > 2 ? std::atoi(argv[1]) : 0, parts = argc > 2 ? std::atoi(argv[2]) : 1;
    if (part < 0 || parts <= part) return 2;
    std::thread t1(Hammer, 1, part, parts);
    std::thread t2(Hammer, 2, part, parts);
    std::thread t3(Hammer, 3, part, parts);
    std::thread t4(Hammer, 4, part, parts);
    t1.join();
    t2.join();
    t3.join();
    t4.join();
    std::printf("thread_safety_check: 4 threads finished\n");
    return 0;
}
