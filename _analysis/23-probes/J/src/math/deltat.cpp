#include "deltat.h"

namespace mdc
{

// Mean tropical year in days, used only to turn a day count into the fractional year `y` that the
// Espenak/Meeus polynomials are expressed in.
static const double kDaysPerTropicalYear = 365.24217;

// ΔT (TT − UT) from the piecewise polynomial fit of Espenak & Meeus, "Five Millennium Canon of
// Solar Eclipses: −1999 to +3000" (NASA/TP–2006–214141), whose published coefficients are
// tabulated at https://eclipse.gsfc.nasa.gov/SEhelp/deltatpoly2004.html. The interval boundaries,
// the shifted argument of each piece (y−1820, y−1000, y−1600, …) and the coefficients below are
// that publication's; nothing here is fitted or adjusted by this project.
//
// The canon's own coverage, −1999…+3000, is where this library's supported time domain comes from
// (kMinSupportedTimeSeconds / kMaxSupportedTimeSeconds in math/utils.h): outside it the polynomials
// extrapolate and no accuracy statement holds.
//
// Espenak & Meeus index the pieces by a decimal year `y` in which y = 2000 corresponds to the civil
// date 2000-01-15. Converting a day count to that year by mean tropical years — rather than by
// calendar arithmetic — is the ephemeris convention this library inherited and must preserve
// bit-for-bit; a calendar-exact `y` would move ΔT, and with it every derived instant.
double DeltaTSeconds(double ut)
{
    double y, u, u2, u3, u4, u5, u6, u7;

    y = 2000 + ((ut - 14) / kDaysPerTropicalYear);

    if (y < -500)
    {
        u = (y - 1820) / 100;
        return -20 + (32 * u * u);
    }
    if (y < 500)
    {
        u = y / 100;
        u2 = u * u;
        u3 = u * u2;
        u4 = u2 * u2;
        u5 = u2 * u3;
        u6 = u3 * u3;
        return 10583.6 - 1014.41 * u + 33.78311 * u2 - 5.952053 * u3 - 0.1798452 * u4 + 0.022174192 * u5 +
               0.0090316521 * u6;
    }
    if (y < 1600)
    {
        u = (y - 1000) / 100;
        u2 = u * u;
        u3 = u * u2;
        u4 = u2 * u2;
        u5 = u2 * u3;
        u6 = u3 * u3;
        return 1574.2 - 556.01 * u + 71.23472 * u2 + 0.319781 * u3 - 0.8503463 * u4 - 0.005050998 * u5 +
               0.0083572073 * u6;
    }
    if (y < 1700)
    {
        u = y - 1600;
        u2 = u * u;
        u3 = u * u2;
        return 120 - 0.9808 * u - 0.01532 * u2 + u3 / 7129.0;
    }
    if (y < 1800)
    {
        u = y - 1700;
        u2 = u * u;
        u3 = u * u2;
        u4 = u2 * u2;
        return 8.83 + 0.1603 * u - 0.0059285 * u2 + 0.00013336 * u3 - u4 / 1174000;
    }
    if (y < 1860)
    {
        u = y - 1800;
        u2 = u * u;
        u3 = u * u2;
        u4 = u2 * u2;
        u5 = u2 * u3;
        u6 = u3 * u3;
        u7 = u3 * u4;
        return 13.72 - 0.332447 * u + 0.0068612 * u2 + 0.0041116 * u3 - 0.00037436 * u4 + 0.0000121272 * u5 -
               0.0000001699 * u6 + 0.000000000875 * u7;
    }
    if (y < 1900)
    {
        u = y - 1860;
        u2 = u * u;
        u3 = u * u2;
        u4 = u2 * u2;
        u5 = u2 * u3;
        return 7.62 + 0.5737 * u - 0.251754 * u2 + 0.01680668 * u3 - 0.0004473624 * u4 + u5 / 233174;
    }
    if (y < 1920)
    {
        u = y - 1900;
        u2 = u * u;
        u3 = u * u2;
        u4 = u2 * u2;
        return -2.79 + 1.494119 * u - 0.0598939 * u2 + 0.0061966 * u3 - 0.000197 * u4;
    }
    if (y < 1941)
    {
        u = y - 1920;
        u2 = u * u;
        u3 = u * u2;
        return 21.20 + 0.84493 * u - 0.076100 * u2 + 0.0020936 * u3;
    }
    if (y < 1961)
    {
        u = y - 1950;
        u2 = u * u;
        u3 = u * u2;
        return 29.07 + 0.407 * u - u2 / 233 + u3 / 2547;
    }
    if (y < 1986)
    {
        u = y - 1975;
        u2 = u * u;
        u3 = u * u2;
        return 45.45 + 1.067 * u - u2 / 260 - u3 / 718;
    }
    if (y < 2005)
    {
        u = y - 2000;
        u2 = u * u;
        u3 = u * u2;
        u4 = u2 * u2;
        u5 = u2 * u3;
        return 63.86 + 0.3345 * u - 0.060374 * u2 + 0.0017275 * u3 + 0.000651814 * u4 + 0.00002373599 * u5;
    }
    if (y < 2050)
    {
        u = y - 2000;
        return 62.92 + 0.32217 * u + 0.005589 * u * u;
    }
    if (y < 2150)
    {
        u = (y - 1820) / 100;
        return -20 + 32 * u * u - 0.5628 * (2150 - y);
    }

    // All years after 2150: the canon's long-term parabola alone.
    u = (y - 1820) / 100;
    return -20 + (32 * u * u);
}

double TerrestrialTimeDays(double ut)
{
    return ut + DeltaTSeconds(ut) / 86400.0;
}

} // namespace mdc
