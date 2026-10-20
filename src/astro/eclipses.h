#pragma once
#ifndef MDC_ASTRO_ECLIPSES_H
#define MDC_ASTRO_ECLIPSES_H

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
// definitions (Espenak & Meeus, Five Millennium Canons) on the library's Sun and Moon — the core's
// geometric true-of-date Moon and apparent Sun — with an oblate Earth for the solar types. Design and
// measurements: _analysis/16 section 18.
//   lunar: greatest eclipse = the Moon's centre closest to the axis of the Earth's shadow; shadow radii
//          by Danjon's rule (umbra 1.01 pi_moon - s_sun + pi_sun, penumbra 1.01 pi_moon + s_sun + pi_sun),
//          Moon radius k = 0.2725076; penumbral / partial / total by the umbral and penumbral magnitudes.
//   solar: greatest eclipse = the Moon's shadow axis closest to the Earth's centre; k = 0.2724880 for
//          the penumbra, 0.272281 for the umbra, the Sun 959.63" at 1 au; central when the axis meets
//          the ellipsoid; total / annular by the umbral cone at the surface under the axis, hybrid when
//          total there but annular at the fundamental plane (the path's ends); non-central total /
//          annular when only part of the shadow cone touches.
Eclipse NextLunarEclipse(double fromSec);
Eclipse NextSolarEclipse(double fromSec);

} // namespace mdc::astro

#endif
