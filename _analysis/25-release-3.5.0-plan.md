# 3.5.0 plan: what the library adds for a client that moves all its astronomy onto it

Status: **approved 2026-12-19, implemented with the split in §9.** Base: v3.4.0
(`ca74c0c`); `tests/run_tests.sh` passes on it today (246,943 assertions in 175 test cases). Probes and raw
outputs are in [25-probes/](25-probes/README.md). A figure marked *measured* was measured in this session on
that tree (the probe is named); *read* was read in the source named; *planned* is not yet measured.

The client calculates the Sun, Moon, phases, rise and set, lunar days, signs, charts and eclipses with its own
fork of an older engine and with another ephemeris package. It moves everything onto this library. It accepts
every correction the library makes, including visible ones, so the only question is what the library must add.
Its request list is cited below by its item IDs (E1–E10, L1–L11) only so that each item can be traced.

## 1. Decisions

**Settled by the owner** (their words are in the task; this plan builds them):
- Phase names: one new function, `mdcPhaseUsno`; Rudhyar's names stay the existing `mdcPhaseOctant`; both return
  the same eight values and the application chooses.
- A sidereal user's lunar day is the tithi, as the Positional Astronomy Centre (India) defines it. The
  `ceil(age)` day is dropped.
- Krishnamurti, Raman and Fagan–Bradley ayanamsas, mean and true Lilith, Ceres, Pallas, Juno and Vesta go in.
- The 3.4.0 changelog is corrected in this release. Release as 3.5.0 (minor). Afterwards a note for the client,
  outside the repository (§8).

**Settled by the rules** (CONTRIBUTING step 1; I decided them, the owner can overrule any):

| # | Decision | Why |
|---|---|---|
| R1 | Tithi uses apparent longitudes of date. | *Measured:* the library's apparent Moon − Sun reaches three printed Indian Astronomical Ephemeris tithi ends within 3.0, 1.6 and 2.5 s; the same instants with geometric longitudes would be 35–38 s off (Sun aberration, 20.5″ at 0.55–0.59″/s). |
| R2 | Each new ayanamsa is the author's own printed table inside the years it prints, continued outside them by the author's own rate where he gives one, else by IAU 2006 precession from the table's end; then, as for Lahiri, plus the nutation in longitude. | *Measured (§2.5):* no one-constant model reproduces Krishnamurti's table inside its 1′ unit (best worst-case 51″); Raman's own rule agrees with his table within 1.0″, IAU 2006 does not (3.4″ and 6.3″); Fagan–Bradley's 1950.0 anchor plus IAU 2006 is 1.3″ from his 2000 row. Adding the nutation keeps a sidereal longitude free of the nutation wobble, as Lahiri's published definition does. |
| R3 | Twilight and transit follow USNO: Sun's centre at −6°, −12°, −18° geometric; "culmination" is the meridian transit, not the highest altitude. | *Measured:* 47 of 47 civil-twilight beginnings and ends and 45 of 45 Moon transits on USNO's printed minute. The highest point differs from the transit by up to 12.6 min on those days. |
| R4 | Ceres, Pallas, Juno and Vesta cover 1600–2500, as Chiron does; JPL's nominal range for them. | Horizons gives all four over exactly that span (research report, §4). The same range keeps the planets module's range rule one sentence long. |
| R5 | Eclipse magnitudes and contacts use the shadow conventions the library already follows (NASA's canons: Danjon's 1.01 enlargement). | `src/astro/eclipses.cpp` and `docs/api.md` already say so; two conventions in one module would be a defect. |
| R6 | `mdcPhaseUsno` also returns the whole-percent figure it rounds to. | The rounding is part of USNO's published answer; returning it keeps name and number from disagreeing. |

**Answered by the owner (2026-12-19):**
1. **Which "Lilith"?** The published element sum: Simon et al.'s mean longitude of perigee plus 180° for the mean
   orbit, JPL's longitude of periapsis Ω + ω plus 180° for the osculating one, both tested against Horizons' own
   columns. (The other reading, the apogee point where the apse line meets the sky, differs by up to 6.9′:
   *computed* for the Moon's 5.145° inclination.) §2.6.
2. **Page scans of books in the repository.** Not committed. The 17 page images the research cites
   (Krishnamurti, Raman, the Indian Astronomical Ephemeris) are third-party works. They were copied to
   `MoonDataCalculator_Library-sources/25-page-scans/` next to the repository, checked against their SHA-256 and
   removed from the working tree. The repository keeps only the transcribed values, the page locators and the
   digest of each image (`25-probes/codex-research/MANIFEST.sha256`).

## 2. The additions

Every new function follows the library's conventions (stateless, status 0 or 5, NaN time on success when the
search leaves the supported range, outputs read only on 0). Each section gives the definition and source,
the proposed interface, the test data, the accuracy check and the cost. What every function touches is in §4.

### 2.1 `mdcPhaseUsno` (core)

- **Definition.** USNO's phase name for a civil day: the lit fraction of the disc at local noon rounded to
  a whole percent; 0 is New, 50 is First or Last Quarter, 100 is Full, below 50 a crescent, above a gibbous,
  waxing while the elongation is under 180°. USNO publishes the result (`/api/rstt/oneday`, `curphase` and
  `fracillum`), not the rule; the rule is the library's own wording of it, and is verified against the answers.
- **Interface.**
  ```c
  /* USNO's name for the Moon's phase at t, with the whole percent it rests on. *phase takes mdcPhaseOctant's
   * eight values: 0 New, 1 Waxing Crescent, 2 First Quarter, 3 Waxing Gibbous, 4 Full, 5 Waning Gibbous,
   * 6 Last Quarter, 7 Waning Crescent. *percent is mdcPhaseInfo's lit fraction x 100, rounded half up.
   * USNO applies it at local noon of a civil day: pass that instant for its day name. */
  MDC_API int mdcPhaseUsno(double t, int* phase, int* percent);
  ```
- **Test data.** USNO one-day answers. Today's 485-day file comes from an earlier session's cache; the
  generator (`tests/gen_usno_goldens.py`, extended) will refetch it and add about 1,500 days spread over 1700–2100 at
  three UTC offsets, with the response digests in the golden's header.
