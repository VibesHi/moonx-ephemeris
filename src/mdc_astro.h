#ifndef MDC_MDC_ASTRO_H
#define MDC_MDC_ASTRO_H

/* MoonDataCalculator — ASTRO module (3.2.0): chart math and astrology-oriented searches on top of
 * the core. Same rules as mdc.h: stateless, C-valid, thread-safe; RADIANS / KILOMETERS /
 * engine-seconds; int status (0 Success, 3 InvalidDate, 5 ArgumentRange). Design and sources:
 * _analysis/16-astrology-extension.md (sections 11-12).
 *
 * Link this module only if you need it: the core (mdc.h) never depends on it.
 */

#include "mdc.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /* Nutation and obliquity of date, radians: dpsi/deps by the full IAU 2000B model (McCarthy &
     * Luzum 2003, 77 terms; within 1 mas of IAU 2000A over 1995-2050), mean obliquity IAU 2006,
     * true obliquity = mean + deps. (The core keeps its own 5-term truncation for its positions.) */
    MDC_API int mdcNutation(double t, double* dpsiRad, double* depsRad, double* meanOblRad,
                            double* trueOblRad);

    /* Apparent sidereal time, seconds in [0, 86400): GAST = ERA - EO, the IAU 2006 definition
     * (IERS Conventions 2010 eq. 5.30), with the equation of the origins from the IAU 2006
     * precession and the nutation of mdcNutation (Wallace & Capitaine 2006 — SOFA's iauGst06a
     * procedure, IAU 2000B in place of 2000A). UTC is taken for UT1 (|DUT1| <= 0.9 s), exactly as
     * mdcGmst does. mdcGmst itself stays the IAU 1982 mean sidereal time it has always been. */
    MDC_API int mdcGast(double t, double* seconds);
    /* Local apparent sidereal time at east-positive longitude lonRad, seconds in [0, 86400). */
    MDC_API int mdcLast(double t, double lonRad, double* seconds);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* MDC_MDC_ASTRO_H */
