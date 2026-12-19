# Research brief: defining sources for five planned library features

You are researching for MoonDataCalculator, a C++ astronomy library. Its rule: every definition and
every test value comes from a primary or official source (JPL, IERS/SOFA, USNO, IMCCE, NASA, the
Indian Astronomical Ephemeris / Positional Astronomy Centre, or the original publication that
defines a convention). Another software package (Swiss Ephemeris, astro.com, Astrodienst docs,
astronomy-engine, any astrology app) is NEVER evidence for a value or a definition. You may read
such a package's docs only to learn which primary source it cites, then you must find and read that
primary source yourself.

Write your report to `report.md` in this directory. You may download files here (PDFs, tables) to
read them. Do not run or install anything else. Work only in this directory.

## Questions

1. **Ayanamsas: Krishnamurti (KP), Raman, Fagan-Bradley.** For each:
   - the primary defining publication: author, title, publisher, year, page;
   - the exact definition as printed: the value at a stated epoch, the precession model or annual
     rate, and whether it is mean or true (with or without nutation);
   - known variants (for example older vs newer KP values) and which one is the original;
   - any published table of values (an ephemeris, an annual table) that could serve as test data:
     where it is, which years, what precision.
2. **Tithi (Indian lunar day).** India's Positional Astronomy Centre (IMD, Kolkata) publishes the
   Rashtriya Panchang and the Indian Astronomical Ephemeris.
   - the official definition of a tithi as they print it: 12° of the Moon's longitude gain over the
     Sun? which longitudes (apparent, geocentric, tropical)? numbering 1–30 and paksha?
   - whether they publish tithi end times we could use as test data: URL, format (web page, PDF,
     table), years covered, time precision, time zone. Give one sample row exactly as printed.
3. **Lilith.**
   - Mean Lilith (the mean lunar apogee): which primary source gives the mean lunar perigee or
     apogee longitude as a polynomial in time (for example Simon et al. 1994, ELP-2000, Chapront),
     with the formula and its source page.
   - True (osculating) Lilith: the definition as the apogee of the osculating lunar orbit from the
     Moon's geocentric position and velocity. Can JPL Horizons give independent test data (an
     osculating-elements table for target 301 with center 500@399: which quantities, which frame)?
     Try one Horizons API request if your network allows and show the URL and two output rows.
   - Known variants (interpolated or "natural" apogee) and who defines them.
4. **Asteroids Ceres, Pallas, Juno, Vesta.** What JPL publishes for them consistent with DE441
   (for example the sb441-n16 small-body file: which bodies, time span, file size, URL), and what
   time span Horizons covers for each. The library already fits Chiron this way from Horizons
   astrometric positions over 1600–2500.

## Report format

For each question: a short answer first, then the evidence. Mark every claim **Verified** (you read
the primary source; give URL and page, and quote at most one short phrase) or **Not found** (say
where you looked). Do not fill gaps from memory. End with a list of what is still missing.
