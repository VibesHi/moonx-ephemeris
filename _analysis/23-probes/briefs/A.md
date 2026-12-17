Your task ID is A. Read `_analysis/23-precision/README.md` first and follow its rules. Also read `_analysis/23-precision/R-chain.md`. Task R built a reference chain from JPL DE441 and IAU SOFA, in `_analysis/23-probes/R/refchain.{h,cpp}`. Use it, and don't modify R's files.

**Goal:** time the library's events to the second against JPL, over the whole range −2000…+3000. This replaces "the same printed minute" with "within N seconds of JPL".

1. **Reference instants.** With R's chain, find each event's instant in TT to 1 ms:
   - Moon phases: the apparent longitude of the Moon minus that of the Sun = 0°, 90°, 180°, 270°;
   - the Sun entering each 30° sign, which includes the equinoxes and solstices;
   - the Moon entering each 30° sign;
   - the Sun and Moon entering each sign of the 13-sign zodiac.

     Take the boundaries from `docs/conventions.md` and `_analysis/22-constellations.md`: the IAU boundaries, carried from B1875 to each date by SOFA's IAU 2006 precession. This is independent of the library's own boundary code.
   - optionally, rise and set for a few locations, by the definition in `docs/conventions.md`, computed with SOFA. Do this only if it can be made exactly comparable.
2. **The library's instants.** Use its public event functions: `mdcPhasesInRange`, `mdcNextSunLongitude`, `mdcNextZodiacIngress`, `mdcNextMoonZodiacConstellation`, `mdcNextSunZodiacConstellation` and the rest.
   - They return UT. Convert them to TT with the library's own ΔT, so that ΔT cancels.
   - State how you did that, and check it on one event by hand.
3. **Sampling:**
   - every year 1700–2100;
   - two full years every 50 years across −2000…+3000;
   - more where errors look large.
4. **Report** per era: N, mean, RMS and worst case in seconds, for each event type, with the worst cases' dates.
   - Check that the event errors agree with the position errors in R-chain.md times the body's rate. Explain wherever they don't.
   - Say what a user would see: the share of events still in the right printed minute, and why some flip.

Write `_analysis/23-precision/A-events.md`.
