# K5 · Public documentation and measurements

## What this means

The public methods and API pages now describe the code in `4730a62`. The
[accuracy page](../../docs/accuracy.md) contains the measurement tables,
with populations, references, epochs, RMS, extreme and limiting assumptions.
The [performance page](../../docs/performance.md) contains both native
benchmark columns and all three link configurations. No library expression,
declaration, test, generated include or golden changed. The edits in the three
headers are comments only. I left the two staged reviewer drafts alone.
They still contradict the new pages in several places listed below.

The most useful short comparison is the same 19,839 phases in 1700–2100.
Against DE441 and SOFA at TT the RMS / worst differences are 0.27 / 1.267 s.
Against the USNO UT minutes they are 25.17 / 113.63 s. With DE441 supplying
the sky on the library clock the latter pair is 25.15 / 113.65 s. Calendar
precision depends on the clock and publication as well as the positions.

## Inventory

The input state is the index of the supplied private checkout on `master`,
HEAD `bfaba30`. Library revision `4730a62` follows the precision study in
`e21e5af`. No Git writes. The staged provenance files, task brief and the
two draft pages predate my work. No commits or pushes by me.

I took `git log -p` for all 18 paths, attributed lines with `git blame
--contents` on the index text, and compared the producing paths in
`git diff 4730a62^ 4730a62 -- src` with [J](J-combined.md) and
[K1](K1-generator.md), [K2](K2-tests.md), [K3](K3-local-events.md) and
[K4](K4-eclipses.md). The revision attached to a whole file can be a
navigation edit. The per-block revisions matter here. For example, the
3.3.0 planet text includes the `4003ce3` packing work, but predates the
common frame. The constellation text includes `e8bbba7` and `9a3d80c`.
The header definitions in `4730a62` already describe the integrated code.

**Detailed inventory.** [inventory.py](../23-probes/K5/inventory.py)
writes `$O/history.patch` and `$O/claims.tsv`. The latter preserves the
exact original text, line interval and revisions for 1,475 blocks, including
every table row, wrapped paragraph and public header comment, plus headings
and code examples for context. Topic tags locate evidence and candidate
changed paths mechanically. Use the decisions below for the actual dependency
assessment, including unchanged definitions that call changed routines.
Draft denotes text not in HEAD. Locations are **input** lines. The tables
group repetitions of the same claim, including historical comparison columns.
For a row with many numbers, the linked replacement table gives the entire
new column. A retired comparison is not being reasserted.

### Overview, API and engineering

