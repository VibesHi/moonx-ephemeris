#include "core.h"
#include "math/deltat.h"
#include "math/nutation.h"
#include "moon/lunar_series.h"
#include "sun/solar_series.h"
#include "moon/moonpos.h"
#include "sun/sunpos.h"
#include "math/transform.h"
#include "math/utils.h"
#include <cmath>

namespace mdc::core
{

namespace
{

constexpr double kSecondsPerCentury = 86400.0 * 36525.0;
constexpr double kSynodicMonthSec = 29.53058812 * 86400.0;   // == v1 MCObject::SynodicMonth
constexpr double kFirstNewMoonSec = 454416.0;                // == v1 MCObject::FirstNewMoon
constexpr double kPi = 3.14159265358979323846;               // == v1 mcobject.cpp pi

double Centuries(double tSec)
{
    return tSec / kSecondsPerCentury;
}

// Position angles are in the true ecliptic of date. Use true obliquity and GAST
// for the horizon. Keep the public mean sidereal clock independent.
struct SkyFrame
{
    double tt;
    EarthTilt tilt;
    double local;
};

SkyFrame HorizonFrame(double tSec, double lonRad)
{
    const double ut = (tSec - kEngineEpochToUtSeconds) / 86400.0;
    const double tt = TerrestrialTimeDays(ut);
    const auto tilt = EarthTiltAt(tt);
    const double t = tt / 36525.0, x = (t + 15.0) / 25.0;
    const double om = (450160.398036 + t*(-6962890.5431 + t*(7.4722 + t*(.007702 - .00005939*t)))) * kArcsecToRad;
    double angle = 2*kPi * (ut - std::floor(ut) + .7790572732640 + .00273781191135448*ut);
#include "math/origins.inc"
    return {tt, tilt, angle + lonRad};
}

void Horizontal(const SkyFrame& frame, double lam, double beta, double lat, double& alt, double* az)
{
    const double l = lam + frame.tilt.dpsi * kArcsecToRad, eps = frame.tilt.tobl * kDegToRad;
    const double x = cos(l) * cos(beta), y = sin(l) * cos(beta), z = sin(beta);
    const double a = y * cos(eps) - z * sin(eps), b = y * sin(eps) + z * cos(eps);
    const double meridian = x * cos(frame.local) + a * sin(frame.local);
    alt = asin(std::fmax(-1., std::fmin(1., meridian * cos(lat) + b * sin(lat))));
    if (az)
        *az = norm(atan2(a * cos(frame.local) - x * sin(frame.local), b * cos(lat) - meridian * sin(lat)), 2*kPi);
}

void MoonHorizontalGeometric(double tSec, double lonRad, double latRad, double& altRad, double& azRad,
                             double& distRatio)
{
    const auto f = HorizonFrame(tSec, lonRad);
    const auto m = MoonBeforeNutation(f.tt);
    Horizontal(f, m.lonRad, m.latRad, latRad, altRad, &azRad);
    distRatio = m.distAu * (kKmPerAu / 384400.0);
}

// Rise/set event condition, per the USNO published definition (aa.usno.navy.mil/faq/RST_defs):
// the event is when the body's APPARENT UPPER LIMB touches the horizon. For the Sun the geometric
// zenith distance of the centre is 90.8333°, i.e. the centre sits 50' below the horizon = 34'
// mean horizontal refraction + 16' mean solar semidiameter. For the Moon the same refraction
// applies but its semidiameter varies strongly with distance, and the correction is applied to the
// TOPOCENTRIC altitude (its parallax is already removed). Before this, the engine used geometric
// altitude 0 of the body's CENTRE, which made it rise late and set early by ~5-7 min at
// mid-latitudes and up to 23 min at 70°N (defect D10, audit G20).
// These helpers return the upper limb's height above the event horizon: zero exactly at the event.
constexpr double kHorizonRefractionArcmin = 34.0;
constexpr double kSolarSemidiameterArcmin = 16.0;
constexpr double kMoonRadiusKm = 1737.4;          // IAU mean lunar radius
constexpr double kSunRadiusKm = 695700.0;         // IAU 2015 B3 nominal solar radius (6.957e8 m),
                                                  // source read 2026-09-07 (_analysis/15 section 3)
constexpr double kMoonMeanDistanceKm = 384400.0;  // the engine's native Moon distance unit
constexpr double kNextRiseHorizonSeconds = 30 * 3600.0;   // G23, see MoonNextRise
constexpr double kAstronomicalUnitKm = 149597870.7;   // IAU 2012 definition (the Sun's unit)

// The Moon's PHASE ANGLE i: the Sun-Moon-Earth angle at the Moon, from the plane triangle
//   tan i = R sin(psi) / (D - R cos(psi))
// with psi the geocentric Sun-Moon elongation, D the Moon's distance and R the Sun's (Meeus ch. 48
// family; derivable from first principles). Illuminated fraction is then (1 + cos i)/2 exactly.
// This replaces sin^2(e/2), which used the ecliptic-LONGITUDE difference and so ignored the Moon's
// latitude and the finite Sun distance: measured up to 0.213 pp off, and it reported a full moon as
// exactly 1.000 where the truth is ~0.9981 (audit G12). Validated against the reference engine's
// independent illumination model (tests/third_party/astronomy/): agreement <= 0.005 pp over
// 2020-2030.
// Same computation from positions the caller already has, so a function needing both the
// elongation and the illuminated fraction evaluates the ephemeris once instead of twice.
double PhaseAngleFrom(double moonLam, double moonBeta, double moonRatio, double sunLam, double sunAu)
{
    const double cosPsi = cos(moonBeta) * cos(moonLam - sunLam);
    const double psi = acos(cosPsi > 1 ? 1 : (cosPsi < -1 ? -1 : cosPsi));
    const double distMoonKm = kMoonMeanDistanceKm * moonRatio;
    const double distSunKm = kAstronomicalUnitKm * sunAu;
    return atan2(distSunKm * sin(psi), distMoonKm - distSunKm * cos(psi));
}

// Subtract on the mean axes. The common rotation cancels before rounding.
void Pair(double tSec, double& moonLam, double& moonBeta, double& ratio, double& sunLam, double& au)
{
    const double tt = TerrestrialTimeDays((tSec - kEngineEpochToUtSeconds) / 86400.);
    const auto m = MoonBeforeNutation(tt);
    const auto s = SunBeforeNutation(tt);
    moonLam = m.lonRad;
    moonBeta = m.latRad;
    ratio = m.distAu * (kKmPerAu / kMoonMeanDistanceKm);
    sunLam = s.lonRad;
    au = s.radiusAu;
}

double PhaseAngleAt(double tSec)
{
    double moonLam, moonBeta, moonRatio, sunLam, sunAu;
    Pair(tSec, moonLam, moonBeta, moonRatio, sunLam, sunAu);
    return PhaseAngleFrom(moonLam, moonBeta, moonRatio, sunLam, sunAu);
}

double SunLimbHeightAt(double tSec, double lonRad, double latRad)
{
    double alt;
    const auto f = HorizonFrame(tSec, lonRad);
    const auto s = SunBeforeNutation(f.tt);
    Horizontal(f, s.lonRad, s.latRad, latRad, alt, nullptr);
    return alt + DMS(0, kHorizonRefractionArcmin + kSolarSemidiameterArcmin);
}

// One home for the Moon's angular-semidiameter expression: the rise/set limb condition and the
// public semidiameter entry point must be the same formula on the same operand, or the library
// ends up publishing two different sizes for one instant (the accuracy.md section-6 class).
double MoonSemidiameterFromKm(double distKm)
{
    return asin(kMoonRadiusKm / distKm);
}

double MoonLimbHeightAt(double tSec, double lonRad, double latRad)
{
    double alt;
    const auto f = HorizonFrame(tSec, lonRad);
    const auto m = MoonBeforeNutation(f.tt);
    Horizontal(f, m.lonRad, m.latRad, latRad, alt, nullptr);
    const double distKm = m.distAu * kKmPerAu;
    alt -= asin(6378.0 / distKm) * cos(alt);   // topocentric, identical to MoonHorizontalAt
    return alt + DMS(0, kHorizonRefractionArcmin) + MoonSemidiameterFromKm(distKm);
}

// ---- mean-lunation-grid seeding (solver-efficiency work, _analysis/12) -----------------------
// True phase events drift around the engine's own mean-lunation grid (the anchor
// kFirstNewMoonSec IS Meeus ch. 49's 2000-01-06 anchor in engine seconds). Measured drift:
// ~0.74 d in the modern era (the D7 analysis; Meeus's periodic corrections bound it at ~0.6 d
// there) — but DOMAIN-WIDE it grows to 1.352 d for the quarters and 1.348 d for the octant
// boundaries, worst at the −2000 edge, so the 1.5 d guard's margin there is ~3.5 h, not the ~2x
// an earlier revision of this comment claimed from the modern-era figure alone. Verified per
// consumer of the guard, since the two lean on OPPOSITE drift signs (_analysis/15 review
// record): the forward walks' pruning (NextPhaseAfter / NextOddBoundaryAfter) — independent
// first-boundary scan, 0 mismatches over 2 500 whole-domain probes; MostRecentNewMoon's
// drift-early gate below — independent backward elongation-wrap scan, 0 mismatches over 4 000
// whole-domain probes, worst 0.3 s. If the domain ever widens, re-run BOTH measurements before
// trusting this constant.
constexpr double kPhaseDriftGuardSec = 1.5 * 86400.0;

// Mean rate on the first step, then the local secant rate. Use the same
// refinement at every octant and for the new moons anchoring lunar days.
double RefinePhase(double seed, double target)
{
    double t = seed, last = seed, prev = 0;
    for (int i = 0; i < 12; ++i)
    {
        const double gap = std::remainder(ElongationAt(t) - target, 2 * kPi);
        double slope = 2 * kPi / kSynodicMonthSec;
        if (t != last && (gap - prev) / (t - last) > 0) slope = (gap - prev) / (t - last);
        const double step = gap / slope;
        prev = gap;
        last = t;
        t -= step;
        if (std::fabs(step) < .01) break;
    }
    return t;
}

double RefineNewMoon(double seed)
{
    return RefinePhase(seed, 0);
}

} // namespace

void MoonEclipticAt(double tSec, double& lonRad, double& latRad, double& distRatio)
{
    MoonPos(Centuries(tSec), lonRad, latRad, distRatio);
}

void MoonEquatorialAt(double tSec, double& raRad, double& decRad, double& distRatio)
{
    const auto f = HorizonFrame(tSec, 0);
    const auto m = MoonBeforeNutation(f.tt);
    distRatio = m.distAu * (kKmPerAu / kMoonMeanDistanceKm);
    e2q(m.lonRad + f.tilt.dpsi * kArcsecToRad, m.latRad, f.tilt.tobl * kDegToRad, raRad, decRad);
}

void SunEclipticAt(double tSec, double& lonRad, double& distAu)
{
    SunPos(Centuries(tSec), lonRad, distAu);
}

double MoonSemidiameterAt(double tSec)
{
    // Use the geometric reception range for both semidiameter and lunar parallax.
    // ~14.7-16.8 arcmin over the distance extremes.
    double lam, beta, ratio;
    MoonEclipticAt(tSec, lam, beta, ratio);
    return MoonSemidiameterFromKm(kMoonMeanDistanceKm * ratio);
}

double SunSemidiameterAt(double tSec)
{
    // Same definition with the IAU 2015 B3 nominal radius on the apparent (light-time-retarded)
    // distance SunEclipticAt returns. ~15.7-16.3 arcmin over the year. The rise/set condition
    // keeps its OWN fixed 16 arcmin — that is USNO's published definition, a convention, and it
    // deliberately does not track this instantaneous value.
    double lam, au;
    SunEclipticAt(tSec, lam, au);
    return asin(kSunRadiusKm / (kAstronomicalUnitKm * au));
}

double ElongationAt(double tSec)
{
    double moonLam, moonBeta, moonDist, sunLam, sunDist;
    Pair(tSec, moonLam, moonBeta, moonDist, sunLam, sunDist);
    return norm(moonLam - sunLam + 360 * Deg(), 360 * Deg());
}

double ElongationPreciseAt(double tSec)
{
    double moonLam, moonBeta, moonDist, sunLam, sunDist;
    Pair(tSec, moonLam, moonBeta, moonDist, sunLam, sunDist);
    const double ex = norm(moonLam - sunLam + 360 * Deg(), 360 * Deg());
    const double e = acos(cos(moonBeta) * cos(moonLam - sunLam));
    return ex > 180 * Deg() ? 360 * Deg() - e : e;
}

void PhaseInfoAt(double tSec, double& phaseFraction, double& illuminatedFraction)
{
    // Both scalars come from ONE ephemeris evaluation: the phase fraction is the elongation, the
    // illuminated fraction is the phase angle built from the same positions.
    double moonLam, moonBeta, moonRatio, sunLam, sunAu;
    Pair(tSec, moonLam, moonBeta, moonRatio, sunLam, sunAu);
    // phaseFraction is the elongation fraction (0 new, 0.25 first quarter, ...): a position in the
    // cycle, exact by definition.
    phaseFraction = norm(moonLam - sunLam + 360 * Deg(), 360 * Deg()) / (360 * Deg());
    illuminatedFraction = (1 + cos(PhaseAngleFrom(moonLam, moonBeta, moonRatio, sunLam, sunAu))) / 2;
}

int PhaseOctantAt(double tSec)
{
    // The octant convention (docs/conventions.md section 2, fixed here by choice like the lunar
    // day): eight half-open 45-degree sectors of elongation starting AT the quarter events —
    // 0 new, 1 waxing crescent, 2 first quarter, 3 waxing gibbous, 4 full, 5 waning gibbous,
    // 6 last quarter, 7 waning crescent. A quarter event of kind k begins octant 2k.
    const int oct = (int)floor(ElongationAt(tSec) / (45 * Deg()));
    // norm() keeps the elongation in [0, 360), but this division can still round an
    // ulp-below-360 value up across 8.0 (the G54 wrap class); an instant a hair before the new
    // moon is waning crescent.
    return oct > 7 ? 7 : oct;
}

double MoonAgeAt(double tSec)
{
    // The AGE: elapsed time since the actual preceding new moon — USNO's definition ("the Moon's
    // 'age' - the time counted from New Moon"). It used to live inside PhaseInfoAt as
    // phaseFraction x 29.53 mean days, a rescaled elongation that diverges from elapsed time by
    // 18.46 h across a single lunation and up to 22.64 h hourly over 2020-2030, because the Moon's
    // angular rate varies ~22 % (audit G13).
    //
    // It is a SEARCH, not a getter — ~4 us against ~0.7 us for the two instantaneous scalars — so
    // it is its own entry point, like every other search in this library, instead of being charged
    // to callers who did not ask for it (design note _analysis/08).
    return (tSec - MostRecentNewMoon(tSec)) / 86400.0;
}

double EarthshineAt(double tSec)
{
    // Illuminated fraction of the Earth's disc as seen from the Moon — the physical driver of
    // earthshine on the dark limb, and the exact complement of the Moon's illuminated fraction.
    // Earth's phase angle seen from the Moon is pi - i, so the fraction is (1 - cos i)/2.
    // (Was cos^2(e/2), the longitude-only mirror of the old illumination formula: up to 0.232 pp
    // off, audit G14. v1's misnamed "planetshine" display curve stays derivable as
    // pow(illuminatedFraction, 1.25).)
    return (1 - cos(PhaseAngleAt(tSec))) / 2;
}

double GmstAt(double tSec)
{
    return GlobalStellarTime(Centuries(tSec));
}

double LmstAt(double tSec, double lonRad)
{
    // Local mean sidereal time = GMST advanced by the observer's longitude, east-positive. The
    // transform layer already computes it; the only thing added here is the wrap, because
    // GlobalStellarTime returns [0, 86400) and adding a longitude walks straight out of it.
    // Restored 2026-09-03: v1 published this as mcGetLocalStellarTime and the v2 surface never
    // did, so removing v1 would have dropped a real capability rather than a deprecated one.
    return norm(LocalStellarTime(Centuries(tSec), lonRad), 86400.0);
}

void MoonHorizontalAt(double tSec, double lonRad, double latRad, double& altRad, double& azRad)
{
    double distRatio;
    MoonHorizontalGeometric(tSec, lonRad, latRad, altRad, azRad, distRatio);
    const double parallax = asin(6378.0 / (384400.0 * distRatio)) * cos(altRad);
    altRad -= parallax;   // same approximate topocentric correction as v1
}

void SunHorizontalAt(double tSec, double lonRad, double latRad, double& altRad, double& azRad)
{
    const auto f = HorizonFrame(tSec, lonRad);
    const auto s = SunBeforeNutation(f.tt);
    Horizontal(f, s.lonRad, s.latRad, latRad, altRad, &azRad);
}

double MoonBrightLimbAngleAt(double tSec, double lonRad, double latRad)
{
    // Zenith-referenced position angle of the Moon's bright limb: the direction from the Moon's
    // centre toward the Sun, measured at the Moon from the zenith direction, positive toward
    // increasing azimuth. Standard spherical position-angle formula (the horizontal-frame
    // analogue of Meeus ch. 48's equatorial bright-limb angle):
    //   chi = atan2( cos(altS) * sin(azS - azM),
    //                sin(altS) * cos(altM) - cos(altS) * sin(altM) * cos(azS - azM) )
    // Full quadrant, range (-pi, pi]. Uses geometric (pre-parallax) altitudes for both bodies.
    double altM, azM, altS, azS;
    const auto f = HorizonFrame(tSec, lonRad);
    const auto m = MoonBeforeNutation(f.tt);
    const auto s = SunBeforeNutation(f.tt);
    Horizontal(f, m.lonRad, m.latRad, latRad, altM, &azM);
    Horizontal(f, s.lonRad, s.latRad, latRad, altS, &azS);
    const double dAz = azS - azM;
    return atan2(cos(altS) * sin(dAz), sin(altS) * cos(altM) - cos(altS) * sin(altM) * cos(dAz));
}

namespace
{

// ---- Sign probe skip and safeguarded secant refinement ----
//
// THE SKIP. sin(limb height) cannot travel faster than 0.2625·cos φ + 0.008 per hour — the
// 0.2625 rad/h is the sidereal hour-angle rate (2π/86164 s × 3600), cos φ its projection, and the
// slack covers the declination rate (≤ 0.0049 rad/h for the Moon), the limb terms' drift and the
// A/B margin. MEASURED, not only derived: the max 1-hour travel of sin(limb height) over four
// years of 5-minute windows at 7 latitudes stays 3–11 % inside this envelope (scratch
// rate_bound.cpp, recorded in the note). While |sin h| exceeds k times the per-step travel bound,
// h provably cannot reach zero within k steps — so those probes carry no information and are
// skipped with their sign proven, not guessed. Events always sit where |sin h| is small, and
// there the scan keeps full step resolution: double-event handling is untouched, and a crossing
// detected after a skip is impossible by the same bound, so refinement brackets stay exactly one
// step wide.
double SinRatePerHour(double latRad)
{
    return 0.2625 * std::fabs(std::cos(latRad)) + 0.008;
}

// Bracketed secant with midpoint safeguard. Stop at a tenth of a millisecond
// or a smaller correction at the local slope. Always retain a sign bracket.
template <typename AltitudeAt>
double RefineCrossing(double a, double fa, double b, double fb, AltitudeAt altitudeAt)
{
    double prev = a, fp = fa, last = b, fl = fb;
    for (int it = 0; it < 48 && (b - a) > .0001; ++it)
    {
        double m = fl != fp ? last - fl * (last - prev) / (fl - fp) : (a + b) / 2;
        if (it >= 2 && it < 12 && m >= a && m <= b && std::fabs(m - last) < .0001)
            return m;
        if (!(m > a && m < b) || it >= 12) m = (a + b) / 2;
        const double fm = altitudeAt(m);
        if (fm == 0) return m;
        if (fa * fm < 0) { b = m; fb = fm; }
        else { a = m; fa = fm; }
        prev = last;
        fp = fl;
        last = m;
        fl = fm;
    }
    const double x = (fb != fa) ? a - fa * (b - a) / (fb - fa) : (a + b) / 2;
    return (x >= a && x <= b) ? x : (a + b) / 2;
}

// Scan the explicit window with a latitude-dependent step.
template <typename AltitudeAt>
void RiseSetScan(double windowStart, double latRad, double stepHi, double stepMid, double coarseLat,
                 double midLat, AltitudeAt altitudeAt, double& rise, double& set)
{
    double step;
    if (std::fabs(latRad) > coarseLat)
        step = stepHi;
    else if (std::fabs(latRad) > midLat)
        step = stepMid;
    else
        step = 3 * 3600;

    rise = std::nan("");
    set = std::nan("");

    auto altAtWindow = [&](double t) { return altitudeAt(windowStart + t); };
    const double sRatePerStep = SinRatePerHour(latRad) * (step / 3600.0);
    double prevAlt = std::nan("");
    double prevT = std::nan("");
    double t = 0;
    while (t < 86400 + step / 2)
    {
        const double alt = altAtWindow(t);

        if (!std::isnan(prevAlt) && (prevAlt * alt < 0))
        {
            double& target = prevAlt < 0 ? rise : set;
            target = windowStart + RefineCrossing(prevT, prevAlt, t, alt, altAtWindow);
            if (!std::isnan(rise) && !std::isnan(set)) break;
        }
        prevAlt = alt;
        prevT = t;
        const int skip = (int)(std::fabs(std::sin(alt)) / sRatePerStep);
        double next = t + step * (skip > 1 ? skip : 1);
        if (next > 86400.0 && t < 86400.0) next = 86400.0;   // never skip past the final probe
        t = next;
    }
}

} // namespace

void MoonRiseSetInWindow(double windowStart, double lonRad, double latRad, double& rise, double& set)
{
    auto altAt = [&](double t) { return MoonLimbHeightAt(t, lonRad, latRad); };
    RiseSetScan(windowStart, latRad, 900, 3600, DMS(62), DMS(58), altAt, rise, set);
}

void SunRiseSetInWindow(double windowStart, double lonRad, double latRad, double& rise, double& set)
{
    auto altAt = [&](double t) { return SunLimbHeightAt(t, lonRad, latRad); };
    RiseSetScan(windowStart, latRad, 900, 3600, DMS(66), DMS(63), altAt, rise, set);
}

double MoonNextRise(double fromSec, double lonRad, double latRad)
{
    // v1's GetMoonNextRise scan: forward from `fromSec` over ~24h + 2 steps, first -/+ crossing.
    double step;
    if (std::fabs(latRad) > DMS(62))
        step = 900;
    else if (std::fabs(latRad) > DMS(58))
        step = 3600;
    else
        step = 3 * 3600;

    auto altAt = [&](double t) { return MoonLimbHeightAt(fromSec + t, lonRad, latRad); };

    // Share the probe skip and refinement with RiseSetScan.
    const double sRatePerStep = SinRatePerHour(latRad) * (step / 3600.0);
    double prevAlt = std::nan("");
    double prevT = std::nan("");
    double t = 0;
    while (t < kNextRiseHorizonSeconds)   // G23: flat 30 h, not 24 h + 2 latitude-steps
    {
        const double alt = altAt(t);
        if (!std::isnan(prevAlt) && (prevAlt * alt < 0) && prevAlt < 0)
            return fromSec + RefineCrossing(prevT, prevAlt, t, alt, altAt);
        prevAlt = alt;
        prevT = t;
        const int skip = (int)(std::fabs(std::sin(alt)) / sRatePerStep);
        t += step * (skip > 1 ? skip : 1);
    }
    return std::nan("");
}

double MostRecentNewMoon(double tSec)
{
    // Index the lunation, then refine — instead of the damped backward walk this replaced
    // (2026-09-03, _analysis/12; the walk itself replaced the step-size-exit solver, D14/G27).
    // floor() names the mean lunation at/before tSec; its true event is within the drift guard of
    // the grid point, so at most one neighbouring lunation needs checking on either side.
    const double k = std::floor((tSec - kFirstNewMoonSec) / kSynodicMonthSec);
    const double grid = kFirstNewMoonSec + k * kSynodicMonthSec;
    const double t = RefineNewMoon(grid);
    if (t > tSec) return RefineNewMoon(grid - kSynodicMonthSec);   // drift-late: event after tSec
    if (grid + kSynodicMonthSec - tSec < kPhaseDriftGuardSec)
    {
        // Drift-early: the NEXT lunation's true event may already precede tSec.
        const double next = RefineNewMoon(grid + kSynodicMonthSec);
        if (next <= tSec) return next;
    }
    return t;
}

void NextPhaseAfter(double fromSec, double& when, int& kind)
{
    // Clean stateless seed (no v1 D7 skip): start two mean-grid quarter slots BEFORE `fromSec`
    // (true events drift up to ~0.1 slot around the mean grid, so ceil() alone can land past a
    // still-upcoming event) and walk forward; the first converged event after `fromSec` is the
    // answer. Refine each seed with the same secant as the lunar-day anchor.
    const double q = kSynodicMonthSec / 4;
    long long slot = (long long)std::ceil((fromSec - kFirstNewMoonSec) / q) - 2;
    // Seed pruning (2026-09-03, _analysis/12): slot s0-2's true event lies a full half-month below
    // `fromSec` and can never be the answer, and s0-1's can exceed `fromSec` only inside the drift
    // guard. Only try it when close enough to the grid point.
    slot += (fromSec - (kFirstNewMoonSec + (double)(slot + 1) * q) < kPhaseDriftGuardSec) ? 1 : 2;
    for (int guard = 0; guard < 16; ++guard, ++slot)
    {
        double current = kFirstNewMoonSec + (double)slot * q;
        const int targetKind = (int)(((slot % 4) + 4) % 4);
        current = RefinePhase(current, targetKind * 90 * Deg());
        if (current > fromSec)
        {
            when = current;
            kind = targetKind;
            return;
        }
    }
    when = std::nan("");   // unreachable for supported inputs; never silently loop
    kind = -1;
}

namespace
{

// Odd octant boundaries (elongation 45 + 90*j degrees) by exactly NextPhaseAfter's method on the
// half-slot-offset mean grid: the same two-slots-back seeding, the same drift-guard pruning, the
// same secant refinement and caps.
void NextOddBoundaryAfter(double fromSec, double& when, int& octant)
{
    const double q = kSynodicMonthSec / 4;
    const double anchor = kFirstNewMoonSec + q / 2;   // mean instant of the first 45 deg boundary
    long long slot = (long long)std::ceil((fromSec - anchor) / q) - 2;
    slot += (fromSec - (anchor + (double)(slot + 1) * q) < kPhaseDriftGuardSec) ? 1 : 2;
    for (int guard = 0; guard < 16; ++guard, ++slot)
    {
        double current = anchor + (double)slot * q;
        const int j = (int)(((slot % 4) + 4) % 4);
        current = RefinePhase(current, (45 + 90 * j) * Deg());
        if (current > fromSec)
        {
            when = current;
            octant = 2 * j + 1;
            return;
        }
    }
    when = std::nan("");   // unreachable for supported inputs; never silently loop
    octant = -1;
}

} // namespace

void NextOctantAfter(double fromSec, double& when, int& octant)
{
    // The earlier of the next quarter event — an even octant boundary, the SAME instant
    // NextPhaseAfter returns, bit-identically, which is what anchors the octant convention to the
    // USNO-verified phase machinery — and the next odd boundary. The two candidates are >= ~3 d
    // apart (45 degrees at the fastest elongation rate), so "earlier" is never ambiguous.
    // If either sub-solver hits its unreachable-for-supported-inputs NaN path, fail LOUDLY like
    // NextPhaseAfter does (NaN when, -1 octant) rather than substitute the other family's
    // boundary — a plausible-looking wrong answer is worse than a visible failure.
    double whenQuarter;
    int kindQuarter;
    NextPhaseAfter(fromSec, whenQuarter, kindQuarter);
    double whenOdd;
    int octantOdd;
    NextOddBoundaryAfter(fromSec, whenOdd, octantOdd);
    if (std::isnan(whenQuarter) || std::isnan(whenOdd))
    {
        when = std::nan("");
        octant = -1;
        return;
    }
    if (whenQuarter < whenOdd)
    {
        when = whenQuarter;
        octant = 2 * kindQuarter;
        return;
    }
    when = whenOdd;
    octant = octantOdd;
}

double NextZodiacIngress(double fromSec, double& boundaryRad)
{
    // v1's bisection, verbatim expressions, minus the object plumbing.
    double lam, beta, dist;
    MoonPos(Centuries(fromSec), lam, beta, dist);

    double zodiacDegree = lam * 180 / kPi;
    int resultDegree = (int)zodiacDegree - (int)zodiacDegree % 30 + 30;
    if (resultDegree == 360) resultDegree = 0;

    // Bracketed secant (2026-09-03, _analysis/12; supersedes the G26 bisection, which itself
    // tightened a 60 s bracket to 5 s). The Moon's longitude never retrogrades — measured rate
    // 11.76-15.39 deg/day, always positive — so the signed gap to the boundary is monotone in t
    // and a bracket, once found, only narrows. The secant slope through the last two evaluations
    // is the local rate; a degenerate slope falls back to the mean rate, and a step that leaves
    // the bracket is replaced by its midpoint, so worst-case convergence is bisection's.
    // Measured (A/B, 2 000 ingresses): 17.0 -> 4.0 evaluations, residual max 0.000403 deg ->
    // 0.000001 deg — cheaper AND ~400x tighter, because the final sub-second step is applied as a
    // linear polish instead of being thrown away as bracket slop.
    auto gapDeg = [&](double lamDeg) {
        return resultDegree == 0 ? (lamDeg >= 180 ? lamDeg - 360 : lamDeg) : lamDeg - resultDegree;
    };
    double a = 0, b = 3.5 * 24 * 3600;   // gap(a) < 0 by construction; the one ingress lies inside
    double tPrev = 0, dPrev = gapDeg(zodiacDegree);
    double t = -dPrev * kSynodicMonthSec / 360.0;   // first step at the mean lunar rate
    for (int i = 0; i < 30; ++i)
    {
        if (!(t > a && t < b)) t = (a + b) / 2.0;   // safeguard: never leave the bracket
        MoonPos(Centuries(fromSec + t), lam, beta, dist);
        zodiacDegree = lam * 180 / kPi;
        const double d = gapDeg(zodiacDegree);
        if (d < 0) a = t; else b = t;
        double rate = (t != tPrev) ? (d - dPrev) / (t - tPrev) : 0.0;
        if (!(rate > 1e-9)) rate = 360.0 / kSynodicMonthSec;
        const double step = -d / rate;
        tPrev = t;
        dPrev = d;
        t += step;
        if (std::fabs(step) < .01) break;
    }
    boundaryRad = resultDegree * Deg();
    if (!(t > 0)) t = (a + b) / 2.0;
    return fromSec + t;
}

double NextMoonLongitudeAfter(double fromSec, double targetLonRad)
{
    // Next instant the Moon's apparent ecliptic longitude of date reaches the target (design:
    // _analysis/15 section 4). The tropical ingress above is the k*30-degree special case and
    // keeps its own solver; a sidereal boundary is this function with the caller's ayanamsa
    // added — the ayanamsa model is deliberately not the engine's.
    //
    // The longitude never retrogrades — measured rate 11.76-15.39 deg/day, the same envelope the
    // ingress solver cites — so the crossing is single inside a rate-bounded bracket and the same
    // safeguarded-secant family applies. The unwrap resolves whole turns against the mid-rate
    // line, unambiguous while the true advance stays within 180 degrees of it; the rate bounds
    // cap the deviation at ~62 degrees over the widest (full-revolution) bracket.
    double lam, beta, dist;
    MoonPos(Centuries(fromSec), lam, beta, dist);
    const double lam0Deg = lam * 180 / kPi;
    const double targetDeg = norm(targetLonRad, 2 * kPi) * 180 / kPi;
    // Folds below use norm(), never a bare floor-fold: norm is clamped both ends (the G54 wrap
    // class), and the one function whose correctness argument rests on a fold's range must not
    // carry the un-hardened form. (norm's clamp-to-zero output is exactly what the strict-next
    // rule wants folded to a full revolution.)
    double r0 = norm(targetDeg - lam0Deg, 360.0);
    if (r0 == 0.0) r0 = 360.0;   // "next" is strict: at the crossing, answer one revolution out

    // Rate envelope of the Moon's ecliptic longitude, degrees/day. Measured 2026-09-02 hourly
    // over 2020-2040 as 11.76-15.39 (the ingress solver's provenance), and re-measured across
    // the WHOLE domain 2026-09-07 at 1 h differences: 11.758-15.402, extremes near the -2000
    // edge (_analysis/15 review record). The constants below keep the modern-era values the
    // bracket margins were derived with; the domain-wide excess (0.002 low / 0.012 high) is
    // absorbed with room to spare — the bracket's +0.5 d slack covers a rateMin shortfall ~100x
    // this size, and a fast first step only undershoots less.
    const double daySec = 86400.0;
    const double rateMin = 11.76 / daySec;   // deg per second
    const double rateMax = 15.39 / daySec;
    const double rateMid = (rateMin + rateMax) / 2;
    auto gapDeg = [&](double t) {   // unwrapped advance since fromSec, minus r0: the signed gap
        double l, b2, d2;
        MoonPos(Centuries(fromSec + t), l, b2, d2);
        double adv = norm(l * 180 / kPi - lam0Deg, 360.0);
        adv += 360.0 * std::floor((rateMid * t - adv) / 360.0 + 0.5);
        return adv - r0;
    };

    double a = 0.0;                            // gap(a) = -r0 < 0 by construction
    double b = r0 / rateMin + 0.5 * daySec;    // past the crossing by the rate bound
    double db = gapDeg(b);
    for (int i = 0; i < 4 && !(db > 0); ++i)
    {
        b += 2 * daySec;   // defensive: only a rate-envelope violation reaches here
        db = gapDeg(b);
    }
    if (!(db > 0)) return std::nan("");   // envelope broken twice over; never answer wrongly

    double tPrev = 0.0, dPrev = -r0;
    double t = r0 / rateMax;   // first step at the fast bound: never overshoots the crossing
    for (int i = 0; i < 30; ++i)
    {
        if (!(t > a && t < b)) t = (a + b) / 2.0;   // safeguard: never leave the bracket
        const double d = gapDeg(t);
        if (d < 0) a = t; else b = t;
        double rate = (t != tPrev) ? (d - dPrev) / (t - tPrev) : 0.0;
        if (!(rate > 1e-9)) rate = rateMid;
        const double step = -d / rate;
        tPrev = t;
        dPrev = d;
        t += step;
        if (std::fabs(step) < .01) break;
    }
    if (!(t > 0)) t = (a + b) / 2.0;
    return fromSec + t;
}

int LunarDayNumber(double tSec, double lonRad, double latRad)
{
    // v1's GetRiseCount: 1 + moonrises since the most recent new moon (hourly scan).
    const double start = MostRecentNewMoon(tSec);
    int count = 1;
    // The same upper-limb definition as the rise/set scans: "a moonrise" must mean one thing.
    auto altAt = [&](double t) { return MoonLimbHeightAt(t, lonRad, latRad); };
    bool prevNeg = altAt(start) < 0;
    // The hourly grid IS the counting convention (which marginal rise/set pairs exist is defined
    // by it), so the grid is untouched — but a sample's SIGN is provable without evaluating it
    // whenever the previous sample was far from the horizon (the sin-rate bound above), and only
    // the sign enters the count. The skip elides exactly those samples: the count is bit-identical
    // by construction, and was verified so over 1 440 walks at 9 latitudes (_analysis/12 §4).
    // Grid accumulation kept to mirror v1 exactly (fractional start; the old A9 note).
    const double sRate = SinRatePerHour(latRad);
    double t = start + 3600;
    while (t < tSec)
    {
        const double alt = altAt(t);
        if (alt > 0 && prevNeg) ++count;
        prevNeg = alt < 0;
        const int skip = (int)(std::fabs(std::sin(alt)) / sRate);
        t += 3600.0 * (skip > 1 ? skip : 1);
    }
    if (prevNeg && altAt(tSec) > 0) ++count;
    return count;
}

double NextLunarDayStart(double fromSec, double lonRad, double latRad)
{
    // The earlier of the next new moon at/after `fromSec` and the next moonrise. The new-moon
    // half indexes the mean-lunation grid directly (2026-09-03, _analysis/12; it replaced probing
    // MostRecentNewMoon forward a month at a time — each probe a full solver run, up to three per
    // call). floor() names the lunation containing `fromSec`; its own event answers only inside
    // the drift guard (drift-late), the next lunation is the normal case, and one more covers
    // drift-early.
    //
    // THE SEARCH MUST STAY INSIDE THE SUPPORTED DOMAIN. Found 2026-09-03 while porting v1's
    // domain-edge regression test onto this surface: without these guards, a query within about
    // half a day of the top of the domain evaluated the ephemeris PAST it and returned an instant
    // ~2 114 s beyond `kMaxSupportedTimeSeconds` — an unsupported extrapolation handed out as if
    // it were in contract. Measured at the pre-fix commit (_analysis/13): that overshoot came
    // through the RISE branch below — the next moonrise past the top. The new-moon half is
    // guarded symmetrically, though at the current domain top its own overshoot band is
    // unreachable (the nearest true new moon past the top lies 19.2 d out), which is why its
    // TimeSupported(candidate) side never fires under coverage. v1 was immune only because its
    // probes went through SetTime, which rejected the out-of-domain time; this core function had
    // no equivalent guard and no test, so the defect survived the v2 surface being written.
    // The rule: never evaluate the ephemeris outside the supported domain, and never return an
    // instant outside it — NaN is the documented "no such event" answer a caller already handles.
    double newMoon = std::nan("");
    const double kLun = std::floor((fromSec - kFirstNewMoonSec) / kSynodicMonthSec);
    const double grid0 = kFirstNewMoonSec + kLun * kSynodicMonthSec;
    const int iFirst = (fromSec - grid0 < kPhaseDriftGuardSec) ? 0 : 1;
    for (int i = iFirst; i <= 2; ++i)
    {
        const double grid = grid0 + i * kSynodicMonthSec;
        if (!TimeSupported(grid)) break;
        const double candidate = RefineNewMoon(grid);
        if (candidate >= fromSec)
        {
            if (TimeSupported(candidate)) newMoon = candidate;
            break;
        }
    }

    // Same rule for the rise branch: MoonNextRise scans a flat 30 h forward, so within 30 h of the
    // top of the domain it can land outside it. A boundary we cannot stand behind is not a
    // boundary — report "no such event" rather than an extrapolated time.
    double nextRise = MoonNextRise(fromSec, lonRad, latRad);
    if (!TimeSupported(nextRise)) nextRise = std::nan("");

    if (newMoon < nextRise) return newMoon;
    return nextRise;   // NaN propagates when no event is found (documented semantics)
}

} // namespace mdc::core
