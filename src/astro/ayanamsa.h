#pragma once
#ifndef MDC_ASTRO_AYANAMSA_H
#define MDC_ASTRO_AYANAMSA_H

namespace mdc::astro
{

// General precession in longitude p_A in arcseconds at Terrestrial Time `tt` (days from J2000.0).
// Uses the IAU 2006 (P03) polynomial of Capitaine, Wallace & Chapront (2003), A&A 412, 567,
// with the coefficients from SOFA's iauP06e. The Indian Astronomical Ephemeris 2026 prints the
// t^4 coefficient as -0.00023857, ten times the -0.000023857 of Capitaine et al. and SOFA; this
// function uses theirs.
double GeneralPrecessionArcsec(double tt);

// Lahiri mean ayanamsa in arcseconds at `tt`. The Indian Astronomical Ephemeris 2026
// (Positional Astronomy Centre, India Meteorological Department) defines it as the value
// at J2000.0 (23 deg 51' 25.53") plus p_A. The true ayanamsa adds the nutation in longitude.
double LahiriMeanArcsec(double tt);

// Fagan-Bradley mean ayanamsa in arcseconds at `tt`. Fagan & Firebrace, Primer of Sidereal
// Astrology, p. 13, put the mean vernal point at sidereal longitude 335 deg 57' 28.64" at 1950.0,
// which is an ayanamsa of 24 deg 2' 31.36". The library adds p_A from that epoch. It reads 1950.0
// as the Besselian epoch, because p. 137 gives the book's yearly positions for Besselian years.
double FaganBradleyMeanArcsec(double tt);

// Mean offsets from the annual tables of model 2 Krishnamurti or 3 Raman, in arcseconds at `tt`.
// Other selectors return NaN.
double AnnualMeanArcsec(double tt, int model);

} // namespace mdc::astro

#endif