| Input location | Old text or claim | Current text or disposition | Code change and evidence |
|---|---|---|---|
| README 1–22 | “Brown's lunar theory, VSOP87” with fitted constants, optional modules, removed API | Direct solar fit, corrected lunar series, compiled DE441 and Horizons data. Three CMake targets | Sun and Moon changed, J/K1. Module graph unchanged, CMake and exports |
| README 23–56 | “1.58″”, era-specific Moon and Sun figures, USNO minute percentages, lit fraction, GMST bias | [Positions](../../docs/accuracy.md#positions), [almanacs](../../docs/accuracy.md#published-almanacs) and clock tables | Sky and event path changed. GMST formula unchanged. R, W2, A, B and W4 replays |
| README 57–97 | Astro and planet accuracy, house checks, old eclipse misses, sign and station accuracy | Single measured tables for those outputs | Frame and eclipse geometry changed, J/K2/K4. Underlying packed data unchanged |
| README 98–144 | “C++17”, pure C boundary, C++ only, one compiler, no mutable state, test engine and 80,000 comparisons | ABI, ownership and linking unchanged. Compatibility checks restricted to shared arithmetic | Source lists, CMake, exports, K2. Retired historical reachable-code comparisons |
| README 145–195 | Status 0/3/5, time limits, “~250 B”, “≤ ~8 frames”, bitwise parity, “~370 ns”, “~320 ns”, “~123 µs”, 26,872 bytes | Status and limits unchanged. Removed unsupported stack and cross-toolchain assertions. Replaced speeds and size | Recursive interval subdivision and generated tables changed. Core, gates and build results |
| README 196–257 | “~0.7 us”, “~4 us”, direct source list, CMake, tests | Checked C example, compiler commands with source lists, native and export entry points | Calls changed. Build paths verified below |
| README 258–382 and docs/README 1–85 | Layout, roadmap, dates, release state, analysis links, “status-bit cache” | Task-oriented links to the current pages. Historical claims retired | Static file and link checks, no mutable cache in the API |
| architecture 1–54, 134–175 | Two position funnels, vendoring and source lists, consumers | Three layers of entry points, generated data, dependencies and independent modules | J/K1, CMake, sources.sh and exports |
| architecture 55–133, 176–196 | Pure functions, internal iteration, caches, parity and gate claims | Pure functions unchanged. Scanner, limits and checks described without a universal parity guarantee | K2/K3, core and wrappers |
| api 1–51, 240–264 | v2, radians, kilometres, epoch, poles, status, old and new names | [Calling conventions](../../docs/api.md#calling-conventions), all 51 functions. No version chronology or polar altitude shortcut | ABI unchanged, WGS84 changes pole geometry |
| api 52–84 | “unabridged Brown/ILE”, “mean obliquity”, “β ≡ 0”, lunar range, phase labels, age, earthshine, rise windows and scans | Apparent directions, true tilt, geometric reception Moon, retarded Sun, latitude approximation only for phase scalars, inclusive age reset and clipped local windows | J/K3. R, W1, W2, checks and calendar |
| api 85–134 | Clock/chart identity, 77 terms, 3 house systems, offset, node, orbs, eclipse kind, 88 indices, 13 starts | Model-0 Lahiri and node use position nutation. Separate public clock. House and aspect rules and index table unchanged | J/K2/K4, W4/W5, chart.cpp and aspects.cpp |
| api 135–239 | NAIF identifiers, “2.1 MB”, rates, station times and sign accuracy, rounded and raw event examples | IDs, cycle and span rules unchanged. Positions share frame. Measurements in accuracy and performance | J/K2. ingress, rates, cycles and almanac probes |
| mdc.h 4–18, 45–75 | v2 history, approximate −1999 limit, solar radius “~15.7-16.3”, age cost, v1 curve | Exact century interval, fixed 16′ event radius distinguished from distance-based size, complement approximation | ABI and constants unchanged. Directions, age and measured ranges changed |
| mdc.h 77–150 | Airless WGS84, 34′, 30 h, first daily events, strict next, new-moon equality, 45°/90°, 60 s paging, ~27.3 d, equation of equinoxes “≤ ~1.1 s” | Integrated definitions unchanged. Removed one-period and clock bounds. Mean clock uses GMST and longitude | K3 contracts in `4730a62`, W4 and source checks |
| mdc_astro.h 4–44 | 2000B “1.001 mas”, DUT1 “0.9 s”, RAMC and apparent clocks | Explicit 77 linear rows, UTC leaves DUT1, position rotation separate | Clock definition unchanged. Position frame changed, W4, frame.cpp |
| mdc_astro.h 45–130 | Latitude cutoff, 12 cusps, “negative before about 285 AD”, node, 10⁻¹², eclipse IDs, rule order and 65,536 | Dropped approximate zero date. Constants, status, ranges and integrated definitions unchanged | chart.cpp, ayanamsa.cpp, mdc_astro.cpp, K2/K4 |
| mdc_astro.h 131–167 | “1.4 deg a century”, “6.0 to 44.1 deg wide”, 88 indices, 13 names and moving starts | Date-dependent unequal signs, sampled widths on accuracy page. Indices unchanged | J frame, CDS/SOFA check |
| mdc_planets.h 4–28 | System centre offsets “0.1″”, “0.08″”, “~1.2 h”, source size, body codes | Barycentre, interval and light-time requirement without universal estimates. IDs unchanged | Table span unchanged. Earth and position frame path checked in apparent.cpp |
| mdc_planets.h 30–81 | “~0.02″/day”, “0.005″”, “~1.5″/day”, 0.1″ clearance, 1 s tolerance, “a few seconds” | ±1 h rate, 1 s solver tolerance and near-station sensitivity. Cycle semantics and 60 s continuation unchanged | W5 rerun and independent ingress census. Old error estimates fail at conjunction and slow crossings |

### Method pages and bibliography

| Location | Old text or claim | Replacement or unchanged | Evidence |
|---|---|---|---|
| moon-position 1–59, 157–287 | ILE transcription and 17 fitted constants as complete solution, truncated history | Adjusted arguments plus slow residuals and 304 fitted harmonics. Apparent direction, reception range | J/K1, lunar_series.cpp and generated include |
| moon-position 60–108 | “−5.3020° … +5.3033°”, “356 436 km … 406 695 km”, 384400 scale, 1737.4 radius, epoch | Constants and epoch unchanged. Hourly output ranges in accuracy | ranges.txt, positions.txt |
| moon-position 109–156 | No light time, mean tilt, limited horizontal model, age and events | True equatorial tilt, WGS84 pointing, pre-parallax bright limb | J/K3 and W2 |
| sun-position 1–48, 103–198 | Short VSOP87 chain, 11 correction rows, MiniSun history | Direct fit, 216 frequencies, 480 VSOP seeds plus 240 residual candidates in the generator | J/K1 and tools/sunmoon |
| sun-position 49–102 | “0.983247 … 1.016757” au, “latitude is discarded”, 695700 km, 16′ | Updated hourly km and latitude range, internal latitude retained, phase exception. Radii unchanged | solar_series.cpp, core.cpp, ranges, display |
| time-and-coordinates 1–111 | UTC epoch, 64 s, ΔT, present and future offsets, range and local dates | Conversion unchanged. Exact domain, model size vs observed error, no future physical precision assertion | deltat.cpp unchanged since port, utils.h, C04 and USNO |
| time-and-coordinates 112–220 | IAU 1982, “no nutation in obliquity”, legacy rotations, conventions and equation of time | Mean clocks unchanged. Two nutations, FW, true tilt, fitted horizon GAST | J, SOFA W4, frames.cpp, origins.inc |
| phases-and-new-moon 1–44 | Longitude, angular separation, lit and Earth fractions, named stages | Formulas unchanged. Updated direction inputs. Explicit solar-latitude approximation | Pair and PhaseAngleFrom, W2 |
| phases-and-new-moon 45–171 | `abs(lround(4m) % 8)`, 60 s step, drift and backward search | Mean anchor and period unchanged. Integer lunation seeds, 12-step cap, 0.01 s applied correction, at-or-before | core.cpp, J/K3 and W2 reset sweep |
| phases-and-new-moon 172–207 | 8 sectors, quarter identity, odd boundaries, next and paging | Partition and 60 s continuation unchanged. New common refinement | checks.txt, n.stats |
| rise-set 1–76 | Spherical pointing, no solar parallax, day windows | WGS84 for both, fixed-length half-open windows clipped at top | K3, W2 |
| rise-set 77–186 | “Illinois”, coarse steps, 2 s bracket, upper limb and physical limits | Step thresholds unchanged. Curvature subdivision to 0.1 ms, right-endpoint refinement, 48 cap. Distinct spherical event criterion | core.cpp, local.txt, meridian.txt, stress.log |
| moon-days-and-zodiac 1–78 | Hourly walk, “next new moon ≥ dateFrom”, NaN without rise | Count all rises after reset, strict forward 30 h either event, new moon alone starts day 1 | K3, calendar and stress |
| moon-days-and-zodiac 79–162 | “11.76–15.39°/day”, 1 s step, external ayanamsa | 0.01 s correction, fixed and moving targets, Lahiri, 13-sign and planet cases | ranges, A, sidereal and ingress |
| references 1–144 | Astronomy Engine as model, old fit tools, five terms, missing corrections, verification history | Base series credit retained. Primary papers and generator inputs separate from checks | J/K1/K2, actual publications below |
| references 145–249 | Shared full 2000B, clock and position model, packed data, third-party checks | NOVAS coefficients and SOFA implementation, polynomial position variant, unchanged table sources and catalogue definitions | SOFA release, IERS, JPL, K1/K2 and W5 |
| performance 1–188 | Example Sun 305/328 ns, Moon 361/661 ns and all per-call rows | [All 55 workloads, both flags](../../docs/performance.md#native-calls) | bench.cpp rerun. GMST/LMST formulas unchanged, compiled costs rechecked |
| performance 189–295 | 26,872 B text, 9,392 B constants, 40,622 B core WASM, 2,186,562 B full WASM, historical ratios | 38,268 + 28,768 + 304 B native core, 64,419 B core WASM, 2,212,223 B full WASM. All three builds in [linked size](../../docs/performance.md#linked-size) | build.sh and split gate. No old-version comparison carried forward |
### Measurement claims and protected drafts

| Input location | Old text or figure | Disposition and evidence |
|---|---|---|
| accuracy 1–68, 467–580 | History, two surfaces, unmeasured items, limits, internal reproduction | Replaced by reference definitions, explicit exclusions and exact domain. Historical implementation comparisons retired |
| accuracy 69–131 | Sun 1.58″ worst at seasons, Moon 0.81″/0.32″, Moon 10.6 km, Sun 607.6 km RMS, mean tilt | DE full six-hour grid. See positions.txt fields 5, 6, 2, 13–15 and 8–9. Apparent direction plus geometric Moon range. J changes both paths |
| accuracy 132–194 | 545 phases, raw vs rounded 2020–2030, seed and missed-phase discussion | 19,839 USNO minutes, 247,371 DE roots, all octants and resets. A/B/W2 and checks.txt |
| accuracy 195–245 | Five places × eight dates, “mean” and “worst” per direction | Rechecked the 142 timed entries, added 2,118 printed comparisons plus full 45° and rotating-site sweeps. W1, B, K3 |
| accuracy 246–294 | 0.228 pp against compatibility engine, scaled age comparison, “±3–7 min”, old ingress and limb | R/W2 positions, DE and Horizons display tests, resets, new local tests, independent ingress. Old-engine accuracy claims retired |
| accuracy 295–378 | “+5.87 s”, future seconds from fixed leap count, annual exact-minute figures | ΔT code unchanged. Observed C04 errors and model sizes separated. USNO residuals for 1700–2100 use the new events |
| accuracy 379–466 | Old mean tilt, no solar parallax, spherical lunar pointing, 2 s/1 s/60 s stopping rules | WGS84 and true tilt, rotation and horizon model, separate numerical stopping rules. J/K3 and direct code inspection |
| accuracy 581–689 | “≤ 7.4e−15″”, “41 instants”, sparse angles and nodes, house software, two lunar canon cases, old zodiac frame | SOFA daily and five-day tests, all USNO dates, 4 IAE issues, 775 historical cusp readings plus reverse geometry, all reachable canon events, annual and daily frame checks. K2/K4, W3–W5 |
| accuracy 690–860 | Astrometric sample every 97 days, apparent modern longitudes, 91,191 turns, 45,591 cycles, 137 Horizons stations, six RA stations, 2,276 sign changes, frame adjustments and station clearances | Replaced with apparent positions in the matched frame, rates, reference turns, complete cycles and all sign changes including Chiron. 4,794 printed RA entries checked separately. Old hidden-disc and hourly-fit diagnostics not treated as physical accuracy. R, W5, K2 |
| conventions 1–90 | “5-term”, full 2000B planets, exact derivative, “no authority publishes cusp tables” | **Reviewer**. Use polynomial position nutation, finite differences and the distinction between printed historical tables and authoritative geometry. Body codes, houses and aspect rules remain |
| conventions 91–173 | No lunar light time, “equivalent topocentric” threshold, fixed catalogue, widths, sectors, radii | **Reviewer**. Apparent Moon, reception range, spherical event threshold vs WGS84 pointing, moving FW starts. The 13-sign definition uses zero latitude even for the Sun. Avoid guaranteeing identical true constellation at a boundary |
| conventions 174–250 | UT minute claimed through 2055, “not sub-second”, no topocentric position, two old nutations, search range generalization | **Reviewer**. Use observed distribution, TT distinction and API-specific range rules. Keep epoch, time and input units. Remove obsolete section numbers |
| sources 1–121 | 51-term Sun, 11 rows, 17 Moon constants, no parallax, 2026 three-place and 2020–2030 position figures | **Reviewer**. Solar direct fit, lunar series + residual, Horizons and DE separately, WGS84. Use accuracy positions and local pointing. 0.1 s NASA fit-data claim superseded by C04 |
| sources 122–217 | 5 largest terms, 41 clock samples, 545 phases, 93%, 32 s local, 74.3% seasons, 1935 partial missing | **Reviewer**. Replaced evidence in clock, publication and eclipse tables. Both clocks are separate from position nutation. 1935 is returned |
| sources 218–310 | Chiron span, station samples, 442/1,766 Moon signs, no IAE sign test, 5.3″ node and 0.27″ frame gap | **Reviewer**. Body codes and nominal span unchanged, need light time. Full runs and IAE print comparisons, true node 1.356 / 8.653″, common position nutation |
| sources 311–347 | “within 0.64″”, exact 13-crossing claim, FK4 interpretation | **Reviewer**. Direct CDS geometry and FW rotation tested. No FK4 accuracy inference. Zodiac is defined on the ecliptic |
| sources 348–462 | Suggested public statements, old VSOP theory and cost projection, GMST horizon, hard clock forecasts, legacy generators | **Reviewer**. Avoid blanket claims for civil instants and unmodelled orbit uncertainty. Use tools/sunmoon, tools/planets and new benchmark. No hypothetical table-cost claims |

## Measurement results and reproduction

### Inputs

Run from the copy in Bash with `S` the scratch directory holding the shared inputs and
`O=$S/K/K5`. Shared inputs were read only. I made no new almanac queries.
The [DE441 description](R-chain.md) gives record layout, download details and
the Horizons validation. Records 125225–182977, 470,340,432 B, SHA-256
`e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b`.
The SOFA C 2023-10-11 archive SHA-256 is
`375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538`.
`t_sofa_c` passed. I used the pinned build and release sources. Cache
provenance, collection dates, individual URLs, sizes and digests are in
[B](B-usno.md), [D](D-naoj.md), [E](E-houses.md),
[W1](W1-local-events.md), [W2](W2-sky-and-display.md),
[W3](W3-eclipses.md), [W4](W4-clock-and-almanacs.md) and
[W5](W5-rates-cycles-constellations.md). Specific inputs include the W2
root list, W3 reference (SHA-256 `c07d180cd94506f92182957be2aa2cedee38735ec2dd472a6c46104d24c78775`),
W4 USNO, IAE, C04 and term extracts, R Chiron observations, J events 0/3/4,
the CDS VI/42 and VI/49 data in `$S/../iau` and the USNO JSON in B and
the repository's test cache. [K1](K1-generator.md) identifies the three fit inputs.

### Commands

These commands regenerate outputs in the designated scratch directory.
The two scripts with suffix `.sh` are Bash scripts. Python 3.12 with NumPy,
lxml and requests suffices for the cached comparisons. SOFA is linked
only to probes. The measurement programs use Clang C++17 at -O3 with
assertions enabled. Benchmark flags and gate commands differ as shown in
[build.sh](../23-probes/K5/build.sh).

```bash
export S="$TMPDIR/p23"
O=$S/K/K5
P=_analysis/23-probes/K5
python3 -B "$P/inventory.py" "$O" > "$O/inventory.log"
bash "$P/run.sh" init
bash "$P/run.sh" events cycles positions display phases clock eclipse usno
bash "$P/run.sh" calendar meridian extended chiron ranges relative ra tables lists
python3 -B "$P/stress.py" "$S" > "$O/stress.log"
python3 -B "$P/reduce.py" "$O" > "$O/summary.txt"
bash "$P/build.sh" gates size bench > "$O/gates.log" 2>&1
python3 -B "$P/verify.py" "$O"
```

The scripts are designed for this shared cache layout. They do not download
missing inputs. `calendar` supplies the private grid used by `lists`. `events`
provides the timing binary and roots. `cycles` writes the independent station
list used by `extended`. `usno` builds the shared object used by `stress.py`.
I also ran a first timing pass, preserving `first-O2.txt` and `first-Os.txt`.
The documentation uses one complete repeat of both binaries, with no
per-case selection across runs. Some light checks and the range scan ran
during the repeat. The per-binary statistic is the harness minimum.
I ran `verify.py "$O" --exact` against the retained measurements. Omit
`--exact` after a fresh benchmark because wall-clock results vary.

### How to read the output

[accuracy.md](../../docs/accuracy.md) and [performance.md](../../docs/performance.md)
are the results tables of this report. Each row there gives the applicable
reference, N, RMS and absolute extreme or the actual size/timing statistic.
Signed extrema, dates, means and era bins are in the raw files when the
underlying probe emits them. `reduce.py` pools sums of squares and counts,
never era RMS values. The following crosswalk identifies the individual
calculations and noteworthy results.

| Probe and private output | Reference, domain and method | Result |
|---|---|---|
| R/measure → positions.txt | Full −40…+10 centuries at 6 h. DE441 + SOFA 06A. Compare fields 5/6/2 for apparent Moon plus reception range, 13–15 for Sun, 10 × (id+1) onward for planets. Relax only the internal two-path range equality to 0.1 m | N 7,305,001 each, λ RMS / worst in ″ Sun 0.01097 / 0.05573, Moon 0.1453 / 1.0974. Moon range 0.187 / 1.134 km |
| ranges.txt | Hourly output extrema over the full API interval, with the matched-sky checks in positions.txt. Speeds are one-hour changes expressed per day | N 43,830,001 positions, 43,830,000 steps. Moon 11.7573…15.4021°/day. Sun 0.95016…1.02272°/day |
| W2 → h.stats, r.stats | K3 adaptation uses actual HorizonFrame, permits rounding between two lunar distance paths, and reconstructs WGS84 by vector subtraction. Five-site comparison at matched TT and UT1 | Daily DE N 1,826,251, sky distance in ″ Moon 0.161 / 1.123, Sun 0.0117 / 0.0562. Q4 N 151,887 each, 11.52 / 66.05 and 11.54 / 64.57. Q10 illumination N 69,980, 0.00168 / 0.00254 pp |
| A → walk0…9.txt, events.md | Continuous API searches, independent TT roots including moving B1875 boundaries. Full range | 247,371 phases, 0.282 / 1.847 s. Sun / Moon 30° N 60,001 / 802,112, 0.27 / 1.305 s and 0.26 / 1.632 s. 13-sign N 64,999 / 868,954, 0.27 / 1.310 s and 0.26 / 1.698 s |
| checks.txt, n.stats, i.stats, sidereal.txt | Actual next-octant calls and W2 labels, resets and age. Sidereal reference removes the SOFA nutation and pA plus 85,885.53″. Full range | 494,741 octants 0.284 / 1.847 s. 61,843 ages 0.302 / 1.847 s. Sun and Moon sidereal N 59,999 and 802,110, 0.266 / 1.299 s and 0.262 / 1.701 s |
| local.txt and local2.log | W1 extremum scanner extended across 5,000 rotating weeks, 19 latitudes including ±85°. Use geometric lunar range in the independent W1 grid, preserving the apparent direction. Same UT1 and model TT | 665,000 site-days, all 2,660,000 presence flags agree, RMS and worst 0. At year index 269 and 55° N the library placed a rise 0.029 s before the reset, DE 0.254 s after. Query day 21 vs 22, N 95,000, RMS 0.00324, worst 1 |
| meridian.txt and stress.log | J continuous 45° N events, public calls with supported start and result. W1 cached S control with W resets, annual replay at noons and near boundaries | Full lunar-day starts N 1,826,221, 0.05675 / 1.847 s. Annual day count N 2,269,266, 40 off by one, RMS 0.00420. All 12,146 reset-only selections correct. S uses W1's original lunar range convention |
| W5 → rates.txt, cycles.txt, nodes.txt, chiron.txt | Five-day DE / Horizons track, independent derivative brackets and 06A shadow roots. Chiron comparison further sampled every two days on the nominal solution. Use station, pre, retro, direct and post, not the 2000B control | 92,818 station instants 7.57 / 88.55 s, 46,401 complete cycles. Chiron N 164,359 λ 0.00123 / 0.00961″. True node N 365,250, 1.356 / 8.653″. Do not mix rate and position units in W5 totals |
| ingress.txt, ingress2.log, frame.log | Use independent turns to partition monotone arcs and cap interior steps at 40 d. Check every returned sign and direction and recompute each root from the independent sky | Full N 189,170, 2.220 / 281.594 s. Venus worst 1206-09-22, 0.152″ difference at 46.91″/day. Minimum observed station clearance 0.270″ Saturn. Repeated with uncapped clearance diagnostic, identical timing rows |
| frame.txt, sofa.dat, checks.txt, houses.csv and dalton.log | W4 daily clocks and intersections, five-day nutation, aspects, reverse Placidus, Porphyry and Whole Sign, 50-day CDS test. Added every latitude on Dalton p. 51, column 2, PDF p. 99, LST 18:04:22 | Δψ position vs 06A N 365,251, 0.000609 / 0.00329″. 365,251 aspect decisions all correct. 775 printed cusps 3.014 / 17.106′. Worst 56° N house 2 printed Taurus 23.8°, computed 23.5149° |
| B/events.csv, published2.txt, seasons.dat, ra.txt, relative-de.txt | USNO, NAOJ, IAE, IERS. Parser details below | 120,002 NAOJ terms 17.321 / 30.737 s, vs DE on the same print 17.319 / 30.000 s. 4,794 RA stations 18.20 / 55.63 s. Full 134,375 Sun–planet angular crossings vs independent TT 0.603 / 9.951 s |
| W3 → after.api, published2.txt | Public enumeration byte-identical to K4. Reapply W3 physical thresholds on cached DE441 series and join NASA and NAOJ by lunation. Count unlike kinds in peak residuals | Canon overlap DE solar N 11,897, 0.306 / 1.512 s, lunar N 12,067, 0.295 / 1.606 s. One kind each, zero occurrence differences |

### Published rows and clocks

- USNO uses B's cached minute rows. Column 1 is library minus print, column 2
  is DE on the same UT model minus print. The new almanac probe brackets
  near each paired local crossing with the stated spherical thresholds.
  `same` in B/events.csv is nearest-minute equality. For USNO sidereal,
  W4's cached table contributes only epochs, longitudes and published
  values. I recomputed all four clocks. W4's treatment of the four date
  mislabels is preserved. C04 supplies DUT1. The error is model minus
  (TAI − UTC + 32.184 − DUT1).
- NAOJ terms use all 120,002 eligible W4 rows. D's TT, default UT and Pluto
  tables supply only the published epochs and keys. D/events recomputes library
  roots and the full A/timing replay supplies the matched DE roots. Columns 0, 1
  and 2 are library minus print, DE minus print and library minus DE.
  For occulted relative angles A uses the Horizons suppression convention,
  while planet positions and station tests use the library's through-disc
  bending convention. The full relative-angle sweep uses D's daily brackets.
  Right ascension has its own test on the 4,794 stationary rows. It rotates
  the apparent positions, takes the ±1 h rate on paired segments and
  brackets the reversal independently for DE. No RA result is attributed
  to `mdcNextPlanetStation`.
- W2 checks the actual sector transitions for IMCCE and NASA, including all
  printed primary phases in range. `list` is print converted to TT minus
  DE. `edge` is the library label transition minus that TT. `ut` is the
  direct NASA minute residual. The independent all-octant test uses the
  event API. General clock conversion, mixed calendars, annual ΔT precision
  and pre-1961 OPALE UTC are documented on the accuracy page.
- IAE uses W4's page transcriptions, retaining repeated calendar rows.
  The Moon entry with no hour (code 99) is excluded from all public time
  statistics. Use the `readable` and `screened` rows. The screening mask is
  independent of the library longitude, within 60 s of the DE apparent
  crossing on the model clock. The 25-row offset in the 2026 issue is
  reported first in the unfiltered true-ayanamsa result.
- NASA canon TD is compared at TT to the precision printed. NAOJ eclipse
  times use the UT clock. The DE control subtracts the same ΔT evaluated
  at the paired library peak. W3's mode 0 uses light-time ranges. The
  0985-07-20 solar boundary and 1553-07-25 lunar radius case are explained
  in K4. For diagnosis the table keeps both catalogues' disagreements.
- Example attribution for the broadest USNO era, 2056–2100 within the
  401-year run, N 2,227. The library gives mean −44.11, RMS 53.04 and
  worst −113.63 s. With a DE sky the same clock gives −44.05, 52.99,
  −113.65 s. The printed rows cannot identify USNO's private model or
  separate all ephemeris and rounding terms.

### Publications checked

I checked [IAU 2000 B1.6](https://www.iau.org/static/publications/ib88.pdf#page=19)
and [2006 B1](https://www.iau.org/common/Uploaded%20files/IB99.pdf#page=12)
in the IAU bulletins, the P03 equations in
[Capitaine, Wallace and Chapront](https://www.aanda.org/articles/aa/pdf/2003/48/aa4068.pdf#page=15),
[IERS chapter 5](https://iers-conventions.obspm.fr/content/chapter5/icc5.pdf)
eqs. 5.40 and 5.43, [Wallace and Capitaine](https://syrte.obspm.fr/iau2006/aa06_459.IAU06prec.pdf)
for the origins procedure, the official [SOFA C release](https://www.iausofa.org/2023-10-11c)
including its local `pfw06.c`, `nut00b.c` and `nut06a.c` and
[Park et al.](https://ssd.jpl.nasa.gov/doc/Park.2021.AJ.DE440.pdf)
for the distinction between the DE440 and DE441 integrations. The
[public bibliography](../../docs/references.md) also links the actual
catalogues, JPL data, USNO definitions and NASA publications. The
2000B clock uses the SOFA fixed offsets, and the IERS arguments plus the
2006 adjustment on the same rows are a library approximation, not a
separate IAU standard. I kept Globa's bibliographic references only.

## Gates and build evidence

| Check | Result |
|---|---|
| `bash tests/run_tests.sh` | 177 passed, 245,089 assertions, native.log |
| `bash tests/check_exports.sh` | C11 for all headers, exact 28 core exports, optional modules each with core alone, exports.log |
| Private `EM_CACHE` and `bash tests/check_wasm_split.sh` | Both core binaries byte-identical at 64,419 B. Full 2,212,223 B, split.log |
| Emscripten test build and Node | 177 passed, 245,077 assertions, web.log |
| NDK 28.0.13004108, API 21 | arm64 and x86_64 compile with C++17, no exceptions and strict warnings. Both shared objects link, arm64 test PIE links. No device run |
| README example and demo | C11 example linked with C++ core, printed cycle 0.842, lit 23.0%, age 24.56 days. Direct demo and Android SDK CMake 3.31.5 build/demo ran. CMake warns about future removal of compatibility below 3.10 |
| Documentation | `verify.py` checks all 51 API names, protected index files, link targets and anchors, Markdown table shape, unchanged header code and all 110 timing cells. `git diff --check` clean. Own probes pass C++17 strict syntax checks with generated private adapters |

Native core subtotal 67,340 B = 38,268 + 28,768 + 304. With astro 95,916 B,
all modules 2,212,332 B. Corresponding WASM files 64,419, 93,359 and
2,212,223 B. Compared with the pre-candidate budget bases, core growth
is 31,136 B native and 23,797 B WASM. **K5 delta from the supplied
library is zero bytes**. No timed code changed, so there is no per-call
implementation delta. Measured on arm64 Apple clang 21.0.0, minimum
of seven 20,000-call batches per case with 2,000 warmups. At -O2 / -Os
the Sun was 500.367 / 480.354 ns, Moon 677.737 / 981.850 ns, phase
4.386 / 5.609 µs and lunar-day count 107.087 / 141.283 µs. The benchmark
labels “bisect” and “hourly walk” describe neither current algorithm.
I dropped those suffixes in the table and left the harness alone.

## Open questions and limits

1. **Reviewer drafts.** The two files above still assert the old models and
   contain obsolete numbered cross-references. They were explicitly excluded.
   Their publication needs the reviewer's pass. I also left generator readmes,
   tests, implementation comments and contribution rules outside the edit set.
2. **Published samples.** I used the complete cached phase and season series
   from USNO, NAOJ terms, IMCCE and NASA phase lists, both eclipse catalogues,
   all available IAE issues and all USNO sidereal dates. The NAOJ phase and
   planet cache has 296 years, plus 19 Pluto editions. The direct USNO local
   and Horizons site queries are finite samples. I extended coverage with
   independent full-domain DE events, the full cached RA set, the additional
   USNO daily fixtures, annual event stress tests and new rotating latitude
   grids. I did not acquire every uncached annual NAOJ phase/planet table
   or every possible site-day. The printed Dalton sample adds a complete
   column but remains a sample. No global maximum is inferred from a grid.
3. **Primary texts.** The IAU resolution, IERS standard and release source
   establish the 2000B calculation. I verified the authors, volume, pages
   and model description against the [publisher's article and abstract](https://link.springer.com/article/10.1023/A:1021762727016).
   The detailed algorithm check used the official SOFA code. The complete
   journal text was unavailable. I used the existing source reviews for the lunar
   series attribution and Globa editions. I make no exact transcription
   claim against either book. Dalton is a historical comparison only,
   not an authority for physical accuracy.
4. **No observable precision claim** for an extrapolated UT clock, actual
   local visibility, Chiron's physical orbit centuries from observations,
   whole-sky FK4 conversion, or an exact-centre substitution for system
   barycentres. Apparent solar latitude is carried in the horizon path but
   omitted in the phase triangle. The reference behind the planet-rate
   peak is sensitive to derivative step near the solar deflection limiter.
   The 47.53″/day difference is a measured method comparison.
5. The shared input paths and old probe programs are research dependencies.
   A stand-alone public regeneration tool exists for the fits. No separate
   public download-and-replay package for these private caches was added.
   The report distinguishes measurement scripts, inputs and public methods.
