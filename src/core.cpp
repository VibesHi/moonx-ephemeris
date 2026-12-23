#include "core.h"
#include "math/deltat.h"
#include "math/frames.h"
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
constexpr double kSynodicMonthSec = 29.53058812 * 86400.0;   // mean period in engine seconds
constexpr double kFirstNewMoonSec = 454416.0;                // near the 2000-01-06 new moon, engine seconds
constexpr double kPi = 3.14159265358979323846;
constexpr double kWgs84RadiusKm = 6378.137;
constexpr double kWgs84Flattening = 1 / 298.257223563;
constexpr double kWgs84E2 = kWgs84Flattening * (2 - kWgs84Flattening);

double Centuries(double tSec)
{
    return tSec / kSecondsPerCentury;
}

// Horizontal adds nutation to longitude on the mean axes of date, then uses
// true obliquity and GAST. Keep the public mean sidereal clock independent.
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

void Horizontal(const SkyFrame& frame, double lam, double beta, double lat, double& alt, double* az,
                double distanceKm = 0)
{
    const double l = lam + frame.tilt.dpsi * kArcsecToRad, eps = frame.tilt.tobl * kDegToRad;
    const double x = cos(l) * cos(beta), y = sin(l) * cos(beta), z = sin(beta);
    const double a = y * cos(eps) - z * sin(eps), b = y * sin(eps) + z * cos(eps);
    double meridian = x * cos(frame.local) + a * sin(frame.local);
    double pole = b;
    const double c = cos(lat), s = sin(lat);
    if (distanceKm > 0)
    {
        // Subtract the sea-level WGS84 station in the meridian plane, in units
        // of the body's range. Geodetic latitude sets the local vertical.
        const double n = kWgs84RadiusKm / (distanceKm * sqrt(1 - kWgs84E2 * s * s));
        meridian -= n * c;
        pole -= n * (1 - kWgs84E2) * s;
    }
    const double up = meridian * c + pole * s;
    if (az)
    {
        const double east = a * cos(frame.local) - x * sin(frame.local);
        const double north = pole * c - meridian * s;
        *az = norm(atan2(east, north), 2*kPi);
        if (distanceKm > 0)
        {
            alt = atan2(up, sqrt(east * east + north * north));
            return;
        }
    }
    alt = asin(std::fmax(-1., std::fmin(1., up)));
}

// Rise and set occur when the apparent upper limb crosses the sea-level horizon
// (USNO, aa.usno.navy.mil/faq/RST_defs). Start with the geocentric centre altitude.
// For the Sun, add 34' of refraction and a fixed 16' semidiameter. For the Moon,
// first subtract the spherical parallax approximation, then add the same refraction
// and the distance-dependent semidiameter. The limb-height functions below return zero at the
// event and are negative while the limb is below the horizon. MoonHorizontalAt and
// SunHorizontalAt apply vector parallax for a sea-level WGS84 station to both bodies.
constexpr double kHorizonRefractionArcmin = 34.0;
constexpr double kSolarSemidiameterArcmin = 16.0;
constexpr double kMoonRadiusKm = 1737.4;          // mean radius from NASA's Moon Fact Sheet
constexpr double kSunRadiusKm = 695700.0;         // IAU 2015 B3 nominal solar radius
constexpr double kMoonMeanDistanceKm = 384400.0;  // the engine's native Moon distance unit
constexpr double kNextRiseHorizonSeconds = 30 * 3600.0;   // see MoonNextRise
constexpr double kAstronomicalUnitKm = 149597870.7;   // IAU 2012 definition (the Sun's unit)

// The phase angle i is the angle at the Moon in the Sun-Moon-Earth triangle.
// With lunar distance D, solar distance R and geocentric angular separation psi,
//   i = atan2(R sin(psi), D - R cos(psi)).
// Compute psi with the Sun's ecliptic latitude set to zero.
// The lit fraction is (1 + cos(i)) / 2. See docs/accuracy.md for the illumination checks.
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

// Use the same radius and reception distance for the public lunar semidiameter
// and the upper limb in rise/set calculations.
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
    alt -= asin(6378.0 / distKm) * cos(alt);   // conventional spherical parallax for rise/set
    return alt + DMS(0, kHorizonRefractionArcmin) + MoonSemidiameterFromKm(distKm);
}

// Phase searches assume events differ from their mean grid times by less than this guard.
// Forward searches check the preceding seed in case its event falls late.
// MostRecentNewMoon checks the following seed in case its new moon falls early.
// Re-measure the drift in both directions before widening the supported interval.
constexpr double kPhaseDriftGuardSec = 1.5 * 86400.0;

// All octants and the new moons anchoring lunar days share this refinement.
// Use the mean rate on the first step and whenever the secant slope is unavailable
// or nonpositive.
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

