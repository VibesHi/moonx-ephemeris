# Reference standard and conventions (NORMATIVE)

What this library computes, which published authority it reproduces, and where it deliberately
stops. This page is normative: a change that breaks a statement here is a breaking change even if
every test passes, and any claim elsewhere in the repository that contradicts it is a defect.

It exists because of a specific failure. On 2026-09-03 an analysis concluded that the engine
carried a large positional systematic, and recommended a change on that basis. It was wrong: the
residual belonged to a *convention* embedded in the reference data, not to our positions. Nobody
could tell, because the repository had never written down which convention it targets. Now it has.

## 1. The reference standard

**The United States Naval Observatory's Astronomical Applications data** (`aa.usno.navy.mil`) is
the authority this library reproduces:

| quantity | endpoint | what we keep |
|---|---|---|
| phase instants | `/api/moon/phases/year` | `tests/goldens/usno_phases.h` — 595 rows, 1997 + 2020–2030 |
| rise/set | `/api/rstt/oneday` | `tests/goldens/usno_riseset.h` — 5 locations × 8 dates, tz = 0 |

USNO computes from the JPL Development Ephemerides. We do not: we use a truncated model whose
agreement with USNO is *measured*, never assumed ([accuracy.md](accuracy.md)).

A second, weaker reference is used for verification only, never for truth: the
[astronomy-engine](https://github.com/cosinekitty/astronomy) sources, compiled as an oracle in the
test suite. It settles "does our implementation compute what we intended", not "is the intention
right".

## 2. The definitions we reproduce, in USNO's own words

- **Phases.** *"the phases New Moon, First Quarter, Full Moon, and Last Quarter are defined to occur
  when the excess of the apparent ecliptic (celestial) longitude of the Moon over that of the Sun is
  0, 90, 180, and 270 degrees, respectively"* — geocentric, and therefore independent of the
  observer's location. We solve exactly this quantity. We do **not** use the geometric
  (aberration-free) longitude difference, which lands about 40 s late.
- **Rise/set.** *"the geometric zenith distance of center of the Sun is 90.8333 degrees"* — 50′
  below the horizon, being 34′ of mean horizontal refraction plus the 16′ mean solar semidiameter,
  i.e. the apparent **upper limb** at the horizon. For the Moon the same refraction applies with its
  own, distance-dependent semidiameter, and USNO notes the Moon's centre is then *"5 to 10
  arcminutes above the observer's geocentric horizon"*. We implement the topocentric form of that.
- **Age of the Moon.** *"the time counted from New Moon"* — elapsed time, not a rescaled elongation.
- **Illuminated fraction.** The lit fraction of the apparent disc, computed from the phase angle —
  not from the ecliptic longitude difference.

Sources fetched 2026-09-02/03: `aa.usno.navy.mil/faq/moon_phases`, `/faq/RST_defs`, `/faq/crescent`.

## 3. Time scales, stated exactly

- **Input.** All public times are seconds since the consumer J2000 epoch, 2000-01-01T11:58:56Z.
  That instant is J2000.0 TT expressed in the UTC of 1999–2005, when `TT − UTC` was exactly
  64.184 s. Elapsed time from it is UTC-based.
- **Positions** are evaluated at Terrestrial Time, reached with the **Espenak/Meeus ΔT model**
  (NASA's *Five Millennium Canon of Solar Eclipses*).
- **Sidereal time** is a function of UT, and is fed the UTC-based value. The residual is DUT1:
  +0.074 s today, bounded by ±0.9 s for as long as leap seconds exist.

### The ΔT convention — deliberate, measured, and the thing that misled us

`TT − UTC` is exactly knowable from the leap-second count (69.184 s since 2017, per IERS Bulletin
C). The Espenak/Meeus model does **not** reproduce it: it reads +5.9 s high in 2026 and +23.8 s
high by 2050. Substituting the exact value is therefore the obvious "fix", **and it makes agreement
with published almanacs worse.** Measured, varying only the ΔT source, against USNO data spanning
ninety years — including years deliberately outside our golden file:

| era | with the Espenak/Meeus model | with exact `TT − UTC` |
|---|---|---|
| 1960 | +3.01 s | +3.01 s |
| 1980 | −2.80 s | −3.05 s |
| 1997 | −5.18 s | −5.25 s |
| 2020–2024 | +3.52 s | +7.32 s |
| 2025–2030 | +5.34 s | +12.48 s |
| 2050 | **−0.60 s** | **+24.17 s** |

With the model the bias oscillates inside ±5 s across ninety years with no trend. With the exact
value it is identical before ~2005 and then diverges monotonically. **USNO's published times embed
a ΔT consistent with the same model** — for past dates ΔT is measured and everyone agrees; for
future dates nobody can know it, so it is predicted, and we predict it the same way.

**Therefore: this library targets the published-almanac instant, not the physical instant.** For
past and near dates the two are the same to under a second. For distant future dates they diverge
by the ΔT prediction error — about 24 s by 2050 — and that divergence is inherent to publishing a
future almanac time, not a defect in either engine. A consumer who needs the physical instant
rather than the published one needs a different contract; none has asked, and
[_analysis/10-delta-t.md](../_analysis/10-delta-t.md) records how it would be offered.

## 4. What this library does not claim

- **Not a positional ephemeris of record.** Our agreement with USNO is measured on *event times*
  and on a small number of position spot-checks. A direct comparison against JPL Horizons has never
  been run (acceptance criterion 2 of [_analysis/02-fix-plan.md](../_analysis/02-fix-plan.md),
  still outstanding). Until it is, no arcsecond-level positional claim is authorised here.
- **Not sub-second on event times.** The published oracle is minute-rounded; our own agreement is
  measured in seconds.
- **Not valid outside its declared domain** (about years −2000…+3000): outside it every entry point
  returns `ArgumentRange` rather than a number no one has verified.
- **Not a topocentric position service.** The Moon's parallax correction is altitude-only on a
  spherical Earth (measured error ≤0.54′ above the horizon); topocentric azimuth is not corrected
  (≤0.20′); solar parallax (8.8″) is not applied.

## 5. How accuracy claims must be made here

1. **Measure against the reference standard**, or against a compiled oracle, or cite a published
   source read at the time of writing. Nothing rests on recollection.
2. **State the comparison method.** Event-time errors are RAW (against USNO's published instant) or
   ROUNDED (after rounding ours to the minute, which is what decides "minute-exact"). The two differ;
   a figure without its method is not a figure.
3. **Do not attribute a discrepancy without testing the attribution outside the goldens' span.**
   The goldens cover 1997 and 2020–2030 — enough to measure accuracy, far too narrow to locate its
   cause, because hypotheses differing only in slope look identical over thirty years. The USNO API
   answers for any year; there is no excuse. This rule exists because it was broken.
4. **Another codebase's output is not evidence.** Not a fork of this engine, not a competing app.
   Only a published authority, or a measurement made here.
