#pragma once
#ifndef MDC_ASTRO_NUTATION2000B_H
#define MDC_ASTRO_NUTATION2000B_H

namespace mdc::astro
{

// Nutation in longitude (dpsi) and obliquity (deps), ARCSECONDS, at Terrestrial Time `tt` (days from
// J2000), by the FULL IAU 2000B model: McCarthy & Luzum (2003), "An abridged model of the
// precession-nutation of the celestial pole", Celest. Mech. Dyn. Astr. 85, 37 — the model IAU 2000
// Resolution B1.6 provides for users who need 1 mas (IERS Conventions 2010, section 5.5.1: within
// 1 mas of IAU 2000A over 1995-2050). 77 lunisolar terms plus the model's fixed planetary bias.
//
// Coefficients: USNO's NOVAS C 3.1 `iau2000b` (U.S. Naval Observatory, Astronomical Applications
// Department; "NOVAS has no licensing requirements"), extracted mechanically, not retyped. The core
// keeps its own 5-term truncation of this same series (math/nutation.cpp) — those five rows are the
// first five here — so no existing output moves; this full series serves the astro module only.
void Nutation2000BFull(double tt, double& dpsiArcsec, double& depsArcsec);

} // namespace mdc::astro

#endif
