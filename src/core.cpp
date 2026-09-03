#include "core.h"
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

// Same expressions as v1's horizontal path (RequireStellarTimeLocal + q2h + Moon parallax),
// pre-parallax altitude exposed for the bright-limb computation.
void MoonHorizontalGeometric(double tSec, double lonRad, double latRad, double& altRad, double& azRad,
                             double& distRatio)
{
    double lam, beta, ra, dec;
    MoonPos(Centuries(tSec), lam, beta, distRatio);
    e2q(lam, beta, EclipticInclination(Centuries(tSec)), ra, dec);
    const double stellarLocal = LocalStellarTime(Centuries(tSec), lonRad);
    const double tau = norm(stellarLocal / 86400 * 360 * Deg() - ra, 360 * Deg());
    q2h(tau, dec, latRad, azRad, altRad);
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

double PhaseAngleAt(double tSec)
{
    double moonLam, moonBeta, moonRatio, sunLam, sunAu;
    MoonPos(Centuries(tSec), moonLam, moonBeta, moonRatio);
    SunPos(Centuries(tSec), sunLam, sunAu);
    return PhaseAngleFrom(moonLam, moonBeta, moonRatio, sunLam, sunAu);
}

double SunLimbHeightAt(double tSec, double lonRad, double latRad)
{
    double alt, az;
    SunHorizontalAt(tSec, lonRad, latRad, alt, az);
    return alt + DMS(0, kHorizonRefractionArcmin + kSolarSemidiameterArcmin);
}

double MoonLimbHeightAt(double tSec, double lonRad, double latRad)
{
    double alt, az, distRatio;
    MoonHorizontalGeometric(tSec, lonRad, latRad, alt, az, distRatio);
    const double distKm = kMoonMeanDistanceKm * distRatio;
    alt -= asin(6378.0 / distKm) * cos(alt);   // topocentric, identical to MoonHorizontalAt
    return alt + DMS(0, kHorizonRefractionArcmin) + asin(kMoonRadiusKm / distKm);
}

} // namespace

void MoonEclipticAt(double tSec, double& lonRad, double& latRad, double& distRatio)
{
    MoonPos(Centuries(tSec), lonRad, latRad, distRatio);
}

void MoonEquatorialAt(double tSec, double& raRad, double& decRad, double& distRatio)
{
    double lam, beta;
    MoonPos(Centuries(tSec), lam, beta, distRatio);
    e2q(lam, beta, EclipticInclination(Centuries(tSec)), raRad, decRad);
}

void SunEclipticAt(double tSec, double& lonRad, double& distAu)
{
    SunPos(Centuries(tSec), lonRad, distAu);
}

double ElongationAt(double tSec)
{
    double moonLam, moonBeta, moonDist, sunLam, sunDist;
    MoonPos(Centuries(tSec), moonLam, moonBeta, moonDist);
    SunPos(Centuries(tSec), sunLam, sunDist);
    return norm(moonLam - sunLam + 360 * Deg(), 360 * Deg());
}

double ElongationPreciseAt(double tSec)
{
    double moonLam, moonBeta, moonDist, sunLam, sunDist;
    MoonPos(Centuries(tSec), moonLam, moonBeta, moonDist);
    SunPos(Centuries(tSec), sunLam, sunDist);
    const double ex = norm(moonLam - sunLam + 360 * Deg(), 360 * Deg());
    const double e = acos(cos(moonBeta) * cos(moonLam - sunLam));
    return ex > 180 * Deg() ? 360 * Deg() - e : e;
}

void PhaseInfoAt(double tSec, double& phaseFraction, double& illuminatedFraction)
{
    // Both scalars come from ONE ephemeris evaluation: the phase fraction is the elongation, the
    // illuminated fraction is the phase angle built from the same positions.
    double moonLam, moonBeta, moonRatio, sunLam, sunAu;
    MoonPos(Centuries(tSec), moonLam, moonBeta, moonRatio);
    SunPos(Centuries(tSec), sunLam, sunAu);
    // phaseFraction is the elongation fraction (0 new, 0.25 first quarter, ...): a position in the
    // cycle, exact by definition.
    phaseFraction = norm(moonLam - sunLam + 360 * Deg(), 360 * Deg()) / (360 * Deg());
    illuminatedFraction = (1 + cos(PhaseAngleFrom(moonLam, moonBeta, moonRatio, sunLam, sunAu))) / 2;
}

