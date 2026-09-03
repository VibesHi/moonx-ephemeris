#include "sunpos.h"
#include "../math/utils.h"
#include "solar_series.h"

namespace mdc
{

// Apparent geocentric ecliptic longitude of the Sun (true equinox of date) and its distance in AU.
//
// Provenance: VSOP87 (Bretagnon & Francou 1988), truncated to the Earth terms carried in
// sun/solar_series.cpp, negated to the geocentric Sun and carried to ECT by the precession /
// nutation / obliquity rotations in math/frames.h, with the light travel time subtracted first.
// It replaces the two-term MiniSun series this file used to carry, which was measured at +29.8″
// bias with no aberration term at all (defect D2 / audit G9). See docs/sun-position.md.
//
// `time` is Julian centuries of engine time; the bridge to the ephemeris day number is
// ut = (t_seconds − 64) / 86400. ΔT is applied inside ApparentSunEcliptic (Espenak/Meeus, via
// math/deltat.h) — do NOT pre-apply it here (measured: doing so costs 7 percentage points of
// minute-exact phase agreement).
//
// NO FAILURE MODE — see the note in moon/moonpos.cpp; the same reasoning applies to this chain.
void SunPos(double time, double& longitude, double& distance)
{
    const double ut = (time * kJulianCenturySeconds - kEngineEpochToUtSeconds) / 86400.0;
    const SolarEcliptic sun = ApparentSunEcliptic(ut);

    longitude = norm(sun.lonDeg * Deg(), 360 * Deg());
    // The Euclidean norm of the ECT vector, summed in the order this funnel has always summed it;
    // SolarEcliptic::distAu is that same expression, kept there so both callers agree by
    // construction rather than by coincidence.
    distance = sun.distAu;
}
} // namespace mdc
