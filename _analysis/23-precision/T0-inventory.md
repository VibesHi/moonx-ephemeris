# T0 · Precision inventory by public function

**2026-12-17 · 51 declarations, 50 calculations and one version query.** The headers contain
28 in [mdc.h](../../src/mdc.h), 18 in [mdc_astro.h](../../src/mdc_astro.h) and 5 in
[mdc_planets.h](../../src/mdc_planets.h). Each has one row. The last column shows how the
[README tasks](README.md#tasks) cover each result.

[Ranges](#reference-ranges) · [Positions](#moon-and-sun-positions) ·
[Time](#time-and-the-earths-rotation) · [Phases and lunar days](#phases-and-lunar-days) ·
[Rise and set](#rise-and-set) · [Eclipses](#eclipses) · [Planets](#planets) ·
[Astrology](#zodiac-houses-aspects-and-other-astrology-tools) ·
[Constellations](#constellations) · [Version](#library-metadata) ·
[Unassigned gaps](#gaps-no-task-covers-in-reader-priority-order)

## What this means

The best evidence depends on the question. All 1,604 USNO seasons in 1700–2100 have been
compared. For **545 Moon phases in 2020–2030**, 93.0% match the minute printed by USNO.
In 2100 none of the 50 events match that closely. The assumed clock correction changes the printed minute
even when the positions agree closely at the same Terrestrial Time. For someone looking up
a local event, a missed rise or a wrong day can matter more than a few seconds on events
that both lists contain.

## Method and scope

I matched the declarations and their output arguments to [conventions §§1–3](../../docs/conventions.md),
[sources §3](../../docs/sources.md) and the current results in [accuracy](../../docs/accuracy.md).
Unqualified § numbers below refer to **accuracy.md**. I used the latest remeasurement there
when an older table survives. I checked coverage on the publishers' pages without running new
ephemeris comparisons. For annual editions and fixed catalogs I used the publisher's listing,
indexed catalog descriptions and the repository's existing extracts.

- **N** counts epochs, events or probes as indicated. Shared runs count once. A date span can
  be a sparse sample. **Domain** means −40…+10 Julian centuries from J2000, roughly
  −2000…+3000 (§8). The upper bound falls near the start of 3000. Use the intersection with
  each service and respect the different end rules for forward searches and Chiron.
- **RMS / worst** gives the root mean square and largest absolute difference in that sample.
  Signed means and extrema use library minus reference unless specified. **pp** means percentage
  points. **RAW** uses the unrounded answer against USNO's printed UT minute, which carries
  up to 30 s of rounding. **ROUNDED** first rounds the answer to a minute.
- Compare positions at equal **TT**, eclipse peaks in **TD** (TT), Earth rotation at equal
  **UT1**, and published minutes on their stated clock. For event checks save both the TT
  difference and the change from each publisher's ΔT. Match calendars, time zones, limb,
  parallax, light time, frame and body ID before interpreting a difference.
- A **residual** at a solved time tests the library's equation on its own inputs. A **compression**
  comparison runs the same method on packed and original data. Neither establishes the complete
  answer's error against an independent calculation. Arithmetic checks with other software carry
  no accuracy weight here.
- **Supplement** marks evidence outside accuracy.md. The [position](../19-data-provenance/01-positions-and-time.md),
  [phase and rise](../19-data-provenance/02-phases-rise-set-days.md), [astro](../19-data-provenance/03-astrology-tools.md)
  and [planet](../19-data-provenance/04-planets.md) notes also supply missing sample counts and
  dates. Where a statistic, its N, mean, RMS, worst date or era split is unavailable, the
  inventory leaves it unspecified. A test tolerance is never substituted for a measurement.

## Reference ranges

The links give the publishers' own coverage, checked 2026-12-17. **H**, **V** and **phases**
in the rows refer to these ranges. “Domain” in a reference cell means the entire library
interval is inside that source. A published range says when a value can be obtained, without
guaranteeing uniform accuracy.

| Reference | Published years or epochs | Comparable quantity and limits |
|---|---|---|
| [H · JPL Horizons, Long-Term Ephemerides][h] | 9999 BC…AD 9999 | Sun, Earth, Moon and planetary system barycentres. Use codes 1, 2, 4–9 for the planets here. Satellite-based planet centers have shorter spans. Observer quantities include 1 astrometric direction, 2 apparent equatorial, 4 airless alt/az, 10 illumination, 13 diameter, 20 range, 23 solar elongation and 31 apparent ecliptic coordinates. |
| [V · JPL DE441 file][v] | −13200-08-15…+17191-03-15, JED −3100015.5…8000016.5 | Geometric states. The [Horizons manual][h] calls the first year 13201 BC. For millennia use vectors or quantity 1 and rotate independently with SOFA. Quantity 31 uses IAU 1976/1980, which drifts relative to IAU 2006. |
| [JPL small bodies][h] | 1600…2500 maximum | Chiron uses solution 171 in §12, 1600-01-01…2500-01-01 TDB. The first ≈1.2 h lack retarded positions. Matching the same orbit tests its representation. The observed arc in §12 is 1895–2026. |
| [USNO API][u] | 1700–2100 primary phases, seasons and one-day Sun/Moon data. 1800–2050 sidereal time and annual solar eclipse lists | Four phases, four seasons, local rise/set and absence, all four sidereal times. The annual solar list gives dates and types. Local eclipse circumstances cannot stand in for global greatest eclipse. |
| USNO [geocentric places][geo], [altitude and azimuth][alt], [lit fraction][lit] | 1800–2050 places, 1700–2100 for both other services | RA, declination and distance provide another check. Above the horizon USNO includes refraction in altitude. Its daily lit fraction is geocentric. |
| [NAOJ long-term phenomena][n] and [eclipse database][ne] | −2999…+2999, with year zero | Four phases, 24 solar terms, planetary phenomena through Neptune and a separate eclipse list. Select the calendar and UT offset explicitly. [NAOJ's glossary][ng] defines planetary stations by right ascension and Sun–planet conjunctions, oppositions and quadratures by longitude. |
| [NASA Goddard phases][np] | −1999…+4000 | Primary phase times in UT with ΔT. Use only the years overlapping the library. |
| IMCCE OPALE [phases][ip] and [rise, transit and set][ir] | −4700…+2100 for each | Check the [time scale][io]. Rise/set uses the refracted disk **center**. It needs a separate calculation before comparison with upper-limb events. |
| NASA Goddard [lunar][nl] and [solar][ns] canons, [ΔT polynomials][dt] | −1999…+3000 | 12,064 lunar and 11,898 solar eclipses. Compare global greatest eclipse and kind. The polynomial interval describes a clock model, including extrapolations. |
| [IAU SOFA][s], [IERS Conventions ch. 5][i] and [IERS C04][eop] | Algorithms have no annual table cutoff. SOFA's [Nut00b notes](../19-data-provenance/data-provenance-src/sources/astrology/sofa-src-nut00b.c.txt#L70) discuss 1 mas pole accuracy in 1900–2100. IERS §5.5.1 gives 1995–2050 for the 2000B versus 2000A accuracy comparison. C04 runs from 1962 to the latest observation. | SOFA supplies reference computations of precession, nutation, sidereal time and mean node. Running a formula across the domain tests its implementation. C04 supplies observed UT1−UTC and pole offsets. |
| [Indian Astronomical Ephemeris (IAE)][iae] | Annual downloads listed for 2024, 2025, 2026 and 2027 | These are edition years. The [2026 text][iat] describes Sun and Moon entries into 30° sidereal signs. Ayanamsa tables extend into the next year. Check actual columns and dates per issue before pooling. |
| [IAU boundaries][iau], CDS [VI/42][roman] and [VI/49][dl] | B1875 boundaries, B1950 examples, J2000 transformed vertices | Fixed equinoxes. There is no yearly catalog of 13-sign starts. Other dates require a frame transformation. |

**Phases** below means [USNO 1700–2100][u], [NAOJ −2999…2999][n],
[NASA −1999…4000][np] and [IMCCE −4700…2100][ip]. For arbitrary times or angles,
derive the answer from [H][h] or [V][v] over the domain.

**Task interpretation.** B covers the specified USNO events. D covers NAOJ phases and
Sun–planet events. E covers house definitions and printed tables. PS, PM and PN probe the
Sun, Moon and nutation respectively. R builds the reference calculation and checks apparent
planet positions. **A (timing)** is my reading of the broad event-instant brief where an
independent root can be obtained from R. The README gives no function list for A. I flag
unassigned checks separately, including classification, missing events and specialized tables.
**none** means no named task directly checks that result. An input task alone does not count.
G concerns the history of the lunar-day rule.

## Moon and Sun positions

Both theories have constants fitted to DE441. The core uses five nutation terms and
omits light time for the Moon's true-of-date position. The Sun includes light time.
§7 also records a **historical** 20,069-epoch domain run. Its [2026-09-03 results](../11-jpl-horizons.md)
predate the 3.2.0 corrections and cannot fill today's gaps. For both horizontal calls, N
counts all epochs for altitude. The azimuth comparison used only above-horizon points.

| Function and result | Definition | Comparable values | Measured today | Gap and proposed check | Task |
|---|---|---|---|---|---|
| `mdcMoonEcliptic` — longitude, latitude and distance from Earth | Improved Lunar Ephemeris after Brown, compact Montenbruck–Pfleger form | [H][h] and [V][v] domain, [USNO][geo] distance 1800–2050 | §1 H 2020–2030 N=3,654, longitude/latitude RMS 0.81″/0.32″. 1700–2300 N=19,923, century RMS ≤1.3″/0.373″. V domain N=2,442, 500-year RMS ≤2.3″/4.0″. Geometric range mean −10.5 km, RMS 10.6 km. | Domain sampled, remote eras include fit points. Use new dates in every era and investigate the range bias. H light-time range gives 29.3 km RMS on the modern sample. | PM |
| `mdcSunEcliptic` — apparent longitude and distance from Earth | Bureau des Longitudes VSOP87, shortened Earth series | [H][h] and [V][v] domain, [USNO][u] seasons 1700–2100 | §1 H 1700–2300 N=19,923, century longitude RMS 0.577–1.140″. 2020–2030 N=3,654, distance mean −25.8 km, RMS 607.6 km. Supplement H longitude RMS/worst 0.627″/1.935″ on those dates. USNO 2026 N=4, worst 1.58″. V N=2,191 across domain, J2000 Earth longitude RMS/worst 2.4″/6.0″ in −2000…−1000. | The [Earth sample](../../docs/sun-position.md) comes from fit dates. Extend apparent longitude and range on independent dates across the domain. | PS, B for seasons |
| `mdcMoonEquatorial` — right ascension, declination and distance | Library rotates the true ecliptic position by **mean** obliquity | [H][h] 2, [V][v] domain, [USNO][geo] 1800–2050 | §5.2 H 2020–2030 N=3,654, RMS 1.37″/4.31″ for RA × cos δ and δ. 1700–2300 N=19,923, RMS 1.38″/4.47″, worst 5.43″/9.91″. §1 distance as above. | Extend directions beyond 1700–2300. Compare with SOFA twice, using mean and true tilt to isolate the rotation choice. | none · PM supplies position |
| `mdcMoonSemidiameter` — angular radius | asin(1737.4 km / geometric distance), IAU mean radius | [H][h] 13 and [V][v] domain | §1 **twice** the output vs H, 2020–2030 N=3,654 daily, mean +0.051″, RMS 0.141″, worst +0.253″. | Extend to domain. Compute geometric size from V separately from H's retarded diameter. | none · PM supplies range |
| `mdcSunSemidiameter` — angular radius | IAU 2015 B3 nominal 695,700 km and retarded distance | [H][h] 13 and [V][v] domain | §1 **twice** the output vs H, 2020–2030 N=3,654 daily, mean +0.0003″, RMS 0.0078″, worst +0.021″. | Extend through all eras and both orbital extrema. Keep the 16′ sunrise constant separate. | none · PS supplies range |
| `mdcMoonHorizontal` — airless altitude and compass bearing | Library uses mean sidereal time, spherical Earth and parallax in altitude only | [H][h] 4 domain, [USNO][alt] 1700–2100 with refraction caveat | §7 and [its site table (§9)](../11-jpl-horizons.md), 2026, 3 sites × 1,461 epochs. Site RMS altitude 0.510′–1.450′, azimuth 1.695′–3.205′. Quito worst azimuth 50.0′ at 88.2° altitude. | Only one year. Extend both hemispheres and eras with common UT1. Separate zenith and horizon cases and report on-sky separation. | none |
| `mdcSunHorizontal` — airless altitude and compass bearing | Same rotation, solar parallax omitted | [H][h] 4 domain, [USNO][alt] 1700–2100 with refraction caveat | §7 and same site table, 2026, 3 × 1,461 epochs. Altitude RMS 0.446′–1.380′, mean +0.10′…+0.14′. Azimuth RMS 1.677′–2.400′. | Extend the same grid, isolating the missing 8.8″ parallax. B checks horizon crossings only. | none |
| `mdcMoonBrightLimbAngle` — tilt of the illuminated edge from the zenith | Taylor et al. (USNO/HMNAO) geometry, library sign toward increasing azimuth, geometric directions | No matching angle table identified. [H][h] or [V][v] domain supplies directions. | §§4, 6 describe the convention only. Supplement, 2026 N=8,245 at five sites, formula identity within six decimal places in degrees using the same inputs. | No independent angle measurement. Project independent Sun, Moon and zenith vectors into the lunar tangent plane. Isolate near alignment and zenith. | none |

## Time and the Earth's rotation

§5.1 measures the common clock effect separately. At the 2026 sample the model exceeds
69.184 s (TT−UTC then in force) by 5.87 s. True ΔT is TT−UT1. The engine subtracts 64 s
at its bridge and adds model ΔT internally. Never add it twice. Mean sidereal time uses
the clock directly. [IERS C04][eop] allows a separate observed DUT1 check since 1962.

For §11, **731** is the number of stored SOFA epochs across the domain. The
[denser comparison](../16-astrology-extension.md) (§13.3) used a
[30-day loop](../16-probes/astro_sidereal_vs_sofa.cpp). Its bounds imply **60,875**
epochs, including 12,175 in 1500–2500. The stored subset has different maxima.
The counts below keep them separate.

| Function and result | Definition | Comparable values | Measured today | Gap and proposed check | Task |
|---|---|---|---|---|---|
| `mdcGmst` — mean sidereal seconds at Greenwich | IAU 1982, clock used as UT1 | [USNO][u] 1800–2050, [SOFA][s] Gmst82 formula, domain | §1 J2000 noon N=1, 67,310.548 s to 1 ms. USNO 1800–2050 N=8 dates, −0.036…+0.0085 s. Supplement N=41 instants, RMS 0.0195 s. | Endpoints reached. Densify USNO and compare the same 1982 formula across the domain, separating modern-model drift. | none |
| `mdcLmst` — mean sidereal seconds at a longitude | USNO local rule, GMST plus east longitude modulo one turn | [USNO][u] 1800–2050, [SOFA][s] GMST plus longitude, domain | No local figure, N or years in §1. Only the GMST input above and offset tests. | Compare USNO's local field at eastern, western and equivalent wrapped longitudes, including the day rollover. | none |
| `mdcNutation` — wobble in longitude and tilt, mean and true tilt | IAU 2000B, 77 terms, IAU 2006 mean obliquity | [SOFA][s] Nut00b, Nut06a, Obl06 across domain, [IERS][i] 1995–2050 comparison | §11 domain, 30-day grid, Nut00b worst ≤7.4e−15″. Against full model 1500–2500 RMS/worst 0.005″/0.017″, worst 0.95″ near −2000. §§5.3, 12 core five-term longitude difference RMS/worst 0.08″/0.27″ (supplement N=364,964 domain). | Model range sampled. Separate the core cut from the public 77 terms. No separate §11 error for either tilt output. Check both against Obl06 and Nut00b. | PN for core truncation, none for separate tilt figures |
| `mdcGast` — apparent sidereal seconds at Greenwich | IAU 2006 Earth rotation angle minus equation of origins, IERS 5.30 with 2000B | [USNO][u] 1800–2050, [SOFA][s] Gst06a across domain | §11 USNO N=41, 1800–2050 worst 0.00017 s. SOFA 30-day grid 1500–2500 RMS/worst 0.0046″/0.0154″, worst 0.842″ near −2000. | Both spans sampled. Densify USNO and report model and UT1 effects separately. | none · PN concerns the core |
| `mdcLast` — local apparent sidereal seconds | GAST plus east longitude, wrapped | [USNO][u] 1800–2050, [SOFA][s] GAST plus longitude, domain | §11 gives Greenwich results only. No local N, years or residual. [Offset tests](../../tests/astro_tests.cpp) check the addition and wrap. | Compare USNO LAST directly over its range and with SOFA at longitudes on both sides of zero. | none |

## Phases and lunar days

**Primary phase sample (§2).** For 2020–2030, N=545, the 3.2.0 remeasurement gives
RAW mean +0.0749 min, RMS 0.2975 min, range −0.58…+0.63 min. ROUNDED, 507/545 (93.0%)
match, all within one minute. The older 1997 check (N=50) was 90.0% exact. §5.1 samples
eight individual years from 2020 to 2100. The updated RAW means in 2055, 2070 and 2100
are −3.5, −35.2 and −87.3 s. The [supplement](../19-data-provenance/02-phases-rise-set-days.md)
has 2,077 events from 42 selected years in 1700–2100 and a TT check of 545 events in
2020–2030 against Horizons longitudes (mean +0.28 s, RMS 3.00 s, worst −16.93 s on
2020-03-09, estimated from angle divided by rate). Neither run enumerates every USNO year.

| Function and result | Definition | Comparable values | Measured today | Gap and proposed check | Task |
|---|---|---|---|---|---|
| `mdcElongation` — Moon minus Sun longitude around a full turn | USNO phase criterion in longitude, with the core's lunar light-time omission | [Phases](#reference-ranges) at quarters, [H][h] 31 or [V][v] domain for angles | §1 worst 0.00492° at USNO new-moon minutes, N=49 in 2020, 2023, 2026, 2030. Supplement H 2020–2030 N=3,654, RMS 1.000″, worst +5.418″. | Extend instantaneous differences to domain, including wrap. Printed event minutes limit the spot check. | none · B, D check crossings |
| `mdcElongationPrecise` — center separation placed on the waxing or waning half-turn | Spherical separation, solar latitude taken as zero, library maps waning to 360° minus separation | [H][h] 23 plus waxing/waning from longitude, domain | No separate §1 figure. Supplement H 2020–2030 N=3,654, mean −0.066″, RMS 0.971″, worst +5.155″. | Extend across domain. Compare unsigned separation and branch choice separately near new and full Moon. | none |
| `mdcPhaseInfo` — fraction of the phase cycle and fraction of the disk lit | Library longitude difference divided by a turn, USNO/Taylor phase-angle geometry for light | [H][h] 31 and 10 domain, [USNO][lit] 1700–2100 for light | §4 H illumination 2020–2030 N=3,654 mean −0.00002 pp, RMS/worst 0.00171/0.00288 pp. 1700–2300 N=19,923 RMS/worst 0.00169/0.00309 pp. Cycle fraction inherits elongation. | Extend both fields to domain. Measure circular cycle error and check USNO at the stated clock. | none |
| `mdcEarthshine` — fraction of Earth lit as seen from the Moon | Library takes the exact complement of lunar illumination | No matching complement table. [H][h] 10 domain for the Moon, or Earth viewed from Moon as a physical comparison | §4 sum exactly 1, supplement N=107,570 in 2020–2030 hourly plus 1700–2300 every 11 days. Complement inherits the preceding pp errors. | No direct physical comparison. Extend the identity and separately quantify the finite Sun-distance difference from the reverse view. | none |
| `mdcNextPhaseAfter` — next primary phase time and kind | USNO longitude excess, taken geocentrically, 0°, 90°, 180°, 270°, strictly next | [Phases](#reference-ranges), [V][v] domain roots | §2 shared N=545 in 2020–2030, RAW RMS 0.2975 min, 93.0% ROUNDED. §5.1 samples above. | Fill USNO years, cover NAOJ overlap and check TT roots. Test starts just before and after each event. | B, D, A (timing) |
| `mdcPhasesInRange` — ordered times and kinds up to capacity, with count | Same USNO events, library window and pagination | [Phases](#reference-ranges), [V][v] domain roots | §2 same 545 events in 2020–2030, 507 exact minutes. Shared solver statistics. | Compare complete lists including count, omissions, duplicates and split windows across the same expanded years. | B, D, A (timing) |
| `mdcMostRecentNewMoon` — last new moon at or before the query | USNO 0° crossing, library backward selection | New moons in [phases](#reference-ranges), [V][v] domain roots | §4 2020–2030 N=136 new moons × 4 offsets = 544 probes, USNO RAW worst 34.88 s. Against own enumerator N=37 in 2024–2026, worst 8.7 s. | Reuse all new moons with probes on both sides, especially around the change of lunation. | B/D for new moons, A (timing), none for backward selection |
| `mdcMoonAge` — elapsed days since new moon | USNO elapsed-time definition | Subtract [published new moons](#reference-ranges) from query times | §4 inherited USNO worst 34.88 s. Supplement 2020–2030 N=680 probes around 136 new moons, RAW mean −5.49 s, RMS 16.69 s. | Extend to every reference lunation and check the age reset, where a wrong choice can cost a month. | none · B/D supply new moons |
| `mdcPhaseOctant` — current sector 0–7 | Rudhyar's eight 45° sectors starting at new moon, USNO names, library numbering | No sector table. [Phases](#reference-ranges) for even edges, [V][v] domain for angles | §4 shared fine scan N=2,500 domain, zero boundary mismatches. Supplement 545/545 correct sectors at ±90 s around USNO quarters in 2020–2030. | No independent all-sector accuracy. Form sectors from V and sample both sides of each edge. | none |
| `mdcNextOctantAfter` — next sector start and index | Same partition, even starts reuse primary phases | [Phases](#reference-ranges) for even edges only, [V][v] domain roots | §4 domain N=2,500, zero fine-scan mismatches. 2020–2030 spacing 3.18–4.16 days (supplement N=1,090). 60 s is a solver tolerance. | Solve odd 45°+90°k crossings independently, then check first-event order against the merged list. | A (timing), B/D even only |
| `mdcLunarDayNumber` — local day number since new moon | Traditional rule adopted here, day one at new moon, increment at each moonrise | No published numbering. [USNO][u] 1700–2100 supplies both inputs | §4 gives only component figures, new moon 34.88 s (544 probes, 2020–2030) and rise ≤0.53 min (§3 N=34 rises, 2024–2027, RAW worst −0.50 min). No day-count sample. | Recount an independent event list. Check whether the hourly walk misses short high-latitude rises and shifts later days. | none · B supplies inputs |
| `mdcNextLunarDayStart` — earlier of next new moon and next rise, NaN if no rise within 30 h | Same local convention and library horizon | No combined table. [USNO][u] 1700–2100 for the two lists | §4 reports the same 34.88 s and 0.53 min component figures. No combined N or years. §5.4 covers termination. | Merge independent lists, test near coincidences, polar gaps including a new moon within the gap, and domain edges. | none · B supplies inputs |

## Rise and set

USNO uses the upper limb. The local window is 24 h starting at the caller's time.
§3's grid covers **40 site-days** (five sites × eight dates in 2024–2027), with zero
presence disagreements. The wider **1,049 events** at 11 sites on 26 dates spanning
1850–2090 have RAW RMS 17 s, worst 38 s and zero presence disagreements.
These are pooled figures. The [sample breakdown](../19-data-provenance/02-phases-rise-set-days.md)
shows 22 dates in 2020–2030 and just one each in 1850, 1950, 2060 and 2090.

| Function and result | Definition | Comparable values | Measured today | Gap and proposed check | Task |
|---|---|---|---|---|---|
| `mdcMoonRiseSet` — moonrise and moonset or absence | USNO criterion expressed topocentrically, center below horizon by 34′ plus variable radius | [USNO][u] 1700–2100, [IMCCE][ir] −4700…2100 center only, [H][h] domain altitude | §3 RAW minutes, 2024–2027 N=34 rises/34 sets. Means −0.05/+0.10, signed worst −0.50/+0.49. Wider 1850–2090 N=258/251. | Extend USNO by era, season and latitude, especially grazing and missing events. Match UT1 and parallax in domain roots. | B, A (timing) |
| `mdcSunRiseSet` — sunrise and sunset or absence | USNO geometric center −50′, fixed 16′ radius plus 34′ refraction | [USNO][u] 1700–2100, [IMCCE][ir] −4700…2100 center only, [H][h] domain altitude | §3 RAW minutes, 2024–2027 N=37 rises/37 sets. Means +0.05/+0.09, worst +0.49/+0.53 (Tromsø sunset). Wider 1850–2090 N=270/270. | Extend USNO across 1700–2100 and both polar circles. Check presence separately from timing. | B, A (timing) |
| `mdcMoonNextRise` — first moonrise in the next 30 h or NaN | USNO moonrise, library look-ahead | Merge adjacent [USNO][u] days 1700–2100, [H][h] domain altitude | §3 states the horizon only. Supplement, 1850–2090 sparse N=292 starts three hours before known rises, 292 found, RAW mean +0.031 min, RMS 0.302 min, worst 38.1 s. | Positive cases leave false positives and first-rise selection open. Vary start offsets and include empty windows and both sides of 30 h. | B for rises, none for 30 h selection |

## Eclipses

§11 compares peak times in TD. Type agreement is conditional on matching events.
The [full enumeration supplement](../19-data-provenance/03-astrology-tools.md) supplies
the counts below. For 500–2500, §11 gives 500-year RMS/worst values up to 5.1/17.7 s lunar
and 3.4/11.9 s solar, with no bin counts. The same summary gives 278/365 s for
−2000…−1500 without a body split. The supplement separates the two. The year 3000
extends beyond the last valid **query**. Count unreachable events separately.

| Function and result | Definition | Comparable values | Measured today | Gap and proposed check | Task |
|---|---|---|---|---|---|
| `mdcNextLunarEclipse` — next greatest eclipse time and kind | NASA minimum Moon-center distance to Earth's shadow axis | [NASA][nl] −1999…3000, [NAOJ][ne] −2999…2999 list, [V][v] domain geometry | §11 1900–2100 N=457/457, RMS/worst 4.0/15.8 s. Full canon 99.96% kind agreement. Supplement 12,062/12,064 paired, 2 extra, 5 kinds differ. Earliest bin 277.8/359.1 s. | Canon span examined. Only two −1990s peaks checked against V (5.6 and 9.1 s). Extend to all eras and reconcile penumbral thresholds and NAOJ counts. | A (timing), none for occurrence and kind |
| `mdcNextSolarEclipse` — next greatest eclipse time and kind | NASA minimum Moon-shadow-axis distance to Earth's center | [NASA][ns] −1999…3000, [NAOJ][ne] −2999…2999, [USNO][u] 1800–2050 dates/types, [V][v] domain | §11 1900–2100 N=451/452, RMS/worst 2.1/6.5 s, missed grazing partial 1935-01-05. Full canon 99.94% kind agreement. Supplement 11,890/11,898 paired, 7 grazing misses plus 1 past end, 7 kinds differ. Earliest bin 279.2/364.9 s. | Canon span examined. No comparable independent V peak grid. Recompute the minima and shadow margins, especially partials and hybrids. | A (timing), none for occurrence and kind |

## Planets

**Planet range** below means [H][h] and [V][v] throughout the domain for Mercury–Pluto
excluding Earth, and [H][h] 1600–2500 for Chiron. The eight-planet V runs exclude Chiron.
The §12 compression windows (−1999…2999) and the separate API census have different
endpoints. Do not compare their totals as missed events. D checks relative longitudes for
Sun–planet events through Neptune. No function in these headers returns that event list.

| Function and result | Definition | Comparable values | Measured today | Gap and proposed check | Task |
|---|---|---|---|---|---|
| `mdcPlanetEcliptic` — apparent longitude, latitude and light-time distance | JPL states, IAU light time, solar deflection and aberration, IAU 2006/2000B frame | Planet range, [USNO][geo] 1800–2050 transformed places where centers match, [NAOJ][n] −2999…2999 relative events | §12 H astrometric domain N=18,826/body RMS 0.002–0.039″, distance 13–119 km. Apparent 1962–2026 every 5 days RMS 0.055–0.069″, worst 0.39″ outside solar disk, up to 2.2″ behind it. Supplement N=4,724–4,727/body plus 12 near-Sun rows total. Chiron 1600–2500 N=848 astrometric RMS 0.011″, 27 km. 1962–2026 N=676 apparent longitude RMS 0.047″. | Extend **apparent** directions in a common frame. Separate deflection near the Sun and center offsets. Treat Chiron as a check against its source. | R, D for relative events |
| `mdcPlanetLongitudeRate` — signed longitude change per day | Library central difference over ±1 h of the apparent longitude | No matching rate table identified. Differentiate independent apparent places over the planet range. | §12 no rate error, N or years. Supplement N=6,000 epochs/body over each span, same-data ±30 s comparison, Mercury RMS 0.0055″/day for 4,240 cases beyond 10° from Sun. | No independent derivative measurement. Compare converged differences from R near the Sun, at segment joins and through slow turns. | none · R supplies positions |
| `mdcNextPlanetStation` — next reversal time and direction | Zero crossing of apparent **ecliptic longitude rate** | Derive from H or V over planet range. [NAOJ][ng] [−2999…2999][n] uses RA. | §12 H 2019–2026 N=137, per-body worst 4.9–36.4 s. Chiron N=46 in 1600–1607, 2019–2026, 2492–2499, RMS/worst 7.2/25.3 s. V compression N=91,191, −1999…2999 RMS 2.6–7.0 s, worst 87 s (Mars). Mercury 2026 N=6 on NAOJ's RA rule −10.6…+24.0 s. | Extend independently derived longitude turns to the planet range. Recheck every direction and close segment join. RA results cannot certify this API. | A (timing) via R |
| `mdcNextRetrogradeCycle` — pre-shadow start, two turns, post-shadow end and both turn longitudes | Library convention, repeat each opposite station's longitude on the direct branches | No shadow table. Derive all six fields from H or V over planet range. | §12 V compression −1999…2999 N=45,591 cycles, shadow RMS 0.9–3.4 s, worst 17 s (Saturn), station longitude worst 0.43″ (Venus). H samples above cover turns only. | No independent four-time cycle comparison. Enumerate direct-branch recrossings, verify pairing and edge rejection, include Chiron. | A (timing) via R, none for cycle pairing |
| `mdcNextPlanetZodiacIngress` — next tropical sign change, entered sign and direction | Each crossing of 30°k by apparent longitude, including reversals | No published sign list. Derive from H or V over planet range. | §12 H 1990–2050 N=2,276 incl. Chiron, all signs/directions match. Frame-adjusted per-body median 0.2–4.6 s, worst 21.1 s. V compression −1999…2999 N=188,911, all match, worst 283 s (Venus). | Extend independent H-era check with R. Count repeated crossings and near misses around stations, including Chiron outside 1990–2050. | A (timing) via R |

## Zodiac, houses, aspects and other astrology tools

[Chart tests](../../tests/astro_chart_tests.cpp) vary latitude and meridian angle at three
tilts representing −2000, 2000 and 3000. The frame grid has no calendar dates.
§11 also reports a **Swiss Ephemeris arithmetic cross-check only**, 576 charts total,
≤0.034″ through the API on the five 1899–2049 dates in its 1850–2050 band.
This does not establish accuracy.

**Supplement from [task E](E-houses.md).** Dalton's 1900 Placidus table uses the mean
tilt of 1885. Its range is 35 latitudes (22°–56° N) × 360 meridian columns. E sampled
120 of 12,600 pairs. All 120 Ascendants agreed within 1′ (RMS 0.335′, worst 0.986′).
For the 480 intermediate cusps the mean was zero by symmetry, RMS 3.086′ and worst
15.656′ at 56° N. This measures agreement with a historical table. The independent
reverse calculation recovered the defining meridian within 0.000001″ in all 624 checks.

| Function and result | Definition | Comparable values | Measured today | Gap and proposed check | Task |
|---|---|---|---|---|---|
| `mdcNextZodiacIngress` — time and boundary of the next tropical Moon sign | Library cuts true lunar longitude at multiples of 30° | No official list. [H][h] and [V][v] domain longitudes | §4 residual <1e−6° over N=643 ([four years from 2026](../07-calculation-audit.md), [same set](../../docs/moon-days-and-zodiac.md)). Sources §3.6 supplement H at TT, 442 of 1,766 in 2020–2030, inferred timing RMS/worst 1.4/5.1 s. | Extend from every fourth event to all crossings and eras with matching light time. Include the 360° wrap. | A (timing) |
| `mdcNextMoonLongitude` — next time the Moon reaches a chosen longitude | Same core Moon, arbitrary fixed target, next revolution on equality | No arbitrary-target list. [H][h] and [V][v] domain | §4 N=4,000 domain probes, worst residual 4.2e−8°, worst difference from own 30° search 4.4 ms. Supplement, different N=4,000 domain grid, 7.45e−8° and 0.2 ms. | No independent time error measured. Solve a grid of targets from V, including current longitude and nearby targets. | A (timing) |
| `mdcNextSunLongitude` — next time the Sun reaches a chosen apparent longitude | USNO seasons at multiples of 90°, library generalization | [USNO][u] 1700–2100, [NAOJ][n] 24 terms −2999…2999, [H][h]/[V][v] domain | §11 USNO N=1,604 all seasons 1700–2100, RAW mean −0.046 min, RMS 0.47 min, ROUNDED 74.3% exact. Supplement worst 2.330 min on 2097-12-21. Own residual <1e−9 rad (supplement N=43,776 in −1998…2998, worst 4.5e−11 rad). | USNO complete. Add the other solar terms and independent arbitrary-target times through the domain. | B, A (timing), none for NAOJ solar terms |
| `mdcChartAngles` — meridian right ascension, Ascendant and Midheaven | Spherical geometry on LAST and true tilt, rising eastern horizon even at polar latitudes, upper meridian | No authority series. [USNO][u] LAST 1800–2050 and [SOFA][s] domain inputs | §11 three tilts. Ascendant N=38,850 frames, always east, absolute sine of altitude ≤1.5e−15. Midheaven N=1,950, hour angle <1e−14 rad. | Add dated independent vector intersections, including the polar branch. Extend E's sampled angles to the remaining table columns. | E for house angles, none for standalone frame |
| `mdcHouseCusps` — twelve cusp longitudes and actual system used | Placidus semi-arc thirds, Porphyry quadrant thirds, Whole Sign from rising sign. Porphyry fallback at or beyond polar limit | No authority ephemeris. Printed house tables depend on latitude, sidereal time and assumed tilt. [SOFA][s] domain inputs | §11 three tilts. Placidus N=39,950 frames, worst fraction error 4.2e−14. Porphyry <1e−14 rad (18,150 frames from test grid). Whole Sign has rule tests, no separate §11 figure. | Extend E's sample at the printed tilt. Dalton does not cover the polar fallback, Porphyry or Whole Sign. | E |
| `mdcAyanamsa` — true Lahiri offset for the sidereal zodiac | IAE J2000 anchor 23°51′25.53″ plus SOFA general precession and full nutation in longitude | [IAE][iae] 2024–2027 editions, [SOFA][s] components over domain | §11 IAE 2026 N=136 retained dates Jan 2026–Feb 2027, RMS/worst 0.029″/0.052″. Mean offset N=3 (J2000, 2026, 2027) ≤0.007″. SOFA precession N=731 domain ≤1.5e−11″. Supplement IAE 2027 N=161 through Apr 2028 RMS/worst 0.0279″/0.0516″. | Check 2024–25. Report the 25 excluded 2026 tail rows separately. The supplement finds ≤0.0482″ on those dates with the revised 2027 issue. No millennial IAE series. | none |
| `mdcNextSunLongitudeSidereal` — next Sun crossing of a chosen sidereal longitude | Core apparent Sun minus moving true Lahiri offset | [IAE][iae] 2024–2027 editions, [30° sign entries][iat]. Derive other targets from [V][v] and SOFA over domain. | §11 own residual <1e−9 rad. Supplement N=43,776 in −1998…2998, worst 4.1e−10 rad. No printed-time comparison. | Compare every available IAE entry with the printed clock and day rollover. Independently solve the other targets with a common nutation model. | none for IAE, A (timing) for derived roots |
| `mdcNextMoonLongitudeSidereal` — next Moon crossing of a chosen sidereal longitude | Core Moon minus the same moving offset, no lunar light time | [IAE][iae] 2024–2027 editions, [30° sign entries][iat]. Other targets from [V][v] and SOFA over domain. | §11 residual worst 1.4e−8 rad on N=42,880 (years unspecified there), 9.4e−8 rad on supplement N=43,776 in −1998…2998, at year −375. No printed-time comparison. | Compare IAE entries, isolate light time and the five- versus 77-term mismatch, and repeat the outlier. | none for IAE, A (timing) for derived roots |
| `mdcMoonNode` — longitude and daily rate of the mean or instantaneous ascending node | IERS 5.43 mean node plus nutation, or intersection of the instantaneous lunar orbit and ecliptic | [SOFA][s] Faom03 plus nutation, [V][v] position and velocity in SOFA frame, domain | §11 mean polynomial bit-identical (731 epochs). True node N=42,577 across eras (−2000…2997), era RMS 3.6–6.1″, worst 20.3″. 2020–2030 stored N=445 RMS/worst 5.3″/12.6″. Supplement N=2,667 for that decade, 5.31″/18.15″. Rates checked against own derivatives only. | Densify longitudes and measure both rates independently using differentiated SOFA and V nodes. | none · PM supplies Moon |
| `mdcAspects` — matching pairs, winning rule, signed difference and total count | Library or caller's orbs on shorter arc, inclusive edge, closest wins, first breaks ties | No authority or year range. Inputs are supplied angles. | No §11 figure. Supplement [rule tests](../../tests/astro_aspects_tests.cpp), 200 sets × 14 points, zero brute-force mismatches. | Exhaustively test edges, ties, wraps and output truncation against an independent pair enumeration. | none |

## Constellations

The catalog checks apply to directions at fixed equinoxes. The 13 signs use **zero
ecliptic latitude** even for the Moon. The [six scan windows](../../tests/astro_constellations_tests.cpp)
start in −1990, −500, 1000, 1950, 2026 and 2990. Their reference is the library's
own sign lookup. The event residuals below measure how closely the solver hits a moving boundary.

| Function and result | Definition | Comparable values | Measured today | Gap and proposed check | Task |
|---|---|---|---|---|---|
| `mdcConstellation` — which of 88 regions contains a direction | IAU/Delporte, Roman search after IAU 2006 precession to B1875 | [VI/42][roman] B1875 and B1950 examples, [VI/49][dl] B1875 and J2000. [H][h] constellation labels for bodies over domain after matching light time. | §11 8/8 B1950 examples. All 1,563 B1875 segments pass side checks at 0.01″. J2000 N=1,533 vertices RMS/worst 0.34″/0.51″. | No annual tables. Check H constellation labels along body tracks and quantify the omitted FK4 transformation near borders. | none |
| `mdcZodiacConstellation` — ecliptic sign and distance past its start | Library projects longitude onto the ecliptic and uses the containing IAU region | No sign or offset series. [VI/42][roman] B1875, [VI/49][dl] B1875/J2000 | §11 −2000…3000 yearly (5,001 epochs) plus six 0.001° scans, always 13 signs, widths 6.0°–44.1°. At 201 epochs the 0.1° sweep agrees with the starts. | Counts check membership. No external offset figure. Intersect transformed catalog segments independently and compare both outputs near every edge. | none |
| `mdcZodiacConstellationStarts` — all 13 moving sign boundaries | Library intersections of ecliptic of date with Delporte arcs | [VI/49][dl] B1875/J2000, [SOFA][s] domain transformations | §11 N=13 at J2000, all 0.23″–0.64″ short. Roman search changes within 1e−9 rad of all 13 starts every 25 years −2000…3000 (201 epochs). | Extend independent vertex transformations beyond J2000. Separate the FK4 offset from the internal agreement. | none |
| `mdcNextSunZodiacConstellation` — next time and sign entered by the Sun's longitude | Apparent Sun meets a moving zero-latitude sign start | No event list. [V][v] domain plus [VI/49][dl] B1875/J2000 | §11 N=20,000 domain, RMS/worst 2.2e−12/1.5e−11 rad. Six 2-year scans at 6 h, no sequence differences. | Independently solve with V and transformed catalog edges. The J2000 0.64″ boundary discrepancy alone represents about 15 s. | none for boundaries, A (timing) if supplied |
| `mdcNextMoonZodiacConstellation` — next time and sign entered by the Moon's longitude | True Moon longitude meets a moving sign start, ignoring lunar latitude | No event list. [V][v] domain plus [VI/49][dl] B1875/J2000 | §11 N=20,000 domain, RMS/worst 4.6e−11/1.5e−9 rad. Six 60-day scans at 10 min, no sequence differences. | Recompute longitude-only changes independently. The J2000 boundary discrepancy represents up to about 1.2 s of Moon motion. | none for boundaries, A (timing) if supplied |

## Library metadata

| Function and result | Definition | Comparable values | Measured today | Gap and proposed check | Task |
|---|---|---|---|---|---|
| `mdcVersion` — compiled major, minor and patch numbers | Library version macros, currently 3.3.0 | No astronomical reference or dates | Outside accuracy.md. N and years inapplicable. | Keep the [existing header versus binary check](../../tests/v2_tests.cpp) in each distribution build. | none |

<details>
<summary>Local source snapshot · byte counts and SHA-256</summary>

Read from the working tree on 2026-12-17. These identify the main inputs, including
the working copies of the two definition documents. The linked authority pages were
consulted for coverage. No new reference files were saved.

```text
 bytes  SHA-256                                                           file
  9066  a1e19bb072a414dbd175d23e8886f8246a76c92a10de28326b51037e00f897e5  src/mdc.h
 12266  2362088af12142edd7ff21c6ff84c1bd3eb50f6911feee778baf0922f24b7f1a  src/mdc_astro.h
  4900  bc2cb5746c0864859baa43c1d1cce9397d30a3671c3b5f4bc233883e569bec1a  src/mdc_planets.h
 65328  cea0c4cdf1ac1815c4afd2bb24d8acba65900b985f0a1261123b909d1dce5a24  docs/accuracy.md
 18905  4b075ed755c69179ca05fbc03a72f1da10cd49dde6006117533fe81015e7ca44  docs/conventions.md
 32166  9669f19f33ac2ed08443204efc23766ab8a8a21cce6754b15ee5fb49f2a56054  docs/sources.md
  6036  2966c4088a2aac2f03c93c3635a1b85f0522c606d4d0421b9a42e93cd674803e  _analysis/23-precision/README.md
 15942  54ec1d7a676f94b21eacb6e4188f7cd25be891d09f0e12f9baef68268144beec  _analysis/23-precision/E-houses.md
 66776  10b2a4e3eb6a6228681be85c19fbd8989ed3f87d15feef65c3b013d0779b6ad9  _analysis/19-data-provenance/01-positions-and-time.md
 80849  292a792140eaf12888b28f93969f8c48e891ddee025ab88cc7a800590d4f3947  _analysis/19-data-provenance/02-phases-rise-set-days.md
 69103  89b37a3c18db26a76f844816dc71472efe7a24462feb578a3781127bde0345f7  _analysis/19-data-provenance/03-astrology-tools.md
 62580  dee8e1727f9efc6ac73c4473362dec8d7f39c1561e45b021526cc1ade7c99cf2  _analysis/19-data-provenance/04-planets.md
```

</details>

[h]: https://ssd.jpl.nasa.gov/horizons/manual.html
[v]: https://ssd.jpl.nasa.gov/planets/eph_export.html
[u]: https://aa.usno.navy.mil/data/api
[geo]: https://aa.usno.navy.mil/data/geocentric
[alt]: https://aa.usno.navy.mil/data/AltAz
[lit]: https://aa.usno.navy.mil/data/MoonFraction
[n]: https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_fy_en.cgi
[ne]: https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/eclipsedb_en.cgi
[ng]: https://eco.mtk.nao.ac.jp/koyomi/faq/phenomena.html.en
[np]: https://eclipse.gsfc.nasa.gov/phase/phasecat.html
[ip]: https://opale.imcce.fr/api/v1/phenomena/moonphases/capability
[ir]: https://opale.imcce.fr/api/v1/phenomena/rts/capability
[io]: https://opale.imcce.fr/webservices/api.html
[nl]: https://eclipse.gsfc.nasa.gov/SEpubs/5MCLE.html
[ns]: https://eclipse.gsfc.nasa.gov/SEpubs/5MCSE.html
[dt]: https://eclipse.gsfc.nasa.gov/SEhelp/deltatpoly2004.html
[s]: https://www.iausofa.org/2023-10-11c
[i]: https://iers-conventions.obspm.fr/content/chapter5/icc5.pdf
[eop]: https://datacenter.iers.org/eop.php
[iae]: https://packolkata.imd.gov.in/indian-astronomical-ephemeris.php
[iat]: ../19-data-provenance/data-provenance-src/sources/astrology/iae-2026-pages.txt#L104-L107
[iau]: https://www.iau.org/IAU/Astronomy-FAQs/Constellations.aspx
[roman]: https://cdsarc.cds.unistra.fr/viz-bin/ReadMe/VI/42?format=html&tex=true
[dl]: https://cdsarc.cds.unistra.fr/ftp/VI/49/constell.pdf

## Gaps no task covers, in reader priority order

1. **Whether a local event exists and which day it starts.** B can check printed rise and
   phase times. No named task specifies the 30 h search, the hourly lunar-day count or the
   combined next-day rule. Replay independent lists through the public functions. Count
   missed, extra and wrongly ordered events, especially short polar visibility intervals.
2. **Where to look in the sky.** The horizontal comparison covers three sites in one year.
   Extend it with equal TT and UT1, both hemispheres and a separate zenith analysis.
   Check the bright limb from independent directions and extend lunar RA and declination.
3. **Whether the eclipse and its kind are right.** Timing comparisons exclude missed
   events. Reconcile every grazing miss, extra and type disagreement with independent
   shadow geometry. Use NAOJ as a second list and distinguish unreachable dates.
4. **Clock and local rotation.** Compare all four USNO sidereal fields across 1800–2050
   and report separately how C04 observations since 1962 change local answers. Check
   both public tilt outputs. Separate historical ΔT uncertainty from future predictions.
5. **What the phase display shows.** Extend illumination, both elongations, radii, octant
   selection, backward new-moon choice and age resets to the domain. Compare the Earth
   complement with a direct lunar viewpoint. Use the NASA and IMCCE phase series to
   check dates outside the USNO years, with each clock conversion explicit.
6. **Planetary and node rates, and complete retrograde cycles.** Check the rates on an
   independently differentiated trajectory and verify all four cycle times belong together.
   Include Chiron's limited interval. Shared-solver tests can miss a shared selection error.
7. **Almanac checks beyond the assigned lists.** Compare the IAE's printed sidereal Sun
   and Moon entries and remaining ayanamsa tables. Check all 24 NAOJ solar terms.
   Check the chart angles on dated sky positions independently of E's house tables.
8. **Constellation boundaries and changes.** Measure how the catalog frame changes sign,
   offset and event time. The current sub-millisecond solver residuals leave the magnitude
   of this effect open away from J2000.
9. **Rule and build checks.** Maintain independent aspect edge cases and the version
   comparison. Neither needs an astronomical reference.
