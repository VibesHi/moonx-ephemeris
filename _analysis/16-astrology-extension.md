# Astrology extension: planets, stations, eclipses, chart math (plan, revision 2)

Status: **Phase 2 code complete and reviewed (2026-10-21, §24); the owner's review follows.** Plan revision 2.1 with the owner's decisions (§10–§12);
the astro module's nutation and sidereal time (§13), chart angles and houses (§14), ayanamsa and
lunar nodes (§15), Sun / sidereal longitude crossings (§16), aspects (§17) and eclipses (§18) have landed: the astro
module is complete. The core's DE441 corrections have landed too (§19 Sun latitude, §20 Sun longitude, §21 Moon),
and so have the planets module (§22) and Chiron (§23). A review pass before the owner's fixed 53
findings (§24). Branch
`feat/astrology-extension`, from `master` `efae30d` (3.1.0).

**Why there is a revision 2.** Revision 1 (`c2cd61c`) used astronomy-engine as both oracle and
default algorithm. On 2026-10-20 the owner ruled that another program's output is **never
evidence**. References must be the authorities the world uses — JPL, IAU SOFA / IERS,
USNO, IMCCE, NASA, the national almanac offices, the Indian Astronomical Ephemeris. They are taken
as golden sets at maximum detail. Algorithms are either theirs, or something more efficient shown,
by measurement, to reproduce their numbers. This revision rebuilds the plan on that rule:

| | role in this revision |
|---|---|
| reference for each quantity | §1 |
| frame check, now against USNO and SOFA | §0.4 |
| algorithm candidates, judged against those references | §2 |
| what the owner must approve or request | §4 |

astronomy-engine keeps exactly one role, the one it already has in `tests/`: a transcription check
for code this library already ported from it. §0.8 records the revision 1 measurements against DE441.

Rigs: [16-probes/](16-probes/README.md). Every number was measured in this session or is quoted
from a source fetched in it. §8 says which quotes came from the research agents without being
re-fetched.

---

## 0. Phase 0 record

### 0.1 Read

The library's contract and docs at `efae30d` (3.1.0), this branch's base.

### 0.2 Time scale

The library converts Unix time (UTC) to engine seconds via `t = unix − 946727936`,
i.e. UT = (t − 64)/86400.

### 0.3 Initial scope

| area | quantity |
|---|---|
| A, planets | Mercury–Pluto apparent ecliptic longitude of date |
| B, stations and shadows | changes of sign of the longitude rate and crossings of the station longitudes |
| C, eclipses | kind and instant of greatest eclipse |
| D, chart math | obliquity, nutation, sidereal time, Ascendant and MC, Placidus, Porphyry and Whole Sign houses, polar fallback, Lahiri ayanamsa and mean lunar node |
| F, crossings | Sun sign ingresses and the Moon crossings already served by `mdcNextMoonLongitude` |

### 0.4 Frame check against authorities

| output | frame (from `mdc.h`) | measured against an authority |
|---|---|---|
| `mdcSunEcliptic` | apparent, true ecliptic & equinox of date | JPL Horizons apparent λ: RMS **0.63″** 2020–2030. Outside the modern era see §0.5 |
| `mdcMoonEcliptic` | true of date, **no light-time** (G11) | JPL Horizons apparent λ: RMS **0.84″** 2020–2030, the omitted ≈0.7″ light-time inside it |
| `mdcGmst` / `mdcLmst` | **mean**, IAU 1982 GMST | vs USNO's sidereal-time service (`aa.usno.navy.mil/api/siderealtime`, UT1 input, 0.0001 s), 8 dates 1800–2050: GMST −0.036 s (1800) … +0.0001 s (2006) … +0.0085 s (2050). That is a **≈0.018 s/century drift** of IAU 1982 against USNO's IAU 2006 GMST, ≈0.5″ of RAMC at 1800. Against SOFA's `Gmst06` validation value (2006-01-01): +0.0020″ |
| equation of the equinoxes, library-native (5-term IAU 2000B Δψ × cos ε_true) | apparent | vs USNO EqE at the same 8 dates: worst **−0.160″** (1950), typically ≤ 0.1″. vs SOFA `Ee06a` (2006): +0.0019″ |
| mean obliquity (IAU 2006, `nutation.cpp`) | — | vs SOFA `Obl06` validation value: **difference exactly 0** at double precision |
| nutation (5-term IAU 2000B) | — | vs SOFA `Nut00a` (full IAU 2000A), 2006-01-01: Δψ +0.0025″, Δε **+0.0344″** |

The SOFA values are quoted from ERFA's `t_erfa_c.c`. ERFA states numerical identity with SOFA
2023-10-11; that file is a copy, so §4 asks to confirm the values against SOFA's own `t_sofa_c.c`.

**Consequences for chart math.**

1. Charts need apparent sidereal time. Mean and apparent ST differ by the equation of the
   equinoxes; in USNO's own values at these 8 dates that reaches 1.0975 s (16.5″ of RAMC,
   1900-03-01). By the Ascendant formula's sensitivity (revision 1), an RAMC error of that size moves
   the Ascendant by up to ≈ 45″ at 54°N and several arc-minutes near 65°.
2. With the library's own nutation, apparent ST agrees with USNO to ≤ 0.16″ over 1800–2050.
3. The IAU 1982 GMST drift is small in the modern era but grows linearly away from it. Whether chart
   math should use IAU 2006 GMST is decision D5.

### 0.5 A finding about the existing library: its Earth is off in latitude far from J2000

Rig: `compare_earth.py`, `sun_latitude_check.cpp`. The library's heliocentric Earth (the VSOP87
truncation in `src/sun/solar_series.cpp`) against DE441, every 10 days over the domain, ICRF frame.
Horizons 399 from 500@10. km:

| era | \|Δr\| RMS | radial RMS | transverse RMS |
|---|---|---|---|
| −2000…−1500 | 152 364 | 9 341 | **152 077** |
| −1000…−500 | 82 485 | 4 446 | 82 365 |
| 0…500 | 34 609 | 2 177 | 34 540 |
| 1000…1500 | 7 989 | 1 073 | 7 917 |
| 1500…2000 | 2 235 | 798 | 2 088 |
| 2000…2500 | 2 143 | 781 | 1 995 |
| 2500…3000 | 7 666 | 1 093 | 7 588 |
| 2020…2030 | 847 | 617 | 580 |

At four single epochs the error decomposes as follows (direction against DE441's geometric vector;
longitude against Horizons q31):

| epoch | direction | **latitude** | longitude |
|---|---|---|---|
| −2000 | 290″ | **+288.0″** | +70.7″ |
| −1000 | 102″ | **−99.4″** | +25.8″ |
| 2000 | 0.97″ | 0.00″ | −0.95″ |
| 3000 | 13.1″ | **−12.5″** | −0.37″ |

The longitude rows agree with the earlier Horizons comparison of solar longitude, so the published
`mdcSunEcliptic` longitude is unaffected. **The error is almost all ecliptic latitude**, which
`mdc.h` does not publish ("the model treats solar β ≡ 0").

It is not harmless:
- It enters every quantity built on the Sun's *direction* — elongation, phase angle, the Sun's
  altitude — and, at ancient dates, eclipse geometry, where 288″ is a large fraction of the Moon's
  ≈3 400″ parallax.
- **It would enter every geocentric planet.** Through the Earth's position alone, Venus at inferior
  conjunction (0.26 au) carries up to **10″ in 2020–2030** and ≈1 400″ at −2000.

**This task changes no existing number.** The finding is recorded for its own decision (D3b). The
planets cannot be built on this Earth (D3a).

### 0.6 Comparing over millennia needs a fixed frame

Horizons' q31 is "IAU76/80 ecliptic-of-date". This library's of-date frame is IAU 2006/2000B.
Measured (`precession_frames.cpp`), the mean ecliptic longitudes of date differ by −27.6″ at −2000,
−11.5″ at −1000, +2.1″ at 1000, −3.9″ at 3000. So **whole-domain comparisons are made in ICRF**
(Horizons q1 astrometric RA/Dec, or VECTORS), where no precession model enters. The library's own
precession and nutation are validated separately against SOFA (§0.4).

### 0.7 Sources for house tests

Phase 0 ruled out Swiss Ephemeris as a source of library code or data (AGPL/commercial).
The house tests can check the defining properties (§1). Using vectors from astro.com would
require human entry and Astrodienst's written consent (§4.3, D12).

### 0.8 Revision 1 measurements against DE441

`compare_planets.py` compared astronomy-engine 2.1.19 with JPL Horizons for Mercury–Pluto.
On daily samples in 2020–2030 the apparent longitudes differ by 1.3–12″ RMS (Neptune biased
by +12″). In the wide comparison of astrometric ICRF directions the differences reach 0.8°
(Saturn) and 1.2° (Pluto) at −2000. For the 2020–2030 stations, `stations.py` fitted a
quartic to each ephemeris's daily longitudes around each turn. The instants differ by 2–21 min RMS.

---

## 1. The reference standard per quantity

The analogue of conventions.md §1 (USNO for phases), one row per new quantity. "Golden" means the
dataset Phase 2 tests against, at the density stated.

