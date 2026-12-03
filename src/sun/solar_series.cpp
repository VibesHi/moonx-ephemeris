#include "solar_series.h"
#include "../math/deltat.h"
#include "../math/frames.h"
#include "../math/nutation.h"
#include <array>
#include <cmath>
#include <cstddef>

namespace mdc
{

namespace
{

// ---------------------------------------------------------------------------------------------
// Constants of the solar chain.
//
// Spelled with the same literals the ephemeris this file is transcribed from uses, so that every
// expression below parses to the same double and the port is checkable by bit equality rather than
// by tolerance. (math/nutation.h says the same thing about the angle units, and explains why the
// duplication is deliberate until the vendored reference is retired.)
// ---------------------------------------------------------------------------------------------

// π to more digits than a double carries, so kTwoPi rounds to the intended value.
constexpr double kPi = 3.14159265358979323846;
// One full turn in radians, the modulus VsopCoords folds each longitude series into.
constexpr double kTwoPi = 2.0 * kPi;

// Days in a Julian millennium. VSOP87's time argument is millennia from J2000, not the centuries
// the lunar theory and the precession/nutation polynomials use.
constexpr double kDaysPerMillennium = 365250.0;

// The speed of light in au per day, c = 173.144 632 684 669 3 au/d = 86 400 s / 499.0047838061 s,
// the light time for 1 au of IERS Conventions 2003 (Table 1.1, DE405's au; astronomy-engine's
// C_AUDAY). DE441's au (149 597 870.7 km) would give 173.1446326742, 6e-11 apart, far below any
// visible effect. Its reciprocal is one light travel time over 1 au, ≈ 499 s, which is the
// retardation ApparentSunEcliptic applies.
constexpr double kSpeedOfLightAuPerDay = 173.1446326846693;

// ---------------------------------------------------------------------------------------------
// VSOP87 table layout.
//
// P. Bretagnon and G. Francou, "Planetary theories in rectangular and spherical variables:
// VSOP87 solutions", A&A 202 (1988), 309. Each coordinate (L, B, R) is a sum over powers of the
// time argument t, and each power carries its own list of periodic terms:
//
//     coord(t) = Σ_s  t^s · Σ_i  A_i · cos(B_i + C_i · t)
//
// A is in radians (L, B) or au (R); B is in radians; C is in radians per Julian millennium.
//
// ONLY THE EARTH IS TABULATED HERE. The reference ephemeris carries the same tables for eight
// planets; this library computes the Sun and the Moon and nothing else, so the other seven —
// forty-five arrays — are deliberately not carried. Adding a planet means adding its tables, not
// discovering them already present.
// ---------------------------------------------------------------------------------------------

// WHY THESE THREE CARRY CONSTRUCTORS. They are written as brace-initialized rows below, 62 of
// them, and brace-initializing a user-declared aggregate trips clang-tidy's
// modernize-use-designated-initializers — whose fix, `.amplitude = …` per field, is C++20 and this
// library is C++17. math/frames.cpp settles the same conflict with a MakeVector() factory; a
// constexpr constructor is that same answer in the shape a 51-row table can actually use, and it
// keeps each row on one line where it can be read against the source it was copied from.
struct VsopTerm
{
    constexpr VsopTerm(double amplitudeIn, double phaseIn, double frequencyIn)
        : amplitude(amplitudeIn), phase(phaseIn), frequency(frequencyIn)
    {
    }

    double amplitude; // A
    double phase;     // B, radians
    double frequency; // C, radians per Julian millennium
};

// The terms belonging to one power of t.
struct VsopSeries
{
    constexpr VsopSeries(int termCountIn, const VsopTerm* termsIn) : termCount(termCountIn), terms(termsIn)
    {
    }

    int termCount;
    const VsopTerm* terms;
};

// One coordinate's successive powers of t, series[s] multiplying t^s.
struct VsopFormula
{
    constexpr VsopFormula(int seriesCountIn, const VsopSeries* seriesIn)
        : seriesCount(seriesCountIn), series(seriesIn)
    {
    }

