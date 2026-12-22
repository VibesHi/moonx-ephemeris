# 3.6.0 — corrections after the review of the integration candidate

This note records what changed between the integration candidate `def4f46` and the end of the 3.6.0
work, why, and how each figure was measured. Version 3.6.0 had not been released, so the public
changelog compares with 3.5.0 only. The comparisons with the candidate are kept here.

The review read the library, its tests, its sources and its pages, and listed 29 points to correct
and three definitions to choose. Each point was reproduced before it was changed. The public
functions, their arguments, units and return codes are the same as in the candidate.

## 1. Three definitions

### Mean lunar apogee

Simon et al. (1994) print two sets of mean elements of date on p. 670. Section 3.4(b.2) belongs to
the precession constant 5029.0966″ per century and section 3.4(b.3) to 5028.8200″. The candidate and
3.5.0 used (b.2). The library's own precession is IAU 2006, 5028.796195″ per century, and
`mdcMoonNode` uses the IERS node, which equals the one in (b.3).

The library now uses (b.3). Its perigee has the linear term 14648449.0869″ per century. The
inclination is the same in both sections. The comparison with SOFA had to add 0.2766″ per century
before. It is now direct.

[The probe](28-probes/mean_apogee.py) compares `mdcMoonApogee`, kind 0, in 3.5.0 and in the new
library on every fifth day of the supported range ([output](28-probes/mean_apogee.out)). The
longitude moves by 0.2766″ per century from 2000: at most 0.28″ in 1900–2100 and 11.06″ at the
earliest date.

### Fagan–Bradley

The *Primer of Sidereal Astrology* gives the mean longitude of the vernal point as 335°57′28.64″ at
1950.0 on p. 13, which is a mean ayanamsa of 24°02′31.36″. The candidate interpolated the yearly
values of Table III and continued from its last row. The library now carries the value of p. 13 to
every date with IAU 2006 precession, as it does for Lahiri.

- **Epoch.** 1950.0 is read as the Besselian epoch, on TT. Page 137 describes the epochs of the
  table as Besselian years. Reading it as 1 January 1950 would change every value by 0.0105″.
- **Table III.** The 201 rows are now test data. The table minus the library is 0.644″ RMS and
  1.328″ at worst. The worst row is 2000, which steps 49.4″ from its neighbour where the other steps
  are 50.2″ to 50.3″. Without that row the figures are 0.639″ and 1.286″. The row is kept and
  counted.
- **Size.** Against the candidate the offset changes by −1.229″ in 1700, +0.0645″ in 1963 and
  +1.328″ in 2026. In 2026 the Moon reaches a sidereal longitude 2.3 s later and the Sun 32.5 s
  later. Version 3.5.0 had no Fagan–Bradley.
- **A wider limit.** The worked example of p. 16 differs from the library by 0.182″, where the
  candidate differed by 0.118″. Its test limit went from 0.12″ to 0.183″ because the definition
  changed, not to hide an error.

### Local solar maximum

When the least separation of the centres falls outside the innermost pair of contacts, the
candidate took the deepest point inside the pair. Near the outer edge of a partial eclipse this
could move the maximum by 17.62 s over 0.25 m on the ground. Such a jump has no physical meaning.

The library now takes the least separation and keeps it between the innermost contacts: C2 and C3
when they exist, otherwise C1 and C4. The accuracy program `solar_edges` steps across the limits of
the 46 eclipses of 2010–2029 along twelve meridians ([output](28-probes/solar_edges.out): number, RMS
and largest change in seconds). Sites are 0.25 m apart, up to 30 m inside each edge.

| Where | Number | Largest change of the maximum |
|---|---:|---:|
| Partial edge, first 0.25 m | 696 | 3.040 s |
| Partial edge, further steps | 82,824 | 1.277 s |
| Across the edge of the central path | 592 | 0.570 s |
| Central path, first 0.25 m | 592 | 0.513 s |
| Central path, further steps | 70,448 | 0.162 s |

At the partial edge the change is quick but without a jump, because the whole eclipse lasts seconds
there. The step at the edge of the central path is real: C2 and C3 appear a little before or after
the least separation. [A second probe](28-probes/maximum_outside.cpp) measures the same sites with 3.5.0
([output](28-probes/maximum_outside.out)). The results at the 780 sites of the eclipse tests are the
same, bit for bit, in 3.5.0, the candidate and the new library.

## 2. Whole Sign cusps

The cusps were computed as a sign width times a number, and the sign starts as a number times π
divided by 6. The two differ in the last bit at 150° and 300°, so the exact cusp of a house could
lie in the previous sign. Both now come from one function. The new test failed first, on 14,636 of
60,000 cusps. Of 96,000 cusps, 23,193 differ from 3.5.0, by at most 8.9×10⁻¹⁶ rad.

## 3. Continuing a search

[The contract probe](28-probes/contract_checks.cpp) measures what the pages now state
([output](28-probes/contract_checks.out)).

- A previous search that is resumed 60 seconds after its result finds the same event for ever. The
  headers had asked for this. The step is now +60 seconds forward and −60 seconds backward, and one
  table in the API guide gives the rule for each function.