| quantity | authority | golden dataset | access / terms |
|---|---|---|---|
| planet positions | **JPL DE441** (Park et al. 2021; "DE441 is recommended for analyzing historical data", span −13 200…+17 191; DE440 and DE441 agree to "less than 1 m" over DE440's 1550–2650 span; via research) | Horizons: apparent of date (q31) 1900–2100 daily, every planet; **astrometric ICRF (q1) and vectors across −2000…+3000**; frame chain validated vs SOFA | API, fetched freely. NAIF: kernels "may be downloaded and used by anyone". JPL FAQ: "No permissions are needed"; the data is public domain |
| stations | **NAOJ** (−2999…2999, to the minute, UT with stated ΔT) and **IMCCE** (1990–2009, TD). Both define a station by **right ascension**, as does the Astronomical Almanac's glossary. No official source publishes ecliptic-longitude stations | NAOJ every station of every planet, whole range (RA definition); ecliptic-longitude stations from dense DE441 (Horizons) | NAOJ: "freely available for re-publication or re-use", credit "(c) NAOJ" (via research). Definition text verified |
| eclipses | **NASA, Espenak & Meeus, Five Millennium Canons** (11 898 solar, 12 064 lunar, −1999…+3000 — exactly this library's domain) | `5MCSEcatalog.txt` (1 333 311 B) and `5MKLEcatalog.txt` (1 400 382 B): greatest eclipse in **TD**, ΔT, type incl. hybrid, gamma, magnitudes. Also the Besselian-element CSV (5.95 MB) | "Permission is freely granted to reproduce this data when accompanied by an acknowledgment" (verified). Download = owner's approval |
| sidereal time, nutation, obliquity, precession | **IAU SOFA** (2023-10-11) + **IERS Conventions 2010** + **USNO** | SOFA `t_sofa_c.c` validation values; USNO sidereal-time API 1800–2050 at 0.0001 s (GMST, GAST, EqE, local); IERS `FUNDARG.F` test case | SOFA licence permits derived works under renaming and attribution conditions. ERFA (BSD-3, SOFA-identical) as the compiled test-only oracle. Downloads = owner's approval |
| equinoxes / solstices | **USNO** | seasons API, 1700–2100, to the minute | verified for 2026 |
| Sun sign ingresses (k·30°) | no publisher | DE441-derived crossings (q31 dense, modern era; ICRF method outside it) | |
| Lahiri ayanamsa | **Indian Astronomical Ephemeris** (Positional Astronomy Centre, Kolkata); defining value from the 1955 Calendar Reform Committee report | IAE yearly tables | `IAE2026.zip` (4 173 212 B, via research). Download = owner's approval |
| mean lunar node | **IERS 2010 eq. 5.43** (Simon et al. 1994), the Ω `nutation.cpp` already evaluates | `FUNDARG.F` test value (OM = −0.5167379217231804489 rad at T = 0.07995893223819302, via research) | |
| true (osculating) node | **JPL DE441** | Horizons ELEMENTS, Moon (301) about Earth (500@399), J2000 ecliptic, TDB, rotated to the ecliptic of date | |
| house cusps, Ascendant, MC | **no numeric authority exists**; the definitions are published | defining-property tests on SOFA/USNO-validated inputs: the Ascendant at altitude 0 in the east; a Placidus cusp's hour angle = the stated fraction of its semi-arc; Porphyry's equal trisection | the community reference *service* (astro.com) forbids scripted access: "Access to the Astrodienst website via software applications or scripts is not permitted" (via research). Vectors from it need human entry and Astrodienst's written consent |
| Chiron | **JPL SBDB/Horizons**, which integrates small bodies only over "A.D. 1600 to A.D. 2500" (verified) | Horizons 1600–2500 | as planets |
| 13-sign boundaries (if in scope) | **IAU** (Delporte 1930; VizieR VI/49, B1875 and J2000) | ecliptic crossings computed from the boundary arcs | VizieR: free for scientific use, commercial "subject to rules depending of the origin" (via research) |

---

## 2. Algorithms, judged by measured agreement with §1

### 2.1 Planets, Mercury–Neptune

**Measured: a direct fit of DE441 is compact only for the slow planets.** Rigs: `cheb_spike2.py`,
`cheb_spike3.py`; per-segment Chebyshev fits, out-of-sample. Barycentric vectors are needed — the
heliocentric ones carry the Sun's reflex wobble and cost 3–5× more.

| body | size for ≤ 1″ geocentric, whole domain (doubles; float32 ≈ half) |
|---|---|
| Uranus | 40.2 KB |
| Neptune | 11.8 KB (0.72″) |
| Pluto | 21.9 KB (0.38″) — §2.2 |
| Mars | 184 KB **per 500 years** → ≈ 1.8 MB for the domain |
| Venus | 284 KB per 500 years → ≈ 2.8 MB |
| Earth–Moon barycentre | 218 KB per 500 years |
| Sun (SSB) | 117 KB per 500 years |
| Mercury | no fit reached 1″ within the spike's grid (≤ 256-day segments, degree ≤ 16) — a limit of the spike, not a bound |

So the inner planets and the Earth must come from an **analytical theory**. The trusted ones are
IMCCE's.

| theory | fitted to | published precision | size | terms |
|---|---|---|---|---|
| **VSOP2013** (Simon et al. 2013) | INPOP10a over 1890–2000 | heliocentric longitude over −4000…+8000 (README, via research): Mercury 0.20″, Venus 0.15″, EMB 1.01″, Mars 1.74″, Jupiter 4.47″, Saturn 11.73″, Uranus 2.45″, Neptune 1.27″. Over 0…4000: Jupiter 0.24″, Saturn 2.24″, Mars 1.28″ | complete series 272 360 (Mercury) – 350 513 (Saturn) terms per planet; 21 399 – 190 036 at a 1e-12 cut; 533 (Mercury) – 4 368 (Saturn) at 1e-8 | files `VSOP2013p1…p9.dat`, 13–39 MB each |
| **VSOP87** (Bretagnon & Francou 1988) | DE200 | "a precision of 1″ for 4000 years before and after J2000" (Mercury–Mars); "the same precision … for Jupiter and Saturn over 2000 years and for Uranus and Neptune over 6000 years" (verified) | versions A–E; files 0.2–2 MB (via research) | — |

Published precision is against INPOP10a or DE200, **not DE441**, and over spans that do not
match −2000…+3000. **The decisive measurement is ours to make:** the truncation curve (terms ↔ worst
error vs DE441, per planet, per era) at the error budget the owner sets (D1). It needs the IMCCE
files (§4.1).

Terms of use: IMCCE's legal notice says its content "may not, under any circumstances, be used or
reproduced without the explicit authorization of the IMCCE" (via research). **Embedding VSOP
coefficients needs IMCCE's permission (§4.2).**

Note: the library's existing Earth terms are VSOP87, inherited via astronomy-engine's MIT licence,
so the same question already applies to code that ships today.

**The Earth for the planets (D3a).** §0.5 rules out the library's current Earth for planets. The
planets need the Earth from the *same* theory (VSOP2013 EMB or VSOP87A Earth), with the Moon offset
from the library's lunar series where the EMB is used. The existing `mdcSunEcliptic` would then
differ slightly from the Sun implied by the planets' Earth: ≤ ~0.6″ in the modern era, more at the
edges. Measured in Phase 2 and documented, or removed by D3b.

### 2.2 Pluto

| option | covers | precision | size / cost | terms |
|---|---|---|---|---|
| **DE441 barycentric Chebyshev** (spike, `cheb_spike2.py`) | whole domain | ≤ 0.38″ | 21.9 KB (≈ 11 KB float32); ~µs per call | public domain (§4.2) |
| TOP2013 (IMCCE; also VSOP2013's `p9.dat`) | 0–4000 only ("valid up to the time span from 0 to 4000"); IMCCE's own Chebyshev files cover Pluto "only for the time interval [1500 3000]" | ≈ 0.8″ over 900–3100, ≈ 12″ over 0–4000 (via research) | 114 088 terms complete; 11 421 at 1e-8 | IMCCE permission |
| Goffin, Meeus & Steyaert 1986 | 1885–2099 only | 0.5″ | small | — |

Only DE441 covers −2000…0. **Recommendation: the DE441 fit.**

### 2.3 Stations and retrograde cycles

One solver for the sign change of a chosen coordinate's rate, two uses:

- **validation of solver + ephemeris against the official almanacs**: right-ascension stations
  against NAOJ, every planet, −2999…2999 (Mercury 2026 from NAOJ, verified: 02-25 16:46, 03-19
  19:46, 06-29 01:58, 07-23 17:14, 10-24 11:49, 11-13 09:15 UT, ΔT 69 s);
- **the published quantity**: ecliptic-longitude stations, what astrology means, against dense
  DE441.

RA and longitude stations are different instants. NAOJ gives 2026-02-25 16:46 UT for Mercury's
RA station. The corresponding longitude station falls on Feb 26 (06:49 TT in Horizons'
longitudes, `tests/goldens/horizons_stations.h`). Shadows are crossings of the station
longitudes, validated against DE441-derived crossings.

### 2.4 Eclipses

NASA's method is the reference (canon text, solar §1.2–1.5, via research):

- **greatest eclipse**: the solar shadow axis closest to the Earth's centre; the lunar Moon's centre
  closest to the umbral axis;
- **gamma** in Earth equatorial radii;
- **two lunar radii**: k = 0.2724880 for penumbral/partial contacts, k = 0.272281 for
  umbral/antumbral;
- **Danjon's** enlargement for lunar shadows, verified on shadow.html: "Rp = 1.01 * Pm + Ss + Ps",
  occulting layer 75 km;
- **hybrid**: the umbral vertex reaches the surface along part of an annular path ("Hybrid path
  begins total and ends annular", catalogue key).

NASA computed with VSOP87D (complete) + ELP-2000/82; this library has its own Sun/Moon. The plan
implements NASA's definitions and constants on the library's Sun and Moon (plus D3's Earth), and
measures against the full canons in **TD**, so ΔT drops out:
- per-eclipse Δt of greatest eclipse, Δgamma, Δmagnitude;
- a type confusion matrix;
- the edge cases NASA documents (Danjon flips 1988-03-03 and 2042-09-29; k-sensitive 1986-10-03).

### 2.5 Chart math

All formulas from SOFA/IERS publications, not from any library's code:

- **Sidereal time.** Option (a) the library's GMST (IAU 1982) + EqE: measured ≤ 0.04 s from USNO
  over 1800–2050, drifting 0.018 s/century. Option (b) IAU 2006 GMST (ERA-based, IERS 2010 eq.
  5.32), which is what USNO and SOFA compute. D5.
- **Nutation.** Option (a) keep the 5-term IAU 2000B: ≤ 0.16″ EqE vs USNO; Δε 0.034″ vs IAU 2000A.
  Option (b) the full IAU 2000B (77 terms, McCarthy & Luzum 2003, ≈ 1 mas from 2000A) for the new
  functions only. Option (c) IAU 2000A. Changing the shared nutation would move every existing
  position, so (b) or (c) would be new-function-only, with a documented sub-arcsecond
  inconsistency. D6.
- **Ascendant / MC / houses.** The spherical-astronomy definitions (Ascendant = the ecliptic point
  rising on the eastern horizon; MC = the ecliptic point on the meridian; Placidus = trisection of
  semi-arcs; Porphyry = trisection of quadrants; Whole Sign). Validated by the defining properties
  in §1; polar behaviour per D9.
- **Mean node**: IERS 2010 eq. 5.43 + Δψ (true equinox of date). **True node**: osculating, from
  the lunar series' position and velocity, against DE441 elements.
- **Ayanamsa**: the IAE's own definition and precession model, once the IAE is read (D7).

### 2.6 Sun crossings

`mdcNextSunLongitude` as in revision 1. Golden: USNO seasons 1700–2100 (minute) and DE441-derived
sign ingresses. A sidereal variant follows D7.

### 2.7 Chiron

Only JPL covers it, and only 1600–2500.
- (i) out of scope; **recommended for now**;
- (ii) a DE-style fit of Horizons over 1600–2500, `ArgumentRange` outside;
- (iii) an integrator from JPL elements: unmeasured, and the stateless-cost problem of revision 1's
  Pluto.

### 2.8 Not in the library

- **Aspects**: presentation rules with no authority.
- **The 13-sign table**: presentation. Fixed tropical boundaries drift ≈ 1.4°/century from
  the star-fixed IAU boundaries.

---

## 3. Proposed API (additive, `mdc.h` style, version 3.2.0)

Unchanged in shape from revision 1 (`c2cd61c` §2); only the sources behind it changed.
- **Planets**: `mdcPlanetEcliptic`, `mdcPlanetLongitudeRate` (NAIF IDs 1, 2, 4–9).
- **Stations**: `mdcNextPlanetStation`, `mdcNextRetrogradeCycle` with `MdcRetrogradeCycle`.
- **Eclipses**: `mdcNextLunarEclipse`, `mdcNextSolarEclipse` (kinds 1 penumbral, 2 partial,
  3 annular, 4 total, 5 hybrid).
- **Chart math**: `mdcNutation`, `mdcGast`, `mdcLast`, `mdcChartAngles`, `mdcHouseCusps`,
  `mdcAyanamsa`, `mdcMoonNode` (mean / true).
- **Crossings**: `mdcNextSunLongitude`, plus `mdcNextSunLongitudeSidereal` and
  `mdcNextMoonLongitudeSidereal` if D7.

The usual rules apply throughout: status codes, radians/km/engine-seconds, no heap, no state,
bounded searches.

---

## 4. What the owner must approve, request and decide

### 4.1 Downloads (each is a file from an authority; nothing is fetched until approved)

| file | source | size | what it enables |
|---|---|---|---|
| `5MCSEcatalog.txt`, `5MKLEcatalog.txt` | eclipse.gsfc.nasa.gov (NASA) | 1 333 311 B + 1 400 382 B | the eclipse goldens: 23 962 eclipses, the whole domain |
| `eclipse_besselian_from_mysqldump2.csv` (optional) | eclipse.gsfc.nasa.gov | 5 952 576 B (via research) | Besselian-element-level checks |
| `sofa_c-20231011.tar.gz` | iausofa.org (IAU SOFA) | 3 055 571 B (via research) | the authoritative `t_sofa_c.c` validation values; the SOFA routines as a test-only oracle |
| `erfa-2.0.1.tar.xz` | github.com/liberfa/erfa | 216 028 B (via research) | BSD-3 compiled oracle (test-only), if the SOFA licence's conditions are unwanted in `tests/` |
| VSOP87A/D planet files, **or** `VSOP2013p1…p9.dat` | ftp.imcce.fr (IMCCE) | VSOP87 0.2–2 MB per file; VSOP2013 13–39 MB per file | the truncation-vs-DE441 measurement that decides D1 |
| `IAE2026.zip` | packolkata.imd.gov.in (PAC, Govt of India) | 4 173 212 B (via research) | the Lahiri golden (D7) |

### 4.2 Permissions only the owner can request (external messages)

- **IMCCE**: to embed VSOP2013/VSOP87/TOP2013 coefficients in an MIT library (D1). Also
  retroactively for the VSOP87 Earth terms already shipped via astronomy-engine.
- **JPL Solar System Dynamics**: nothing to request. Its FAQ (`ssd.jpl.nasa.gov/faq.html#a05`):
  "No permissions are needed. The data provided on this site are considered public domain."
- **Astrodienst AG**, only if house vectors from astro.com are wanted (D12).

### 4.3 Decisions

| | decision | recommendation |
|---|---|---|
| **D1** | Planet theory, Mercury–Neptune: VSOP2013 vs VSOP87, at a truncation measured against DE441 to a budget. The **budget** is the owner's: e.g. ≤ 1″ over 1500–2500 and ≤ 10″ over the whole domain, or tighter | VSOP2013 if IMCCE agrees (newer, fitted to INPOP10a, published precision ≤ 1.74″ for Mercury–Mars over −4000…+8000); VSOP87 as the fallback |
| **D2** | Pluto | DE441 fit, if JPL agrees |
| **D3a** | The planets' Earth | from the same theory as D1, not the library's current Earth |
| **D3b** | The existing Sun's latitude error (+288″ at −2000), a separate change of existing numbers with its own reviewed golden regeneration | record now; decide after D1 lands, since D1's Earth is the natural replacement |
| **D4** | Planet accuracy domain | inherit −2000…+3000 and document per era (the 2026-09-03 decision for the Moon), with D1's measured curve as the table |
| **D5** | GMST for chart math | IAU 2006 (what USNO and SOFA compute) as new functions; `mdcGmst` stays IAU 1982 (decision G3) |
| **D6** | Nutation for chart math | keep the shared 5-term (consistency; ≤ 0.16″ vs USNO), or full 2000B for new functions only — the owner's call on consistency vs fidelity |
| **D7** | Lahiri | the IAE's definition, verified against the IAE tables (download in §4.1). This replaces revision 1's Swiss-Ephemeris constant, whose only source was SE |
| **D8** | Eclipse conventions | NASA's: Danjon, the two k, hybrid by NASA's path definition; measured against the canons |
| **D9** | Ascendant inside the polar circles | the geometric definition ("the ecliptic point rising on the eastern horizon"), census of where the closed form departs from it |
| **D10** | Stations | publish ecliptic-longitude stations; validate the solver on NAOJ's RA stations |
| **D11** | Chiron | out for now |
| **D12** | House test vectors | defining-property tests only, unless Astrodienst consents to human-entered vectors |
| **D13** | WASM split | one tree, two export builds; core build gated at 39 620 B (measured, revision 1 §1.4) |
| **E2** | Aspects | not in the library |

---

## 5. Budgets (Phase-2 gates; docs/performance.md harness)

| item | cost target at `-O2` |
|---|---|
| `mdcPlanetEcliptic` | ≤ 5 µs (D1's truncation decides it; it is measured with the curve) |
| `mdcNextPlanetStation` | ≤ 1 ms worst |
| `mdcNextRetrogradeCycle` | ≤ 3 ms worst |
| eclipse searches | ≤ 100 µs |
| `mdcHouseCusps` | ≤ 10 µs |
| `mdcGast`, `mdcChartAngles`, `mdcNutation` | ≤ 1 µs |
| `mdcNextSunLongitude` | ≤ 10 µs |

Size: the core-export WASM build stays at 39 620 B; the full build's size is reported against D1's
term count. Every search has a documented cap and a census before landing.

## 6. Phase-2 order (once §4 is answered)

1. **D, chart math**, on SOFA/USNO goldens. Independent of any permission.
2. **F, Sun crossings**, on USNO seasons.
3. **C, eclipses**, on NASA's canons. Needs only the NASA downloads.
4. **A, planets**: D1/D2/D3a, after IMCCE/JPL answer, including the truncation measurement.
5. **B, stations and cycles**, on NAOJ + DE441.
6. **D3b** and **Chiron**, if decided.

Each step lands with:
- oracle tests and goldens (acknowledgments in the golden headers);
- the API-contract arms, characterization cases (existing columns byte-identical, mechanically
  verified), exports, tidy, TSan, the coverage census, the CI toolchain jobs, the size gate and
  bench rows;
- docs: api, accuracy, performance, references, conventions (the §1 reference standard joins it).

## 7. Not in scope

- Any change to an existing number (D3b is its own decision).
- Time zones, presentation rules, Mean Lilith and solar returns.

## 8. What was not measured, and how sources were handled

- **Not measured yet**: any VSOP truncation against DE441 (needs §4.1); the eclipse algorithm
  against the canons; the true node against DE441 elements; the Lahiri values against the IAE; the
  polar Ascendant census; float32 precision of the DE fits; an end-to-end geocentric DE-fit
  position.
- **The DE-fit sizes** are vector-fit bounds over a minimum geocentric distance. Inner-planet sizes
  were measured on 500 years (1750–2250) and scaled ×10.
- **USNO sidereal comparisons** use 8 dates. GMST's 0.018 s/century is a trend over those 8 points,
  not a fit over a dense set.
- **Verified here** (re-fetched or measured in this session):
  - USNO seasons 2026 and sidereal time at 8 dates;
  - NAOJ's definition and its 2026 Mercury stations;
  - NASA's catalogue sizes, reproduction permission, Danjon text and type counts;
  - JPL's FAQ and small-body span;
  - IMCCE's VSOP87 precision statement;
  - Horizons' q31 frame definition.
- **Marked "via research"** (quoted by this session's research agents, not re-fetched): VSOP2013/TOP2013
  figures and term counts, IMCCE's and VizieR's legal notices, NAOJ's reuse terms, SOFA/ERFA
  licences, tarball sizes and the `t_erfa_c.c` values, the IAE file size, astro.com's terms, the
  `FUNDARG.F` test value.
- **astro.com**: during research, agents fetched a few astro.com pages by script (its Swiss Ephemeris
  documentation, the swetest page, robots.txt, the terms page) before reading the terms, which
  forbid scripted access; its robots.txt also disallows Anthropic's crawler. No further requests
  were made after that, and nothing from astro.com is used as data in this plan.


---

## 9. Revision 2.1 — the measurements the approved downloads enabled (2026-10-20)

The owner approved every §4.1 download; this section records what they measured. Rigs are in
[16-probes/](16-probes/README.md); checksums of every downloaded file are in
[16-probes/DOWNLOADS.sha256](16-probes/DOWNLOADS.sha256). The data themselves are not committed.

### 9.0 Provenance

- **NASA catalogues** (`5MCSEcatalog.txt` 1 333 311 B, `5MKLEcatalog.txt` 1 400 382 B; the
  Besselian CSV 5 952 576 B): sizes equal the server's.
- **SOFA** `sofa_c-20231011.tar.gz` (3 055 571 B): built test-side, and **its own `t_sofa_c`
  validation passes on this machine**. Its `t_sofa_c.c` carries exactly the values revision 2 had
  quoted from ERFA (`Gst06a` 1.754166137675019159, `Gmst06` 1.754174971870091203, `Ee06a`
  −0.8834195072043790156e-5, `Nut00a` −0.9630909107115518431e-5 / 0.4063239174001678710e-4,
  `Obl06` 0.4090749229387258204). **ERFA** 2.0.1 (216 028 B) is downloaded but unused, since SOFA
  itself was available.
- **IMCCE**: VSOP87A/D (all bodies) and VSOP2013 p1–p9 with `VSOP2013.f`/`.ctl`. Five transfers
  were cut short and resumed; every file then equals the server's Content-Length.
- **IAE 2026** (`IAE2026.zip` 4 173 212 B, one 481-page PDF). PAC's server sends only its leaf
  certificate, so the issuing intermediate (emSign SSL CA - G1) was fetched from the URL in the
  certificate's AIA field. The chain verified against the system roots (emSign Root CA - G1), and
  the download ran with full verification — never `-k`.

### 9.1 The frame layer against IAU SOFA, whole domain

Rig: `sofa_frames.cpp`, every 30 days, ~6 090 epochs per era. Cells are RMS / worst, arcsec.

| era | mdcGmst (IAU 1982) − Gmst06 | native GAST − Gst06a | Δψ 5-term − 2000A | Δψ full 2000B − 2000A | Δε 5-term − 2000A | IAU 2006 mean ecliptic − long-term (Vondrák 2011, `Ltecm`) |
|---|---|---|---|---|---|---|
| −2000…−1500 | 59.2 / 75.7 | **38.9 / 67.6** | 0.58 / 1.06 | 0.57 / 0.95 | 0.32 / 0.58 | 3.17 / 4.06 |
| −1000…−500 | 15.4 / 22.0 | 3.9 / 4.8 | 0.33 / 0.71 | 0.32 / 0.55 | 0.18 / 0.36 | 0.98 / 1.30 |
| 0…500 | 0.90 / 1.86 | 0.78 / 1.63 | 0.15 / 0.46 | 0.13 / 0.25 | 0.08 / 0.19 | 0.24 / 0.34 |
| 1000…1500 | 1.65 / 1.89 | 1.65 / 2.12 | 0.08 / 0.29 | 0.03 / 0.07 | 0.03 / 0.10 | 0.03 / 0.06 |
| 1500…2000 | 0.75 / 1.24 | 0.75 / 1.41 | 0.08 / 0.27 | **0.005 / 0.016** | 0.03 / 0.08 | 0.004 / 0.010 |
| 2000…2500 | 0.84 / 1.49 | 0.84 / 1.65 | 0.08 / 0.27 | 0.005 / 0.017 | 0.03 / 0.09 | 0.001 / 0.001 |
| 2500…3000 | 2.48 / 3.45 | 2.49 / 3.63 | 0.08 / 0.27 | 0.03 / 0.07 | 0.03 / 0.12 | 0.016 / 0.037 |

- **Mean obliquity**: identical to SOFA everywhere (≤ 2.3e-11″).
- **The library's own mean ecliptic of date** (P03 four-rotation precession) vs `Ecm06`: 0.007″ in
  the modern era, 0.37″ worst at −2000.

Readings:
- **Sidereal time.** In the modern era the IAU 1982 GMST is the only term that matters (≤ 1.65″
  worst). At −2000 the IAU 2006 GMST polynomial carries a T⁴ term worth ≈ 77″ that IAU 1982 lacks,
  so the two formulations diverge by up to 68″ of RAMC. For chart math this settles **D5**:
  implement IAU 2006 (GMST06 + the 2000A-consistent equation of the equinoxes, i.e. what `Gst06a`
  computes) from the IERS 2010 / Circular 179 expressions, with SOFA as the test-only oracle.
- **Nutation (D6).** The library's 5-term series is 0.08″ RMS / 0.27″ worst from 2000A in the
  modern era. The full IAU 2000B (77 terms, McCarthy & Luzum 2003) is 0.005″ RMS / 0.017″ worst.
- **Tropical longitudes far from J2000 are model-dependent only slightly.** IAU 2006 departs from
  the long-term precession by ≤ 4″ at −2000, and ≤ 0.04″ anywhere in 1000–3000.

### 9.2 NASA's eclipse definitions on the library's existing Sun and Moon, all 23 962 canon eclipses

Rigs: `eclipse_probe.cpp`, `compare_eclipses.py`. NASA's definitions and constants: greatest
eclipse = minimum shadow-axis distance; gamma in equatorial radii; umbral k = 0.272281; Sun 959.63″
at 1 au; Danjon 1.01 for lunar shadows. Compared in **TD**, so ΔT is absent.

| era | solar Δt RMS / worst (s) | solar Δγ RMS | lunar Δt RMS / worst (s) | lunar Δγ RMS | lunar Δ(umbral mag) RMS |
|---|---|---|---|---|---|
| −2000…−1500 | 5 697 / −7 093 | 0.065 | 5 696 / −7 037 | 0.065 | 0.118 |
| −1000…−500 | 2 912 / −3 741 | 0.034 | 2 911 / −3 739 | 0.034 | 0.063 |
| 0…500 | 1 161 / −1 549 | 0.014 | 1 159 / −1 559 | 0.014 | 0.026 |
| 1000…1500 | 227 / −368 | 0.0034 | 228 / −370 | 0.0034 | 0.0062 |
| 1500…2000 | 42 / −95 | 0.0009 | 42 / −96 | 0.0009 | 0.0016 |
| 2000…2500 | 31 / −74 | 0.0009 | 31 / −80 | 0.0009 | 0.0016 |
| 2500…3000 | 187 / −305 | 0.0032 | 187 / −307 | 0.0032 | 0.0059 |

Close to the present the agreement is a few seconds. Per half-century (`eclipse_bias_by_halfcentury.py`):

| span | solar mean ± sd (s) | lunar mean ± sd (s) |
|---|---|---|
| 1950–2000 | −1.3 ± 2.0 | −1.2 ± 3.8 |
| 2000–2050 | +0.3 ± 2.0 | −0.2 ± 4.4 |
| 1800 | −12.8 | −12.9 |
| 2150 | −6.7 | −7.0 |

The 1800 and 2150 figures follow the parabolic drift measured in the lunar series. The eclipse
method does not cause that drift.

Type agreement, even with a spherical Earth and no hybrid logic:
- **solar central eclipses: 99.05 %** (6 966 / 7 033 of NASA's T and A). All 569 hybrids came out as
  total (564) or annular (4), as expected with no hybrid test; one was not classed as central.
- **lunar: 97.46 %** (11 757 / 12 064).

**Reading (D8).** NASA's definitions on this library's Sun and Moon reproduce the canon to seconds
in the modern era. Before ~1000 AD they fail by the lunar series' own error: hours of time and
0.065 in gamma at −2000. An eclipse search valid across −2000…+3000 needs a better Moon. That is a
new decision (D8b): a better lunar theory (IMCCE's ELP/MPP02, permission again) or a per-era
documented limit like the existing phases.

### 9.3 VSOP87A against DE441

Rig: `vsop87_truncation.py`. IMCCE's published VSOP87→FK5 rotation; 18 271 epochs; geocentric
direction, planet and Earth truncated alike; RMS / worst, arcsec.

| planet | cut 1e-7: terms (+Earth 558) | 1500–2500 | −2000…−1000 | full series 1500–2500 |
|---|---|---|---|---|
| Mercury | 324 | 0.16 / 0.89 | 1.98 / 3.83 | 0.09 / 0.38 |
| Venus | 324 | 0.22 / 1.69 | 2.48 / 7.15 | 0.09 / 0.46 |
| Mars | 1 420 | 0.70 / 6.23 | 5.90 / 21.3 | 0.67 / 5.53 |
| Jupiter | 2 293 | 0.40 / 0.96 | 22.7 / 64.4 | 0.41 / 0.93 |
| Saturn | 4 428 | 0.46 / 1.15 | 37.9 / 108 | 0.46 / 1.15 |
| Uranus | 3 699 | 2.26 / 8.27 | 40.6 / 52.0 | 2.26 / 8.25 |
| Neptune | 1 639 | 3.95 / 7.07 | 58.8 / 68.3 | 3.95 / 7.06 |

The full series is no better than the cut for the outer planets: **VSOP87 is limited by DE200**,
the ephemeris it was fitted to.

### 9.4 VSOP2013 against DE441

Rigs: `vsop2013_truncation.py`, `vsop2013_outer_by_century.py`.

**The evaluator is validated first** against IMCCE's `VSOP2013.ctl`: ≤ 5e-11 au for all 9 bodies,
i.e. at the control file's print precision. Then 1 828 epochs; geocentric direction; Earth = EMB −
(DE441's EMB−Earth offset); RMS / worst, arcsec.

| planet | cut 1e-7: terms | 1500–2500 | cut 1e-8: terms | 1500–2500 | −2000…−1000 (theory limit) |
|---|---|---|---|---|---|
| Mercury | 206 | 0.15 / 0.65 | 737 | 0.03 / 0.09 | 1.83 / 3.28 |
| Venus | 297 | 0.30 / 1.61 | 1 087 | 0.04 / 0.22 | 1.42 / 2.06 |
| Mars | 1 178 | 0.23 / 1.11 | 4 122 | 0.05 / 0.30 | 2.38 / 6.8 |
| Jupiter | 2 876 | 0.16 / 0.49 | 8 281 | 0.03 / 0.09 | 0.54 / 1.17 |
| Saturn | 6 104 | 0.21 / 0.62 | 17 166 | 0.03 / 0.11 | 4.54 / 7.8 |
| Uranus | 5 789 | 1.85 / 3.90 | 18 118 | 1.86 / 3.76 | 22.3 / 28.9 |
| Neptune | 3 378 | 0.38 / 1.01 | 10 305 | 0.33 / 0.63 | 3.43 / 3.9 |
| Pluto (TOP2013) | 38 100 | **33.9 / 91.6** | 56 758 | 33.9 / 90.8 | 3 068 / 8 364 |
| EMB | 443 | | 1 744 | | |

**Uranus and Pluto are not a truncation problem.** Per 25-year bin, complete series:

| | 1975 | 2000 | 2025 | 2050 | 2100 | 2150 | 1800 |
|---|---|---|---|---|---|---|---|
| Uranus | 0.05″ | 0.17″ | 0.51″ | 0.62″ | 0.90″ | 1.08″ | 1.08″ |
| Pluto | 0.24″ | 0.39″ | **1.87″** | 3.91″ | 8.90″ | 17.4″ | 16.9″ |

IMCCE fitted the theories to INPOP10a (2010) over 1890–2000. DE441's Uranus and Pluto orbits
differ from it — DE441 includes New Horizons and Gaia — so against the modern reference these two
cannot come from VSOP2013/TOP2013.

### 9.5 DE441 Chebyshev fits for the slow planets (barycentric, whole domain, ≤ 1″ geocentric bound)

Rigs: `cheb_spike2.py`, plus `fetch_bvectors.sh` with bodies 5 and 6 added.

| | size (doubles) | worst bound |
|---|---|---|
| Jupiter | 187.4 KB | 0.79″ |
| Saturn | 114.0 KB | 0.69″ |
| Uranus | 40.2 KB | 0.89″ |
| Neptune | 11.8 KB | 0.72″ |
| Pluto | 21.9 KB | 0.38″ |

float32 storage would roughly halve these, if its precision holds (unmeasured). Unlike any
analytical theory, the accuracy is uniform over −2000…+3000.

### 9.6 Lahiri ayanamsa against the Indian Astronomical Ephemeris 2026

Rigs: `tests/gen_iae_pdfpages.swift` (macOS PDFKit text), `tests/gen_iae_parse_table.py`,
`iae_ayanamsa.cpp`.

- **The IAE's own definition** (pp. ~397 and 419):
  - Mean = 23°51′25.53″ at J2000 + the general precession in longitude of Capitaine et al. 2003,
    T = (JD − 2451545)/36525;
  - True = Mean + nutation in longitude;
  - in this form "from the year 2021".
  This **replaces the Swiss-Ephemeris 1956 anchor**: the official source defines Lahiri by a J2000
  value and the IAU 2006 precession.
- **A misprint in the IAE**: its T⁴ coefficient is printed 0.00023857. Capitaine et al. 2003, as
  implemented in SOFA `p06e.c`, have −0.000023857. It is negligible today but **−611″ vs −61″ at
  −2000**, so the library must take SOFA's value, not the printed one.
- **Its printed means reproduce**: 2026.0 → 24°13′12.95″ (IAE 12.96″); 2027.0 → 24°14′03.21″
  (IAE 03.22″).
- **The true-ayanamsa table** (every 3 days, 5h29m IST, 0.1″), 139 printed entries 2026-01-01…2027-02-10
  (136 dates: the print repeats three at column boundaries, §24),
  model − IAE:

  | model | RMS | worst |
  |---|---|---|
  | IAE definition + IAU 2000A nutation | **0.029″** | 0.052″ |
  | IAE definition + the library's 5-term nutation | 0.082″ | 0.227″ |
  | 1956 anchor, two-term precession and four-term IAU 1980 nutation (UT) | 0.188″ | 0.467″ |

  The first is exact to the table's print precision.
- **An anomaly in the IAE itself**: from 2027-02-13 to the table's end (25 entries), every value
  sits **4.3–5.1″ below** its own definition. The table drops 4.5″ in three days where mean +
  nutation is smooth. Reported here, not resolved. The IAE 2027 edition would settle it, and
  telling PAC is the owner's call.

### 9.7 What these measurements change in §4.3

- **D1 / D2 — the planets, now as measured options.** Sizes are raw coefficient bytes at this
  note's conservative cut rule (amplitude × 4^α), before any Phase-2 size optimisation:

  | option | Mercury–Saturn | Uranus, Neptune, Pluto | worst, 1500–2500 | size |
  |---|---|---|---|---|
  | **(b)** | VSOP2013: 1e-7 for Mercury/Jupiter/Saturn, 1e-8 for Venus/Mars/EMB | DE441 fits | **≤ 0.89″, every body** | ≈ 504 KB + 74 KB ≈ **580 KB** |
  | (c) | VSOP2013 1e-8 for Mercury–Mars and EMB; DE441 fits for Jupiter and Saturn too | DE441 fits | ≤ 0.9″ | ≈ 615 KB |
  | (a) | VSOP2013 1e-7 throughout | VSOP2013 Uranus/Neptune; Pluto as a DE441 fit | Uranus 3.9″, Venus 1.6″ | ≈ 655 KB |

  - (c) is uniform ≤ 0.9″ for Jupiter–Pluto across the whole domain.
  - VSOP87 is dominated by VSOP2013 at every size measured.
  - Requirements: IMCCE's permission (VSOP2013).
  - These sizes argue firmly for D13's split WASM build.
  - **Recommendation: (b)**, with a Phase-2 size optimisation of the cut rule (error-budget-driven
    per series) before anything lands.
- **D3a — the planets' Earth.** VSOP2013's EMB minus the library's lunar offset (the offset's error
  is ≈ 29 km / 82.3 ≈ 0.35 km, negligible). D3b, replacing the shipping Earth, becomes cheap once
  this exists.
- **D5 — sidereal time.** IAU 2006 for the new chart functions (§9.1).
- **D6 — nutation.** The full 2000B (≈ 5 KB) for the new functions brings the ayanamsa within IAE
  parity and the equation of the equinoxes within 0.02″. The shared 5-term series stays for the
  existing positions.
- **D7 — Lahiri.** The IAE definition exactly, with SOFA's p_A coefficients, true = mean + Δψ.
- **D8 — eclipses.** NASA's definitions, measured to reproduce the canon to seconds in the modern
  era. **D8b (new)**: before ~1000 AD the lunar series limits eclipses to hours of error — choose a
  better Moon (ELP/MPP02, IMCCE permission) or a documented per-era limit.

### 9.8 Still not measured

- An end-to-end geocentric *apparent* chain (light-time, aberration) for VSOP2013 + DE fits.
- float32 coefficient precision.
- An optimised cut rule.
- Hybrid-eclipse detection and the Earth's flattening in the eclipse geometry.
- The true node against DE441 elements.
- The polar Ascendant census.
- NAOJ's RA stations (no download needed; Phase 2).

---

## 10. Decision 2026-10-20: planets from JPL data only — and what that costs, measured

**Owner's decision (2026-10-20):** the planets come from **NASA/JPL DE441 only**; IMCCE's formulas are
dropped. The reasons:
- the astrology community computes from JPL's data (Swiss Ephemeris compresses DE431/DE441; astro-seek
  labels its tables "JPL DE431");
- NASA's NAIF rules say its files "may be downloaded and used by anyone … No fees or licensing are
  required";
- VSOP is only a compact approximation of an ephemeris, never more precise than JPL's data, and its
  only advantage was size.

This supersedes §9.7's planet options (b)/(c)/(a).

**Representation measured** (`jpl_compress.py`):
- Chebyshev polynomials per time segment, the form JPL's own files use.
- Coefficients rounded to the precision the target needs, packed in fixed bit widths.
- For Mercury, Venus, the Earth–Moon barycentre and Mars, only the difference between DE441 and
  **JPL's own published mean orbits** is stored (Standish, "Keplerian Elements for Approximate
  Positions", Table 2a, 3000 BC–3000 AD) — about 3.5× smaller than storing positions directly.
- Data: DE441 via Horizons — inner planets in ten 50-year windows across the domain (Mercury and
  Venus at 6-hour steps, the others daily), scaled ×10; Jupiter–Pluto over the whole domain.

Size for −2000…+3000, all bodies (KB):

| target (design bound) | Mercury | Venus | Earth–Moon | Mars | Jupiter | Saturn | Uranus | Neptune | Pluto | **total** |
|---|---|---|---|---|---|---|---|---|---|---|
| 0.1″ | 1 701 | 606 | 463 | 345 | 71 | 53 | 21 | 7 | 8 | **3 274** |
| **1″** | 811 | 406 | 264 | 219 | 56 | 30 | 12 | 3 | 5 | **1 805** |
| 3″ | 546 | 325 | 206 | 173 | 49 | 24 | 7 | 3 | 4 | 1 337 |
| 6″ | 390 | 281 | 178 | 151 | 46 | 21 | 6 | 3 | 4 | 1 080 |

- **Actual error at the 1″ design** (`jpl_compress_endtoend.py`): Venus seen from the Earth–Moon
  barycentre, every second day, in 2000–2050 and −2000…−1950: **RMS 0.020″, worst 0.154″ (modern) /
  0.138″ (ancient)**. The design bound gives each body half the budget at its closest approach, so
  the real error is ~6× smaller.
- **Readings.**
  - The outer planets cost ≈ 100 KB; **95 % of the size is Mercury, Venus, the Earth and Mars.**
  - Size falls only slowly with a looser target (6× looser → 40 % smaller), because the segment count
    is set by how fast the planet moves, not by the target.
  - Size scales with the time span: about 1/5 of these figures for a 1 000-year span.
- **Not yet measured**: smarter compression (better mean orbits, perturbation terms), which might
  shrink the inner planets further; float32 vs the packing used here; brotli on the packed tables.

What this leaves for the owner: accept about 1.8 MB for full-domain JPL accuracy (it would ship only
in the separate astrology WASM build, D13), narrow the span that carries full accuracy, or spend
effort on a smarter compression first.

---

## 11. Top-level design (owner-approved 2026-10-20)

Three modules, each buildable and linkable on its own. Clients link only what they need.

| module | header | contains | size | depends on |
|---|---|---|---|---|
| **core** (exists, unchanged) | `mdc.h` | Moon, Sun, phases, rise/set, lunar days, zodiac | 39 620 B WASM (gate) | — |
| **astro** | `mdc_astro.h` | sidereal time, Ascendant/MC, houses, lunar node, ayanamsa, Sun crossings, eclipses | ~10–20 KB (estimate) | core |
| **planets** | `mdc_planets.h` | Mercury–Pluto positions, rates, stations, retrograde cycles/shadows | ~10 KB code (estimate) + ≈ 1.8 MB data | core |

**Decision B (owner, 2026-10-20): the planet data is compiled into the planets module.**
- It is a C array generated from JPL DE441 by a committed, reproducible generator (`tools/planets/`).
- The planets module is the only thing that carries the 1.8 MB, and a client gets it only by
  linking that module.
- The calls take no data argument and look like the core's, e.g.
  `int mdcPlanetEcliptic(double t, int body, double* lonRad, double* latRad, double* distKm);`
- The rejected option A (the client passes the data bytes in on every call) is recorded here only
  as considered.

```
src/            core (unchanged)
src/astro/      sidereal, angles, houses, node, ayanamsa, crossings, eclipses
src/planets/    evaluator, stations, retrograde cycles + the generated data TU
tools/planets/  generator: JPL Horizons (DE441) -> planet data TU, with checksum and provenance
tests/          per module, against JPL, NASA, USNO, NAOJ, IAE and SOFA references
```

Gates:
- one export list per module;
- the core build stays at exactly 39 620 B (proves nothing leaks in);
- the generated data's checksum and source version are pinned in tests;
- one library version (3.2.0) covers all modules;
- the contract is unchanged: no I/O, no allocation, pure functions.

---

## 12. Settled 2026-10-20 (owner + the trusted-sources rule) — the Phase-2 basis

| item | settled as | by |
|---|---|---|
| planets | JPL DE441 only, compiled into the planets module (§10, §11) | owner |
| sidereal time (astro module) | IAU 2006 GMST (ERA-based, IERS 2010) + equation of the equinoxes incl. complementary terms | rule: IAU / SOFA / USNO |
| nutation (astro module) | full IAU 2000B (77 terms); core keeps its 5-term series unchanged | rule: IAU |
| Lahiri ayanamsa | the IAE definition (23°51′25.53″ at J2000 + IAU 2006 p_A with SOFA's coefficients + Δψ) | rule: IAE |
| eclipses | NASA's definitions and constants, measured against the canons; ancient-era limit documented per era until a JPL Moon is measured | rule: NASA |
| stations | ecliptic longitude; the solver also validated on NAOJ's official right-ascension stations | rule: community + NAOJ |
| Ascendant in polar regions | the eastern rising point of the ecliptic | rule: community standard (Swiss Ephemeris) |
| Chiron | JPL data, 1600–2500 only (JPL's own limit), later | rule: JPL |
| house-cusp tests | defining-property tests plus local Swiss Ephemeris calculations and independent open-source implementations. Agents do not access astro.com (its terms and robots.txt). The owner may supply hand-entered values | rule + owner |
| aspects | in the astro module. Default orbs are conjunction 10°, opposition 10°, trine 8°, sextile 6°, square 5°, quintile 1°. Callers may pass their own set | owner |
| core Sun latitude error (§0.5) | fixed as its own step after the astro module, from JPL data, keeping core small; a reviewed change of existing (mostly ancient-date) numbers | owner |
| research still open (agent's) | the size of a JPL Moon for ancient eclipses; a published tables-of-houses reference | — |

**Phase-2 order:**
1. astro module — chart math, aspects, Sun crossings, eclipses;
2. the core Sun latitude fix;
3. planets module — data generator, evaluator, stations, cycles;
4. Chiron.

---

## 13. Phase 2, step 1 — nutation and sidereal time (astro module), as built and measured

### 13.1 What landed

| item | where |
|---|---|
| `mdcNutation`, `mdcGast`, `mdcLast` (3.2.0) | `src/mdc_astro.h`, `src/astro/mdc_astro.cpp` |
| full IAU 2000B nutation, 77 terms | `src/astro/nutation2000b.{h,cpp}` (in `src/math/` since §22.7, shared with the planets) |
| ERA, equation of the origins, GAST | `src/astro/sidereal.{h,cpp}` |
| cos/sin of Delaunay multiples (the lunar series' technique) | `src/astro/delaunay_multiples.h` (`src/math/` since §22.7) |
| argument validation shared by both modules, moved unchanged out of `mdc.cpp` | `src/api_common.h` |
| module build | CMake targets `mcApi` (core) + `mcApiAstro`; `MDC_CORE_SRCS` / `MDC_ASTRO_SRCS` in `tests/sources.sh` |
| goldens | `tests/goldens/sofa_astro.h` (731 epochs, `tests/gen_sofa_goldens.sh`), `tests/goldens/usno_sidereal.h` (41 instants, `tests/gen_usno_sidereal.py`) |
| tests | `tests/astro_tests.cpp`, 7 cases `[astro]` |
| new gate | `tests/check_wasm_split.sh` (CI job `emscripten`) |

The core's numbers did not move: the characterization golden and every pre-existing test pass
unchanged, and the core-only WASM build differs from 3.1.0's in one byte, `mdcVersion`'s minor number.

### 13.2 Algorithms

- **Nutation:** the full IAU 2000B (McCarthy & Luzum 2003), coefficients extracted mechanically from
  USNO NOVAS C 3.1 `iau2000b`. The core's 5-term series is the first five rows; it is untouched.
- **GAST = ERA − EO** (IERS 2010 eq. 5.30). EO from the classical NPB matrix built on the IAU 2006
  Fukushima-Williams angles plus the nutation (Wallace & Capitaine 2006, eqs. 13–17), with s from IERS
  Table 5.2d. This is SOFA's `iauGst06a` procedure with 2000B in place of 2000A.
- **Rejected: the series form** (ERA + polynomial + Δψ cos ε + complementary terms, IERS Table 5.2e).
  Measured against SOFA it is ≤ 0.015″ in 1500–2500 but up to **143″** off at −2000, where its
  polynomial stops representing the precession. The matrix form tracks SOFA over the whole domain.

### 13.3 Accuracy (arcsec unless stated; RMS / worst)

Against IAU SOFA 2023-10-11, every 30 days over the domain (`16-probes/astro_sidereal_vs_sofa.cpp`):

| era | 2000B vs `Nut00b` | 2000B vs `Nut06a` | EO vs `Eo06a` | GAST vs `Gst06a` |
|---|---|---|---|---|
| −2000…−1500 | 1.4e−15 / 6.1e−15 | 0.605 / 0.949 | 0.502 / 0.842 | 0.502 / 0.842 |
| −1000…−500 | 1.4e−15 / 7.2e−15 | 0.335 / 0.550 | 0.281 / 0.491 | 0.281 / 0.491 |
| 0…500 | 1.4e−15 / 6.7e−15 | 0.140 / 0.249 | 0.120 / 0.224 | 0.120 / 0.224 |
| 1000…1500 | 1.4e−15 / 6.4e−15 | 0.0286 / 0.0645 | 0.0247 / 0.0589 | 0.0247 / 0.0589 |
| 1500…2000 | 1.4e−15 / 6.9e−15 | 0.0052 / 0.0156 | 0.0045 / 0.0143 | 0.0045 / 0.0143 |
| 2000…2500 | 1.4e−15 / 6.6e−15 | 0.0053 / 0.0168 | 0.0046 / 0.0154 | 0.0046 / 0.0154 |
| 2500…3000 | 1.4e−15 / 6.5e−15 | 0.0294 / 0.0662 | 0.0254 / 0.0605 | 0.0254 / 0.0605 |

- The 2000B column is an exact transcription (rounding only). The GAST error is the 2000B-vs-2000A
  nutation difference, by design: 2000B is the IAU's model for 1-mas users.
- SOFA's own `t_sofa_c` cases: `Nut00b` reproduced within SOFA's 1e−13 rad; `Era00` within 1e−12 rad;
  `Gst06a` differs by −0.31 mas (the 2000B choice).
- **USNO** sidereal-time service, 41 instants 1800–2050: GAST worst **0.00017 s** (USNO prints 0.0001 s).
- **Second platform:** under emscripten (no FMA contraction) 2000B vs SOFA is 1.6e−10″ at −2000
  instead of 5.5e−15″. Reproduced natively with `-ffp-contract=off`. The cause is the rounding of
  `c0 + t·c1` (~7e10″, ulp ~1e−5″) before the reduction, not the libm. The test bound is 1e−9″.

### 13.4 Cost and size

| | before tuning | landed | budget (§5) |
|---|---|---|---|
| `mdcNutation` (`-O2` / `-Os`) | 664 / 640 ns | **323 / 397 ns** | ≤ 1 µs |
| `mdcGast` (`-O2` / `-Os`) | 1 257 / 1 487 ns | **692 / 792 ns** | ≤ 1 µs |

Three changes, none of which moves a result beyond rounding (§13.3 is measured on the landed code):
- each term's cos/sin is a product of precomputed cos/sin of the Delaunay multiples −4…+4, the
  technique `moon/lunar_series.cpp` already uses;
- the 2 of 66 s-series rows that use planetary arguments are the only ones summed over 14 columns;
- no `fmod` of each term's summed argument (it is < 80 rad, which sin/cos take exactly).

Size (emscripten `-Oz -fno-exceptions -fno-rtti`):
- core-only build: unchanged; byte-identical with the astro sources linked in (the new gate);
- core + astro exports: **+8 378 B** (39 830 → 48 208 B with every `mdc.h` function exported).

Native, dead-stripped `-Os` dylib: `__text` +3 352 B (25 368 → 28 720), `__const` +5 608 B (6 512 → 12 120).
The tables store 2000B's amplitudes as int32 (they are whole numbers of 0.1 µas) and the multipliers as
bytes: half the bytes of NOVAS's doubles, same values.

### 13.5 Not measured, or limits

- UTC is taken for UT1, as in `mdcGmst`: up to 0.9 s of sidereal time (13.5″ of angle). A client with
  DUT1 adds it to `t`.
- TDB is taken for TT (< 2 ms): negligible here.
- The library's ΔT model reaches GAST only through TT in precession and nutation: at most 1.7 µas per
  second of ΔT error (1.46 from the precession rate in right ascension, 4612″ per century, plus ≤ 0.17
  from the 18.6-year nutation term). That is ≤ 10 µas for the model's +5.9 s in 2026, and ~1 mas for an
  error of 600 s in antiquity.
- Bionic's libm (Android) is compiled for (both ABIs, clean), not executed.

---

## 14. Phase 2, step 2 — chart angles and houses (astro module)

### 14.1 What landed

| item | where |
|---|---|
| `mdcChartAngles(t, lon, lat, &ramc, &asc, &mc)` | `src/mdc_astro.h` |
| `mdcHouseCusps(t, lon, lat, system, signOrigin, cusps[12], &systemUsed)`: 0 Placidus, 1 Porphyry, 2 Whole Sign | `src/mdc_astro.h` |
| the definitions, on any frame (RAMC, ε, φ) | `src/astro/chart.{h,cpp}` |
| GAST and true obliquity from one nutation evaluation (EO/GAST overloads; the old forms call them, bit-identical) | `src/astro/sidereal.{h,cpp}` |
| tests | `tests/astro_chart_tests.cpp` (8 cases); astro rows in the characterization golden |

The frame is the module's own: RAMC is `mdcLast`'s angle, the obliquity is `mdcNutation`'s true one
(both bit-identical to those calls). Ecliptic and equinox of date throughout.

### 14.2 Definitions (settled, §12)

- **MC:** the ecliptic point on the upper meridian (hour angle 0).
- **Ascendant:** the ecliptic point on the eastern horizon, the rising one, at every latitude. Computed as
  the east-pointing end of the line where the horizon and ecliptic planes meet. Outside the polar
  circles this is the textbook closed form tan λ = −cos θ / (sin ε tan φ + cos ε sin θ) (Meeus,
  *Astronomical Algorithms*, ch. 14; not re-fetched). Inside them the closed form's root is the
  Descendant for part of each day, and the definition picks the other point. Consequence: (Asc − MC)
  mod 2π ∈ (0, π) always, so Porphyry can trisect the quadrants directly.
- **Placidus:** cusps 11/12 have covered 1/3 and 2/3 of their semi-diurnal arc east of the meridian;
  cusps 2/3 have 2/3 and 1/3 of their semi-nocturnal arc left before the lower meridian. Solved as a
  bracketed root on [MC, Asc] and [Asc, IC] (Illinois), not the classical open fixed-point iteration.
  Undefined for |φ| ≥ 90° − ε (true obliquity): Porphyry is used there and `systemUsed` says so.
- **Porphyry:** quadrants trisected in longitude. **Whole Sign:** cusp 1 = start of the sign holding the
  Ascendant, counted from `signOrigin` (0 tropical, the ayanamsa for sidereal).
- Cusp 1 is the Ascendant and cusp 10 the Midheaven, bit for bit.

### 14.3 Verification — against the definitions (`tests/astro_chart_tests.cpp`)

Grid: ε at the domain's ends and today (23.99°, 23.44°, 23.30°), every latitude from pole to pole,
RAMC every 7.3°.

| property | measured |
|---|---|
| Ascendant on the horizon | sin(alt) ≤ 1.5e−15 over 38 700 frames |
| Ascendant east / rising, (Asc − MC) mod 2π ∈ (0, π) | every frame |
| = closed form outside the polar circles | ≤ 1.8e−15 rad |
| polar frames where the closed form gives the Descendant | 3 300 (the definition picks the Ascendant) |
| MC hour angle | < 1e−14 rad |
| Placidus semi-arc fractions | worst 1.1e−13 over 39 950 frames; cusps ordered, opposites π apart |
| Placidus at the equator = RAMC + 30°, 60°, 120°, 150° in RA | < 1e−12 rad |
| Porphyry equal thirds | < 1e−14 rad |
| Whole Sign | exact sign starts, any origin |
| fallback | at exactly 90° − ε and beyond, both hemispheres; Placidus one ulp inside |

**Swiss Ephemeris cross-check** (§12; owner 2026-10-20: any official pyswisseph). Swiss Ephemeris
2.10.03 via pyswisseph 2.10.3.2 in a scratch venv; `tests/gen_swe_houses.py` →
`tests/goldens/swe_houses.h`: 12 instants over the domain × 16 places (equator to 89°, both polar regimes)
× Placidus, Porphyry, Whole Sign = 576 charts.

| check | measured |
|---|---|
| our house math on Swiss Ephemeris's own ARMC and true obliquity, every era | cusps ≤ **0.0042″** (Placidus at 66° N: Swiss Ephemeris's own iteration tolerance) |
| polar Placidus refusal = our Porphyry fallback | all 55 polar cases |
| through the API, 1800–2100 (our LAST and true obliquity) | cusps, Asc, MC ≤ **0.034″**; ARMC ≤ 0.005″; true obliquity ≤ 0.0004″ |
| ARMC outside 1800–2100 | 1.2″ (1602), 19″ (1203), 172″ (502), 511″ (−498), **1 049″** (−1499); 2.5″ (2302), 82″ (2950) |

The far-era ARMC gap is Swiss Ephemeris's long-term sidereal time leaving the IAU 2006 definition. Ours
stays within 0.84″ of SOFA's `iauGst06a` over the whole domain (§13). The authority is the IAU's, so
ours is kept, and the gap is reported rather than asserted. The true obliquity differs by ≤ 0.08″
except at −1499 (1.1″, Swiss Ephemeris's long-term obliquity).

### 14.4 Solver census

Placidus over 207 377 280 root solves (3 obliquities × 12 003 latitudes, dense toward the polar edge,
incl. one ulp inside it × 720 RAMC):
- mean 8.60 iterations, maximum **35**, the cap of 100 never reached;
- the midpoint fallback (secant outside the bracket, near convergence) was taken in 12.3 M steps.

Untaken branch sides in `chart.cpp`, all defensive:
- the two sides of the semi-arc clamp (|tan φ tan δ| < 1 inside the domain, by construction);
- the iteration cap (above);
- the coincident-planes Ascendant (zenith exactly on the ecliptic pole, measure zero).

### 14.5 Cost and size

| | `-O2` | `-Os` | budget (§5) |
|---|---|---|---|
| `mdcChartAngles` | 811 ns | 938 ns | ≤ 1 µs |
| `mdcHouseCusps` Placidus, 53.9° N | 3.43 µs | 3.50 µs | ≤ 10 µs |
| `mdcHouseCusps` Placidus, 66° N | 3.71 µs | 3.79 µs | ≤ 10 µs |
| `mdcHouseCusps` Porphyry | 826 ns | 970 ns | — |

Size, core + astro: WASM 52 594 B (+4 386 over §13; the core-only build still byte-identical);
native `__text` 32 952 B (+4 232), `__const` 12 176 B (+56).

### 14.6 Open

- A published tables-of-houses reference: research still open.

---

## 15. Phase 2, step 3 — Lahiri ayanamsa and the lunar nodes (astro module)

### 15.1 What landed

| item | where |
|---|---|
| `mdcAyanamsa(t, model, &rad)`: model 0 = Lahiri, true | `src/mdc_astro.h`, `src/astro/ayanamsa.{h,cpp}` |
| `mdcMoonNode(t, kind, &lon, &rate)`: kind 0 mean, 1 true (osculating) | `src/mdc_astro.h`, `src/astro/lunar_node.{h,cpp}` |
| goldens | `tests/goldens/iae_ayanamsa.h` (136 dates since §24, which dropped three printed repeats; `tests/gen_iae_ayanamsa.sh`); `tests/goldens/de441_moon_node.h` (1 244 epochs, `tests/gen_de441_node.sh`); SOFA goldens gain `iauP06e` p_A and `iauFaom03` Ω |
| tests | `tests/astro_points_tests.cpp` (8 cases); a third astro table in the characterization golden |

### 15.2 Definitions

- **Lahiri** (settled, §12): the IAE's own. Mean = 23°51′25.53″ at J2000.0 + p_A (Capitaine et al. 2003,
  SOFA's coefficients); true = mean + Δψ (the module's IAU 2000B). Signed, not wrapped.
  - The IAE 2026 prints p_A's t⁴ coefficient as −0″.00023857, ten times SOFA's −0.000023857. The library
    takes SOFA's; the printed one would add 550″ at −2000.
- **Mean node:** IERS 2010 eq. 5.43 Ω (Simon et al. 1994) + Δψ, the true equinox of date. Rate = the
  polynomial's + the nutation's (central difference, ±1 h).
- **True node:** the osculating node of the core's Moon (true ecliptic of date). r, v, a by central
  differences at ±1 h; node = atan2(h_x, −h_y), h = r × v; rate = (h_x ḣ_y − h_y ḣ_x)/(h_x² + h_y²),
  ḣ = r × a — the exact derivative of the returned longitude.

### 15.3 Verification

| check | reference | measured |
|---|---|---|
| p_A | SOFA `iauP06e`, 731 epochs | ≤ 1.5e−11″ |
| Lahiri mean | IAE printed values (J2000.0, 2026.0, 2027.0) | 0.000″, −0.006″, −0.007″ (IAE prints 0.01″) |
| Lahiri true | IAE 2026 table, 136 dates (0.1″) | RMS **0.029″**, worst **0.052″** — print precision; the same as IAU 2000A gave (§9.6) |
| true = mean + Δψ | definition | < 1e−9″ |
| Ω | SOFA `iauFaom03` | bit-identical (0 rad) |
| mean-node rate | derivative of the returned longitude | 7.6e−10 rad/day |
| true node | JPL DE441, 42 577 epochs (Horizons state vectors → SOFA ecliptic of date) | see below |
| true-node rate | derivative of the returned longitude | 2.9e−7 rad/day |

True node minus DE441, arcsec, RMS / worst (`16-probes/node_vs_de441.cpp`, ±1 h step):

| era | RMS | worst |
|---|---|---|
| 2020–2030 (1.37 d) | 6.5 | 19.5 |
| 1500–2000 (11 d) | 7.6 | 23.1 |
| 2000–2300 (11 d) | 14.0 | 32.7 |
| −2000…−1500 | 701 | 882 |
| 0…500 | 146 | 204 |
| 1000…1500 | 44 | 71 |
| 2500…3000 | 47 | 69 |

- The error is the core Moon's own (arcsecond-class near 2000, a parabola away from it), enlarged about
  11× (1/sin i, i = 5.1°) in the node. A better Moon (the open JPL-Moon research) shrinks it directly.
- Half-steps of 600 s to 7 200 s give the same longitude against DE441. 1 h was chosen for the rate:
  3e−7 rad/day consistent, with only 0.03″ of longitude truncation.
- The rate is checked against the derivative of the returned longitude, not against DE441.
- The mean and osculating nodes differ by up to 2.0° (the osculating node's oscillation).

### 15.4 Cost and size

| | `-O2` | `-Os` | budget |
|---|---|---|---|
| `mdcAyanamsa` | 331 ns | 401 ns | ≤ 1 µs |
| `mdcMoonNode` mean (three nutations) | 954 ns | 1.15 µs | — |
| `mdcMoonNode` true (three Moon positions) | 1.14 µs | 2.03 µs | ≤ 3 µs |

The -Os rows of `mdcGast`/`mdcChartAngles` read about 8 % slower in this run than in §14 (-O2 unchanged).

Size, core + astro: WASM 53 876 B (+1 282 over §14; core-only still byte-identical); native `__text`
34 312 B (+1 360), `__const` 12 288 B (+112).

### 15.5 Open

- The IAE table's tail (2027-02-13 on, 25 entries) stays excluded until IAE 2027 settles it (§9.6).

---

## 16. Phase 2, step 4 — Sun and sidereal longitude crossings (astro module)

### 16.1 What landed

| item | where |
|---|---|
| `mdcNextSunLongitude(from, target, &when)` | `src/mdc_astro.h` |
| `mdcNextSunLongitudeSidereal`, `mdcNextMoonLongitudeSidereal(from, model, target, &when)` | `src/mdc_astro.h` |
| the solver: the core's `NextMoonLongitudeAfter`, generalised to any non-retrograde longitude | `src/astro/crossings.h` |
| golden: every USNO equinox and solstice 1700–2100 (1 604) | `tests/goldens/usno_seasons.h`, `tests/gen_usno_seasons.py` |
| tests | `tests/astro_crossings_tests.cpp` (4 cases); a fourth astro table in the characterization golden |

### 16.2 Definitions

- Target = the longitude **mdcSunEcliptic / mdcMoonEcliptic publish**, true of date: the Sun's apparent,
  the Moon's without light time (G11).
- Sidereal target = that longitude **minus mdcAyanamsa**, the ayanamsa's motion inside the solve. So a
  caller's own `lon − ayanamsa` agrees with the search exactly. It carries the core's 5-term nutation
  against the module's full 2000B Δψ: RMS 0.076″, worst 0.27″ over the domain (measured 2026-10-20).
  Documented in conventions.md §1, api.md and `mdc_astro.h` (since §24; before it, only here).
- Strictly next; a target equal to the current longitude answers one revolution out. The answer may sit
  a fraction of a millisecond before the exact crossing, so enumeration continues from `when + 60`
  (the library's idiom).
- Rate envelopes:
  - Sun: measured over the whole domain at ±1 h, 0.95010–1.02280 °/day (extremes near −2000); the solver
    uses 0.94–1.03.
  - Moon: the core's 11.758–15.402, widened to 11.70–15.45.

### 16.3 Verification

| check | reference | measured |
|---|---|---|
| Sun crossings | USNO seasons 1700–2100, 1 604 events (UT, minute) | RAW mean −0.065 min, RMS 0.47 min; ROUNDED minute-exact 74.5 % (before §20's Sun correction; after it −0.046 min, 74.3 %) |
| — per era, to 2050 | | every 25-year era within ±1.35 min RAW, 73–85 % minute-exact |
| — 2075–2100 | | RAW mean −0.92 min, worst −2.34 min: the library's ΔT model leaving USNO's (the ~2055 boundary, conventions.md §3) |
| residual at the answer | definition | Sun 3.2e−11 rad; sidereal Sun 1.8e−11; sidereal Moon 1.4e−8 rad (5 ms of motion) — 42 880 searches each |
| strictly next, no skipped crossing | definition | every start over the domain |
| sidereal Moon = tropical search at target + ayanamsa(answer) | the core's `mdcNextMoonLongitude` | < 0.5 s |

The Sun's crossing time is more sensitive than the Moon's: 1″ of solar longitude is 24 s of time. The
minute-exact share (74.5 %) is therefore lower than the phase instants' 92.8 %. It is USNO's ±0.5 min
rounding plus the core Sun's sub-arcsecond error.

### 16.4 Census and cost

- 2.13 M searches (Sun, sidereal Sun, sidereal Moon, over the domain): at most **5** secant iterations
  (cap 30). No defensive path was reached: bracket extension, NaN, midpoint safeguard, slope fallback,
  cap, t ≤ 0 fallback.

| | `-O2` | `-Os` | budget |
|---|---|---|---|
| `mdcNextSunLongitude` | 2.00 µs | 2.05 µs | ≤ 10 µs |
| `mdcNextSunLongitudeSidereal` | 3.77 µs | 4.29 µs | — |
| `mdcNextMoonLongitudeSidereal` | 4.26 µs | 6.59 µs | — |

Size, core + astro: WASM 56 418 B (+2 542 over §15; core-only byte-identical); native `__text` 36 880 B
(+2 568), `__const` 12 352 B (+64).

### 16.5 Golden provenance

USNO's seasons service (`aa.usno.navy.mil/api/seasons`), one request per year 1700–2100, cached in
`tests/.usno_cache/` (gitignored).

### 16.6 Resolved — the aspect matching rule

On 2026-10-20 the owner chose the definition of an orb (§17) for matching aspects.

---

## 17. Phase 2, step 5 — aspects (astro module)

### 17.1 What landed

- `mdcAspects(lon[], count, rules, ruleCount, out[], capacity, &found)`, with the C types
  `MdcAspectRule` and `MdcAspect` (`src/mdc_astro.h`, `src/astro/aspects.{h,cpp}`).
- `tests/astro_aspects_tests.cpp`, 5 cases.

### 17.2 Definition

- **Separation:** the shorter arc between two ecliptic longitudes, [0, π]. Latitude does not enter.
- **In aspect:** |separation − angle| ≤ orb, the definition of an orb. The signed orb
  (separation − angle) is returned.
- **Several matching rules** (possible only if the caller supplies overlapping windows): the
  closest wins, the first listed on a tie.
- **Floating point:** both comparisons allow 1e−12 rad (≈ 2e−7″), so a separation exactly on an edge,
  or an exact tie, stays one after the inputs' degree→radian rounding.
- **Default set** (§12, owner): conjunction 0°/10, opposition 180°/10, trine 120°/8, square 90°/5,
  sextile 60°/6, quintile 72°/1. Callers may pass their own set.
- **Pair-specific limits:** the library receives only longitudes. Callers can filter the returned
  pairs by point and signed orb.

### 17.3 Verification

- Against the definition only; there is no external oracle for a presentation rule:
  - every default window's edges, inclusive (9.999°, 10.000° in; 10.001°, 10.9° out; the same at every
    other edge);
  - the shorter arc across 0°;
  - signed orbs; overlapping custom rules (closest wins, tie → first);
  - a brute-force reading of the definition over 200 random sets of 14 points (> 1 000 aspects, 0
    mismatches);
  - capacity, count-only queries, validation.
- Coverage 100 %.

### 17.4 Cost and size

- 12 points (66 pairs), default set: **469 ns** at -O2, 548 ns at -Os.
- Size, core + astro: WASM 57 102 B (+684 over §16; core-only byte-identical); native `__text` 37 552 B
  (+672), `__const` 12 464 B (+112).

---

## 18. Phase 2, step 6 — eclipses (astro module)

### 18.1 What landed

| item | where |
|---|---|
| `mdcNextLunarEclipse`, `mdcNextSolarEclipse(from, &peak, &kind)`; kind 1 penumbral, 2 partial, 3 annular, 4 total, 5 hybrid | `src/mdc_astro.h`, `src/astro/eclipses.{h,cpp}` |
| golden: NASA's Five Millennium Canons, complete lists in 1900–2100 and seven 20-year windows (1 570 eclipses) | `tests/goldens/nasa_eclipses.h`, `tests/gen_nasa_eclipses.py` |
| tests | `tests/astro_eclipses_tests.cpp` (2 cases); a fifth astro table in the characterization golden |
| probes | `16-probes/eclipses_enumerate.cpp`, `compare_eclipse_search.py`: every eclipse over the domain against both canons |

### 18.2 Definitions (settled, §12: NASA's)

- **Greatest eclipse:**
  - lunar: the Moon's centre closest to the axis of the Earth's shadow;
  - solar: the Moon's shadow axis closest to the Earth's centre.
- **Lunar kinds:** Danjon's shadow, umbra 1.01 π☾ − s☉ + π☉ and penumbra 1.01 π☾ + s☉ + π☉, with the
  Moon's k = 0.2725076. Penumbral if only the penumbral magnitude > 0, partial if the umbral magnitude
  > 0, total if it is ≥ 1.
- **Solar kinds:** Moon k = 0.2724880 for the penumbra and 0.272281 for the umbra; the Sun 959.63″ at
  1 au; the ellipsoid (WGS-84 flattening) made a sphere by stretching along the pole.
  - Central (the axis meets the Earth): total or annular by the umbral cone where the axis meets the
    surface. Hybrid when that differs between greatest eclipse and either end of the path, where the
    axis grazes the limb (found by bisection).
  - Non-central: total or annular when part of the umbral cone touches, partial when only the penumbra
    does.
- **Ephemeris:** the core's geometric true-of-date Moon and apparent Sun (its full vector, latitude
  included, so the coming core Sun-latitude fix flows through).
- **Search:**
  - candidates from the mean lunations (Meeus eq. 49.1), less the library's ΔT;
  - a candidate is examined only if the Moon is within 2.6° of the ecliptic at the mean syzygy;
  - greatest eclipse by golden section within ±1 day, to 0.5 s.

### 18.3 Verification — against NASA's canons, in TD

Every eclipse over −1999…+3000 through the API (`eclipses_enumerate`), against all 23 962 canon
eclipses:

| era | lunar Δt RMS / worst (s) | solar Δt RMS / worst (s) |
|---|---|---|
| −2000…−1500 | 5 699 / −7 037 | 5 698 / −7 093 |
| −1000…−500 | 2 911 / −3 739 | 2 913 / −3 741 |
| 0…500 | 1 159 / −1 558 | 1 160 / −1 548 |
| 1000…1500 | 228 / −370 | 227 / −368 |
| 1500…2000 | 42 / −96 | 42 / −95 |
| 2000…2500 | 31 / −80 | 31 / −74 |
| 2500…3000 | 187 / −307 | 187 / −305 |

- **Type agreement over the whole domain:** solar 98.77 %, lunar 98.13 %. Missing or extra eclipses are
  marginal ones near a threshold, almost all before 1000 AD.
- **1900–2100, complete:**
  - lunar 457 / 457, timing RMS 4.3 s (worst 13.7 s), every type equal;
  - solar 451 / 452, timing RMS 2.7 s (worst 8.9 s), every type equal;
  - the one missing solar eclipse is 1935-01-05, a grazing partial (NASA "Pe", magnitude 0.0013).
- NASA's documented Danjon cases come out as NASA has them: 1988-03-03 and 2042-09-29 are penumbral.
- The hybrid test along the path cut hybrid→total errors from 22 to 4 over the domain.
- The far-era error is the core Moon's, the same as for every lunar quantity (§9.2). A better Moon
  (the open JPL-Moon research) is what would close it.
- Re-measured after the core Sun-latitude fix: §19.4. The test pins every window's worst Δt and its
  missing / extra / type-mismatch counts as bands that may only tighten.

### 18.4 Census and cost

- 269 510 searches over the domain:
  - at most 9 lunations visited (cap 30);
  - 27 golden-section iterations;
  - at most 16 path-end bisections (cap 40);
  - no cap reached, no path-end bracket failure, no exhausted search.

| | `-O2` | `-Os` | budget (§5) |
|---|---|---|---|
| `mdcNextLunarEclipse` | 34.8 µs | 50.2 µs | ≤ 100 µs |
| `mdcNextSolarEclipse` | 50.3 µs | 74.0 µs | ≤ 100 µs |

Size, core + astro: WASM 59 874 B (+2 772 over §17; core-only byte-identical); native `__text` 40 140 B
(+2 588), `__const` 12 616 B (+152).

### 18.5 Not measured, or limits

- Magnitudes, gamma, contacts and paths are not part of the API (the brief asked for kind and greatest
  eclipse).
- Eclipses of magnitude below ~0.002 sit inside the ephemeris's precision and may be missed or added.

---

## 19. Phase 2, step 7 — the core Sun-latitude fix (core)

### 19.1 What landed

- `src/sun/solar_series.{h,cpp}`: `EarthLatitudeCorrection(millennia)`, seven rows A·tˢ·cos(B + C·t),
  added to the truncation's latitude inside `EarthHeliocentricEqj`. `CalcEarthSeries` is unchanged: it
  stays the checkable transcription.
- `tests/gen_de441_earth.py`: fits the rows to DE441 (checksums of the three Horizons files pinned) and
  writes `tests/goldens/de441_earth.h` (2 191 epochs).
- `tests/sun_jpl_tests.cpp`: the core Earth against DE441, per era, latitude and whole direction.
- `tests/oracle_tests.cpp`: the series against the engine; the library's Earth against series plus
  correction; the Sun's light time and frames against the engine's own chain run on the library's
  Earth — bit-identical.
- The characterization golden, regenerated (§19.4).
- Separately, `c346709`: `kDefaultAspectRules` lost `inline`. The Android NDK's `-shared` link had
  failed on it since `48ca203`; this step's NDK gate found it. Earlier steps had compiled for the NDK
  without linking.

### 19.2 Diagnosis

The residual against DE441, in the series' frame, is four things:

| part | form | size at −2000 |
|---|---|---|
| the ecliptic's motion beyond t¹ | annual, t² and t³ | ≈ 300″ |
| the eccentricity coupling of that motion | constant, t¹ … t³ | ≈ 33″ |
| its semi-annual counterpart | 2n, t² | 3.5″ |
| the Earth's monthly wobble about the Earth–Moon barycentre | F, t⁰ | 0.58″ at every era |

- An annual-only fit left 33″ at −2000.
- A periodogram of that remainder found it at frequency 0 (and 3.5″ at 2n).
- The F term is the modern-era part: it alone takes 2020–2030 from 0.45″ to 0.19″ RMS.

### 19.3 Fit

- **Data:** DE441 heliocentric Earth (399 from 500@10, ICRF), every 10 days over −2000…+3002, 182 701
  epochs.
- **Frame:** the inverse of `VsopRotate`, so the fit lives where the correction is applied.
- **Free parameters:** the 11 amplitudes and phases, by linear least squares. The frequencies were
  fixed in advance:
  - 0;
  - n and 2n, the series' own literals;
  - F, at IERS 2010 eq. 5.43's rate.

Ablation, whole domain, worst |Δβ|. The chosen set reaches RMS 0.340″ / worst 1.401″:

| without | yr t² | yr t³ | const t¹ | const t² | const t³ | 2n t² | F |
|---|---|---|---|---|---|---|---|
| worst | 54.5″ | 6.36″ | 13.9″ | 1.83″ | 1.69″ | 5.03″ | 1.92″ (2020–2030 RMS 0.45″) |

Adding yr t⁴ and const t⁴ would gain only 0.03″, so they are left out.

### 19.4 Verification and effects

Against DE441, at 2 191 epochs (`sun_jpl_tests.cpp`). RMS / worst, arcsec:

| years | latitude before | latitude now | whole direction now |
|---|---|---|---|
| −2000…−1000 | 182.35 / 362.71 | 0.505 / 1.167 | 33.52 / 77.18 |
| −1000…0 | 95.43 / 207.45 | 0.381 / 0.930 | 16.64 / 34.30 |
| 0…1000 | 37.72 / 95.45 | 0.279 / 0.779 | 5.44 / 15.64 |
| 1000…1500 | 10.82 / 26.81 | 0.235 / 0.630 | 1.74 / 4.77 |
| 1500…2500 | 1.98 / 8.14 | 0.204 / 0.678 | 0.69 / 2.30 |
| 2500…3003 | 10.48 / 26.47 | 0.242 / 0.717 | 1.86 / 3.87 |
| 2020…2030 | 0.48 / 1.12 | 0.186 / 0.527 | 0.66 / 1.86 |

**Published longitude** (`mdcSunEcliptic`) moves only through the rotation to the ecliptic of date.
On a 7.3-day grid:

| years | worst change | Sun crossings, worst change |
|---|---|---|
| 1500–2500 | 0.011″ | 0.3 s |
| 0–500 | 0.45″ | 11 s |
| −2000…−1500 | 3.34″ | 81 s |

**Characterization golden** (1970–2126), the largest moves:
- Sun longitude, 2.3·10⁻¹⁰ rad;
- phase, octant and crossing instants, 0.9 ms;
- rise/set, 4 µs;
- one eclipse peak, 0.15 s;
- no kind or count changes.

**Eclipses, the whole canons** (`eclipses_enumerate` before and after):

| | type agreement | missing | extra | timing |
|---|---|---|---|---|
| solar | 98.77 → **99.43 %** | 71 → 35 | 62 → 21 | unchanged (the Moon's) |
| lunar | 98.13 → **99.09 %** | 86 → 35 | 77 → 39 | unchanged |

In the test windows the counts tightened in six bands. Two lunar windows gained one threshold flip
each, NASA penumbral eclipses that come out partial here:
- 0012-05-24, NASA umbral magnitude −0.0025;
- 1513-09-15, NASA umbral magnitude −0.0003.

### 19.5 Cost and size

| | before | after |
|---|---|---|
| `mdcSunEcliptic`, `-O2` | 307 ns | 317 ns |
| `mdcSunEcliptic`, `-Os` | 323 ns | 340 ns |
| eclipse searches | | +1–3 %, inside budget |
| WASM core | 39 830 B | 40 168 B (+338) |
| WASM core + astro | | 60 220 B |
| native core `__text` | 25 368 B | 25 544 B |
| native core `__const` | 6 512 B | 6 680 B |

The core-only WASM build is still byte-identical with every module's sources linked in.

### 19.6 Gates

- Suite: 137 cases / 43 392 assertions natively; 43 383 under emscripten.
- clang-tidy 0; TSan 0; exports OK.
- NDK: both ABIs link `-shared`, and the Android test binary links.
- Coverage: 97.71 % lines, 96.78 % regions, 93.85 % branches. The new function is fully covered.

### 19.7 Not done

- **The truncation's far-era longitude error is untouched.** It is the whole-direction column of
  §19.4: 33.5″ RMS / 77″ worst at −2000…−1000. It has been documented per era since 2026-09-03.
  The same method would fit it (owner's call). Done in §20.
- **The frame's ecliptic of date departs from DE441's orbital plane by up to 7.3″ at −2000.** DE441's
  own Earth, run through the core's IAU 2006 precession, nutation and obliquity, shows that much
  latitude of date. It is a frame property, not addressed here.

---

## 20. Phase 2, step 8 — the core Sun's longitude drift (core)

Owner decision 2026-10-20: fit the far-era longitude the way §19 fitted the latitude. This reverses the
2026-09-03 choice to leave it documented per era.

### 20.1 Residual and fit

The truncation's longitude against DE441, in its own J2000 frame, 182 701 epochs. Mean / RMS / worst,
arcsec:

| years | mean | RMS | worst |
|---|---|---|---|
| −2000…−1500 | −31.70 | 39.61 | 80.60 |
| −1000…−500 | −16.42 | 18.97 | 37.02 |
| 0…500 | −6.20 | 7.12 | 17.88 |
| 1500…2000 | −0.28 | 0.72 | 2.99 |
| 2020…2030 | +0.21 | 0.63 | 1.86 |

Candidate sets after the fit (probe `earth_longitude_study.py`):

| set | −2000…−1500 RMS / worst | 2020–2030 RMS |
|---|---|---|
| slow t¹…t³ only | 23.5 / 45.5 | 0.64 |
| + annual t¹…t³ | 5.15 / 13.3 | 0.64 |
| + semi-annual t¹, t² (8 rows) | 2.15 / 7.30 | 0.64 |
| **chosen: slow t², t³; annual t³; semi-annual t²** (4 rows) | **2.16 / 7.18** | **0.63** |
| 15 rows (with t⁴, t⁰, 3n and the D term) | 1.58 / 5.52 | 0.61 |

- Removing any one of the four costs 0.1–21″ RMS at −2000…−1500.
- What the four rows leave is periodic. A periodogram of the remainder at −2000…−1500 finds 0.84″ at
  1 456 d, 0.83″ at 121.7 d (3n) and 0.51″ at 417 d; at 1900–2100 it finds 0.28″ at 780 d (Mars'
  synodic period).
- A 3n row would gain only 0.08″ RMS at −2000, so it is left out.
- Modelling those would need planetary frequencies. That is out of this step's scope ("slowly
  drifting"); the modern era is unchanged.

### 20.2 Verification and effects

Against the same 2 191 DE441 epochs (`sun_jpl_tests.cpp`, bands that may only tighten). Longitude
RMS / worst, arcsec:

| years | before | after |
|---|---|---|
| −2000…−1000 | 33.52 / 77.18 | 2.38 / 5.98 |
| 0…1000 | 5.43 / 15.64 | 1.18 / 3.61 |
| 1500…2500 | 0.66 / 2.30 | 0.62 / 2.00 |
| 2020…2030 | 0.63 / 1.86 | 0.64 / 1.86 |

Whole direction at −2000…−1000: 33.5″ → 2.43″ RMS.

**Published longitude moves toward DE441** (7.3-day grid, worst):

| years | longitude | Sun-crossing instants |
|---|---|---|
| 2020–2030 | 0.002″ | 0.05 s |
| 1500–2500 | 0.68″ | 17 s |
| 0–500 | 14.0″ | 5.7 min |
| −2000…−1500 | 75″ | 31 min |

- **Characterization golden** (1970–2126), regenerated:
  - Sun longitude ≤ 1.2·10⁻⁷ rad (0.025″, at 2126);
  - phases ≤ 3.7 ms, Sun crossings ≤ 43 ms, rise/set ≤ 2 ms;
  - eclipse peaks unchanged.
- **USNO seasons (1700–2100) and every other band:** pass unchanged.

### 20.3 Cost and size

| | value |
|---|---|
| `mdcSunEcliptic` | 334 ns `-O2` / 354 ns `-Os` (both corrections; 307 / 323 ns with none) |
| core `__text` | 25 592 B |
| core `__const` | 6 776 B |
| WASM core | 40 273 B |
| WASM core + astro | 60 326 B |

The core-only WASM build is still byte-identical with every module's sources linked in.

---

## 21. Phase 2, step 9 — the core Moon's drift (core)

Owner decision 2026-10-20: refit the 1954 lunar series' slowly drifting terms to DE441. This reverses
the 2026-09-03 choice to leave the lunar theory alone and document it per era.
Eclipses were the first feature that needed ancient dates.

### 21.1 What landed

- `src/moon/lunar_series.{h,cpp}`:
  - `CalcLunarSeries(T, offsets)` takes offsets to the mean arguments l0, l, F, D and to the
    eccentricity factor of l′, added after the published expressions.
  - `LunarArgumentCorrection(T)` is the DE441 fit: `kArgumentFix` (4 × 4 coefficients of T…T⁴,
    arcseconds) and `kEccentricityFixT2`.
  - `EclipticGeoMoon(tt)` applies it; `EclipticGeoMoon(tt, offsets)` is the explicit form.
  - The one-argument `CalcLunarSeries` had no caller left and is gone.
- `tests/gen_de441_moon.{cpp,sh}`: Gauss–Newton from zero; pins the three DE441 files of
  `gen_de441_node.sh`; writes `tests/goldens/de441_moon.h` (2 442 epochs).
- `tests/moon_jpl_tests.cpp`: λ and β per era against DE441, in the library's own frame of date.
- `tests/oracle_tests.cpp`:
  - the Moon rows run with zero offsets and stay bit-identical to the engine;
  - the MoonPos funnel is checked against the engine's Moon plus what the offsets change.
- Bands re-measured and tightened: the true node (one 22″ band for the whole domain, was
  45/80/950″) and every eclipse window.
- `tests/horizons/horizons_compare.py`: it unpacked six columns of an evaluator that prints nine
  (since the G11 work). One-line fix so the rig runs again.

### 21.2 Fit

- **Data and frame:** DE441 geocentric Moon at 19 987 epochs, −2000…+2997, carried into the
  library's frame of date (IAU 2006 precession, nutation, true obliquity). Residuals are λ·cos β and β.
- **Model and solver:** the offsets cᵢT + … + c₄T⁴ for each of l0, l, F, D, plus c·T² on the
  eccentricity factor: 17 parameters. Gauss–Newton with finite-difference Jacobians converges in
  three iterations (the last step 3·10⁻⁵″ at T = −40).
- **Validation:** the 1700–2300 and 2020–2030 sets are not fitted.

| set | −2000…−1500 λ RMS | 1700–1800 | 2200–2300 | 2020–2030 λ / β |
|---|---|---|---|---|
| published series | 3 083″ | 12.8″ | 7.31″ | 1.30″ / 0.353″ |
| T² + T³ only | 6.8″ | 1.72″ | 3.64″ | 1.39″ / 0.349″ |
| T¹…T⁴ | 6.0″ | 0.97″ | 1.27″ | 1.20″ / 0.294″ |
| **T¹…T⁴ + eccentricity T²** (chosen) | **2.19″** | **0.97″** | **1.27″** | **1.20″ / 0.294″** |

- The eccentricity term: the series has the factor as 0.997504612 − 0.002495388 T only.
  - The fit's −7.545·10⁻⁶ T² matches the −7.6·10⁻⁶ that the Earth's eccentricity polynomial
    implies.
  - It takes −2000 from 6.0″ to 2.2″: the annual equation's amplitude had been 1 % off there.
- The T² coefficients of all four arguments are −1.66″ to −1.80″ per century². That is the
  common tidal-acceleration difference between the 1954 theory and DE441.
- The β left at −2000 (3.97″ RMS) is 78 % one sin/cos of λ: a 5.5″ tilt of the reference plane. It is
  the frame's ecliptic of date against DE441's orbit, as for the Sun (§19.7). Removing it leaves
  0.89″.

### 21.3 Verification

Against DE441 (`moon_jpl_tests.cpp`, 2 442 epochs; RMS / worst):

| years | λ before | λ now | β before | β now |
|---|---|---|---|---|
| −2000…−1500 | 3 089 / 4 289″ | 2.27 / 6.30″ | 152.9 / 298.7″ | 3.98 / 7.31″ |
| 0…500 | 603 / 889″ | 1.14 / 4.47″ | 29.4 / 59.7″ | 0.50 / 1.08″ |
| 1500…2000 | 21.2 / 53.1″ | 1.14 / 2.75″ | 0.61 / 2.25″ | 0.34 / 1.16″ |
| 2500…3000 | 89.7 / 157.9″ | 0.99 / 3.21″ | 8.72 / 20.0″ | 0.22 / 0.63″ |
| 2020…2030 | 1.29 / 3.82″ | 1.19 / 3.71″ | 0.35 / 1.08″ | 0.29 / 0.96″ |

Against Horizons' apparent positions (`tests/horizons/horizons_compare.py`, tables re-fetched
2026-10-20, checksums in `16-probes/DOWNLOADS.sha256`):

| | before | now |
|---|---|---|
| λ RMS by century, 1700…2200 | 14.1, 6.0, 1.47, 0.82, 2.10, 7.33″ | 1.06, 0.85, 0.78, 0.81, 1.10, 1.25″ |
| β RMS by century | 0.27–1.69″ | 0.34–0.37″ |
| β in 1700–1900 | | 0.05–0.09″ worse than before |
| 2020–2030 λ / β | 0.843″ / 0.382″ | 0.805″ / 0.318″ |

**Dependent results:**
- **true node:** RMS 3.6–6.1″ in every era, worst 20.3″ (was 882″ at −2000);
- **USNO phases 2020–2030:** 506 → 507 of 545 minute-exact; RAW mean +0.0793 → +0.0749 min;
- **the G57 far-year phase eras:** unchanged, because ΔT dominates them.

### 21.4 Eclipses, and what NASA's canon is at −2000

The whole canons (`eclipses_enumerate`):

| | solar | lunar |
|---|---|---|
| type agreement | 99.43 → **99.94 %** | 99.09 → **99.96 %** |
| missing / extra | 35 / 21 → **9 / 3** | 35 / 39 → **3 / 5** |

Timing (RMS) per era:

| era | before | now |
|---|---|---|
| −2000…−1500 | 5 700 s | 279 s |
| 0…500 | 1 160 s | 17 s |
| 500…2500 | | ≤ 5 s |

Every test window agrees in count and type, except two grazing solar partials, NASA "Pe" 1935-01-05
and "Pb" 1512-04-16. The two threshold flips §19.4 recorded are gone.

**The far-era residual is NASA's.**
- What's left at −2000 is a steady +276 s mean: NASA's instants are earlier than ours.
- `eclipse_de441_check.cpp` computes the greatest eclipse straight from DE441 (1-minute Horizons
  vectors, geometric Moon, LT+S Sun: the same definition) for two −1990s lunar eclipses:
  - ours − DE441: +5.6 s and +9.1 s;
  - NASA − DE441: −351 s and −338 s.
- The canons were computed on VSOP87 / ELP-2000/82, not DE441. At ancient dates the reference for this
  library is DE441, so the eclipse bands now pin today's numbers rather than describe an error.
- A first attempt used the light-time-only Sun (`LT`). It showed −18″ of the Sun's longitude, which is
  the annual aberration that `LT` leaves out, not an error.

### 21.5 Published numbers

`moon_position_grid.cpp`, a 1.37-day grid, worst change:

| years | λ | β |
|---|---|---|
| 2020–2030 | 0.16″ | 0.14″ |
| 1500–2000 | 55″ | 2.6″ |
| −2000…−1500 | 4 432″ | 335″ |

**Characterization golden (1970–2126)**, regenerated, the largest moves:
- Moon λ 1.09″ (at 2126);
- phase / octant / zodiac instants 0.33 s;
- a 2126 new moon 2.6 s;
- eclipse peaks 0.39 s;
- the true node 7.1″.

### 21.6 Cost, size, gates

| | |
|---|---|
| `mdcMoonEcliptic` | 370 ns `-O2` (noise-level change) |
| core `__text` / `__const` | 25 964 / 6 912 B (at this step; §24 has the final sizes) |
| WASM core | 40 622 B; byte-identical with all modules |
| WASM core + astro | 60 668 B |
| suite | 138 cases / 43 432 assertions (43 423 under emscripten) |
| tidy / TSan / exports | 0 / 0 / OK |
| NDK | both ABIs link `-shared`; the Android test binary links |
| coverage | 97.74 % lines, 96.80 % regions, 93.85 % branches; the lunar series 100 % |

## 22. Phase 2, step 10 — the planets module

Mercury–Pluto from JPL DE441 (§10, §11): apparent positions, longitude rates, stations and retrograde
cycles with their shadows, over the whole domain.

### 22.1 What landed

- `src/mdc_planets.h`: `mdcPlanetEcliptic`, `mdcPlanetLongitudeRate`, `mdcNextPlanetStation`,
  `mdcNextRetrogradeCycle` (`MdcRetrogradeCycle`). Bodies are NAIF codes 1, 2, 4–9.
- `src/planets/`:
  - `planet_data.{h,cpp}`: the generated data, 2 059 880 bytes of packed coefficients (5.5 MB of source;
    0.6 s to compile at `-O2`);
  - `ephemeris.{h,cpp}`: bit reader, Chebyshev value and derivative, Standish's Keplerian orbit for the
    inner four, and the segment anchoring below;
  - `apparent.{h,cpp}`: the apparent place (§22.3);
  - `stations.{h,cpp}`: the longitude rate, stations, shadow crossings and cycles;
  - `mdc_planets.cpp`: validation and engine time ↔ TT.
- `tools/planets/`:
  - `de441.py`: reader for JPL's binary file, checked against JPL's `testpo.441`;
  - `kepler.py`: Standish Table 2a, the same computation as `KeplerIcrf`;
  - `gen_planets.py`: `study` (segment and degree per body), `emit` (the data file), `golden`;
  - `ephemeris_raw.cpp` + `gen_stations.cpp`: the module's own solvers on exact DE441, the truth the
    packed data is measured against.
- `tests/planets_tests.cpp`, 7 cases (8 since §22.7); goldens `de441_planets.h`, `de441_stations.h`,
  `horizons_planets.h` (`tests/gen_horizons_planets.py`).
- Wiring: CMake `mcApiPlanets`, `MDC_PLANETS_SRCS`, `check_exports.sh` (C11 header),
  `check_wasm_split.sh`, the TSan check, the bench.

### 22.2 Data

*Since 3.3.0 Saturn–Pluto use a tighter plan, made for planet sign changes: _analysis/17 §6 and §9.
What follows is 3.2.0's.*

**Source.** JPL's DE441 binary `linux_m13000p17000.441`, data records 125 225…182 977 (JD 979 984.5 …
2 828 080.5; 470 340 432 bytes in one HTTP range request; SHA-256 `e2db998d…6f5b`). These are the
coefficients JPL itself evaluates, with nothing in between. The owner chose the route by quality over
JPL's ASCII files (same numbers as text, ~1.6 GB) and Horizons tables (evaluated, rounded output);
§11 had sketched Horizons as the input. The reader reproduces all 52 135 `testpo.441` values in the
span to 2.8e−14 au (rounding).

**Coverage.** TDB JD 988 545.5 … 2 818 795.5: the domain (JD 990 545 … 2 816 795) ± 2 000 days. Light
time, the rate's ±1 h and a shadow search at either end then stay inside the data; the API rejects
times outside the domain as everywhere else.

**Representation** (§10). Barycentric ICRF, au. Chebyshev series per fixed segment; for Mercury, Venus,
the Earth–Moon barycentre and Mars the series carry DE441 minus Standish's Table 2a orbit. Each
coefficient is rounded to a per-body quantum, 0.25·tol/(N+1), and bit-packed at a per-order width, so
a segment is a fixed-stride run of bits. The generator measures every segment between its fit nodes
after rounding and fails if any exceeds the tolerance.

**Budget.** 1″ geocentric, half to the body and half to the Earth: tol = 0.5″ × the body's minimum
geocentric distance. Then tightened for three slow bodies, because a station is timed by the longitude
rate and a shadow end by the slowest direct motion. On the first full-domain data the stations
against exact DE441 were:

| body | worst station before | factor | worst station after | worst shadow end before → after |
|---|---|---|---|---|
| Jupiter | 166 s | 0.25 | 52 s | 52 → 15 s |
| Saturn | 76 s | 0.5 | 24 s | 53 → 25 s |
| Neptune | 60 s | 0.33 | 18 s | 148 → 11 s |

The three cost 14.6 KB together (`TIMING_SCALE` in `gen_planets.py`; the test mirrors it).

| body | segment | degree | segments | bytes | worst after rounding |
|---|---|---|---|---|---|
| Mercury | 128 d | 16 | 14 299 | 954 472 | 0.389″ at 0.55 au |
| Venus | 320 d | 14 | 5 720 | 435 448 | 0.303″ at 0.26 au |
| Earth–Moon barycentre | 320 d | 10 | 5 720 | 306 744 | 0.389″ at 0.26 au |
| Mars | 640 d | 14 | 2 860 | 217 728 | 0.422″ at 0.37 au |
| Jupiter | 2 560 d | 12 | 715 | 67 848 | 0.099″ at 3.9 au |
| Saturn | 5 120 d | 15 | 358 | 34 512 | 0.184″ at 7.9 au |
| Uranus | 5 120 d | 6 | 358 | 15 984 | 0.206″ at 17.2 au |
| Neptune | 5 120 d | 5 | 358 | 13 976 | 0.035″ at 28.7 au |
| Pluto | 5 120 d | 5 | 358 | 13 168 | 0.072″ at 28.5 au |
| **total** | | | | **2 059 880** | |

§10 estimated 1 805 KB. The whole domain needs one or two degrees more for Mercury, Venus and the EMB
than the 1990–2034 development slice they were first chosen on (+240 KB), and the timing factors add
15 KB.

### 22.3 Apparent place

IAU order, each step from its authority:
1. **Light time**: the body at t − τ seen from the Earth at t, three iterations.
2. **Light deflection by the Sun**: SOFA `iauLd`, bm = 1, limiter 6e−6. It is applied behind the
   Sun's disk too, as SOFA does.
3. **Annual aberration**: SOFA `iauAb` with the Earth's barycentric velocity: the EMB's, minus the
   core Moon's velocity (central difference, ±30 min) over 1 + EMRAT.
4. **Frame bias, precession and nutation**: the IAU 2006 frame bias (SOFA `iauBp06`'s ξ0, η0, dα0;
   added in §24), IAU 2006 precession and mean obliquity (the core's) with the **full IAU 2000B**
   nutation (`math/nutation2000b`, 77 terms), into the true ecliptic and equinox of date: the astro
   module's frame. The core Sun and Moon keep the 5-term series (§12); against them a planet's
   longitude differs by up to 0.27″ (RMS 0.076″), the same for every planet. §22.7 explains why
   stations need the full series.

- **The Earth** = DE441's EMB minus the core Moon's share, Moon/(1 + EMRAT). The Moon in the ICRF comes
  from the lunar series' mean ecliptic of date (with §21's correction) through the mean obliquity,
  transposed precession and transposed frame bias.
- **TT is taken for TDB** (< 1.7 ms).
- **Segment anchoring:** a rate's two points (±1 h) are one pair: every Earth lookup on the segment of
  an anchor time, and the body's on the one segment the first point's light-time lookup uses. So both
  values come from the same polynomials and a join never enters a rate. (Before §24 each point
  anchored its own light time, and a sub-second window at each join mixed two fits.)
- **Bodies 4–9 are DE441's system barycentres.** Their offset from the planet's centre is at most
  ~0.1″ (Pluto: Charon holds the barycentre 2 100 km from Pluto's centre, 0.10″ at 28.5 au) and
  ≤ 0.08″ for Jupiter, from JPL's satellite masses and orbits. Planet centres would need JPL's
  satellite ephemerides, which cover only a few centuries.

### 22.4 Verification

**Packed data against raw DE441** (2 700 random epochs, `de441_planets.h`): within the generator's
tolerance for every body. The generator itself checks every segment.

**Against JPL Horizons, astrometric ICRF (quantity 1), the whole domain** every 97 days, 18 826 rows per
body (`planets_horizons_check.cpp`; the golden keeps every 29th). Light time only, so no frame model
enters: this is the data and the light-time chain alone.

| body | RMS | worst | distance RMS |
|---|---|---|---|
| Mercury | 0.031″ | 0.213″ | 20 km |
| Venus | 0.039″ | 0.461″ | 13 km |
| Mars | 0.024″ | 0.292″ | 18 km |
| Jupiter | 0.016″ | 0.090″ | 59 km |
| Saturn | 0.023″ | 0.143″ | 177 km |
| Uranus | 0.034″ | 0.139″ | 653 km |
| Neptune | 0.008″ | 0.023″ | 220 km |
| Pluto | 0.013″ | 0.064″ | 288 km |

Every millennium from −1999 is within 0.01″ RMS of these figures. There is no era dependence.

**Against Horizons, apparent ecliptic of date (quantity 31), 1962–2026** every 5 days, 4 725 rows per
body (the golden keeps every 7th, plus every row within 1° of the Sun). In that span Horizons' frame is
corrected to the measured pole. The direction differs by 0.058–0.069″ RMS for every body, worst
0.07–0.39″ (0.052–0.064″ before the frame bias of §24). It decomposes (`planets_q31_terms.py`) into:

| part | size | cause |
|---|---|---|
| constant in longitude | +0.047″ (+0.040″ before the frame bias) | Horizons' IAU 1976/1980 equinox against IAU 2006's (Horizons' manual: its RA origin differs from IAU 2006/2000A by about −53 mas) |
| latitude ∝ sin λ | 0.036″ (0.043″ before) | the obliquity constants: IAU 1976 84 381.448″, IAU 2006 84 381.406″ |
| shared by every body at an epoch | 0.013″ RMS | what remains of the two frames of date; no nutation period stands out (≤ 0.0008″ at each) |
| per body | 0.032″ RMS | the data, as quantity 1 shows |

Only the last part is the planets module's. (With the core's 5-term nutation, the first commit's
frame, the shared part was 0.077″: §22.7.)

**Behind the Sun's disk** (elongation < 0.3°, 12 rows): up to 2.19″. Horizons applies no deflection
there; SOFA's formula keeps it, peaking at 2.3″ near 0.2° where the limiter takes over. The planet is
hidden then. The IAU formula is kept, with its own band.

**Stations and cycles against exact DE441**: the same solvers, with `ephemeris_raw.cpp` in place of the
packed data. Eleven windows, 10 years each from −1999, −1500, −1000, −500, 0, 500, 1000, 1500, 2500
and 2989, and 20 years from 2000 (`planets_station_compare.py`):

| body | stations | RMS | worst | cycles | shadow ends RMS / worst | station longitude worst |
|---|---|---|---|---|---|---|
| Mercury | 753 | 3.3 s | 52.0 s | 374 | 0.9 / 3.6 s | 0.19″ |
| Venus | 154 | 5.2 s | 17.7 s | 75 | 2.4 / 6.8 s | 0.33″ |
| Mars | 112 | 6.9 s | 22.6 s | 55 | 2.2 / 9.2 s | 0.18″ |
| Jupiter | 220 | 4.9 s | 52.4 s | 105 | 3.2 / 15.1 s | 0.08″ |
| Saturn | 230 | 4.1 s | 23.0 s | 109 | 7.4 / 24.6 s | 0.11″ |
| Uranus | 236 | 4.7 s | 17.7 s | 109 | 11.5 / 30.3 s | 0.10″ |
| Neptune | 240 | 2.7 s | 17.6 s | 114 | 3.5 / 11.3 s | 0.02″ |
| Pluto | 239 | 3.7 s | 16.7 s | 114 | 8.6 / 45.4 s | 0.05″ |

Every station is found with the same kind. The bands are 60 s for stations and shadow ends and 0.5″
for station longitudes. (Table re-run after §24's fixes; it moved by ≤ 0.5 s.)

**The whole domain** (added in §24, which found that the windows' 60 s did not hold everywhere): the
same comparison over every station from −1999 to 2999.

| body | stations | RMS | worst | shadow ends RMS / worst | station longitude worst |
|---|---|---|---|---|---|
| Mercury | 31 520 | 3.0 s | 68.3 s | 0.9 / 5.5 s | 0.24″ |
| Venus | 6 254 | 5.7 s | 59.6 s | 2.4 / 9.5 s | 0.43″ |
| Mars | 4 683 | 7.0 s | 86.6 s | 2.3 / 16.0 s | 0.32″ |
| Jupiter | 9 156 | 3.7 s | 56.8 s | 3.4 / 15.6 s | 0.08″ |
| Saturn | 9 660 | 4.3 s | 81.4 s | 6.7 / 37.7 s | 0.13″ |
| Uranus | 9 881 | 5.2 s | 50.2 s | 11.9 / 71.3 s | 0.14″ |
| Neptune | 9 940 | 2.8 s | 44.8 s | 3.6 / 17.1 s | 0.02″ |
| Pluto | 9 959 | 3.1 s | 48.2 s | 5.6 / 45.8 s | 0.07″ |

The worst cases sit at segment joins, where two fits' slopes differ and a slow turn magnifies it.

**Against stations timed from Horizons' own apparent longitude** (2019–2026, 137 stations;
`tests/gen_horizons_stations.py`, §22.7), worst |Δt|: Mercury 4.9 s, Venus 7.6 s, Mars 9.8 s, Jupiter
12.7 s, Saturn 9.9 s, Uranus 19.6 s, Neptune 21.2 s, Pluto 36.1 s. On exact DE441 the figures are the
same within a few seconds, so this is the two frames of date plus the 3 s of Horizons' printed digits,
enlarged by how slowly a far planet turns.

**NAOJ** (right-ascension stations, the almanac's definition): Mercury 2026, six stations, −10.6 … +24.0 s
against NAOJ's minute-rounded instants (NAOJ ΔT 69 s).

**Census** (`stations.cpp` instrumented; starts every 3 days in the eleven windows; 81 720 station
searches and 25 056 cycles, 0 failed):

| | used at most | cap |
|---|---|---|
| scan steps | Mercury 26, Venus 69, Mars 75, Jupiter 15, Saturn 13, Uranus 12, Neptune 11, Pluto 11 | 44, 110, 117, 30, 29, 28, 28, 28 |
| Illinois iterations | 17 | 100 |
| shadow steps, back / forward | 1 / 1 | 8 / 8 |

### 22.5 Cost, size, gates

At the module's first commit (`f59b84a`); §24 has the final figures.

| | |
|---|---|
| `mdcPlanetEcliptic` | Mercury 2.21 µs, Jupiter 1.62 µs (`-O2`); 3.34 / 2.73 µs (`-Os`); budget 5 µs |
| `mdcPlanetLongitudeRate` | 4.44 µs |
| `mdcNextPlanetStation` | Mercury 76 µs, Mars 143 µs (budget 1 ms; the census's worst, 75 scan steps, is ~0.4 ms) |
| `mdcNextRetrogradeCycle` | Mars 313 µs (budget 3 ms) |
| native, `-Os`, dead-stripped | core 75 144 B; core + planets 2 159 184 B; all three 2 179 176 B |
| WASM | core 40 622 B, byte-identical with every module linked; all three 2 128 851 B |
| suite | 146 cases / 79 581 assertions (79 572 under emscripten) |
| tidy / TSan / exports | 0 / 0 / OK (`mdc_planets.h` compiles as C11) |
| NDK | both ABIs link `-shared` (2.18 MB); the Android test binary links |

Coverage, whole library: 98.09 % lines, 95.05 % regions, 89.23 % branches. The planets TUs run every
line but two (the station scan's exhaustion, untaken in the census); their missed regions and branch
sides are failure returns, a lookup outside the data, which no in-domain call reaches.

### 22.6 Open, or not done

- **JPL's data terms** (§4.2): its FAQ says "No permissions are needed" and considers the data public
  domain. JPL is credited in `LICENSE`.
- **The core's 5-term nutation** still costs the core Sun's and Moon's true-of-date longitudes ~0.08″
  RMS against a full model (§12 keeps it). The planets no longer use it (§22.7). Changing the core's
  would be a core change with a characterization regeneration; it is not proposed here.
- **Chiron**: §23.

### 22.7 Found after the first commit: the frame's rate decides a slow planet's station

**What was wrong.** `f59b84a` put the planets in the core's frame of date, with the 5-term nutation,
so they would match the core Sun and Moon. For positions that costs 0.077″. For stations it costs far
more. A station is the zero of the longitude's rate, and the terms the truncation leaves out change
that rate by up to ~0.05″/day. A slow planet turns by about 2″/day² (Neptune), so its station moves by
up to tens of minutes. The tests could not see this: they compared the solver against itself on exact
DE441, in the same frame.

**Measured.** Stations of the eleven windows on exact DE441, the first commit's frame against the
fixed one, worst shift: Mercury 21 s, Venus 37 s, Mars 2.4 min, Jupiter 9.6 min, Saturn 16 min,
Uranus 30 min, Neptune 52 min, Pluto 44 min. Up to 1.7 min of that is aberration from the EMB's
velocity instead of the Earth's (a 27-day wobble of 0.009″, whose rate is 0.002″/day); the rest is the
nutation.

**Fixed** (`apparent.cpp`):
- the frame of date takes the full IAU 2000B. The series moved from `src/astro/` to `src/math/`
  (`nutation2000b`, `delaunay_multiples.h`), so both modules share it and neither depends on the other.
  No core function calls it: every core output is bit-identical, and the core-only WASM build is
  still 40 622 bytes;
- `math/frames` gained `NutationRot(const EarthTilt&, dir)`, the same matrix from given angles; the
  core's `NutationRot(tt, dir)` now calls it, with identical arithmetic;
- aberration uses the Earth's velocity.

**Checked against JPL, not against ourselves.** `tests/gen_horizons_stations.py` times stations from
Horizons' hourly apparent longitudes, 2019–2026. In that span Horizons' frame follows the measured
pole, so its rate is the observed one. 137 stations, worst |Δt| per body:

| | Mercury | Venus | Mars | Jupiter | Saturn | Uranus | Neptune | Pluto |
|---|---|---|---|---|---|---|---|---|
| `f59b84a` (5-term nutation) | 17 s | 28 s | 68 s | 5.0 min | 10 min | 26 min | 28 min | 37 min |
| now | 4.9 s | 7.6 s | 9.8 s | 12.7 s | 9.9 s | 19.6 s | 21.2 s | 36.1 s |

`planets_stations_match_horizons` pins the second row. Its derivation needed care twice:
- **The fit window.** A first version fitted ±4 days, which a quartic cannot follow through the
  nutation's 13.66-day term (0.23″). The fitted "stations" were then minutes off, for Horizons' data
  and for ours alike. ±12 h is exact and leaves ~3 s of noise from the printed 1e−7°.
- **Duplicates.** Near a slow planet's station the hourly change is below the printed precision, and
  its sign can flip twice; such a pair is one station.

Costs: a position is 2.2 µs (1.5 before: the full nutation and two more Moon evaluations), inside its
5 µs budget. The Horizons apparent comparison improved too (§22.4): 0.09–0.10″ → 0.05–0.06″ RMS. The
compressed data's own cost, packed against exact DE441, is unchanged (§22.4's table). The station and
cycle goldens were regenerated in the new frame.

## 23. Phase 2, step 11 — Chiron

2060 Chiron joins the planets module as NAIF body 2002060, from JPL's own small-body solution over
JPL's own span (§12: "JPL data, 1600–2500 only").

### 23.1 What landed

- `src/planets/chiron_data.cpp`: generated, 19 968 bytes of packed coefficients. It is its own file, so
  the DE441 data file did not have to change beyond one declaration (`kDe441SeriesCount`).
- `planet_data.h`: series index `kChiron`, `kChironSeries`, `SeriesAt(index)`.
- `mdc_planets.cpp`: NAIF 2002060. `stations.cpp`: Chiron's scan step (20 d) and synodic period
  (372.65 d, from JPL's mean motion 0.019552262°/day).
- `tools/planets/gen_planets.py chiron-study | chiron`: least squares on the daily samples.
- `tests/gen_horizons_chiron.py` → `tests/goldens/horizons_chiron.h`; four `[planets]` cases.
  `gen_horizons_stations.py` now exposes its station timing as a function, which the Chiron
  generator imports; it reproduces its own golden byte for byte.
- `tools/planets/fetch_horizons_chiron.sh`: every Horizons table used.

### 23.2 Source and span

- **Source:** JPL Horizons, `COMMAND='2060;'`, solution **JPL#171** (dated 2026-06-05; 6 026
  observations, 1895–2026). Integrated with the small-body perturbers SB441-N16, consistent with
  DE441. Daily barycentric ICRF positions, TDB, 328 720 days.
- **Span:** 1600-01-01 … 2500-01-01 TDB, exactly JPL's: Horizons clips requests beyond 2500. Outside it
  every call is `ArgumentRange`, at any time the core accepts.
- **Near the ends:** a position needs Chiron one light time earlier (1.0–2.8 h; 1.22 h at the start,
  8.79 au), so the first ~1.2 h of 1600 are `ArgumentRange` too. At the end, positions and rates are
  answered up to 2500-01-01 00:00 TDB exactly: every lookup there is one light time earlier, and the
  rate's pair is anchored inside the data. (An earlier revision said the last hour of 2499 failed.)

### 23.3 Data

- **Budget:** 0.5″ at Chiron's closest approach (7.4 au), ×0.01: Chiron costs a few KB at any
  tolerance, so it is fitted 100× tighter than a planet. Segments must divide the span
  (328 719 d = 3·19·73·79) so the data ends at 2500; `chiron-study`:

| segment | lowest degree meeting the tolerance | bytes |
|---|---|---|
| 1 387 d | 12 | 20 352 |
| **1 501 d** | **13** | **19 968** (chosen) |
| 4 161, 4 503, 5 767 d | none up to 16 | — |

- **Error:** worst at any of the 328 720 daily samples after rounding, 8.3e−8 au: 0.0023″ at 7.4 au.
- **Why the segments are short:** Chiron's eccentric orbit (e = 0.38) and its Saturn encounters need
  shorter segments than Saturn itself.

### 23.4 Verification

All against JPL Horizons (`chiron_*` cases; RMS / worst):

| check | measured | band |
|---|---|---|
| packed series vs its source, 400 days | worst 2.1e−8 au (0.0006″) | the tolerance |
| astrometric ICRF, 1600–2500, 848 rows | 0.011″ / 0.050″; distance 27 km | 0.013″ / 0.06″ / 30 km |
| apparent ecliptic of date, 1962–2026, 676 rows | longitude 0.039″ / 0.046″, latitude 0.025″ / 0.043″ | 0.045 / 0.055 / 0.03 / 0.05″ |
| stations from Horizons' hourly longitudes, 46 | RMS 7.2 s, worst 25.3 s | 30 s |

Per station window: 1600–1607 worst 11.7 s, 2019–2026 25.3 s (Chiron near aphelion, turning slowest),
2492–2499 13.3 s. The apparent longitude's RMS is mostly Horizons' 0.04″ equinox (§22.4).

**What the compression costs.** The same stations and cycles on a 10× tighter fit of the same samples
(26 KB): every station and shadow end within 0.1 s, and station longitudes within 0.0001″.

**Census** (starts every 3 days in the three windows: 4 887 station searches and 1 290 cycles,
0 failed): scan steps ≤ 13 of 28; Illinois ≤ 15 of 100; shadow steps 1 / 1 of 8.

### 23.5 Cost, size, gates

At `7d22156`; §24 has the final figures.

| | |
|---|---|
| `mdcPlanetEcliptic` (Chiron) | 1.70 µs (`-O2`), 2.81 µs (`-Os`) |
| `mdcNextPlanetStation` (Chiron) | 39 µs / 66 µs |
| native, `-Os`, dead-stripped | all three modules 2 195 880 B (planets `__text` +6 656, `__const` +2 080 688) |
| WASM | core 40 622 B, byte-identical; all three 2 148 891 B |
| suite | 150 cases / 81 628 assertions (81 619 under emscripten) |
| tidy / TSan / exports / NDK | 0 / 0 / OK / both ABIs link `-shared`, the Android test binary links |
| coverage | 98.13 % lines, 95.56 % regions, 90.46 % branches |

### 23.6 Limits

- **The span is JPL's.** Chiron's orbit is chaotic over centuries (it crosses Saturn's), and JPL
  integrates small bodies only over 1600–2500. No trusted source extends it.
- **The position is JPL's nominal solution.** Its own uncertainty grows away from the observed arc
  (1895–2026); Horizons publishes the nominal, and so does this module.

## 24. Review pass before the owner's review

On `7d22156`, the code-complete state. The owner asked for it on 2026-10-21: gather the topics first,
then review them with 5–10 agents.

### 24.1 How

- **Topics:** eight, one review agent each: the core's corrections (§19–§21), chart math, astro
  events, planets data, planets physics, tests and goldens, build and portability, docs.
- **Verification:** every finding went to an agent of its own, told to refute it by rebuilding,
  probing or reading the source.
- **Outcome:** 56 findings: **53 confirmed** (6 major, 28 minor, 19 nit), 2 refuted, 1 uncertain.
- **Fixed:** all 53, in three commits: `53e004c` (code), `8b1ce24` (gates and tests), and the docs
  and LICENSE commit that adds this section.

### 24.2 The six major findings

| finding | fix |
|---|---|
| a sidereal crossing searched at the current sidereal longitude could return `from` itself (~40 % of sidereal returns from a natal instant) | a target within 1e-12 rad of the current longitude answers one revolution out; an answer equal to `from` moves to the next representable instant (`crossings.h`); `astro_sidereal_returns_are_the_next_revolution` |
| the characterization lock, 1e-9 relative, let ~0.8 s through on an instant, so it could not see the corrections' sub-second moves | 1e-12 relative, with a stated absolute band only for solver instants and finite-difference fields; the planets join the golden (144 values) |
| `check_wasm_split.sh` reported OK when em++ failed, measuring a previous run's files | old outputs removed first; a failed build fails the gate |
| api.md: stations within 60 s of exact DE441 "over the whole domain" — that was the windows' figure | the whole-domain comparison (§22.4): worst 87 s (Mars, at a segment join) |
| the Moon's distance "unchanged" by §21; its 29.2 km RMS read as series error | the correction moves it by up to 810 km (−2000…−1500); it is mean −10.5 km, RMS 10.6 km against DE441's geometric range in every era; the 29.2 km is Horizons' light-time-aberrated "delta" (moon-position.md §7) |
| README: the Sun and Moon still "bit-identical" to astronomy-engine | the oracle checks the transcription under the corrections; README and tests/README say so |

### 24.3 What moved

- **Planets frame:** the IAU 2006 frame bias, B = R1(−η0) R2(ξ0) R3(dα0), as SOFA `iauBp06` to
  1e-12 rad. Positions move ~0.01″, stations < 1 s. Against Horizons' quantity 31 the RMS reads
  0.058–0.069″ (0.052–0.064″ before); the frame-free quantity-1 check is unchanged.
- **Rates:** both points of a rate on one segment of the body (§22.3). The jump at a join, up to
  1.0″/day over a sub-second window, is now 0.003″/day.
- **Stations:** a scan sample exactly on a station ends the scan; a station exactly at `from` is
  not "after" it. The window figures of §22.4 moved by ≤ 0.5 s.
- **Eclipse seed:** the mean syzygy gains Meeus' T²…T⁴ terms (0.22 d at −2000). Eight eclipse peaks in
  the characterization golden moved by ≤ 0.19 s; nothing else did.
- **Goldens:** the IAE table drops three printed repeats (139 → 136 rows); the USNO goldens record
  their fetch date and SHA-256.
- **Chiron's edges:** answered up to 2500-01-01 00:00 TDB; the first ~1.2 h of 1600 are
  `ArgumentRange`, now stated in `mdc_planets.h` (§23.2).
- **Docs:** the figures the corrections had left stale, the attribution in LICENSE (NASA's canons,
  IAE, USNO, NAOJ, the core's DE441 rows), and the size and speed tables re-measured.

### 24.4 Final state (2026-10-21)

| | |
|---|---|
| suite | 153 cases / 97 359 assertions (97 348 under emscripten) |
| tidy / TSan / exports / WASM split | 0 / 0 / OK / OK |
| NDK | both ABIs link `-shared`; the Android test binary links |
| coverage | 97.64 % lines, 95.39 % regions, 90.24 % branches (untaken: tests/README) |
| native, `-Os`, dead-stripped (`__text` / `__const`) | core 26 872 / 9 392 B; core + astro 41 004 / 13 040 B; all three 48 184 / 2 093 800 B (dylib 2 195 960 B) |
| WASM (`-Oz`) | core 40 622 B, byte-identical with every module linked; core + astro 60 925 B; all three 2 149 740 B |
| `-O2` / `-Os` | `mdcPlanetEcliptic` Mercury 2.25 / 3.35 µs, Chiron 1.70 / 2.73 µs; `mdcNextPlanetStation` Mars 145 / 212 µs; `mdcNextRetrogradeCycle` Mars 321 / 466 µs |

Still the owner's: the review of all Phase-2 code and goldens.