- **Accuracy.** *Measured:* identical on 485 of 485 cached days (`usno_phase_check.cpp`). Planned: the
  1,500-day sample; the limit is the measured number of differing days (a mismatch needs the lit fraction within
  USNO's own ephemeris error of a rounding boundary).
- **What users must be told** (to go in `docs/conventions.md`; *measured*, 1950–2050, `usno_day_counts.cpp`):

  | | at UTC | at UTC−5 |
  |---|---|---|
  | Full Moon is named on one / two / no day (1,250 full moons) | 1,041 / 203 / 6 | 1,013 / 229 / 8 |
  | New Moon, one / two / none (1,249) | 1,033 / 215 / 1 | 1,019 / 219 / 11 |
  | First Quarter named on any day (of 1,249) | 136 | 111 |
  | Last Quarter named on any day (of 1,249) | 140 | 111 |

  So a quarter is named on a day for only about one lunation in nine (the 50 % window is narrow), and a
  Full Moon is sometimes named on two days or on none. The six UTC full moons with no Full Moon day are
  1965-02-16, 1984-02-17, 2003-02-16, 2016-12-14, 2025-12-04 and 2044-12-04. Example, UTC noon: 2025-12-04
  Waxing Gibbous 99 %, 2025-12-05 Waning Gibbous 99 %, 2026-01-03 Full Moon 100 %. The counts were checked a
  second way, by counting runs of consecutive day names from `usno_phase_check` (the probe that reproduces USNO's
  485 answers): identical.
- **Cost.** One phase evaluation (0.92 µs measured by the benchmark for `mdcPhaseInfo`) plus the elongation.

### 2.2 `mdcTithi` (core)

- **Definition.** A tithi ends each time the Moon's geocentric longitude gains another 12° on the Sun's; 30 per
  lunation. The first ends at 12°, the thirtieth at the new moon. Source: Indian Astronomical Ephemeris 2022,
  Part VI pp. 378–379; Positional Astronomy Centre, *Rashtriya Panchang*, "Details of the Panchang"
  (research report §2). The IAE defines lunar phases by apparent longitude difference (pp. 449, 451–452); the
  tithi paragraphs do not name the column for every crossing, so apparent is the best-supported reading
  and the measured agreement (R1) decides it.
- **Interface.**
  ```c
  /* The tithi containing t: one of 30 steps of 12 degrees in mdcElongation. *tithi is 1..30: 1-15 waxing
   * (15 the full moon), 16-30 waning (30 the new moon; the Indian Astronomical Ephemeris prints these as
   * S 1-S 15, K 1-K 14 and K 30). *start and *end are the instants mdcElongation reaches (tithi-1)*12 and
   * tithi*12 degrees, start <= t < end, in engine seconds; NaN when the search leaves the supported range.
   * Independent of ayanamsa and of place. Returns 5 for an invalid t or a null pointer. */
  MDC_API int mdcTithi(double t, int* tithi, double* start, double* end);
  ```
- **Test data.** The Indian Astronomical Ephemeris 2024–2027 prints every tithi end to 0.1 min IST (6 s),
  about 1,500 ends. `tools/accuracy/iae.py` already reads those four issues for the Lahiri and sign-change
  checks; tithi rows extend it. The 2018–2022 issues (archive.org) add five more years. Plus the *Rashtriya
  Panchang* for a cross-check to 1 min.
- **Accuracy.** *Measured on three printed ends* (`tithi_vs_iae.cpp`): K 4 and K 5 on 2022-03-22 and K 30 on
  2022-01-02; ours − IAE = −3.0, −1.6, −2.5 s against a print resolution of ±3 s. All three are early by
  about the same amount, which the 1,500-point comparison will show to be noise or a convention (the IAE
  rounding). Limit: measured, rounded up.
- **Cost.** Two root solves on the elongation (secant from the mean rate, as the phase events); same order as
  `mdcNextPhaseAfter`.

### 2.3 `mdcSunAltitudeCrossings` and `mdcMoonTransit` (core)

- **Definition.** Sun at a given altitude: the Sun's centre crosses a geometric (airless, as
  `mdcSunHorizontal`) altitude `altRad`; civil, nautical and astronomical twilight are −6°, −12° and −18°
  (USNO: <https://aa.usno.navy.mil/faq/RST_defs>). Sunrise/sunset's −50′ stays in `mdcSunRiseSet`. Golden and
  blue hour have no authority, so the library defines none: the caller passes the altitude. Moon transit:
  the Moon crossing the local meridian (upper) or its anti-meridian (lower); USNO lists the upper one as
  "Upper Transit"; its listing rule (only when the body is above the horizon) stays the caller's.
- **Interface.**
  ```c
  /* The Sun's centre crossing the geometric altitude altRad (no refraction, as mdcSunHorizontal) in
   * [dayStart, dayStart + 86400): *rising the upward crossing, *setting the downward one; NaN when absent.
   * altRad in [-pi/2, pi/2]. Twilight: -6, -12 and -18 degrees. */
  MDC_API int mdcSunAltitudeCrossings(double dayStart, double lonRad, double latRad, double altRad,
                                      double* rising, double* setting);
  /* The Moon's upper and lower meridian transits in [dayStart, dayStart + 86400); NaN when absent.
   * Meridian transit, not highest altitude (they differ by up to 12.6 min on the days measured). */
  MDC_API int mdcMoonTransit(double dayStart, double lonRad, double latRad, double* upper, double* lower);
  ```
- **Test data.** USNO: the one-day answers (civil twilight and transits; the repository already caches 48
  site-days) and the yearly tables (`/calculated/rstt/year`, tasks 2, 3 and 4: civil, nautical, astronomical to
  the minute, with `////` and `====` marking a Sun that never crosses the limit). The generator extends
  `tests/gen_usno_goldens.py`; sites are chosen around each threshold's grazing latitude (about 48.6° N for −18°).
- **Accuracy.** *Measured* with the existing calls (`usno_day_events.cpp`): civil twilight beginnings 47 of 47 and
  ends 47 of 47 on USNO's printed minute (RAW RMS 0.30 and 0.29 min, worst 0.49 min), Sun upper transit 46 of 46
  (0.32 min), Moon upper transit 45 of 45 (0.31 min), no presence disagreements. Planned: the yearly tables at
  nine latitudes from 0° to 66.5°, presence included.
- **What the code must do (measured trap).** The rise/set scan's step bands are tuned to the Sun grazing −50′.
  At −18° and 50° N, June–July 2026, a 3-hour scan missed 2 of 9 astronomical-twilight events. The step
  bands must move with the threshold.
- **Cost.** One scan, like `mdcSunRiseSet`; benchmark case added.

### 2.4 Void-of-course primitives: `mdcMostRecentMoonAspect`, `mdcNextMoonAspect` (planets)

- **Definition.** An exact aspect is an instant at which the Moon's apparent longitude minus a body's apparent
  longitude (both of date, `mdcMoonEcliptic`, `mdcSunEcliptic`, `mdcPlanetEcliptic`) equals +angle or −angle.
  The caller passes the bodies (NAIF codes as `mdcPlanetEcliptic` takes them, plus 10 for the Sun) and the
  angles in [0, π]. "Void of course" is *not* defined by the library: no published authority fixes its bodies
  and angles (William Lilly's 1647 rule differs from the modern one, and the modern one's original is not
  online), so the library gives the primitive and the caller owns the convention. A void period runs from the
  most recent aspect to the Moon's next sign change (`mdcNextZodiacIngress`, the sidereal or the constellation
  variant).
- **Interface.**
  ```c
  /* The Moon's most recent exact aspect strictly before `before`, over `bodyCount` bodies and `angleCount`
   * angles: the latest instant at which Moon minus body longitude equals +angle or -angle. *bodyIndex and
   * *angleIndex say which pair. Returns 5 for an empty list, an angle outside [0, pi], an unsupported body,
   * or when the search would leave the supported range or Chiron's span. */
  MDC_API int mdcMostRecentMoonAspect(double before, const int* bodies, int bodyCount, const double* anglesRad,
                                      int angleCount, double* when, int* bodyIndex, int* angleIndex);
  /* The next one strictly after `from`; the same arguments. */
  MDC_API int mdcNextMoonAspect(double from, const int* bodies, int bodyCount, const double* anglesRad,
                                int angleCount, double* when, int* bodyIndex, int* angleIndex);
  ```
- **Method.** *Measured* (`voc_existing_calls.cpp`, `voc_chiron_envelope.cpp`): over −1999…+2999 every 6 h the
  Moon-minus-body longitude rate stays within 9.563–16.753 °/day for the Sun and Mercury through Pluto, and
  within 11.623–15.463 °/day for Chiron over its 1,314,857 samples. The relative angle only increases, so each
  (body, angle) pair has exactly one root per relative cycle, and no scan grid is needed. The asteroids of §2.7
  move far slower than the Moon; the envelope is re-measured when their data exist.
- **Test data.** JPL Horizons apparent ecliptic longitudes (quantity 31) of the Moon, Sun and planets at
  1-minute steps around each solved instant, by the existing `tests/gen_horizons_planets.py` pattern: 2026–2027
  (about 1,900 aspects) plus a 1900–2100 sample.
- **Accuracy.** Planned: within 5 s of the Horizons-derived instant. Expected: the Moon's longitude is
  0.145″ RMS / 1.10″ worst against DE441 over the full interval (`docs/accuracy.md`), and the Moon gains on a
  body at about 0.5″ per second, so about 0.3 s RMS and 2.2 s worst from the Moon alone; planets add little.
- **Cost.** *Measured* with all 72 pairs (9 bodies × 8 signed angles) solved by plain secant over the existing
  calls, no pruning: **1.26 ms per void-of-course period** (916 positions); 8,022 periods 2000–2050. Ranking
  the pairs by one position per body first should cut that by an order of magnitude; to be measured, not
  assumed. *Measured:* in 1 of 8,022 signs the Moon makes no aspect at all (longest period 57.4 h): the
  caller then sees the previous period reach into the next sign; this belongs in the function's comment.

### 2.5 Fagan–Bradley, Krishnamurti and Raman ayanamsas (astro)

