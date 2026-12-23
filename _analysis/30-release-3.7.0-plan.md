# 3.7.0: three kinds of search for programs that build calendars and transit lists

Status: **approved 2026-12-23.** Base: v3.6.1. Six new functions in three steps, each with its own
measurements, tests and documentation. Nothing that exists changes.

Figures marked *prototype* were measured on 2026-12-23 with a prototype on the 3.6.1 library, before the
functions existed. The published figures come from `tools/accuracy` and are in
[accuracy.md](../docs/accuracy.md).

## 1. What programs could not do

| Need | Before |
|---|---|
| The time when the Moon is a given angle ahead of the Sun, for calendars with their own divisions of the month | Calls for the multiples of 90°, 45° and 12° only. `mdcNextMoonAspect` with the Sun finds other angles, but it returns both sides of the cycle, so half of the starts need a second call, and it links the planets module |
| Perigee and apogee | Programs sample the distance every few hours. At 3 hours the sampled perigee is up to 90 minutes and 3.9 km off (*prototype*, new and full moons of 1900–2100) |
| When a planet reaches a given longitude, for transits to a chart | Sign changes only. Programs scan positions and refine the crossings themselves, and have to handle stations on their own |

## 2. Decisions

| Step | Functions | Module |
|---|---|---|
| 1 | `mdcNextMoonElongation`, `mdcMostRecentMoonElongation` | core |
| 2 | `mdcNextMoonApsis`, `mdcMostRecentMoonApsis` | core |
| 3 | `mdcNextPlanetLongitude`, `mdcMostRecentPlanetLongitude` | planets |

Rules for all six:

- **An event has one time.** It is refined from a point that does not depend on the start of the search, so
  every start and both directions return the same number. A walk continues from the exact returned time.
- **Where the ΔT model steps back, an event is reported once, at the earlier engine time.** This is the rule
  of the exact Moon aspects. There are eight such steps from −500 to 2050, the largest 0.251 s.
- **Names and return codes follow the existing searches** of the same module.

Per step:

| Decision | Reason |
|---|---|
| The angle is `mdcElongation`, the apparent difference that defines the phases | The multiples of 90° must be the phases themselves |
| A next angle search can return a time past the supported times, as `mdcNextPhaseAfter` does | One rule for all searches of the same quantity |
| The apsis is the least or greatest distance between the centres, as `mdcMoonEcliptic` gives it. The call returns time, kind and distance | IMCCE and NAOJ publish the same quantity |
| The planet search takes a list of longitudes | A chart has about ten points and eight aspect angles. One call per target would repeat the same scan for each (§5) |
| The planet search exists in both directions | A transit under way began in the past. One call answers when |

Left out:

- **A function for "supermoons".** The term has no single rule to compute. Nolle, who coined it, and
  Espenak both describe a new or full moon within 90 % of the Moon's closest approach in a given orbit, which means
  the perigee and apogee nearest to it. Nolle's worked example uses the extremes of a year instead, and others
  use a fixed distance. Of the 4,973 new and full moons of 1900–2100 the three readings pick 1,606, 1,059 and
  1,663 (*prototype*), and the first two disagree on 547. With the apsis calls a program can apply the rule it wants and name it.
- **A list of all crossings in a window.** It would be faster for a year of a fast planet (§5), but it is a third
  function with a buffer contract, for a case that takes 42 ms.

## 3. Moon–Sun angle

- **The start of the refinement is safe.** An event lies between 1.290 days before and 0.653 days after the mean time of
  its lunation, over 7,421,114 events at 120 angles. The search allows for 1.5 days.
- **An angle read at the start.** A target equal to the present angle is a coin toss: the search returns the
  present instant or the event a lunation away. From 3×10⁻¹⁰ rad on, none of 100,000 starts lost the nearest
  event in either direction; at 10⁻¹⁰ rad 150 and 142 did. The contract says 10⁻⁹ rad, which is 0.4 ms.

  [The probe](30-probes/moon_sun_angle.cpp) prints both ([output](30-probes/moon_sun_angle.out)).
- **The existing calls agree.** From 60,000 starts the phases, new moons and tithi bounds were the same doubles in
  each build. The octants were too with fused multiply-add, except for one that differed by 2×10⁻¹⁰ s. Without it,
  as on x86 and in WebAssembly, 570 differed by up to 3×10⁻⁵ s, because the two calls round their starting times
  differently. The tests allow 10⁻⁴ s and repeat this with 6,000 starts.
- **DE441.** `tools/accuracy/src/moon_sun_angle.cpp` takes every multiple of 0.1° in turn: 509,457 events,
  0.283 s RMS, 1.698 s at worst, and the previous search returned the same time in every check.

## 4. Perigee and apogee (*prototype*)

- 132,555 events in the supported times, strictly alternating, 11.71 to 16.10 days apart. Perigees lie at
  356,353–370,408 km and apogees at 404,040–406,720 km.
- Against IMCCE's OPALE at equal TT, 10,604 events of 1700–1799 and 1900–2199: 8.2 to 9.5 s RMS by century and
  kind, 43.3 s at worst. Distances: 0.15 to 0.19 km RMS, 0.71 km at worst.
- Against NAOJ's long-term tables, printed to the minute, 188 events in seven years from −1998 to 2990: 17 to
  22 s RMS, 50 s at worst.
- The distance hardly changes near its extreme, so the time is less certain than a phase and the distance is not.
  The rate is a symmetric difference. A half-step of 60 to 300 s is best, with 0.02 s RMS of its own.
  At 1 s rounding adds up to 4.5 s, and at 1 h curvature up to 5 s.

Sources: IMCCE [OPALE](https://opale.imcce.fr/), `/api/v1/phenomena/distances`; NAOJ
[ephemeris computation](https://eco.mtk.nao.ac.jp/koyomi/), phenomena in TT;
[Nolle, *Supermoon*](https://astropro.com/features/articles/supermoon/);
[Espenak, full moons at perigee](https://astropixels.com/ephemeris/moon/fullperigee2001.html).

## 5. Planet longitude (*prototype*)

- **Continuing 60 seconds later loses events.** With 600 invented charts of 288 targets for one year, 274 of
  498,553 events were lost: 169 of Mercury, 75 of Venus and 30 of Mars. Two targets can be that close.
  From the exact returned time nothing was lost.
- Against `mdcNextPlanetZodiacIngress`, 7,638 sign changes of 1900–2100: the same signs and directions, within 0.5 s.
- The longest wait for one longitude is Pluto's, 246.1 years, and the slowest call took 1.2 ms.
- One year of Mercury with 288 targets takes 42 ms as a walk, 92 ms with one target at a time and 6 ms as a
  single pass over the window.
