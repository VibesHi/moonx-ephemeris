#include "lunar_series.h"
#include "../math/frames.h"
#include "../math/nutation.h"
#include "../math/utils.h"
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace mdc
{

namespace
{

// ---------------------------------------------------------------------------------------------
// Constants of the series.
//
// Spelled with the same literals the ephemeris this file is transcribed from uses, so that every
// expression below parses to the same double and the port is checkable by bit equality rather than
// by tolerance. (math/nutation.h says the same thing about the angle units, and explains why the
// duplication is deliberate until the vendored reference is retired.)
// ---------------------------------------------------------------------------------------------

// π to more digits than a double carries, so kTwoPi and kArcsecPerRad round to the intended value.
constexpr double kPi = 3.14159265358979323846;
// One full turn in radians. The series states its arguments in REVOLUTIONS; this converts them.
constexpr double kTwoPi = 2.0 * kPi;
// Arcseconds per radian, 3600 × 180 / π. The series tabulates its perturbations in arcseconds and
// its parallax in arcseconds, so this constant appears wherever the two unit systems meet.
constexpr double kArcsecPerRad = 3600.0 * 180.0 / kPi;

// ---------------------------------------------------------------------------------------------
// The DE441 correction (since 3.2.0; _analysis/16 section 21).
//
// The series' mean arguments are 1950s polynomials, so its error grows as a parabola away from
// J2000: 3 083" RMS in longitude at -2000...-1500 against JPL DE441, 12.8" at 1700. These rows are
// what the polynomials miss: offsets to l0, l, F and D, c1 T + c2 T^2 + c3 T^3 + c4 T^4 arcseconds
// (T in Julian centuries of TT), and a T^2 term for the eccentricity factor of the Sun's anomaly,
// which the series carries only as linear (Init, case 2). Fitted by Gauss-Newton to DE441's
// geocentric Moon over years -2000 ... +2997 in this library's own frame of date
// (tests/gen_de441_moon.sh, which pins the JPL files); nothing else in the series is changed.
// Measured residual per era: docs/moon-position.md section 7.
// ---------------------------------------------------------------------------------------------

// Rows l0, l, F, D; columns the coefficients of T, T^2, T^3, T^4, arcseconds.
// clang-format off
constexpr std::array<std::array<double, 4>, 4> kArgumentFix = {{
    {{ 9.445858672170e-01, -1.656604895237e+00, 1.128210453151e-02, -3.901251857090e-05}}, // l0
    {{-2.068925108647e-01, -1.799511324239e+00, 5.490278073170e-02, -2.283718796558e-04}}, // l
    {{-4.554925836670e+00, -1.662984131208e+00, 2.602130061260e-03, -1.826522047711e-05}}, // F
    {{ 1.280673772192e-01, -1.660978536482e+00, 1.108912608677e-02, -1.439900471665e-05}}, // D
}};
// clang-format on
// The eccentricity factor's T^2 coefficient. The Earth's own eccentricity polynomial implies about
// -7.6e-6 relative per century^2; the fit lands there independently.
constexpr double kEccentricityFixT2 = -7.545012912785e-06;

// Earth's equatorial radius, IERS Conventions (2010) / IAU: a = 6378.1366 km.
constexpr double kEarthEquatorialRadiusKm = 6378.1366;
// The same radius in au: the unit the sine-parallax converts distance into.
constexpr double kEarthEquatorialRadiusAu = kEarthEquatorialRadiusKm / kKmPerAu;

// ---------------------------------------------------------------------------------------------
// Working state of one evaluation.
//
// The layout follows the published Pascal routine (Montenbruck & Pfleger, *Astronomy on the
// Personal Computer*), including the names, so the code can be read side by side with the listing.
// It is a plain stack object: nothing here is shared, cached or global.
// ---------------------------------------------------------------------------------------------

// Multiples of each fundamental argument that the term tables reach: −6 … +6.
constexpr int kMaxMultiple = 6;
// Row index in co/si for multiple n is n + kMaxMultiple, which maps −6…+6 onto 0…12.
constexpr int kMultipleRows = 2 * kMaxMultiple + 1;
// The four fundamental arguments, indexed 1…4 as in the listing: 1 = l (Moon's mean anomaly),
// 2 = l′ (Sun's mean anomaly), 3 = F (argument of latitude), 4 = D (mean elongation).
constexpr int kArgCount = 4;

struct MoonContext
{
    double t;     // Julian centuries of Terrestrial Time from J2000
    double dgam;  // long-period correction to the latitude's inclination factor
    double dlam;  // accumulated perturbation in longitude, arcseconds
    double n;     // accumulated N term of the latitude, arcseconds
    double gam1c; // accumulated perturbation in the latitude's amplitude, arcseconds
    double sinpi; // accumulated sine parallax, arcseconds
    double l0;    // Moon's mean longitude, radians
    double l;     // Moon's mean anomaly, radians
    double ls;    // Sun's mean anomaly, radians
    double f;     // Moon's argument of latitude, radians
    double d;     // mean elongation of the Moon from the Sun, radians
    double s;     // F plus the perturbation in latitude, radians
    double dl0;   // long-period corrections to l0, l, ls, f and d, arcseconds
    double dl;
    double dls;
    double df;
    double dd;
    double ds;
    // cos and sin of every needed integer multiple of the four arguments. The published routine
    // declares these as ARRAY[-6..6, 1..4]; Co()/Si() below are that Pascal indexing written out.
    std::array<std::array<double, kArgCount>, kMultipleRows> co;
    std::array<std::array<double, kArgCount>, kMultipleRows> si;
};

double& Co(MoonContext& ctx, int multiple, int arg)
{
    return ctx.co[multiple + kMaxMultiple][arg - 1];
}

double& Si(MoonContext& ctx, int multiple, int arg)
{
    return ctx.si[multiple + kMaxMultiple][arg - 1];
}

double Co(const MoonContext& ctx, int multiple, int arg)
{
    return ctx.co[multiple + kMaxMultiple][arg - 1];
}

double Si(const MoonContext& ctx, int multiple, int arg)
{
    return ctx.si[multiple + kMaxMultiple][arg - 1];
}

// Fractional part; the series' arguments are accumulated in revolutions and reduced with this.
double Frac(double x)
{
    return x - floor(x);
}

// Angle-sum identity: (c, s) = cos/sin of (angle1 + angle2), given cos/sin of each. This is how
// the multiples in the co/si tables are built and how a term's argument p·l + q·l′ + r·F + s·D is
// assembled — no trigonometry is evaluated per term.
void AddThe(double c1, double s1, double c2, double s2, double& c, double& s)
{
    c = c1 * c2 - s1 * s2;
    s = s1 * c2 + c1 * s2;
}

// Sine of an angle given in REVOLUTIONS, not radians — the unit the long-period and planetary
// terms below are tabulated in.
double Sine(double phi)
{
    return sin(kTwoPi * phi);
}

// Long-period perturbations of the fundamental arguments (the "great inequalities": the Venus and
// Jupiter terms with periods of centuries, plus the long-period terms in the Moon's own theory).
// S1…S7 are seven long-period arguments in revolutions; the corrections DL0…DF are arcseconds and
// DGAM is dimensionless.
void LongPeriodic(MoonContext& ctx)
{
    const double t = ctx.t;

    const double s1 = Sine(0.19833 + 0.05611 * t);
    const double s2 = Sine(0.27869 + 0.04508 * t);
    const double s3 = Sine(0.16827 - 0.36903 * t);
    const double s4 = Sine(0.34734 - 5.37261 * t);
    const double s5 = Sine(0.10498 - 5.37899 * t);
    const double s6 = Sine(0.42681 - 0.41855 * t);
    const double s7 = Sine(0.14943 - 5.37511 * t);

    ctx.dl0 = 0.84 * s1 + 0.31 * s2 + 14.27 * s3 + 7.26 * s4 + 0.28 * s5 + 0.24 * s6;
    ctx.dl = 2.94 * s1 + 0.31 * s2 + 14.27 * s3 + 9.34 * s4 + 1.12 * s5 + 0.83 * s6;
    ctx.dls = -6.40 * s1 - 1.89 * s6;
    ctx.df = 0.21 * s1 + 0.31 * s2 + 14.27 * s3 - 88.70 * s4 - 15.30 * s5 + 0.24 * s6 - 1.86 * s7;
    ctx.dd = ctx.dl0 - ctx.dls;
    ctx.dgam = -3332E-9 * Sine(0.59734 - 5.37261 * t) - 539E-9 * Sine(0.35498 - 5.37899 * t) -
               64E-9 * Sine(0.39943 - 5.37511 * t);
}

// Mean arguments at time T, plus the cos/sin tables of their multiples.
//
// The five polynomials are the mean elements in REVOLUTIONS from the Improved Lunar Ephemeris:
//   l0 (mean longitude)   0.60643382 + 1336.85522467 T − 0.00000313 T²
//   l  (mean anomaly)     0.37489701 + 1325.55240982 T + 0.00002565 T²
//   l′ (Sun's anomaly)    0.99312619 +   99.99735956 T − 0.00000044 T²
//   F  (arg. of latitude) 0.25909118 + 1342.22782980 T − 0.00000892 T²
//   D  (elongation)       0.82736186 + 1236.85308708 T − 0.00000397 T²
// each with its long-period correction from LongPeriodic added in arcseconds.
//
// The per-argument FAC values are the empirical scale factors the theory applies to the amplitudes
// of each argument's harmonics; MAX is how far the term tables reach in that argument.
void Init(MoonContext& ctx, const LunarArgumentOffsets& offsets)
{
    const double t = ctx.t;
    const double t2 = t * t;

    ctx.dlam = 0;
    ctx.ds = 0;
    ctx.gam1c = 0;
    // Mean sine parallax of the Moon, arcseconds; the periodic terms perturb it from here.
    ctx.sinpi = 3422.7000;
    LongPeriodic(ctx);
    ctx.l0 = kTwoPi * Frac(0.60643382 + 1336.85522467 * t - 0.00000313 * t2) + ctx.dl0 / kArcsecPerRad;
    ctx.l = kTwoPi * Frac(0.37489701 + 1325.55240982 * t + 0.00002565 * t2) + ctx.dl / kArcsecPerRad;
    ctx.ls = kTwoPi * Frac(0.99312619 + 99.99735956 * t - 0.00000044 * t2) + ctx.dls / kArcsecPerRad;
    ctx.f = kTwoPi * Frac(0.25909118 + 1342.22782980 * t - 0.00000892 * t2) + ctx.df / kArcsecPerRad;
    ctx.d = kTwoPi * Frac(0.82736186 + 1236.85308708 * t - 0.00000397 * t2) + ctx.dd / kArcsecPerRad;
    // The offsets, after the published expressions so that zero offsets leave them exactly as they were.
    ctx.l0 += offsets.l0;
    ctx.l += offsets.l;
    ctx.f += offsets.f;
    ctx.d += offsets.d;

    for (int arg = 1; arg <= kArgCount; ++arg)
    {
        double angle;
        double fac;
        int maxMultiple;

        switch (arg)
        {
        case 1:
            angle = ctx.l;
            maxMultiple = 4;
            fac = 1.000002208;
            break;
        case 2:
            angle = ctx.ls;
            maxMultiple = 3;
            fac = 0.997504612 - 0.002495388 * t + offsets.e;
            break;
        case 3:
            angle = ctx.f;
            maxMultiple = 4;
            fac = 1.000002708 + 139.978 * ctx.dgam;
            break;
        default:
            angle = ctx.d;
            maxMultiple = 6;
            fac = 1.0;
            break;
        }

        Co(ctx, 0, arg) = 1.0;
        Co(ctx, 1, arg) = cos(angle) * fac;
        Si(ctx, 0, arg) = 0.0;
        Si(ctx, 1, arg) = sin(angle) * fac;

        // Multiples 2…MAX by repeated angle addition, so each is built from the one before it.
        for (int j = 2; j <= maxMultiple; ++j)
            AddThe(Co(ctx, j - 1, arg), Si(ctx, j - 1, arg), Co(ctx, 1, arg), Si(ctx, 1, arg),
                   Co(ctx, j, arg), Si(ctx, j, arg));

        // Negative multiples: cosine is even, sine is odd.
        for (int j = 1; j <= maxMultiple; ++j)
        {
            Co(ctx, -j, arg) = Co(ctx, j, arg);
            Si(ctx, -j, arg) = -Si(ctx, j, arg);
        }
    }
}

// cos and sin of one term's argument p·l + q·l′ + r·F + s·D, assembled from the tables.
void Term(const MoonContext& ctx, int p, int q, int r, int s, double& x, double& y)
{
    const std::array<int, kArgCount> multiples = {p, q, r, s};

    x = 1.0;
    y = 0.0;

    for (int k = 0; k < kArgCount; ++k)
    {
        if (multiples[k] != 0)
        {
            AddThe(x, y, Co(ctx, multiples[k], k + 1), Si(ctx, multiples[k], k + 1), x, y);
        }
    }
}

// One periodic term of the solar (main problem) perturbations, contributing to all four series at
// once: longitude and the latitude's S component from its sine, the latitude amplitude and the
// sine parallax from its cosine. Coefficients are in arcseconds.
void AddSol(MoonContext& ctx, double coeffl, double coeffs, double coeffg, double coeffp, int p, int q, int r,
            int s)
{
    double x;
    double y;

    Term(ctx, p, q, r, s, x, y);
    ctx.dlam += coeffl * y;
    ctx.ds += coeffs * y;
    ctx.gam1c += coeffg * x;
    ctx.sinpi += coeffp * x;
}

// One term of the latitude's N component, in arcseconds.
void AddN(MoonContext& ctx, double coeffn, int p, int q, int r, int s)
{
    double x;
    double y;

    Term(ctx, p, q, r, s, x, y);
    ctx.n += coeffn * y;
}

// The N component of the latitude: ten terms in the argument of latitude (r = 1 throughout), which
// the Improved Lunar Ephemeris keeps separate from the main S series.
void SolarN(MoonContext& ctx)
{
    ctx.n = 0.0;
    // Columns: the coefficient in arcseconds, then the multipliers p, q, r, s. Aligned and
    // format-exempt for the same reason as the AddSol table above.
    // clang-format off
    AddN(ctx, -526.069,  0,  0, 1, -2);
    AddN(ctx,   -3.352,  0,  0, 1, -4);
    AddN(ctx,  +44.297, +1,  0, 1, -2);
    AddN(ctx,   -6.000, +1,  0, 1, -4);
    AddN(ctx,  +20.599, -1,  0, 1,  0);
    AddN(ctx,  -30.598, -1,  0, 1, -2);
    AddN(ctx,  -24.649, -2,  0, 1,  0);
    AddN(ctx,   -2.000, -2,  0, 1, -2);
    AddN(ctx,  -22.571,  0, +1, 1, -2);
    AddN(ctx,  +10.985,  0, -1, 1, -2);
    // clang-format on
}

// Direct planetary perturbations of the Moon's longitude: eleven terms whose arguments are
// long-period combinations involving Venus and Jupiter, given in revolutions and arcseconds.
void Planetary(MoonContext& ctx)
{
    const double t = ctx.t;

    ctx.dlam += +0.82 * Sine(0.7736 - 62.5512 * t) + 0.31 * Sine(0.0466 - 125.1025 * t) +
                0.35 * Sine(0.5785 - 25.1042 * t) + 0.66 * Sine(0.4591 + 1335.8075 * t) +
                0.64 * Sine(0.3130 - 91.5680 * t) + 1.14 * Sine(0.1480 + 1331.2898 * t) +
                0.21 * Sine(0.5918 + 1056.5859 * t) + 0.44 * Sine(0.5784 + 1322.8595 * t) +
                0.24 * Sine(0.2275 - 5.7374 * t) + 0.28 * Sine(0.2965 + 2.6929 * t) +
                0.33 * Sine(0.3132 + 6.3368 * t);
}

} // namespace

LunarArgumentOffsets LunarArgumentCorrection(double centuriesTt)
{
    const double t = centuriesTt;
    const auto offset = [t](std::size_t arg)
    {
        const std::array<double, 4>& c = kArgumentFix[arg];
        return t * (c[0] + t * (c[1] + t * (c[2] + t * c[3]))) / kArcsecPerRad;
    };
    LunarArgumentOffsets out{};
    out.l0 = offset(0);
    out.l = offset(1);
    out.f = offset(2);
    out.d = offset(3);
    out.e = kEccentricityFixT2 * t * t;
    return out;
}

LunarSeries CalcLunarSeries(double centuriesTt, const LunarArgumentOffsets& offsets)
{
    MoonContext ctx = {};

    ctx.t = centuriesTt;
    Init(ctx, offsets);

    // The 104 solar (main problem) terms. Columns, in order: the coefficient in longitude, in the
    // latitude's S component, in the latitude amplitude Γ and in the sine parallax — all in
    // arcseconds — then the multipliers p, q, r, s of l, l′, F and D that form the argument.
    //
    // Laid out as a table on purpose, and exempted from clang-format for that reason: a mistyped
    // digit in 832 numbers is invisible in reflowed text and obvious in aligned columns. This is
    // the failure mode that produced defects D1 and G51 in this repository. The rows were emitted
    // mechanically from the reference implementation rather than retyped, and the oracle harness
    // re-checks every one of them against it over 400 000 samples.
    // clang-format off
    AddSol(ctx,    13.9020,    14.0600, -0.0010,   0.2607, 0,  0,  0,  4);
    AddSol(ctx,     0.4030,    -4.0100,  0.3940,   0.0023, 0,  0,  0,  3);
    AddSol(ctx,  2369.9120,  2373.3600,  0.6010,  28.2333, 0,  0,  0,  2);
    AddSol(ctx,  -125.1540,  -112.7900, -0.7250,  -0.9781, 0,  0,  0,  1);
    AddSol(ctx,     1.9790,     6.9800, -0.4450,   0.0433, 1,  0,  0,  4);
    AddSol(ctx,   191.9530,   192.7200,  0.0290,   3.0861, 1,  0,  0,  2);
    AddSol(ctx,    -8.4660,   -13.5100,  0.4550,  -0.1093, 1,  0,  0,  1);
    AddSol(ctx, 22639.5000, 22609.0700,  0.0790, 186.5398, 1,  0,  0,  0);
    AddSol(ctx,    18.6090,     3.5900, -0.0940,   0.0118, 1,  0,  0, -1);
    AddSol(ctx, -4586.4650, -4578.1300, -0.0770,  34.3117, 1,  0,  0, -2);
    AddSol(ctx,     3.2150,     5.4400,  0.1920,  -0.0386, 1,  0,  0, -3);
    AddSol(ctx,   -38.4280,   -38.6400,  0.0010,   0.6008, 1,  0,  0, -4);
    AddSol(ctx,    -0.3930,    -1.4300, -0.0920,   0.0086, 1,  0,  0, -6);
    AddSol(ctx,    -0.2890,    -1.5900,  0.1230,  -0.0053, 0,  1,  0,  4);
    AddSol(ctx,   -24.4200,   -25.1000,  0.0400,  -0.3000, 0,  1,  0,  2);
    AddSol(ctx,    18.0230,    17.9300,  0.0070,   0.1494, 0,  1,  0,  1);
    AddSol(ctx,  -668.1460,  -126.9800, -1.3020,  -0.3997, 0,  1,  0,  0);
    AddSol(ctx,     0.5600,     0.3200, -0.0010,  -0.0037, 0,  1,  0, -1);
    AddSol(ctx,  -165.1450,  -165.0600,  0.0540,   1.9178, 0,  1,  0, -2);
    AddSol(ctx,    -1.8770,    -6.4600, -0.4160,   0.0339, 0,  1,  0, -4);
    AddSol(ctx,     0.2130,     1.0200, -0.0740,   0.0054, 2,  0,  0,  4);
    AddSol(ctx,    14.3870,    14.7800, -0.0170,   0.2833, 2,  0,  0,  2);
    AddSol(ctx,    -0.5860,    -1.2000,  0.0540,  -0.0100, 2,  0,  0,  1);
    AddSol(ctx,   769.0160,   767.9600,  0.1070,  10.1657, 2,  0,  0,  0);
    AddSol(ctx,     1.7500,     2.0100, -0.0180,   0.0155, 2,  0,  0, -1);
    AddSol(ctx,  -211.6560,  -152.5300,  5.6790,  -0.3039, 2,  0,  0, -2);
    AddSol(ctx,     1.2250,     0.9100, -0.0300,  -0.0088, 2,  0,  0, -3);
    AddSol(ctx,   -30.7730,   -34.0700, -0.3080,   0.3722, 2,  0,  0, -4);
    AddSol(ctx,    -0.5700,    -1.4000, -0.0740,   0.0109, 2,  0,  0, -6);
    AddSol(ctx,    -2.9210,   -11.7500,  0.7870,  -0.0484, 1,  1,  0,  2);
    AddSol(ctx,     1.2670,     1.5200, -0.0220,   0.0164, 1,  1,  0,  1);
    AddSol(ctx,  -109.6730,  -115.1800,  0.4610,  -0.9490, 1,  1,  0,  0);
    AddSol(ctx,  -205.9620,  -182.3600,  2.0560,   1.4437, 1,  1,  0, -2);
    AddSol(ctx,     0.2330,     0.3600,  0.0120,  -0.0025, 1,  1,  0, -3);
    AddSol(ctx,    -4.3910,    -9.6600, -0.4710,   0.0673, 1,  1,  0, -4);
    AddSol(ctx,     0.2830,     1.5300, -0.1110,   0.0060, 1, -1,  0,  4);
    AddSol(ctx,    14.5770,    31.7000, -1.5400,   0.2302, 1, -1,  0,  2);
    AddSol(ctx,   147.6870,   138.7600,  0.6790,   1.1528, 1, -1,  0,  0);
    AddSol(ctx,    -1.0890,     0.5500,  0.0210,   0.0000, 1, -1,  0, -1);
    AddSol(ctx,    28.4750,    23.5900, -0.4430,  -0.2257, 1, -1,  0, -2);
    AddSol(ctx,    -0.2760,    -0.3800, -0.0060,  -0.0036, 1, -1,  0, -3);
    AddSol(ctx,     0.6360,     2.2700,  0.1460,  -0.0102, 1, -1,  0, -4);
    AddSol(ctx,    -0.1890,    -1.6800,  0.1310,  -0.0028, 0,  2,  0,  2);
    AddSol(ctx,    -7.4860,    -0.6600, -0.0370,  -0.0086, 0,  2,  0,  0);
    AddSol(ctx,    -8.0960,   -16.3500, -0.7400,   0.0918, 0,  2,  0, -2);
    AddSol(ctx,    -5.7410,    -0.0400,  0.0000,  -0.0009, 0,  0,  2,  2);
    AddSol(ctx,     0.2550,     0.0000,  0.0000,   0.0000, 0,  0,  2,  1);
    AddSol(ctx,  -411.6080,    -0.2000,  0.0000,  -0.0124, 0,  0,  2,  0);
    AddSol(ctx,     0.5840,     0.8400,  0.0000,   0.0071, 0,  0,  2, -1);
    AddSol(ctx,   -55.1730,   -52.1400,  0.0000,  -0.1052, 0,  0,  2, -2);
    AddSol(ctx,     0.2540,     0.2500,  0.0000,  -0.0017, 0,  0,  2, -3);
    AddSol(ctx,     0.0250,    -1.6700,  0.0000,   0.0031, 0,  0,  2, -4);
    AddSol(ctx,     1.0600,     2.9600, -0.1660,   0.0243, 3,  0,  0,  2);
    AddSol(ctx,    36.1240,    50.6400, -1.3000,   0.6215, 3,  0,  0,  0);
    AddSol(ctx,   -13.1930,   -16.4000,  0.2580,  -0.1187, 3,  0,  0, -2);
    AddSol(ctx,    -1.1870,    -0.7400,  0.0420,   0.0074, 3,  0,  0, -4);
    AddSol(ctx,    -0.2930,    -0.3100, -0.0020,   0.0046, 3,  0,  0, -6);
    AddSol(ctx,    -0.2900,    -1.4500,  0.1160,  -0.0051, 2,  1,  0,  2);
    AddSol(ctx,    -7.6490,   -10.5600,  0.2590,  -0.1038, 2,  1,  0,  0);
    AddSol(ctx,    -8.6270,    -7.5900,  0.0780,  -0.0192, 2,  1,  0, -2);
    AddSol(ctx,    -2.7400,    -2.5400,  0.0220,   0.0324, 2,  1,  0, -4);
    AddSol(ctx,     1.1810,     3.3200, -0.2120,   0.0213, 2, -1,  0,  2);
    AddSol(ctx,     9.7030,    11.6700, -0.1510,   0.1268, 2, -1,  0,  0);
    AddSol(ctx,    -0.3520,    -0.3700,  0.0010,  -0.0028, 2, -1,  0, -1);
    AddSol(ctx,    -2.4940,    -1.1700, -0.0030,  -0.0017, 2, -1,  0, -2);
    AddSol(ctx,     0.3600,     0.2000, -0.0120,  -0.0043, 2, -1,  0, -4);
    AddSol(ctx,    -1.1670,    -1.2500,  0.0080,  -0.0106, 1,  2,  0,  0);
    AddSol(ctx,    -7.4120,    -6.1200,  0.1170,   0.0484, 1,  2,  0, -2);
    AddSol(ctx,    -0.3110,    -0.6500, -0.0320,   0.0044, 1,  2,  0, -4);
    AddSol(ctx,     0.7570,     1.8200, -0.1050,   0.0112, 1, -2,  0,  2);
    AddSol(ctx,     2.5800,     2.3200,  0.0270,   0.0196, 1, -2,  0,  0);
    AddSol(ctx,     2.5330,     2.4000, -0.0140,  -0.0212, 1, -2,  0, -2);
    AddSol(ctx,    -0.3440,    -0.5700, -0.0250,   0.0036, 0,  3,  0, -2);
    AddSol(ctx,    -0.9920,    -0.0200,  0.0000,   0.0000, 1,  0,  2,  2);
    AddSol(ctx,   -45.0990,    -0.0200,  0.0000,  -0.0010, 1,  0,  2,  0);
    AddSol(ctx,    -0.1790,    -9.5200,  0.0000,  -0.0833, 1,  0,  2, -2);
    AddSol(ctx,    -0.3010,    -0.3300,  0.0000,   0.0014, 1,  0,  2, -4);
    AddSol(ctx,    -6.3820,    -3.3700,  0.0000,  -0.0481, 1,  0, -2,  2);
    AddSol(ctx,    39.5280,    85.1300,  0.0000,  -0.7136, 1,  0, -2,  0);
    AddSol(ctx,     9.3660,     0.7100,  0.0000,  -0.0112, 1,  0, -2, -2);
    AddSol(ctx,     0.2020,     0.0200,  0.0000,   0.0000, 1,  0, -2, -4);
    AddSol(ctx,     0.4150,     0.1000,  0.0000,   0.0013, 0,  1,  2,  0);
    AddSol(ctx,    -2.1520,    -2.2600,  0.0000,  -0.0066, 0,  1,  2, -2);
    AddSol(ctx,    -1.4400,    -1.3000,  0.0000,   0.0014, 0,  1, -2,  2);
    AddSol(ctx,     0.3840,    -0.0400,  0.0000,   0.0000, 0,  1, -2, -2);
    AddSol(ctx,     1.9380,     3.6000, -0.1450,   0.0401, 4,  0,  0,  0);
    AddSol(ctx,    -0.9520,    -1.5800,  0.0520,  -0.0130, 4,  0,  0, -2);
    AddSol(ctx,    -0.5510,    -0.9400,  0.0320,  -0.0097, 3,  1,  0,  0);
    AddSol(ctx,    -0.4820,    -0.5700,  0.0050,  -0.0045, 3,  1,  0, -2);
    AddSol(ctx,     0.6810,     0.9600, -0.0260,   0.0115, 3, -1,  0,  0);
    AddSol(ctx,    -0.2970,    -0.2700,  0.0020,  -0.0009, 2,  2,  0, -2);
    AddSol(ctx,     0.2540,     0.2100, -0.0030,   0.0000, 2, -2,  0, -2);
    AddSol(ctx,    -0.2500,    -0.2200,  0.0040,   0.0014, 1,  3,  0, -2);
    AddSol(ctx,    -3.9960,     0.0000,  0.0000,   0.0004, 2,  0,  2,  0);
    AddSol(ctx,     0.5570,    -0.7500,  0.0000,  -0.0090, 2,  0,  2, -2);
    AddSol(ctx,    -0.4590,    -0.3800,  0.0000,  -0.0053, 2,  0, -2,  2);
    AddSol(ctx,    -1.2980,     0.7400,  0.0000,   0.0004, 2,  0, -2,  0);
    AddSol(ctx,     0.5380,     1.1400,  0.0000,  -0.0141, 2,  0, -2, -2);
    AddSol(ctx,     0.2630,     0.0200,  0.0000,   0.0000, 1,  1,  2,  0);
    AddSol(ctx,     0.4260,     0.0700,  0.0000,  -0.0006, 1,  1, -2, -2);
    AddSol(ctx,    -0.3040,     0.0300,  0.0000,   0.0003, 1, -1,  2,  0);
    AddSol(ctx,    -0.3720,    -0.1900,  0.0000,  -0.0027, 1, -1, -2,  2);
    AddSol(ctx,     0.4180,     0.0000,  0.0000,   0.0000, 0,  0,  4,  0);
    AddSol(ctx,    -0.3300,    -0.0400,  0.0000,   0.0000, 3,  0,  2,  0);
    // clang-format on

    SolarN(ctx);
    Planetary(ctx);

    // Latitude argument: F plus the accumulated perturbation, converted from arcseconds.
    ctx.s = ctx.f + ctx.ds / kArcsecPerRad;

    // Latitude in arcseconds. 18518.511″ + 1.189″ is the Moon's mean inclination amplitude (with
    // the theory's correction), scaled by the same inclination factor Init applies to F, and
    // −6.24 sin 3S is the third-harmonic term. N carries the ten SolarN terms.
    const double latSeconds =
        (1.000002708 + 139.978 * ctx.dgam) * (18518.511 + 1.189 + ctx.gam1c) * sin(ctx.s) -
        6.24 * sin(3 * ctx.s) + ctx.n;

    LunarSeries out;

    out.lonRad = kTwoPi * Frac((ctx.l0 + ctx.dlam / kArcsecPerRad) / kTwoPi);
    out.latRad = latSeconds * (kDegToRad / 3600.0);
    // Distance from the sine parallax: r = a_earth / sin π. The 0.999953253 factor converts the
    // series' parallax, which is referred to a slightly different constant of sine parallax, to
    // the Earth's equatorial radius used here.
    out.distAu = (kArcsecPerRad * kEarthEquatorialRadiusAu) / (0.999953253 * ctx.sinpi);

    return out;
}

LunarSeries MoonBeforeNutation(double tt)
{
    const double t = tt / 36525.0, u = (t + 15.0) / 25.0;
    auto series = CalcLunarSeries(t, LunarArgumentCorrection(t));
    double dl = 0, db = 0, dr = 0;
#include "lunar_fit.inc"
    series.lonRad += dl * kArcsecToRad;
    series.latRad += db * kArcsecToRad;
    series.distAu += dr / kKmPerAu;
    return series;
}

MoonEcliptic EclipticGeoMoon(double tt)
{
    const auto m = MoonBeforeNutation(tt);
    double dp, de;
    PositionNutation(tt, dp, de);
    return {360.0 * Frac((m.lonRad + dp * kArcsecToRad) / kTwoPi), m.latRad * kRadToDeg, m.distAu};
}

MoonEcliptic EclipticGeoMoon(double tt, const LunarArgumentOffsets& offsets)
{
    // The series produces ecliptic coordinates of the MEAN equinox of date (ECM).
    const LunarSeries series = CalcLunarSeries(tt / 36525.0, offsets);

    // ECM spherical -> ECM Cartesian.
    const double distCosLat = series.distAu * cos(series.latRad);
    Vector3 ecm;
    ecm.x = distCosLat * cos(series.lonRad);
    ecm.y = distCosLat * sin(series.lonRad);
    ecm.z = series.distAu * sin(series.latRad);

    const EarthTilt tilt = EarthTiltAt(tt);

    // ECM -> EQM (mean obliquity) -> EQD (add nutation) -> ECT (true obliquity).
    const Vector3 eqm = EclipticToEquatorial(tilt.mobl, ecm);
    const Vector3 eqd = Rotate(NutationRot(tilt, PrecessDir::From2000), eqm);
    const EclipticCoords ect = EquatorialToEcliptic(eqd, tilt.tobl);

    MoonEcliptic out;

    out.lonDeg = ect.elon;
    out.latDeg = ect.elat;
    // A rotation does not change a length: the series' own distance is the answer.
    out.distAu = series.distAu;

    return out;
}

} // namespace mdc
