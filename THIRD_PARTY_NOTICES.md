# Third-party notices

The library is under the [MIT License](LICENSE). This page names the code and data from others that
the repository contains or was built from, with their terms and credits. Keep it together with
LICENSE when you copy or distribute the library.

## Third-party components

- `tests/third_party/astronomy/` — **Astronomy Engine** by Don Cross, MIT License, Copyright (c)
  2019-2023 Don Cross <cosinekitty@gmail.com>. The vendored files come from tag `v2.1.19`.
  The header `astronomy.h` is unchanged. The implementation `astronomy.c` carries
  [one local patch](tests/third_party/astronomy/patches/0001-remove-nonatomic-global-counter.patch).
  It removes the increment of the non-atomic counter `_CalcMoonCount` from `CalcMoon`.
  Only test binaries link `astronomy.c`. Both files retain the full MIT notice, also quoted with
  the checksums in [tests/third_party/astronomy/README.md](tests/third_party/astronomy/README.md).
  The same notice covers the transcriptions that ship in `src/math/` and `src/moon/`, including
  the ΔT polynomials and the Moon's base series. The ΔT polynomials are F. Espenak and
  J. Meeus's ([NASA, *Polynomial Expressions for Delta T*](https://eclipse.gsfc.nasa.gov/SEhelp/deltatpoly2004.html)),
  from NASA/TP-2006-214141. That page states no reuse terms.

