#include "nutation.h"

namespace mdc
{

// IAU 2006 (P03) mean obliquity of the ecliptic, evaluated in arcseconds and returned in degrees.
//
// Source: Capitaine, Wallace & Chapront (2003), A&A 412, 567 —
//   ε_A = 84381.406″ − 46.836769″ t − 0.0001831″ t² + 0.00200340″ t³
//                    − 0.000000576″ t⁴ − 0.0000000434″ t⁵,        t = Julian centuries TT from J2000.
// Evaluate the polynomial with Horner's method, starting with the coefficient of t⁵.
double MeanObliquityDeg(double tt)
{
    const double t = tt / 36525.0;
    const double asec =
        ((((-0.0000000434 * t - 0.000000576) * t + 0.00200340) * t - 0.0001831) * t - 46.836769) * t +
        84381.406;

    return asec / 3600.0;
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
