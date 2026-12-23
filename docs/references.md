# References and provenance

For readers tracing a number to a publication or implementing the same
calculation, this page connects the source code to its data, standards
and reference tables. [Accuracy](accuracy.md) reports the comparisons.
[Conventions](conventions.md) describes the output definitions.

## Ephemerides and fits

- R. S. Park, W. M. Folkner, J. G. Williams and D. H. Boggs (2021),
  [*The JPL Planetary and Lunar Ephemerides DE440 and DE441*](https://ssd.jpl.nasa.gov/doc/Park.2021.AJ.DE440.pdf),
  *Astronomical Journal* **161**, 105. The [JPL export documentation](https://ssd.jpl.nasa.gov/planets/eph_export.html)
  describes the files. Both generators use records from `linux_m13000p17000.441`.
  The coefficients in this library are fits to that ephemeris.
- The [Sun and Moon generator](../tools/sunmoon/README.md) defines the
  training targets, sampling and packing. The Sun uses a direct apparent
  fit. P. Bretagnon and G. Francou (1988), *Planetary theories in rectangular
  and spherical variables. VSOP87 solutions*, *A&A* **202**, 309, and the
  [VSOP87 distribution](https://vizier.cfa.harvard.edu/ftp/cats/6/81/vsop87.txt)
  identify the source of the Earth frequency seeds. The planet reduction
  takes the Sun for the light deflection from the same Sun fit.
- The [lunar series](../src/moon/lunar_series.cpp) follows the compact
  formulation attributed to O. Montenbruck and T. Pfleger, *Astronomy on
  the Personal Computer*. [NASA's account of the lunar limb](https://eclipse.gsfc.nasa.gov/SEhelp/limb.html)
  describes the connection between Brown's lunar theory and the Improved
  Lunar Ephemeris (Nautical Almanac Offices of the United States and the
  United Kingdom, *Improved Lunar Ephemeris 1952–1959*, 1954). The
  implementation uses adjusted arguments and a
  separate fit to DE441 for apparent direction and geometric range.
- [Planet generation](../tools/planets/README.md) covers packed Chebyshev
  segments and their source hashes. The inner-planet fits use mean orbits
  based on E. M. Standish, [*Keplerian Elements for Approximate Positions
  of the Major Planets*](https://ssd.jpl.nasa.gov/planets/approx_pos.html),
  Table 2a. Earth is recovered from the Earth–Moon barycentre and a lunar
  vector. [Chiron](../src/planets/chiron_data.cpp) uses daily barycentric
  ICRF vectors for JPL small-body solution 171 from
  [Horizons](https://ssd.jpl.nasa.gov/horizons/manual.html).
- [JPL Horizons manual](https://ssd.jpl.nasa.gov/horizons/manual.html),
  observer quantities 10 (illuminated percentage), 24 (Sun–target–observer
  angle) and 43 (phase angle φ). The [geocentric Moon requests](../tools/accuracy/inputs/phase.tsv)
  use TT and preserve all three columns. Quantity 24 includes stellar
  aberration on the observer leg. Quantity 43 uses an astrometric observer leg.
- [JPL Horizons](https://ssd-api.jpl.nasa.gov/doc/horizons.html) barycentric ICRF vectors
  and apparent geocentric observer tables for 1 Ceres (solution 48), 2 Pallas (74),
  3 Juno (144) and 4 Vesta (36). The comparison with
  [SB441-N16](https://ssd.jpl.nasa.gov/ftp/eph/small_bodies/asteroids_de441/)
  uses the [NAIF SPK Type 2 format](https://naif.jpl.nasa.gov/pub/naif/toolkit_docs/C/req/spk.html).
- The [Horizons API](https://ssd-api.jpl.nasa.gov/doc/horizons.html)
  and [quantity definitions](https://ssd.jpl.nasa.gov/horizons/manual.html#specific-quantities)
  distinguish astrometric ICRF directions, apparent coordinates of date,
  observer quantities and ranges. An apparent longitude comparison must
  specify the frame as well as the time scale. The observer for Moon
  aspects and previous crossings is the geocentre. Quantity 31 gives
  apparent ecliptic longitude of date (IAU 1976/1980). For the Sun,
  quantity 2 gives apparent right ascension and declination of date
  and quantity 20 gives the light-time range. Sampling times are TT
  Julian dates.

## Earth orientation and time

| Publication | Use in the library |
|---|---|
| IAU [Resolution B1.6 (2000)](https://www.iau.org/common/Uploaded%20files/IB88.pdf#page=19) and [Resolution B1 (2006)](https://www.iau.org/common/Uploaded%20files/IB99.pdf#page=12) | IAU 2000A and its abridged 2000B model, adoption of P03 precession and definition of the ecliptic |
| N. Capitaine, P. T. Wallace and J. Chapront (2003), [*Expressions for IAU 2000 precession quantities*](https://doi.org/10.1051/0004-6361:20031539), *A&A* **412**, 567–586 (P03 expressions on p. 581) | P03 solution, mean obliquity and general precession in longitude. For the latter the implementation uses the coefficients of SOFA `iauP06e` |
| G. Petit and B. Luzum, eds. (2010), [*IERS Conventions*, Technical Note 36](https://www.iers.org/iers/en/publications/technicalnotes/tn36), [chapter 5](https://www.iers.org/fileadmin/SharedDocs/Publikationen/EN/IERS/Publications/tn/TechnNote36/tn36_043.pdf) | Eq. 5.15 gives the Earth rotation angle. Eq. 5.40 gives the Fukushima–Williams angles referred to the GCRS. Eq. 5.43 gives polynomial lunisolar arguments. Table 5.2d, complete in the file `tab5.2d.txt` ([archived copy](https://web.archive.org/web/20240920231636/https://iers-conventions.obspm.fr/content/chapter5/additional_info/tab5.2d.txt)), gives the CIO locator series |
| P. T. Wallace and N. Capitaine (2006), [*Precession-nutation procedures consistent with IAU 2006 resolutions*](https://syrte.obspm.fr/iau2006/aa06_459.IAU06prec.pdf), *A&A* **459**, 981–985 | [Bias and precession matrix](../src/math/frames.cpp), equation of the origins and [apparent sidereal time](../src/astro/sidereal.cpp) |
| [IAU SOFA, ANSI C issue 2023-10-11](https://www.iausofa.org/2023-10-11c) | Reference routines `iauPfw06`, `iauEcm06`, `iauNut00b`, `iauNut06a`, `iauPn06a`, `iauGst06`, `iauGst06a`, `iauGmst82` and `iauObl06`. The apparent-place reference uses `iauDtdb`, `iauLd` and `iauAb` |
| S. Aoki, B. Guinot, G. H. Kaplan, H. Kinoshita, D. D. McCarthy and P. K. Seidelmann (1982), *The new definition of universal time*, *A&A* **105**, 359–361 | The IAU 1982 mean sidereal time of `mdcGmst` and `mdcLmst` |
| IAU 2012 Resolution B2, *Re-definition of the astronomical unit of length* | The astronomical unit, 149 597 870.7 km |
| F. Espenak and J. Meeus, [NASA polynomial expressions for ΔT](https://eclipse.gsfc.nasa.gov/SEhelp/deltatpoly2004.html) | [TT − UT1 model](../src/math/deltat.cpp), without the optional lunar-theory correction |
| [IERS Earth orientation data](https://datacenter.iers.org/eop.php) and [Bulletin C](https://datacenter.iers.org/data/latestVersion/16_BULLETIN_C16.txt) | C04 UT1 − UTC observations and leap-second information for clock comparisons |

The IAU 2000B formulation is described by D. D. McCarthy and B. J. Luzum
(2003), [*An Abridged Model of the Precession–Nutation of the Celestial
Pole*](https://link.springer.com/article/10.1023/A:1021762727016),
*Celestial Mechanics and Dynamical Astronomy* **85**, 37–49.
The [77-row coefficient table](../src/math/nutation2000b.cpp) comes from
USNO NOVAS C 3.1. The clock follows SOFA `iauNut00b`, including the fixed
planetary offsets for separate bias, precession and nutation rotations.
The library's **position nutation** combines those rows with polynomial
arguments and the scale and secular J₂ adjustments of `iauNut06a`.
It is an approximation to the full 06A series. The [fit generator](../tools/sunmoon/README.md)
also describes the SOFA use and acknowledgement for horizon rotation.

## Positions, calendars and eclipses

- The [USNO phase definition](https://aa.usno.navy.mil/faq/moon_phases)
  specifies apparent longitude differences. The [crescent visibility guide](https://aa.usno.navy.mil/faq/crescent)
  defines lunar age. The [rise and set definitions](https://aa.usno.navy.mil/faq/RST_defs)
  give the standard limb, refraction, twilight and transit conventions. The
  [annual tables](https://aa.usno.navy.mil/data/RS_OneYear) give both ends of all three kinds
  of twilight. The [API documentation](https://aa.usno.navy.mil/data/api)
  describes phase, season, sidereal and local tables. The [solar eclipse
  calculator](https://aa.usno.navy.mil/data/SolarEclipses) gives the units,
  radii and visibility convention for the local data.
  The [daylight saving time rule](https://aa.usno.navy.mil/faq/daylight_time)
  supplies 23-hour and 25-hour test dates in New York.
- [IAU Resolution B3 (2015)](https://arxiv.org/pdf/1510.07674#page=3)
  gives the nominal solar radius. The Moon uses the mean radius in
  [NASA's Moon Fact Sheet](https://nssdc.gsfc.nasa.gov/planetary/factsheet/moonfact.html).
  The core uses the WGS84 ellipsoid for observer positions, as in SOFA
  `iauGd2gc`. [Rise and set](rise-set.md) explains the distinct calendar geometry.
- IAU SOFA (2023-10-11), `iauAe2hd` and `iauHd2pa`, give hour angle and
  declination from the local direction and the position angle of the
  zenith. The geographic check uses WGS84 axes from `iauEform`.
  [JPL NAIF, subsolar point methods](https://naif.jpl.nasa.gov/pub/naif/toolkit_docs/C/cspice/subslr_c.html)
  distinguishes the nearest point on an ellipsoid from the intercept
  of a ray through its centre. The library uses the nearest point with
  its own apparent directions and ranges at observation time.
- F. Espenak and J. Meeus, [*Five Millennium Canon of Solar Eclipses*](https://eclipse.gsfc.nasa.gov/SEpubs/5MCSE.html)
  (NASA/TP-2006-214141) and [*Five Millennium Canon of Lunar Eclipses*](https://eclipse.gsfc.nasa.gov/SEpubs/5MCLE.html)
  (NASA/TP-2009-214172). See the [solar catalogue](https://eclipse.gsfc.nasa.gov/5MCSE/5MCSEcatalog.txt),
  [lunar catalogue](https://eclipse.gsfc.nasa.gov/5MCLE/5MKLEcatalog.txt),
  [key to lunar magnitudes, gamma and durations](https://eclipse.gsfc.nasa.gov/LEcat5/LEcatkey.html),
  [Besselian elements and fundamental plane](https://eclipse.gsfc.nasa.gov/SEcat5/beselm.html),
  [polynomial tables](https://eclipse.gsfc.nasa.gov/eclipse_besselian_from_mysqldump2.csv),
  [ephemerides](https://eclipse.gsfc.nasa.gov/SEcat5/ephemeris.html)
  and [lunar shadow conventions](https://eclipse.gsfc.nasa.gov/LEcat5/shadow.html).
  [Eclipse calculations](../src/astro/eclipses.cpp) use the mean lunation
  of J. Meeus, *Astronomical Algorithms*, 2nd edition, eq. 49.1, to seed
  the search. Peaks and types use this library's positions.
- Other published event checks use [NAOJ's calendar service](https://eco.mtk.nao.ac.jp/koyomi/)
  and [phenomena definitions](https://eco.mtk.nao.ac.jp/koyomi/faq/phenomena.html),
  [IMCCE OPALE](https://opale.imcce.fr/webservices/api.html), whose "extreme distances" are the
  perigees and apogees of the Moon ([terms](https://opale.imcce.fr/terms/)), and
  [NASA Goddard's phase tables](https://eclipse.gsfc.nasa.gov/phase/phasecat.html).

## Charts, constellations and counting conventions

- J. L. Simon et al., [*Numerical expressions for precession formulae and mean elements for the Moon
  and the planets*](https://articles.adsabs.harvard.edu/pdf/1994A%26A...282..663S#page=8),
  A&A 282 (1994), p. 670, §3.4(b.3), gives the mean inclination, node and
  longitude of perigee on the mean ecliptic and equinox of date, for a precession
  rate of 5028.8200″ per century. The time and angular units are stated below that
  section on the same page.
  For osculating elements see [NASA/TM-2004-213230, Appendix, p. 71, A1–A3](https://ntrs.nasa.gov/api/citations/20040084254/downloads/20040084254.pdf#page=86),
  [JPL's longitude of periapsis](https://ssd.jpl.nasa.gov/glossary/pi.html) and the
  [Horizons elements table](https://ssd.jpl.nasa.gov/horizons/manual.html).

- Cyril Fagan and R. C. Firebrace, [*Primer of Sidereal Astrology*](https://books.google.com/books/about/Primer_of_Sidereal_Astrology.html?id=QO4x3xSDfVIC),
  American Federation of Astrologers, ISBN 9780866904278, defines the Fagan–Bradley
  ayanamsa by the 1950.0 position on p. 13. The tests also use the conversion on p. 16,
  the epochs and the example on pp. 137–138 and Table III on pp. 142–143. The
  [transcription notes](../tools/ayanamsa/README.md#faganbradley) identify the copy by digest.
  SOFA `iauEpb` and `iauEpb2jd` give the conventional Besselian epoch
  conversion from J. H. Lieske (1979), *Astronomy and Astrophysics* 73, 282.
- K. S. Krishnamurti, [*Krishnamurti Padhdhati*, vol. I, pp. 139–141](https://archive.org/details/in.ernet.dli.2015.128044/page/n164/mode/2up),
  gives the yearly offsets in whole arcminutes, a worked example and the rate after 2001.
- B. V. Raman, [*Hindu Predictive Astrology*, Table IV, p. 287](https://archive.org/details/hindu-predictive-astrology-b.-v.-raman/page/n302/mode/1up),
  20th edition, 1996 reprint. See also [*A Manual of Hindu Astrology*, 1972, p. 54](https://archive.org/details/ISVP_a-manual-of-hindu-astrology-by-venkat-raman-english-raman-publications-banglore/page/n56/mode/2up)
  for the approximate rate, fractional years and worked examples. The [transcription notes](../tools/ayanamsa/README.md)
  identify each source image by digest.

- The Positional Astronomy Centre's [*Indian Astronomical Ephemeris*](https://packolkata.imd.gov.in/indian-astronomical-ephemeris.php)
  supplies the Lahiri origin, published sidereal entries and Indian Calendar
  tithi endings. The [2018–2022 archive](https://archive.org/details/Indian_Astronomical_Ephemeris)
  extends the day-table comparison. The same Centre's [English *Rashtriya Panchang*,
  Saka 1944, p. 2](https://archive.org/download/rashtriya-panchang/English_RP_1944SE/page/n20_medium.jpg)
  gives whole-minute endings for Chaitra 1–4 (March 22–25, 2022). For the mean
  ascending node see IERS eq. 5.43 and SOFA `iauFaom03`. The true node
  comes from the orbital plane in [lunar_node.cpp](../src/astro/lunar_node.cpp).
- E. Delporte, *Délimitation scientifique des constellations* (1930),
  defines the IAU boundaries. N. G. Roman (1987),
  [*Identification of a Constellation from a Position*](https://iopscience.iop.org/article/10.1086/132034),
  *PASP* **99**, 695–699, gives the lookup method. The
  [generator](../tools/constellations/README.md) uses [CDS VI/42](https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/42/ReadMe)
  and checks the boundaries against [CDS VI/49](https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/49/ReadMe),
  A. C. Davenhall and S. K. Leggett's digitization of the boundaries (1989).
  The ecliptic-only zodiac is a library convention.
- J. Casulleras and J. P. Hogendijk (2012), [*Progressions, Rays and Houses in
  Medieval Islamic Astrology*](https://diposit.ub.edu/server/api/core/bitstreams/2135774b-76f4-4530-b9a7-ce47ea715798/content#page=51),
  *Suhayl* **11**, 33–102, sections 3.1.4 and 5.3, describes seasonal hours.
  D. Houlding, *The Houses: Temples of the Sky*, Wessex Astrologer (2006 edition),
  ch. 8, pp. 106–107, describes Whole Sign and Porphyry houses.
  J. G. Dalton, [*The Spherical Basis of Astrology*](https://iapsop.com/ssoc/1900__dalton___spherical_basis_of_astrology.pdf#page=50),
  2nd ed. (1900), supplies a printed Placidus comparison. See
  [chart.cpp](../src/astro/chart.cpp) for the spherical definitions and
  [API guide](api.md) for the library's aspect rules.
- Paulus Alexandrinus (4th century), *Elementa apotelesmatica*, ed. Æ. Boer (Leipzig: Teubner,
  1958), chapter 23, defines the Lot of Fortune and works an example.
  [An English translation of the chapter](https://zodiac.stream/library/paulus/23-23-on-the-seven-lots-in-the-panaretos/)
  follows that edition. The test uses the example. How the library tells day from night is its own
  [convention](conventions.md).
- Ptolemy, *Tetrabiblos*, tr. F. E. Robbins, Loeb Classical Library (1940),
  [Book I](http://penelope.uchicago.edu/Thayer/E/Roman/Texts/Ptolemy/Tetrabiblos/1B*.html):
  chapter 13 names the four aspects (opposition, trine, quartile, sextile) and
  chapter 22 reckons the signs from the equinoxes and solstices.
- The moonrise count is described by P. and T. Globa, *О чем молчит Луна*
  (1991), p. 7, and P. Globa, *Лунная астрология*, 2nd ed., Мир Урании
  (2006), ISBN 5-900191-81-8. D. Rudhyar, [*A New Type of Lunation Guidance*](https://www.khaldea.com/rudhyar/astroarticles/lunationguidance.php),
  *Horoscope* (November 1951), describes the eight equal lunation sectors.
  The library assigns the integer labels. Astrodienst's
  [*Lunation Cycle*](https://www.astro.com/astrowiki/en/Lunation_Cycle) summarises his system.

## Implementation credits

The lunar base series and time conversion draw on
[Astronomy Engine](https://github.com/cosinekitty/astronomy) by Don Cross.
The [test copy](../tests/third_party/astronomy/README.md) checks shared
arithmetic. The [third-party notices](../THIRD_PARTY_NOTICES.md) cover the implementation and data.