double RefineNewMoon(double lunation)
{
    // Form the seed once from the integer index. Adding a period to a rounded
    // seed can move the result just past an inclusive search boundary.
    return RefinePhase(kFirstNewMoonSec + lunation * kSynodicMonthSec, 0);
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

void SunEquatorialAt(double tSec, double& raRad, double& decRad, double& distAu)
{
    const auto f = HorizonFrame(tSec, 0);
    const auto s = SunBeforeNutation(f.tt);
    distAu = s.radiusAu;
    e2q(s.lonRad + f.tilt.dpsi * kArcsecToRad, s.latRad, f.tilt.tobl * kDegToRad, raRad, decRad);
}

void SunEclipticAt(double tSec, double& lonRad, double& distAu)
{
    SunPos(Centuries(tSec), lonRad, distAu);
}

double MoonSemidiameterAt(double tSec)
{
    // Use the geometric reception range for both semidiameter and lunar parallax.
    // See the hourly output ranges in docs/accuracy.md.
    double lam, beta, ratio;
    MoonEclipticAt(tSec, lam, beta, ratio);
    return MoonSemidiameterFromKm(kMoonMeanDistanceKm * ratio);
}

double SunSemidiameterAt(double tSec)
{
    // Use the light-time distance from SunEclipticAt for the apparent size.
    // See the hourly output ranges in docs/accuracy.md. Solar rise and set use
    // the fixed USNO semidiameter of 16 arcmin regardless of distance.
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
    // Both fractions use the same pair of positions. The wrapped longitude difference
    // in turns measures progress through the cycle. The cosine of the phase angle
    // determines the lit fraction of the Moon's disc.
    double moonLam, moonBeta, moonRatio, sunLam, sunAu;
    Pair(tSec, moonLam, moonBeta, moonRatio, sunLam, sunAu);
    phaseFraction = norm(moonLam - sunLam + 360 * Deg(), 360 * Deg()) / (360 * Deg());
    illuminatedFraction = (1 + cos(PhaseAngleFrom(moonLam, moonBeta, moonRatio, sunLam, sunAu))) / 2;
}

double MoonPhaseAngleAt(double tSec)
{
    // Both fitted places are apparent, in the mean ecliptic of date.
    // Differentiate in TT, limiting the stencil at either domain end.
    const double d = TerrestrialTimeDays((tSec - kEngineEpochToUtSeconds) / 86400.);
    constexpr double step = 0.01;
    const double a = std::fmax(
        d - step, TerrestrialTimeDays((kMinSupportedTimeSeconds - kEngineEpochToUtSeconds) / 86400.));
    const double b = std::fmin(
        d + step, TerrestrialTimeDays((kMaxSupportedTimeSeconds - kEngineEpochToUtSeconds) / 86400.));
    const auto position = [](double lon, double lat, double km)
    {
        const double r = km * cos(lat);
        return Vector3{r * cos(lon), r * sin(lon), km * sin(lat)};
    };
    const auto moonAt = [position](double tt)
    {
        const auto m = MoonBeforeNutation(tt);
        return position(m.lonRad, m.latRad, m.distAu * kKmPerAu);
    };
    const auto sunAt = [position](double tt)
    {
        const auto s = SunBeforeNutation(tt);
        return position(s.lonRad, s.latRad, s.radiusAu * kAstronomicalUnitKm);
    };
    const auto difference = [](Vector3 x, Vector3 y) { return Vector3{x.x - y.x, x.y - y.y, x.z - y.z}; };
    const auto length = [](Vector3 v) { return sqrt(v.x * v.x + v.y * v.y + v.z * v.z); };
    constexpr double lightKmPerDay = 299792.458 * 86400;
    const auto shift = [&](Vector3 v, Vector3 delta)
    {
        const double s = length(v) / ((b - a) * lightKmPerDay);
        return Vector3{v.x + s * delta.x, v.y + s * delta.y, v.z + s * delta.z};
    };
    // First-order aberration. The lunar velocity relative to Earth moves
    // the apparent solar ray to the Moon. The geocentric solar velocity
    // approximates minus Earth's velocity for undoing lunar aberration.
    const auto moon = moonAt(d);
    const auto x = shift(difference(sunAt(d), moon), difference(moonAt(b), moonAt(a)));
    const auto y = shift(moon, difference(sunAt(b), sunAt(a)));
    // The observer leg points back along -y. Use the cross product to
    // retain small angles close to either alignment.
    const Vector3 cross{x.y * y.z - x.z * y.y, x.z * y.x - x.x * y.z, x.x * y.y - x.y * y.x};
    return atan2(length(cross), -(x.x * y.x + x.y * y.y + x.z * y.z));
}

int PhaseOctantAt(double tSec)
{
    // The eight phases in docs/conventions.md occupy half-open 45-degree sectors
    // of elongation, numbered from new moon onward.
    // 0 new moon, 1 waxing crescent, 2 first quarter, 3 waxing gibbous,
    // 4 full moon, 5 waning gibbous, 6 last quarter, 7 waning crescent.
    // A quarter event of kind k begins octant 2k.
    const int oct = (int)floor(ElongationAt(tSec) / (45 * Deg()));
    // If division rounds a value just below a full turn up to 8, keep it
    // in the waning crescent sector.
    return oct > 7 ? 7 : oct;
}

void PhaseUsnoAt(double tSec, int& phase, int& percent)
{
    // USNO names a day from the lit percent of the disc, rounded to a whole percent: new at 0,
    // full at 100, a quarter at 50, otherwise a crescent below 50 and a gibbous above, waxing
    // while the elongation is under 180 degrees. The values are those of PhaseOctantAt.
    double fraction, lit;
    PhaseInfoAt(tSec, fraction, lit);
    percent = (int)lround(lit * 100);
    const bool waxing = fraction < 0.5;
    if (percent == 0)
        phase = 0;
    else if (percent == 100)
        phase = 4;
    else if (percent == 50)
        phase = waxing ? 2 : 6;
    else if (percent < 50)
        phase = waxing ? 1 : 7;
    else
        phase = waxing ? 3 : 5;
}

double MoonAgeAt(double tSec)
{
    // Age is the elapsed time in days since the most recent new moon at or before tSec (USNO's
    // definition of lunar age).
    // Keep this bounded search separate so PhaseInfoAt only evaluates the positions
    // at tSec. See docs/performance.md for the cost of each call.
    return (tSec - MostRecentNewMoon(tSec)) / 86400.0;
}

double EarthshineAt(double tSec)
{
    // The complement of the Moon's lit fraction approximates the fraction of
    // Earth's disc that appears lit from the Moon.
    return (1 - cos(PhaseAngleAt(tSec))) / 2;
}

double GmstAt(double tSec)
{
    return GlobalStellarTime(Centuries(tSec));
}

double LmstAt(double tSec, double lonRad)
{
    // LocalStellarTime adds the observer's east-positive longitude to GMST.
    // Wrap the result to [0, 86400) sidereal seconds.
    return norm(LocalStellarTime(Centuries(tSec), lonRad), 86400.0);
}

bool SunAboveHorizon(double tSec, double lonRad, double latRad)
{
    return SunLimbHeightAt(tSec, lonRad, latRad) > 0;
}

double LocalMeridian(double tSec, double lonRad)
{
    return HorizonFrame(tSec, lonRad).local;
}

bool MoonAboveHorizon(double tSec, double lonRad, double latRad)
{
    return MoonLimbHeightAt(tSec, lonRad, latRad) > 0;
}

void MoonHorizontalAt(double tSec, double lonRad, double latRad, double& altRad, double& azRad)
{
    const auto f = HorizonFrame(tSec, lonRad);
    const auto m = MoonBeforeNutation(f.tt);
    Horizontal(f, m.lonRad, m.latRad, latRad, altRad, &azRad, m.distAu * kKmPerAu);
}

void SunHorizontalAt(double tSec, double lonRad, double latRad, double& altRad, double& azRad)
{
    const auto f = HorizonFrame(tSec, lonRad);
    const auto s = SunBeforeNutation(f.tt);
    Horizontal(f, s.lonRad, s.latRad, latRad, altRad, &azRad, s.radiusAu * kAstronomicalUnitKm);
}

double MoonParallacticAngleAt(double tSec, double lonRad, double latRad)
{
    if (std::abs(latRad) == kPi / 2) return latRad > 0 ? 0 : kPi;
    double alt, az;
    MoonHorizontalAt(tSec, lonRad, latRad, alt, az);
    // Project the celestial pole and zenith onto the Moon's tangent
    // plane. The common cos(alt) factor vanishes at zenith and nadir.
    const double ca = cos(alt), c = cos(latRad);
    if (std::abs(ca) <= 4e-12) return std::nan("");
    const double q = atan2(-c * sin(az), sin(latRad) * ca - c * cos(az) * sin(alt));
    return q == -kPi ? kPi : q;
}

void SunMoonSubpoints(double tSec, double& sunLon, double& sunLat, double& moonLon, double& moonLat)
{
    const auto f = HorizonFrame(tSec, 0);
    const double gast = atan2(sin(f.local), cos(f.local));
    const auto point = [&](double lam, double beta, double km, double& lon, double& lat)
    {
        double ra, dec;
        e2q(lam + f.tilt.dpsi * kArcsecToRad, beta, f.tilt.tobl * kDegToRad, ra, dec);
        lon = std::remainder(ra - gast, 2 * kPi);
        if (lon == kPi) lon = -kPi;
        // Zero north component after subtracting the station requires
        // km sin(lat-dec) = N e² sin(lat) cos(lat). Even at perigee the
        // iteration contracts by less than 0.00013 per step.
        lat = dec;
        for (int i = 0; i < 4; ++i)
        {
            const double s = sin(lat);
            const double n = kWgs84RadiusKm / sqrt(1 - kWgs84E2 * s * s);
            lat = dec + asin(n * kWgs84E2 * s * cos(lat) / km);
        }
    };
    const auto sun = SunBeforeNutation(f.tt);
    const auto moon = MoonBeforeNutation(f.tt);
    point(sun.lonRad, sun.latRad, sun.radiusAu * kAstronomicalUnitKm, sunLon, sunLat);
    point(moon.lonRad, moon.latRad, moon.distAu * kKmPerAu, moonLon, moonLat);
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

// Bound the hourly change of sin(limb height) by the projected sidereal
// rotation rate plus room for declination and limb motion. Skip only whole
// steps over which this bound rules out reaching the horizon.
double SinRatePerHour(double latRad)
{
    return 0.2625 * std::fabs(std::cos(latRad)) + 0.008;
}

// Use bracketed secant steps with midpoint fallback, then bisect after 12 iterations.
// Return the right endpoint when no representable time remains inside the bracket
// or after 48 iterations for calls that do not require adjacent doubles.
template <typename AltitudeAt>
double RefineCrossing(double a, double fa, double b, double fb, const AltitudeAt& altitudeAt,
                      bool adjacent = false)
{
    double prev = a, fp = fa, last = b, fl = fb;
    for (int it = 0; adjacent || it < 48; ++it)
    {
        double m = fl != fp ? last - fl * (last - prev) / (fl - fp) : (a + b) / 2;
        if (it >= 12 || m < a || m > b) m = (a + b) / 2;
        // If rounding lands on an endpoint, try the adjacent double toward the other end.
        if (m == a || m == b) m = std::nextafter(m, m == a ? b : a);
        if (m == a || m == b) break;
        const double fm = altitudeAt(m);
        if ((fa < 0) != (fm < 0)) b = m;
        else a = m;
        prev = last;
        fp = fl;
        last = m;
        fl = fm;
    }
    return b;
}

// Walk the crossings in time order. A lunar scan can extend past either
// query endpoint so the refinement bracket is independent of the query.
template <typename Height>
struct Crossings
{
    Height height;
    double sqrtHalfCurvature;
    double* rise;
    double* set;
    double from, through;
    bool lunar = false;
    int count = 0;
    double lastA = 0, lastB = 0; // keep the final rising bracket when counting

    double operator()(double t) const { return height(t); }

    bool interval(double a, double fa, double b, double fb)
    {
        if (b <= from || a >= through) return false;
        // A hidden pair requires an extremum between the endpoints. With
        // |h''| <= K, Taylor's bound from that extremum gives
        // sqrt(|fa|) + sqrt(|fb|) <= sqrt(K/2) * (b-a).
        // Subdivide only where a turn through zero is still possible. The 0.0001 s
        // limit applies to subdivision. RefineCrossing has its own stopping rules.
        if (b - a > .0001 && sqrt(std::fabs(fa)) + sqrt(std::fabs(fb)) <= sqrtHalfCurvature * (b - a))
        {
            const double mid = (a + b) / 2, fm = (*this)(mid);
            return interval(a, fa, mid, fm) || interval(mid, fm, b, fb);
        }

        if ((fa < 0) == (fb < 0)) return false;
        if (!rise)
        {
            if (fa < 0)
            {
                // An interior bracket proves membership without a solve.
                // At either cut use the exact same instant as a rise search.
                if (a < from || b > through)
                {
                    const double t = RefineCrossing(a, fa, b, fb, *this, lunar);
                    if (t <= from || t > through) return false;
                }
                ++count;
                lastA = a;
                lastB = b;
            }
            return false;
        }
        double* target = fa < 0 ? rise : set;
        if (target && std::isnan(*target))
        {
            const double t = RefineCrossing(a, fa, b, fb, *this, lunar);
            if (t > from && t <= through) *target = t;
        }
        return !std::isnan(*rise) && (!set || !std::isnan(*set));
    }
};

// Each bracket is open on the left and closed on the right. A null set
// requests just the first rise. With both outputs null, count every rise.
int RiseSetScan(double start, double end, double lon, double lat, bool moon, double* rise, double* set,
                double* lastRise = nullptr)
{
    if (rise) *rise = std::nan("");
    if (set) *set = std::nan("");
    if (start >= end) return 0;

    const double phi = std::fabs(lat);
    const double step = phi > DMS(moon ? 62 : 66) ? 900 : phi > DMS(moon ? 58 : 63) ? 3600 : 10800;
    const double rate = SinRatePerHour(lat) * (step / 3600);
    // Daily rotation contributes at most 0.263² cos(phi) per hour²
    // to the vertical component. Allow for declination, conversion to
    // altitude near the horizon and the slowly varying limb correction.
    const double curvature = .12 * std::fabs(cos(lat)) + .003;
    auto limb = moon ? MoonLimbHeightAt : SunLimbHeightAt;
    auto height = [=](double t) { return limb(t, lon, lat); };
    Crossings<decltype(height)> scan{height, sqrt(curvature / 2) / 3600, rise, set, start, end, moon};
    // Keep both ends of each lunar grid cell intact, including the first
    // and last partial cells. The subdivision tree then depends only on
    // site and time. A rate-based skip always advances by whole cells.
    double a = moon ? std::floor(start / step) * step : start;
    if (a > start) a -= step; // division can round up at a grid boundary
    double fa = scan(a);
    while (a < end)
    {
        const int skip = int(std::fabs(std::sin(fa)) / rate);
        const double limit = a + step * (skip > 1 ? skip : 1);
        if (skip > 1 && limit >= end) break;
        const double b = moon ? limit : std::fmin(end, limit);
        const double fb = scan(b);
        if (skip <= 1 && scan.interval(a, fa, b, fb)) break;
        a = b;
        fa = fb;
    }
    // A lunar day needs only the last timestamp out of all the rises counted.
    if (lastRise && scan.count)
        *lastRise = RefineCrossing(scan.lastA, scan(scan.lastA), scan.lastB, scan(scan.lastB), scan, moon);
    return scan.count;
}

void DailyCrossings(double start, double lon, double lat, bool moon, double& rise, double& set)
{
    RiseSetInWindow(start, start + 86400, lon, lat, moon, rise, set);
}

template <typename Height>
void DailyZeros(double start, double step, double curvature, Height height, double& up, double& down)
{
    up = down = std::nan("");
    double a = std::nextafter(start, kMinSupportedTimeSeconds);
    const double end = std::fmin(std::nextafter(start + 86400, start), kMaxSupportedTimeSeconds);
    Crossings<Height> scan{height, sqrt(curvature / 2) / 3600, &up, &down, a, end};
    double fa = height(a);
    while (a < end)
    {
        const double b = std::fmin(end, a + step), fb = height(b);
        if (scan.interval(a, fa, b, fb)) break;
        a = b;
        fa = fb;
    }
}

double NextRiseLimit(double from)
{
    return std::fmin(from + kNextRiseHorizonSeconds, kMaxSupportedTimeSeconds);
}

} // namespace

void RiseSetInWindow(double start, double end, double lon, double lat, bool moon, double& rise, double& set)
{
    // Convert [start, end) to the scanner's (a, b] on representable times.
    const double a = std::nextafter(start, kMinSupportedTimeSeconds);
    const double b = std::nextafter(end, start);
    RiseSetScan(a, std::fmin(b, kMaxSupportedTimeSeconds), lon, lat, moon, &rise, &set);
}

void MoonRiseSetInWindow(double windowStart, double lonRad, double latRad, double& rise, double& set)
{
    DailyCrossings(windowStart, lonRad, latRad, true, rise, set);
}

void SunRiseSetInWindow(double windowStart, double lonRad, double latRad, double& rise, double& set)
{
    DailyCrossings(windowStart, lonRad, latRad, false, rise, set);
}

void SunAltitudeCrossings(double start, double lon, double lat, double altitude, double& rising, double& setting)
{
    if (std::fabs(altitude) == kPi / 2)
    {
        rising = setting = std::nan("");
        return;
    }
    // The vertical component stays smooth even at the zenith. Evaluate the difference
    // of sines as a product to retain the sign for high targets. The rotation term
    // in its second derivative is bounded by 0.263² cos(lat) per hour² as above.
    auto height = [=](double t) {
        double alt, az;
        SunHorizontalAt(t, lon, lat, alt, az);
        return 2 * cos((alt + altitude) / 2) * sin((alt - altitude) / 2);
    };
    // The latitude at which the Sun can graze a limit shifts with its depression.
    const double band = std::fabs(lat) + std::fabs(altitude);
    const double step = band > DMS(66) ? 900 : band > DMS(63) ? 3600 : 10800;
    DailyZeros(start, step, .12 * std::fabs(cos(lat)) + .003, height, rising, setting);
}

namespace
{

double MoonMeridianSine(double t, double lon)
{
    // The observer lies in the meridian plane. Subtracting the station leaves
    // the east component unchanged. sin(hour angle) rises through zero at upper
    // transit and falls through zero at lower transit, independent of latitude.
    const auto f = HorizonFrame(t, lon);
    const auto m = MoonBeforeNutation(f.tt);
    double ra, dec;
    e2q(m.lonRad + f.tilt.dpsi * kArcsecToRad, m.latRad, f.tilt.tobl * kDegToRad, ra, dec);
    return sin(f.local - ra);
}

} // namespace

void MoonTransit(double start, double lon, double& upper, double& lower)
{
    auto meridian = [lon](double t) { return MoonMeridianSine(t, lon); };
    DailyZeros(start, 6 * 3600, .12, meridian, upper, lower);
}

double MoonTransitBetween(double first, double last, double lon, int& kind)
{
    // At 14–15 degrees per hour a six-hour cell contains at most one
    // passage. Keep the cell whole for a reproducible refinement even
    // when the query starts or ends exactly at the event.
    constexpr double step = 6 * 3600;
    const auto meridian = [lon](double t) { return MoonMeridianSine(t, lon); };
    double a = std::floor(first / step) * step;
    if (a >= first) a -= step;
    double fa = meridian(a);
    while (a < last)
    {
        const double b = a + step, fb = meridian(b);
        const int passage = fa < 0 ? 0 : 1;
        if ((fa < 0) != (fb < 0) && (kind < 0 || kind == passage))
        {
            const double t = RefineCrossing(a, fa, b, fb, meridian, true);
            if (first <= t && t <= last)
            {
                kind = passage;
                return t;
            }
        }
        a = b;
        fa = fb;
    }
    return std::nan("");
}

double MoonNextRise(double fromSec, double lonRad, double latRad)
{
    double rise;
    RiseSetScan(fromSec, NextRiseLimit(fromSec), lonRad, latRad, true, &rise, nullptr);
    return rise;
}

double MostRecentNewMoon(double tSec)
{
    // Refine the last mean new moon at or before tSec. The drift guard is shorter
    // than a lunation, so only the adjacent lunations can also be candidates.
    const double k = std::floor((tSec - kFirstNewMoonSec) / kSynodicMonthSec);
    const double grid = kFirstNewMoonSec + k * kSynodicMonthSec;
    const double t = RefineNewMoon(k);
    if (t > tSec) return RefineNewMoon(k - 1);   // this new moon is still ahead
    if (grid + kSynodicMonthSec - tSec < kPhaseDriftGuardSec)
    {
        // The next new moon may fall early enough to be at or before tSec.
        const double next = RefineNewMoon(k + 1);
        if (next <= tSec) return next;
    }
    return t;
}

void NextPhaseAfter(double fromSec, double& when, int& kind)
{
    // Let s be the first mean quarter slot at or after fromSec. Start at s - 2.
    const double q = kSynodicMonthSec / 4;
    long long slot = (long long)std::ceil((fromSec - kFirstNewMoonSec) / q) - 2;
    // Skip s - 2. Its seed is at least a quarter of a synodic month behind
    // fromSec, farther than the drift guard. The event for s - 1 can lag its
    // seed by less than the guard. Try s - 1 only within that margin, then
    // walk forward to the first event strictly after fromSec.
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
    when = std::nan("");   // no quarter found within the candidate limit
    kind = -1;
}

namespace
{

// For odd octant boundaries (45 + 90*j degrees), shift the quarter grid by
// half a slot and use the same pruning and refinement as NextPhaseAfter.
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
    when = std::nan("");   // no odd boundary found within the candidate limit
    octant = -1;
}

} // namespace

