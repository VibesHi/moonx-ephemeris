#include "nutation.h"
#include <cmath>

namespace mdc
{

// IAU 2006 (P03) mean obliquity of the ecliptic, evaluated in arcseconds and returned in degrees.
//
// Source: Capitaine, Wallace & Chapront (2003), A&A 412, 567 —
//   ε_A = 84381.406″ − 46.836769″ t − 0.0001831″ t² + 0.00200340″ t³
//                    − 0.000000576″ t⁴ − 0.0000000434″ t⁵,        t = Julian centuries TT from J2000.
// Written as a Horner nest, innermost coefficient first, which is how the value this library has
// always produced was computed. (The obliquity series this repo used to carry was the IAU 1980 one
// and had its cubic term's sign flipped — defect D11; the positive t³ coefficient above is the
// independent confirmation that closed it.)
double MeanObliquityDeg(double tt)
{
    const double t = tt / 36525.0;
    const double asec =
        ((((-0.0000000434 * t - 0.000000576) * t + 0.00200340) * t - 0.0001831) * t - 46.836769) * t +
        84381.406;

    return asec / 3600.0;
}

// IAU 2000B nutation, truncated to its five largest lunisolar terms (see nutation.h for the
// citation and for what the truncation costs). The four Delaunay-style arguments are evaluated in
// arcseconds, reduced modulo a full turn, then converted to radians:
//
//   l′ (Sun's mean anomaly)          1287104.79305″ + 129596581.0481″ t
//   F  (Moon's argument of latitude)  335779.526232″ + 1739527262.8478″ t
//   D  (mean elongation Moon−Sun)    1072260.70369″ + 1602961601.2090″ t
//   Ω  (mean longitude of the Moon's ascending node)
//                                     450160.398036″ − 6962890.5431″ t
//
// Term amplitudes are in units of 0.1 µas — hence the 1.0e-7 scale to arcseconds on the last two
// lines — and each carries a t-proportional rate, exactly as IAU 2000B tabulates them.
void Nutation2000B(double tt, double& dpsiArcsec, double& depsArcsec)
{
    double t, elp, f, d, om, arg, dp, de, sarg, carg;

    t = tt / 36525.0;
    elp = fmod(1287104.79305 + t * 129596581.0481, kArcsecPerTurn) * kArcsecToRad;
    f = fmod(335779.526232 + t * 1739527262.8478, kArcsecPerTurn) * kArcsecToRad;
    d = fmod(1072260.70369 + t * 1602961601.2090, kArcsecPerTurn) * kArcsecToRad;
    om = fmod(450160.398036 - t * 6962890.5431, kArcsecPerTurn) * kArcsecToRad;

    sarg = sin(om);
    carg = cos(om);
    dp = (-172064161.0 - 174666.0 * t) * sarg + 33386.0 * carg;
    de = (92052331.0 + 9086.0 * t) * carg + 15377.0 * sarg;

    arg = 2.0 * (f - d + om);
    sarg = sin(arg);
    carg = cos(arg);
    dp += (-13170906.0 - 1675.0 * t) * sarg - 13696.0 * carg;
    de += (5730336.0 - 3015.0 * t) * carg - 4587.0 * sarg;

    arg = 2.0 * (f + om);
    sarg = sin(arg);
    carg = cos(arg);
    dp += (-2276413.0 - 234.0 * t) * sarg + 2796.0 * carg;
    de += (978459.0 - 485.0 * t) * carg + 1374.0 * sarg;

    arg = 2.0 * om;
    sarg = sin(arg);
    carg = cos(arg);
    dp += (2074554.0 + 207.0 * t) * sarg - 698.0 * carg;
    de += (-897492.0 + 470.0 * t) * carg - 291.0 * sarg;

    sarg = sin(elp);
    carg = cos(elp);
    dp += (1475877.0 - 3633.0 * t) * sarg + 11817.0 * carg;
    de += (73871.0 - 184.0 * t) * carg - 1924.0 * sarg;

    // IAU 2000B's fixed planetary-bias offsets, added after the series is scaled to arcseconds.
    dpsiArcsec = -0.000135 + (dp * 1.0e-7);
    depsArcsec = +0.000388 + (de * 1.0e-7);
}

EarthTilt EarthTiltAt(double tt)
{
    EarthTilt et;

    PositionNutation(tt, et.dpsi, et.deps);
    et.mobl = MeanObliquityDeg(tt);
    // True obliquity = mean obliquity + nutation in obliquity, the arcsecond Δε reduced to degrees.
    et.tobl = et.mobl + (et.deps / 3600.0);

    return et;
}

} // namespace mdc
