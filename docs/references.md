# References and provenance

How each formula in `src/` was identified. Identification is **by exact coefficient match** against
the published sources — the repo has no comments or history stating provenance, so it was
reconstructed (2026-09-02) and verified numerically. When a claim below says "matches", every
coefficient was compared, not just the leading one.

## Books / papers actually used by the code

1. **Montenbruck, O. & Pfleger, T., *Astronomy on the Personal Computer* (Springer).**
   The dominant source:
   - `sun/sunpos.cpp` is the book's low-precision **MiniSun** routine, verbatim
     (constants 0.993133/99.997361 rev, 0.7859453 rev, 6893″/72″/6191.2″).
   - `moon/moonpos.cpp` periodic terms are the book's low-precision **MiniMoon** longitude set
     (14 terms: 22640, −4586, 2370, 769, −668, −412, −212, −206, 192, −165, 148, −125, −110, −55 arcsec),
     while the **fundamental arguments** carry the T² corrections of the book's *full* MOON routine
     (Brown's theory via the *Improved Lunar Ephemeris*), converted from revolutions to degrees:
     e.g. −0.00000313 rev = −4.06″ on L₀, +0.00002571 rev = +33.25″ on l. A hybrid, in other words.
   - Coordinate-transform conventions (e2q/q2e/q2h/h2q, azimuth measured from North after a 180°
     shift from the hour-angle formula) follow the book's chapter on coordinate systems.

2. **E. W. Brown's lunar theory / *Improved Lunar Ephemeris* (ILE, 1954)** — the ultimate source of
   the lunar series. The 6-term latitude series and 8-term distance series in `moonpos.cpp` are the
   leading ILE/Brown terms; the latitude terms equal the six largest rows of the table reproduced in
   Meeus, *Astronomical Algorithms*, 2nd ed., ch. 47 (Σb table): 18461″ sin F, 1010″ sin(l+F),
   1000″ sin(l−F), 624″ sin(2D−F), 199″ sin(2D−l+F), 167″ sin(2D−l−F).

3. **IAU 1982 GMST** (Aoki et al. 1982) — `math/transform.cpp:GlobalStellarTime` uses the standard
   seconds-form polynomial 24110.54841 + 8640184.812866·T + 0.093104·T² − 6.2·10⁻⁶·T³, shifted by
   +43200 s because the engine's day origin is noon-based.

4. **IAU 1980 mean obliquity** (Lieske et al.) — `EclipticInclination`:
   23.43929111° − 46.8150″T − 0.00059″T² ± 0.001813″T³. The code's T³ sign is **negative**; IAU 1980
   has +0.001813″T³. Effect ≤ 0.002″ per century — negligible, but a transcription error (defect D11).

5. **Equation of time, 2-term almanac approximation** — was `TimeEquationRad`; dead and
   numerically wrong (15× under-scaled), removed in the 2026-09 refactor (A9).

## Terms the code does NOT implement (and the sources for them)

These are what the planned fix adds; listed so the docs are honest about what's missing:

- Lunar longitude rows 15–60 and the E eccentricity factor: Meeus ch. 47 (table 47.A) /
  the full M&P MOON routine. Their absence is the ±4.5′ lunar longitude error.
- Solar aberration (−20.5″) and higher equation-of-centre terms: Meeus ch. 25. Their absence is the
  ~+30″ solar longitude bias.
- Atmospheric refraction at the horizon (−34′) and semidiameter for rise/set: standard almanac
  convention (USNO uses upper-limb −50′ for the Sun). Their absence is the ±5–7 min rise/set bias.
- ΔT as a function of date (Espenak/Meeus polynomial): the consumer epoch constant bakes a fixed
  TT−UTC = 64.184 s instead.

## Verification oracles used for the measured numbers in these docs

- **USNO Astronomical Applications API** (`aa.usno.navy.mil/api`): moon phases
  (`/moon/phases/year`), one-day rise/set (`/rstt/oneday`). Publishes UT minutes, rounded.
- **JPL Horizons DE441** (`ssd.jpl.nasa.gov`) — used by the 2026-09-01 investigation for
  the per-body longitude error attribution quoted in `accuracy.md`
  (see `_analysis/01-handoff-phase-accuracy-fix.md` §3, §8).
- **Reference implementation**: [astronomy-engine](https://github.com/cosinekitty/astronomy)
  (MIT, Don Cross) — ILE/Brown via the same Montenbruck & Pfleger adaptation, unabridged, plus
  VSOP87 for the Sun; calibrated against JPL DE405. This is the target of the
  planned fix (handoff §5).
