# W3 · Which eclipses occur, and what kind are they?

17 December 2026 · library 3.3.0 at `21337aa` · [probe](../23-probes/W3/) · [input manifest](../23-probes/W3/downloads.tsv)

## What this means

For a calendar, the most consequential error is a missing event. **Seven solar partials and three lunar penumbrals are missing** against an independent DE441 calculation using the canon’s conventions. The two apparent extra lunar eclipses compared with NASA are real under that model. Every reachable event that the library reports clears the independent occurrence threshold.

| Reference and range | Body | Listed | Paired | Missed | Extra | Different kind | Beyond last answer |
|---|---|---:|---:|---:|---:|---:|---:|
| NASA −1999…3000 | Solar | 11,898 | 11,890 | 7 | 0 | 7 | 1 |
| NASA −1999…3000 | Lunar | 12,064 | 12,062 | 0 | 2 | 5 | 2 |
| DE441, same years and canon conventions | Solar | 11,898 | 11,890 | 7 | 0 | 5 | 1 |
| DE441, same years and canon conventions | Lunar | 12,069 | 12,064 | 3 | 0 | 4 | 2 |
| NAOJ, first valid query through 2999 | Solar | 11,899 | 11,892 | 7 | 0 | 81 | 0 |
| NAOJ, first valid query through 2999 | Lunar | 12,181 | 12,066 | 115 | 0 | 45 | 0 |

