# Astrology extension: planets, stations, eclipses, chart math (plan, revision 2)

Status: **PLAN, revision 2 (2026-10-20). Awaiting the owner's approvals in §4. Nothing in `src/`
has changed.** Branch `feat/astrology-extension`, from `master` `efae30d` (3.1.0).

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

RA and longitude stations are different instants. NAOJ's Mercury RA station is 2026-02-25 16:46 UT;
the longitude station is on Feb 26. Shadows are crossings of the station longitudes,
validated against DE441-derived crossings.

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