    int seriesCount;
    const VsopSeries* series;
};

// clang-format off
constexpr std::array<VsopTerm, 28> kEarthLon0 = {{
    {1.75347045673, 0.00000000000,     0.00000000000},
    {0.03341656453, 4.66925680415,  6283.07584999140},
    {0.00034894275, 4.62610242189, 12566.15169998280},
    {0.00003417572, 2.82886579754,     3.52311834900},
    {0.00003497056, 2.74411783405,  5753.38488489680},
    {0.00003135899, 3.62767041756, 77713.77146812050},
    {0.00002676218, 4.41808345438,  7860.41939243920},
    {0.00002342691, 6.13516214446,  3930.20969621960},
    {0.00001273165, 2.03709657878,   529.69096509460},
    {0.00001324294, 0.74246341673, 11506.76976979360},
    {0.00000901854, 2.04505446477,    26.29831979980},
    {0.00001199167, 1.10962946234,  1577.34354244780},
    {0.00000857223, 3.50849152283,   398.14900340820},
    {0.00000779786, 1.17882681962,  5223.69391980220},
    {0.00000990250, 5.23268072088,  5884.92684658320},
    {0.00000753141, 2.53339052847,  5507.55323866740},
    {0.00000505267, 4.58292599973, 18849.22754997420},
    {0.00000492392, 4.20505711826,   775.52261132400},
    {0.00000356672, 2.91954114478,     0.06731030280},
    {0.00000284125, 1.89869240932,   796.29800681640},
    {0.00000242879, 0.34481445893,  5486.77784317500},
    {0.00000317087, 5.84901948512, 11790.62908865880},
    {0.00000271112, 0.31486255375, 10977.07880469900},
    {0.00000206217, 4.80646631478,  2544.31441988340},
    {0.00000205478, 1.86953770281,  5573.14280143310},
    {0.00000202318, 2.45767790232,  6069.77675455340},
    {0.00000126225, 1.08295459501,    20.77539549240},
    {0.00000155516, 0.83306084617,   213.29909543800},
}};

constexpr std::array<VsopTerm, 3> kEarthLon1 = {{
    {6283.07584999140, 0.00000000000,     0.00000000000},
    {   0.00206058863, 2.67823455808,  6283.07584999140},
    {   0.00004303419, 2.63512233481, 12566.15169998280},
}};

constexpr std::array<VsopTerm, 1> kEarthLon2 = {{
    {0.00008721859, 1.07253635559, 6283.07584999140},
}};

constexpr std::array<VsopTerm, 2> kEarthLat1 = {{
    {0.00227777722, 3.41376620530,  6283.07584999140},
    {0.00003805678, 3.37063423795, 12566.15169998280},
}};

constexpr std::array<VsopTerm, 14> kEarthRad0 = {{
    {1.00013988784, 0.00000000000,      0.00000000000},
    {0.01670699632, 3.09846350258,   6283.07584999140},
    {0.00013956024, 3.05524609456,  12566.15169998280},
    {0.00003083720, 5.19846674381,  77713.77146812050},
    {0.00001628463, 1.17387558054,   5753.38488489680},
    {0.00001575572, 2.84685214877,   7860.41939243920},
    {0.00000924799, 5.45292236722,  11506.76976979360},
    {0.00000542439, 4.56409151453,   3930.20969621960},
    {0.00000472110, 3.66100022149,   5884.92684658320},
    {0.00000085831, 1.27079125277, 161000.68573767410},
    {0.00000057056, 2.01374292245,  83996.84731811189},
    {0.00000055736, 5.24159799170,  71430.69561812909},
    {0.00000174844, 3.01193636733,  18849.22754997420},
    {0.00000243181, 4.27349530790,  11790.62908865880},
}};

constexpr std::array<VsopTerm, 2> kEarthRad1 = {{
    {0.00103018607, 1.10748968172,  6283.07584999140},
    {0.00001721238, 1.06442300386, 12566.15169998280},
}};

constexpr std::array<VsopTerm, 1> kEarthRad2 = {{
    {0.00004359385, 5.78455133808, 6283.07584999140},
}};

// clang-format on

// Longitude: t^0, t^1, t^2.
constexpr std::array<VsopSeries, 3> kEarthLon = {{
    {static_cast<int>(kEarthLon0.size()), kEarthLon0.data()},
    {static_cast<int>(kEarthLon1.size()), kEarthLon1.data()},
    {static_cast<int>(kEarthLon2.size()), kEarthLon2.data()},
}};

// Latitude: t^0 is EMPTY and must stay in the table. The truncation keeps no constant-term
// latitude coefficients at all — the Earth's latitude in its own orbital frame is a small
// periodic quantity with a t^1 leading factor — so the first entry is a series of length zero.
// Dropping it would shift the two remaining terms from t^1 to t^0 and silently change the model.
constexpr std::array<VsopSeries, 2> kEarthLat = {{
    {0, nullptr},
    {static_cast<int>(kEarthLat1.size()), kEarthLat1.data()},
}};

// Radius: t^0, t^1, t^2.
constexpr std::array<VsopSeries, 3> kEarthRad = {{
    {static_cast<int>(kEarthRad0.size()), kEarthRad0.data()},
    {static_cast<int>(kEarthRad1.size()), kEarthRad1.data()},
    {static_cast<int>(kEarthRad2.size()), kEarthRad2.data()},
}};

// Index of each coordinate inside a VsopSphere and inside the model below.
constexpr std::size_t kLonIndex = 0;
constexpr std::size_t kLatIndex = 1;
constexpr std::size_t kRadIndex = 2;
constexpr std::size_t kCoordCount = 3;

constexpr std::array<VsopFormula, kCoordCount> kEarthModel = {{
    {static_cast<int>(kEarthLon.size()), kEarthLon.data()},
    {static_cast<int>(kEarthLat.size()), kEarthLat.data()},
    {static_cast<int>(kEarthRad.size()), kEarthRad.data()},
}};

// ---------------------------------------------------------------------------------------------
// The latitude correction, fitted to JPL DE441 (since 3.2.0; _analysis/16 section 19).
//
// The truncation above keeps only two latitude terms, both t^1, so far from J2000 the Earth drifts
// off the ecliptic: +288" at -2000 against JPL DE441. These rows are the part it is missing, in
// the series' own form A t^s cos(B + C t) and its own frame, fitted by linear
// least squares to DE441's heliocentric Earth every 10 days over years -2000 ... +3002 at
// frequencies fixed in advance: 0 (slow terms), the Earth's mean motion and its double (the
// series' own values), and the Moon's argument of latitude F, 1739527262.8478"/century (IERS
// Conventions 2010, eq. 5.43) — the Earth's monthly wobble about the Earth-Moon barycentre.
// Generated by tests/gen_de441_earth.py, which pins the JPL files. A zero-frequency row carries its
// sign in A, with B = 0. Measured residual and the per-era table: docs/sun-position.md.
// ---------------------------------------------------------------------------------------------

// clang-format off
constexpr std::array<VsopTerm, 1> kEarthLatFix0 = {{
    {0.00000279496756, 3.17077984876, 84334.66156916373},
}};

constexpr std::array<VsopTerm, 1> kEarthLatFix1 = {{
    {0.00003621902126, 0.00000000000,     0.00000000000},
}};

constexpr std::array<VsopTerm, 3> kEarthLatFix2 = {{
    { 0.00009785520107, 5.15279240975,  6283.07584999140},
    {-0.00000237669967, 0.00000000000,     0.00000000000},
    { 0.00000122611296, 0.68739640730, 12566.15169998280},
}};

constexpr std::array<VsopTerm, 2> kEarthLatFix3 = {{
    { 0.00000279145369, 0.46009434128,  6283.07584999140},
    {-0.00000021286238, 0.00000000000,     0.00000000000},
}};
// clang-format on

// Correction: t^0 ... t^3.
constexpr std::array<VsopSeries, 4> kEarthLatFix = {{
    {static_cast<int>(kEarthLatFix0.size()), kEarthLatFix0.data()},
    {static_cast<int>(kEarthLatFix1.size()), kEarthLatFix1.data()},
    {static_cast<int>(kEarthLatFix2.size()), kEarthLatFix2.data()},
    {static_cast<int>(kEarthLatFix3.size()), kEarthLatFix3.data()},
}};

// The LONGITUDE correction, the same method (since 3.2.0; _analysis/16 section 20). The truncation's
// longitude drifts too, -31.7" mean at -2000...-1500 against DE441. Four rows of the same form and
// frame, fitted the same way at frequencies 0, n and 2n, carry that drift; what remains is planetary
// periodic terms of a few tenths of an arcsecond, which this does not try to model.
// clang-format off
constexpr std::array<VsopTerm, 2> kEarthLonFix2 = {{
    {-0.00000969766282, 0.00000000000,     0.00000000000},
    { 0.00000235372161, 0.63313704056, 12566.15169998280},
}};

constexpr std::array<VsopTerm, 2> kEarthLonFix3 = {{
    { 0.00000293845039, 5.92158879541,  6283.07584999140},
    { 0.00000024071487, 0.00000000000,     0.00000000000},
}};
// clang-format on

// Correction: t^0 and t^1 are empty and must stay, as in kEarthLat above.
constexpr std::array<VsopSeries, 4> kEarthLonFix = {{
    {0, nullptr},
    {0, nullptr},
    {static_cast<int>(kEarthLonFix2.size()), kEarthLonFix2.data()},
    {static_cast<int>(kEarthLonFix3.size()), kEarthLonFix3.data()},
}};

// Σ_s t^s · Σ_i A cos(B + C·t) over one correction table.
double EvalCorrection(const std::array<VsopSeries, 4>& table, double millenniaTt)
{
    double total = 0.0;
    double tpower = 1.0;
    for (const VsopSeries& series : table)
    {
        double sum = 0.0;
        for (int i = 0; i < series.termCount; ++i)
        {
            const VsopTerm& term = series.terms[i];
            sum += term.amplitude * cos(term.phase + (millenniaTt * term.frequency));
        }
        total += tpower * sum;
        tpower *= millenniaTt;
    }
    return total;
}

// (L, B, R) as the series produces them: radians, radians, au.
using VsopSphere = std::array<double, kCoordCount>;

// Evaluates the three VSOP87 formulas at `t` (Julian millennia of TT from J2000).
//
// The fmod on the longitude is not cosmetic and is not an optimization: L accumulates the Earth's
// mean motion, so its t^1 series alone reaches several hundred radians a millennium out. Folding
// each power's contribution into [0, 2π) BEFORE summing keeps the small periodic terms from being
// rounded away against a large integer part. It is applied per series, to `incr`, exactly where
// the reference does it — moving it to the total would change the last bits.
VsopSphere VsopCoords(double t)
{
    VsopSphere sphere = {0.0, 0.0, 0.0};

    for (std::size_t k = 0; k < kCoordCount; ++k)
    {
        double tpower = 1.0;
        const VsopFormula& formula = kEarthModel[k];
        sphere[k] = 0.0;
        for (int s = 0; s < formula.seriesCount; ++s)
        {
            double sum = 0.0;
            const VsopSeries& series = formula.series[s];
            for (int i = 0; i < series.termCount; ++i)
            {
                const VsopTerm& term = series.terms[i];
                sum += term.amplitude * cos(term.phase + (t * term.frequency));
            }
            double incr = tpower * sum;
            if (k == kLonIndex) incr = fmod(incr, kTwoPi);
            sphere[k] += incr;
            tpower *= t;
        }
    }

    return sphere;
}

// Heliocentric ecliptic spherical -> heliocentric ecliptic rectangular, in the VSOP87 frame.
Vector3 VsopSphereToRect(double lon, double lat, double radius)
{
    const double rCosLat = radius * cos(lat);
    const double cosLon = cos(lon);
    const double sinLon = sin(lon);

    Vector3 pos;
    pos.x = rCosLat * cosLon;
    pos.y = rCosLat * sinLon;
    pos.z = radius * sin(lat);
    return pos;
}

// VSOP87's dynamical ecliptic and equinox of J2000 -> the FK5/J2000 mean EQUATOR and equinox
// (EQJ). This is the standard VSOP87-to-FK5 rotation: the ~23.44° obliquity, plus the small
// frame bias between VSOP87's dynamical equinox and FK5's, written out as one matrix:
//
//     X          +1.000000000000  +0.000000440360  -0.000000190919     X
//     Y      =   -0.000000479966  +0.917482137087  -0.397776982902  ·  Y
//     Z  FK5      0.000000000000  +0.397776982902  +0.917482137087     Z  VSOP87A
//
// The zero in the bottom-left is the matrix's own, not a rounding: the bias is applied about two
// axes only. The nine products are written in the reference's order so the last bit is preserved.
Vector3 VsopRotate(const Vector3& ecl)
{
    Vector3 equ;
    equ.x = ecl.x + 0.000000440360 * ecl.y - 0.000000190919 * ecl.z;
    equ.y = -0.000000479966 * ecl.x + 0.917482137087 * ecl.y - 0.397776982902 * ecl.z;
    equ.z = 0.397776982902 * ecl.y + 0.917482137087 * ecl.z;
    return equ;
}

} // namespace

SolarSeries CalcEarthSeries(double millenniaTt)
{
    const VsopSphere sphere = VsopCoords(millenniaTt);

    SolarSeries out;
    out.lonRad = sphere[kLonIndex];
    out.latRad = sphere[kLatIndex];
    out.radiusAu = sphere[kRadIndex];
    return out;
}

double EarthLatitudeCorrection(double millenniaTt)
{
    return EvalCorrection(kEarthLatFix, millenniaTt);
}

double EarthLongitudeCorrection(double millenniaTt)
{
    return EvalCorrection(kEarthLonFix, millenniaTt);
}

Vector3 EarthHeliocentricEqj(double tt)
{
    const double t = tt / kDaysPerMillennium;
    const SolarSeries series = CalcEarthSeries(t);
    const double lon = series.lonRad + EarthLongitudeCorrection(t);
    const double lat = series.latRad + EarthLatitudeCorrection(t);
    const Vector3 ecl = VsopSphereToRect(lon, lat, series.radiusAu);
    return VsopRotate(ecl);
}

SolarEcliptic GeometricSunEcliptic(double tt)
{
    const Vector3 earthEqj = EarthHeliocentricEqj(tt);

    // Heliocentric Earth -> geocentric Sun. The two are the same vector pointing the other way;
    // there is no separate solar theory, and this negation is the whole of it.
    Vector3 sunEqj;
    sunEqj.x = -earthEqj.x;
    sunEqj.y = -earthEqj.y;
    sunEqj.z = -earthEqj.z;

    // EQJ -> EQM (precession) -> EQD (nutation) -> ECT (rotate by the TRUE obliquity).
    const Vector3 eqm = Precess(sunEqj, tt, PrecessDir::From2000);
    const Vector3 eqd = Nutate(eqm, tt, PrecessDir::From2000);
    const EarthTilt tilt = EarthTiltAt(tt);
    const EclipticCoords ect = EquatorialToEcliptic(eqd, tilt.tobl);

    SolarEcliptic out;
    out.lonDeg = ect.elon;
    out.latDeg = ect.elat;
    out.vecAu = ect.vec;
    // The Euclidean norm, written in the order the v1 funnel (sun/sunpos.cpp) has always summed
    // it, so that routing that funnel through this file cannot move its published distance.
    out.distAu = std::sqrt(ect.vec.x * ect.vec.x + ect.vec.y * ect.vec.y + ect.vec.z * ect.vec.z);
    return out;
}

SolarEcliptic ApparentSunEcliptic(double ut)
{
    // Light travel time. The Sun is seen where it was 1/c days ago, c in au/day: the correction
    // that makes this position APPARENT rather than geometric, and the one whose absence was
    // defect D2 / audit G9. Its size is the annual aberration, ≈20.5″.
    //
    // The subtraction happens in UT and Terrestrial Time is re-derived from the shifted UT, not
    // subtracted from directly — see the note in solar_series.h on why the transcription keeps
    // that structure rather than tidying it into a TT subtraction.
    const double adjustedUt = ut - 1.0 / kSpeedOfLightAuPerDay;
    const double adjustedTt = TerrestrialTimeDays(adjustedUt);

    return GeometricSunEcliptic(adjustedTt);
}

} // namespace mdc