- **The seven solar misses are different sets.** DE441 drops NASA’s −1838-04-04 and adds −742-11-28. NAOJ agrees with DE441 on both. In 1900…2099 the one solar miss is 1935-01-05. The penumbra overlaps Earth by 4.49 km. The library’s calculation puts it 4.21 km clear.
- **Kind agreement with NASA** is 11,883/11,890 solar (99.94%) and 12,057/12,062 lunar (99.96%) on paired events. Among the 21 reachable NASA disagreements about occurrence or kind, DE441 with the stated thresholds favours NASA in 12 and the library in 9. Both sources also agree on seven results that DE441 changes, two solar and five lunar.
- **NAOJ’s list is consistent with different conventions.** A larger lunar shadow reproduces the complete lunar list. A larger lunar disc and the treatment of the ends of the central path account for most solar differences. The [NAOJ section](#naoj-as-a-second-authority) separates published definitions from inferences.
- **Peak times are much closer to DE441 than the oldest NASA dates suggest.** In TT, over the canon years, library minus the independent apparent-place peak has RMS 3.70 s solar and 3.72 s lunar. The worst offsets are +15.02 s and −17.43 s. Applying a time correction to make the ancient peaks agree with NASA would move them away from DE441.

[Method](#method-and-limits) · [Solar decisions](#solar-decisions) · [Lunar decisions](#lunar-decisions) · [Counts](#counts-by-era-and-kind) · [NAOJ](#naoj-as-a-second-authority) · [Times](#time-of-greatest-eclipse) · [Inputs](#inputs-and-reproduction)

## Method and limits

**Public calls.** Starting at −40 Julian centuries in engine seconds, [public.cpp](../23-probes/W3/public.cpp) calls [`mdcNextSolarEclipse` and `mdcNextLunarEclipse`](../../src/mdc_astro.h#L113-L114) separately. It checks status, strict order and kind, then continues from peak + 60 s through the first answer beyond +10 centuries. A second query at exactly the upper limit returns that same last answer for each body. One second later the call rejects the input. The normal build uses the full source list. A second build includes [the implementation](../../src/astro/eclipses.cpp) unchanged in the probe’s translation unit to inspect the private distances. Their 23,960 public output rows compare byte for byte. A separate local minimization on all retained syzygies reproduces the public kinds, including absences, inside the query range.

**Boundaries.** The valid engine interval maps to JD UT 990544.999259… through 2816794.999259…, or −2001-12-19 through 3000-01-08 on the catalogues’ mixed calendar. Three returned events of each body precede NASA’s start. The last valid calls reach the total solar eclipse on **3000-04-26** and the penumbral lunar eclipse on **3000-05-10**. NASA’s remaining three events are unreachable because the query would have to follow those peaks. Both DE441 and a private geometry check agree with the listed kinds.

| TT date | NASA | Independent result | Reason absent from the API enumeration |
|---|---|---|---|
| 3000-10-05 | Lunar Ne | Penumbral | Second lunar event after the limit |
| 3000-10-19 | Solar H | Hybrid | Second solar event after the limit |
| 3000-11-04 | Lunar N | Penumbral | Third lunar event after the limit |

**Matching and clocks.** Year zero is 1 BCE. Dates use the Julian calendar through 1582-10-04 and Gregorian from 1582-10-15. Tables use NASA’s TT date where present and the independent TT date otherwise. Annual bins use that date. I keyed each event by body and nearest lunation to JD 2451550.1 with period 29.530589 d, subtracting half a cycle for lunar eclipses. Every NASA lunation number checks, as do the consecutive catalogue numbers and the NAOJ page and row counts. Every entry lies within 0.08 cycle of its key. Each source contributes at most one row per key. All NASA and NAOJ entries have an independent minimum within 400 s TT and 0.55 d of the printed UT minute respectively. No time residual cutoff selected the pairs. The NAOJ UT calendar day differs from the TT label for 1,658 solar and 1,694 lunar entries.

**Independent search.** [reference.cpp](../23-probes/W3/reference.cpp) uses [R’s validated chain](R-chain.md) read-only. No library positions, times, filters or catalogue seeds enter the search. I solved 61,858 new moons and as many full moons, with guards on both ends. At each TT trial R evaluates DE441 at TDB, iterates light time and uses SOFA for apparent geocentric directions, distance from the light-time vector and the true equator of date. Solar distance is from Earth’s centre to the Sun–Moon line. Lunar distance is from the Moon’s centre to the Sun–Earth line. I minimized squared perpendicular distance in space. Greatest eclipse need not coincide with syzygy, maximum duration, or local noon.

The largest final longitude residual at syzygy was below 0.000000005°. A second finite-difference step at the peak checked the stationary time to 0.003 s. No latitude filter was needed. The peak was within 0.02352 d of syzygy in every case. A conservative envelope of 1.03 × (1 + 111 × Moon distance / source distance) + 0.273 was below 1.621 Earth radii throughout, using Moon–Sun distance for solar and Earth–Sun distance for lunar events. I kept all 26,260 minima within 1.7 equatorial Earth radii for the cone tests. This includes near misses. I also solved with R’s geometric Moon, retaining the apparent Sun, to match the library’s position convention. These are geometric comparisons under specified radii. They cannot establish the exact historical lunar limb, terrestrial atmosphere or visibility from a named location.

**Key.** M is the library, N in a source heading is NASA, J is NAOJ, R is the independent sky and D its classification under the canon thresholds below. In a kind column N means penumbral, P partial, A annular, T total, H hybrid and a dash no event. NASA suffixes qualify a kind. For example T− and A+ are noncentral events, H3 begins annular and ends total, and b/e flag series boundaries. I retained the suffix in the decisions and compared only the public kind.

## Solar decisions

[NASA’s solar key](https://eclipse.gsfc.nasa.gov/SEcat5/SEcatkey.html) and [canon §1.5](https://eclipse.gsfc.nasa.gov/5MCSE/5MCSE-Text11.pdf) distinguish exterior from interior contacts. I used the library’s Earth equatorial radius **a = 6378.137 km**, flattening **1/298.257223563** and Sun **959.63″ × 1 au in radians** (695991.756 km). Both M and D use NASA’s Moon/Earth ratios **0.2724880** for the penumbra and **0.272281** for the umbra and antumbra. A single cut on gamma, for example 0.997, cannot decide the kind. A cone can reach the limb even when its axis misses.

[geometry.py](../23-probes/W3/geometry.py) projects the shadow axis onto a plane through Earth normal to the axis. In units of a, let q = (x,y) be that projection, z positive sunward, δ the axis declination, r the Sun–Moon distance and Z the Moon’s axial coordinate. For solar radius S and lunar radius k, sin f₁ = (S+k)/r and sin f₂ = (S−k)/r. Penumbral radius at Earth is k sec f₁ + (Z−z) tan f₁. Signed umbral radius is k sec f₂ − (Z−z) tan f₂, negative for the antumbra.

- **Pen / Core.** For a cone of radius b + cz and outward plane normal n = (cos v, sin v), the support of the ellipsoid plus cone, less the axis projection, is `b + √(1+c²−e²(cos δ sin v + c sin δ)²) − q·n`, with e² = 2f−f² for flattening f. Minimize over v, then maximize over the nearby times. Positive means contact. Test the penumbra for any eclipse, and the larger of the signed umbral and antumbral overlaps for noncentral T/A. Zero is tangency. The global test uses the smooth ellipsoid, without refraction or a terrain profile.
- **End / Max.** On a central track solve the line–ellipsoid intersection at both limiting times and on the sunward surface in between. A change of sign gives H. End is the smaller signed radius at the path limits, Max the largest on the track. A positive End gives T, a nonpositive Max gives A. The peak date itself can miss the largest radius. Five independent samples over ±3 hours interpolate the plane coordinates. At +45 min the held-out x and y errors were each below 1 m. The projected ellipse is `x² + y²/(1−e² cos²δ) ≤ 1`.
- **M versus F.** M stretches the entire Sun and Moon vectors along the pole to make Earth spherical and then compares the stretched axis offset with a plus the computed cone radius. It tests centrality at peak, and radius sign there and at both ends. Stretching a near-polar offset of 1.55a also stretches the portion outside Earth. The circular cone does not undergo that same transformation. **F** reruns the independent ellipsoid test with M’s own positions. **B** runs it with NASA’s published Besselian elements. This separates position differences from the limb approximation.

Every solar disagreement between M, NASA and D is below, including shared errors. All margins are signed km for the indicated test. The M column gives the actual classifier’s test, so Max there is its peak value. B and D use the full track. The decision names the source supported by D on the stated model.

| TT date | M | NASA | J | D | Test | M km | B km | F km | D km | Decision and cause |
|---|---|---|---|---|---|---:|---:|---:|---:|---|
| -1838-04-04 | – | Pe | – | – | Pen | −10.363 | +0.142 | +0.632 | −11.862 | M. NASA’s printed 0.0000 hides a slight overlap. DE441 moves the axis out. M’s stretch happens to suppress a positive F. |
| -1643-05-07 | A | P | A | A | Core | +13.230 | −1.092 | +13.528 | +7.309 | M. The DE441 axis is farther in than NASA’s. Antumbra reaches Earth. |
| -1585-03-28 | T | P | P | P | Core | +1.692 | −13.196 | +2.011 | −5.702 | NASA. M puts the axis too far in. Only the penumbra reaches Earth. |
| -927-11-04 | P | P | T | T | Core | −0.687 | −3.169 | −0.552 | +0.595 | J. Both other position sets miss the umbral edge. |
| -915-02-28 | P | T− | P | P | Core | −4.662 | +1.495 | −4.497 | −2.212 | M. The noncentral umbra clears Earth with DE441. |
| -839-07-26 | P | T+ | P | P | Core | −1.524 | +0.739 | −1.232 | −2.455 | M. NASA’s northern umbral overlap disappears with DE441. |
| -742-11-28 | – | – | P | P | Pen | −8.967 | — | +1.523 | +1.866 | J. Stretch loses an overlap even on M’s positions. NASA has no row or elements. |
| -379-05-13 | T | H3 | T | H | End | +0.0074 | −0.0182 | +0.0075 | −0.0201 | NASA. M’s positions lose the annular start by metres. J’s larger limb also gives T. |
| 1175-10-16 | – | Pe | P | P | Pen | −1.604 | +7.575 | +9.434 | +7.892 | NASA. Stretch suppresses a partial. |
| 1512-04-16 | – | Pb | P | P | Pen | −10.623 | +1.148 | −0.363 | +0.894 | NASA. Stretch and an outward position error both matter. |
| 1639-01-04 | – | Pb | P | P | Pen | −8.119 | +3.542 | +1.941 | +3.325 | NASA. Stretch suppresses a partial. |
| 1935-01-05 | – | Pe | P | P | Pen | −4.208 | +4.453 | +5.307 | +4.491 | NASA. Stretch suppresses the printed 0.0013 partial. |
| 2485-12-07 | P | A+ | P | A | Core | −0.729 | +0.768 | −0.178 | +0.456 | NASA. M’s positions fall just outside even after removing stretch. J’s larger limb shrinks the antumbra. |
| 2883-08-23 | – | Pb | P | P | Pen | −5.329 | +3.523 | +4.006 | +3.987 | NASA. Stretch suppresses a partial. |
| 2893-12-29 | – | Pe | P | P | Pen | −0.396 | +10.970 | +10.112 | +10.479 | NASA. Stretch suppresses a partial. |
| 2931-12-30 | H | A | H | A | Max | +0.0148 | ≈0 | +0.0454 | −0.0038 | NASA on the adopted radius. Metre-scale position and radius sensitivity. |

**Precision of the verdict.** The Besselian replay gives NASA’s label on 11,897 of 11,898. On 2931-12-30 the rounded elements give −30.7 m at greatest eclipse and a maximum within 0.02 m of zero, too close to certify a sign from those coefficients. With DE441 the nominal maximum misses by 3.8 m. Using sin(959.63″) × au for the Sun changes this to +2.5 m and H. This is the only solar D label changed by that radius test. Changing just the apparent Moon to the geometric Moon changes only **0985-07-20**, from T (+3.0 m at the limiting end) to H (−1.5 m). No claim about actual mountains or valleys follows from these signs.

**Practical improvement.** The F calculation reduces the seven misses against D to one (1512) but introduces the −1838 extra and changes −1577-03-30 from correct P to marginal T (+0.011 km versus D −8.535 km). It leaves six kind differences. That is eight occurrence or kind errors versus twelve today. Using only F’s outer contact test while keeping M’s interior tests would leave seven errors (one miss, one extra and five wrong kinds). That narrower change warrants a separate size and speed trial. No library variant is shipped or benchmarked here.

## Lunar decisions

[NASA’s lunar canon](https://eclipse.gsfc.nasa.gov/5MCLE/5MCLE-Text10.pdf) uses k = **0.2724880**. M uses **0.2725076**, increasing the Moon’s radius by 0.125 km. Both use the [Danjon enlargement](https://eclipse.gsfc.nasa.gov/LEcat5/shadow.html). With horizontal parallaxes pₘ, pₛ and solar semidiameter s, the penumbral and umbral radii are **1.01 pₘ + pₛ ± s**. The factor combines a 1/85 atmospheric increase and a mean oblateness correction of about −1/594. It multiplies lunar parallax alone.

Let δ be the angular separation from the antisolar axis, m the lunar semidiameter, and p and u the shadow radii. Penumbral magnitude is (p + m − δ)/(2m) and umbral magnitude U is (u + m − δ)/(2m). Penumbral magnitude must be positive for any eclipse, U > 0 starts partial and U ≥ 1 gives total. The three signed margins **Pen**, **Umb**, **Full** are p + m − δ, u + m − δ, u − m − δ, multiplied by lunar distance in km. **I** uses the independent apparent sky with M’s lunar k. NASA U is printed to four places. A dash in U means NASA lists no eclipse.

| TT date | M | NASA | J | D | Test | NASA U | M km | D km | I km | Decision and cause |
|---|---|---|---|---|---|---:|---:|---:|---:|---|
| -1953-12-23 | N | Nx | P | P | Umb | −0.0030 | −0.884 | +1.755 | +1.880 | J. M and NASA both put the Moon outside the umbra. DE441 reaches it even with Danjon. |
| -1915-06-28 | – | – | N | N | Pen | — | −0.534 | +0.802 | +0.927 | J. Both others miss a shallow penumbral entry. |
| -1633-05-02 | – | – | N | N | Pen | — | −0.879 | +4.497 | +4.622 | J. Both miss it. M’s axis distance is about 5.4 km too large. |
| -1489-07-28 | P | N | P | P | Umb | −0.0010 | +5.184 | +3.308 | +3.433 | M. NASA’s axis distance is about 7.1 km larger than R’s. |
| -1293-01-24 | N | – | N | N | Pen | — | +2.183 | +2.293 | +2.418 | M. The extra penumbral event clears the stricter radius test. |
| -964-05-14 | – | – | N | N | Pen | — | −0.352 | +0.800 | +0.925 | J. An outward position error hides the graze in M. |
| -860-04-06 | P | Nx | P | N | Umb | −0.0010 | +4.028 | −0.261 | −0.136 | NASA under Danjon. M places the Moon too close, and J’s enlarged umbra reaches it independently. |
| -838-02-03 | N | N | P | P | Umb | −0.0005 | −0.318 | +1.154 | +1.279 | J. Both other position sets miss the umbral edge. |
| -729-03-30 | N | – | N | N | Pen | — | +3.684 | +0.739 | +0.864 | M. DE441 confirms the extra penumbral entry with less clearance. |
| -519-05-15 | N | P | P | N | Umb | +0.0004 | −0.068 | −1.139 | −1.014 | M. NASA places the Moon closer. J’s wider umbra independently gives P. |
| 0767-04-19 | P | T | T | T | Full | 1.0002 | −0.684 | +0.525 | +0.399 | NASA. M’s offset leaves part of the Moon outside. Both k choices on R give T. |
| 1553-07-25 | N | P | P | N | Umb | +0.0001 | −0.484 | −0.088 | +0.037 | M on the canon k. On M’s own k the DE441 answer is P. Radius and small position or shadow-model differences suffice. |

Changing only the Moon convention from apparent to instantaneous leaves every D lunar class unchanged. Changing only k on the apparent sky flips **1553-07-25** alone. That row counts as agreement with M on the chosen common standard but as an error against its own radius convention. Sub-km atmospheric thresholds have limited observational meaning. For rows with no NASA entry there is no published contact margin to reverse engineer. The positive DE441 margin establishes the model verdict, without identifying an unpublished intermediate calculation.

## Counts by era and kind

Every era ends **inclusively**. The 1900…2099 row is a repeated subset matching the half-open `[1900,2100)` window in [the generator](../../tests/gen_nasa_eclipses.py). All other era rows partition the total. Paired includes wrong kinds. Miss and Extra are relative to the named reference. Kind counts only pairs with unequal labels. In the matrices, reference rows face library columns. The last column also includes the separately identified unreachable events.

### NASA solar

| Years | N · P/A/T/H | M · P/A/T/H | Paired | Miss | Extra | Kind | Past end |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -1999…-1501 | 425 / 361 / 308 / 105 | 422 / 362 / 309 / 105 | 1198 | 1 | 0 | 2 | 0 |
| -1500…-1001 | 418 / 420 / 324 / 38 | 418 / 420 / 324 / 38 | 1200 | 0 | 0 | 0 | 0 |
| -1000…-501 | 433 / 411 / 320 / 28 | 435 / 411 / 318 / 28 | 1192 | 0 | 0 | 2 | 0 |
| -500…-1 | 422 / 353 / 303 / 102 | 422 / 353 / 304 / 101 | 1180 | 0 | 0 | 1 | 0 |
| 0…499 | 404 / 386 / 324 / 54 | 404 / 386 / 324 / 54 | 1168 | 0 | 0 | 0 | 0 |
| 500…999 | 414 / 423 / 327 / 20 | 414 / 423 / 327 / 20 | 1184 | 0 | 0 | 0 | 0 |
| 1000…1499 | 416 / 393 / 297 / 82 | 415 / 393 / 297 / 82 | 1187 | 1 | 0 | 0 | 0 |
| 1500…1999 | 417 / 375 / 320 / 83 | 414 / 375 / 320 / 83 | 1192 | 3 | 0 | 0 | 0 |
| 2000…2499 | 421 / 419 / 332 / 22 | 422 / 418 / 332 / 22 | 1194 | 0 | 0 | 1 | 0 |
| 2500…2999 | 430 / 415 / 317 / 34 | 428 / 414 / 317 / 35 | 1194 | 2 | 0 | 1 | 0 |
| 3000 | 0 / 0 / 1 / 1 | 0 / 0 / 1 / 0 | 1 | 0 | 0 | 0 | 1 |
| **All** | 4200 / 3956 / 3173 / 569 | 4194 / 3955 / 3173 / 568 | 11890 | 7 | 0 | 7 | 1 |
| 1900…2099 | 155 / 145 / 139 / 13 | 154 / 145 / 139 / 13 | 451 | 1 | 0 | 0 | 0 |

| N ↓ / M → | P | A | T | H | - |
| --- | ---: | ---: | ---: | ---: | ---: |
| P | 4191 | 1 | 1 | 0 | 7 |
| A | 1 | 3954 | 0 | 1 | 0 |
| T | 2 | 0 | 3171 | 0 | 0 |
| H | 0 | 0 | 1 | 567 | 1 |
| - | 0 | 0 | 0 | 0 | — |

### NASA lunar

| Years | N · N/P/T | M · N/P/T | Paired | Miss | Extra | Kind | Past end |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -1999…-1501 | 454 / 428 / 337 | 454 / 428 / 337 | 1219 | 0 | 0 | 0 | 0 |
| -1500…-1001 | 445 / 430 / 335 | 445 / 431 / 335 | 1210 | 0 | 1 | 1 | 0 |
| -1000…-501 | 433 / 414 / 353 | 434 / 414 / 353 | 1200 | 0 | 1 | 2 | 0 |
| -500…-1 | 426 / 398 / 367 | 426 / 398 / 367 | 1191 | 0 | 0 | 0 | 0 |
| 0…499 | 419 / 415 / 356 | 419 / 415 / 356 | 1190 | 0 | 0 | 0 | 0 |
| 500…999 | 435 / 415 / 355 | 435 / 416 / 354 | 1205 | 0 | 0 | 1 | 0 |
| 1000…1499 | 445 / 431 / 341 | 445 / 431 / 341 | 1217 | 0 | 0 | 0 | 0 |
| 1500…1999 | 444 / 433 / 339 | 445 / 432 / 339 | 1216 | 0 | 0 | 1 | 0 |
| 2000…2499 | 439 / 423 / 346 | 439 / 423 / 346 | 1208 | 0 | 0 | 0 | 0 |
| 2500…2999 | 435 / 420 / 350 | 435 / 420 / 350 | 1205 | 0 | 0 | 0 | 0 |
| 3000 | 3 / 0 / 0 | 1 / 0 / 0 | 1 | 0 | 0 | 0 | 2 |
| **All** | 4378 / 4207 / 3479 | 4378 / 4208 / 3478 | 12062 | 0 | 2 | 5 | 2 |
| 1900…2099 | 169 / 122 / 166 | 169 / 122 / 166 | 457 | 0 | 0 | 0 | 0 |

| N ↓ / M → | N | P | T | - |
| --- | ---: | ---: | ---: | ---: |
| N | 4374 | 2 | 0 | 2 |
| P | 2 | 4205 | 0 | 0 |
| T | 0 | 1 | 3478 | 0 |
| - | 2 | 0 | 0 | — |

<details>
<summary>DE441 with canon thresholds, same TT years</summary>

**Solar**

| Years | D · P/A/T/H | M · P/A/T/H | Paired | Miss | Extra | Kind | Past end |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -1999…-1501 | 423 / 362 / 308 / 105 | 422 / 362 / 309 / 105 | 1198 | 0 | 0 | 1 | 0 |
| -1500…-1001 | 418 / 420 / 324 / 38 | 418 / 420 / 324 / 38 | 1200 | 0 | 0 | 0 | 0 |
| -1000…-501 | 435 / 411 / 319 / 28 | 435 / 411 / 318 / 28 | 1192 | 1 | 0 | 1 | 0 |
| -500…-1 | 422 / 353 / 303 / 102 | 422 / 353 / 304 / 101 | 1180 | 0 | 0 | 1 | 0 |
| 0…499 | 404 / 386 / 324 / 54 | 404 / 386 / 324 / 54 | 1168 | 0 | 0 | 0 | 0 |
| 500…999 | 414 / 423 / 327 / 20 | 414 / 423 / 327 / 20 | 1184 | 0 | 0 | 0 | 0 |
| 1000…1499 | 416 / 393 / 297 / 82 | 415 / 393 / 297 / 82 | 1187 | 1 | 0 | 0 | 0 |
| 1500…1999 | 417 / 375 / 320 / 83 | 414 / 375 / 320 / 83 | 1192 | 3 | 0 | 0 | 0 |
| 2000…2499 | 421 / 419 / 332 / 22 | 422 / 418 / 332 / 22 | 1194 | 0 | 0 | 1 | 0 |
| 2500…2999 | 430 / 415 / 317 / 34 | 428 / 414 / 317 / 35 | 1194 | 2 | 0 | 1 | 0 |
| 3000 | 0 / 0 / 1 / 1 | 0 / 0 / 1 / 0 | 1 | 0 | 0 | 0 | 1 |
| **All** | 4200 / 3957 / 3172 / 569 | 4194 / 3955 / 3173 / 568 | 11890 | 7 | 0 | 5 | 1 |
| 1900…2099 | 155 / 145 / 139 / 13 | 154 / 145 / 139 / 13 | 451 | 1 | 0 | 0 | 0 |

| D ↓ / M → | P | A | T | H | - |
| --- | ---: | ---: | ---: | ---: | ---: |
| P | 4192 | 0 | 1 | 0 | 7 |
| A | 1 | 3955 | 0 | 1 | 0 |
| T | 1 | 0 | 3171 | 0 | 0 |
| H | 0 | 0 | 1 | 567 | 1 |
| - | 0 | 0 | 0 | 0 | — |

**Lunar**

| Years | D · N/P/T | M · N/P/T | Paired | Miss | Extra | Kind | Past end |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -1999…-1501 | 455 / 429 / 337 | 454 / 428 / 337 | 1219 | 2 | 0 | 1 | 0 |
| -1500…-1001 | 445 / 431 / 335 | 445 / 431 / 335 | 1211 | 0 | 0 | 0 | 0 |
| -1000…-501 | 435 / 414 / 353 | 434 / 414 / 353 | 1201 | 1 | 0 | 2 | 0 |
| -500…-1 | 426 / 398 / 367 | 426 / 398 / 367 | 1191 | 0 | 0 | 0 | 0 |
| 0…499 | 419 / 415 / 356 | 419 / 415 / 356 | 1190 | 0 | 0 | 0 | 0 |
| 500…999 | 435 / 415 / 355 | 435 / 416 / 354 | 1205 | 0 | 0 | 1 | 0 |
| 1000…1499 | 445 / 431 / 341 | 445 / 431 / 341 | 1217 | 0 | 0 | 0 | 0 |
| 1500…1999 | 445 / 432 / 339 | 445 / 432 / 339 | 1216 | 0 | 0 | 0 | 0 |
| 2000…2499 | 439 / 423 / 346 | 439 / 423 / 346 | 1208 | 0 | 0 | 0 | 0 |
| 2500…2999 | 435 / 420 / 350 | 435 / 420 / 350 | 1205 | 0 | 0 | 0 | 0 |
| 3000 | 3 / 0 / 0 | 1 / 0 / 0 | 1 | 0 | 0 | 0 | 2 |
| **All** | 4382 / 4208 / 3479 | 4378 / 4208 / 3478 | 12064 | 3 | 0 | 4 | 2 |
| 1900…2099 | 169 / 122 / 166 | 169 / 122 / 166 | 457 | 0 | 0 | 0 | 0 |

| D ↓ / M → | N | P | T | - |
| --- | ---: | ---: | ---: | ---: |
| N | 4376 | 1 | 0 | 5 |
| P | 2 | 4206 | 0 | 0 |
| T | 0 | 1 | 3478 | 0 |
| - | 0 | 0 | 0 | — |

</details>

## NAOJ as a second authority

The [NAOJ Eclipse Database](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/eclipsedb_en.cgi) offers −2999…2999. I took the entire overlap, including the last part of −2001 because the library starts there. Four earlier rows in that year precede the first valid query. Earlier years cannot be queried through M. The 242 pages yielded 24,084 rows before that cut. The extra −2001 solar partial is on December 28 TT. In −2000…2999 alone the totals are 11,898 solar (11,891 paired) and 12,181 lunar.

**Definitions checked before joining.** [Solar](https://eco.mtk.nao.ac.jp/koyomi/faq/solar_eclipse.html.en) Annular-Total maps to H. Noncentral T/A still count. [Lunar](https://eco.mtk.nao.ac.jp/koyomi/faq/lunar_eclipse.html.en) Penumbral maps to N even though some printed almanacs omit that class. I selected both whole groups, all visibility zones, no Saros restriction, `lst=0` (UT), `ctime=2` (Begin, Max, End). The printed date can anchor the beginning. I added the entire Max hour, including values ≥24. I used the list’s Max only for time comparisons. For example, [2024-04-08](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/eclipsedb_en.cgi?year0=-1900&year1=2999&lst=0&phenom=0&phenom=10&vis=0&ctime=2&page=187&next=%3E) gives 18:17 UT. The [solar detail](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/eclipsey_s_en.cgi?eclid=20241) gives a separate central eclipse at local noon at 03:36:09 UT+9 next day. The [lunar detail](https://eco.mtk.nao.ac.jp/cgi-bin/koyomi/eclipsey_l_en.cgi?eclid=-20001) gives greatest eclipse at 22:07.2 UT+9 against 13:07 UT in the list. The database offers minute precision here and does not specify the list’s exact minimization algorithm or per-row ΔT.

### NAOJ solar

| Years | J · P/A/T/H | M · P/A/T/H | Paired | Miss | Extra | Kind | Past end |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -2000…-1501 | 423 / 358 / 318 / 101 | 422 / 363 / 310 / 105 | 1200 | 0 | 0 | 15 | 0 |
| -1500…-1001 | 418 / 418 / 327 / 37 | 418 / 420 / 324 / 38 | 1200 | 0 | 0 | 5 | 0 |
| -1000…-501 | 435 / 410 / 321 / 27 | 435 / 411 / 318 / 28 | 1192 | 1 | 0 | 4 | 0 |
| -500…-1 | 422 / 352 / 312 / 94 | 422 / 353 / 304 / 101 | 1180 | 0 | 0 | 9 | 0 |
| 0…499 | 406 / 384 / 335 / 43 | 404 / 386 / 324 / 54 | 1168 | 0 | 0 | 13 | 0 |
| 500…999 | 414 / 422 / 329 / 19 | 414 / 423 / 327 / 20 | 1184 | 0 | 0 | 3 | 0 |
| 1000…1499 | 416 / 390 / 303 / 79 | 415 / 393 / 297 / 82 | 1187 | 1 | 0 | 9 | 0 |
| 1500…1999 | 417 / 367 / 327 / 84 | 414 / 375 / 320 / 83 | 1192 | 3 | 0 | 15 | 0 |
| 2000…2499 | 422 / 416 / 334 / 22 | 422 / 418 / 332 / 22 | 1194 | 0 | 0 | 4 | 0 |
| 2500…2999 | 430 / 413 / 320 / 33 | 428 / 414 / 317 / 35 | 1194 | 2 | 0 | 4 | 0 |
| −2001 tail | 1 / 0 / 0 / 0 | 1 / 0 / 0 / 0 | 1 | 0 | 0 | 0 | 0 |
| **All** | 4204 / 3930 / 3226 / 539 | 4195 / 3956 / 3173 / 568 | 11892 | 7 | 0 | 81 | 0 |
| 1900…2099 | 155 / 143 / 140 / 14 | 154 / 145 / 139 / 13 | 451 | 1 | 0 | 3 | 0 |

| J ↓ / M → | P | A | T | H | - |
| --- | ---: | ---: | ---: | ---: | ---: |
| P | 4194 | 2 | 1 | 0 | 7 |
| A | 0 | 3930 | 0 | 0 | 0 |
| T | 1 | 0 | 3172 | 53 | 0 |
| H | 0 | 24 | 0 | 515 | 0 |
| - | 0 | 0 | 0 | 0 | — |

### NAOJ lunar

| Years | J · N/P/T | M · N/P/T | Paired | Miss | Extra | Kind | Past end |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -2000…-1501 | 460 / 433 / 340 | 454 / 429 / 339 | 1222 | 11 | 0 | 6 | 0 |
| -1500…-1001 | 459 / 429 / 337 | 445 / 431 / 335 | 1211 | 14 | 0 | 2 | 0 |
| -1000…-501 | 441 / 417 / 354 | 434 / 414 / 353 | 1201 | 11 | 0 | 5 | 0 |
| -500…-1 | 433 / 398 / 368 | 426 / 398 / 367 | 1191 | 8 | 0 | 2 | 0 |
| 0…499 | 433 / 414 / 359 | 419 / 415 / 356 | 1190 | 16 | 0 | 5 | 0 |
| 500…999 | 441 / 413 / 357 | 435 / 416 / 354 | 1205 | 6 | 0 | 3 | 0 |
| 1000…1499 | 451 / 427 / 346 | 445 / 431 / 341 | 1217 | 7 | 0 | 6 | 0 |
| 1500…1999 | 455 / 435 / 340 | 445 / 432 / 339 | 1216 | 14 | 0 | 5 | 0 |
| 2000…2499 | 448 / 423 / 348 | 439 / 423 / 346 | 1208 | 11 | 0 | 4 | 0 |
| 2500…2999 | 447 / 423 / 352 | 435 / 420 / 350 | 1205 | 17 | 0 | 7 | 0 |
| **All** | 4468 / 4212 / 3501 | 4377 / 4209 / 3480 | 12066 | 115 | 0 | 45 | 0 |
| 1900…2099 | 169 / 125 / 166 | 169 / 122 / 166 | 457 | 3 | 0 | 3 | 0 |

| J ↓ / M → | N | P | T | - |
| --- | ---: | ---: | ---: | ---: |
| N | 4353 | 0 | 0 | 115 |
| P | 24 | 4188 | 0 | 0 |
| T | 0 | 21 | 3480 | 0 |
| - | 0 | 0 | 0 | — |

### Which thresholds reproduce NAOJ?

I tested the alternatives on **every candidate**, including all absences. **J★** below means an independent reconstruction. The [NAOJ 1995 account](https://eco.mtk.nao.ac.jp/koyomi/topics/html/topics1995.html) gives 959.63″, k = 0.2725076 and a lunar centre-of-figure shift of +0.50″ in apparent ecliptic longitude and −0.25″ in latitude. [NAOJ’s discussion of eclipse types](https://eco.mtk.nao.ac.jp/koyomi/wiki/C6FCBFA92FBCEFCEE0.html) also identifies the mean limb. I applied the shift before repeating the minimization. A successful reproduction does not prove which ephemeris or algorithm the live database runs.

- **Solar.** Of 88 M–J differences, D supports J in 9 and M in 79. Over the whole overlap, D and J differ on 82 kinds and no occurrences. Using the NAOJ k throughout adds about 1.45 km to the lunar radius for interior contacts. This brings 82 differences down to 23. Increasing the radius favours T over H, H over A and sometimes P over a noncentral A. At **0350-09-18** the antumbral margin goes from +1.819 km to +0.370 km with k alone, then −0.011 km after the centre shift. That leaves 22.
- **The remaining 22 solar cases all have an annular exit.** Among 561 J★ hybrids, J labels all 520 with two annular ends and all 19 with annular entry only as H. It calls **all 22 with total entry and annular exit T**. All 561 have positive signed umbral radius at greatest eclipse. Testing only entry and greatest eclipse reproduces all 561 NAOJ labels. The database does not document such a test, so that is an inference. Under the published definition allowing different kinds along the track, the two-ended test supports H for all 22. In the ledger, both signed J★ endpoint radii are printed for those rows.
- **Lunar.** Of 160 M–J differences, D supports J in 6 and M in 154. Over the whole overlap, D and J differ on 155 rows. The [Chauvenet formula as set out by NASA](https://eclipse.gsfc.nasa.gov/LEcat5/shadow.html), **1.02 × (0.998340 pₘ + pₛ ± s)**, with k = 0.2725076 reproduces **every J lunar kind and absence** with or without the figure shift. Omitting 0.998340 leaves 38 differences on the unshifted sky. The database glossary does not publish an enlargement factor. This is strong empirical evidence for that convention, with a much larger effect on penumbral entries than a radius change alone. Of 115 J-only penumbrals relative to M, 112 depend on the wider shadow and three also clear Danjon’s threshold.

### Every discrepancy involving NAOJ and the independent sky

These ledgers include every M–J, D–J and J★–J disagreement. The [solar](#solar-decisions) and [lunar](#lunar-decisions) decisions above also cover cases where NASA alone differs. Each entry gives the independent verdict on the canon (**D**) and alternative (**J★**) conventions. A different definition can give both publications an internally consistent result. Margins use the same tests and km as above.

- **Position** means M’s positions change the result under the canon test. **Shape** means the direct ellipsoid test fixes it without changing M’s positions. The detailed decisions above identify contributing effects.
- **Limb**, **Centre** and **Shadow** mean the NAOJ radius, figure correction or wider lunar shadow crosses the threshold. **Exit** marks the one-sided classification pattern. Combined labels give the two steps from M to D to J. For 1553 even k alone suffices on the unshifted R sky.

<details>
<summary>Solar · 91 rows, including 88 M–J differences</summary>

| TT date | M | N | J | D | J★ | Test | D km | J★ km | Cause |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -1935-12-18 | H | H | T | H | T | End | -1.014 | +0.435 | Limb |
| -1884-04-03 | H | H | T | H | T | End | -1.379 | +0.070 | Limb |
| -1869-06-14 | H | H | T | H | H | End | -3.665 | +0.271 / -2.216 | Exit |
| -1851-06-25 | H | H | T | H | T | End | -0.435 | +1.015 | Limb |
| -1801-10-09 | H | H | T | H | T | End | -0.509 | +0.940 | Limb |
| -1800-04-03 | A | A | H | A | H | Max | -0.597 | +0.852 | Limb |
| -1794-11-19 | H | H | T | H | T | End | -1.163 | +0.286 | Limb |
| -1748-01-01 | H | H | T | H | H | End | -2.959 | +0.231 / -1.510 | Exit |
| -1734-09-18 | A | A | H | A | H | Max | -0.809 | +0.639 | Limb |
| -1725-03-17 | A | A | H | A | H | Max | -0.516 | +0.935 | Limb |
| -1720-12-11 | H | H | T | H | T | End | -1.329 | +0.119 | Limb |
| -1662-05-08 | H | H | T | H | T | End | -1.216 | +0.232 | Limb |
| -1624-10-02 | A | A | H | A | H | Max | -0.893 | +0.561 | Limb |
| -1590-06-20 | A | A | H | A | H | Max | -0.505 | +0.944 | Limb |
| -1585-03-28 | T | P | P | P | P | Core | -5.702 | -3.737 | Position |
| -1482-02-27 | A | A | H | A | H | Max | -0.603 | +0.847 | Limb |
| -1467-11-04 | H | H | T | H | H | End | -1.977 | +1.698 / -0.528 | Exit |
| -1456-10-04 | H | H | T | H | T | End | -0.985 | +0.464 | Limb |
| -1401-05-02 | H | H | T | H | H | End | -2.590 | +0.958 / -1.141 | Exit |
| -1326-04-14 | A | A | H | A | H | Max | -0.603 | +0.846 | Limb |
| -979-08-13 | H | H | T | H | T | End | -1.000 | +0.449 | Limb |
| -927-11-04 | P | P | T | T | T | Core | +0.595 | +2.569 | Position |
| -820-07-26 | H | H | T | H | T | End | -0.835 | +0.614 | Limb |
| -742-11-28 | - | - | P | P | P | Pen | +1.866 | +2.546 | Shape |
| -577-07-09 | A | A | H | A | H | Max | -1.149 | +0.300 | Limb |
| -437-12-17 | H | H | T | H | T | End | -1.115 | +0.333 | Limb |
| -379-05-13 | T | H | T | H | T | End | -0.020 | +1.429 | Position + limb |
| -316-07-04 | H | H | T | H | T | End | -1.023 | +0.425 | Limb |
| -314-11-07 | H | H | T | H | T | End | -0.381 | +1.068 | Limb |
| -307-12-18 | H | H | T | H | H | End | -2.605 | +1.021 / -1.156 | Exit |
| -241-06-15 | H | H | T | H | H | End | -2.428 | +1.769 / -0.979 | Exit |
| -184-11-09 | H | H | T | H | H | End | -2.274 | +1.173 / -0.824 | Exit |
| -124-09-07 | A | A | H | A | H | Max | -0.161 | +1.291 | Limb |
| -100-05-17 | H | H | T | H | T | End | -0.657 | +0.792 | Limb |
| -001-07-31 | H | H | T | H | H | End | -3.315 | +0.002 / -1.866 | Exit |
| 0017-08-10 | H | H | T | H | H | End | -2.256 | +1.214 / -0.806 | Exit |
| 0035-08-21 | H | H | T | H | H | End | -1.711 | +1.865 / -0.262 | Exit |
| 0038-12-14 | H | H | T | H | H | End | -1.833 | +1.341 / -0.384 | Exit |
| 0053-09-01 | H | H | T | H | H | End | -1.565 | +2.083 / -0.115 | Exit |
| 0071-09-12 | H | H | T | H | H | End | -1.659 | +2.029 / -0.210 | Exit |
| 0089-09-22 | H | H | T | H | H | End | -1.755 | +1.950 / -0.306 | Exit |
| 0104-06-10 | H | H | T | H | T | End | -0.534 | +0.914 | Limb |
| 0107-10-04 | H | H | T | H | H | End | -1.787 | +1.914 / -0.338 | Exit |
| 0125-10-14 | H | H | T | H | H | End | -1.451 | +2.225 / -0.002 | Exit |
| 0143-10-25 | H | H | T | H | T | End | -0.747 | +0.702 | Limb |
| 0245-05-13 | H | H | T | H | T | End | -0.779 | +0.670 | Limb |
| 0332-03-13 | A | A | P | A | P | Core | +0.347 | -0.548 | Limb |
| 0350-09-18 | A | A | P | A | P | Core | +1.819 | -0.011 | Centre |
| 0508-09-11 | H | H | T | H | T | End | -1.005 | +0.444 | Limb |
| 0562-10-14 | A | A | H | A | H | Max | -1.380 | +0.069 | Limb |
| 0881-03-04 | H | H | T | H | T | End | -0.076 | +1.373 | Limb |
| 1040-02-15 | H | H | T | H | T | End | -1.258 | +0.191 | Limb |
| 1048-09-10 | A | A | H | A | H | Max | -0.945 | +0.508 | Limb |
| 1087-08-01 | A | A | H | A | H | Max | -0.661 | +0.788 | Limb |
| 1175-10-16 | - | P | P | P | P | Pen | +7.892 | +7.430 | Shape |
| 1199-01-28 | H | H | T | H | T | End | -1.149 | +0.300 | Limb |
| 1228-01-08 | H | H | T | H | T | End | -1.008 | +0.441 | Limb |
| 1384-08-17 | A | A | H | A | H | Max | -0.236 | +1.214 | Limb |
| 1423-07-08 | H | H | T | H | H | End | -2.631 | +1.591 / -1.182 | Exit |
| 1480-12-01 | H | H | T | H | H | End | -1.680 | +1.890 / -0.231 | Exit |
| 1489-06-28 | H | H | T | H | T | End | -0.899 | +0.549 | Limb |
| 1512-04-16 | - | P | P | P | P | Pen | +0.894 | +0.669 | Position |
| 1564-06-08 | H | H | T | H | T | End | -0.296 | +1.153 | Limb |
| 1573-01-03 | H | H | T | H | T | End | -0.990 | +0.459 | Limb |
| 1581-12-25 | A | A | H | A | H | Max | -1.270 | +0.178 | Limb |
| 1639-01-04 | - | P | P | P | P | Pen | +3.325 | +4.023 | Shape |
| 1703-01-17 | H | H | T | H | T | End | -0.420 | +1.030 | Limb |
| 1704-11-27 | A | A | H | A | H | Max | -0.178 | +1.273 | Limb |
| 1768-07-14 | H | H | T | H | H | End | -2.403 | +0.128 / -0.953 | Exit |
| 1807-11-29 | H | H | T | H | H | End | -2.912 | +0.576 / -1.463 | Exit |
| 1822-02-21 | A | A | H | A | H | Max | -0.658 | +0.793 | Limb |
| 1825-12-09 | H | H | T | H | T | End | -0.966 | +0.483 | Limb |
| 1840-03-04 | A | A | H | A | H | Max | -0.876 | +0.575 | Limb |
| 1858-03-15 | A | A | H | A | H | Max | -0.620 | +0.831 | Limb |
| 1876-03-25 | A | A | H | A | H | Max | -0.231 | +1.220 | Limb |
| 1909-06-17 | H | H | T | H | H | End | -2.203 | +0.465 / -0.755 | Exit |
| 1927-01-03 | A | A | H | A | H | Max | -0.911 | +0.537 | Limb |
| 1935-01-05 | - | P | P | P | P | Pen | +4.491 | +4.097 | Shape |
| 1948-05-09 | A | A | H | A | H | Max | -0.084 | +1.366 | Limb |
| 2146-03-12 | A | A | H | A | H | Max | -0.932 | +0.518 | Limb |
| 2172-10-17 | H | H | T | H | T | End | -0.617 | +0.832 | Limb |
| 2191-04-23 | A | A | H | A | H | Max | -1.160 | +0.292 | Limb |
| 2386-04-29 | H | H | T | H | T | End | -0.448 | +1.001 | Limb |
| 2485-12-07 | P | A | P | A | P | Core | +0.456 | -0.601 | Position + limb |
| 2545-04-12 | H | H | T | H | H | End | -2.699 | +1.130 / -1.250 | Exit |
| 2853-09-24 | H | H | T | H | T | End | -0.412 | +1.037 | Limb |
| 2862-09-15 | A | A | H | A | H | Max | -0.171 | +1.279 | Limb |
| 2883-08-23 | - | P | P | P | P | Pen | +3.986 | +3.730 | Shape |
| 2893-12-29 | - | P | P | P | P | Pen | +10.479 | +11.001 | Shape |
| 2931-12-30 | H | A | H | A | H | Max | -0.004 | +1.446 | Position + limb |
| 2967-07-28 | H | H | T | H | T | End | -1.244 | +0.205 | Limb |

</details>

<details>
<summary>Lunar · 161 rows, including 160 M–J differences</summary>

| TT date | M | N | J | D | J★ | Test | D km | J★ km | Cause |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -1989-12-01 | N | N | P | N | P | Umb | -7.556 | +9.038 | Shadow |
| -1972-06-27 | P | P | T | P | T | Full | -13.687 | +1.950 | Shadow |
| -1966-03-25 | - | - | N | - | N | Pen | -90.199 | +1.183 | Shadow |
| -1953-12-23 | N | N | P | P | P | Umb | +1.755 | +18.248 | Position |
| -1944-01-23 | - | - | N | - | N | Pen | -70.846 | +17.107 | Shadow |
| -1944-07-17 | - | - | N | - | N | Pen | -55.648 | +33.240 | Shadow |
| -1937-08-29 | - | - | N | - | N | Pen | -72.725 | +18.706 | Shadow |
| -1915-06-28 | - | - | N | N | N | Pen | +0.802 | +87.534 | Position |
| -1897-06-10 | N | N | P | N | P | Umb | -11.751 | +8.010 | Shadow |
| -1843-02-14 | - | - | N | - | N | Pen | -38.679 | +52.154 | Shadow |
| -1756-05-11 | N | N | P | N | P | Umb | -17.301 | +3.349 | Shadow |
| -1742-08-03 | - | - | N | - | N | Pen | -40.061 | +51.434 | Shadow |
| -1685-12-29 | - | - | N | - | N | Pen | -23.101 | +67.857 | Shadow |
| -1633-05-02 | - | - | N | N | N | Pen | +4.497 | +91.124 | Position |
| -1573-12-22 | - | - | N | - | N | Pen | -52.190 | +36.631 | Shadow |
| -1547-02-11 | - | - | N | - | N | Pen | -18.687 | +68.449 | Shadow |
| -1547-03-13 | N | N | P | N | P | Umb | -11.404 | +8.050 | Shadow |
| -1489-06-28 | - | - | N | - | N | Pen | -21.980 | +64.847 | Shadow |
| -1481-08-27 | - | - | N | - | N | Pen | -71.009 | +15.517 | Shadow |
| -1344-10-11 | - | - | N | - | N | Pen | -52.568 | +38.206 | Shadow |
| -1326-10-22 | - | - | N | - | N | Pen | -20.000 | +70.952 | Shadow |
| -1308-11-02 | - | - | N | - | N | Pen | -8.839 | +82.265 | Shadow |
| -1290-11-13 | - | - | N | - | N | Pen | -13.850 | +77.385 | Shadow |
| -1272-11-23 | - | - | N | - | N | Pen | -28.912 | +62.423 | Shadow |
| -1254-12-05 | - | - | N | - | N | Pen | -37.136 | +54.277 | Shadow |
| -1236-12-15 | - | - | N | - | N | Pen | -30.274 | +61.189 | Shadow |
| -1218-12-26 | - | - | N | - | N | Pen | -5.799 | +85.692 | Shadow |
| -1207-05-02 | - | - | N | - | N | Pen | -75.605 | +11.212 | Shadow |
| -1196-04-01 | - | - | N | - | N | Pen | -49.437 | +41.778 | Shadow |
| -1149-09-16 | - | - | N | - | N | Pen | -11.563 | +79.994 | Shadow |
| -1092-09-14 | P | P | T | P | T | Full | -12.055 | +6.490 | Shadow |
| -1037-09-08 | - | - | N | - | N | Pen | -9.016 | +78.441 | Shadow |
| -1021-05-16 | P | P | T | P | T | Full | -9.515 | +9.327 | Shadow |
| -964-05-14 | - | - | N | N | N | Pen | +0.800 | +91.356 | Position |
| -943-03-25 | N | N | P | N | P | Umb | -17.617 | +2.913 | Shadow |
| -925-09-29 | N | N | P | N | P | Umb | -3.944 | +12.573 | Shadow |
| -860-04-06 | P | N | P | N | P | Umb | -0.261 | +15.510 | Position + shadow |
| -852-10-30 | - | - | N | - | N | Pen | -75.226 | +12.307 | Shadow |
| -838-02-03 | N | N | P | P | P | Umb | +1.154 | +20.424 | Position |
| -834-11-11 | - | - | N | - | N | Pen | -44.995 | +42.498 | Shadow |
| -816-11-21 | - | - | N | - | N | Pen | -30.257 | +57.181 | Shadow |
| -801-08-09 | - | - | N | - | N | Pen | -86.596 | +1.477 | Shadow |
| -799-06-19 | P | P | T | P | T | Full | -16.623 | +3.139 | Shadow |
| -798-12-03 | - | - | N | - | N | Pen | -13.139 | +74.225 | Shadow |
| -740-10-22 | - | - | N | - | N | Pen | -36.659 | +54.689 | Shadow |
| -642-01-27 | - | - | N | - | N | Pen | -47.174 | +42.795 | Shadow |
| -613-07-03 | - | - | N | - | N | Pen | -48.470 | +39.359 | Shadow |
| -592-04-12 | - | - | N | - | N | Pen | -41.407 | +46.644 | Shadow |
| -548-07-03 | - | - | N | - | N | Pen | -75.089 | +15.225 | Shadow |
| -519-05-15 | N | P | P | N | P | Umb | -1.139 | +18.765 | Shadow |
| -469-03-05 | - | - | N | - | N | Pen | -34.092 | +55.324 | Shadow |
| -469-08-29 | - | - | N | - | N | Pen | -69.766 | +19.398 | Shadow |
| -407-06-05 | - | - | N | - | N | Pen | -51.740 | +39.430 | Shadow |
| -386-03-17 | - | - | N | - | N | Pen | -20.413 | +65.800 | Shadow |
| -317-01-05 | - | - | N | - | N | Pen | -29.639 | +57.931 | Shadow |
| -247-10-03 | P | P | T | P | T | Full | -5.075 | +10.860 | Shadow |
| -194-05-22 | - | - | N | - | N | Pen | -27.311 | +62.966 | Shadow |
| -186-06-22 | N | N | P | N | P | Umb | -4.168 | +11.592 | Shadow |
| -150-02-16 | - | - | N | - | N | Pen | -64.137 | +23.443 | Shadow |
| -053-04-24 | - | - | N | - | N | Pen | -79.853 | +9.565 | Shadow |
| 0009-07-25 | - | - | N | - | N | Pen | -42.597 | +47.526 | Shadow |
| 0012-05-24 | N | N | P | N | P | Umb | -8.273 | +11.737 | Shadow |
| 0012-10-18 | - | - | N | - | N | Pen | -14.009 | +77.049 | Shadow |
| 0059-04-16 | - | - | N | - | N | Pen | -2.057 | +86.615 | Shadow |
| 0070-03-15 | - | - | N | - | N | Pen | -21.012 | +69.791 | Shadow |
| 0124-10-11 | - | - | N | - | N | Pen | -8.275 | +80.049 | Shadow |
| 0145-09-18 | P | P | T | P | T | Full | -2.218 | +14.623 | Shadow |
| 0182-03-08 | - | - | N | - | N | Pen | -33.169 | +56.766 | Shadow |
| 0211-08-12 | - | - | N | - | N | Pen | -61.720 | +26.633 | Shadow |
| 0221-02-24 | P | P | T | P | T | Full | -7.152 | +9.952 | Shadow |
| 0274-04-08 | P | P | T | P | T | Full | -2.327 | +14.483 | Shadow |
| 0276-02-17 | - | - | N | - | N | Pen | -78.680 | +8.478 | Shadow |
| 0276-03-17 | N | N | P | N | P | Umb | -2.914 | +16.655 | Shadow |
| 0302-04-28 | - | - | N | - | N | Pen | -15.536 | +73.563 | Shadow |
| 0331-04-09 | - | - | N | - | N | Pen | -54.246 | +31.879 | Shadow |
| 0342-09-01 | - | - | N | - | N | Pen | -69.787 | +16.501 | Shadow |
| 0403-11-15 | - | - | N | - | N | Pen | -71.394 | +19.761 | Shadow |
| 0421-11-25 | - | - | N | - | N | Pen | -19.567 | +71.521 | Shadow |
| 0425-03-20 | - | - | N | - | N | Pen | -52.256 | +36.337 | Shadow |
| 0454-08-24 | - | - | N | - | N | Pen | -47.664 | +42.192 | Shadow |
| 0465-07-24 | - | - | N | - | N | Pen | -66.154 | +20.677 | Shadow |
| 0561-05-15 | P | P | T | P | T | Full | -11.570 | +9.363 | Shadow |
| 0569-05-16 | - | - | N | - | N | Pen | -45.820 | +41.313 | Shadow |
| 0616-05-07 | - | - | N | - | N | Pen | -10.395 | +76.781 | Shadow |
| 0656-09-09 | - | - | N | - | N | Pen | -13.712 | +77.690 | Shadow |
| 0718-06-17 | - | - | N | - | N | Pen | -42.476 | +46.947 | Shadow |
| 0767-04-19 | P | T | T | T | T | Full | +0.525 | +18.315 | Position |
| 0778-09-11 | P | P | T | P | T | Full | -2.797 | +16.043 | Shadow |
| 0917-10-03 | - | - | N | - | N | Pen | -6.676 | +80.541 | Shadow |
| 0982-10-05 | - | - | N | - | N | Pen | -33.663 | +55.340 | Shadow |
| 1001-03-12 | P | P | T | P | T | Full | -1.362 | +18.051 | Shadow |
| 1029-09-25 | - | - | N | - | N | Pen | -73.532 | +17.394 | Shadow |
| 1165-05-27 | P | P | T | P | T | Full | -5.320 | +13.298 | Shadow |
| 1210-07-08 | - | - | N | - | N | Pen | -82.163 | +5.833 | Shadow |
| 1267-11-03 | - | - | N | - | N | Pen | -85.677 | +5.369 | Shadow |
| 1318-02-16 | - | - | N | - | N | Pen | -3.825 | +85.932 | Shadow |
| 1336-08-23 | - | - | N | - | N | Pen | -33.829 | +55.195 | Shadow |
| 1343-10-04 | - | - | N | - | N | Pen | -86.727 | +0.409 | Shadow |
| 1382-09-23 | P | P | T | P | T | Full | -8.315 | +6.782 | Shadow |
| 1390-04-29 | N | N | P | N | P | Umb | -10.416 | +6.832 | Shadow |
| 1411-03-10 | P | P | T | P | T | Full | -12.567 | +5.609 | Shadow |
| 1417-05-01 | P | P | T | P | T | Full | -9.106 | +8.390 | Shadow |
| 1488-06-23 | - | - | N | - | N | Pen | -66.152 | +23.066 | Shadow |
| 1503-10-05 | - | - | N | - | N | Pen | -18.831 | +68.777 | Shadow |
| 1513-09-15 | N | N | P | N | P | Umb | -1.459 | +15.984 | Shadow |
| 1528-11-26 | - | - | N | - | N | Pen | -70.304 | +18.297 | Shadow |
| 1546-12-07 | - | - | N | - | N | Pen | -18.912 | +69.618 | Shadow |
| 1553-07-25 | N | P | P | N | P | Umb | -0.088 | +19.861 | Shadow |
| 1571-07-07 | - | - | N | - | N | Pen | -2.707 | +83.761 | Shadow |
| 1579-09-05 | - | - | N | - | N | Pen | -5.645 | +83.662 | Shadow |
| 1600-06-26 | - | - | N | - | N | Pen | -7.058 | +81.535 | Shadow |
| 1640-11-28 | - | - | N | - | N | Pen | -13.292 | +78.065 | Shadow |
| 1702-08-07 | - | - | N | - | N | Pen | -34.138 | +54.006 | Shadow |
| 1712-06-19 | - | - | N | - | N | Pen | -60.949 | +24.639 | Shadow |
| 1781-10-02 | - | - | N | - | N | Pen | -66.499 | +24.136 | Shadow |
| 1856-10-13 | P | P | T | P | T | Full | -13.969 | +6.394 | Shadow |
| 1864-04-22 | - | - | N | - | N | Pen | -8.462 | +80.450 | Shadow |
| 1872-06-21 | - | - | N | - | N | Pen | -84.601 | +1.331 | Shadow |
| 1882-10-26 | - | - | N | - | N | Pen | -68.092 | +19.568 | Shadow |
| 1900-06-13 | N | N | P | N | P | Umb | -14.294 | +4.751 | Shadow |
| 1951-02-21 | - | - | N | - | N | Pen | -67.157 | +23.020 | Shadow |
| 1988-03-03 | N | N | P | N | P | Umb | -5.936 | +9.941 | Shadow |
| 2016-08-18 | - | - | N | - | N | Pen | -31.334 | +56.846 | Shadow |
| 2042-09-29 | N | N | P | N | P | Umb | -10.807 | +8.866 | Shadow |
| 2042-10-28 | - | - | N | - | N | Pen | -61.536 | +25.836 | Shadow |
| 2194-03-07 | - | - | N | - | N | Pen | -60.657 | +28.624 | Shadow |
| 2196-07-10 | P | P | T | P | T | Full | -13.977 | +3.474 | Shadow |
| 2219-04-30 | - | - | N | - | N | Pen | -87.917 | +3.322 | Shadow |
| 2288-02-18 | - | - | N | - | N | Pen | -19.884 | +70.852 | Shadow |
| 2356-11-08 | - | - | N | - | N | Pen | -51.419 | +39.358 | Shadow |
| 2374-05-26 | - | - | N | - | N | Pen | -66.965 | +20.346 | Shadow |
| 2385-10-19 | - | - | N | - | N | Pen | -35.667 | +53.458 | Shadow |
| 2413-11-08 | P | P | T | P | T | Full | -2.236 | +17.393 | Shadow |
| 2421-05-17 | - | - | N | - | N | Pen | -70.822 | +16.461 | Shadow |
| 2429-12-11 | N | N | P | N | P | Umb | -11.995 | +3.042 | Shadow |
| 2468-10-31 | - | - | N | - | N | Pen | -69.636 | +17.153 | Shadow |
| 2490-08-30 | - | - | N | - | N | Pen | -5.535 | +82.412 | Shadow |
| 2526-03-29 | - | - | N | - | N | Pen | -22.184 | +66.282 | Shadow |
| 2547-03-07 | P | P | T | P | T | Full | -14.195 | +1.048 | Shadow |
| 2562-11-12 | N | N | P | N | P | Umb | -15.490 | +2.203 | Shadow |
| 2581-10-13 | N | N | P | N | P | Umb | -19.248 | +0.237 | Shadow |
| 2617-12-04 | - | - | N | - | N | Pen | -53.590 | +34.661 | Shadow |
| 2657-03-22 | N | N | P | N | P | Umb | -0.870 | +19.476 | Shadow |
| 2678-08-24 | N | N | P | N | P | Umb | -12.199 | +8.922 | Shadow |
| 2696-08-05 | - | - | N | - | N | Pen | -2.892 | +83.054 | Shadow |
| 2700-12-18 | - | - | N | - | N | Pen | -79.288 | +9.248 | Shadow |
| 2718-12-29 | - | - | N | - | N | Pen | -54.832 | +33.849 | Shadow |
| 2729-11-27 | - | - | N | - | N | Pen | -3.029 | +89.126 | Shadow |
| 2733-08-17 | N | N | P | N | P | Umb | -14.353 | +3.651 | Shadow |
| 2737-01-09 | - | - | N | - | N | Pen | -38.406 | +50.400 | Shadow |
| 2751-09-27 | - | - | N | - | N | Pen | -12.249 | +76.014 | Shadow |
| 2755-01-20 | - | - | N | - | N | Pen | -31.051 | +57.861 | Shadow |
| 2769-04-13 | - | - | N | - | N | Pen | -74.488 | +15.817 | Shadow |
| 2773-01-30 | - | - | N | - | N | Pen | -17.281 | +71.717 | Shadow |
| 2829-07-08 | P | P | T | P | T | Full | -15.649 | +4.002 | Shadow |
| 2848-06-08 | - | - | N | - | N | Pen | -20.967 | +68.836 | Shadow |
| 2874-08-19 | - | - | N | - | N | Pen | -52.032 | +34.969 | Shadow |
| 2906-10-23 | - | - | N | - | N | Pen | -70.206 | +20.612 | Shadow |
| 2939-08-21 | - | - | N | - | N | Pen | -67.457 | +23.839 | Shadow |
| 2971-05-01 | - | - | N | - | N | Pen | -65.144 | +25.924 | Shadow |
| 2986-01-17 | - | - | N | - | N | Pen | -15.129 | +75.197 | Shadow |

</details>

## Time of greatest eclipse

All numbers below are **seconds**. Worst is the signed residual with largest absolute value. The date identifies the event on the TT calendar defined above. Sample counts refer to pairs, with kind mismatches retained. For any event listed by only one authority, R still supplies the independently solved nearest approach. Comparing its time does not imply the cone intersected Earth or the Moon.

I recovered JD TT as `2451545 + TerrestrialTimeDays((peak − 64)/86400)` using [M’s own clock](../../src/math/deltat.h). NASA TD is TT to the precision printed. Neither NASA’s ΔT nor a modern UTC offset belongs in this subtraction. N−R independently checks the ephemeris explanation in §11 of `21337aa:docs/accuracy.md` (lines 648–652). G replaces only R’s apparent Moon with its instantaneous geometric Moon.

### Solar TT

| Years | N | M−N mean | RMS | Worst | N | M−R mean | RMS | Worst |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -1999…-1501 | 1198 | +276.61 | 279.20 | +364.88 (-1993-08-03) | 1198 | +0.54 | 5.07 | +15.02 (-1998-06-01) |
| -1500…-1001 | 1200 | +165.01 | 167.12 | +233.84 (-1498-07-22) | 1200 | -3.81 | 5.60 | -14.20 (-1060-12-04) |
| -1000…-501 | 1192 | +94.05 | 95.65 | +140.24 (-990-03-20) | 1192 | -0.21 | 4.06 | -14.82 (-996-12-16) |
| -500…-1 | 1180 | +47.32 | 49.12 | +80.55 (-486-02-26) | 1180 | +0.80 | 3.43 | +13.05 (-356-02-29) |
| 0…499 | 1168 | +15.34 | 17.33 | +36.71 (0054-02-26) | 1168 | -2.71 | 3.84 | -10.51 (0251-12-30) |
| 500…999 | 1184 | +1.94 | 3.40 | +11.89 (0556-02-26) | 1184 | -1.69 | 3.22 | -10.21 (0708-12-17) |
| 1000…1499 | 1187 | +0.86 | 2.51 | +7.85 (1119-05-11) | 1187 | +1.78 | 2.95 | +8.46 (1081-06-09) |
| 1500…1999 | 1192 | -0.05 | 2.17 | -8.45 (1595-10-03) | 1192 | +0.34 | 2.23 | -7.79 (1595-10-03) |
| 2000…2499 | 1194 | -0.35 | 2.27 | -7.56 (2483-02-07) | 1194 | +0.46 | 2.26 | +7.97 (2328-06-09) |
| 2500…2999 | 1194 | -7.20 | 8.78 | -21.58 (2993-03-14) | 1194 | +0.13 | 2.72 | -8.58 (2969-01-09) |
| 3000 | 1 | -13.29 | 13.29 | -13.29 (3000-04-26) | 1 | +0.12 | 0.12 | +0.12 (3000-04-26) |
| **All** | 11890 | +59.67 | 108.95 | +364.88 (-1993-08-03) | 11890 | -0.44 | 3.70 | +15.02 (-1998-06-01) |
| 1900…2099 | 451 | -0.06 | 2.08 | +6.46 (2042-04-20) | 451 | -0.03 | 2.06 | +6.36 (2042-04-20) |

### Lunar TT

| Years | N | M−N mean | RMS | Worst | N | M−R mean | RMS | Worst |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -1999…-1501 | 1219 | +275.22 | 277.83 | +359.03 (-1999-06-26) | 1219 | -0.87 | 5.05 | -14.48 (-1581-12-20) |
| -1500…-1001 | 1210 | +164.23 | 166.38 | +233.99 (-1496-05-17) | 1211 | -4.87 | 6.36 | -17.43 (-1060-12-19) |
| -1000…-501 | 1200 | +93.49 | 95.19 | +142.42 (-997-01-23) | 1201 | -0.89 | 3.92 | -13.21 (-996-12-31) |
| -500…-1 | 1191 | +47.03 | 49.01 | +82.95 (-480-05-04) | 1191 | +0.47 | 3.20 | +10.09 (-377-09-30) |
| 0…499 | 1190 | +15.07 | 17.50 | +41.15 (0110-01-23) | 1190 | -2.96 | 3.89 | -10.52 (0425-08-15) |
| 500…999 | 1205 | +1.83 | 5.12 | +15.68 (0971-05-13) | 1205 | -1.86 | 3.19 | -12.15 (0585-01-21) |
| 1000…1499 | 1217 | +0.80 | 4.78 | +17.44 (1318-08-12) | 1217 | +1.68 | 2.74 | +7.33 (1166-10-10) |
| 1500…1999 | 1216 | -0.04 | 4.64 | +17.50 (1860-12-28) | 1216 | +0.31 | 1.95 | -7.91 (1877-02-27) |
| 2000…2499 | 1208 | -0.50 | 4.78 | -16.23 (2212-03-18) | 1208 | +0.39 | 2.01 | +7.23 (2459-11-10) |
| 2500…2999 | 1205 | -7.29 | 9.81 | -30.99 (2946-03-09) | 1205 | +0.05 | 2.53 | -10.34 (2993-02-27) |
| 3000 | 1 | -21.15 | 21.15 | -21.15 (3000-05-10) | 1 | -1.93 | 1.93 | -1.93 (3000-05-10) |
| **All** | 12062 | +59.20 | 108.47 | +359.03 (-1999-06-26) | 12064 | -0.85 | 3.72 | -17.43 (-1060-12-19) |
| 1900…2099 | 457 | -0.23 | 4.01 | +15.80 (1933-02-10) | 457 | -0.20 | 1.84 | +6.78 (1901-10-27) |

In the first bin NASA runs about 276 s early against R for **both** bodies. The corresponding M−R means are +0.54 and −0.87 s. The [canon ephemerides](https://eclipse.gsfc.nasa.gov/SEcat5/ephemeris.html) use VSOP87 and ELP-2000/82. The early timing drift is visible directly in N−R. A tight agreement in time does not bound the perpendicular offset that determines a graze.

<details>
<summary>TT controls · canon minus R and M minus G</summary>

**Solar**

| Years | N | N−R mean | RMS | Worst | N | M−G mean | RMS | Worst |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -1999…-1501 | 1199 | -276.11 | 278.53 | -358.47 (-1993-08-03) | 1198 | +1.90 | 5.39 | +16.36 (-1998-06-01) |
| -1500…-1001 | 1200 | -168.82 | 170.75 | -233.51 (-1498-07-22) | 1200 | -2.45 | 4.78 | -12.85 (-1060-12-04) |
| -1000…-501 | 1192 | -94.25 | 96.02 | -144.61 (-1000-10-02) | 1192 | +1.16 | 4.21 | -13.57 (-996-12-16) |
| -500…-1 | 1180 | -46.52 | 48.15 | -78.63 (-497-09-22) | 1180 | +2.16 | 3.98 | +14.33 (-356-02-29) |
| 0…499 | 1168 | -18.05 | 19.37 | -34.41 (0007-08-31) | 1168 | -1.35 | 3.03 | -9.22 (0251-12-30) |
| 500…999 | 1184 | -3.63 | 4.58 | -9.62 (0565-08-11) | 1184 | -0.33 | 2.76 | -8.76 (0708-12-17) |
| 1000…1499 | 1188 | +0.91 | 1.03 | +2.18 (1298-04-12) | 1187 | +3.14 | 3.93 | +9.77 (1081-06-09) |
| 1500…1999 | 1195 | +0.39 | 0.58 | +1.49 (1516-01-04) | 1192 | +1.70 | 2.79 | +7.87 (1679-04-10) |
| 2000…2499 | 1194 | +0.81 | 1.14 | +3.00 (2494-12-28) | 1194 | +1.82 | 2.86 | +9.27 (2328-06-09) |
| 2500…2999 | 1196 | +7.34 | 7.99 | +13.71 (2995-07-18) | 1194 | +1.49 | 3.10 | +9.28 (2561-05-15) |
| 3000 | 2 | +13.17 | 13.17 | +13.41 (3000-04-26) | 1 | +1.46 | 1.46 | +1.46 (3000-04-26) |
| **All** | 11898 | -60.09 | 109.35 | -358.47 (-1993-08-03) | 11890 | +0.93 | 3.79 | +16.36 (-1998-06-01) |
| 1900…2099 | 452 | +0.03 | 0.29 | +0.55 (2089-04-10) | 451 | +1.34 | 2.46 | +7.65 (2042-04-20) |

**Lunar**

| Years | N | N−R mean | RMS | Worst | N | M−G mean | RMS | Worst |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -1999…-1501 | 1219 | -276.09 | 278.54 | -353.59 (-1999-06-26) | 1219 | +0.51 | 5.00 | +15.85 (-1811-10-14) |
| -1500…-1001 | 1210 | -169.10 | 171.08 | -231.80 (-1496-05-17) | 1211 | -3.49 | 5.37 | -16.07 (-1060-12-19) |
| -1000…-501 | 1200 | -94.37 | 96.24 | -144.38 (-993-05-07) | 1201 | +0.49 | 3.84 | +12.42 (-643-02-07) |
| -500…-1 | 1191 | -46.57 | 48.39 | -84.55 (-483-01-10) | 1191 | +1.84 | 3.66 | +11.53 (-377-09-30) |
| 0…499 | 1190 | -18.03 | 19.81 | -42.32 (0005-03-14) | 1190 | -1.59 | 2.97 | -9.06 (0425-08-15) |
| 500…999 | 1205 | -3.69 | 6.29 | -20.45 (0566-08-16) | 1205 | -0.48 | 2.64 | -10.86 (0585-01-21) |
| 1000…1499 | 1217 | +0.88 | 4.49 | +15.47 (1213-04-06) | 1217 | +3.06 | 3.75 | +8.63 (1166-10-10) |
| 1500…1999 | 1216 | +0.34 | 4.29 | +15.76 (1597-09-25) | 1216 | +1.68 | 2.56 | +8.07 (1901-10-27) |
| 2000…2499 | 1208 | +0.89 | 4.33 | +16.04 (2367-10-08) | 1208 | +1.77 | 2.65 | +8.51 (2459-11-10) |
| 2500…2999 | 1205 | +7.33 | 9.03 | +27.20 (2982-03-30) | 1205 | +1.43 | 2.90 | -9.04 (2993-02-27) |
| 3000 | 3 | +8.27 | 11.35 | +19.22 (3000-05-10) | 1 | -0.49 | 0.49 | -0.49 (3000-05-10) |
| **All** | 12064 | -60.04 | 109.47 | -353.59 (-1999-06-26) | 12064 | +0.53 | 3.66 | -16.07 (-1060-12-19) |
| 1900…2099 | 457 | +0.03 | 3.52 | -15.37 (1915-01-31) | 457 | +1.18 | 2.17 | +8.07 (1901-10-27) |

</details>

<details>
<summary>Separate clock effects · NASA and NAOJ</summary>

NASA prints whole seconds of ΔT. **M−N UT = M−N TT + ΔT N−M** using each catalogue’s clock at its own event. The difference partly cancels the early TT drift. It is not a measurement of ancient Earth rotation.

**Solar**

| Years | N | ΔT N−M mean | RMS | Worst | N | M−N UT mean | RMS | Worst |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -1999…-1501 | 1198 | -180.13 | 180.65 | -204.73 (-1999-12-05) | 1198 | +96.48 | 99.96 | +161.33 (-1993-08-03) |
| -1500…-1001 | 1200 | -134.28 | 134.80 | -156.38 (-1498-01-26) | 1200 | +30.74 | 34.74 | +77.72 (-1498-07-22) |
| -1000…-501 | 1192 | -95.43 | 95.98 | -114.51 (-999-03-29) | 1192 | -1.39 | 9.01 | +26.38 (-990-03-20) |
| -500…-1 | 1180 | -63.72 | 64.29 | -79.29 (-500-05-29) | 1180 | -16.40 | 17.44 | -30.69 (-050-08-31) |
| 0…499 | 1168 | -38.45 | 39.00 | -50.32 (0000-06-20) | 1168 | -23.12 | 23.36 | -34.05 (0187-12-17) |
| 500…999 | 1184 | -19.52 | 20.05 | -28.17 (0500-02-15) | 1184 | -17.58 | 18.08 | -28.48 (0502-01-24) |
| 1000…1499 | 1187 | -6.84 | 7.34 | -12.20 (1003-02-04) | 1187 | -5.98 | 6.86 | -16.13 (1023-01-24) |
| 1500…1999 | 1192 | -0.83 | 1.18 | -3.11 (1506-01-24) | 1192 | -0.88 | 2.42 | -9.67 (1595-10-03) |
| 2000…2499 | 1194 | -1.31 | 1.71 | -4.15 (2498-04-21) | 1194 | -1.67 | 3.13 | -11.46 (2483-02-07) |
| 2500…2999 | 1194 | -8.34 | 8.84 | -14.16 (2995-01-22) | 1194 | -15.54 | 17.35 | -34.77 (2993-03-14) |
| 3000 | 1 | -13.79 | 13.79 | -13.79 (3000-04-26) | 1 | -27.08 | 27.08 | -27.08 (3000-04-26) |
| **All** | 11890 | -55.05 | 81.60 | -204.73 (-1999-12-05) | 11890 | +4.62 | 35.91 | +161.33 (-1993-08-03) |
| 1900…2099 | 451 | -0.06 | 0.30 | -0.67 (2098-09-25) | 451 | -0.12 | 2.10 | -6.37 (2081-09-03) |

**Lunar**

| Years | N | ΔT N−M mean | RMS | Worst | N | M−N UT mean | RMS | Worst |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -1999…-1501 | 1219 | -180.01 | 180.53 | -204.68 (-1999-11-21) | 1219 | +95.21 | 98.77 | +154.43 (-1999-06-26) |
| -1500…-1001 | 1210 | -134.31 | 134.84 | -156.48 (-1500-08-27) | 1210 | +29.92 | 34.21 | +78.51 (-1496-05-17) |
| -1000…-501 | 1200 | -95.44 | 95.98 | -114.51 (-999-09-07) | 1200 | -1.95 | 10.02 | +28.71 (-997-01-23) |
| -500…-1 | 1191 | -63.70 | 64.27 | -79.27 (-498-10-17) | 1191 | -16.67 | 18.11 | -42.91 (-096-03-20) |
| 0…499 | 1190 | -38.37 | 38.92 | -50.14 (0001-12-19) | 1190 | -23.30 | 23.82 | -44.56 (0439-12-06) |
| 500…999 | 1205 | -19.52 | 20.05 | -28.14 (0501-07-16) | 1205 | -17.69 | 18.59 | -35.85 (0511-12-20) |
| 1000…1499 | 1217 | -6.85 | 7.35 | -12.39 (1000-09-16) | 1217 | -6.05 | 8.04 | -23.03 (1072-05-05) |
| 1500…1999 | 1216 | -0.83 | 1.18 | -3.07 (1506-02-08) | 1216 | -0.86 | 4.78 | +17.55 (1860-12-28) |
| 2000…2499 | 1208 | -1.31 | 1.71 | -4.11 (2497-05-16) | 1208 | -1.80 | 5.24 | -19.27 (2479-04-07) |
| 2500…2999 | 1205 | -8.33 | 8.83 | -14.13 (2993-09-22) | 1205 | -15.62 | 17.92 | -43.24 (2946-03-09) |
| 3000 | 1 | -14.08 | 14.08 | -14.08 (3000-05-10) | 1 | -35.22 | 35.22 | -35.22 (3000-05-10) |
| **All** | 12062 | -54.92 | 81.52 | -204.68 (-1999-11-21) | 12062 | +4.28 | 35.78 | +154.43 (-1999-06-26) |
| 1900…2099 | 457 | -0.06 | 0.30 | -0.65 (2094-01-01) | 457 | -0.29 | 4.01 | +15.88 (1933-02-10) |

**NAOJ** supplies UT to a minute and no ΔT column or override on this list. I kept its raw UT residual separate and recomputed the TT difference against **R** for exactly the same pairs. The right-hand columns do not convert the NAOJ minutes. Adding the library’s ΔT to them would import the clock model under test. The left-hand residual includes the clock difference, rounding and any differences in the event definition. The 1900…2099 UT RMS is already 38.90 s solar and 37.34 s lunar, versus 2.06 and 1.84 s on R’s TT sky.

**Solar**

| Years | N | M−J UT mean | RMS | Worst | N | M−R TT mean | RMS | Worst |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -2000…-1501 | 1200 | -488.94 | 491.19 | -602.60 (-1930-04-01) | 1200 | +0.55 | 5.07 | +15.02 (-1998-06-01) |
| -1500…-1001 | 1200 | -334.92 | 339.13 | -442.69 (-1499-02-05) | 1200 | -3.81 | 5.60 | -14.20 (-1060-12-04) |
| -1000…-501 | 1192 | -186.12 | 187.89 | -267.90 (-995-06-11) | 1192 | -0.21 | 4.06 | -14.82 (-996-12-16) |
| -500…-1 | 1180 | -7.72 | 66.24 | -216.70 (-499-04-19) | 1180 | +0.80 | 3.43 | +13.05 (-356-02-29) |
| 0…499 | 1168 | -148.82 | 152.26 | -213.38 (0269-01-19) | 1168 | -2.71 | 3.84 | -10.51 (0251-12-30) |
| 500…999 | 1184 | -14.08 | 58.92 | -144.13 (0562-10-14) | 1184 | -1.69 | 3.22 | -10.21 (0708-12-17) |
| 1000…1499 | 1187 | +161.54 | 165.88 | +256.38 (1264-07-24) | 1187 | +1.78 | 2.95 | +8.46 (1081-06-09) |
| 1500…1999 | 1192 | +10.78 | 31.90 | +124.68 (1502-10-01) | 1192 | +0.34 | 2.23 | -7.79 (1595-10-03) |
| 2000…2499 | 1194 | -134.19 | 149.78 | -249.13 (2299-01-03) | 1194 | +0.46 | 2.26 | +7.97 (2328-06-09) |
| 2500…2999 | 1194 | -68.38 | 73.74 | -142.41 (2964-04-03) | 1194 | +0.13 | 2.72 | -8.58 (2969-01-09) |
| −2001 tail | 1 | -568.68 | 568.68 | -568.68 (-2001-12-28) | 1 | +12.22 | 12.22 | +12.22 (-2001-12-28) |
| **All** | 11892 | -121.76 | 219.59 | -602.60 (-1930-04-01) | 11892 | -0.43 | 3.70 | +15.02 (-1998-06-01) |
| 1900…2099 | 451 | -16.80 | 38.90 | -126.86 (2098-09-25) | 451 | -0.03 | 2.06 | +6.36 (2042-04-20) |

**Lunar**

| Years | N | M−J UT mean | RMS | Worst | N | M−R TT mean | RMS | Worst |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -2000…-1501 | 1222 | -490.03 | 492.40 | -601.75 (-2000-12-31) | 1222 | -0.85 | 5.05 | -14.48 (-1581-12-20) |
| -1500…-1001 | 1211 | -336.15 | 340.47 | -443.48 (-1490-02-12) | 1211 | -4.87 | 6.36 | -17.43 (-1060-12-19) |
| -1000…-501 | 1201 | -185.76 | 187.47 | -267.21 (-998-03-03) | 1201 | -0.89 | 3.92 | -13.21 (-996-12-31) |
| -500…-1 | 1191 | -8.21 | 66.27 | -211.63 (-498-09-18) | 1191 | +0.47 | 3.20 | +10.09 (-377-09-30) |
| 0…499 | 1190 | -149.39 | 152.82 | -221.58 (0215-05-30) | 1190 | -2.96 | 3.89 | -10.52 (0425-08-15) |
| 500…999 | 1205 | -13.94 | 57.76 | -126.92 (0510-02-10) | 1205 | -1.86 | 3.19 | -12.15 (0585-01-21) |
| 1000…1499 | 1217 | +161.39 | 165.63 | +236.88 (1267-12-03) | 1217 | +1.68 | 2.74 | +7.33 (1166-10-10) |
| 1500…1999 | 1216 | +10.62 | 30.97 | +116.08 (1508-06-13) | 1216 | +0.31 | 1.95 | -7.91 (1877-02-27) |
| 2000…2499 | 1208 | -134.71 | 150.03 | -233.70 (2269-08-12) | 1208 | +0.39 | 2.01 | +7.23 (2459-11-10) |
| 2500…2999 | 1205 | -69.32 | 74.54 | -137.24 (2946-03-09) | 1205 | +0.05 | 2.53 | -10.34 (2993-02-27) |
| **All** | 12066 | -121.85 | 220.07 | -601.75 (-2000-12-31) | 12066 | -0.85 | 3.72 | -17.43 (-1060-12-19) |
| 1900…2099 | 457 | -15.84 | 37.34 | -119.92 (2097-04-26) | 457 | -0.20 | 1.84 | +6.78 (1901-10-27) |

</details>

## Gamma and magnitude

[Both C signatures](../../src/mdc_astro.h#L113-L114) expose **peak and kind only** besides status. There is no public gamma or magnitude field to score. In particular the private solar `gamma` is unsigned and computed after stretching. NASA’s gamma is a signed distance in equatorial Earth radii on the unstretched plane. The solar catalogue reports an apparent diameter ratio for central events and an obscured diameter fraction for partials. The km clearances above test contact directly and are not eclipse magnitudes.

<details>
<summary>Diagnostic comparisons over all NASA rows, including missing events</summary>

For each NASA row, independently minimize using M’s internal positions (including out-of-query dates) and R’s apparent places. The tables give **differences of absolute gamma in km**, computed before any stretch as `a × (|γ_model| − |γ_NASA|)`. A positive residual means farther from the axis. Rounding NASA’s four-place gamma alone permits about 0.32 km. Here M means the diagnostic calculation on the library positions.

**Solar**

| Years | N | M−N mean | RMS | Worst | N | R−N mean | RMS | Worst |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -1999…-1501 | 1199 | -0.07 | 12.00 | -27.26 (-1995-03-30) | 1199 | -0.00 | 9.91 | +14.05 (-1988-05-11) |
| -1500…-1001 | 1200 | -0.08 | 7.06 | -16.44 (-1474-03-30) | 1200 | -0.07 | 5.93 | +8.99 (-1483-03-10) |
| -1000…-501 | 1192 | -0.13 | 3.57 | +9.17 (-972-09-23) | 1192 | -0.05 | 3.15 | +5.35 (-962-03-10) |
| -500…-1 | 1180 | -0.07 | 1.63 | -4.20 (-413-03-31) | 1180 | +0.02 | 1.33 | +2.68 (-499-04-19) |
| 0…499 | 1168 | -0.13 | 1.12 | -3.71 (0027-01-26) | 1168 | +0.00 | 0.35 | +1.16 (0004-04-08) |
| 500…999 | 1184 | -0.12 | 0.98 | -2.91 (0530-01-15) | 1184 | -0.01 | 0.34 | -0.77 (0963-09-20) |
| 1000…1499 | 1188 | -0.10 | 1.12 | -2.86 (1282-08-05) | 1188 | +0.01 | 0.36 | -0.72 (1075-09-13) |
| 1500…1999 | 1195 | -0.07 | 1.04 | -2.77 (1693-01-06) | 1195 | +0.01 | 0.24 | -0.57 (1506-01-24) |
| 2000…2499 | 1194 | -0.04 | 0.79 | -2.40 (2083-07-15) | 1194 | -0.00 | 0.25 | -0.62 (2477-06-11) |
| 2500…2999 | 1196 | -0.03 | 0.76 | -2.42 (2980-11-28) | 1196 | +0.00 | 0.46 | -0.86 (2984-03-23) |
| 3000 | 2 | +0.99 | 1.07 | +1.39 (3000-04-26) | 2 | +0.35 | 0.35 | +0.35 (3000-04-26) |
| **All** | 11898 | -0.08 | 4.65 | -27.26 (-1995-03-30) | 11898 | -0.01 | 3.83 | +14.05 (-1988-05-11) |
| 1900…2099 | 452 | -0.07 | 0.93 | -2.40 (2083-07-15) | 452 | +0.00 | 0.19 | -0.39 (1908-01-03) |

**Lunar**

| Years | N | M−N mean | RMS | Worst | N | R−N mean | RMS | Worst |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -1999…-1501 | 1219 | -0.01 | 11.89 | +27.31 (-1958-03-27) | 1219 | +0.02 | 9.86 | -13.79 (-1967-04-05) |
| -1500…-1001 | 1210 | -0.11 | 6.98 | -15.58 (-1436-03-16) | 1210 | -0.10 | 5.92 | +8.84 (-1466-10-10) |
| -1000…-501 | 1200 | -0.21 | 3.57 | -9.09 (-990-09-28) | 1200 | -0.08 | 3.17 | +5.16 (-1000-03-24) |
| -500…-1 | 1191 | -0.17 | 1.64 | -4.54 (-469-09-28) | 1191 | -0.04 | 1.34 | +2.85 (-497-03-14) |
| 0…499 | 1190 | -0.11 | 1.12 | -3.20 (0461-10-05) | 1190 | -0.04 | 0.38 | +1.17 (0006-03-03) |
| 500…999 | 1205 | -0.07 | 0.97 | -2.90 (0798-02-05) | 1205 | -0.07 | 0.37 | -1.10 (0645-10-11) |
| 1000…1499 | 1217 | -0.08 | 1.08 | -3.19 (1282-01-25) | 1217 | -0.06 | 0.38 | -1.10 (1130-09-19) |
| 1500…1999 | 1216 | -0.13 | 1.00 | +2.56 (1661-04-14) | 1216 | -0.06 | 0.28 | -0.98 (1763-09-22) |
| 2000…2499 | 1208 | -0.16 | 0.79 | -2.21 (2083-07-29) | 1208 | -0.06 | 0.29 | -1.05 (2248-04-09) |
| 2500…2999 | 1205 | -0.13 | 0.79 | +2.71 (2980-11-13) | 1205 | -0.06 | 0.49 | -1.37 (2827-08-28) |
| 3000 | 3 | -1.15 | 1.56 | -2.13 (3000-05-10) | 3 | -0.37 | 0.64 | -0.83 (3000-05-10) |
| **All** | 12064 | -0.12 | 4.61 | +27.31 (-1958-03-27) | 12064 | -0.05 | 3.82 | -13.79 (-1967-04-05) |
| 1900…2099 | 457 | -0.14 | 0.89 | -2.21 (2083-07-29) | 457 | -0.04 | 0.21 | -0.87 (1969-08-27) |

**Lunar magnitudes**, independent Danjon calculation minus NASA in **0.0001 lunar diameters**, one printed unit. Negative U is retained. The change in the Sun and Moon positions dominates the ancient scatter.

| Years | N | Pen mean | RMS | Worst | N | Umb mean | RMS | Worst |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| -1999…-1501 | 1219 | -0.87 | 28.38 | -40.27 (-1966-02-24) | 1219 | -0.91 | 28.40 | -40.37 (-1948-03-06) |
| -1500…-1001 | 1210 | -0.47 | 17.03 | -25.05 (-1481-02-02) | 1210 | -0.52 | 17.03 | -25.07 (-1484-09-29) |
| -1000…-501 | 1200 | -0.55 | 9.13 | -15.58 (-982-04-05) | 1200 | -0.57 | 9.12 | -15.66 (-1000-03-24) |
| -500…-1 | 1191 | -0.61 | 3.93 | -8.94 (-484-12-11) | 1191 | -0.65 | 3.91 | -8.53 (-476-07-17) |
| 0…499 | 1190 | -0.60 | 1.31 | -4.26 (0045-07-17) | 1190 | -0.64 | 1.32 | -4.54 (0081-08-08) |
| 500…999 | 1205 | -0.59 | 1.29 | -4.46 (0606-06-26) | 1205 | -0.65 | 1.32 | -4.59 (0606-06-26) |
| 1000…1499 | 1217 | -0.62 | 1.36 | -4.48 (1108-12-20) | 1217 | -0.65 | 1.37 | -4.16 (1126-12-31) |
| 1500…1999 | 1216 | -0.62 | 1.12 | -4.14 (1629-12-30) | 1216 | -0.65 | 1.13 | -4.32 (1564-12-17) |
| 2000…2499 | 1208 | -0.61 | 1.13 | -3.80 (2013-05-25) | 1208 | -0.66 | 1.15 | -4.11 (2233-06-22) |
| 2500…2999 | 1205 | -0.60 | 1.60 | -4.68 (2968-01-06) | 1205 | -0.63 | 1.61 | -4.91 (2819-06-29) |
| 3000 | 3 | -0.97 | 2.42 | -4.10 (3000-10-05) | 3 | -1.17 | 2.20 | -3.80 (3000-10-05) |
| **All** | 12064 | -0.61 | 11.01 | -40.27 (-1966-02-24) | 12064 | -0.65 | 11.02 | -40.37 (-1948-03-06) |
| 1900…2099 | 457 | -0.49 | 0.90 | -3.80 (2013-05-25) | 457 | -0.56 | 0.91 | -3.63 (2013-05-25) |

</details>

## Inputs and reproduction

[NASA Goddard, Fred Espenak and Jean Meeus](https://eclipse.gsfc.nasa.gov/SEpubs/5MCSE.html) supplied the solar data and the [Five Millennium Catalog of Lunar Eclipses](https://eclipse.gsfc.nasa.gov/SEpubs/5MKLE.html). All catalogue downloads were on 2026-12-17. Both ASCII files match the pinned test hashes. The [NAOJ and NASA manifest](../23-probes/W3/downloads.tsv) lists exact URLs, UTC fetch dates, bytes and SHA-256 per response, including all 242 NAOJ results pages (10,620,029 bytes), form, glossaries and detail checks. Responses are cached serially. No raw catalogue is checked in.

| Input | Date | Bytes | SHA-256 |
|---|---|---:|---|
| [Solar ASCII](https://eclipse.gsfc.nasa.gov/5MCSE/5MCSEcatalog.txt) | 2026-12-17 | 1,333,311 | `9967c3ae0e8bd761659c14bf18dce044927f114a71b96e722cea31bfcd97a344` |
| [Lunar ASCII](https://eclipse.gsfc.nasa.gov/5MCLE/5MKLEcatalog.txt) | 2026-12-17 | 1,400,382 | `d47586fc9c1c59338f234b3c6634c31744739887169f58d411ac766f3861fcf2` |
| [Solar Besselian elements](https://eclipse.gsfc.nasa.gov/eclipse_besselian_from_mysqldump2.csv) | 2026-12-17 | 5,952,576 | `44460be3ed5a5c69a7627af6ffa875c82c70872f067e2907d20b49068e792b44` |
| [JPL DE441](https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/linux_m13000p17000.441), shared records 125225–182977 | 2026-12-16 | 470,340,432 | `e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b` |
| [IAU SOFA C 2023-10-11](https://www.iausofa.org/2023-10-11c), ZIP | 2026-12-17 | 3,686,708 | `375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538` |

The DE441 parent spans −13200…17191. Only the overlap with the requested catalogues and library is relevant. The slice spans JD 979984.5…2828080.5 TDB and includes all search guards. SOFA `t_sofa_c` passed, as did [R’s standalone test](../23-probes/R/test.cpp) including cached Horizons directions and ranges. R’s `refchain.cpp` SHA-256 was `336d2c12ca26a3ba287a2d8f2d31068a98f2ef30079c32e138fa8e816055159f`.

From the repository root with the [shared inputs](README.md#shared-inputs), Clang C++17 and Python 3.12 with NumPy and requests, run the following. All binaries, responses and generated tables stay in `$TMPDIR/p23/W3/`. The fetcher reuses and checks its cache. A changed response on a fresh download needs review against the recorded manifest.

```sh
D=_analysis/23-probes/W3
python3 -B "$D/fetch.py"
bash "$D/build.sh"
python3 -B "$D/tables.py"
python3 -B "$D/verify.py"
```