- The time that a crossing search returns can still belong to the old sign. For the Moon in
  2000–2050 this is so for 4,066 of 8,022 tropical sign changes, and for the Sun for 294 of 601. At
  60 seconds later it never is.
- Where the ΔT model steps, a forward and a backward search for one crossing differ by up to
  0.251120 s, at the step of the year 1600.
- The 1,854,538 tithis in the scanned range last 20.0239 to 26.8141 hours. The pages had said 19.5
  to 26.8.

## 4. What the aspect and tithi searches change against 3.5.0

[The release probe](28-probes/release_diff.cpp) loads two builds and compares them
([output](28-probes/release_diff.out)). The changelog quotes these figures.

The review had measured a largest shift of 153 µs for a tithi boundary. With 4,000,000 random times
over the whole range it is 626.6 µs. The smaller figure came from a smaller sample.

## 5. Tests that did not see a fault

Fourteen faults were put into a scratch copy, one at a time, and the suite run without the
characterization snapshot. Eleven passed the old suite. Three were caught there by a test of
something else: the last second of a window, the lit percentage and late tithi ends. With the new
tests every fault fails a test aimed at it. [The list](28-probes/faults.out) gives each edit and the
tests that failed before and after.

Two of the new limits were first measured on a native build only and failed on WebAssembly, where
the last bits differ. They were set again from both builds.

The thread-safety check did not compile on Ubuntu 24.04 with clang 18, because it used brace lists
without `<initializer_list>`. The fault was older than 3.6.0. The header is now included.

## 6. Sources

- **Raman.** The SHA-256 digest in the recipe belonged to an unrelated page. It now is that of the
  scan of p. 54.
- **Lot of Fortune.** The formula is cited from Paulus Alexandrinus, *Elementa apotelesmatica*, ed.
  Æ. Boer (Leipzig: Teubner, 1958), chapter 23. No page number could be confirmed, so none is given.
  The example of the chapter is a test: Sun 28° Pisces, Moon 28° Aquarius and Ascendant 11° Leo give
  the lot at 11° Cancer.
- **Licence of the Raman table.** The book says that all rights are reserved. The Creative Commons
  tag was set by the person who uploaded the scan and is described as such.
- **Krishnamurti.** The table prints whole arcminutes, so it carries an uncertainty of about 30″.

## 7. Two figures that measured an older frame

Horizons gives the four large asteroids and the apparent right ascension and declination of the Sun
on the IAU 1976/1980 axes. The published differences, 0.738″ for the asteroids and 2.64″ and 3.83″
for the Sun, mostly measured the difference between those axes and the library's. The tables now
also give the comparison on the same axes: 0.095″ RMS for the asteroids, and 0.0110″ and 0.0049″ RMS
for the Sun against DE441 and SOFA.

## 8. Figures moved from the accuracy page

The accuracy page compares the library with authorities. A comparison with an earlier release belongs
in the changelog or here, so this count left the page. On 50,001 dates spaced 0.001 Julian century
apart, [the edge probe](27-probes/zodiac-edges.cpp) asked `mdcZodiacConstellation` of 3.5.0 and of the
candidate for the sign at and around each start. All 650,013 starts were identical.

| Longitudes | Number | Sign changed | Offset changed |
|---|---:|---:|---:|
| Exact starts | 650,013 | 0 | 23 |
| One step below | 650,013 | 403,311 | 403,311 |
| One step above | 650,013 | 0 | 62 |
| Two, four and eight steps on both sides | 3,900,078 | 332,011 | 332,974 |
| The same places one turn lower, through eight steps | 3,236,184 | 616,969 | 1,235,671 |
| Larger powers of two, on both turns | 5,125,548 | 89,055 | 128,681 |
| Every half degree | 650,013 | 0 | 0 |
| All | 14,861,862 | 1,441,346 | 2,100,722 |

The farthest longitude that changed lay 8.9×10⁻¹⁶ rad from a start.

## 9. Reproduction

The probes state their build command in the first lines. They need the library objects of two
versions, built from each source root in Bash:

```bash
. tests/sources.sh
clang++ -std=c++17 -O2 -shared -fPIC -Isrc $MDC_SRCS -o "$LIB"
```

The [accuracy recipes](../tools/accuracy/README.md) reproduce every other figure. `solar_edges` is
part of the eclipses group.

## 10. Cost

One process at a time, with the method of [the performance page](../docs/performance.md#native-calls).
Times are in microseconds, first at `-O2`, then at `-Os`.

| Call | 3.5.0 | 3.6.0 |
|---|---:|---:|
| `mdcMostRecentMoonAspect`, 9 bodies and 5 angles | 74.6 / 103.0 | 92.1 / 124.3 |
| `mdcNextMoonAspect`, 9 bodies and 5 angles | 74.5 / 102.6 | 91.8 / 124.4 |

A first run with four processes side by side gave times up to twice as long for unchanged calls and
was discarded.

## 11. Left for later

The review also listed these points. None of them changes a result.

- `mdcMoonVoidOfCourseInSign` repeats about 64 lines of the aspect search, and there are two search
  paths for transits.
- `SignClock` has no effect on any supported date.
- `stations.cpp` contains the end of the asteroid data as a number.
- `check_exports.sh` does not notice a change in the order of structure fields or in the value of an
  enum. `check_docs.py` accepts a function that only the running text names.
