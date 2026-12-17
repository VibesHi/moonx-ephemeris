Your task ID is B. Read `_analysis/23-precision/README.md` first and follow its rules.

**Goal:** measure the library against USNO over USNO's full range, with figures in seconds wherever possible. Today the docs say "93 % of phases in the same printed minute, 2020–2030". That is weak: a difference of a few seconds flips the printed minute whenever it lies near a minute boundary.

1. **Phases.** Take every primary phase USNO publishes for 1700–2100, from `https://aa.usno.navy.mil/api/moon/phases/year?year=Y` (`tests/gen_usno_goldens.py` shows the format). Compare with the library's `mdcPhasesInRange`, in the time scale USNO prints.
   - From USNO's own documentation, establish whether it rounds or truncates to the minute, and which UT it uses. Don't assume.
   - Report the distribution of (ours, unrounded) − (USNO's printed time, centred for its rounding): mean, RMS, worst case, the share within the rounding window, and the share in the same printed minute. Give each by century.
   - Explain what a perfectly accurate library would score against minute-rounded values. That is the floor of this comparison.
   - Report ΔT's part separately. `docs/accuracy.md` §5.1 and `docs/conventions.md` describe our ΔT convention. If USNO states the ΔT it uses, also compare in TT.
2. **Equinoxes and solstices.** USNO's seasons API, 1700–2100 (`tests/gen_usno_seasons.py`). Same statistics.
3. **Rise and set, Sun and Moon.** USNO's one-day API.
   - Find USNO's documented year range for it.
   - Sample across that whole range, about 2 days per decade with varied dates, at the locations in `docs/accuracy.md` §3, plus 60° N and 65° N.
   - Match USNO's documented conventions: refraction, semidiameter, upper limb. Quote them.
   - Same statistics against the printed minute. Stop at about 3 000 requests, at no more than one per second.
4. **Lunar days.** Their boundaries are new moons and moonrises, so 1 and 3 already cover them. Say so in the result; no separate measurement is needed.

Write `_analysis/23-precision/B-usno.md`, with a table per century and the worst cases listed.