- `tests/third_party/catch2/` — **Catch2** by the Catch2 Authors. Only test binaries link Catch2.
  The full [Boost Software License 1.0](https://www.boost.org/LICENSE_1_0.txt) (`BSL-1.0`) appears
  under “Catch2 licence” below. See the provenance and upgrade notes in
  [tests/third_party/catch2/README.md](tests/third_party/catch2/README.md).

- `src/math/nutation2000b.cpp` — the IAU 2000B nutation coefficients (McCarthy & Luzum 2003),
  extracted from **NOVAS C 3.1** `iau2000b`, U.S. Naval Observatory, Astronomical Applications
  Department. NOVAS states "NOVAS has no licensing requirements" and asks for an
  acknowledgement of the department, given here. Ships with the library's core files; the astro and
  planets modules use it.

- `src/astro/sidereal.cpp` — the astro module includes the non-polynomial terms of s + XY/2
  from **IERS Conventions (2010)**, G. Petit and B. Luzum, eds.,
  [Technical Note 36](https://www.iers.org/iers/en/publications/technicalnotes/tn36), Table 5.2d.
  The complete table is the file `tab5.2d.txt` of the IERS Conventions Centre
  ([archived copy](https://web.archive.org/web/20240920231636/https://iers-conventions.obspm.fr/content/chapter5/additional_info/tab5.2d.txt)),
  supplied by N. Capitaine.
  The [publication](https://www.iers.org/fileadmin/SharedDocs/Publikationen/EN/IERS/Publications/tn/TechnNote36/tn36_001.pdf) bears the copyright
  notice © Verlag des Bundesamts für Kartographie und Geodäsie, Frankfurt am Main, 2010.
  The table states no redistribution terms.

- `tests/goldens/swe_houses.h` — house cusps and angles for tests.
  [AGPLv3 §2](https://www.gnu.org/licenses/agpl-3.0.html#section2) covers output "only if the
  output, given its content, constitutes a covered work". The fixture contains only numerical
  results, with no **Swiss Ephemeris** code or tables.

  `tests/gen_swe_houses.py` uses
  [pyswisseph 2.10.3.2](https://pypi.org/project/pyswisseph/2.10.3.2/) (AGPLv3) to run
  [Swiss Ephemeris 2.10.03](https://github.com/aloistr/swisseph/blob/v2.10.03/LICENSE)
  (Astrodienst AG, AGPL or Swiss Ephemeris Professional License). AGPLv3 §2 permits running
  the unmodified programs.

- `tests/goldens/sofa_astro.h`, `tests/goldens/de441_moon_node.h` and `tests/goldens/apogee.h`
  contain test values generated with **IAU SOFA** 2023-10-11 by `tests/gen_sofa_goldens.sh`,
  `tests/gen_de441_node.sh` (JPL DE441 state vectors) and `tests/gen_apogee.py` (JPL Horizons
  Moon elements). The [SOFA terms](https://www.iausofa.org/terms-and-conditions)
  govern use of the routines in these generators, in `tools/sunmoon/` and in `tools/accuracy/`,
  which download SOFA and compile it unchanged. The distributed test
  values and fitted coefficients contain no SOFA source code. `tests/astro_tests.cpp` also uses
  validation values from SOFA's own test program, `t_sofa_c.c`. "Software Routines from the
  IAU SOFA Collection were used. Copyright (c) International Astronomical Union Standards of
  Fundamental Astronomy (http://www.iausofa.org)."

- `src/planets/apparent.cpp` adapts SOFA's `iauAb` (annual aberration, without its final
  normalization) and `iauLd` (light deflection by the Sun, with bm = 1), and
  `src/math/nutation2000b.cpp` sums its terms in the order of SOFA's `iauNut00b`. These parts
  use routines and computations derived from software provided by SOFA under license, and they
  are not software provided by or endorsed by SOFA. The comments at each adaptation describe how
  it differs from the original. SOFA's terms are reproduced under “SOFA licence” below.

- `src/planets/planet_data.cpp` — Chebyshev fits of the **JPL DE441** planetary ephemeris (Park,
  Folkner, Williams & Boggs 2021, *The JPL Planetary and Lunar Ephemerides DE440 and DE441*, AJ 161,
  105; Solar System Dynamics Group, Jet Propulsion Laboratory, California Institute of Technology /
  NASA), generated by `tools/planets/gen_planets.py` from JPL's published binary file. The planets
  module ships the fits without JPL code. For the inner planets the fits are relative to JPL's
  approximate Keplerian orbits (E. M. Standish, *Keplerian Elements for Approximate
  Positions of the Major Planets*, Table 2a), which `src/planets/ephemeris.cpp` evaluates.

- `src/planets/chiron_data.cpp` — Chebyshev fits of 2060 Chiron's positions from JPL's small-body
  solution JPL#171. `tools/planets/gen_planets.py chiron` fits positions from **JPL Horizons**
  (Solar System Dynamics Group, Jet Propulsion Laboratory / NASA). The planets module ships
  the fits without JPL code. `src/planets/asteroid_data.cpp` uses the same source
  for Ceres (JPL#48), Pallas (#74), Juno (#144) and Vesta (#36), fitted and packed
  by `tools/planets/gen_asteroids.py`. The [observer tests](tests/goldens/horizons_asteroids.h)
  use separate Horizons tables for the same solutions.

  The [NASA/JPL Solar System Dynamics FAQ](https://ssd.jpl.nasa.gov/faq.html#a05) states that the
  data provided on its site are considered public domain and that no permission is needed to
  publish them. The DE441 files and Horizons output used here, including the rows in
  `tests/position_tests.cpp` and the selected Q10, Q24 and Q43 columns in
  `tests/goldens/phase_angle.h`, come from that site (ssd.jpl.nasa.gov). JPL recommends citing the
  source and identifying changes. Use implies no endorsement by NASA, Caltech or JPL.

- `tools/sunmoon/generate.py` writes four files for the core. Each header gives a SHA-256
  digest only for the DE441 slice. [tools/sunmoon/README.md](tools/sunmoon/README.md) describes
  the methods and lists all three digests the generator checks for DE441, SOFA and VSOP87B.

  - `src/sun/solar_fit.inc` fits the apparent Sun to JPL DE441. SOFA supplies the aberration
    and rotation to the mean ecliptic of date.
    The generator uses **VSOP87B** Earth data (P. Bretagnon and G. Francou, 1988, *A&A* 202, 309,
    [CDS VI/81](https://vizier.cfa.harvard.edu/ftp/cats/6/81/ReadMe)) only to seed the solar
    frequencies. The library omits the input file. See the CDS terms below.
  - `src/moon/lunar_fit.inc` fits the residuals of the lunar series against JPL DE441 with
    the same SOFA routines for aberration and rotation.
  - `src/math/origins.inc` fits SOFA's Greenwich apparent sidereal time minus the Earth rotation
    angle (GAST minus ERA).
  - `src/math/terms.inc` indexes angle differences from the NOVAS nutation multipliers in
    `src/math/nutation2000b.cpp`.

- `src/moon/lunar_series.cpp` — the core's `kArgumentFit` and `kEccentricityFitT2` were fitted by
  least squares to DE441 positions from JPL Horizons with `tests/gen_de441_moon.sh`.

- `tests/goldens/nasa_eclipses.h` — test rows from NASA's **Five Millennium Catalogs** of
  [solar](https://eclipse.gsfc.nasa.gov/SEcat5/SEcatalog.html) and
  [lunar](https://eclipse.gsfc.nasa.gov/LEcat5/LEcatalog.html) eclipses by F. Espenak and
  J. Meeus. The solar data are based on NASA/TP-2006-214141 and the lunar data come from
  NASA/TP-2009-214173. NASA permits reproduction with the following acknowledgement.
  "Eclipse Predictions by Fred Espenak (NASA's GSFC)"

- `tests/goldens/nasa_phases.h` — the times of the Moon's phases in 1900–2100 from NASA's
  [Six Millennium Catalog of Phases of the Moon](https://eclipse.gsfc.nasa.gov/phase/phasecat.html), for
  tests only. NASA permits reproduction with the following acknowledgement.
  "Moon Phase Predictions by Fred Espenak, NASA/GSFC"

- `tests/goldens/solar_local.h` includes local circumstances from the U.S. Naval Observatory,
  Astronomical Applications Department, under the [USNO notice](https://aa.usno.navy.mil/about/PrivacyNotice)
  described below. Other rows are derived from NASA's Besselian elements. NASA permits
  [reproduction with credit](https://eclipse.gsfc.nasa.gov/solar.html).
  "Eclipse Predictions by Fred Espenak, NASA's GSFC"

- `src/astro/constellation_data.cpp` — the IAU constellation boundaries (E. Delporte,
  *Délimitation scientifique des constellations*, 1930), in the order of N. G. Roman's table
  (*Identification of a Constellation From a Position*, PASP 99, 695, 1987,
  [CDS VI/42](https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/42/ReadMe)).
  `tools/constellations/gen_constellations.py` generates the bands for the astro module and
  checks them against A. C. Davenhall and S. K. Leggett's *Constellation Boundary Data* (1989,
  [CDS VI/49](https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/49/ReadMe)).
  `tests/astro_constellations_tests.cpp` uses worked examples from VI/42 and ecliptic crossings
  derived from VI/49.

- **CDS/VizieR** — the [CDS terms](https://cds.unistra.fr/legals/) require users to follow each
  catalogue's licence and cite the supplying service and any available dataset DOI. The licences
  and dataset DOIs for VI/42, VI/49 and VI/81 remain unconfirmed. The DOI below identifies the
  service. Source: CDS/VizieR. This acknowledgement alone grants no redistribution rights.

  "This research has made use of the VizieR catalogue access tool, CDS, Strasbourg, France
  (DOI: 10.26093/cds/vizier). The original description of the VizieR service was published
  in A&AS 143, 23 (2000)."

- [Annual ayanamsa data](tools/ayanamsa/README.md) in `src/astro/ayanamsa_tables.inc` and
  `tests/goldens/annual_ayanamsa.h` use numerical entries from K. S. Krishnamurti,
  *Krishnamurti Padhdhati* I, pp. 140–141, and B. V. Raman, *Hindu Predictive Astrology*,
  Table IV, p. 287. The [Digital Library of India record](https://archive.org/details/in.ernet.dli.2015.128044)
  marks the scan of the first book as out of copyright. The second book, copyright Dr. B. V. Raman,
  states that all rights are reserved. The Creative Commons tag on
  [its scan](https://archive.org/details/hindu-predictive-astrology-b.-v.-raman) was set by the
  person who uploaded it, and no open licence for the book was identified. Only numbers were taken
  from either book. No text, artwork or page layout is distributed or licensed here.
  The Fagan–Bradley test rows are numerical positions from Cyril Fagan and
  R. C. Firebrace, *Primer of Sidereal Astrology*, American Federation of
  Astrologers, ISBN 9780866904278, Table III, pp. 142–143. The library itself uses
  one number from the book, the 1950.0 position on p. 13. No open licence for the
  book was identified. No text, artwork or page layout of the book is distributed
  or licensed here.

- `tests/goldens/iae_ayanamsa.h` and `tests/goldens/iae_tithi.h` — selected true-ayanamsa rows and
  mean values from page 419 of the **Indian Astronomical Ephemeris 2026**, and the tithi end times
  in the day tables of the **Indian Astronomical Ephemeris 2018 to 2022 and 2024 to 2027**,
  plus five times from the English **Rashtriya Panchang**, Saka 1944, p. 2 (Positional
  Astronomy Centre, India Meteorological Department), for tests only.
  The Centre [disclaims](https://packolkata.imd.gov.in/disclaimer.php)
  any warranty of accuracy or freedom from copyright claims. Its notice gives no express
  permission to redistribute these rows.

- `tests/goldens/usno_*.h` — values from the **U.S. Naval Observatory**, Astronomical Applications
  Department (phases, rise/set, twilight, transits, seasons and sidereal time), for tests only. The
  [USNO notice](https://aa.usno.navy.mil/about/PrivacyNotice) permits copying and distribution
  unless otherwise specified and requests appropriate credit.

- `tests/goldens/moon_apsides.h` — perigees and apogees of the Moon, for tests only, from two sources.
  - OPALE - Space Service of the Paris Observatory (IMCCE), API version 20261109.0, retrieved 2026-12-23.
    Its [terms](https://opale.imcce.fr/terms/) release the data under the Open Licence 2.0 and ask for the
    source and the date of its last update.
  - The long-term tables of the **National Astronomical Observatory of Japan**, Ephemeris Computation
    Office, (c) NAOJ, under the [site rules](https://eco.mtk.nao.ac.jp/koyomi/site/) below.

- `tests/planets_tests.cpp` — six station instants of Mercury in 2026 from the **National
  Astronomical Observatory of Japan**, Ephemeris Computation Office, (c) NAOJ. The Office's
  [site rules](https://eco.mtk.nao.ac.jp/koyomi/site/) allow free use without notice and ask for a
  credit such as "(C) NAOJ" or a link. Test-only.

- `tests/goldens/de441_*.h` and `tests/goldens/horizons_*.h` — test values from JPL DE441 and
  Horizons under the JPL data terms above. These include `de441_ingress.h` and
  `horizons_ingress.h`, as well as the exact Moon aspects derived from observer tables in
  `horizons_aspects.h`. The last two include crossings from Chiron's small-body solution.

- `tools/accuracy/dalton.csv` and `tools/accuracy/houses.py` — Placidus cusps transcribed from
  the table of houses in J. G. Dalton, *The Spherical Basis of Astrology*, 2nd ed. (1900), printed
  pages 2–64, for the accuracy comparison only.

- `tools/accuracy/` downloads its other inputs from their publishers and does not include them.
  Its manifests list each file's URL and SHA-256: JPL DE441 and Horizons, IAU SOFA, CDS VI/42 and
  VI/49, NASA's eclipse canons ("Eclipse Predictions by Fred Espenak (NASA's GSFC)") and phase
  tables ("Moon Phase Predictions by Fred Espenak, NASA/GSFC"), USNO, NAOJ ("(C) NAOJ"), IMCCE
  OPALE, the IERS EOP 20u24 C04 series and the Indian Astronomical Ephemeris 2024–2027, each under
  the terms stated above or on its publisher's site.


## Catch2 licence

```text
Copyright Catch2 Authors

Boost Software License - Version 1.0 - August 17th, 2003

Permission is hereby granted, free of charge, to any person or organization
obtaining a copy of the software and accompanying documentation covered by
this license (the "Software") to use, reproduce, display, distribute,
execute, and transmit the Software, and to prepare derivative works of the
Software, and to permit third-parties to whom the Software is furnished to
do so, all subject to the following:

The copyright notices in the Software and this entire statement, including
the above license grant, this restriction and the following disclaimer,
must be included in all copies of the Software, in whole or in part, and
all derivative works of the Software, unless such copies or derivative
works are solely in the form of machine-executable object code generated by
a source language processor.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE, TITLE AND NON-INFRINGEMENT. IN NO EVENT
SHALL THE COPYRIGHT HOLDERS OR ANYONE DISTRIBUTING THE SOFTWARE BE LIABLE
FOR ANY DAMAGES OR OTHER LIABILITY, WHETHER IN CONTRACT, TORT OR OTHERWISE,
ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
DEALINGS IN THE SOFTWARE.
```

## SOFA licence

The terms below are reproduced from the IAU SOFA 2023-10-11 release, as its third term requires
for the derived parts named under “Third-party components”.

```text
Copyright (C) 2023
Standards of Fundamental Astronomy Board
of the International Astronomical Union.

=====================
SOFA Software License
=====================

NOTICE TO USER:

BY USING THIS SOFTWARE YOU ACCEPT THE FOLLOWING SIX TERMS AND
CONDITIONS WHICH APPLY TO ITS USE.

1. The Software is owned by the IAU SOFA Board ("SOFA").

2. Permission is granted to anyone to use the SOFA software for any
   purpose, including commercial applications, free of charge and
   without payment of royalties, subject to the conditions and
   restrictions listed below.

3. You (the user) may copy and distribute SOFA source code to others,
   and use and adapt its code and algorithms in your own software,
   on a world-wide, royalty-free basis.  That portion of your
   distribution that does not consist of intact and unchanged copies
   of SOFA source code files is a "derived work" that must comply
   with the following requirements:

   a) Your work shall be marked or carry a statement that it
      (i) uses routines and computations derived by you from
      software provided by SOFA under license to you; and
      (ii) does not itself constitute software provided by and/or
      endorsed by SOFA.

   b) The source code of your derived work must contain descriptions
      of how the derived work is based upon, contains and/or differs
      from the original SOFA software.

   c) The names of all routines in your derived work shall not
      include the prefix "iau" or "sofa" or trivial modifications
      thereof such as changes of case.

   d) The origin of the SOFA components of your derived work must
      not be misrepresented;  you must not claim that you wrote the
      original software, nor file a patent application for SOFA
      software or algorithms embedded in the SOFA software.

   e) These requirements must be reproduced intact in any source
      distribution and shall apply to anyone to whom you have
      granted a further right to modify the source code of your
      derived work.

   Note that, as originally distributed, the SOFA software is
   intended to be a definitive implementation of the IAU standards,
   and consequently third-party modifications are discouraged.  All
   variations, no matter how minor, must be explicitly marked as
   such, as explained above.

4. You shall not cause the SOFA software to be brought into
   disrepute, either by misuse, or use for inappropriate tasks, or
   by inappropriate modification.

5. The SOFA software is provided "as is" and SOFA makes no warranty
   as to its use or performance.   SOFA does not and cannot warrant
   the performance or results which the user may obtain by using the
   SOFA software.  SOFA makes no warranties, express or implied, as
   to non-infringement of third party rights, merchantability, or
   fitness for any particular purpose.  In no event will SOFA be
   liable to the user for any consequential, incidental, or special
   damages, including any lost profits or lost savings, even if a
   SOFA representative has been advised of such damages, or for any
   claim by any third party.

6. The provision of any version of the SOFA software under the terms
   and conditions specified herein does not imply that future
   versions will also be made available under the same terms and
   conditions.

In any published work or commercial product which uses the SOFA
software directly, acknowledgement (see www.iausofa.org) is
appreciated.
```
