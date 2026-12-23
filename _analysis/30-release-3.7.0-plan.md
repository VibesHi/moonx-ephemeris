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
  function with a buffer contract, for a case that takes 21 ms.

## 3. Moon–Sun angle

- **The start of the refinement is safe.** An event lies between 1.290 days before and 0.653 days after the mean time of
  its lunation, over 7,421,114 events at 120 angles. The search allows for 1.5 days.
- **An angle read at the start.** A target equal to the present angle is a coin toss: the search returns the
  present instant or the event a lunation away. From 3×10⁻¹⁰ rad on, none of 100,000 starts lost the nearest
  event in either direction; at 10⁻¹⁰ rad 150 and 142 did. The contract says 10⁻⁹ rad, which is 0.4 ms.

  [The probe](30-probes/moon_sun_angle.cpp) prints both ([output](30-probes/moon_sun_angle.out)).
- **The existing calls agree.** From 200,000 starts the phases and new moons were the same doubles in each build, and
  the tithi bounds within 2×10⁻⁹ s. With fused multiply-add one octant differed, by 2×10⁻¹⁰ s. Without it, as on x86
  and in WebAssembly, 1,875 did, by up to 4.6×10⁻⁵ s, because the two calls round their starting times differently.
  The tests allow 10⁻⁴ s and repeat this with 6,000 starts.
- **DE441.** `tools/accuracy/src/moon_sun_angle.cpp` takes every multiple of 0.1° in turn: 509,457 events,
  0.283 s RMS, 1.698 s at worst, and the previous search returned the same time in every check.

## 4. Perigee and apogee

- **The span of the difference.** The time is where the distance ten minutes apart is equal, which stands for the
  zero of its rate. A half-span of 60 to 300 s is best, with 0.018 s RMS of its own on 10,196 events. At 1 s
  rounding adds up to 7.1 s, and at 1 h curvature up to 5.1 s.
  [The probe](30-probes/moon_apsides.cpp) prints this, how flat the distance is, and the counts of
  [three "supermoon" rules](30-probes/moon_apsides.out).
- **One time for one event.** Events are at least 11.71 days apart, so a cell of 11 days, fixed in TT, holds one at
  most. The solver starts from the ends of the cell and never from the caller's time. All 132,555 events came
  out as the same doubles in both directions.
- **ΔT steps.** The nearest event to one of the eight steps is 18 hours away from it. The rule for a repeated
  time is applied as in the angle search and changes nothing here.
- **Builds round differently.** With and without fused multiply-add the times of 2025 and 2026 differ by up to
  5 ms, because the distance is flat. The snapshot therefore allows 20 ms.
- **DE441.** `tools/accuracy/src/moon_apsides.cpp` finds the events from the position and velocity of the Moon.
  It returned the same 132,555: 9.22 / 52.64 s and 0.194 / 0.805 km for perigees, 8.54 / 42.64 s and
  0.163 / 0.611 km for apogees.
- **Published lists.** DE441 agrees with OPALE to 0.13 s RMS from 1600 on and with NAOJ to the printed minute from
  −1950 to 2950. That confirms the definition as well as the reference. Before 1600 OPALE leaves DE441, by 0.7 s
  on average in the 1500s and 49 s in the 1000s. NAOJ does not, so the golden takes OPALE from 1600 only.
- **Outside the supported times.** The angle search can return a time past the upper limit. Here the result would
  need a distance, which the library cannot give there, so the event is absent: NaN, −1, NaN.

Sources: IMCCE [OPALE](https://opale.imcce.fr/), `/api/v1/phenomena/distances`; NAOJ
[ephemeris computation](https://eco.mtk.nao.ac.jp/koyomi/), phenomena in TT;
[Nolle, *Supermoon*](https://astropro.com/features/articles/supermoon/);
[Espenak, full moons at perigee](https://astropixels.com/ephemeris/moon/fullperigee2001.html).

## 5. Planet longitude

- **Continuing 60 seconds later loses events.** With 600 invented charts of 288 targets for one year, 274 of
  498,553 events were lost (*prototype*): 169 of Mercury, 75 of Venus and 30 of Mars. Two targets can be that
  close. From the exact returned time nothing was lost.
- **Motion between the stations is one-way.** The search looks at fixed steps of 4 to 20 days in TT and turns only
  where the rates at the two ends differ in sign. Sampled 16 times a step, and every 15 minutes near the Sun, no
  body moved the wrong way in any of 1.41 million steps, and none exceeded the speed that lets the search skip steps.
  [The probe](30-probes/planet_longitude.cpp) prints this and the next three points
  ([output](30-probes/planet_longitude.out)).
- **One time for one event.** A passage is solved between the ends of its step, a station or the edge of the data,
  never from the caller's time. Walks with 288 longitudes over all times found 4,865,949 passages, the same doubles,
  targets and directions both ways.
- **Joins of the data.** Where two stretches of the ephemeris meet, the longitude steps by up to 0.86 microradian. Two
  targets that close can be reached in another order than that of their longitudes, so the search solves every
  candidate within 2 microradians of the first and keeps the earliest.
- **At a station.** A target 10⁻⁹ rad short of the turning longitude gave two passages at each of 1,300 stations, and one
  10⁻⁹ rad beyond it none. At the turning longitude itself 613 gave none, 76 one and 611 two. The contract says 10⁻⁶ rad,
  0.2″, because at worst the errors of the positions are of that size.
- **No limit on the search.** The longest wait for one longitude is Pluto's, 246.2 years. A limit of 300 years would
  never act, so there is none: the search ends with the supported times or the data.
- **Sign changes.** 202,127 multiples of 30° over all times: the same signs and directions as
  `mdcNextPlanetZodiacIngress`, within the half second to which that search is solved.
- **DE441 and Horizons.** `tools/accuracy/src/planet_longitudes.cpp` finds the passages of twelve longitudes on its
  own: 202,096, in the same order. For the planets and Chiron 1.25 / 32.58 s away from stations and 7.73 / 296.89 s
  within ten days of one.
- **Cost.** One year of Mercury with 288 targets has 362 passages and takes 21 ms as a walk and 61 ms with one target at
  a time. A single pass over the window took 6 ms (*prototype*).
