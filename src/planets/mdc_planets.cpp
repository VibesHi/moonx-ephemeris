// PLANETS module public surface: validation and unit conversion over mdc::planets (design: _analysis/16
// section 22).
#include "../mdc_planets.h"
#include "../api_common.h"
#include "../math/deltat.h"
#include "../math/utils.h"
#include "apparent.h"
#include "planet_data.h"
#include "stations.h"

namespace
{

using mdc::api::Bad;
using mdc::api::Ok;
using mdc::api::ValidTime;

// NAIF code -> series index (planet_data.h); -1 for anything that is not a published body.
int SeriesOf(int body)
{
    switch (body)
    {
    case 1:
        return mdc::planets::kMercury;
    case 2:
        return mdc::planets::kVenus;
    case 4:
        return mdc::planets::kMars;
    case 5:
        return mdc::planets::kJupiter;
    case 6:
        return mdc::planets::kSaturn;
    case 7:
        return mdc::planets::kUranus;
    case 8:
        return mdc::planets::kNeptune;
    case 9:
        return mdc::planets::kPluto;
    case 2002060:
        return mdc::planets::kChiron;
    default:
        return -1;
    }
}

// Terrestrial Time, days from J2000, of engine time t (the core's bridge and Delta-T).
double TtDays(double t)
{
    return mdc::TerrestrialTimeDays((t - mdc::kEngineEpochToUtSeconds) / 86400.0);
}

// Its inverse: the engine time whose TT is `tt`. Delta-T changes by under 1e-6 s per second, so the
// fixed point converges to rounding in three steps.
double EngineOfTt(double tt)
{
    double ut = tt;
    for (int i = 0; i < 4; ++i)
        ut -= mdc::TerrestrialTimeDays(ut) - tt;
    return ut * 86400.0 + mdc::kEngineEpochToUtSeconds;
}

} // namespace

extern "C"
{

    int mdcPlanetEcliptic(double t, int body, double* lonRad, double* latRad, double* distKm)
    {
        const int index = SeriesOf(body);
        mdc::planets::Apparent a{};
        if (!ValidTime(t) || index < 0 || !lonRad || !latRad || !distKm ||
            !mdc::planets::ApparentEcliptic(index, TtDays(t), a))
            return Bad();
        *lonRad = a.lonRad;
        *latRad = a.latRad;
        *distKm = a.distKm;
        return Ok();
    }

    int mdcPlanetLongitudeRate(double t, int body, double* rateRadPerDay)
    {
        const int index = SeriesOf(body);
        if (!ValidTime(t) || index < 0 || !rateRadPerDay) return Bad();
        return mdc::planets::LongitudeRate(index, TtDays(t), *rateRadPerDay) ? Ok() : Bad();
    }

    int mdcNextPlanetStation(double from, int body, double* when, int* kind)
    {
        const int index = SeriesOf(body);
        mdc::planets::Station s{};
        if (!ValidTime(from) || index < 0 || !when || !kind || !mdc::planets::NextStation(index, TtDays(from), s))
            return Bad();
        const double t = EngineOfTt(s.tt);
        if (!ValidTime(t)) return Bad();
        *when = t > from ? t : from + 1.0; // rounding across the Delta-T inversion never makes it "not after"
        *kind = s.retrograde ? 1 : 2;
        return Ok();
    }

    int mdcNextRetrogradeCycle(double from, int body, MdcRetrogradeCycle* cycle)
    {
        const int index = SeriesOf(body);
        mdc::planets::RetrogradeCycle c{};
        if (!ValidTime(from) || index < 0 || !cycle || !mdc::planets::NextRetrogradeCycle(index, TtDays(from), c))
            return Bad();
        MdcRetrogradeCycle out{};
        out.shadowStart = EngineOfTt(c.shadowStartTt);
        out.stationRetrograde = EngineOfTt(c.stationRetrogradeTt);
        out.stationDirect = EngineOfTt(c.stationDirectTt);
        out.shadowEnd = EngineOfTt(c.shadowEndTt);
        out.lonStationRetrograde = c.lonStationRetrogradeRad;
        out.lonStationDirect = c.lonStationDirectRad;
        if (!ValidTime(out.shadowStart) || !ValidTime(out.shadowEnd)) return Bad();
        *cycle = out;
        return Ok();
    }

    int mdcNextPlanetZodiacIngress(double from, int body, double* when, int* signEntered, int* retrograde)
    {
        const int index = SeriesOf(body);
        mdc::planets::Ingress g{};
        if (!ValidTime(from) || index < 0 || !when || !signEntered || !retrograde ||
            !mdc::planets::NextZodiacIngress(index, TtDays(from), g))
            return Bad();
        const double t = EngineOfTt(g.tt);
        if (!ValidTime(t)) return Bad();
        *when = t > from ? t : from + 1.0; // rounding across the Delta-T inversion never makes it "not after"
        *signEntered = g.sign;
        *retrograde = g.retrograde ? 1 : 0;
        return Ok();
    }

} // extern "C"