void NextOctantAfter(double fromSec, double& when, int& octant)
{
    // Take the earlier of the next quarter and the next odd boundary. Using
    // NextPhaseAfter gives even octants the exact quarter times. If either
    // search fails, return NaN for when and -1 for octant.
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

int DayPhase(double from, double to, bool sectors)
{
    // The searches look strictly after their start, so start one double before `from` to include
    // a boundary at `from` itself. The time of a boundary does not depend on where its search
    // starts, so consecutive days share every boundary out exactly once.
    const double before = std::nextafter(from, -HUGE_VAL);
    double when;
    int entered;
    if (sectors)
        NextOctantAfter(before, when, entered);
    else
    {
        int kind;
        NextPhaseAfter(before, when, kind);
        entered = 2 * kind;
    }
    if (std::isnan(when)) return -1;
    // A window of at most 48 hours holds one boundary at most: main phases are more than 6 days
    // apart and sectors last more than 3. Without one, the day lies in the part before the next.
    return when < to ? entered : (entered + 7) % 8;
}

void TithiAt(double tSec, int& tithi, double& start, double& end)
{
    // Subtract the observed fraction of a turn to identify the mean lunation.
    // The drift is much less than half a turn. A single integer identifies
    // each boundary, even when approached from opposite sides of a new moon.
    const double e = ElongationAt(tSec);
    const double fraction = e / (2 * kPi);
    const int lunation =
        static_cast<int>(std::round((tSec - kFirstNewMoonSec) / kSynodicMonthSec - fraction));
    int index = 30 * lunation + static_cast<int>(30 * fraction);
    const auto step = [](int i) { return (i % 30 + 30) % 30; };
    const auto boundary = [step](int i)
    { return RefinePhase(kFirstNewMoonSec + (i / 30.0) * kSynodicMonthSec, step(i) * 12 * Deg()); };
    start = boundary(index);
    end = boundary(index + 1);
    // At a rounded crossing use the shared timestamp to assign the instant.
    if (tSec < start)
    {
        end = start;
        --index;
        start = boundary(index);
    }
    else if (tSec >= end)
    {
        start = end;
        ++index;
        end = boundary(index + 1);
    }
    tithi = step(index) + 1;
}

double FirstTimeAt(double tSec)
{
    // At eight joins the Delta T model steps back by 0.001 to 0.251 s, so the engine times just
    // after a join repeat the Terrestrial Time of those just before it. The two times differ by
    // the size of the step. Between joins Delta T changes by less than a microsecond per second.
    const auto deltaT = [](double t) { return DeltaTSeconds((t - kEngineEpochToUtSeconds) / 86400.); };
    const double before = deltaT(tSec - 1), step = before - deltaT(tSec);
    if (step < .0005) return tSec;
    const double earlier = tSec - step;
    return before - deltaT(earlier) < .0005 ? earlier : tSec;
}

double TimeOfTt(double tt)
{
    double ut = tt;
    for (int i = 0; i < 4; ++i) ut -= TerrestrialTimeDays(ut) - tt;
    return FirstTimeAt(ut * 86400 + kEngineEpochToUtSeconds);
}

namespace
{

double MoonElongationEvent(double tSec, double targetRad, int direction)
{
    // Every lunation has one event for the target. Its time depends on the lunation and the target
    // alone, so both directions and every start give the same one. Begin with the nearest mean
    // time behind tSec, whose event can still lie ahead by less than the drift guard.
    const double target = norm(targetRad, 2 * kPi), turn = target / (2 * kPi);
    const double lunations = (tSec - kFirstNewMoonSec) / kSynodicMonthSec - turn;
    int k = (int)(direction > 0 ? std::floor(lunations) : std::ceil(lunations));
    if (std::fabs(lunations - k) * kSynodicMonthSec >= kPhaseDriftGuardSec) k += direction;
    for (;; k += direction)
    {
        const double when = FirstTimeAt(RefinePhase(kFirstNewMoonSec + (k + turn) * kSynodicMonthSec, target));
        if (direction * (when - tSec) > 0) return when;
    }
}

} // namespace

double NextMoonElongation(double fromSec, double targetRad)
{
    return MoonElongationEvent(fromSec, targetRad, 1);
}

double PreviousMoonElongation(double before, double targetRad)
{
    const double when = MoonElongationEvent(before, targetRad, -1);
    return TimeSupported(when) ? when : std::nan("");
}

namespace
{

// Change of the Moon's distance over ten minutes around tt (TT days from J2000), zero at an apsis.
// Rounding disturbs a much shorter span and curvature a much longer one.
double DistanceStep(double tt)
{
    constexpr double half = 300. / 86400;
    return MoonBeforeNutation(tt + half).distAu - MoonBeforeNutation(tt - half).distAu;
}

} // namespace

void MoonApsis(double tSec, int direction, double& when, int& kind)
{
    // Two apsides are at least 11.7 days apart (docs/accuracy.md), so a cell of 11 days holds one at
    // most. The cells are fixed in TT, which makes its time the same from every start and in both
    // directions. Begin a second behind tSec: a time can round across the edge of a cell.
    constexpr double cellDays = 11, second = 1. / 86400;
    const double tt = TerrestrialTimeDays((tSec - kEngineEpochToUtSeconds) / 86400);
    for (int k = (int)std::floor((tt - direction * second) / cellDays);; k += direction)
    {
        double a = k * cellDays, b = a + cellDays;
        const double fa = DistanceStep(a), fb = DistanceStep(b);
        if ((fa < 0) == (fb < 0)) continue;
        // Secant steps, or the midpoint when one leaves the bracket.
        double last = a, fLast = fa, t = b, ft = fb;
        for (int i = 0; i < 30 && std::fabs(t - last) > .01 * second; ++i)
        {
            double next = t - ft * (t - last) / (ft - fLast);
            if (!(next > a && next < b)) next = (a + b) / 2;
            last = t;
            fLast = ft;
            t = next;
            ft = DistanceStep(t);
            ((ft < 0) == (fa < 0) ? a : b) = t;
        }
        when = TimeOfTt(t);
        kind = fa < 0 ? 0 : 1;
        if (direction * (when - tSec) > 0) return;
    }
}

double NextZodiacIngress(double fromSec, double& boundaryRad)
{
    // Find the next multiple of 30 degrees by bracketed secant iteration.
    double lam, beta, dist;
    MoonPos(Centuries(fromSec), lam, beta, dist);

    double zodiacDegree = lam * 180 / kPi;
    int resultDegree = (int)zodiacDegree - (int)zodiacDegree % 30 + 30;
    if (resultDegree == 360) resultDegree = 0;

    // The Moon moves prograde. See docs/accuracy.md for hourly longitude
    // differences across the full input interval. At the zero-degree boundary,
    // keep the gap negative on approach by subtracting a turn.
    auto gapDeg = [&](double lamDeg) {
        return resultDegree == 0 ? (lamDeg >= 180 ? lamDeg - 360 : lamDeg) : lamDeg - resultDegree;
    };
    // Use the mean synodic rate for the first estimate and when the secant
    // slope is too small. If a trial lies outside the open bracket, use the
    // midpoint. Apply each step, then stop if its magnitude is below 0.01 s
    // or the iteration count reaches 30.
    // gap(a) < 0; 3.5 days exceeds 30 degrees at the slowest hourly rate in docs/accuracy.md.
    double a = 0, b = 3.5 * 24 * 3600;
    double tPrev = 0, dPrev = gapDeg(zodiacDegree);
    double t = -dPrev * kSynodicMonthSec / 360.0;
    for (int i = 0; i < 30; ++i)
    {
        if (!(t > a && t < b)) t = (a + b) / 2.0;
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

namespace
{

double MoonCrossing(double fromSec, double targetLonRad, double direction)
{
    // Measure both time and longitude in the search direction so the
    // unwrapped advance increases in either search.
    double lam, beta, dist;
    MoonPos(Centuries(fromSec), lam, beta, dist);
    const double lam0Deg = lam * 180 / kPi;
    const double targetDeg = norm(targetLonRad, 2 * kPi) * 180 / kPi;
    // Wrap the forward distance to [0, 360) degrees. A zero gap means the
    // next crossing is a full turn away.
    double r0 = norm(direction * (targetDeg - lam0Deg), 360.0);
    if (r0 == 0.0) r0 = 360.0;

    // These rates are bracket parameters. The rates measured from hourly longitude
    // differences across the full input interval extend beyond them (docs/accuracy.md).
    // Unwrap the advance by choosing the turn nearest the rateMid estimate. This is unambiguous
    // while the true advance stays within 180 degrees of rateMid * t.
    const double daySec = 86400.0;
    const double rateMin = 11.76 / daySec;   // deg per second
    const double rateMax = 15.39 / daySec;
    const double rateMid = (rateMin + rateMax) / 2;
    auto gapDeg = [&](double t) {   // unwrapped advance since fromSec, minus r0: the signed gap
        double l, b2, d2;
        MoonPos(Centuries(fromSec + direction * t), l, b2, d2);
        double adv = norm(direction * (l * 180 / kPi - lam0Deg), 360.0);
        adv += 360.0 * std::floor((rateMid * t - adv) / 360.0 + 0.5);
        return adv - r0;
    };

    // Allow half a day beyond the slow-rate estimate. If the upper gap is
    // nonpositive or unordered, extend the bracket by two days up to four times.
    double a = 0.0;                            // gap(a) = -r0 < 0 by construction
    double b = r0 / rateMin + 0.5 * daySec;
    double db = gapDeg(b);
    for (int i = 0; i < 4 && !(db > 0); ++i)
    {
        b += 2 * daySec;
        db = gapDeg(b);
    }
    if (!(db > 0)) return std::nan("");   // no positive upper gap after all extensions

    double tPrev = 0.0, dPrev = -r0;
    double t = r0 / rateMax;   // first trial at the faster estimated rate
    for (int i = 0; i < 30; ++i)
    {
        if (!(t > a && t < b)) t = (a + b) / 2.0;   // keep each evaluation inside the bracket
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
    return fromSec + direction * t;
}

} // namespace

double NextMoonLongitudeAfter(double fromSec, double targetLonRad)
{
    return MoonCrossing(fromSec, targetLonRad, 1);
}

double PreviousMoonLongitude(double before, double targetLonRad)
{
    const double t = MoonCrossing(before, targetLonRad, -1);
    if (!TimeSupported(t) || before <= kMinSupportedTimeSeconds) return std::nan("");
    return t < before ? t : std::nextafter(before, kMinSupportedTimeSeconds);
}

void LunarDayBounds(double t, double lon, double lat, int& number, double& start, double& end)
{
    const double reset = MostRecentNewMoon(t);
    start = reset;
    number = 1 + RiseSetScan(reset, t, lon, lat, true, nullptr, nullptr, &start);
    if (!TimeSupported(start)) start = std::nan("");
    end = NextLunarDayStart(t, lon, lat);
}

bool LunarDayInterval(double t, double lon, double lat, int& number, double& start, double& end)
{
    LunarDayBounds(t, lon, lat, number, start, end);
    // The drift guard at each end bounds a whole lunation. Every empty
    // scan excludes its right endpoint from the next search.
    constexpr int windows =
        1 + static_cast<int>((kSynodicMonthSec + 2 * kPhaseDriftGuardSec) / kNextRiseHorizonSeconds);
    for (int i = 1; std::isnan(end) && i < windows; ++i)
    {
        const double next = NextRiseLimit(t);
        if (next == kMaxSupportedTimeSeconds) return true;
        if (!(next > t)) return false;
        t = next;
        end = NextLunarDayStart(t, lon, lat);
    }
    return end > t || (std::isnan(end) && NextRiseLimit(t) == kMaxSupportedTimeSeconds);
}

int LunarDayNumber(double tSec, double lonRad, double latRad)
{
    const double start = MostRecentNewMoon(tSec);
    return 1 + RiseSetScan(start, tSec, lonRad, latRad, true, nullptr, nullptr);
}

double NextLunarDayStart(double fromSec, double lonRad, double latRad)
{
    // At most one new moon fits in 30 h. Look back from the first rise,
    // or from the search limit when the Moon never rises in the window.
    const double rise = MoonNextRise(fromSec, lonRad, latRad);
    const double reset = MostRecentNewMoon(std::fmin(rise, NextRiseLimit(fromSec)));
    return reset > fromSec ? reset : rise;
}

} // namespace mdc::core