double MoonAgeAt(double tSec)
{
    // The AGE: elapsed time since the actual preceding new moon — USNO's definition ("the Moon's
    // 'age' - the time counted from New Moon"). It used to live inside PhaseInfoAt as
    // phaseFraction x 29.53 mean days, a rescaled elongation that diverges from elapsed time by
    // 18.46 h across a single lunation and up to 22.64 h hourly over 2020-2030, because the Moon's
    // angular rate varies ~22 % (audit G13).
    //
    // It is a SEARCH, not a getter — ~10 us against ~0.7 us for the two instantaneous scalars — so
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
    double lam, dist, ra, dec;
    SunPos(Centuries(tSec), lam, dist);
    e2q(lam, 0, EclipticInclination(Centuries(tSec)), ra, dec);
    const double stellarLocal = LocalStellarTime(Centuries(tSec), lonRad);
    const double tau = norm(stellarLocal / 86400 * 360 * Deg() - ra, 360 * Deg());
    q2h(tau, dec, latRad, azRad, altRad);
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
    double altM, azM, distRatio, altS, azS;
    MoonHorizontalGeometric(tSec, lonRad, latRad, altM, azM, distRatio);
    SunHorizontalAt(tSec, lonRad, latRad, altS, azS);
    const double dAz = azS - azM;
    return atan2(cos(altS) * sin(dAz), sin(altS) * cos(altM) - cos(altS) * sin(altM) * cos(dAz));
}

namespace
{

// Shared rise/set scan over [windowStart, windowStart + 86400): the v1 algorithm (coarse
// latitude-dependent step + 15 s bisection on sign changes) with an explicit window instead of
// v1's timezone-derived noon-anchored midnight.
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

