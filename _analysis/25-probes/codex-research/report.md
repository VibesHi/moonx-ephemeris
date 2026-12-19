# MoonDataCalculator · Definitions and reference data

Research checked 19 December 2026. **Verified** identifies material read in the cited publication, official documentation or data file. For unpaginated sources I give a section, record or row. Calculations marked *derived* show how to use those sources. Only the original printed or returned values are independent test data. **Not found** identifies a gap in the specified sources. Precision below means the displayed increment, without an implied accuracy guarantee.

## 1. Ayanamsas

**Verified** — All three have author-published tables. Use Krishnamurti’s year entries at **1′**, Raman’s Table IV at **1″**, and Fagan and Firebrace’s mean vernal points at **0.1″**. Only the last of those three tables unambiguously specifies a mean quantity and a precise annual epoch. The table and formula distinctions below matter even for tests of the same named convention.

### Krishnamurti (KP)

**Verified** — K. S. Krishnamurti, [*Krishnamurti Padhdhati (Advanced Stellar Astrology)*, vol. I, title leaf](https://archive.org/details/in.ernet.dli.2015.128044/page/n0/mode/1up), [pp. 138–139](https://archive.org/details/in.ernet.dli.2015.128044/page/n162/mode/2up) and [pp. 140–141](https://archive.org/details/in.ernet.dli.2015.128044/page/n164/mode/2up). He places coincidence of the two zodiacs in **AD 291**, attributes **50.2388475″ per year** to Newcomb, and directs readers to his table. Page 141 explicitly prescribes that annual increment for years **after 2001**. Subtract the tabulated angle from the tropical longitude.

**Verified** — The printed annual entries run from **1840 through 2001**. The column heading gives an English year. [Page 140](sources/pages/kp-scan-164.jpg) gives 1840 → 21°31′, 1900 → 22°22′ and 1950 → 23°04′. [Page 141](sources/pages/kp-scan-165.jpg) gives 2000 → 23°46′ and 2001 → 23°47′. *Derived check* — multiplying 1,609 years by the stated rate gives about 22°27′ for 1900, well outside the table’s rounding. Do not generate the historical rows by extrapolating from 291.

**Not found** — The inspected title leaf lacks an imprint. The [University of Virginia copy’s catalogue record](https://books.google.com/books/about/Krishnamurti_Padhdhati.html?id=anhRAAAAYAAJ) lists **Sagar Publications, 1966**. This is a bibliographic lead only.

**Verified** — The [September 1963 issue of *Astrology and Athrishta*, vol. 1 no. 6, contents, item 7](https://archive.org/download/AstrologyAndAthrishtaK.P.6Issues1963Part1/Astrology%20and%20Athrishta_K.P._6%20issues_1963_Part2/page/n117_medium.jpg) already lists an ayanamsa table on p. 44. The [preceding contents](https://archive.org/download/AstrologyAndAthrishtaK.P.6Issues1963Part1/Astrology%20and%20Athrishta_K.P._6%20issues_1963_Part2/page/n47_medium.jpg) list one on p. 4. The scan skips from p. 3 to the next article and from p. 43 to the [article scheduled for p. 45](https://archive.org/download/AstrologyAndAthrishtaK.P.6Issues1963Part1/Astrology%20and%20Athrishta_K.P._6%20issues_1963_Part2/page/n160_medium.jpg).

**Not found** — I could not verify those earlier numbers or priority. The book gives no exact instant in 291, within-year reference date, rounding rule, or explicit mean/true or nutation instruction on pp. 138–141.

**Verified** — The following are separate conventions by later authors. The original author’s values above take precedence for a test labelled Krishnamurti’s own table.

| Source and locator | Definition and test data |
|---|---|
| **Verified** · M. G. G. Nayar, [*Krishnamurti Ayanamsa*, reproduced in annex 4, PDF pp. 99–102](https://logicastro.com/files/Ayanamsa-VSubramanian-Book-Tamil.pdf#page=99), formula G and following comparison | Uses 291.2222 as the zero epoch. For tropical years `t` from B1900.0 the **mean** angle is 22°22′44.186″ + (50.256511 t + 0.000111 t²)″. He discusses adding nutation in longitude for a true value. His 15 April 1900, 00 UT comparison gives 22°22′58.3″ for his model. |
| **Verified** · K. Balachandran, [*In Defence of KP Ayanamsa*, *K.P. Year Book* 2003, pp. 88–93](https://logicastro.com/files/Ayanamsa-VSubramanian-Book-Tamil.pdf#page=104), formula B on p. 89, note on p. 91 and [tables, pp. 92–93](https://logicastro.com/files/Ayanamsa-VSubramanian-Book-English.pdf#page=63) | At B1900.0 the angle is 22°22′15.96″, increasing by (50.2388475 t + 0.000111 t²)″ for `t` tropical years. The **15 April**, 05:30 IST tables cover **1900–2052** at 1″. They give 22°22′30″ in 1900 and 23°46′15″ in 2000. Formula B contains no nutation term. |
| **Verified** · D. Senthilathiban, [*Study of KP Ayanamsa with Modern Precession Theories*](https://logicastro.com/files/A-Study-of-KP-Ayanamsa-With-Addendum-D-Senthilathiban.pdf#page=133), self-published, 2019, §8.2, Table 31 row 5 and pp. 159–161, Table 35 | His KP_IAU2006 has J2000 constant 85606.70378″. He distinguishes a **mean** 15 April 00 UT table for **1800–2399** at 0.01″ from the true version with IAU 2000A nutation. |

**Not found** — No unique primary mapping of generic labels such as “KP New” to one of these formulas in the inspected publications. Use the author and epoch to identify each series.

### Raman

**Verified** — B. V. Raman, [*A Manual of Hindu Astrology*, preface p. xvii, dated 5 October 1935](https://archive.org/details/in.ernet.dli.2015.509148/page/n20/mode/1up), [ch. III, §49, pp. 22–23](https://archive.org/details/in.ernet.dli.2015.509148/page/n61/mode/1up). The author explicitly presents an **approximation**. For an AD year `Y`, use **(Y − 397) × 50⅓″**. Thus 397 is the zero year of this rule. Fractional-year precession can be omitted or allowed for. The [printed examples](sources/pages/raman-1935-61.jpg) give **1912 → 21°10′55″** and **1918 → 21°15′57″**. The [ninth edition, Raman Publications, Bangalore, 1972](https://archive.org/details/ISVP_a-manual-of-hindu-astrology-by-venkat-raman-english-raman-publications-banglore), ch. III, §50, [pp. 53–54](https://archive.org/details/ISVP_a-manual-of-hindu-astrology-by-venkat-raman-english-raman-publications-banglore/page/n56/mode/2up), retains the rule.

**Verified** — B. V. Raman, [*Hindu Predictive Astrology*, 20th ed., UBS Publishers’ Distributors, New Delhi, 1992, copy reprinted 1996](https://archive.org/details/hindu-predictive-astrology-b.-v.-raman), [Appendix A, pp. 278–279](https://archive.org/details/hindu-predictive-astrology-b.-v.-raman/page/n294/mode/1up), repeats the rule. The 1912 example on [p. 279](sources/pages/raman-279.jpg) misprints 937 in the subtraction, while the instruction and the factor 1515 agree with 397. [Table IV, p. 287](https://archive.org/details/hindu-predictive-astrology-b.-v.-raman/page/n302/mode/1up) is headed **1880–2000**, with one annual entry to whole arcseconds. The [table image](sources/pages/raman-table.jpg) gives 1900 → 21°00′50″, **1912 → 21°10′54″**, 1950 → 21°42′47″ and 2000 → 22°24′44″. The table and the worked rule differ by 1″ in 1912. Keep the two tests separate.

**Not found** — The [1935 preface](sources/pages/raman-preface20.jpg) credits Modi Power Printing Works for printing. I could not verify the publisher of this copy or an earlier definition. Neither the manuals nor Table IV specifies a clock epoch, a nutation convention, or an exact higher-order model generating the table. I found no authorial definition using a 389 zero year in the examined chapters. The 397 recipe is the earliest one verified here.

### Fagan–Bradley

**Verified** — Cyril Fagan’s earlier convention places the origin 179° west of Spica, equivalent to Spica at 29° Virgo. He gives the vernal point for 1 January 1954 as Pisces 5°47′51″ and describes roughly 1° of regression per 72 years. See [Fagan, *Solunars — A Modern Approach to an Ancient Method*, “Reduction of Tropical to Sidereal,” *American Astrology* 21(10), Clancy Publications, December 1953, pp. 30–31](https://iapsop.com/archive/materials/american_astrology/american_astrology_v21_n10_dec_1953.pdf#page=32). This is the **earlier Spica** variant.

**Verified** — Garth Allen’s [*Unveiling a New Tool — Entering a New Era in Mundane Forecasting*, part I, text reproduced here](https://www.solunars.com/viewtopic.php?t=2497) increases the old **sidereal longitude of the vernal point** by **0°06′05″** and calls the revised point synetic. The transcription’s introduction identifies Allen as Donald A. Bradley. See the paragraph after the Mount Pelée comparison and the terminology paragraph. Fagan and Firebrace identify the publication as *American Astrology*, May 1957, on p. 14 below. The sign of this correction reverses when expressed as an ayanamsa.

**Verified** — Cyril Fagan and R. C. Firebrace, [*Primer of Sidereal Astrology*](https://www.scribd.com/document/929622294/2008-A-Primer-of-Sidereal-Astrology-OCR-%D0%A1%D0%B8%D1%80%D0%B8%D0%BA-%D0%A4%D0%B5%D0%B9%D0%B3%D0%B0%D0%BD), American Federation of Astrologers, Tempe, first US printing 1971, sixth US printing 2008 examined, pp. 14–16, 135–145. Page 14 gives the revised **mean** vernal point at **1950.0** as **335°57′28.64″**, disregarding stellar proper motion. Page 16 defines the offset as 360° minus this sidereal longitude. *Derived* — the mean ayanamsa is **24°02′31.36″**. A separate printed example on p. 16 gives **24°13′10.38″ at 0 h UT on 1 January 1963**.

**Verified** — The *Primer* describes about **1° per 71.5 years** (pp. 15, 137). Table I, pp. 139–140, gives century values and differences for interpolation. **Table III, pp. 142–143**, gives annual **mean** positions within Pisces, **1800–2000**, to **0.1″**. Its nominal January 1 is the beginning of the **Besselian year**, as explained on p. 137. The 1950 row is 5°57′28.6″ and the 2000 row 5°15′35.9″. For a **true** position, pp. 137–138 and Tables IV–V apply elapsed precession and solar and lunar nutation, omitting short terms.

**Not found** — The Allen transcription lacks original pagination and imprint. I could not verify the May 1957 masthead, page, or independently confirm the pseudonym in the [journal archive](https://iapsop.com/archive/materials/american_astrology/). The earlier Clancy imprint is verified for 1953. I found no exact named precession polynomial for Table III in the *Primer*. Its approximate rate alone cannot establish one.

## 2. Tithi

**Verified** — A tithi ends whenever the Moon’s **geocentric longitude** gains another **12°** on the Sun. PAC publishes end times in **Indian Standard Time**, to **one minute** in the *Rashtriya Panchang* and **0.1 minute** in the *Indian Astronomical Ephemeris* (IAE) table examined. The IAE is the finer reference for a numerical test.

### Definition and numbering

**Verified** — IMD, Positional Astronomy Centre, Kolkata, [*Indian Astronomical Ephemeris 2022*, Part VI, pp. 378–379](https://archive.org/download/Indian_Astronomical_Ephemeris/IAE%202022.pdf#page=385), and [*Rashtriya Panchang*, English, Explanation, “Details of the Panchang”](https://packolkata.imd.gov.in/panchang/en/explanation). For the tithi names, see [*Rashtriya Panchang*, Saka 1944, p. xiv](https://archive.org/download/rashtriya-panchang/English_RP_1944SE.pdf). The first end is at 12°, the second at 24°, continuing through 30 tithis per lunation. For the unwrapped difference λMoon − λSun measured from conjunction, the mapping is as follows.

| Status | Sequential index | IAE label for the tithi ending | Difference at end |
|---|---:|---|---:|
| **Verified** | 1–15 | S 1–S 15, Sukla paksha, waxing. S 15 is full moon | 12°–180° |
| **Verified** | 16–29 | K 1–K 14, Krishna paksha, waning | 192°–348° |
| **Verified** | 30 | **K 30**, Amavasya, new moon | 360° ≡ 0° |

**Verified** — *Derived from the boundary rule* — between boundaries the running index is `1 + floor(wrap360(λMoon − λSun) / 12°)`. The published end time labels the **outgoing** interval. At exact equality this expression instead returns the incoming interval. Use the crossing of the unwrapped angle for end-time tests.

**Verified** — The [IAE 2022 explanatory note, pp. 378–379](https://archive.org/download/Indian_Astronomical_Ephemeris/IAE%202022.pdf#page=385) bases the calendar on the main ephemeris positions. [Pages 449 and 451–452](https://archive.org/download/Indian_Astronomical_Ephemeris/IAE%202022.pdf#page=456) distinguish geometric and apparent solar longitude, give apparent geocentric lunar longitude, refer the apparent coordinates to the true equinox and ecliptic of date, and explicitly define lunar phases by apparent longitude difference. They refer readers to Part VI for more precise conjunctions and oppositions.

**Not found** — The tithi paragraphs on p. 379 and in the PAC web explanation do not explicitly name the apparent or geometric column for every intermediate crossing, or mandate a tropical origin. **Apparent geocentric longitudes of date** are the best-supported working choice from the cited phase definition.

**Verified** — *Derived from the longitude difference* — a common change of origin cancels, since `(λMoon − A) − (λSun − A) = λMoon − λSun`. This equivalence cannot decide whether to apply body-specific corrections such as aberration.

### Data sources and sample

**Verified** — [PAC’s English Panchang downloads](https://packolkata.imd.gov.in/rashtriya-panchang-english.php) list **2022–23 through 2026–27**, including [2022–23](https://packolkata.imd.gov.in/download/EnglishRP2223.zip) and [2026–27](https://packolkata.imd.gov.in/download/EnglishRP2627.zip). [PAC’s IAE downloads](https://packolkata.imd.gov.in/indian-astronomical-ephemeris.php) list **2024–2027**, including [2024](https://packolkata.imd.gov.in/download/IAE2024.zip) and [2027](https://packolkata.imd.gov.in/download/IAE2027.zip). I checked the indexes and PDF member names in all nine ZIP headers. The [English HTML daily page](https://packolkata.imd.gov.in/panchang/en) also shows the current tithi. The [publication history](https://packolkata.imd.gov.in/rp.php) dates the *Panchang* series to 1957–58.

**Verified** — In the archived [English *Panchang* scans](https://archive.org/details/rashtriya-panchang), Saka **1940–1944** (2018–19 to 2022–23), the first Chaitra daily entries give hour and minute. In the archived [IAE scans](https://archive.org/details/Indian_Astronomical_Ephemeris) for **2018, 2019, 2020, 2021 and 2022**, the Part VI tithi explanations appear on pp. **377, 385, 381, 373 and 379** respectively. In IAE 2022 the tithi tables run from **22 December 2021 through 21 March 2023**, [pp. 382–410, alternate pages](https://archive.org/download/Indian_Astronomical_Ephemeris/IAE%202022.pdf#page=389). The later April endpoint on p. 378 covers additional material.

**Verified** — One printed line from the [English *Rashtriya Panchang*, Saka 1944, p. 2, Tuesday 22 March 2022](https://archive.org/download/rashtriya-panchang/English_RP_1944SE/page/n20_medium.jpg) follows. The [page image](sources/pages/rp-p2.jpg) preserves its typography.

```text
Tithi: (Phalguna Krishna) Chaturthi h. 6-25 then Panchami h. 28-22 Nakshatra: Visakha h. 20-14 Yoga: Harshana h. 13-09
```

**Verified** — PAC uses the central station’s sunrise through next sunrise for assigning events to dates. Subtract 5 h 30 min from IST to obtain UT. The events are geocentric, so the times require no city correction. Hours above 24 continue into the following civil date. Here 28-22 means 04:22 IST on 23 March. Two endings can occur on one line. An *ahoratra* entry indicates no end within the sunrise day. See [PAC Explanation, paragraphs on sunrise reckoning and ending moments](https://packolkata.imd.gov.in/panchang/en/explanation).

**Verified** — [IAE 2022, p. 388, Chaitra 1](https://archive.org/download/Indian_Astronomical_Ephemeris/IAE%202022/page/n394_medium.jpg) prints the same pair as **K 4 at 6 h 24.6 min** and **K 5 at 28 h 22.2 min**. Both match the *Panchang* after rounding to minutes. This [paired example](sources/pages/iae-p388.jpg) tests two crossings on one sunrise day as well as rollover.

**Verified** — For a new-moon test, see [IAE 2022, p. 382, Pausha 12, 2 January 2022, Tithi columns](https://archive.org/download/Indian_Astronomical_Ephemeris/IAE%202022/page/n388_medium.jpg). The [scan](sources/pages/iae-p382.jpg) shows **K 30** ending at **24 h 03.5 min IST**. *Derived* — this is 3 January 00:03:30 IST, or 2 January 18:33:30 UT. The last decimal represents six seconds.

**Not found** — A complete year-by-year public archive, a rounding specification and a guarantee of identical layout for every newer ZIP were not established from the PAC indexes. The sample and precision above come from inspected pages.

## 3. Lunar apogee (Lilith)

**Verified** — Simon et al. give a polynomial for the **mean longitude of perigee**. For the **osculating apogee**, JPL returned instantaneous geometric elements of the Moon relative to Earth. These support an independent state-to-elements test. The projected ecliptic longitude of apogee generally differs from the conventional sum of orbital angles for an inclined orbit. The interpolated apogee is a third construction.

### Mean longitude

**Verified** — J. L. Simon, P. Bretagnon, J. Chapront, M. Chapront-Touzé, G. Francou and J. Laskar, [*Numerical expressions for precession formulae and mean elements for the Moon and the planets*](https://articles.adsabs.harvard.edu/pdf/1994A%26A...282..663S#page=5), *Astronomy & Astrophysics* **282** (1994), 663–683. Section 3.1, p. 667, identifies ϖ and separates its secular part from periodic terms. Section 3.4(b) uses their 1992 constants. For the **mean ecliptic and equinox of date**, [p. 670, §3.4(b.2)](https://articles.adsabs.harvard.edu/pdf/1994A%26A...282..663S#page=8), precession constant 5029.0966″/century, the expression in degrees is

```text
T = (JD_TDB − 2451545.0) / 36525
ϖ = 83.35324312
  + (14648449.3635 T − 37.1582 T² − 0.044970 T³ + 0.00018948 T⁴) / 3600
```

**Verified** — The initial term is in degrees, the polynomial corrections in arcseconds, and T in Julian centuries of TDB. For a **fixed mean J2000 ecliptic and equinox**, [p. 669, §3.4(b.1)](https://articles.adsabs.harvard.edu/pdf/1994A%26A...282..663S#page=7) gives instead

```text
ϖ = 83.35324312
  + (14643420.2669 T − 38.2702 T² − 0.045047 T³ + 0.00021301 T⁴) / 3600
```

**Verified** — *Derived* — for the opposite **apsidal element**, use `wrap360(ϖ + 180°)`, giving 263.35324312° at T = 0. This reverses the line of apsides, with no nutation added. The printed anchor is **perigee** 83.35324312°. The paper also offers a different precession constant in §3.4(b.3). Record the subsection with the test. For a projected direction, the orbit orientation also matters, as below.

### Instantaneous geometry and the Horizons test

**Verified** — Given the Moon’s simultaneous geometric geocentric position **r** and velocity **v** in an inertial frame, form the instantaneous Kepler ellipse. The eccentricity vector points to perigee, so the opposite ray gives apogee. See [Horizons manual, “2. Osculating orbital elements table”](https://ssd.jpl.nasa.gov/horizons/manual.html) and [NASA/TM-2004-213230, Appendix, pp. 69–71, eqs. A1–A5](https://ntrs.nasa.gov/api/citations/20040084254/downloads/20040084254.pdf#page=86). *Derived* — for a noncircular ellipse, with axes already in the desired ecliptic frame,

```text
h = r × v
e = (v × h) / μ − r / |r|
unit_apogee = −e / |e|
λ_apogee = wrap360(atan2(−e_y, −e_x) in degrees)
```

**Verified** — An equivalent test using JPL’s elements follows from [JPL’s rotation from the orbital plane, step 5](https://ssd.jpl.nasa.gov/planets/approx_pos.html) at the negative orbital x-axis. With Ω = OM, ω = W and i = IN, all angles in degrees, the *derived* projected longitude is `wrap360(Ω + atan2(cos i × sin ω, cos ω) + 180°)`. Convert trig inputs and outputs consistently. The [conventional longitude of periapsis](https://ssd.jpl.nasa.gov/glossary/pi.html) uses Ω + ω, so the corresponding apse **element** is `wrap360(Ω + ω + 180°)`. Decide which quantity the interface returns before comparing. The AD column gives apogee distance in km.

**Verified** — [Live JPL query](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=301&CENTER=500%40399&EPHEM_TYPE=ELEMENTS&OBJ_DATA=NO&REF_SYSTEM=ICRF&REF_PLANE=ECLIPTIC&OUT_UNITS=KM-S&CSV_FORMAT=YES&TLIST=%272451545.0%2C2451546.0%27) · [saved raw response](sources/horizons/moon-elements.txt) · [API parameters, common and ephemeris-specific tables](https://ssd-api.jpl.nasa.gov/doc/horizons.html). The API returned Moon 301 and Earth 399 from **DE441**, center **500@399** (body center), **geometric** elements, TDB, km, seconds and degrees. The reference plane is the **fixed J2000.0 ecliptic**, ICRF x-axis, obliquity 84381.448″ relative to ICRF. Use the response’s Keplerian **μ = 4.0350323562548013 × 10⁵ km³/s²** for a matching conversion. No aberration is applied.

```text
https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=301&CENTER=500%40399&EPHEM_TYPE=ELEMENTS&OBJ_DATA=NO&REF_SYSTEM=ICRF&REF_PLANE=ECLIPTIC&OUT_UNITS=KM-S&CSV_FORMAT=YES&TLIST=%272451545.0%2C2451546.0%27
```

**Verified** — The two CSV rows between the response markers follow verbatim, with a compact header in the returned column order.

```csv
JDTDB,Calendar Date (TDB),EC,QR,IN,OM,W,Tp,N,MA,TA,A,AD,PR,
2451545.000000000, A.D. 2000-Jan-01 12:00:00.0000,  6.314721685094304E-02,  3.577602114194355E+05,  5.240273000309245E+00,  1.239580554371928E+02,  3.089226727206595E+02,  2.451533992919727E+06,  1.542286696286951E-04,  1.466732747774804E+02,  1.503997599893869E+02,  3.818745248499886E+05,  4.059888382805416E+05,  2.334196364830861E+06,
2451546.000000000, A.D. 2000-Jan-02 12:00:00.0000,  5.951748568318836E-02,  3.605486431730482E+05,  5.241793100272186E+00,  1.238981514484437E+02,  3.107957914551801E+02,  2.451534063968878E+06,  1.533297519395554E-04,  1.581248469118039E+02,  1.605007883864197E+02,  3.833655997687093E+05,  4.061825563643705E+05,  2.347880926213960E+06,
```

**Verified** — The [response legend](sources/horizons/moon-elements.txt) defines EC as eccentricity, QR and AD as pericenter and apocenter distances, IN as inclination, OM as ascending node longitude, W as argument of periapsis, Tp as periapsis JD, N as mean motion in degrees/s, MA and TA as mean and true anomalies, A as semimajor axis and PR as sidereal period. Compare **EC, IN, OM, W, A and AD** directly. A code path already using DE441 shares the underlying dynamics with Horizons.

**Not found** — There is no direct Lilith longitude column in this response. JPL does not select an astrological convention for projecting or averaging it.

### Interpolated or natural apogee

**Verified** — Dieter Koch and Bernhard Rindgen, [*Die „Schalen“ des Menschen*, author-supplied account, February 2002](https://centaurs.robertvonheeren.de/lilithartikel.htm), paragraphs 2–7. They distinguish mean apogee, an instantaneous Kepler-ellipse apogee, and **Koch’s interpolation between actual lunar apogee passages**. Perigee passages are interpolated separately. The authors identify their book’s ephemerides as covering 1900–2010. For the astronomical extrema, [IAE 2022, p. 452](https://archive.org/download/Indian_Astronomical_Ephemeris/IAE%202022.pdf#page=459) identifies apogee and perigee by maximum and minimum Earth distance.

**Not found** — The author account does not specify a reproducible interpolation algorithm. I could not verify a separate original definition or naming priority for *natural* in the Koch–Rindgen material or a primary publication by Juan Antonio Revilla. No assumption of numerical equivalence is needed for the osculating test.

## 4. Ceres, Pallas, Juno and Vesta

**Verified** — All four are in **sb441-n16.bsp** and all four returned geocentric astrometric positions at both ends of the requested **1600–2500** fitting interval. For a fit like Chiron’s, use the Horizons observer tables and preserve the target solution numbers. The SPK files supply geometric trajectories with much longer coverage. The service identifies SB441-N16 as a source of perturbations and gives a separate orbit solution for each target.

### JPL files

**Verified** — [JPL SSD’s DE441 asteroid directory](https://ssd.jpl.nasa.gov/ftp/eph/small_bodies/asteroids_de441/) lists the following binary SPK files. Sizes in bytes come from the HTTP Content-Range totals. Coverage comes from the embedded file comments and binary segment descriptors. I read the relevant byte ranges without downloading the full kernels.

| Status and file | Published size and exact bytes | Coverage and contents |
|---|---:|---|
| **Verified** · [sb441-n16.bsp](https://ssd.jpl.nasa.gov/ftp/eph/small_bodies/asteroids_de441/sb441-n16.bsp) | 615.8M · 645,727,232 | 16 main-belt perturbers integrated with DE441 as reference. JPL’s signed years −8001 to 9000. Exact segment bounds **JD −1200525.5 to 5008242.5 TDB**. |
| **Verified** · [sb441-n373.bsp](https://ssd.jpl.nasa.gov/ftp/eph/small_bodies/asteroids_de441/sb441-n373.bsp) | 14.13G · 15,174,420,480 | The file comment specifies 373 small-body perturbers considered for DE440/441, with DE441 as reference, years −8001 to 9000. |
| **Verified** · [sb441-n373s.bsp](https://ssd.jpl.nasa.gov/ftp/eph/small_bodies/asteroids_de441/sb441-n373s.bsp) | 936.6M · 982,106,112 | A shorter extraction of the 373 file. All four requested targets have **JD 2287184.5 to 2688976.5 TDB** in this file. |

**Verified** — [Horizons release notes, 12 April 2021, v4.80](https://ssd.jpl.nasa.gov/horizons/news.html) name the 16. Their numbers agree with the set of target IDs in the [kernel](https://ssd.jpl.nasa.gov/ftp/eph/small_bodies/asteroids_de441/sb441-n16.bsp) after removing the 2,000,000 prefix.

| 1–4 | 7–16 | 31–87 | 88–704 |
|---|---|---|---|
| 1 Ceres | 7 Iris | 31 Euphrosyne | 88 Thisbe |
| 2 Pallas | 10 Hygiea | 52 Europa | 107 Camilla |
| 3 Juno | 15 Eunomia | 65 Cybele | 511 Davida |
| 4 Vesta | 16 Psyche | 87 Sylvia | 704 Interamnia |

**Verified** — The N16 [file header and record 3](sources/kernels/sb441-start.dat), [record 246629](sources/kernels/sb441-246629.dat) and [record 493255](sources/kernels/sb441-493255.dat) give 25 + 25 + 14 segments, four contiguous intervals per target. The outer bounds are −315538891200 and +220898664000 ephemeris seconds from J2000. *Derived conversion* — JD = 2451545 + seconds / 86400. In N373s the descriptors for Ceres, Pallas, Juno and Vesta occur in records [706563](sources/kernels/short-706563.dat), [191310](sources/kernels/short-191310.dat), [382617](sources/kernels/short-382617.dat) and [3](sources/kernels/sb441-n373s.dat). Both sets use center 10 (Sun), frame 1 (J2000) and type 2. See JPL NAIF’s [DAF, Summary Records](https://naif.jpl.nasa.gov/pub/naif/toolkit_docs/C/req/daf.html), [SPK, segment descriptors and Type 2](https://naif.jpl.nasa.gov/pub/naif/toolkit_docs/C/req/spk.html), [body codes, Sun](https://naif.jpl.nasa.gov/pub/naif/toolkit_docs/C/req/naif_ids.html) and [frames, built-in inertial frames appendix](https://naif.jpl.nasa.gov/pub/naif/toolkit_docs/C/req/frames.html).

### Horizons coverage by target

**Verified** — The [Horizons manual, “Long-Term Ephemerides / Solar System Model” and small-body selection](https://ssd.jpl.nasa.gov/horizons/manual.html) specifies nominal AD 1600–2500 on-demand integration. Use the asteroid number with a trailing semicolon, e.g. `1;` for Ceres. The requests below use `OBSERVER`, `CENTER=500@399`, `QUANTITIES=1` for astrometric ICRF RA/Dec, and one interval to return the two endpoints. The final column links to deliberate out-of-range queries that return the limiting epochs.

| Target | N16 ID | Returned solution | Two-row test | API limits |
|---|---:|---|---|---|
| **Verified** · 1 Ceres | 2000001 | JPL #48 | [1600–2500](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%271%3B%27&CENTER=500%40399&OBJ_DATA=NO&EPHEM_TYPE=OBSERVER&QUANTITIES=1&CSV_FORMAT=YES&START_TIME=1600-01-01&STOP_TIME=%272500-12-31%2023%3A58%27&STEP_SIZE=1) | [lower](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%271%3B%27&CENTER=500%40399&OBJ_DATA=NO&EPHEM_TYPE=OBSERVER&QUANTITIES=1&CSV_FORMAT=YES&START_TIME=1500-01-01&STOP_TIME=2500-01-01&STEP_SIZE=1) · [upper](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%271%3B%27&CENTER=500%40399&OBJ_DATA=NO&EPHEM_TYPE=OBSERVER&QUANTITIES=1&CSV_FORMAT=YES&START_TIME=1600-01-01&STOP_TIME=%272500-12-31%2023%3A59%27&STEP_SIZE=1) |
| **Verified** · 2 Pallas | 2000002 | JPL #74 | [1600–2500](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%272%3B%27&CENTER=500%40399&OBJ_DATA=NO&EPHEM_TYPE=OBSERVER&QUANTITIES=1&CSV_FORMAT=YES&START_TIME=1600-01-01&STOP_TIME=%272500-12-31%2023%3A58%27&STEP_SIZE=1) | [lower](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%272%3B%27&CENTER=500%40399&OBJ_DATA=NO&EPHEM_TYPE=OBSERVER&QUANTITIES=1&CSV_FORMAT=YES&START_TIME=1500-01-01&STOP_TIME=2500-01-01&STEP_SIZE=1) · [upper](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%272%3B%27&CENTER=500%40399&OBJ_DATA=NO&EPHEM_TYPE=OBSERVER&QUANTITIES=1&CSV_FORMAT=YES&START_TIME=1600-01-01&STOP_TIME=%272500-12-31%2023%3A59%27&STEP_SIZE=1) |
| **Verified** · 3 Juno | 2000003 | JPL #144 | [1600–2500](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%273%3B%27&CENTER=500%40399&OBJ_DATA=NO&EPHEM_TYPE=OBSERVER&QUANTITIES=1&CSV_FORMAT=YES&START_TIME=1600-01-01&STOP_TIME=%272500-12-31%2023%3A58%27&STEP_SIZE=1) | [lower](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%273%3B%27&CENTER=500%40399&OBJ_DATA=NO&EPHEM_TYPE=OBSERVER&QUANTITIES=1&CSV_FORMAT=YES&START_TIME=1500-01-01&STOP_TIME=2500-01-01&STEP_SIZE=1) · [upper](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%273%3B%27&CENTER=500%40399&OBJ_DATA=NO&EPHEM_TYPE=OBSERVER&QUANTITIES=1&CSV_FORMAT=YES&START_TIME=1600-01-01&STOP_TIME=%272500-12-31%2023%3A59%27&STEP_SIZE=1) |
| **Verified** · 4 Vesta | 2000004 | JPL #36 | [1600–2500](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%274%3B%27&CENTER=500%40399&OBJ_DATA=NO&EPHEM_TYPE=OBSERVER&QUANTITIES=1&CSV_FORMAT=YES&START_TIME=1600-01-01&STOP_TIME=%272500-12-31%2023%3A58%27&STEP_SIZE=1) | [lower](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%274%3B%27&CENTER=500%40399&OBJ_DATA=NO&EPHEM_TYPE=OBSERVER&QUANTITIES=1&CSV_FORMAT=YES&START_TIME=1500-01-01&STOP_TIME=2500-01-01&STEP_SIZE=1) · [upper](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%274%3B%27&CENTER=500%40399&OBJ_DATA=NO&EPHEM_TYPE=OBSERVER&QUANTITIES=1&CSV_FORMAT=YES&START_TIME=1600-01-01&STOP_TIME=%272500-12-31%2023%3A59%27&STEP_SIZE=1) |

**Verified** — Every [saved response set](sources/horizons/) reports the same **target limits** of **1599-12-10 23:58:09.4470 UT** and **2500-12-31 23:58:50.8163 UT**. For each asteroid the successful rows are **1600-01-01 00:00 UT** and **2500-12-31 23:58 UT**. Files ending in `-last.txt` contain those positions. The `-before.txt` and `-full.txt` messages give the lower and upper limits. These are service results as of the check date. For the lower edge, distinguish target availability from a usable reception time because the astrometric direction includes down-leg light time, as explained in the response legend.

**Not found** — The [Horizons manual, same section](https://ssd.jpl.nasa.gov/horizons/manual.html) cautions about long integrations. I found no promise of uniform accuracy over nine centuries or numerical identity between the current fitted target solutions and the stored perturber trajectories.

## Still missing

- **Not found** — Original KP periodical table pages, a confirmed first-edition imprint, a precise intra-year epoch and the author’s nutation convention.
- **Not found** — Raman’s earliest imprint, an exact epoch and nutation specification, and an authorial reconciliation of Table IV with the approximate rule.
- **Not found** — The original May 1957 Allen article’s page and imprint, and the exact precession law behind the *Primer* table.
- **Not found** — An explicit PAC longitude-column prescription for every tithi, official rounding rules and a complete historical download inventory.
- **Not found** — A primary algorithm for the interpolated apogee, naming priority for *natural*, and a directly tabulated JPL Lilith longitude.
- **Not found** — A per-target accuracy guarantee for the full asteroid fitting interval.
