#pragma once
#ifndef MDC_ASTRO_ECLIPSES_H
#define MDC_ASTRO_ECLIPSES_H

#include "../mdc_astro.h"

namespace mdc::astro
{

// Eclipse kinds, as mdc_astro.h numbers them.
enum class EclipseKind : int
{
    None = 0,
    Penumbral = 1,
    Partial = 2,
    Annular = 3,
    Total = 4,
    Hybrid = 5,
};

struct Eclipse
{
    double peakSec;   // greatest eclipse, engine seconds
    EclipseKind kind; // None (and peakSec NaN) only if no eclipse was found within the search cap
};

// The first lunar / solar eclipse whose greatest eclipse is strictly after `fromSec`, by NASA's
// definitions (Espenak & Meeus, Five Millennium Canons). Use apparent directions,
// geometric lunar range, retarded solar range and an oblate Earth for solar types.
//   lunar: greatest eclipse = the Moon's centre closest to the axis of the Earth's shadow; shadow radii
//          by Danjon's rule (umbra 1.01 pi_moon - s_sun + pi_sun, penumbra 1.01 pi_moon + s_sun + pi_sun),
//          Moon radius k = 0.2725076; penumbral / partial / total by the umbral and penumbral magnitudes.
//   solar: greatest eclipse = the Moon's shadow axis closest to the Earth's centre; k = 0.2724880 for
//          the penumbra, 0.272281 for the umbra, the Sun 959.63" at 1 au; central when the axis meets
//          the ellipsoid. Compare the signed umbral radius at the sunward surface at greatest eclipse
//          and at both limb tangencies for total / annular / hybrid. When the axis misses Earth, test
//          the umbra, antumbra and penumbra for overlap with the ellipsoid near greatest eclipse.
Eclipse NextLunarEclipse(double fromSec);
Eclipse NextSolarEclipse(double fromSec);
bool LunarDetails(double peak, MdcLunarEclipse& out);
bool SolarLocal(double peak, double lonRad, double latRad, MdcSolarLocal& out);

} // namespace mdc::astro

#endif
