Your task ID is D. Read `_analysis/23-precision/README.md` first and follow its rules.

**Goal:** an independent check against a second national authority, NAOJ (the National Astronomical Observatory of Japan). Its Celestial Phenomena service covers −2999…2999.

**Sources:**
- Glossary: https://eco.mtk.nao.ac.jp/koyomi/faq/phenomena.html.en
- Yearly table: https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/cande/phenomena_fy_en.cgi?year=2026. Work out the form's parameters, including ΔT and the time zone.
- NAOJ's Moon phase tables, if NAOJ publishes them over a wide range. Find the page.

**Steps:**
1. **Establish exactly what NAOJ prints:**
   - the event definitions (quote the glossary);
   - the coordinate used;
   - the time scale and time zone;
   - the ΔT used for each year, and whether it can be set. If ΔT can be set to 0, or TT is offered, compare in TT.
2. **Events to compare:**
   - for Mercury through Neptune, and Pluto if listed: conjunctions with the Sun (inferior and superior), oppositions, and eastern and western quadratures;
   - Moon phases, if NAOJ publishes them.

   Find the library's instants with its public functions. For the planets, find where the longitude of `mdcPlanetEcliptic` minus the longitude of `mdcSunEcliptic`, less the event's angle, is zero. For the phases, use `mdcPhasesInRange`.
3. **Years:** every year from 1900 to 2100, plus every 50th year from −2000 to 2950. Check NAOJ's year numbering for dates BC.
4. **Statistics,** as the README asks. NAOJ prints to the minute, so for each event report (ours, unrounded) − (NAOJ's printed time), centred for the rounding:
   - mean, RMS, worst case, and the share within the rounding window;
   - each by era.

   Separate out the ΔT difference wherever it can be measured.
5. **Stations:** NAOJ defines them by right ascension, ours by ecliptic longitude. List them, but don't compare them.

Write `_analysis/23-precision/D-naoj.md`.
