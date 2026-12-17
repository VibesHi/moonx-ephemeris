#pragma once
#ifndef MDC_ASTRO_AYANAMSA_H
#define MDC_ASTRO_AYANAMSA_H

namespace mdc::astro
{

// General precession in longitude p_A, ARCSECONDS, at Terrestrial Time `tt` (days from J2000.0): the
// IAU 2006 (P03) polynomial of Capitaine, Wallace & Chapront (2003), A&A 412, 567, with the
// coefficients SOFA's iauP06e uses. (The Indian Astronomical Ephemeris 2026 prints the t^4
// coefficient as -0.00023857; Capitaine et al. and SOFA have -0.000023857. The printed value is a
// misprint, ten times too large: it would move the ayanamsa by 550" at -2000 — _analysis/16 9.6.)
double GeneralPrecessionArcsec(double tt);

// Lahiri MEAN ayanamsa, ARCSECONDS, at `tt`, as the Indian Astronomical Ephemeris defines it since
// 2021 (IAE 2026, Positional Astronomy Centre, India Meteorological Department): 23 deg 51' 25.53" at
// J2000.0 plus p_A. The TRUE ayanamsa adds the nutation in longitude.
double LahiriMeanArcsec(double tt);

} // namespace mdc::astro

#endif