    double prevAlt = std::nan("");
    for (int i = 0;; ++i)
    {
        const double t = i * step;
        if (!(t < 86400 + step / 2)) break;
        const double alt = altitudeAt(windowStart + t);

        if (!std::isnan(prevAlt) && (prevAlt * alt < 0))
        {
            double& target = prevAlt < 0 ? rise : set;
            double prevAlt2 = prevAlt;
            double a = t - step;
            double b = t;
            while (b - a > 15)
            {
                const double alt2 = altitudeAt(windowStart + (a + b) / 2);
                if (prevAlt2 * alt2 < 0)
                {
                    b = (a + b) / 2;
                }
                else
                {
                    a = (a + b) / 2;
                    prevAlt2 = alt2;
                }
            }
            target = windowStart + (a + b) / 2;
            if (!std::isnan(rise) && !std::isnan(set)) break;
        }
        prevAlt = alt;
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

    auto altAt = [&](double t) { return MoonLimbHeightAt(t, lonRad, latRad); };

    double prevAlt = std::nan("");
    for (int i = 0;; ++i)
    {
        const double t = i * step;
        if (!(t < kNextRiseHorizonSeconds)) break;   // G23: flat 30 h, not 24 h + 2 latitude-steps
        const double alt = altAt(fromSec + t);
        if (!std::isnan(prevAlt) && (prevAlt * alt < 0) && prevAlt < 0)
        {
            double prevAlt2 = prevAlt;
            double a = t - step;
            double b = t;
            while (b - a > 15)
            {
                const double alt2 = altAt(fromSec + (a + b) / 2);
                if (prevAlt2 * alt2 < 0)
                {
                    b = (a + b) / 2;
                }
                else
                {
                    a = (a + b) / 2;
                    prevAlt2 = alt2;
                }
            }
            return fromSec + (a + b) / 2;
        }
        prevAlt = alt;
    }
    return std::nan("");
}

double MostRecentNewMoon(double tSec)
{
    // Damped backward solver. D14/G27: it used to exit on STEP size (<60 s) and so stopped ~50 s
    // short of its own root, with no iteration cap (audit G53). It now exits on the RESIDUAL —
    // the elongation itself — and is bounded. Kept in step with v1's copy in mcobject.cpp.
    double t = tSec;
    double correction = 100000;
    for (int i = 0; i < 60 && std::fabs(correction) > 0.05; ++i)
    {
        const double e = ElongationAt(t);
        const double residual = e > 180 * Deg() ? e - 360 * Deg() : e;   // signed, [-180,180)
        if (std::fabs(residual) < sec(0.1)) break;
        correction = (-e / (360 * Deg()) * 100 / 180) * kSynodicMonthSec;
        t += correction;
    }
    return t;
}

void NextPhaseAfter(double fromSec, double& when, int& kind)
{
    // Clean stateless seed (no v1 D7 skip): start two mean-grid quarter slots BEFORE `fromSec`
    // (true events drift up to ~0.1 slot around the mean grid, so ceil() alone can land past a
    // still-upcoming event) and walk forward; the first converged event after `fromSec` is the
    // answer. Newton refinement identical to v1's (mean elongation rate, 60 s step tolerance).
    const double q = kSynodicMonthSec / 4;
    long long slot = (long long)std::ceil((fromSec - kFirstNewMoonSec) / q) - 2;
    // Bounded (audit G53): the walk advances a quarter month per slot from at most two slots
    // before `fromSec`, so a handful of iterations always suffices; the cap only exists so that a
    // pathological input can never spin forever. The public surface restricts `fromSec` to the
    // supported domain, which also keeps the cast above inside long long.
    for (int guard = 0; guard < 16; ++guard, ++slot)
    {
        double current = kFirstNewMoonSec + (double)slot * q;
        const int targetKind = (int)(((slot % 4) + 4) % 4);
        for (int i = 0; i < 10; ++i)
        {
            const double e = ElongationAt(current);
            double correction = (targetKind * 90 * Deg() - e) / (360 * Deg()) * kSynodicMonthSec;
            if (correction < -kSynodicMonthSec / 2) correction += kSynodicMonthSec;
            current += correction;
            if (std::fabs(correction) < 60) break;
        }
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

double NextZodiacIngress(double fromSec, double& boundaryRad)
{
    // v1's bisection, verbatim expressions, minus the object plumbing.
    double lam, beta, dist;
    MoonPos(Centuries(fromSec), lam, beta, dist);

    double zodiacDegree = lam * 180 / kPi;
    int resultDegree = (int)zodiacDegree - (int)zodiacDegree % 30 + 30;
    if (resultDegree == 360) resultDegree = 0;

    // Bracket tolerance (audit G26). This was 60 s, which measured max 36.91 s / 0.006354° of
    // residual over 643 ingresses — inside the bound the row derived, but needlessly loose: each
    // extra bisection step is one MoonPos evaluation and halves the bound. 5 s costs about four
    // more evaluations. The Moon's longitude is monotonically increasing (no retrograde), so the
    // bisection stays valid at any tolerance.
    double a = 0;
    double b = 3.5 * 24 * 3600;
    while (b - a > 5)
    {
        const double mid = (a + b) / 2.0;
        MoonPos(Centuries(fromSec + mid), lam, beta, dist);
        zodiacDegree = lam * 180 / kPi;
        if (resultDegree == 0 ? (zodiacDegree - 180 < 0) : (zodiacDegree > resultDegree))
            b = mid;
        else
            a = mid;
    }
    boundaryRad = resultDegree * Deg();
    // The midpoint of the FINAL bracket. The previous code returned the last *probe*, which is the
    // midpoint of the previous, twice-as-wide bracket — it discarded one bisection step's worth of
    // accuracy for free.
    return fromSec + (a + b) / 2.0;
}

int LunarDayNumber(double tSec, double lonRad, double latRad)
{
    // v1's GetRiseCount: 1 + moonrises since the most recent new moon (hourly scan).
    const double start = MostRecentNewMoon(tSec);
    int count = 1;
    // The same upper-limb definition as the rise/set scans: "a moonrise" must mean one thing.
    auto altAt = [&](double t) { return MoonLimbHeightAt(t, lonRad, latRad); };
    bool prevNeg = altAt(start) < 0;
    // accumulation kept to mirror v1 exactly (fractional start; see the A9 note in mcobject.cpp)
    for (double t = start + 3600; t < tSec; t += 3600.)
    {
        const double alt = altAt(t);
        if (alt > 0 && prevNeg) ++count;
        prevNeg = alt < 0;
    }
    if (prevNeg && altAt(tSec) > 0) ++count;
    return count;
}

double NextLunarDayStart(double fromSec, double lonRad, double latRad)
{
    // The earlier of the next new moon at/after `fromSec` and the next moonrise.
    // Probe forward a synodic month at a time until the "most recent" new moon lands at/after
    // `fromSec`. Bounded (audit G30/G53): the probe step is slightly shorter than the longest real
    // synodic month (29.83 d), so this needs at most three passes; the cap is a backstop only.
    //
    // THE PROBE MUST STAY INSIDE THE SUPPORTED DOMAIN. Found 2026-09-03 while porting v1's
    // domain-edge regression test onto this surface: without the check below, a query within about
    // half a day of the top of the domain probes the ephemeris PAST it and returns a new moon
    // ~2 114 s beyond `kMaxSupportedTimeSeconds` — a value computed by unsupported extrapolation,
    // handed out as if it were in contract. v1 was immune only because its probe went through
    // SetTime, which rejected the out-of-domain time; this core function had no equivalent guard
    // and no test, so the defect survived the v2 surface being written.
    // NaN is the documented "no such event" answer and is what a caller already handles.
    double newMoon = std::nan("");
    for (int i = 0; i < 8; ++i)
    {
        const double probe = fromSec + i * kSynodicMonthSec;
        if (!TimeSupported(probe)) break;
        const double candidate = MostRecentNewMoon(probe);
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