- **Interface.** No new function: `mdcAyanamsa` takes `model` 1 Fagan–Bradley, 2 Krishnamurti, 3 Raman
  (0 stays Lahiri). `mdcNextSunLongitudeSidereal` and `mdcNextMoonLongitudeSidereal` today return 5 for any
  model but 0; they accept 0–3.
- **Definitions, from the original publications** (research report §1; every value read on a scan or page):

  > **2026-12-22.** Fagan–Bradley is now defined by the 1950.0 value of p. 13 and IAU 2006 precession,
  > not by Table III. See [note 28](28-release-3.6.0-review.md#faganbradley).

  | Model | Printed definition | Data to embed | Outside the printed years |
  |---|---|---|---|
  | Fagan–Bradley | Mean vernal point 335°57′28.64″ at 1950.0, i.e. ayanamsa 24°02′31.36″ (Fagan & Firebrace, *Primer of Sidereal Astrology*, p. 14, 16); Table III pp. 142–143: annual mean positions 1800–2000 at 0.1″. | 201 rows | IAU 2006 precession from the nearest row |
  | Krishnamurti | The author's table, Krishnamurti Padhdhati vol. I pp. 140–141: 1840–2001, whole arcminutes; for later years add 50.2388475″ a year (p. 141). | 162 rows | after 2001 the author's rate; before 1840 no author's rule: IAU 2006 from the 1840 row |
  | Raman | Table IV, *Hindu Predictive Astrology* p. 287: 1880–2000 at 1″; the author's own rule (Y − 397) × 50⅓″ (*A Manual of Hindu Astrology*, ch. III; *Hindu Predictive Astrology*, App. A). | 121 rows | the author's rule, shifted to join the table |

  Later "KP" formulas (Nayar, Balachandran, Senthilathiban) are other authors' variants; the author's own table
  takes precedence. The book gives no instant within the year, no mean/true statement, and the Primer's
  Table III precession law is not stated: these gaps are recorded in `docs/sources.md`, not guessed.
- **Why a table, not a constant and a rate.** *Measured* (`kp_table_fit.py`, `ayanamsa_anchor_checks.py`):
  - Krishnamurti, 162 rows, mean step 0.845′ (50.7″ a year, above his own 50.2388475″). The best one-constant fit
    has worst residual 50.6″ with IAU 2006 precession and 51.4″ with his own rate (RMS 27″ and 26″), against a
    printed unit of 60″: only the table reproduces the table.
  - Raman: his rule minus his table is +1.0″ (1900), +1.0″ (1912), +0.7″ (1950), +0.3″ (2000); IAU 2006
    anchored at his 1900 row is 3.4″ and 6.3″ low in 1950 and 2000. His rule is the better model; the table is
    his finer statement.
  - Fagan–Bradley: IAU 2006 from B1950.0 reaches B2000.0 at 24°44′25.43″; Table III's 2000 row gives
    24°44′24.10″ (+1.33″, ten times the printed 0.1″).
- **Test data.** The tables themselves, transcribed twice independently (double entry, difference zero) from the
  scans, plus the printed worked examples: Raman 1912 → 21°10′55″ and 1918 → 21°15′57″; Fagan–Bradley
  24°13′10.38″ at 0 h UT 1963-01-01; Krishnamurti's worked example of 23°15′ (his table's 1963 row). The transcriptions are inputs
  with pinned digests (`tests/fingerprints.py`). Fagan–Bradley's Table III is not among the scans the research
  saved: the Primer must be read from its Scribd text or the archive.org copy
  (`primerofsidereal0000faga`); if neither can be read, Fagan–Bradley ships on its 1950.0 anchor and
  IAU 2006 with 1.3″ stated, and the table follows.
- **Accuracy.** Every printed row within half its printed unit after interpolation; the continuation outside the
  years measured against the table's ends. Stated in `docs/accuracy.md` as agreement with the author's table,
  never as agreement with "the sky".
- **Cost.** About 1.7 KB of tables; negligible time.

### 2.6 Lilith: `mdcMoonApogee` (astro)

- **Definition.** Mean: Simon et al. 1994 mean longitude of lunar perigee ϖ, plus 180°, referred to the mean
  equinox of date, plus the nutation in longitude as `mdcMoonNode` does. Osculating ("true"): the apogee of the
  Moon's instantaneous orbit about the Earth from its geometric geocentric position and velocity
  (Horizons manual, osculating elements; NASA/TM-2004-213230 App. A). The interpolated or "natural" apogee has
  no reproducible published definition and is not included.
- **Mean needs no new data.** *Computed* from the library's own fundamental arguments
  (`src/astro/sidereal.cpp`): F + Ω − l has constant 83.35324312° and quadratic, cubic and quartic terms
  (−37.1582, −0.04497, 0.00018948) identical to Simon et al. §3.4(b.2); the linear term differs by 0.2766″
  per century. So the mean apogee is three lines on polynomials already compiled in.
- **Interface** (the quantity is the published element sum, as the owner decided).
  ```c
  /* The Moon's apogee longitude on the true equinox of date, [0, 2pi), and its rate, radians per day.
   * kind 0 mean: Simon et al. (1994) mean perigee plus pi, plus the nutation in longitude.
   * kind 1 osculating: Omega + omega + pi of the instantaneous geocentric orbit (JPL's longitude of
   * periapsis plus pi). Any other kind: 5. */
  MDC_API int mdcMoonApogee(double t, int kind, double* lonRad, double* rateRadPerDay);
  ```
- **Test data.** Mean: the same polynomial evaluated independently from Simon et al. (with the 0.28″/century
  difference stated), and the three mean arguments against SOFA's `iauFal03`, `iauFaf03` and `iauFaom03`, as the
  mean node is checked against `iauFaom03` today (0.0006″ RMS). Osculating:
  Horizons osculating elements for target 301 about 500@399, DE441 (columns OM, W, IN, EC, A, AD), at about
  1,000 epochs 1600–2500, rotated to the equinox of date; two saved rows are in `25-probes/codex-research`.
- **Accuracy.** Mean: planned sub-arcsecond. **Osculating is not yet measured and is the risk.** The
  eccentricity vector is 18 times more sensitive to velocity error than the orbit plane, which
  `mdcMoonNode` kind 1 matches to 1.36″ RMS / 8.65″ worst by a ±1 h central difference. The same difference
  would give an apogee error of the order of an arcminute (*estimated*), and the position the library
  publishes is apparent, not geometric. A usable true Lilith needs the geometric position and an analytic
  or higher-order velocity from the Moon series. Go/no-go checkpoint inside the commit: if the measured error
  against Horizons is above 1′, ship the mean Lilith alone and report why.
- **Cost.** Mean: about 1 µs (the mean node's measured cost). Osculating: a few Moon evaluations.

### 2.7 Ceres, Pallas, Juno and Vesta (planets)

- **Interface.** No new function. `mdcPlanetEcliptic`, `mdcPlanetLongitudeRate`, `mdcNextPlanetStation`,
  `mdcNextRetrogradeCycle`, `mdcNextPlanetZodiacIngress` and the aspect calls accept the NAIF codes 2000001,
  2000002, 2000003 and 2000004 (Chiron's 2002060 follows the same numbering). Outside 1600-01-01 .. 2500-01-01
  TDB, or within a light time of its start, they return 5, as for Chiron.
- **Source.** JPL's `sb441-n16.bsp`: 16 main-belt perturbers integrated with DE441 as reference, exact segment
  bounds JD −1200525.5 .. 5008242.5 TDB, 645,727,232 bytes
  (<https://ssd.jpl.nasa.gov/ftp/eph/small_bodies/asteroids_de441/>). Chebyshev records are read by byte range
  and pinned by SHA-256 like DE441's. Test data: Horizons observer tables for the same targets (JPL
  solutions #48, #74, #144 and #36, returned for 1600-01-01 .. 2500-12-31), an independent route. **Route
  rule:** if the kernel and Horizons vectors agree to 1e-8 au (about 1.5 km) on the same days, fit the
  kernel (reproducible byte for byte); if not, fit Horizons vectors as Chiron is and say so.
- **Cost, measured** (`asteroid_fit_study.py`: daily Horizons vectors 1900–2100, fitted and packed with the
  module's own routine, segment 512 d, degree 9–16, scaled to 1600–2500 by the day count; the full-span fit
  will replace the scaling):

  | body | tolerance 0.5″ × 0.95 au (as Mars) | tolerance ten times tighter (0.05″) |
  |---|---|---|
  | Ceres | 43 KB | 53 KB |
  | Pallas | 58 KB | 73 KB |
  | Juno | 62 KB | 79 KB |
  | Vesta | 50 KB | 62 KB |
  | **four** | **215 KB** (worst 0.15–0.24″ at 0.95 au) | **267 KB** (worst 0.02–0.04″) |

  The planets module's read-only data is 2,142,600 bytes in `docs/performance.md`, so +10 % or +12.5 %;
  Chiron costs 19,968 bytes. Recommended: the tighter tolerance, because stations and sign changes are
  offered for every body and are sensitive to position error; the extra 52 KB buys ten times the accuracy.
  The core and core + astro builds do not change (the split check keeps them apart).
- **Accuracy.** Planned: full-interval comparison with Horizons observer tables (positions, then stations and sign
  changes by the existing generators), RMS / worst in arcseconds, era and N stated; the fit's own error
  after rounding is in the generated file's header.

### 2.8 Eclipse contacts and local circumstances (astro)

Today `mdcNextLunarEclipse` and `mdcNextSolarEclipse` return the peak and the kind. The largest item; three parts.

- **Lunar contacts and magnitudes.** NASA's definitions (Five Millennium Canon of Lunar Eclipses, Espenak &
  Meeus; shadow enlargement per Danjon, already in the code): contacts P1, U1, U2, greatest, U3, U4, P4 where
  the Moon's limb touches the penumbra and umbra; penumbral and umbral magnitude; gamma.
  ```c
  typedef struct MdcLunarEclipse { double gamma, penumbralMagnitude, umbralMagnitude;
                                   double p1, u1, u2, greatest, u3, u4, p4; /* NaN where absent */ } MdcLunarEclipse;
  /* `peak` from mdcNextLunarEclipse; 5 if no lunar eclipse has its greatest eclipse within an hour of it. */
  MDC_API int mdcLunarEclipseDetails(double peak, MdcLunarEclipse* out);
  ```
  Test data: the NASA catalogue files the repository already pins (`5MKLEcatalog.txt`: gamma, both magnitudes,
  penumbral, partial and total durations for every eclipse). Compared: gamma, magnitudes, P4−P1, U4−U1, U3−U2
  for the 1900–2100 windows already in `tests/goldens/nasa_eclipses.h` and the far windows. NASA gives the
  durations in minutes (its catalogue key); the precision printed is read from the pinned file. Limits are
  measured, rounded up, and wider before 500 AD where NASA departs from DE441.
- **Lunar visibility at a place.** For a place, the Moon's altitude at each contact and whether it is above the
  rise/set altitude then (the caller would otherwise have to rebuild the −(34′ + semidiameter − parallax)
  threshold). No external authority beyond the Moon's position, which is already checked; the test is
  consistency with `mdcMoonRiseSet` at the contacts.
  ```c
  typedef struct MdcLunarLocal { double altitude[7]; /* p1 u1 u2 greatest u3 u4 p4, radians */
                                 int visibleMask; /* bit k set: above the rise/set altitude at contact k */ } MdcLunarLocal;
  MDC_API int mdcLunarEclipseLocal(double peak, double lonRad, double latRad, MdcLunarLocal* out);
  ```
- **Solar local circumstances.** For a sea-level observer on WGS84: first contact C1, second C2, maximum,
  third C3, fourth C4 (C2 and C3 NaN unless total or annular there), magnitude, obscuration, and the Sun's
  altitude and azimuth at each; computed from the topocentric centres of the Sun and Moon (the library's
  positions, vector parallax) as the instants the separation equals the sum or difference of the semidiameters.
  ```c
  typedef struct MdcSolarLocal { double c1, c2, maximum, c3, c4; double magnitude, obscuration;
                                 double altitude[5], azimuth[5]; int visibleMask; } MdcSolarLocal;
  MDC_API int mdcSolarEclipseLocal(double peak, double lonRad, double latRad, MdcSolarLocal* out);
  ```
  Test data, **two sources because one stops in 2026** (*measured, 2026-12-19*): USNO's solar-eclipse API
  (`/api/eclipses/solar/date`) returns contacts to 0.1 s, altitude, azimuth, magnitude and obscuration for
  1999-08-11, 2017-08-21, 2018-07-13, 2023-10-14, 2024-04-08, 2025-03-29 and 2026-08-12 at seven sites. It
  answers HTTP 500 for every 2027 request (four tried, including the 2027-08-02 total eclipse over Spain and
  Egypt) and for 1935-01-05. There is no lunar eclipse service (404). For 2027 onward and for older
  eclipses the oracle is NASA's published Besselian elements with the textbook local-circumstance method
  (Explanatory Supplement, ch. 11), implemented in a test script and first validated against every USNO
  answer; that is a derivation from an authority's data, not another program's output.
- **Accuracy.** Planned: contacts against USNO at each site and eclipse it serves (limits = measured worst,
  rounded up), then the validated oracle for the rest. Observer height is not an argument (USNO takes one; the
  library's rise/set and horizontal functions are sea-level) and is measured as a difference, not hidden.
- **Cost.** Contact solves around the peak, tens of position evaluations; benchmark case added. New code
  is the order of the existing `eclipses.cpp` (336 lines). Linked size: measured at the commit.

### 2.9 Smaller additions (core and astro): each removes arithmetic from the client

| Item | Interface | Definition and test |
|---|---|---|
| L7 Sun right ascension and declination | `mdcSunEquatorial(t, &ra, &dec, &distKm)` (core) | Mirrors `mdcMoonEquatorial`: apparent, true equator and equinox of date. Horizons apparent RA/Dec of date (quantity 2) as the oracle. |
| L9 rise/set over a window that is not 24 h | `mdcMoonRiseSetWindow` and `mdcSunRiseSetWindow(from, to, lon, lat, &rise, &set)` (core) | First rise and first set in [from, to), `to − from` in (0, 172800] s, for 23- and 25-hour civil days. The internal scan already takes a window; tests are the existing USNO rise/set golden on days of 86400 s and a self-consistency sweep across daylight-saving days. |
| L2 lunar-day bounds in one call | `mdcLunarDayBounds(t, lon, lat, &number, &start, &end)` (core) | The number of `mdcLunarDayNumber`; start = the later of the most recent new moon and the most recent moonrise at or before t (needs a backward rise search); end = `mdcNextLunarDayStart`. Test: agrees with a walk of `mdcNextLunarDayStart` at 17 latitudes, the way `tools/accuracy/lunar_day_stress.py` already checks it. |
| L1 most recent Moon sign start | `mdcMostRecentMoonLongitude(before, targetLonRad, &when)` (core); `mdcMostRecentMoonLongitudeSidereal(before, model, siderealLonRad, &when)` and `mdcMostRecentMoonZodiacConstellation(before, &when, &signEntered)` (astro) | `mdcNextMoonLongitude` run backward. The Moon's longitude rate is positive, so there is one root per revolution. Test: round trip with the forward functions over 1900–2100, plus Horizons apparent longitude at the solved instants. |

## 3. The 3.4.0 changelog correction

The 3.4.0 section says `mdcLunarDayNumber` "gave the same day at all 2,000 instants tested". *Measured*
(`v330_v340_compare.cpp`, v3.3.0 sources against v3.4.0, 4,000 pseudo-random instants 1900–2100 per site, five sites):

| site | instants whose day number differs | by how much |
|---|---|---|
| Tromsø (69.6° N) | 146 of 4,000 | +1 day 140, +2 days 5, +3 days 1 |
| New York, Greenwich, Quito, Sydney | 0 of 4,000 each | |

(An earlier run with another random draw gave 127 of 4,000 at Tromsø: the same few per cent.) Cause: 3.3.0 sampled
the Moon's height once an hour from the new moon and missed rises shorter than the sample step; 3.4.0 counts
every rise.

The same change fixed the rise/set search, which the section does not mention. *Measured*
(`short_excursions.cpp`): on the four far-north days where an earlier analysis found a short Moon appearance that
3.3.0 returned as no rise and no set, 3.4.0 returns it:

| place | UTC day | 3.3.0 | 3.4.0 rise / set | Moon up |
|---|---|---|---|---|
| Anchorage 61.2° N | 2024-10-09 | none | 02:08:22 / 02:49:00 | 41 min |
| Anchorage | 2025-02-22 | none | 17:24:59 / 17:43:25 | 18 min |
| Anchorage | 2025-03-22 | none | 16:02:03 / 16:37:32 | 36 min |
| Arkhangelsk 64.5° N | 2027-01-31 | none | 04:18:06 / 04:25:43 | 8 min |

A fifth listed day (Tromsø 2027-08-23, a one-minute dip) returns none in both: with 3.4.0's Moon the dip is not
found. `mdcMoonNextRise` agrees: it returned no rise on three of those days and, on 2024-10-09, a time a
minute after 3.4.0's set. The first solar eclipse after 1935-01-01 was 1935-02-03 in 3.3.0 and is 1935-01-05
05:35 UT (partial, NASA's catalogue lists it) in 3.4.0.

**Not a change**, though an earlier summary listed it: `mdcMoonNextRise` already scanned a flat 30 h in 3.3.0
(`kNextRiseHorizonSeconds`). Rise and set day counts for 2024–2030 at Reykjavik, Murmansk, Tromsø and Fairbanks
(2,557 days each) are identical in both versions.

Proposed text for CHANGELOG.md (in the commit that corrects it; the 3.4.0 line about `mdcLunarDayNumber` loses its
last clause): under 3.4.0 *Changed*, a bullet "`mdcLunarDayNumber` counts every moonrise after the new moon;
3.3.0 sampled the Moon's height hourly and missed shorter rises. At Tromsø it changed at 146 of 4,000 instants
(+1 day 140, +2 5, +3 1); at New York, Greenwich, Quito and Sydney at none of 4,000 each." Under *Fixed*, a bullet
"`mdcMoonRiseSet` and `mdcMoonNextRise` find Moon appearances of a few minutes to under an
hour at high latitudes that 3.3.0 returned as no rise or set (Anchorage, 61.2° N: three days in 2024–2025 with
the Moon up 41, 18 and 36 min; Arkhangelsk, 64.5° N: 8 min); `mdcNextSolarEclipse` returns the partial
eclipse of 1935-01-05, which 3.3.0 skipped."

## 4. Order, commits and what each touches

Each commit is releasable on its own: a function, its tests, goldens, generator entries and all documents, all
gates green, so the owner can stop after any commit. Order: documents, then the smallest and the blocking items,
then the data-heavy ones, the largest last.

| # | Commit | Why here |
|---|---|---|
| 1 | CHANGELOG: correct the 3.4.0 lunar-day and rise/set statements (§3) | documentation only; no version change |
| 2 | `mdcPhaseUsno`; **version 3.5.0** and the 3.5.0 changelog section start here | smallest; the first change that needs the minor version |
| 3 | `mdcTithi` | small; IAE extraction extends an existing tool |
| 4 | `mdcSunAltitudeCrossings`, `mdcMoonTransit` | blockers; share the USNO generator |
| 5 | `mdcMostRecentMoonAspect`, `mdcNextMoonAspect` | the first of the blockers that needs Horizons goldens |
| 6 | Fagan–Bradley, Krishnamurti, Raman; sidereal searches accept them | the tables' transcription is the work |
| 7 | `mdcMoonApogee` (mean, then osculating behind its go/no-go) | |
| 8 | Ceres, Pallas, Juno, Vesta | the only commit that moves linked size by more than a few KB |
| 9 | Lunar eclipse details and visibility | |
| 10 | Solar eclipse local circumstances | largest; last of the blockers |
| 11 | `mdcSunEquatorial`, rise/set windows, `mdcLunarDayBounds`, most-recent crossings | not blocking; after the blockers so the owner can cut them |
| 12 | Release preparation: README module table, sizes, accuracy tables from `tools/accuracy`, sweep of every page; then I tag `v3.5.0` locally (annotated) | |

**What every commit that adds a function does** (CONTRIBUTING's "New public function" row; nothing is skipped
silently): header comment in `src/mdc*.h`; CHANGELOG under Added with the measured size; `docs/api.md`;
contract in `docs/conventions.md`; `docs/sources.md` (whose method and data, what it was checked against, the
headline agreement, linked to accuracy.md); the measurement in `docs/accuracy.md` through a new or extended
`tools/accuracy` group, then its repeats; goldens by a generator under `tests/` with digests in the header;
`tests/fingerprints.py` entries; `tests/README.md` for each golden; `LICENSE` and `docs/references.md` for each
new source (the three books and the Indian Astronomical Ephemeris need their reuse terms read first); new
tests in `tests/sources.sh`; snapshot (`tests/regen_characterization.sh`, reviewed value by value), the compared
fields and the concurrent call in `thread_safety_check.cpp`; a case in `tests/bench/bench.cpp` and rows in
`docs/performance.md`, sizes from `tests/measure_sizes.sh` before and after; `README.md` module table where
a new kind of result appears. Gates per commit: `tests/run_tests.sh`, `tests/check_exports.sh`,
`tests/check_wasm_split.sh`, the Android NDK build; for shared code also `tests/run_tidy.sh`,
`tests/run_tsan.sh`, the sanitizer run and the suite under Node.js. No golden or the snapshot is regenerated to
make a test pass: only for the intended new entries, with the diff reported. The final report of each commit
ends with the Review step: each file the matching rows name, updated or why not.

Changes to existing behaviour: none planned. Existing signatures, units and return codes are untouched; new
inputs (models 1–3, four body codes) were errors and now work, which the versions rule lists as minor.

## 5. Measured for this plan

| What | Result | Probe |
|---|---|---|
| USNO day name rule vs USNO, 485 days | 485 of 485 identical | `usno_phase_check.cpp` |
| Days named per principal phase, 1950–2050 | §2.1 table | `usno_day_counts.cpp` |
| Tithi ends vs IAE 2022 | −3.0, −1.6, −2.5 s; geometric would be 35–38 s | `tithi_vs_iae.cpp` |
| Civil twilight, transits vs USNO, 48 site-days | 47/47, 47/47, 46/46, 45/45 on the printed minute | `usno_day_events.cpp` |
| −18° twilight on a 3 h scan, 50° N | misses 2 of 9 | same, part 2 |
| Highest point − transit, daily 2026, lon 0 | RMS 0.80, 1.90, 3.71, 5.35, 8.46 min at 0°, 30°, 50°, 60°, 70° N; worst 12.42 min | same, part 3 |
| Moon − body rate | 9.563–16.753 °/day (Sun, Mercury–Pluto), 11.623–15.463 (Chiron) | `voc_*.cpp` |
| Void-of-course cost, unpruned, 72 pairs | 1.26 ms per period, 916 positions; 1 of 8,022 signs with no aspect | `voc_existing_calls.cpp` |
| KP table vs one-constant models | worst 50.6″ / 51.4″, RMS 27″ / 26″ (unit 60″) | `kp_table_fit.py` |
| Raman rule, IAU 2006; FB anchor | +1.0 … +0.3″; −3.4, −6.3″; +1.33″ | `ayanamsa_anchor_checks.py` |
| Four asteroids, packed size 1600–2500 (from 1900–2100 ×4.5) | 215 KB / 267 KB | `asteroid_fit_study.py` |
| Mean perigee vs library polynomials | constant, quadratic–quartic identical; linear 0.2766″/century | arithmetic on `sidereal.cpp` |
| Apse point − element sum | up to 6.94′ at i = 5.145° | arithmetic |
| Lunar day 3.3.0 → 3.4.0 | §3 | `v330_v340_compare.cpp` |
| Short far-north appearances | §3 | `short_excursions.cpp` |
| USNO solar-eclipse API | answers 1999–2026; HTTP 500 for 2027 and 1935; no lunar service | probe requests, 2026-12-19 |
| Baseline | `tests/run_tests.sh` passes, 246,943 assertions in 175 cases | |

## 6. Files and fetches the work needs

Fetches the commits will make (public, read-only; sizes are those seen today or the research report's). The
owner's standing rule is that download size is not a constraint.

| From | What | Size | For |
|---|---|---|---|
| packolkata.imd.gov.in | `IAE2024.zip` … `IAE2027.zip` | 14,600,061 + 17,136,905 + 4,173,212 + 19,811,875 bytes | tithi, already used for Lahiri |
| archive.org | IAE 2018–2022 PDFs | not yet checked | more tithi years |
| ssd.jpl.nasa.gov | `sb441-n16.bsp` byte ranges for four bodies (file: 645,727,232 bytes); Horizons vectors and observer tables | up to a few hundred MB | asteroids, Lilith, aspects |
| aa.usno.navy.mil | one-day, yearly-table and solar-eclipse JSON | thousands of small answers | phase names, twilight, transit, eclipses |
| eclipse.gsfc.nasa.gov | Besselian elements (the page is there; the file's size is not checked) | | solar eclipses after 2026 |
| archive.org, Scribd | pages of the four books for transcription | | ayanamsas |

Already fetched for this plan and kept out of the repository: four Horizons vector files, 1900–2100
(36 MB; digests in `25-probes/asteroid_vectors.sha256`). Page scans: see the owner's decision in §1.

## 7. Sources read for this plan

USNO: <https://aa.usno.navy.mil/api/eclipses/solar/date> (the answers above), `/api/rstt/oneday` (cached
answers), <https://aa.usno.navy.mil/faq/RST_defs> (twilight definitions, read in an earlier session). IMD
Positional Astronomy Centre: Indian Astronomical Ephemeris 2022 pp. 382, 388 (scans in the research folder);
`IAE2024` … `IAE2027` size headers. JPL: `sb441-n16` header records and Horizons responses saved by the
research (`codex-research/sources`), Horizons vectors fetched here. Krishnamurti, Raman, Fagan and Firebrace,
Simon et al. 1994: as cited in `codex-research/report.md` (pages read from the scans there). NASA Five
Millennium Canons: the pinned catalogue files in `tests/goldens/nasa_eclipses.h`'s header. Nothing from another
program is used as evidence.

## 8. The note for the client (outside the library)

Written after the last commit, not kept in this repository (`docs/` holds no application-specific statement, and
`_analysis/` is published): what is new, which client code each addition replaces, and the corrections the
client accepts, with sizes re-measured on 3.5.0 by the client's own comparison scripts.

## 9. Implementation notes

### Commits 1–3

The changelog correction and phase names are in place. The tithi bounds follow the existing
phase searches and can fall outside the input domain. The tithi reference uses the four issues'
own years, one end per printed row, omitting second ends in parentheses. A separate column reader
in `tests/gen_iae_tithi.py` preserves rows lost by the earlier extraction method. The generator
records a contradictory fortnight letter, and the sweep scores an end about an hour away separately.
The comparison covers 2024–2027. The earlier editions and the Panchang cross-check in §2.2 are
outside that measurement.

### Commit 4. Sun altitude crossings and Moon transits

The solar search uses the sine of the airless topocentric altitude, smooth even at the zenith.
The step bands shift with the target. For longitude zero the noon-to-noon comparison keeps short
nights together. The USNO tables contain two second ends on 2026-07-12, at 50° N and 56° N.
The generator keeps both continuation lines. The annual sample includes the endpoints of the
service as well as 2026, nine latitudes from 0° to 66.5° N each year. All events paired.

| USNO comparison | N | Raw RMS / worst, s | Same UT minute |
|---|---:|---:|---:|
| Civil, 1700, 2026 and 2100 | 18,946 | 17.27 / 31.82 | 18,671 |
| Nautical, same | 17,622 | 17.33 / 32.03 | 17,363 |
| Astronomical, same | 15,870 | 17.35 / 32.78 | 15,632 |
| Moon upper transit, seven sites on 81 dates across 1700–2100 | 549 | 17.23 / 31.86 | 545 |

USNO prints only upper transits. Checking visibility with the airless centre alone would drop
two listed events at Tromsø. Adding the semidiameter and 34′ reproduces presence on all 567
site-days. The public function returns both transits regardless of visibility. The one-day test
fixture had 40 site-days at five sites, so the generator extends those rows and the accuracy
sweep uses the larger sample. The snapshot adds four fields to 15 scenarios from 1970–2126,
with no previous value changed. The planet and Moon reference regenerations were byte-identical.

With the linked-size method in `docs/performance.md`, the native core grew from 63,256 to
65,980 bytes and the WebAssembly core from 65,104 to 67,151 bytes.

Greenwich, starting 2025-12-31, fastest of seven batches of 20,000 calls at 0.027321582-day
steps after warm-up. Microseconds per call, `-O2` / `-Os`. Other sweeps overlapped parts of
the benchmark, so small changes in the existing calls cannot be attributed to the code alone.

| Call | Before | After |
|---|---:|---:|
| Civil twilight | | 12.159 / 11.006 |
| Moon transit | | 12.681 / 17.068 |
| Moon rise and set | 14.635 / 23.325 | 15.228 / 20.557 |
| Sun rise and set | 11.341 / 12.758 | 11.545 / 10.533 |
| Next moonrise | 9.101 / 15.128 | 9.295 / 12.570 |
| Next lunar day | 13.018 / 20.720 | 13.270 / 17.441 |
| Lunar day number | 99.888 / 142.351 | 102.761 / 137.989 |

### Commit 5. Exact Moon aspects

The six-hour grid probes in `25-probes/voc_existing_calls.cpp` and
`25-probes/voc_chiron_envelope.cpp` use a centred difference at ±60 s. Rerunning them
gave 9.563–16.753°/day for Moon minus Sun or planet (7,301,929 samples per body,
−1999 to 2999) and 11.623–15.463°/day for Moon minus Chiron (1,314,857 samples,
1600–2500). This allows selecting just the nearest signed angle per body before
solving, and skipping a body that cannot catch the current best time even at 18°/day.

The void-of-course example uses the Sun and Mercury through Pluto, with the Moon at
0°, ±60°, ±90°, ±120° or 180° from the body. The earlier probe tests the search start
against the cutoff and includes an ingress beyond it. Counting tropical ingresses
themselves in [2000-01-01, 2050-01-01) gives 8,021, of which one ends a sign with
no such aspect. The longest gap from the preceding aspect to an ingress was 57.38 h.
The regression tests include this sign and two quadratures less than a second apart.

The snapshot adds four events and both winning indices per event, from 1900-01-01
and 2026-01-01 in both directions. All earlier entries are unchanged. The full
native build grew from 2,211,520 to 2,213,196 bytes, and WebAssembly from 2,213,395
to 2,214,980 by the linked-size method in `docs/performance.md`. The builds without
the planets module stayed the same size.

The reference comes entirely from JPL Horizons quantity 31. A three-hour grid locates
crossings, then one-minute positions bracket each for linear interpolation. Short lists
of epochs kept the 434 request URLs within the service's limits. In both directions the
2,076 events in 2026–2027 gave 0.270 / 3.061 s RMS / worst in TT. Adding 440 events
in January of 1900, 1950, 2000, 2050 and 2100 (0.241 / 0.656 s) gave 0.265 / 3.061 s
overall. The all-body sample includes Chiron, whose opposition at JD 2461516.41883 TT
gave the largest difference. The 2,258 other-body events gave 0.260 / 0.964 s.

With the same nine bodies and five angles as the void-of-course example, starting
2025-12-31, the fastest of seven batches of 20,000 calls after warm-up took 71.863 /
101.508 µs per previous aspect and 71.890 / 101.908 µs per next aspect (`-O2` / `-Os`).
The benchmark uses 0.027321582-day steps.

### Commit 6. Krishnamurti and Raman

The owner split §2.5. Model 1 remains unavailable pending images of the *Primer*,
pp. 14–16 and 137–143. Two entries from the same OCR can check transcription only.
The 201-row OCR sample (1800–2000) has adjacent steps of 19.3″ and 80.2″ at 1868,
measured by first differences. It is not a verified copy of Table III. Fagan–Bradley
will be a separate commit after double entry from the images. Any printed error will
be identified in the generated header.

Models 2 and 3 use 1 January 00:00 TT with linear interpolation between Gregorian
year starts, as the owner specified. Raman's 1972 *Manual*, p. 54, allows precession
for the remaining days. Krishnamurti labels each row by the English year. The
transcription notes in `tools/ayanamsa/README.md` identify the four scans used.
The duplicate readings of 162 Krishnamurti rows (1840–2001) and 121 Raman rows
(1880–2000) agree after resolving the faint digits. The 1932 Raman print loses
the 2 in 27′. The library uses 27′, with 7′ preserved in the golden.

After removing position nutation at the annual TT epochs, the Krishnamurti RMS and
worst round to zero at 0.000001″. Raman gives 109.091 / 1,200.000″ against the print
and zero against the resolved rows. For each model and body, starting every January
from −1999 through 2998 (4,998 searches, cycling through twelve sign boundaries),
the largest angular residual at a returned crossing was 0.0000370″, for Raman's Moon.
All previous snapshot values stayed fixed. The 18 additions give the true offsets and
the two zero-longitude crossings from dates in 1700, 1912 and 2026 for each model.
The Moon and planet reference regenerations were byte-identical.

Linked sizes by the method in `docs/performance.md` grew from 94,488 to 95,796 bytes
for native core plus astro and from 96,188 to 97,430 for WebAssembly. Core alone
stayed the same size.

The fastest of seven warmed batches of 20,000 calls (`-O2` / `-Os`, 0.027321582-day
steps) gave 177.921 / 159.990 ns for Krishnamurti and 176.060 / 158.825 ns for
Raman on the grid beginning 36,525 days before 2025-12-31. On the unshifted
grid Lahiri took 181.771 / 167.015 ns before and 179.037 / 158.200 ns after.

### Commit 7. Mean and osculating lunar apogee

> **2026-12-22.** The mean apogee now uses §3.4(b.3) of Simon et al., and the comparison with SOFA
> needs no added term. See [note 28](28-release-3.6.0-review.md#mean-lunar-apogee).

The mean uses the polynomial on p. 670, §3.4(b.2) of Simon et al. directly. The
independent SOFA check uses F + Ω − l plus 0.2766″ per century to match that
subsection's precession constant. The osculating result uses Ω + ω + π. To estimate
the simultaneous geometric state the library advances the apparent direction by a
lunar light time, keeps the geometric range and differentiates on fixed axes.
With a fourth-order velocity at ±0.1 and ±0.2 day, the comparison with 1,001 equally
spaced Horizons element epochs in 1600–2500 gave 7.223 / 30.424″ RMS / worst after
the SOFA transformation. This passes the 1′ decision threshold. Centred differences
at ±0.01 day gave 7.986 / 38.987″ per day for the rate against Horizons.

The wider test uses the DE441 state and SOFA at 365,250 five-day epochs over the
full interval. The osculating element gave 7.989 / 51.309″ and 8.377 / 48.053″
per day. The mean element gave 0.000608 / 0.003297″ and 0.000326 / 0.002196″
per day. The 15 snapshot scenarios in 1970–2126 gained four columns, leaving all
earlier fields unchanged. The Moon and planet regenerations matched byte for byte.
By the linked-size method in `docs/performance.md`, core plus astro grew from
95,796 to 96,932 native bytes and from 97,430 to 98,925 WebAssembly bytes.
From 2025-12-31, fastest of seven warmed batches of 20,000 calls at 0.027321582-day
steps, mean apogee took 514.421 / 598.794 ns and osculating 16.482 / 33.531 µs
(`-O2` / `-Os`). Parts of the benchmark overlapped the accuracy sweeps.

### Commit 8. Four asteroids

[The source comparison](25-probes/asteroid_route.py) evaluated the Sun-centred ICRF
vectors in the SB441-N16 segments against Horizons on the same 901 equally spaced
epochs per body from 1600-01-01 to 2500-01-01 TDB. [Raw output and SHA-256
digests](25-probes/asteroid_route.out). All four exceed the 1e-8 au threshold.
The fit therefore uses Horizons, the tighter tolerance in §2.7 and 328,720 daily
barycentric samples per body. The fixed segments divide the entire span exactly.

| Body | Solution | Kernel minus Horizons, RMS / worst au | Packed bytes | Worst daily fit error au |
|---|---|---:|---:|---:|
| Ceres | 48 | 1.285e-5 / 2.935e-5 | 52,888 | 8.571e-8 |
| Pallas | 74 | 1.620e-6 / 5.170e-6 | 73,584 | 1.291e-7 |
| Juno | 144 | 6.065e-6 / 1.598e-5 | 78,488 | 1.519e-7 |
| Vesta | 36 | 3.834e-6 / 1.559e-5 | 60,760 | 9.399e-8 |

The observer check spans 1600-01-02 through 2499-12-31 every six TT hours,
1,314,869 samples per body. All 5,259,476 raw longitude differences against
quantity 31 give 0.738 / 3.523″ RMS / worst. Using local quartics on the same
grid rather than hourly tables limits the download while covering the full
interval. The 5,510 stations give 3.66 / 31.76 s and 12,957 sign changes
77.67 / 1,545.52 s, including frame differences. The last scan step must stop
at the integration limit to return the last Ceres and Juno crossings in 2499.
All stations and signs paired in sequence. Moon minus asteroid rates at ±60 s
on that grid ran from 11.170 to 15.723°/day.

The 2026-01-01 snapshot adds 18 values per asteroid. All previous entries, Moon
and planet goldens and the packed DE441 data were unchanged. The full linked
size in `docs/performance.md` grew from 2,215,640 to 2,482,032 native bytes
and from 2,217,695 to 2,483,855 WebAssembly bytes. Both smaller builds kept
their sizes.

From 2025-12-31 in steps of 0.027321582 day, the fastest of seven batches
of 20,000 calls gave 1.918 / 2.869 µs for a Pallas position, 57.358 / 89.554 µs
for a Ceres station and 61.081 / 90.956 µs for a Vesta ingress at -O2 / -Os.
The benchmark overlapped the accuracy sweeps.

### Commit 9 — lunar eclipse contacts and visibility

The eight catalogue windows add six columns for 788 lunar eclipses. The
comparison uses the Moon radius of the existing classification, including
for contacts. These are the observed maxima in those windows before
rounding the test limits up. Durations use differences of TT instants
against the printed tenths of a minute.

| Windows | N (penumbral / partial / total) | Gamma | Penumbral / umbral magnitude | P / U / total duration, s |
|---|---:|---:|---:|---:|
| Before 500 | 142 / 92 / 43 | 0.00214289 | 0.00405923 / 0.00401803 | 78.6114 / 85.7386 / 110.3379 |
| Later | 646 / 408 / 223 | 0.00016279 | 0.00039334 / 0.00039108 | 34.0397 / 6.3591 / 17.8103 |

The full comparison extends the windows to 12,061 paired peaks from
−1999 through 2999. The next peak in May 3000 is beyond the input
limit. Penumbral duration RMS / worst was 13.97 / 386.03 s overall
and 4.45 / 34.04 s for 459 pairs in 1900–2100. The visibility bits
agreed with all 175,551 checks of the next rise or set at longitude
zero and latitudes −0.9, 0 and 0.9 rad. They use the actual rise
criterion, which includes the cosine of geocentric altitude in the
parallax term. The snapshot adds 54 fields over the first three
eclipses from 2026, with Greenwich masks 0, 11 and 73. No prior
field or DE441 golden moved.

Sharing the rise criterion added 28 bytes to the native core alone.
Core plus astro grew by 1,176 native bytes and 1,218 WebAssembly
bytes. The full build grew by 1,176 and 1,225 bytes respectively.
For the first 32 lunar eclipses after 2025-12-31, the best of seven
batches of 20,000 calls gave 126.118 / 160.438 µs for details and
134.033 / 171.057 µs for Greenwich visibility at -O2 / -Os.
Both benchmark runs overlapped the accuracy sweeps.

### Commit 10 — local solar eclipses

The owner specified fractional area, magnitude in solar diameters and a
successful local miss with zero coverage and mask, all times and angles
NaN. The external contacts remain finite at a graze. Contacts below
the horizon are retained. The library uses the solar canon's two lunar
radii, vector parallax for both bodies and the sunrise criterion.

Repeated all eight original USNO requests with the supplied heights.
The [input list](../tools/accuracy/inputs/solar.tsv) adds sea-level
controls, Greenwich, Paris, Dallas, Albuquerque, Carbondale, Hobart and
Reykjavík where served on the seven dates, and the point of greatest
eclipse on every date in 1999–2026. USNO returned 93 tables covering
62 dates. There were 26 site requests with HTTP 400 and no usable
table. NASA's elements supplied additional sites below the horizon
and outside the eclipse on all seven dates. The 2018 and 2025 events
were partial worldwide, so no central site exists for either.

The independent fundamental-plane calculation uses the polynomial
catalogue and a bounded numerical search for tangencies. It reproduced
352 printed UT1 times within 1.507 / 7.062 s RMS / worst. Across the
17 paired times in Munich, Albuquerque, Dallas and Barcelona, requested
height minus sea level gave 0.925 / 1.800 s. The library against 335
sea-level times gave 1.377 / 3.955 s. It included one unlisted C3,
on 2014-04-29, above the sunset threshold.

The NASA comparison at 11,896 greatest-eclipse sites from −1999 through
2999 had one unmatched eclipse and 183 disagreements on inner contact
presence. In 1900–2100 the 1,958 paired times at 454 sites gave
0.605 / 5.304 s. The library lacks inner contacts on 1986-10-03 at
the tabulated site. The test fixture retains that difference and
two in the earlier sample. All seven misses and seven wholly dark
events had clear masks. The 72 new snapshot fields cover annular,
total, partial and absent cases with masks 31, 31, 5 and 0.
No earlier snapshot field or DE441 golden moved.

Core plus astro grew by 6,036 native bytes and 2,396 WebAssembly bytes.
The full build grew by 6,036 and 2,390 bytes. Sharing the meridian and
sunrise criterion added 64 native bytes to the core alone.
Cycling through the first 32 global peaks from 2025-12-31 at Greenwich,
including local misses, gave 134.572 / 160.263 µs at -O2 / -Os (fastest
of seven batches of 20,000 calls during the accuracy sweeps).

### Commit 11 — solar coordinates, civil windows, lunar days and previous crossings

The [calendar sweep](../tools/accuracy/src/calendar.cpp) sampled 58,053
geocentric Sun positions every 755 TT hours across the supported era.
The raw differences from Horizons quantities 2 and 20 were 2.6424 / 3.8297″
in right ascension, 0.8659 / 2.4773″ in declination and 4.8607 / 24.2350 km
in retarded range, RMS / worst including the different frames.
The 1,096-row fixture sampled every 53rd position. Its maxima were
3.820318″, 2.437844″ and 20.584505 km rounded up.

The previous Moon searches reverse time and angular advance together.
Across the 1900–2100 sign walks, the largest round-trip difference was
0.000002861 s (32,245 Raman crossings). Against quantity 31 interpolated
from six neighbouring three-hour samples, 32,244 tropical entries gave
0.1625 / 0.8128″ and 34,931 constellation entries gave 0.1623 / 0.8126″.
The additional test takes Horizons' longitude at 2,372 known TT instants
as the target, with the offset at the sample subtracted for sidereal
searches. The worst time difference across the four searches was 1.108958 s.

The existing count already visits every rising bracket since the reset.
Remembering the last one and refining only that bracket replaces a second
backward rise scan. In 1900, 2000, 2024, 2026 and 2100 at 17 latitudes,
25,107 midpoints gave the same number as the count and the same start
as the forward walk. The 30-hour limit left 1,110 ends absent.
The variable windows gave 17.59 / 33.25 s against 142 USNO events on
40 site-days in 2024–2027 and exactly matched 740 first events in the
daily calls at New York clock changes under the 2007 rule through 2100.

The snapshot adds 32 fields for the two 2026 New York transitions.
All earlier values and the DE441 goldens were unchanged. The core
gained 1,632 native and 1,161 WebAssembly bytes. Both larger builds
gained 3,992 native and 3,235 WebAssembly bytes.

The fastest of seven batches of 20,000 calls from 2025-12-31, spacing
0.027321582 day, gave the following times in µs. The sweeps ran
concurrently. Local calls used Greenwich.

| Call | -O2 | -Os |
|---|---:|---:|
| Sun equatorial | 0.542319 | 0.504492 |
| Moon window, 23 h | 14.895 | 20.416 |
| Sun window, 25 h | 11.626 | 10.644 |
| Lunar day bounds | 122.519 | 167.696 |
| Previous tropical crossing | 5.032 | 6.892 |
| Previous Lahiri crossing | 3.747 | 5.554 |
| Previous constellation entry | 4.676 | 6.554 |

The first thread check failed to compile because two local names were
already declared in the driver. The new calls use separate outputs.
No library source, fixture or test limit changed for this fix.

### Commit 12 — release checks and the observed clock

The public headers add 17 functions relative to v3.4.0. All previous
signatures remain. The module table, references and topic pages now
distinguish the day names, the two lunar-day definitions, the directions
of crossing searches, the small-body span and the scope of the eclipse
visibility bits. Fagan–Bradley remains separate as recorded under commit 6.

The [almanac comparison](../tools/accuracy/almanacs.py) recomputed
the Indian Astronomical Ephemeris ends through the last available
daily IERS C04 observation, 2026-11-16. The solver bisected the Moon
minus Sun longitude against the printed tithi's target with daily
observed ΔT interpolated in UT1. Inverting the clock at the original
TT root checked that only the time conversion changed. Across all
1,019 covered ends the two methods differed by 0.000000329 s RMS
and 0.000000835 s worst.

| Issue | Ordinary ends | Model mean / RMS / worst, s | Observed mean / RMS / worst, s |
|---|---:|---:|---:|
| 2024 | 353 | −3.743 / 5.081 / 20.397 | +1.237 / 3.631 / 25.081 |
| 2025 | 355 | −4.450 / 5.588 / 15.894 | +1.171 / 3.565 / 10.790 |
| 2026 through Nov 15 | 310 | −5.104 / 5.986 / 16.426 | +1.054 / 3.291 / 10.263 |
| All covered | 1,018 | −4.404 / 5.545 / 20.397 | +1.159 / 3.508 / 25.081 |

The early trend disappears. A small positive offset remains and the
largest ordinary discrepancy, on 2024-01-08, increases. The separate
2024-07-04 discrepancy persists at −3,599.853 s. The remaining 397
ends lack observations, including the entire 2027 issue. No extrapolation
was used and the library's ΔT model is unchanged.

Repeating the linked-size measurement yielded the same native and
WebAssembly byte counts as commit 11. Core 67,704 and 68,312, core
plus astro 108,136 and 105,774, full 2,493,236 and 2,490,705.

Some intermediate timings overlapped the accuracy sweeps and the
two optimization levels ran together. The contention affected the
results. The release timing table uses a fresh sequential run after
the sweeps. It covers all 85 workloads at -O2 and -Os, taking the best
of seven batches of 20,000 calls after 2,000 warm-up calls. For
example, at Greenwich the local solar calculation cycled through the
first 32 global peaks from 2025-12-31 and took 132.741 / 164.072 µs.
The [timing table](../docs/performance.md#native-calls) specifies the
input grids and covers both optimization levels.

### Follow-up in 3.6.0

The [boundary review and measurements](26-release-3.6.0.md) cover
exact continuation, the owner's rule for maximum at a solar graze,
the additional ephemeris and Panchang comparisons from §2.2, and
verification of the source lists and published counts. The earlier
release's measurements above remain specific to 3.5.0.

The second 3.6.0 review extended the same checks to both time limits,
engine second zero, repeated TT intervals at ΔT steps and the switch
between the two solar maximum rules. The [3.6.0 record](26-release-3.6.0.md)
also gives the corrected path-edge selection and tests for a failed
build or a build change during a sweep.
