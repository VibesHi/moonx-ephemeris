# W5 · Longitude rates, retrograde cycles and constellation boundaries

17 December 2026 · library 3.3.0 at `21337aa` · [probes](../23-probes/W5/) · [inventory gaps 6 and 8](T0-inventory.md#gaps-no-task-covers-in-reader-priority-order)

[Rates](#longitude-rates) · [Lunar nodes](#lunar-nodes) · [Stations and cycles](#stations-and-cycles) · [Catalogue frames](#catalogue-frames) · [Sign changes](#sign-changes) · [Inputs and reproduction](#inputs-and-reproduction)

## What this means

- **The cycle selection held up.** The independent search and the public API agreed on the order and kind of 92,818 stations. All 46,401 complete cycles paired the correct turns and both shadow crossings. This includes 1,763 Chiron stations and 880 Chiron cycles.
- **Station timing depends on the era and the moving equinox.** In 1900–2100 the RMS difference was 7.00 s, worst 54.38 s. Over five millennia the worst was **+1,006.55 s** for Pluto on −1886-05-09. Changing the reference nutation alone accounts for 966.59 s of that case.
- **The largest sampled rate difference was 47.53″/day for Mercury.** The one-hour difference smooths the sharp change in bending behind the Sun. Even far from the Sun the fitted orbit’s slope can change at a segment boundary.
- **The mean node closely follows SOFA when given the same nutation.** The true node’s rate differed from the DE441 orbit-plane result by 1.99″/day RMS. The two rates had opposite signs at 1,951 of 365,250 samples, about 0.53%.
- **The fixed catalogue choice is small.** Applying an FK4 transformation at B1875 while keeping the library’s date rotation moved an ecliptic boundary by at most **0.683″**, a solar crossing by **16.25 s** and a lunar crossing by **1.39 s**. Only 14 of 3,718,254 sampled directions changed constellation.
- **The ancient date rotation matters more.** The two IAU 2006 precession formulations separate far from J2000. Including SOFA’s date rotation with FK4 moved the Scorpius start by up to **34.46″** and shifted a solar crossing by **812 s**. The J2000 chart alone cannot settle this choice.

For higher precision I would prioritize a consistent precession and nutation model across positions, rates and searches. Use the outer-planet stations and the two declination crossings as tests for any replacement. I would keep the present fixed catalogue mapping for now. The explicit FK4 model fits the published J2000 vertices less well. These are measurements of the existing code and reference alternatives. No size or speed claim is made for shipping SOFA.

## Scope and reading the tables

Residual tables give **N · signed mean / RMS / signed worst (TT date)**. Worst means greatest absolute magnitude. Positive means the library gives a larger angle, a more positive rate or a later time than the reference. To apply the corresponding change to the library, reverse the sign. Angular differences take the shortest arc. RMS includes bias. Dates use the proleptic Gregorian calendar with astronomical year zero. The probes retain Julian dates with fractions. Totals pool samples, so Mercury contributes more turns than Mars.

| Era | TT years included |
| --- | --- |
| A | Lower limit through −1001 |
| B | −1000 through −1 |
| C | 0 through 999 |
| D | 1000 through 1599 |
| E | 1600 through 1899 |
| F | 1900 through 2100 |
| G | 2101 through 2499 |
| H | 2500 through the upper limit |

I used the [actual public limits](../../src/math/utils.h), −40 to +10 Julian centuries of engine seconds. Those endpoints map to JD TT **990545.539522…–2816795.050597…** (−2001-12-03 to 3000-01-08). The short pieces outside the nominal −2000…+3000 grid are intentional. The major-body [DE441 file](https://ssd.jpl.nasa.gov/planets/eph_export.html) spans JED −3100015.5…8000016.5 (−13200…+17191). The cached slice covers JD 979984.5…2828080.5. Extending the API comparison beyond its supported dates would require extrapolation. SOFA supplies formulae without an annual cutoff. Their evaluation over this interval does not establish uniform physical accuracy. The two CDS catalogues specify fixed equinoxes and supply no annual events.

**Clock.** For an API instant `t` I used `TT = J2000 + (t − 64 + ΔT)/86400` with the library’s own UT argument to ΔT. At prescribed TT I inverted this bridge by fixed point iteration. I converted returned event times back to TT, with each residual assigned to its reference date. There is no comparison to a civil clock or external ΔT estimate. A change of ΔT by +1 s would advance the reported UT of a fixed TT event by about 1 s. The planet and mean-node rates are per TT day. The true-node routine takes its differences in engine seconds, so its score retains that small internal clock effect.

**Independent trajectory.** I used [R’s reference](R-chain.md#using-the-reference) directly for the eight planets’ station and shadow roots. For the shared rate grid, Moon vectors and sign searches I ported [B’s calculation](../23-probes/B/clock_check.py) and the [DE441 reader](../../tools/planets/de441.py) to [C++](../23-probes/W5/common.h). The port uses forward Chebyshev recurrences, SOFA `iauDtdb` at the geocentre, Earth from EMB and the geocentric Moon, iterated light time, `iauLd` for finite-distance planets, `iauAb`, `iauEcm06` and longitude nutation `iauNut06a`. It follows R’s `KeepBending` convention even through the disc, with the Sun at closest approach and limiter 6×10⁻⁶. The instantaneous geometric Moon and the apparent Sun have their own reductions. The public planet IDs are 1, 2 and system barycentres 4–9.

I checked the port against R’s `iauPn06a` rotation and state evaluator on 7,306 common TT epochs for each of ten bodies. Maximum longitude and derivative differences were 3.7×10⁻¹⁰″ and 3.4×10⁻⁸″/day. [Numerical controls](#numerical-controls) include the era splits. Both calculations share DE441 and SOFA. This checks the arithmetic, with [R’s Horizons test](R-chain.md#what-horizons-supplies-and-how-it-was-checked) providing the external check on the reduction.

### Chiron

[Horizons](https://ssd.jpl.nasa.gov/horizons/manual.html) provides the nominal small-body solution JPL#171 over JD TDB 2305447.5…2634166.5 (1600-01-01 to 2500-01-01). The positions in the library come from the same orbit. The observations span 1895–2026. The figures measure agreement with that integration, including long extrapolations of the orbit.

I used R’s cached **65,744** five-day TT observations of `2060;`, geocentre `500@399`. For each Q1 astrometric ICRF direction **p** and Q20 range ρ I reconstructed the emission point **Earth**(t) + ρ**p** at TDB t − ρ/c. I interpolated eight neighbouring barycentric vectors with their actual emission epochs, then solved the retarded direction and applied the same SOFA reductions as for planets. This keeps the rapid observer motion out of the interpolation. It is independent of the packed Chiron series.

The common rate grid intersects this span at JD TT 2305450.539522…–2634165.539522…. Search enumeration starts at 2305447.75, allowing for the initial unavailable light time, with 2634166.49 as the upper guard for independent shadow bracketing. The first and last stations are JD 2305536.635893 and 2634124.322981. The reference rates near the span edges have the expected signs (−235.55″/day at the lower guard, +144.60″/day at the upper). Those edge checks extend the local interpolant by about three days or less beyond the printed rows. Thinning to ten-day support changed station estimates by 0.084 s RMS, worst 1.42 s. This sensitivity check supplies no formal interpolation bound.

## Longitude rates

[The rate probe](../23-probes/W5/rates.cpp) calls `mdcPlanetLongitudeRate` every five TT days starting at the lower limit, plus the upper endpoint. It differentiates the independent apparent longitude by the fourth-order centred formula `(8 Δ(h) − Δ(2h))/(12 h)`, where Δ is the wrapped difference between the two sides. The half-step is 1/128 day, shortened to 1/4096 day within 1° of the Sun for the orbital part. I differentiated nutation separately. Solar separation here uses the astrometric ray and the deflector direction. A fixed 0.27° bin includes foreground passages. It is only an angular cut.

Across **2,987,752** samples the RMS was **0.05089″/day**. At least 3° from the Sun the RMS was **0.00623″/day**. Ten rate signs differed on the five-day grid, with a maximum absolute rate difference of 0.02121″/day among those ten. Larger errors can occur between samples.

| Series | Rate (″/day) | At least 3° (″/day) |
| --- | --- | --- |
| Mercury | 365,251 · 0.00014462 / 0.12804 / 47.533 (−1551-03-28) | 342,195 · −0.0002285 / 0.0148 / −0.41592 (2627-06-04) |
| Venus | 365,251 · 2.8061e−05 / 0.01339 / 5.1131 (−0309-11-17) | 351,179 · −9.3481e−06 / 0.006548 / 0.15648 (0562-05-20) |
| Mars | 365,251 · −6.822e−06 / 0.0061268 / −2.1446 (0578-05-01) | 355,534 · 4.2086e−06 / 0.0039962 / 0.091862 (−0585-07-13) |
| Jupiter | 365,251 · −6.032e−05 / 0.036858 / 9.1715 (2969-01-11) | 358,298 · 1.0229e−06 / 0.00314 / 0.021462 (−1905-03-14) |
| Saturn | 365,251 · −1.9096e−05 / 0.02983 / −10.845 (0223-12-29) | 359,685 · 9.5955e−07 / 0.0031067 / −0.019229 (−1995-10-02) |
| Uranus | 365,251 · 6.4256e−05 / 0.04509 / 9.5288 (1482-12-08) | 358,926 · 3.9767e−07 / 0.0030975 / 0.018734 (−1959-09-18) |
| Neptune | 365,251 · 3.8372e−06 / 0.013354 / 5.9691 (−0795-12-30) | 359,628 · 5.4932e−08 / 0.0030973 / −0.018971 (−1995-10-02) |
| Pluto | 365,251 · 2.2699e−05 / 0.010572 / 5.5127 (1027-12-29) | 364,713 · −7.6981e−07 / 0.0031003 / 0.019267 (−1998-10-13) |
| Chiron | 65,744 · −1.1862e−06 / 0.0004013 / −0.063902 (2369-04-22) | 65,430 · 2.7015e−07 / 0.00030217 / −0.0039875 (2436-06-04) |

<details>
<summary>Rate by era and solar separation, in arcseconds per day</summary>

| Series · era | All (″/day) | Below 0.27° | 0.27° to below 3° | At least 3° |
| --- | --- | --- | --- | --- |
| All · A | 584,440 · 5.7028e−05 / 0.076021 / 47.533 (−1551-03-28) | 119 · 0.28611 / 5.2932 / 47.533 (−1551-03-28) | 14,204 · 0.001035 / 0.011295 / −0.17733 (−1403-03-22) | 570,117 · −2.7045e−05 / 0.0085517 / −0.292 (−1289-02-14) |
| All · B | 584,384 · 2.2307e−05 / 0.02225 / −6.7745 (−0869-11-14) | 130 · 0.092808 / 1.4317 / −6.7745 (−0869-11-14) | 14,225 · 0.001229 / 0.010692 / 0.38736 (−0944-04-25) | 570,029 · −2.8967e−05 / 0.0061015 / −0.28401 (−0690-05-24) |
| All · C | 584,392 · −2.9801e−05 / 0.058327 / −32.104 (0665-04-25) | 139 · −0.13252 / 3.7648 / −32.104 (0665-04-25) | 14,202 · 0.0011427 / 0.010242 / −0.20774 (0761-04-07) | 570,051 · −2.6705e−05 / 0.0053776 / −0.27213 (0188-04-10) |
| All · D | 350,632 · −3.0038e−05 / 0.032134 / 9.5288 (1482-12-08) | 80 · −0.14072 / 2.1 / 9.5288 (1482-12-08) | 8,553 · 0.001154 / 0.0098807 / 0.1063 (1481-12-03) | 341,999 · −2.6738e−05 / 0.0049682 / −0.18541 (1080-03-05) |
| All · E | 197,226 · 0.00020718 / 0.079832 / 35.239 (1829-05-08) | 43 · 0.94486 / 5.3966 / 35.239 (1829-05-08) | 4,368 · 0.0012825 / 0.010162 / −0.12461 (1786-05-03) | 192,815 · −2.7847e−05 / 0.004667 / 0.22977 (1723-04-04) |
| All · F | 132,147 · 8.5476e−06 / 0.023736 / 7.6733 (1945-06-04) | 32 · 0.050067 / 1.4904 / 7.6733 (1945-06-04) | 2,950 · 0.0010615 / 0.010008 / −0.14277 (1977-05-02) | 129,165 · −2.7902e−05 / 0.0048793 / 0.30908 (1984-05-05) |
| All · G | 262,323 · −7.0116e−05 / 0.029427 / −9.1376 (2293-01-05) | 60 · −0.32412 / 1.9129 / −9.1376 (2293-01-05) | 5,812 · 0.0011952 / 0.010126 / 0.16944 (2245-06-06) | 256,451 · −2.2977e−05 / 0.0052312 / 0.30235 (2473-03-22) |
| All · H | 292,208 · 7.7478e−05 / 0.02352 / 9.1715 (2969-01-11) | 62 · 0.35146 / 1.5544 / 9.1715 (2969-01-11) | 7,185 · 0.0012597 / 0.011108 / 0.29232 (2734-04-24) | 284,961 · −2.8782e−05 / 0.0062031 / −0.41592 (2627-06-04) |
| All | 2,987,752 · 2.164e−05 / 0.050889 / 47.533 (−1551-03-28) | 665 · 0.091741 / 3.3842 / 47.533 (−1551-03-28) | 71,499 · 0.0011611 / 0.010573 / 0.38736 (−0944-04-25) | 2,915,588 · −2.7221e−05 / 0.0062282 / −0.41592 (2627-06-04) |

</details>

<details>
<summary>Each body by era, including the control with SOFA 2000B nutation</summary>

| Series · era | Rate (″/day) | With 2000B (″/day) | At least 3° (″/day) |
| --- | --- | --- | --- |
| Mercury · A | 73,055 · 0.00033273 / 0.20132 / 47.533 (−1551-03-28) | 73,055 · 0.00033418 / 0.20122 / 47.531 (−1551-03-28) | 68,418 · −0.00021348 / 0.017028 / −0.292 (−1289-02-14) |
| Mercury · B | 73,048 · 1.9997e−06 / 0.020622 / 2.9754 (−0499-04-13) | 73,048 · 3.9121e−07 / 0.02038 / 2.9749 (−0499-04-13) | 68,450 · −0.00023778 / 0.014197 / −0.28401 (−0690-05-24) |
| Mercury · C | 73,049 · −8.811e−05 / 0.14996 / −32.104 (0665-04-25) | 73,049 · −8.8079e−05 / 0.14995 / −32.105 (0665-04-25) | 68,443 · −0.00023006 / 0.013859 / −0.27213 (0188-04-10) |
| Mercury · D | 43,829 · 1.0342e−07 / 0.020714 / −2.2378 (1198-04-26) | 43,829 · 3.1171e−07 / 0.020708 / −2.2378 (1198-04-26) | 41,063 · −0.00021108 / 0.01315 / −0.18541 (1080-03-05) |
| Mercury · E | 21,914 · 0.0017401 / 0.23913 / 35.239 (1829-05-08) | 21,914 · 0.0017402 / 0.23913 / 35.239 (1829-05-08) | 20,528 · −0.00024961 / 0.013149 / 0.22977 (1723-04-04) |
| Mercury · F | 14,683 · −2.7785e−05 / 0.014033 / 0.30908 (1984-05-05) | 14,683 · −2.7793e−05 / 0.014032 / 0.30894 (1984-05-05) | 13,765 · −0.00025158 / 0.01375 / 0.30908 (1984-05-05) |
| Mercury · G | 29,147 · −0.00028639 / 0.04428 / −7.0298 (2355-05-16) | 29,147 · −0.00028629 / 0.044281 / −7.03 (2355-05-16) | 27,307 · −0.00022388 / 0.014598 / 0.30235 (2473-03-22) |
| Mercury · H | 36,526 · 0.00014843 / 0.024369 / 3.0311 (2993-05-20) | 36,526 · 0.00014862 / 0.024366 / 3.0315 (2993-05-20) | 34,221 · −0.00023946 / 0.016308 / −0.41592 (2627-06-04) |
| Venus · A | 73,055 · −4.2179e−05 / 0.014875 / −3.2267 (−1402-05-11) | 73,055 · −4.0729e−05 / 0.01355 / −3.2235 (−1402-05-11) | 70,231 · −1.0587e−05 / 0.0089413 / −0.1066 (−1929-07-18) |
| Venus · B | 73,048 · 0.00012712 / 0.022664 / 5.1131 (−0309-11-17) | 73,048 · 0.00012551 / 0.02245 / 5.1155 (−0309-11-17) | 70,239 · −1.7065e−05 / 0.0062177 / 0.14231 (−0196-07-13) |
| Venus · C | 73,049 · 1.0069e−05 / 0.0056151 / 0.15648 (0562-05-20) | 73,049 · 1.0101e−05 / 0.0054819 / 0.15498 (0562-05-20) | 70,242 · 7.6153e−07 / 0.0056725 / 0.15648 (0562-05-20) |
| Venus · D | 43,829 · 7.0552e−06 / 0.0049625 / 0.090109 (1027-08-11) | 43,829 · 7.2634e−06 / 0.004949 / 0.090383 (1027-08-11) | 42,141 · −1.1505e−05 / 0.0050173 / 0.090109 (1027-08-11) |
| Venus · E | 21,914 · 1.8109e−06 / 0.004967 / −0.07387 (1748-08-30) | 21,914 · 1.8566e−06 / 0.0049601 / −0.073882 (1748-08-30) | 21,068 · −2.6318e−05 / 0.0049918 / −0.07387 (1748-08-30) |
| Venus · F | 14,683 · −1.321e−06 / 0.0051532 / 0.092666 (2022-01-06) | 14,683 · −1.3288e−06 / 0.0051457 / 0.092809 (2022-01-06) | 14,120 · −1.5923e−05 / 0.0052145 / 0.092666 (2022-01-06) |
| Venus · G | 29,147 · 9.085e−05 / 0.014276 / 2.2234 (2121-12-08) | 29,147 · 9.0946e−05 / 0.014275 / 2.2235 (2121-12-08) | 28,023 · 1.4648e−06 / 0.0059168 / 0.12705 (2487-03-29) |
| Venus · H | 36,526 · 9.078e−06 / 0.0064996 / 0.12961 (2551-03-14) | 36,526 · 9.2715e−06 / 0.0064882 / 0.12932 (2551-03-14) | 35,115 · −4.8734e−06 / 0.0065702 / 0.12961 (2551-03-14) |
| Mars · A | 73,055 · −2.1925e−05 / 0.0093998 / −1.8142 (−1748-10-12) | 73,055 · −2.0475e−05 / 0.0072322 / −1.8127 (−1748-10-12) | 71,112 · 4.0917e−06 / 0.0065836 / −0.071937 (−1913-04-25) |
| Mars · B | 73,048 · 3.198e−06 / 0.0040213 / 0.091862 (−0585-07-13) | 73,048 · 1.5895e−06 / 0.0024782 / 0.086033 (−0585-07-13) | 71,105 · 3.0315e−06 / 0.0040318 / 0.091862 (−0585-07-13) |
| Mars · C | 73,049 · −2.4275e−05 / 0.0083796 / −2.1446 (0578-05-01) | 73,049 · −2.4244e−05 / 0.0082872 / −2.143 (0578-05-01) | 71,109 · 5.3824e−06 / 0.0027083 / 0.089834 (0250-06-25) |
| Mars · D | 43,829 · 3.3071e−06 / 0.0024188 / 0.13787 (1423-11-03) | 43,829 · 3.5154e−06 / 0.0023912 / 0.13727 (1423-11-03) | 42,666 · −9.548e−08 / 0.0023461 / −0.061986 (1115-03-23) |
| Mars · E | 21,914 · 1.171e−05 / 0.0022373 / 0.058581 (1783-09-16) | 21,914 · 1.1756e−05 / 0.0022225 / 0.058783 (1783-09-16) | 21,336 · 1.4319e−05 / 0.0022562 / 0.058581 (1783-09-16) |
| Mars · F | 14,683 · 3.9495e−06 / 0.0023069 / −0.048312 (2014-02-17) | 14,683 · 3.9417e−06 / 0.0022921 / −0.048101 (2014-02-17) | 14,280 · 6.8472e−06 / 0.0023342 / −0.048312 (2014-02-17) |
| Mars · G | 29,147 · 1.9862e−06 / 0.0025998 / 0.075806 (2345-04-23) | 29,147 · 2.0815e−06 / 0.002584 / 0.075624 (2345-04-23) | 28,377 · 4.4205e−06 / 0.0026162 / 0.075806 (2345-04-23) |
| Mars · H | 36,526 · 3.6206e−06 / 0.0028845 / −0.090651 (2887-08-19) | 36,526 · 3.8142e−06 / 0.0028578 / −0.090971 (2887-08-19) | 35,549 · 2.3171e−06 / 0.0029182 / −0.090651 (2887-08-19) |
| Jupiter · A | 73,055 · −9.6751e−05 / 0.026059 / −6.8483 (−1705-11-26) | 73,055 · −9.5301e−05 / 0.025369 / −6.8532 (−1705-11-26) | 71,673 · 5.7702e−07 / 0.0060569 / 0.021462 (−1905-03-14) |
| Jupiter · B | 73,048 · 5.8266e−05 / 0.0095763 / 1.8785 (−0756-12-10) | 73,048 · 5.6657e−05 / 0.0090432 / 1.8738 (−0756-12-10) | 71,665 · 3.0625e−06 / 0.0031696 / 0.013495 (−0934-10-30) |
| Jupiter · C | 73,049 · −8.0972e−05 / 0.046519 / −8.0017 (0252-12-16) | 73,049 · −8.094e−05 / 0.046505 / −8.0036 (0252-12-16) | 71,662 · 2.0564e−07 / 0.001315 / 0.012026 (0335-06-20) |
| Jupiter · D | 43,829 · −0.00025164 / 0.044538 / −8.9903 (1177-12-22) | 43,829 · −0.00025143 / 0.044538 / −8.9906 (1177-12-22) | 42,988 · 7.6844e−07 / 0.00063425 / 0.012412 (1225-08-12) |
| Jupiter · E | 21,914 · 2.3891e−06 / 0.00066215 / 0.027264 (1853-12-28) | 21,914 · 2.4348e−06 / 0.00061038 / 0.026508 (1853-12-28) | 21,497 · 5.0211e−07 / 0.00059407 / 0.011128 (1807-05-14) |
| Jupiter · F | 14,683 · −0.00011427 / 0.014549 / −1.7597 (2044-01-06) | 14,683 · −0.00011428 / 0.014547 / −1.7597 (2044-01-06) | 14,404 · 4.4694e−08 / 0.00057684 / 0.011288 (1996-08-10) |
| Jupiter · G | 29,147 · −0.00024261 / 0.055362 / −9.1376 (2293-01-05) | 29,147 · −0.00024251 / 0.055361 / −9.1376 (2293-01-05) | 28,592 · 1.1061e−06 / 0.00060618 / −0.0084917 (2484-08-11) |
| Jupiter · H | 36,526 · 0.00017578 / 0.052953 / 9.1715 (2969-01-11) | 36,526 · 0.00017597 / 0.05295 / 9.1716 (2969-01-11) | 35,817 · 4.1416e−07 / 0.00073325 / −0.012351 (2865-09-23) |
| Saturn · A | 73,055 · 0.00010755 / 0.032891 / 8.6908 (−1706-06-14) | 73,055 · 0.000109 / 0.032327 / 8.6894 (−1706-06-14) | 71,950 · 1.5227e−06 / 0.0060437 / −0.019229 (−1995-10-02) |
| Saturn · B | 73,048 · −7.9807e−05 / 0.02176 / −5.8163 (−0646-06-22) | 73,048 · −8.1415e−05 / 0.021529 / −5.8153 (−0646-06-22) | 71,946 · 2.1417e−06 / 0.0031385 / −0.010491 (−0916-03-14) |
| Saturn · C | 73,049 · −5.5187e−05 / 0.048586 / −10.845 (0223-12-29) | 73,049 · −5.5155e−05 / 0.04857 / −10.844 (0223-12-29) | 71,935 · 4.2578e−07 / 0.0012395 / −0.0062226 (0074-05-18) |
| Saturn · D | 43,829 · −0.00013464 / 0.029336 / −6.1281 (1402-01-12) | 43,829 · −0.00013443 / 0.029334 / −6.1283 (1402-01-12) | 43,155 · −3.1118e−08 / 0.00043661 / 0.0031917 (1402-08-05) |
| Saturn · E | 21,914 · 4.4115e−05 / 0.0074141 / 1.0904 (1608-01-12) | 21,914 · 4.4161e−05 / 0.0074113 / 1.0906 (1608-01-12) | 21,585 · −1.2372e−06 / 0.00034267 / −0.0036054 (1786-05-03) |
| Saturn · F | 14,683 · −6.4084e−06 / 0.00078597 / −0.073261 (1961-01-11) | 14,683 · −6.4162e−06 / 0.00074034 / −0.072927 (1961-01-11) | 14,453 · 4.4325e−08 / 0.00034462 / 0.0034887 (2088-08-07) |
| Saturn · G | 29,147 · −1.509e−06 / 0.00046407 / −0.027215 (2417-07-24) | 29,147 · −1.4137e−06 / 0.00038085 / −0.027239 (2417-07-24) | 28,703 · −4.064e−08 / 0.00035682 / 0.00452 (2117-07-07) |
| Saturn · H | 36,526 · 2.7799e−06 / 0.00060008 / 0.050403 (2639-01-27) | 36,526 · 2.9734e−06 / 0.00045534 / 0.050563 (2639-01-27) | 35,958 · 2.2091e−06 / 0.00047773 / 0.0050871 (2619-07-16) |
| Uranus · A | 73,055 · 0.00018165 / 0.059652 / 8.439 (−1829-05-15) | 73,055 · 0.0001831 / 0.059402 / 8.4468 (−1829-05-15) | 71,799 · −1.1976e−06 / 0.0060341 / 0.018734 (−1959-09-18) |
| Uranus · B | 73,048 · −3.8817e−05 / 0.040312 / −6.7745 (−0869-11-14) | 73,048 · −4.0425e−05 / 0.040201 / −6.778 (−0869-11-14) | 71,762 · 2.5495e−06 / 0.0031329 / −0.010476 (−0991-03-18) |
| Uranus · C | 73,049 · −1.3673e−05 / 0.0091017 / −2.1371 (0435-05-26) | 73,049 · −1.3642e−05 / 0.0090188 / −2.1376 (0435-05-26) | 71,796 · 8.0344e−07 / 0.0012223 / 0.0049308 (0015-04-08) |
| Uranus · D | 43,829 · 1.3857e−05 / 0.065293 / 9.5288 (1482-12-08) | 43,829 · 1.4065e−05 / 0.065291 / 9.5284 (1482-12-08) | 43,069 · −3.5164e−07 / 0.00039089 / −0.0020672 (1116-02-06) |
| Uranus · E | 21,914 · 6.0798e−05 / 0.0094794 / 1.3646 (1733-12-07) | 21,914 · 6.0843e−05 / 0.0094779 / 1.3649 (1733-12-07) | 21,535 · 2.0418e−07 / 0.0002806 / −0.0017601 (1714-06-30) |
| Uranus · F | 14,683 · 0.00051052 / 0.063361 / 7.6733 (1945-06-04) | 14,683 · 0.00051051 / 0.063361 / 7.6734 (1945-06-04) | 14,435 · −1.117e−06 / 0.00027928 / 0.0017533 (2004-06-29) |
| Uranus · G | 29,147 · −0.00019132 / 0.050544 / −8.0073 (2235-12-06) | 29,147 · −0.00019122 / 0.050543 / −8.0072 (2235-12-06) | 28,642 · 6.6194e−07 / 0.00028645 / −0.0022006 (2400-07-03) |
| Uranus · H | 36,526 · 0.00027855 / 0.031246 / 4.3471 (2698-06-01) | 36,526 · 0.00027874 / 0.031247 / 4.3478 (2698-06-01) | 35,888 · −1.1163e−07 / 0.00041411 / −0.0034501 (2929-09-08) |
| Neptune · A | 73,055 · −2.4055e−06 / 0.0060414 / −0.052857 (−1127-12-20) | 73,055 · −9.556e−07 / 0.00030529 / −0.051747 (−1127-12-20) | 71,983 · −1.5986e−06 / 0.0060343 / −0.018971 (−1995-10-02) |
| Neptune · B | 73,048 · 6.9806e−05 / 0.026681 / 5.9691 (−0795-12-30) | 73,048 · 6.8197e−05 / 0.026478 / 5.9676 (−0795-12-30) | 71,923 · 1.792e−06 / 0.003131 / −0.010556 (−0991-03-18) |
| Neptune · C | 73,049 · 1.0997e−05 / 0.0042497 / 1.0757 (0193-01-09) | 73,049 · 1.1028e−05 / 0.0040771 / 1.077 (0193-01-09) | 71,923 · −2.1881e−08 / 0.0012199 / 0.0048281 (0015-04-08) |
| Neptune · D | 43,829 · −4.1181e−06 / 0.0007014 / −0.094274 (1014-01-16) | 43,829 · −3.9098e−06 / 0.00059451 / −0.094686 (1014-01-16) | 43,152 · 4.4838e−08 / 0.00038227 / 0.0017536 (1002-09-21) |
| Neptune · E | 21,914 · 3.716e−06 / 0.001255 / −0.11322 (1758-08-08) | 21,914 · 3.7617e−06 / 0.0012278 / −0.11312 (1758-08-08) | 21,571 · 4.9963e−07 / 0.0002684 / 0.001922 (1874-10-29) |
| Neptune · F | 14,683 · −0.00028801 / 0.024797 / −2.6514 (1918-07-31) | 14,683 · −0.00028802 / 0.024796 / −2.6511 (1918-07-31) | 14,438 · −4.2009e−07 / 0.00026597 / 0.0015774 (1954-11-14) |
| Neptune · G | 29,147 · 7.5609e−07 / 0.0013763 / −0.16729 (2335-02-10) | 29,147 · 8.5141e−07 / 0.0013509 / −0.1669 (2335-02-10) | 28,695 · 2.2595e−07 / 0.0002725 / 0.0015204 (2494-11-17) |
| Neptune · H | 36,526 · −5.285e−07 / 0.0004515 / −0.029562 (2501-02-14) | 36,526 · −3.3497e−07 / 0.00022222 / −0.029763 (2501-02-14) | 35,943 · −1.5611e−07 / 0.00040133 / 0.0027936 (2794-10-06) |
| Pluto · A | 73,055 · −2.4474e−06 / 0.0060908 / 0.2014 (−1037-06-02) | 73,055 · −9.9751e−07 / 0.00083351 / 0.20256 (−1037-06-02) | 72,951 · −4.2515e−06 / 0.0060444 / 0.019267 (−1998-10-13) |
| Pluto · B | 73,048 · 3.6691e−05 / 0.010161 / 2.6126 (−0949-12-03) | 73,048 · 3.5082e−05 / 0.0096939 / 2.6199 (−0949-12-03) | 72,939 · 8.4317e−07 / 0.0031314 / −0.010451 (−0970-09-19) |
| Pluto · C | 73,049 · 2.7444e−06 / 0.0014569 / 0.15557 (0445-06-22) | 73,049 · 2.7758e−06 / 0.00081034 / 0.15724 (0445-06-22) | 72,941 · −2.1077e−07 / 0.0012189 / 0.0048704 (0015-04-08) |
| Pluto · D | 43,829 · 0.00012577 / 0.026335 / 5.5127 (1027-12-29) | 43,829 · 0.00012598 / 0.026332 / 5.5126 (1027-12-29) | 43,765 · −1.4385e−07 / 0.00038028 / 0.0017735 (1020-10-01) |
| Pluto · E | 21,914 · 4.367e−07 / 0.00026926 / 0.0057064 (1771-01-07) | 21,914 · 4.8245e−07 / 6.8536e−05 / 0.0058526 (1771-01-07) | 21,887 · −3.0196e−08 / 0.00026554 / 0.0015483 (1874-10-29) |
| Pluto · F | 14,683 · 3.6658e−07 / 0.00026488 / 0.0038901 (2019-01-12) | 14,683 · 3.5874e−07 / 6.545e−05 / 0.0041542 (2019-01-12) | 14,656 · −5.913e−08 / 0.00026186 / 0.0014909 (1954-11-14) |
| Pluto · G | 29,147 · −5.3542e−07 / 0.0002755 / −0.0095983 (2425-07-17) | 29,147 · −4.401e−07 / 8.1048e−05 / −0.0094058 (2425-07-17) | 29,104 · −2.0365e−07 / 0.0002695 / 0.0015446 (2308-11-03) |
| Pluto · H | 36,526 · 2.1176e−06 / 0.00055587 / 0.073551 (2763-01-22) | 36,526 · 2.3111e−06 / 0.00039588 / 0.073985 (2763-01-22) | 36,470 · −8.1857e−08 / 0.00039809 / −0.0021602 (2774-08-12) |
| Chiron · E | 21,914 · −4.5411e−07 / 0.00030655 / −0.0076157 (1876-04-16) | 21,914 · −4.0837e−07 / 0.00015971 / −0.0075402 (1876-04-16) | 21,808 · 2.3682e−07 / 0.00029974 / −0.0034184 (1652-04-15) |
| Chiron · F | 14,683 · −1.1577e−07 / 0.00033116 / −0.018354 (1977-04-22) | 14,683 · −1.2361e−07 / 0.00021165 / −0.018342 (1977-04-22) | 14,614 · 5.3707e−07 / 0.00028894 / 0.0026615 (1943-03-02) |
| Chiron · G | 29,147 · −2.2759e−06 / 0.00048719 / −0.063902 (2369-04-22) | 29,147 · −2.1805e−06 / 0.00041042 / −0.064021 (2369-04-22) | 29,008 · 1.6073e−07 / 0.00031039 / −0.0039875 (2436-06-04) |

</details>

### Near the Sun and at segment joins

The [public header](../../src/mdc_planets.h) gives rough errors for the ±1 h difference. A separate [control](../23-probes/W5/control.cpp) at JD TT **1154655.539522** (−1551-03-28) puts Mercury **0.05789°** from the Sun and behind its disc. The public rate was 7876.0820″/day. R gave 7828.5493″/day with a short step and 7876.0218″/day over ±1 h. Thus **47.47″/day** of the **47.53″/day** difference comes from averaging across the changing light deflection. All five grid samples with an absolute error above 15″/day were Mercury behind the Sun. This test kept bending on both sides. Switching to Horizons’ suppression inside the disc would introduce a different discontinuity.

At all 10,189 points within 1°, reducing R’s step from 1/4096 to 1/16384 day changed the rate by at most 0.000024″/day. Outside 1°, halving the step on every hundredth grid epoch gave a maximum change below 0.000001″/day. Matching the hour interval on the reference and using 2000B left 0.01151″/day RMS within 1°. The corresponding short-step versus hour comparison is below.

<details>
<summary>Near-Sun controls by era</summary>

| Series · era | ±1 h minus short derivative (″/day) | Library minus ±1 h control (″/day) | R step check (″/day) |
| --- | --- | --- | --- |
| All · A | 1,979 · 0.017875 / 1.2984 / 47.473 (−1551-03-28) | 1,979 · 0.00045946 / 0.015206 / 0.29341 (−1402-05-11) | 1,979 · −3.7942e−08 / 9.749e−07 / 3.9395e−06 (−1963-03-18) |
| All · B | 2,007 · 0.0066911 / 0.36229 / −6.8989 (−0869-11-14) | 2,007 · 0.0004047 / 0.01416 / 0.42611 (−0422-05-19) | 2,007 · −8.6098e−09 / 8.9465e−07 / −4.1897e−06 (−0590-12-11) |
| All · C | 2,054 · −0.0080822 / 0.97879 / −32.222 (0665-04-25) | 2,054 · 5.84e−05 / 0.011827 / −0.32573 (0578-05-01) | 2,054 · −2.0572e−08 / 7.2836e−07 / −3.1266e−06 (0428-11-18) |
| All · D | 1,217 · −0.0088698 / 0.53775 / 9.5053 (1482-12-08) | 1,217 · 3.9792e−05 / 0.006345 / −0.086006 (1213-11-03) | 1,217 · −1.3483e−08 / 6.7497e−07 / −2.939e−06 (1497-02-02) |
| All · E | 629 · 0.06539 / 1.4105 / 35.23 (1829-05-08) | 629 · 0.00016063 / 0.0064033 / 0.073977 (1608-01-12) | 629 · 7.5575e−09 / 8.8617e−07 / 1.1537e−05 (1798-10-22) |
| All · F | 424 · 0.0049019 / 0.40745 / 7.6252 (1945-06-04) | 424 · −7.3968e−05 / 0.0068548 / −0.072681 (2044-01-06) | 424 · −6.689e−08 / 6.7078e−07 / −2.939e−06 (1981-11-22) |
| All · G | 838 · −0.022145 / 0.51387 / −9.209 (2293-01-05) | 838 · −0.0001106 / 0.0065002 / −0.07884 (2446-05-28) | 838 · −4.479e−08 / 1.1066e−06 / −2.3543e−05 (2196-10-20) |
| All · H | 1,041 · 0.021982 / 0.38222 / 9.3183 (2969-01-11) | 1,041 · −8.0225e−05 / 0.0083495 / −0.1467 (2969-01-11) | 1,041 · 3.3492e−08 / 7.2976e−07 / 3.0015e−06 (2844-11-17) |
| All | 10,189 · 0.0067663 / 0.8645 / 47.473 (−1551-03-28) | 10,189 · 0.00017503 / 0.011511 / 0.42611 (−0422-05-19) | 10,189 · −1.7402e−08 / 8.5203e−07 / −2.3543e−05 (2196-10-20) |

</details>

[The join probe](../23-probes/W5/joins.cpp) tested two seconds before and after each of 72,228 body or EMB segment transitions, using the earlier evaluation’s light time to locate the body switch. These samples are separate from the five-day scores. The API takes both differences on the segment selected by the centre. Its error can still jump when that centre crosses a join. The largest after-minus-before change in error was **+0.857″/day** for Mercury on 2848-07-22. Its error just before that join was **−0.544″/day** even beyond 3° from the Sun. The header's approximate 0.02″/day for Mercury should be distinguished from total error against an independent trajectory.

One join sample had opposite signs, Pluto on −0338-08-06. [Nine starts](../23-probes/W5/spots.cpp) around this case found the same retrograde turn within 0.13 s of each other. The API was 196.28 s late against R and 3.16 s late with the reference switched to 2000B.

<details>
<summary>Join samples and changes across the join by era</summary>

| Series · era | Join samples (″/day) | Beyond 3° | After minus before |
| --- | --- | --- | --- |
| All · A | 28,384 · 0.00010962 / 0.039498 / 0.4063 (−1681-04-26) | 27,512 · 1.4094e−07 / 0.039343 / 0.4063 (−1681-04-26) | 14,192 · 8.7546e−05 / 0.059938 / 0.7005 (−1420-05-26) |
| All · B | 28,408 · 5.8303e−05 / 0.04177 / 0.9862 (−0624-04-11) | 27,422 · −7.7734e−05 / 0.040763 / −0.41422 (−0502-03-27) | 14,204 · −6.5625e−05 / 0.063208 / 0.7191 (−0542-04-14) |
| All · C | 28,382 · −0.00019122 / 0.039752 / 0.44349 (0721-04-25) | 27,490 · −0.00026615 / 0.039547 / 0.44349 (0721-04-25) | 14,191 · 2.8286e−05 / 0.061436 / 0.84844 (0721-04-25) |
| All · D | 17,040 · −1.9254e−05 / 0.037092 / −0.4099 (1451-04-22) | 16,478 · −0.00015162 / 0.036851 / −0.4099 (1451-04-22) | 8,520 · 0.00015157 / 0.058009 / −0.6531 (1364-05-23) |
| All · E | 9,336 · 0.00037178 / 0.036126 / 0.36481 (1625-06-24) | 9,044 · 0.00027547 / 0.036004 / 0.36481 (1625-06-24) | 4,668 · −2.1437e−05 / 0.055899 / −0.54746 (1625-06-24) |
| All · F | 6,270 · 0.00018263 / 0.03734 / −0.32994 (1970-09-04) | 6,054 · 0.00011978 / 0.037242 / −0.32994 (1970-09-04) | 3,135 · −0.00012311 / 0.057241 / 0.52847 (1984-05-05) |
| All · G | 12,430 · 0.0015789 / 0.11725 / 8.6697 (2234-11-30) | 12,012 · 0.00010478 / 0.040681 / 0.37148 (2101-05-24) | 6,215 · −2.6133e−05 / 0.062839 / 0.61598 (2355-06-22) |
| All · H | 14,206 · −9.3773e−05 / 0.052992 / −0.54359 (2848-07-22) | 13,732 · −0.00028177 / 0.052614 / −0.54359 (2848-07-22) | 7,103 · −0.00011926 / 0.082098 / 0.85665 (2848-07-22) |
| All | 144,456 · 0.00015176 / 0.052215 / 8.6697 (2234-11-30) | 139,744 · −8.1125e−05 / 0.040704 / −0.54359 (2848-07-22) | 72,228 · 7.0266e−06 / 0.063062 / 0.85665 (2848-07-22) |

</details>

## Lunar nodes

[Both kinds](../../src/mdc_astro.h) return longitude and rate. [The node probe](../23-probes/W5/nodes.cpp) used **365,250** TT epochs five days apart starting at JD 990546.0. It took fourth-order differences of independent node longitudes at h = 1/32 day.

- **Mean, kind 0.** SOFA `iauFaom03(T)` gives the [IERS 2010 equation 5.43](https://iers-conventions.obspm.fr/content/chapter5/icc5.pdf) mean longitude. The public answer adds nutation in longitude. With SOFA `iauNut00b` the worst difference in the complete longitude was 3.1×10⁻⁸″ or less and the rate agreed within 0.000015″/day. With `iauNut06a` the longitude RMS becomes 0.261″. The large change comes from the nutation choice. The older bit-identity result in [accuracy §11](../../docs/accuracy.md) concerns the polynomial alone.
- **True, kind 1.** At each instant I crossed DE441’s geometric geocentric lunar position with its analytical velocity in inertial axes, rotated that normal **h** to the mean ecliptic of date, and used `atan2(hₓ, −hᵧ) + Δψ`. This is the ascending intersection of the instantaneous orbit plane and the ecliptic. No lunar light time enters. At JD TT 1460541.0, the library’s 42.7154775004° versus 42.7090159599° gave **+23.26″**, above the older 20.3″ sample maximum. The worst rate difference was **+10.74″/day** on 2665-02-19.

| Series · era | Mean λ (″) | Mean rate (″/day) | True λ (″) | True rate (″/day) |
| --- | --- | --- | --- | --- |
| All · A | 73,055 · 0.002721 / 0.50604 / −0.95655 (−1987-12-29) | 73,055 · −1.4483e−06 / 0.0060341 / −0.018665 (−1956-09-07) | 73,055 · −0.4282 / 5.0963 / −22.334 (−1939-11-17) | 73,055 · 0.00053668 / 2.0205 / 10.659 (−1131-01-20) |
| All · B | 73,048 · 0.00011331 / 0.27001 / −0.55295 (−1000-06-18) | 73,048 · 1.6121e−06 / 0.0031304 / −0.010631 (−0991-03-18) | 73,048 · 0.50695 / 5.9741 / 23.262 (−0714-09-21) | 73,048 · 0.00025622 / 2.0076 / 10.581 (−0427-06-04) |
| All · C | 73,049 · −0.00091016 / 0.10575 / −0.25172 (0005-06-14) | 73,049 · −3.3519e−08 / 0.0012178 / 0.0049052 (0015-04-08) | 73,049 · 0.23066 / 5.5074 / 22.117 (0179-09-25) | 73,049 · −0.00027015 / 1.9909 / 10.711 (0860-02-12) |
| All · D | 43,829 · −4.235e−05 / 0.024946 / −0.065109 (1010-06-26) | 43,829 · −1.978e−07 / 0.00037677 / 0.0017331 (1019-09-12) | 43,829 · −2.394 / 4.9635 / −18.833 (1488-08-23) | 43,829 · 0.00062556 / 1.9803 / 10.225 (1471-06-19) |
| All · E | 21,914 · −0.00022064 / 0.0036281 / 0.011086 (1615-04-05) | 21,914 · −5.1732e−08 / 0.00026025 / 0.0014819 (1833-02-01) | 21,914 · −3.7322 / 5.3193 / −19.334 (1839-11-22) | 21,914 · −0.0013694 / 1.9713 / 10.224 (1807-05-29) |
| All · F | 14,683 · −0.00020277 / 0.00064219 / −0.0027756 (1990-11-05) | 14,683 · 3.4279e−08 / 0.0002566 / 0.0013676 (1972-11-24) | 14,683 · −4.3882 / 5.5817 / −18.818 (2043-05-01) | 14,683 · −8.8493e−05 / 1.97 / 9.718 (1989-03-30) |
| All · G | 29,147 · 0.00019131 / 0.0056367 / −0.01709 (2499-01-10) | 29,147 · −1.1379e−07 / 0.00026315 / 0.001596 (2326-11-14) | 29,147 · −3.9455 / 5.1076 / −18.891 (2193-11-10) | 29,147 · 0.0011725 / 1.9624 / 10.365 (2157-10-20) |
| All · H | 36,525 · −2.274e−05 / 0.027779 / −0.066197 (2983-07-07) | 36,525 · −1.8554e−07 / 0.00039282 / 0.0017542 (2992-09-22) | 36,525 · −0.47308 / 3.6612 / −17.445 (2502-10-17) | 36,525 · −0.0014269 / 1.9556 / 10.738 (2665-02-19) |
| All | 365,250 · 0.00037139 / 0.26113 / −0.95655 (−1987-12-29) | 365,250 · −2.7061e−08 / 0.0030957 / −0.018665 (−1956-09-07) | 365,250 · −0.98789 / 5.2657 / 23.262 (−0714-09-21) | 365,250 · 4.4783e−05 / 1.9912 / 10.738 (2665-02-19) |

[The implementation](../../src/astro/mdc_astro.cpp) estimates velocity and acceleration from the core Moon at ±1 h in moving axes. To check that convention I also differentiated DE441 position **after** rotating each sample, then differentiated the resulting node. Over 21,485 epochs (every seventeenth sample) its residuals were 5.28″ and 1.99″/day RMS. The true rate differed from the numerical derivative of the library’s own node by 0.00969″/day RMS. The much larger independent error persists with either velocity convention. Halving the independent inertial node step changed rates by at most 0.0000047″/day on the subset.

<details>
<summary>Mean node with matched nutation, opposite true-rate signs and rotating-axis controls</summary>

| Series · era | Mean λ with 2000B (″) | Mean rate with 2000B (″/day) | True rate if signs differ (″/day) |
| --- | --- | --- | --- |
| All · A | 73,055 · 1.2734e−15 / 3.3894e−13 / 9.16e−11 (−1185-05-29) | 73,055 · 3.4042e−10 / 5.1091e−06 / −1.4996e−05 (−1920-06-20) | 410 · 1.6391 / 3.6286 / 9.9656 (−1785-05-25) |
| All · B | 73,048 · −2.4808e−12 / 1.2618e−08 / −3.0045e−08 (−0860-12-06) | 73,048 · −5.2982e−10 / 5.1026e−06 / −1.4292e−05 (−0097-07-10) | 398 · 1.8045 / 3.9248 / 10.581 (−0427-06-04) |
| All · C | 73,049 · 6.0124e−12 / 4.4166e−09 / 1.5206e−08 (0574-04-02) | 73,049 · −7.8095e−11 / 5.0985e−06 / −1.4195e−05 (0052-11-24) | 378 · 1.4693 / 3.5571 / 9.6738 (0135-09-01) |
| All · D | 43,829 · −3.3171e−12 / 2.0214e−09 / −7.6944e−09 (1283-03-21) | 43,829 · −5.1066e−10 / 5.1097e−06 / −1.3873e−05 (1278-12-22) | 232 · 2.1404 / 3.9447 / 9.9526 (1564-06-26) |
| All · E | 21,914 · −8.2653e−12 / 1.0675e−09 / 4.0304e−09 (1653-12-16) | 21,914 · 8.4605e−10 / 5.1065e−06 / −1.4098e−05 (1800-12-16) | 115 · 2.3596 / 4.0212 / 10.224 (1807-05-29) |
| All · F | 14,683 · −1.6496e−12 / 2.3817e−10 / −1.0992e−09 (1913-09-30) | 14,683 · −3.962e−10 / 5.1004e−06 / −1.335e−05 (2004-06-04) | 99 · 1.3329 / 3.4346 / 8.9409 (1918-06-16) |
| All · G | 29,147 · 5.5877e−12 / 9.21e−10 / −4.0304e−09 (2279-02-23) | 29,147 · −1.8229e−10 / 5.1062e−06 / −1.3997e−05 (2340-12-20) | 131 · 1.6168 / 3.6226 / 8.7036 (2254-05-25) |
| All · H | 36,525 · −1.2118e−11 / 2.2092e−09 / −7.6944e−09 (2544-09-06) | 36,525 · 3.9734e−11 / 5.1174e−06 / −1.3934e−05 (2862-12-13) | 188 · 1.3609 / 3.5023 / 9.7107 (2742-08-30) |
| All | 365,250 · −1.0196e−12 / 6.0713e−09 / −3.0045e−08 (−0860-12-06) | 365,250 · −9.0508e−11 / 5.1058e−06 / −1.4996e−05 (−1920-06-20) | 1,951 · 1.6982 / 3.7184 / 10.581 (−0427-06-04) |

| Series · era | Rotating λ (″) | Rotating rate (″/day) | Own derivative (″/day) |
| --- | --- | --- | --- |
| All · A | 4,297 · −0.42915 / 5.1326 / −19.303 (−1771-10-23) | 4,297 · 0.0054371 / 2.0253 / 8.5807 (−1263-05-18) | 4,297 · 0.00015198 / 0.014002 / −0.062961 (−1168-07-23) |
| All · B | 4,297 · 0.51104 / 5.9921 / 22.008 (−0007-02-22) | 4,297 · −0.0014101 / 1.9992 / 9.7585 (−0405-08-28) | 4,297 · 0.00017088 / 0.011744 / −0.056503 (−0697-05-11) |
| All · C | 4,297 · 0.22439 / 5.5259 / 19.002 (0347-02-12) | 4,297 · 0.0022344 / 1.9906 / 9.0269 (0200-04-08) | 4,297 · 6.2272e−05 / 0.0079433 / 0.02898 (0753-03-20) |
| All · D | 2,578 · −2.3771 / 4.9382 / −16.028 (1432-07-13) | 2,578 · −0.0033327 / 1.9622 / 9.9217 (1210-07-07) | 2,578 · −7.9449e−05 / 0.0061986 / −0.017591 (1254-01-12) |
| All · E | 1,289 · −3.774 / 5.3809 / −19.025 (1692-09-17) | 1,289 · 0.0018631 / 1.9842 / 7.8614 (1627-07-21) | 1,289 · 1.423e−05 / 0.0056754 / −0.014162 (1651-01-21) |
| All · F | 864 · −4.3539 / 5.5915 / −18.288 (2046-09-07) | 864 · 0.0051599 / 1.9784 / 8.8559 (1918-06-16) | 864 · 9.7042e−06 / 0.0053851 / −0.014251 (2005-01-10) |
| All · G | 1,714 · −3.9311 / 5.1154 / −16.579 (2229-05-16) | 1,714 · −0.0023948 / 1.9527 / 9.2381 (2493-09-28) | 1,714 · 5.0625e−07 / 0.0057961 / −0.014471 (2358-12-31) |
| All · H | 2,149 · −0.49227 / 3.6703 / −15.938 (2583-05-05) | 2,149 · 0.0020622 / 1.9518 / 8.6085 (2647-02-09) | 2,149 · −0.00012346 / 0.0063906 / −0.019844 (2903-05-03) |
| All | 21,485 · −0.98833 / 5.2832 / 22.008 (−0007-02-22) | 21,485 · 0.0011869 / 1.9882 / 9.9217 (1210-07-07) | 21,485 · 5.6429e−05 / 0.0096895 / −0.062961 (−1168-07-23) |

</details>

## Stations and cycles

### Finding the turns independently

A station changes the sign of the **geocentric apparent ecliptic longitude rate**. The [earlier Horizons generator](../../tests/gen_horizons_stations.py) fitted a local quartic to hourly Q31 within ±12 hours. Its short window limited the effect of nutation curvature. [The ingress study §4](../17-planet-ingress.md) and [accuracy §12](../../docs/accuracy.md) document Horizons’ older date frame and the amplification of errors near turns. I used unrounded DE441 + SOFA longitudes at TT so the same frame could be followed throughout. Right-ascension stations would solve a different equation.

1. The five-day independent rate scan supplied sign-change brackets before using any API turn. [The cycle probe](../23-probes/W5/cycles.cpp) refined each rate zero by secants, using R and h = 1/32 day. The Chiron path used Horizons as above. Every root remained inside its original bracket. The smallest observed gap between turns of one body was 19.719 days (Mercury). The comparison checks the full sequences found by these scans. It cannot mathematically exclude a pair of very short reversals inside a single scan interval.
2. I enumerated `mdcNextPlanetStation` separately, starting at the lower limit and continuing from each returned time +60 s. I matched by ordinal within body, checked strict increase, direction, alternation and final `ArgumentRange`. A wrong kind, missing or extra turn, or pair more than a day apart fails the run. There were **zero such failures**.
3. I repeated the reference solve locally with `iauNut00b` in place of `iauNut06a`. This retains SOFA’s Fukushima–Williams precession and the uncompressed trajectory. It isolates the impact of the **rate of nutation**, while other sources of difference remain. The worst Pluto station was at JD TT 1032340.726431. Of the 1,006.55 s difference, 39.96 s remained with 2000B. At the largest remaining error, Mars on −1864-05-17, the two differences were +122.78 and +104.80 s. This turn is about 0.236 day before a shared Mars and EMB segment boundary.

| Series | Station (s) | With 2000B (s) | Station λ (″) |
| --- | --- | --- | --- |
| Mercury | 31,520 · −0.43083 / 3.5567 / −68.82 (−0056-05-11) | 31,520 · −0.43083 / 3.4789 / −68.421 (−0056-05-11) | 31,520 · 0.020898 / 0.27395 / 1.5244 (−1941-10-06) |
| Venus | 6,254 · −0.47982 / 6.8037 / 60.621 (−0041-08-10) | 6,254 · −0.47985 / 6.5122 / 59.253 (−0041-08-10) | 6,254 · 0.012217 / 0.30051 / 1.744 (−1958-09-30) |
| Mars | 4,683 · 0.72793 / 9.2492 / 122.78 (−1864-05-17) | 4,683 · 0.76353 / 7.4361 / 104.8 (−1864-05-17) | 4,683 · 0.068352 / 0.31322 / 1.8808 (−1958-08-12) |
| Jupiter | 9,157 · 0.081718 / 23.3 / 139.19 (−1905-05-07) | 9,157 · 0.068801 / 3.7491 / −56.864 (0454-08-14) | 9,157 · 0.042523 / 0.28054 / 1.4331 (−1958-03-05) |
| Saturn | 9,661 · 0.016214 / 42.956 / 240.63 (−1998-11-08) | 9,661 · −0.046042 / 3.1216 / 43.185 (2407-07-07) | 9,661 · 0.0381 / 0.2787 / 1.4695 (−1995-04-20) |
| Uranus | 9,881 · 0.11144 / 85.527 / 491.87 (−1938-10-15) | 9,881 · −0.027339 / 2.8187 / 44.621 (2289-03-26) | 9,881 · 0.041463 / 0.27817 / 1.3426 (−1977-04-28) |
| Neptune | 9,940 · −0.32858 / 133.56 / −732.88 (−1997-05-19) | 9,940 · −0.25289 / 2.7522 / −44.217 (−0527-05-09) | 9,940 · 0.034627 / 0.27505 / 1.3032 (−1940-09-22) |
| Pluto | 9,959 · 1.0788 / 173.74 / 1006.5 (−1886-05-09) | 9,959 · 1.0336 / 7.1901 / 52.263 (−1970-05-14) | 9,959 · 0.087666 / 0.41912 / 2.956 (−1995-03-18) |
| Chiron | 1,763 · −0.062554 / 5.7196 / −35.757 (1734-08-22) | 1,763 · −0.067417 / 2.8954 / −35.408 (2377-09-22) | 1,763 · −8.5444e−05 / 0.0044445 / −0.018202 (2482-05-10) |

**Over the whole domain** the station RMS falls from 78.65 s to 4.42 s with 2000B on the reference. In era F the corresponding values are 7.00 s and 3.35 s. This explains why the compression tests and short Horizons comparison in §12 cannot predict the ancient station errors. The last column compares longitudes at the respective turns.

| Series · era | Station (s) | With 2000B (s) | Station λ (″) |
| --- | --- | --- | --- |
| All · A | 18,212 · 0.1346 / 154.57 / 1006.5 (−1886-05-09) | 18,212 · −0.021027 / 6.6019 / 104.8 (−1864-05-17) | 18,212 · 0.17093 / 0.59496 / 2.956 (−1995-03-18) |
| All · B | 18,211 · −0.081569 / 80.342 / −540.77 (−0837-07-26) | 18,211 · −0.078152 / 3.7846 / −68.421 (−0056-05-11) | 18,211 · 0.017647 / 0.27521 / 0.79721 (−0916-10-14) |
| All · C | 18,209 · −0.14233 / 31.634 / 235.11 (0147-08-04) | 18,209 · −0.080418 / 3.619 / −61.135 (0594-02-05) | 18,209 · −0.00019355 / 0.11256 / −0.49495 (0264-12-21) |
| All · D | 10,926 · −0.08067 / 10.316 / 91.475 (1133-08-14) | 10,926 · −0.088994 / 3.3462 / 54.765 (1074-11-30) | 10,926 · −6.0553e−05 / 0.04365 / 0.26155 (1580-10-28) |
| All · E | 6,051 · −0.073626 / 7.7342 / −80.292 (1804-11-21) | 6,051 · −0.07086 / 3.3839 / −59.312 (1836-06-14) | 6,051 · −1.4688e−05 / 0.035497 / 0.31466 (1890-12-24) |
| All · F | 4,054 · −0.0048876 / 7.0047 / 54.38 (1900-02-27) | 4,054 · −0.017115 / 3.347 / 38.95 (1948-06-03) | 4,054 · 3.8121e−05 / 0.035777 / −0.3574 (2053-12-09) |
| All · G | 8,049 · −0.050291 / 7.8185 / 93.435 (2400-03-09) | 8,049 · −0.086147 / 3.9538 / −72.899 (2424-03-01) | 8,049 · 0.00043232 / 0.03973 / −0.43111 (2272-12-18) |
| All · H | 9,106 · −0.046193 / 10.819 / 91.194 (2896-10-03) | 9,106 · 0.00065766 / 4.1387 / −57.691 (2798-06-11) | 9,106 · 0.00064052 / 0.051152 / −0.40192 (2647-01-26) |
| All | 92,818 · −0.040918 / 78.65 / 1006.5 (−1886-05-09) | 92,818 · −0.058484 / 4.4183 / 104.8 (−1864-05-17) | 92,818 · 0.037056 / 0.2959 / 2.956 (−1995-03-18) |

<details>
<summary>Station timing and longitude by body and era</summary>

| Series · era | Station (s) | With 2000B (s) | Station λ (″) |
| --- | --- | --- | --- |
| Mercury · A | 6,304 · −1.7994 / 4.3694 / −63.593 (−1420-05-25) | 6,304 · −1.7994 / 4.1211 / −60.41 (−1420-05-25) | 6,304 · 0.094304 / 0.53255 / 1.5244 (−1941-10-06) |
| Mercury · B | 6,304 · −0.23621 / 3.4611 / −68.82 (−0056-05-11) | 6,304 · −0.23626 / 3.3826 / −68.421 (−0056-05-11) | 6,304 · 0.0097317 / 0.27365 / 0.70332 (−0916-03-10) |
| Mercury · C | 6,304 · −0.089627 / 3.3215 / −61.27 (0594-02-05) | 6,304 · −0.089577 / 3.3108 / −61.135 (0594-02-05) | 6,304 · −0.00039941 / 0.11242 / −0.35182 (0193-01-07) |
| Mercury · D | 3,782 · −0.09882 / 2.7527 / −28.125 (1475-02-18) | 3,782 · −0.098646 / 2.7525 / −28.081 (1475-02-18) | 3,782 · 1.2809e−06 / 0.044113 / 0.19619 (1000-03-12) |
| Mercury · E | 1,892 · −0.089369 / 3.1703 / −59.454 (1836-06-14) | 1,892 · −0.089495 / 3.1679 / −59.312 (1836-06-14) | 1,892 · 0.00060278 / 0.03711 / 0.17657 (1897-05-09) |
| Mercury · F | 1,266 · −0.0089725 / 2.8507 / −37.2 (1984-05-05) | 1,266 · −0.0088065 / 2.849 / −37.202 (1984-05-05) | 1,266 · −0.00013362 / 0.038401 / −0.15926 (2089-04-16) |
| Mercury · G | 2,516 · 0.01073 / 3.2938 / −40.612 (2134-09-07) | 2,516 · 0.010514 / 3.2916 / −40.58 (2134-09-07) | 2,516 · 0.00057115 / 0.040459 / −0.20122 (2407-11-25) |
| Mercury · H | 3,152 · 0.10953 / 3.9046 / −57.661 (2798-06-11) | 3,152 · 0.10948 / 3.9028 / −57.691 (2798-06-11) | 3,152 · 0.00093696 / 0.055934 / −0.26335 (2853-12-18) |
| Venus · A | 1,250 · −2.8981 / 8.9052 / −32.058 (−1996-05-14) | 1,250 · −2.8991 / 8.0592 / −26.74 (−1923-12-02) | 1,250 · 0.054463 / 0.56771 / 1.744 (−1958-09-30) |
| Venus · B | 1,252 · 0.16451 / 6.7656 / 60.621 (−0041-08-10) | 1,252 · 0.16411 / 6.4112 / 59.253 (−0041-08-10) | 1,252 · 0.0042621 / 0.28704 / −0.70095 (−0740-12-22) |
| Venus · C | 1,250 · 0.23709 / 5.7205 / 31.346 (0488-10-14) | 1,250 · 0.23856 / 5.6968 / 32.048 (0488-10-14) | 1,250 · −0.001631 / 0.15202 / −0.49495 (0264-12-21) |
| Venus · D | 751 · 0.17335 / 5.3825 / 35.757 (1229-02-11) | 751 · 0.17134 / 5.3716 / 35.67 (1229-02-11) | 751 · 0.0015479 / 0.10262 / 0.26155 (1580-10-28) |
| Venus · E | 375 · 0.4663 / 5.6421 / 30.204 (1793-05-06) | 375 · 0.46987 / 5.6423 / 30.11 (1793-05-06) | 375 · 0.00072698 / 0.10395 / 0.31466 (1890-12-24) |
| Venus · F | 252 · 0.43923 / 5.8665 / 38.929 (1948-06-03) | 252 · 0.43579 / 5.8615 / 38.95 (1948-06-03) | 252 · −0.0012738 / 0.1043 / −0.3574 (2053-12-09) |
| Venus · G | 499 · −0.50094 / 6.9883 / −56.906 (2413-08-23) | 499 · −0.49626 / 6.986 / −56.852 (2413-08-23) | 499 · 0.0021537 / 0.11905 / −0.43111 (2272-12-18) |
| Venus · H | 625 · −0.074045 / 6.3776 / 43.847 (2568-09-20) | 625 · −0.07641 / 6.3728 / 44.245 (2568-09-20) | 625 · 0.0045483 / 0.11368 / −0.40192 (2647-01-26) |
| Mars · A | 937 · 3.1232 / 13.639 / 122.78 (−1864-05-17) | 937 · 3.2742 / 8.8305 / 104.8 (−1864-05-17) | 937 · 0.3024 / 0.62673 / 1.8808 (−1958-08-12) |
| Mars · B | 936 · 0.43496 / 9.4535 / −54.989 (−0595-01-08) | 936 · 0.46408 / 7.212 / 49.795 (−0570-05-31) | 936 · 0.037506 / 0.28071 / −0.70239 (−0647-08-04) |
| Mars · C | 937 · 0.011471 / 7.4221 / −52.415 (0577-04-10) | 937 · −0.0036408 / 7.0452 / −53.865 (0577-04-10) | 937 · 0.0023112 / 0.11597 / −0.42155 (0171-05-11) |
| Mars · D | 562 · −0.019271 / 6.5738 / 53.46 (1074-11-30) | 562 · −0.0030813 / 6.5746 / 54.765 (1074-11-30) | 562 · −0.0026596 / 0.050769 / −0.23428 (1245-06-28) |
| Mars · E | 281 · −0.048582 / 6.0935 / 30.407 (1871-04-30) | 281 · −0.024067 / 6.0802 / 31.036 (1871-04-30) | 281 · −0.0017627 / 0.047172 / 0.20931 (1783-10-31) |
| Mars · F | 188 · 0.086717 / 6.6305 / 29.167 (2033-05-26) | 188 · 0.059522 / 6.6275 / 28.983 (2033-05-26) | 188 · 0.005401 / 0.045761 / −0.1685 (2067-08-31) |
| Mars · G | 374 · −0.016698 / 7.8373 / −73.325 (2424-03-01) | 374 · 0.000772 / 7.8366 / −72.899 (2424-03-01) | 374 · 0.0005734 / 0.050595 / 0.24416 (2270-08-14) |
| Mars · H | 468 · 0.16884 / 7.3214 / 55.812 (2887-08-18) | 468 · 0.15758 / 7.2777 / 55.225 (2887-08-18) | 468 · 0.00049993 / 0.058507 / 0.24301 (2601-08-06) |
| Jupiter · A | 1,832 · 0.4844 / 44.9 / 139.19 (−1905-05-07) | 1,832 · 0.50409 / 3.4534 / −30.146 (−1894-08-05) | 1,832 · 0.19064 / 0.55366 / 1.4331 (−1958-03-05) |
| Jupiter · B | 1,831 · 0.069055 / 23.641 / 69.253 (−0783-04-11) | 1,831 · 0.030737 / 3.4139 / −35.676 (−0786-01-04) | 1,831 · 0.022006 / 0.27169 / 0.58533 (−0991-10-10) |
| Jupiter · C | 1,831 · −0.069287 / 9.7916 / −58.498 (0454-08-14) | 1,831 · −0.16696 / 3.9386 / −56.864 (0454-08-14) | 1,831 · −6.6555e−05 / 0.10727 / 0.26708 (0033-02-03) |
| Jupiter · D | 1,099 · −0.28668 / 4.7548 / −38.499 (1163-05-30) | 1,099 · −0.11378 / 3.8574 / −34.016 (1163-05-30) | 1,099 · −2.6296e−05 / 0.030864 / 0.098119 (1038-08-04) |
| Jupiter · E | 549 · −0.14478 / 4.36 / −37.592 (1646-02-19) | 549 · −0.15069 / 3.945 / −37.324 (1646-02-19) | 549 · −0.00015688 / 0.020627 / −0.078514 (1606-06-21) |
| Jupiter · F | 368 · −0.10263 / 3.5689 / −12.229 (2022-11-23) | 368 · −0.23213 / 3.0632 / −12.932 (1996-09-03) | 368 · −0.00010518 / 0.019228 / 0.071913 (2069-11-07) |
| Jupiter · G | 731 · 0.42287 / 4.4611 / 44.391 (2227-11-26) | 731 · 0.13275 / 3.973 / 42.304 (2227-11-26) | 731 · 2.9927e−05 / 0.021666 / 0.07439 (2450-09-09) |
| Jupiter · H | 916 · −0.016935 / 5.1882 / 52.19 (2501-04-04) | 916 · 0.16605 / 4.3369 / 52.4 (2501-04-04) | 916 · 0.0001071 / 0.035213 / 0.13456 (2993-06-08) |
| Saturn · A | 1,932 · 0.42577 / 83.684 / 240.63 (−1998-11-08) | 1,932 · −0.050254 / 3.4917 / −25.407 (−1630-04-22) | 1,932 · 0.17214 / 0.55031 / 1.4695 (−1995-04-20) |
| Saturn · B | 1,932 · −0.19087 / 43.337 / 134.61 (−0995-04-14) | 1,932 · −0.13298 / 2.9275 / −33.298 (−0281-07-20) | 1,932 · 0.018674 / 0.27094 / 0.58037 (−0879-03-23) |
| Saturn · C | 1,932 · −0.18248 / 16.855 / −70.051 (0018-04-24) | 1,932 · −0.080131 / 2.7279 / −24.028 (0124-04-24) | 1,932 · −0.00016661 / 0.106 / −0.24138 (0024-07-12) |
| Saturn · D | 1,159 · 0.08912 / 5.8525 / 33.019 (1432-05-16) | 1,159 · 0.08416 / 3.0092 / −30.296 (1099-06-15) | 1,159 · 1.9885e−05 / 0.026162 / −0.074636 (1048-09-16) |
| Saturn · E | 580 · −0.11479 / 4.7866 / −21.226 (1825-10-04) | 580 · −0.21673 / 2.8806 / −20.467 (1825-10-04) | 580 · −0.00046195 / 0.0097802 / 0.053531 (1879-12-12) |
| Saturn · F | 388 · −0.30003 / 4.5667 / −35.715 (2082-06-19) | 388 · −0.028143 / 3.3151 / −36.205 (2082-06-19) | 388 · −7.5607e−05 / 0.007767 / −0.052726 (2000-01-12) |
| Saturn · G | 771 · −0.039324 / 5.2157 / −48.531 (2456-07-28) | 771 · 0.017662 / 3.6951 / 43.185 (2407-07-07) | 771 · 0.0003044 / 0.010633 / −0.052111 (2476-11-23) |
| Saturn · H | 967 · 0.17102 / 6.2075 / 28.292 (2892-01-03) | 967 · 0.092532 / 3.1433 / 21.543 (2892-01-03) | 967 · −0.00021259 / 0.028978 / 0.10729 (2974-02-20) |
| Uranus · A | 1,977 · 1.6703 / 166.86 / 491.87 (−1938-10-15) | 1,977 · 0.2477 / 2.85 / −31.674 (−1537-03-04) | 1,977 · 0.18537 / 0.54883 / 1.3426 (−1977-04-28) |
| Uranus · B | 1,976 · −0.76 / 86.025 / 262.55 (−0951-03-04) | 1,976 · −0.045043 / 2.7747 / 33.088 (−0187-04-16) | 1,976 · 0.021931 / 0.27117 / 0.5718 (−0973-11-29) |
| Uranus · C | 1,976 · −0.10327 / 33.798 / −130.32 (0146-04-08) | 1,976 · −0.11754 / 2.8387 / 31.265 (0400-04-18) | 1,976 · 9.5305e−05 / 0.10588 / −0.25146 (0005-12-25) |
| Uranus · D | 1,185 · −0.29965 / 10.638 / −43.034 (1152-09-12) | 1,185 · −0.13394 / 2.5321 / −19.58 (1526-02-15) | 1,185 · −9.8464e−05 / 0.025373 / −0.070494 (1029-03-11) |
| Uranus · E | 593 · −0.22618 / 7.6618 / 33.977 (1806-01-30) | 593 · −0.093128 / 2.5211 / 17.307 (1878-05-02) | 593 · −0.00028108 / 0.005655 / −0.015519 (1891-02-04) |
| Uranus · F | 398 · −0.040349 / 7.3992 / 26.62 (2033-10-11) | 398 · −0.18733 / 2.7561 / −22.136 (1937-01-13) | 398 · −0.00034164 / 0.0071921 / −0.016486 (1982-08-09) |
| Uranus · G | 788 · 0.32396 / 7.7654 / 51.824 (2289-03-26) | 788 · −0.059492 / 3.1811 / 44.621 (2289-03-26) | 788 · 0.00020758 / 0.0069742 / 0.017429 (2491-09-07) |
| Uranus · H | 988 · −0.24823 / 10.936 / −46.069 (2918-10-15) | 988 · −0.10445 / 3.009 / −27.885 (2878-11-15) | 988 · −5.6128e−05 / 0.028204 / −0.07692 (2983-07-20) |
| Neptune · A | 1,988 · −0.77169 / 260.6 / −732.88 (−1997-05-19) | 1,988 · −0.40549 / 2.9968 / 30.079 (−1124-09-15) | 1,988 · 0.15708 / 0.5411 / 1.3032 (−1940-09-22) |
| Neptune · B | 1,988 · 0.056973 / 134.46 / −425.78 (−0861-04-25) | 1,988 · −0.31375 / 2.6828 / −44.217 (−0527-05-09) | 1,988 · 0.01619 / 0.27106 / 0.57599 (−0954-09-30) |
| Neptune · C | 1,988 · −0.38716 / 52.605 / 198.57 (0014-03-21) | 1,988 · −0.076689 / 2.4775 / 24.669 (0418-09-13) | 1,988 · −0.00010415 / 0.10581 / −0.24498 (0005-08-08) |
| Neptune · D | 1,193 · −0.33616 / 16.504 / −62.134 (1502-10-01) | 1,193 · −0.33986 / 2.37 / −24.925 (1354-05-29) | 1,193 · 4.1411e−05 / 0.025153 / −0.065773 (1011-04-24) |
| Neptune · E | 596 · −0.34796 / 11.278 / −46.669 (1742-10-15) | 596 · 0.030822 / 2.2897 / −10.958 (1602-05-10) | 596 · −0.00027809 / 0.0052176 / 0.014899 (1633-07-19) |
| Neptune · F | 400 · 0.56413 / 11.582 / 47.418 (1961-02-11) | 400 · 0.24859 / 2.7023 / 30.072 (2052-09-04) | 400 · 4.2028e−05 / 0.0033463 / −0.0082928 (1956-07-09) |
| Neptune · G | 793 · −0.61253 / 11.782 / −46.425 (2171-11-01) | 793 · −0.40253 / 3.099 / −34.589 (2456-07-27) | 793 · 0.00022305 / 0.0066574 / −0.020885 (2499-11-01) |
| Neptune · H | 994 · −0.20831 / 17.476 / 61.838 (2957-03-12) | 994 · −0.32647 / 3.26 / −38.625 (2676-06-24) | 994 · −0.00015013 / 0.028 / −0.064984 (2983-10-16) |
| Pluto · A | 1,992 · 5.5287 / 337.89 / 1006.5 (−1886-05-09) | 1,992 · 5.5254 / 15.082 / 52.263 (−1970-05-14) | 1,992 · 0.40482 / 0.88595 / 2.956 (−1995-03-18) |
| Pluto · B | 1,992 · 0.51271 / 176.59 / −540.77 (−0837-07-26) | 1,992 · 0.17053 / 3.2583 / 47.773 (−0056-09-17) | 1,992 · 0.033976 / 0.28514 / 0.79721 (−0916-10-14) |
| Pluto · C | 1,991 · −0.44233 / 69.354 / 235.11 (0147-08-04) | 1,991 · −0.17538 / 2.3928 / −22.319 (0789-04-21) | 1,991 · −0.00033695 / 0.10596 / −0.25585 (0005-06-15) |
| Pluto · D | 1,195 · 0.28525 / 21.735 / 91.475 (1133-08-14) | 1,195 · −0.11258 / 2.3458 / 18.381 (1501-08-06) | 1,195 · −0.00021853 / 0.024934 / 0.066758 (1000-02-07) |
| Pluto · E | 598 · 0.082164 / 16.764 / −80.292 (1804-11-21) | 598 · −0.25256 / 2.5563 / −31.869 (1827-07-07) | 598 · −0.00032348 / 0.0039357 / −0.010111 (1606-01-10) |
| Pluto · F | 400 · −0.69673 / 13.34 / 54.38 (1900-02-27) | 400 · −0.24038 / 2.2884 / 15.146 (1942-04-16) | 400 · −0.00022603 / 0.0022683 / −0.0083089 (1973-01-06) |
| Pluto · G | 795 · −0.031441 / 15.743 / 93.435 (2400-03-09) | 795 · −0.17915 / 2.5313 / 23.468 (2116-08-20) | 795 · 0.00010999 / 0.0058582 / −0.01972 (2499-03-29) |
| Pluto · H | 996 · −0.49814 / 22.037 / 91.194 (2896-10-03) | 996 · −0.17967 / 3.3987 / 42.996 (2817-07-17) | 996 · 0.0001152 / 0.027858 / 0.067548 (2992-09-01) |
| Chiron · E | 587 · 0.001379 / 5.5632 / −35.757 (1734-08-22) | 587 · −0.055497 / 2.55 / −34.272 (1734-08-22) | 587 · −0.00021587 / 0.0037337 / 0.010675 (1615-10-15) |
| Chiron · F | 394 · 0.22292 / 5.5812 / −20.55 (2018-07-05) | 394 · −0.029513 / 2.5022 / −21.274 (2018-07-05) | 394 · −0.00023617 / 0.0012054 / −0.0040719 (2048-02-23) |
| Chiron · G | 782 · −0.25438 / 5.9014 / −30.661 (2343-07-22) | 782 · −0.095461 / 3.2962 / −35.408 (2377-09-22) | 782 · 8.8398e−05 / 0.0057738 / −0.018202 (2482-05-10) |

</details>

### Which four instants belong together

For each independent turn to retrograde R₀ I selected the immediately following direct turn D₀. On the preceding direct leg I searched back from R₀ for λ(D₀). On the following direct leg I searched forward from D₀ for λ(R₀). Neither search could pass the adjacent station or data limit. I used eight-day steps to locate the brackets, then solved the full apparent longitude equations by secants. I compared the cycle API’s two longitude fields to the independent λ(R₀) and λ(D₀).

I started `mdcNextRetrogradeCycle` at the lower guard, then used the previous returned retrograde turn +60 s. After a partial leading cycle I restarted after its standalone retrograde station. The probe checked that the returned retrograde station was strictly after the query, that all four times matched the reference cycle within a day, and that **shadow start < retrograde < direct < shadow end**. It also checked positive public rates at both shadows and the two repeated longitudes.

**92,818 turns give 46,401 complete cycles.** Five initial direct stations have no preceding in-range retrograde turn (Mars, Saturn, Uranus, Pluto, Chiron). Jupiter ends with an unpaired retrograde turn. Of the 46,406 remaining pairs, five have only one shadow inside. Neptune starts without a pre-shadow, and Saturn, Uranus, Neptune and Chiron end without a post-shadow. All five returned `ArgumentRange`. No complete pair was rejected, reordered or matched to another cycle. The different counts from the old studies reflect the time limits, inclusion of Chiron and which partial cycles are counted.

| Series | Pre-shadow (s) | Retrograde (s) | Direct (s) | Post-shadow (s) |
| --- | --- | --- | --- | --- |
| Mercury | 15,760 · −0.63457 / 2.2535 / −17.027 (−1971-04-07) | 15,760 · −1.0563 / 3.6124 / 66.594 (−0472-05-17) | 15,760 · 0.19569 / 3.4981 / −68.247 (−0056-05-11) | 15,760 · −0.23477 / 1.877 / −14.155 (−1978-02-09) |
| Venus | 3,127 · −1.154 / 6.6833 / −41.885 (−1972-04-03) | 3,127 · −3.8541 / 7.4516 / 60.631 (−0041-08-10) | 3,127 · 2.894 / 6.0871 / 35.752 (1229-02-11) | 3,127 · −0.034017 / 5.1245 / 31.423 (−1974-12-16) |
| Mars | 2,341 · 1.9771 / 5.3673 / 36.933 (−1943-03-31) | 2,341 · −0.063884 / 9.2304 / 122.82 (−1864-05-17) | 2,341 · 1.5288 / 9.2579 / −54.99 (−0595-01-08) | 2,341 · −0.50716 / 3.8819 / −27.542 (−1849-07-30) |
| Jupiter | 4,578 · 0.51038 / 7.3 / 33.688 (−1870-01-21) | 4,578 · 0.071593 / 23.207 / 139.18 (−1905-05-07) | 4,578 · 0.089483 / 23.397 / −134.62 (−1981-03-28) | 4,578 · −0.34599 / 7.1708 / −30.662 (−1777-09-07) |
| Saturn | 4,829 · 0.52909 / 12.536 / 71.464 (−1982-01-27) | 4,829 · 0.18539 / 42.705 / 240.62 (−1998-11-08) | 4,829 · −0.14613 / 43.221 / 240.32 (−1995-04-20) | 4,829 · −0.64333 / 12.192 / −63.347 (−1871-10-09) |
| Uranus | 4,939 · 0.17285 / 26.07 / 124.46 (−1779-12-28) | 4,939 · 0.00045242 / 85.776 / 490.13 (−1945-04-17) | 4,939 · 0.20341 / 85.287 / 491.87 (−1938-10-15) | 4,939 · −0.11189 / 25.86 / 115.29 (−1990-06-10) |
| Neptune | 4,968 · −0.030427 / 43.229 / 179.97 (−1871-05-31) | 4,968 · −0.038983 / 133.69 / 723.2 (−1923-05-25) | 4,968 · −0.55668 / 133.44 / −732.88 (−1997-05-19) | 4,968 · −0.5288 / 43.008 / −198.91 (−1906-03-27) |
| Pluto | 4,979 · 2.7209 / 65.205 / 321.64 (−1888-01-05) | 4,979 · 1.7375 / 176.22 / 1006.5 (−1886-05-09) | 4,979 · 0.38323 / 171.22 / −971.75 (−1848-11-28) | 4,979 · −1.4562 / 63.65 / −294.11 (−1851-03-27) |
| Chiron | 880 · −0.087411 / 0.58366 / −3.0905 (2456-03-15) | 880 · 0.014355 / 5.6353 / −35.757 (1734-08-22) | 880 · −0.15664 / 5.7995 / −30.662 (2343-07-22) | 880 · −0.061332 / 0.55976 / 2.3767 (2492-01-06) |

| Series · era | Pre-shadow (s) | Retrograde (s) | Direct (s) | Post-shadow (s) |
| --- | --- | --- | --- | --- |
| All · A | 9,105 · 0.8803 / 54.047 / 321.64 (−1888-01-05) | 9,104 · −0.12328 / 155.98 / 1006.5 (−1886-05-09) | 9,102 · 0.40417 / 153.15 / −971.75 (−1848-11-28) | 9,100 · −1.2912 / 52.758 / −294.11 (−1851-03-27) |
| All · B | 9,106 · 0.082017 / 28.127 / −173.74 (−0836-03-24) | 9,106 · −0.40038 / 80.644 / −540.77 (−0837-07-26) | 9,105 · 0.23884 / 80.04 / 522.69 (−0879-11-26) | 9,106 · −0.50298 / 28.037 / −185.26 (−0883-03-22) |
| All · C | 9,105 · 0.042839 / 11.181 / −81.013 (0129-03-15) | 9,104 · −0.47522 / 31.862 / 235.11 (0147-08-04) | 9,105 · 0.19089 / 31.404 / −208.33 (0163-01-30) | 9,105 · −0.15786 / 11.206 / −81.549 (0103-04-03) |
| All · D | 5,464 · 0.038151 / 3.3226 / −18.564 (1115-03-26) | 5,465 · −0.53686 / 10.335 / 91.476 (1133-08-14) | 5,461 · 0.37598 / 10.298 / −82.984 (1538-10-22) | 5,462 · −0.16147 / 3.2806 / −18.595 (1089-04-12) |
| All · E | 3,024 · 0.047909 / 2.0068 / 15.552 (1881-06-21) | 3,023 · −0.64366 / 7.8356 / 71.986 (1670-10-03) | 3,027 · 0.49676 / 7.6315 / −80.296 (1804-11-21) | 3,026 · −0.15378 / 2.0263 / 13.636 (1881-02-24) |
| All · F | 2,029 · 0.038542 / 2.1333 / −16.286 (1999-05-25) | 2,027 · −0.3312 / 7.0994 / −53.475 (1936-10-30) | 2,027 · 0.32058 / 6.91 / 54.38 (1900-02-27) | 2,027 · −0.11742 / 2.0464 / −13.649 (2036-03-28) |
| All · G | 4,021 · 0.052634 / 2.1518 / 16.701 (2119-06-28) | 4,024 · −0.53859 / 7.8397 / 84.391 (2396-09-23) | 4,023 · 0.43397 / 7.7987 / 93.437 (2400-03-09) | 4,022 · −0.10858 / 2.1876 / −16.66 (2358-06-24) |
| All · H | 4,547 · 0.06344 / 3.6708 / −17.59 (2868-05-04) | 4,548 · −0.51457 / 10.892 / 91.189 (2896-10-03) | 4,551 · 0.41353 / 10.738 / 81.795 (2900-03-20) | 4,553 · −0.083313 / 3.6399 / 20.374 (2885-07-06) |
| All | 46,401 · 0.21732 / 27.504 / 321.64 (−1888-01-05) | 46,401 · −0.41278 / 79.276 / 1006.5 (−1886-05-09) | 46,401 · 0.33245 / 78.015 / −971.75 (−1848-11-28) | 46,401 · −0.43466 / 26.986 / −294.11 (−1851-03-27) |

Each column uses that event’s own date. Counts in a single era can differ across columns when a cycle straddles the cut. For a common count use the all-era rows. The difference between the two APIs’ corresponding turn times was at most **0.998 s**, consistent with the one-second stopping bracket. The largest shadow closure error against the returned opposite station longitude was **0.034″**. Both are internal checks. The independent pre- and post-shadow timing RMS values were **27.50 s** and **26.99 s**, or **2.13 s** and **2.05 s** in era F.

<details>
<summary>Both returned longitudes, cycle minus standalone turns and shadow closure by era</summary>

| Series · era | Retrograde λ (″) | Direct λ (″) | Vs standalone (s) | Shadow closure (″) |
| --- | --- | --- | --- | --- |
| All · A | 9,104 · 0.17717 / 0.59293 / 2.9124 (−1996-10-11) | 9,102 · 0.16433 / 0.59675 / 2.956 (−1995-03-18) | 18,206 · 0.00014378 / 0.061346 / 0.99504 (−1223-07-13) | 18,205 · 2.7371e−05 / 0.0023714 / 0.03378 (−1664-12-30) |
| All · B | 9,106 · 0.015018 / 0.27498 / 0.77955 (−0916-05-02) | 9,105 · 0.020276 / 0.27543 / 0.79721 (−0916-10-14) | 18,211 · 0.00078085 / 0.067427 / 0.9957 (−0178-07-19) | 18,212 · −9.9221e−06 / 0.0023511 / −0.033916 (−0072-01-25) |
| All · C | 9,104 · −0.0054002 / 0.11266 / −0.49495 (0264-12-21) | 9,105 · 0.0050125 / 0.11246 / 0.4415 (0257-02-03) | 18,209 · 0.0001837 / 0.06436 / −0.99724 (0356-06-05) | 18,210 · 1.6091e−05 / 0.0023455 / −0.033725 (0237-01-28) |
| All · D | 5,465 · −0.0050004 / 0.043451 / −0.25352 (1121-11-20) | 5,461 · 0.004883 / 0.043849 / 0.26155 (1580-10-28) | 10,926 · 6.2901e−05 / 0.051307 / −0.97936 (1283-06-19) | 10,926 · −3.9687e−05 / 0.002331 / 0.033123 (1473-02-16) |
| All · E | 3,023 · −0.0043706 / 0.035145 / −0.30019 (1834-12-01) | 3,027 · 0.0043342 / 0.035851 / 0.31466 (1890-12-24) | 6,050 · 5.2853e−05 / 0.051741 / −0.94333 (1758-10-31) | 6,050 · 1.9735e−05 / 0.0021882 / 0.032827 (1782-02-21) |
| All · F | 2,027 · −0.0040596 / 0.035873 / −0.3574 (2053-12-09) | 2,027 · 0.0041359 / 0.03568 / 0.33496 (2046-01-21) | 4,054 · −0.0004207 / 0.057179 / 0.93766 (1923-06-10) | 4,056 · 1.9059e−05 / 0.002234 / 0.03256 (2091-02-25) |
| All · G | 4,024 · −0.0037466 / 0.039527 / −0.43111 (2272-12-18) | 4,023 · 0.0046203 / 0.039941 / 0.39975 (2273-01-28) | 8,047 · −0.00037808 / 0.058147 / 0.99588 (2186-06-12) | 8,043 · −1.8693e−05 / 0.0021716 / −0.033592 (2446-03-03) |
| All · H | 4,548 · −0.0031716 / 0.051318 / −0.40192 (2647-01-26) | 4,551 · 0.0045143 / 0.051 / 0.38488 (2639-03-11) | 9,099 · −0.00077007 / 0.063014 / 0.99384 (2596-04-08) | 9,100 · 1.1623e−05 / 0.0023639 / 0.033579 (2755-03-09) |
| All | 46,401 · 0.034962 / 0.29506 / 2.9124 (−1996-10-11) | 46,401 · 0.039079 / 0.29662 / 2.956 (−1995-03-18) | 92,802 · 0.00010167 / 0.061262 / −0.99724 (0356-06-05) | 92,802 · 3.5464e−06 / 0.0023225 / −0.033916 (−0072-01-25) |

</details>

<details>
<summary>All four instants by body and era</summary>

| Series · era | Pre-shadow (s) | Retrograde (s) | Direct (s) | Post-shadow (s) |
| --- | --- | --- | --- | --- |
| Mercury · A | 3,152 · −2.7511 / 4.6516 / −17.027 (−1971-04-07) | 3,152 · −2.5725 / 4.7231 / −63.585 (−1420-05-25) | 3,152 · −1.025 / 3.9833 / −41.702 (−1751-03-23) | 3,152 · −1.0667 / 3.7413 / −14.155 (−1978-02-09) |
| Mercury · B | 3,152 · −0.41922 / 1.1824 / −4.941 (−0959-05-01) | 3,152 · −0.80534 / 3.4345 / 66.594 (−0472-05-17) | 3,152 · 0.33514 / 3.4842 / −68.247 (−0056-05-11) | 3,152 · −0.10715 / 1.1135 / −4.8735 (−0293-02-03) |
| Mercury · C | 3,152 · −0.0050677 / 0.84753 / 3.9721 (0594-04-29) | 3,152 · −0.65768 / 3.3058 / 51.577 (0007-06-11) | 3,152 · 0.47795 / 3.3351 / −61.269 (0594-02-05) | 3,152 · −0.015929 / 0.85522 / −4.0652 (0193-02-18) |
| Mercury · D | 1,891 · 0.0083674 / 0.81783 / −4.2564 (1179-05-11) | 1,891 · −0.70372 / 2.7933 / −25.483 (1109-08-12) | 1,891 · 0.50749 / 2.7098 / −28.111 (1475-02-18) | 1,891 · −0.014211 / 0.8042 / −3.1355 (1005-04-27) |
| Mercury · E | 946 · 0.0024807 / 0.83267 / −3.2385 (1712-05-10) | 946 · −0.71151 / 3.2598 / −59.454 (1836-06-14) | 946 · 0.53599 / 3.0783 / 36.448 (1639-06-30) | 945 · 0.028888 / 0.86529 / 5.0526 (1897-06-18) |
| Mercury · F | 634 · 0.007748 / 0.86412 / 4.1287 (1988-05-16) | 633 · −0.55824 / 2.6569 / −15.369 (2027-06-10) | 633 · 0.54228 / 3.0303 / −37.2 (1984-05-05) | 634 · −0.010789 / 0.83129 / −3.4021 (2089-05-27) |
| Mercury · G | 1,257 · −0.0088418 / 0.88384 / −3.9832 (2402-05-27) | 1,258 · −0.61133 / 3.2363 / −40.612 (2134-09-07) | 1,258 · 0.63375 / 3.353 / 35.35 (2319-05-17) | 1,258 · 0.018025 / 0.89936 / 3.5866 (2477-05-31) |
| Mercury · H | 1,576 · −0.0026002 / 1.0646 / −5.2794 (2894-06-22) | 1,576 · −0.50812 / 3.6734 / −25.408 (2871-09-07) | 1,576 · 0.72651 / 4.117 / −56.881 (2798-06-11) | 1,576 · 0.021467 / 1.0702 / 4.4295 (2587-07-05) |
| Venus · A | 625 · −9.2868 / 14.021 / −41.885 (−1972-04-03) | 625 · −7.244 / 10.351 / −32.111 (−1996-05-14) | 625 · 1.4472 / 7.1729 / 28.124 (−1006-02-07) | 625 · 3.7038 / 10.25 / 31.423 (−1974-12-16) |
| Venus · B | 626 · −0.45232 / 2.8549 / −10.146 (−0951-11-09) | 626 · −3.0284 / 7.0685 / 60.631 (−0041-08-10) | 626 · 3.3571 / 6.4494 / 31.624 (−0851-03-07) | 626 · −0.33969 / 2.7778 / −7.4727 (−0698-09-26) |
| Venus · C | 625 · 1.1879 / 2.455 / 6.7133 (0559-01-18) | 625 · −2.955 / 5.8073 / 31.345 (0488-10-14) | 625 · 3.4294 / 5.6321 / −19.851 (0170-10-02) | 625 · −1.3482 / 2.6014 / −8.1967 (0420-04-02) |
| Venus · D | 376 · 1.3839 / 2.3719 / 6.3077 (1049-11-10) | 376 · −2.8908 / 5.4355 / 21.473 (1483-03-14) | 375 · 3.2448 / 5.3288 / 35.752 (1229-02-11) | 375 · −1.1423 / 2.1766 / −5.4214 (1085-04-28) |
| Venus · E | 187 · 1.3487 / 2.359 / 7.245 (1890-10-12) | 187 · −2.6881 / 5.7301 / 30.204 (1793-05-06) | 188 · 3.6042 / 5.5537 / 20.851 (1603-03-21) | 188 · −1.2173 / 2.2309 / −5.6699 (1835-02-11) |
| Venus · F | 126 · 1.2875 / 2.3256 / 7.8084 (2045-11-10) | 126 · −2.6404 / 6.1689 / 38.929 (1948-06-03) | 126 · 3.5188 / 5.548 / 19.022 (1913-05-16) | 126 · −1.22 / 2.3755 / −6.6108 (1963-01-03) |
| Venus · G | 250 · 1.4992 / 2.7239 / 9.4156 (2328-10-31) | 250 · −3.8952 / 8.0014 / −56.905 (2413-08-23) | 249 · 2.9047 / 5.795 / −25.067 (2314-08-24) | 249 · −1.1743 / 2.6556 / −8.5382 (2273-03-01) |
| Venus · H | 312 · 1.3681 / 2.6815 / 9.4057 (2702-12-09) | 312 · −2.8381 / 7.22 / 43.85 (2568-09-20) | 313 · 2.681 / 5.4089 / −16.548 (2624-10-16) | 313 · −0.83917 / 2.6635 / −7.7601 (2647-04-09) |
| Mars · A | 468 · 7.185 / 10.668 / 36.933 (−1943-03-31) | 468 · 2.9981 / 13.798 / 122.82 (−1864-05-17) | 468 · 3.3086 / 13.458 / 49.887 (−1890-12-20) | 468 · −0.73344 / 7.0072 / −27.542 (−1849-07-30) |
| Mars · B | 468 · 1.3851 / 3.5418 / 17.875 (−0570-04-19) | 468 · −0.48713 / 9.2451 / 52.427 (−0570-05-31) | 468 · 1.3512 / 9.6608 / −54.99 (−0595-01-08) | 468 · −0.74027 / 3.1006 / −14.122 (−0978-12-15) |
| Mars · C | 469 · 0.60052 / 2.4432 / 11.115 (0961-05-16) | 469 · −0.8683 / 7.2854 / 41.569 (0299-07-21) | 468 · 0.894 / 7.5439 / −51.886 (0577-04-10) | 468 · −0.28082 / 2.3986 / −11.683 (0171-08-26) |
| Mars · D | 281 · 0.16519 / 2.1099 / 7.6021 (1292-04-30) | 281 · −1.3472 / 6.4261 / −38.56 (1456-11-30) | 281 · 1.3059 / 6.7176 / 53.46 (1074-11-30) | 281 · −0.60582 / 2.229 / −9.2192 (1122-01-14) |
| Mars · E | 140 · 0.52491 / 2.2863 / 7.728 (1687-05-27) | 140 · −0.97648 / 5.7184 / −19.843 (1655-06-21) | 141 · 0.8659 / 6.4436 / 30.406 (1871-04-30) | 141 · −0.59933 / 2.3101 / −10.747 (1737-01-02) |
| Mars · F | 94 · 0.52618 / 2.4266 / −9.6364 (2097-05-17) | 94 · 0.11729 / 6.9293 / 29.167 (2033-05-26) | 94 · 0.057503 / 6.3184 / 20.585 (1988-10-28) | 94 · 0.0075456 / 1.9758 / 7.6531 (1991-03-02) |
| Mars · G | 187 · 0.57244 / 2.3666 / 9.5497 (2270-04-21) | 187 · −1.145 / 7.856 / −73.322 (2424-03-01) | 187 · 1.1109 / 7.8178 / 43.558 (2159-07-27) | 187 · −0.26224 / 2.2891 / −11.173 (2477-12-08) |
| Mars · H | 234 · 0.25477 / 2.8704 / −16.176 (2887-07-07) | 234 · −0.8508 / 7.5175 / 55.808 (2887-08-18) | 234 · 1.1862 / 7.1185 / −30.752 (2887-10-17) | 234 · −0.26959 / 2.6236 / −13.784 (2808-11-23) |
| Jupiter · A | 916 · 2.3159 / 12.982 / 33.688 (−1870-01-21) | 916 · 1.057 / 44.7 / 139.18 (−1905-05-07) | 916 · −0.090117 / 45.102 / −134.62 (−1981-03-28) | 915 · −1.4052 / 12.57 / −30.662 (−1777-09-07) |
| Jupiter · B | 916 · 0.32677 / 7.0899 / 22.157 (−0827-01-04) | 916 · 0.073798 / 23.639 / −65.16 (−0930-08-15) | 915 · 0.065905 / 23.643 / 69.249 (−0783-04-11) | 916 · −0.26288 / 7.2275 / 21.564 (−0893-03-23) |
| Jupiter · C | 915 · −0.0041135 / 4.1749 / −14.251 (0836-04-25) | 915 · −0.31843 / 9.6721 / −38.139 (0734-12-23) | 916 · 0.18035 / 9.9135 / −58.496 (0454-08-14) | 916 · −0.03908 / 4.1441 / −14.743 (0494-03-08) |
| Jupiter · D | 550 · −0.039461 / 3.6028 / 13.608 (1452-04-02) | 550 · −0.24622 / 4.7639 / 37.139 (1036-05-20) | 549 · −0.33043 / 4.7486 / −38.495 (1163-05-30) | 549 · −0.0085159 / 3.5589 / −12.824 (1218-04-04) |
| Jupiter · E | 275 · 0.023936 / 3.8356 / 15.552 (1881-06-21) | 274 · −0.4255 / 4.1026 / 15.89 (1807-05-31) | 275 · 0.13431 / 4.5962 / −37.583 (1646-02-19) | 275 · −0.023044 / 3.85 / 13.636 (1881-02-24) |
| Jupiter · F | 184 · −0.079909 / 3.7617 / −13.224 (2002-09-08) | 184 · −0.41907 / 3.461 / −11.094 (1900-03-27) | 184 · 0.21314 / 3.6826 / −12.231 (2022-11-23) | 184 · −0.058139 / 3.6019 / −13.649 (2036-03-28) |
| Jupiter · G | 365 · −0.050595 / 4.0272 / −14.033 (2497-05-30) | 366 · 0.13146 / 4.9924 / 44.388 (2227-11-26) | 365 · 0.71596 / 3.8664 / 17.139 (2106-12-30) | 365 · 0.035267 / 4.0207 / −15.079 (2378-01-19) |
| Jupiter · H | 457 · −0.070248 / 4.1531 / 15.056 (2652-07-01) | 457 · −0.29699 / 4.5377 / −19.847 (2865-09-08) | 458 · 0.24152 / 5.76 / 52.194 (2501-04-04) | 458 · −0.027784 / 4.1604 / −16.133 (2619-06-12) |
| Saturn · A | 966 · 2.4114 / 24.02 / 71.464 (−1982-01-27) | 966 · 1.0179 / 83.294 / 240.62 (−1998-11-08) | 965 · −0.1375 / 84.119 / 240.32 (−1995-04-20) | 965 · −2.5468 / 23.214 / −63.347 (−1871-10-09) |
| Saturn · B | 966 · 0.36834 / 12.716 / 38.311 (−0863-02-08) | 966 · 0.016084 / 42.881 / 127.29 (−0839-03-11) | 966 · −0.39188 / 43.791 / 134.62 (−0995-04-14) | 966 · −0.54664 / 12.571 / 32.325 (−0837-11-27) |
| Saturn · C | 966 · −0.056878 / 5.5063 / 19.251 (0231-04-24) | 966 · −0.19453 / 16.635 / −70.054 (0018-04-24) | 966 · −0.16999 / 17.074 / −64.944 (0165-09-11) | 966 · −0.022789 / 5.4835 / 20.882 (0095-08-06) |
| Saturn · D | 580 · 0.035815 / 2.9621 / 12.467 (1144-05-03) | 579 · 0.063481 / 5.9576 / 33.02 (1432-05-16) | 580 · 0.1153 / 5.7475 / −21.398 (1099-06-15) | 580 · −0.060956 / 2.9184 / −12.796 (1069-09-14) |
| Saturn · E | 289 · −0.11705 / 2.626 / 13.515 (1879-04-22) | 290 · −0.11119 / 4.691 / −21.238 (1825-10-04) | 290 · −0.12111 / 4.8904 / 17.881 (1806-06-25) | 290 · −0.17182 / 2.6556 / −10.642 (1759-02-04) |
| Saturn · F | 195 · −0.13744 / 2.7362 / −16.286 (1999-05-25) | 194 · −0.57018 / 4.6063 / −35.713 (2082-06-19) | 194 · −0.033333 / 4.5282 / 20.61 (2017-08-25) | 194 · −0.069095 / 2.4038 / 10.406 (1998-03-20) |
| Saturn · G | 385 · −0.06454 / 2.9444 / 16.701 (2119-06-28) | 386 · 0.18393 / 5.181 / 39.919 (2407-07-07) | 385 · −0.26009 / 5.2514 / −48.531 (2456-07-28) | 385 · 0.051079 / 3.3393 / −16.66 (2358-06-24) |
| Saturn · H | 482 · −0.022021 / 2.9669 / 16.726 (2973-07-05) | 482 · 0.24782 / 6.3768 / 28.29 (2892-01-03) | 483 · 0.0924 / 6.0405 / −27.667 (2901-09-10) | 483 · −0.041371 / 2.7679 / −13.41 (2972-04-27) |
| Uranus · A | 988 · 1.0194 / 50.611 / 124.46 (−1779-12-28) | 988 · 0.92503 / 167.43 / 490.13 (−1945-04-17) | 988 · 2.3058 / 166.33 / 491.87 (−1938-10-15) | 987 · −0.077705 / 49.985 / 115.29 (−1990-06-10) |
| Uranus · B | 988 · 0.11005 / 26.506 / −64.933 (−0801-09-07) | 988 · −0.5732 / 86.173 / 262.55 (−0951-03-04) | 988 · −0.94717 / 85.874 / −258.87 (−0976-04-07) | 988 · −0.25769 / 26.703 / 70.508 (−0986-06-06) |
| Uranus · C | 988 · −0.051775 / 10.668 / −33.46 (0075-02-11) | 988 · 0.023943 / 33.865 / −130.32 (0146-04-08) | 988 · −0.22803 / 33.726 / −118.99 (0068-10-02) | 988 · −0.086587 / 10.721 / −29.358 (0084-03-17) |
| Uranus · D | 593 · −0.14513 / 3.5001 / −11.194 (1024-06-09) | 593 · −0.41464 / 10.329 / 34.77 (1524-09-13) | 592 · −0.18498 / 10.936 / −43.034 (1152-09-12) | 593 · −0.075849 / 3.4204 / −12.376 (1051-10-09) |
| Uranus · E | 297 · −0.068023 / 2.0304 / −5.9327 (1873-08-02) | 296 · 0.047588 / 7.5992 / 33.977 (1806-01-30) | 297 · −0.49806 / 7.7208 / −33.501 (1701-03-19) | 297 · −0.093549 / 2.1806 / −7.6938 (1891-10-19) |
| Uranus · F | 198 · −0.15217 / 3.3339 / −7.2515 (2039-07-25) | 199 · −0.28364 / 7.348 / 26.613 (2033-10-11) | 199 · 0.19736 / 7.4538 / 22.635 (1924-11-27) | 198 · −0.037176 / 3.3581 / −6.7273 (1976-10-25) |
| Uranus · G | 394 · −0.06857 / 2.0748 / −6.4058 (2105-05-04) | 394 · 0.62508 / 7.9895 / 34.295 (2459-11-14) | 394 · 0.019705 / 7.5373 / 51.821 (2289-03-26) | 394 · −0.075191 / 2.0132 / 6.1903 (2158-12-31) |
| Uranus · H | 493 · −0.096499 / 3.7562 / 12.703 (2969-09-05) | 493 · −0.66343 / 10.65 / −37.369 (2911-04-14) | 493 · 0.19872 / 11.208 / −46.068 (2918-10-15) | 494 · −0.052655 / 3.676 / 12.037 (2997-01-02) |
| Neptune · A | 994 · 0.064412 / 83.819 / 179.97 (−1871-05-31) | 993 · 0.4801 / 261.09 / 723.2 (−1923-05-25) | 993 · −1.6743 / 260.23 / −732.88 (−1997-05-19) | 993 · −1.7258 / 83.261 / −198.91 (−1906-03-27) |
| Neptune · B | 994 · 0.093952 / 44.464 / −103.74 (−0912-04-06) | 994 · 0.10149 / 134.19 / 400.9 (−0940-05-25) | 994 · 0.01389 / 134.73 / −425.77 (−0861-04-25) | 994 · −0.66217 / 44.49 / −101.85 (−0995-10-21) |
| Neptune · C | 994 · −0.036562 / 17.496 / 45.12 (0027-12-31) | 994 · −0.11457 / 52.725 / 198.57 (0014-03-21) | 994 · −0.65986 / 52.488 / −181.42 (0050-11-16) | 994 · −0.04037 / 17.606 / −45.985 (0049-03-02) |
| Neptune · D | 596 · −0.17213 / 4.6867 / −16.302 (1119-09-04) | 597 · −0.21176 / 16.552 / −61.625 (1004-04-08) | 596 · −0.46244 / 16.454 / −62.135 (1502-10-01) | 596 · −0.12139 / 4.5525 / 14.558 (1007-01-09) |
| Neptune · E | 298 · −0.14891 / 2.3378 / −7.574 (1709-04-09) | 298 · −1.8063 / 11.665 / −46.664 (1742-10-15) | 298 · 1.1065 / 10.871 / 41.428 (1732-02-24) | 298 · −0.16518 / 2.3282 / 8.3799 (1639-11-22) |
| Neptune · F | 200 · −0.11911 / 1.9902 / 6.1987 (1960-10-23) | 200 · 2.4066 / 12.486 / 47.418 (1961-02-11) | 200 · −1.2749 / 10.605 / −44.332 (2040-01-11) | 200 · −0.043531 / 1.975 / −5.1745 (1961-11-10) |
| Neptune · G | 396 · −0.17063 / 2.3977 / −7.2445 (2437-09-21) | 396 · −0.86235 / 10.974 / 45.005 (2448-02-02) | 397 · −0.36022 / 12.534 / −46.424 (2171-11-01) | 396 · −0.066165 / 2.3387 / −6.6659 (2101-09-19) |
| Neptune · H | 496 · −0.068297 / 5.1185 / 15.456 (2970-12-22) | 496 · −0.2672 / 17.617 / 61.839 (2957-03-12) | 496 · −0.23603 / 17.3 / −52.077 (2933-06-26) | 497 · −0.11783 / 5.1196 / −14.869 (2914-09-05) |
| Pluto · A | 996 · 13.661 / 127.24 / 321.64 (−1888-01-05) | 996 · 6.7956 / 343.26 / 1006.5 (−1886-05-09) | 995 · 4.0767 / 332.56 / −971.75 (−1848-11-28) | 995 · −4.8496 / 123.53 / −294.11 (−1851-03-27) |
| Pluto · B | 996 · 0.84928 / 65.911 / −173.74 (−0836-03-24) | 996 · 1.4043 / 178.09 / −540.77 (−0837-07-26) | 996 · −0.37691 / 175.08 / 522.69 (−0879-11-26) | 996 · −2.0098 / 65.495 / −185.26 (−0883-03-22) |
| Pluto · C | 996 · −0.47374 / 25.888 / −81.013 (0129-03-15) | 995 · 0.57307 / 70.266 / 235.11 (0147-08-04) | 996 · −1.4558 / 68.431 / −208.33 (0163-01-30) | 996 · −0.23047 / 25.89 / −81.549 (0103-04-03) |
| Pluto · D | 597 · −0.3091 / 6.2212 / −18.564 (1115-03-26) | 598 · 0.55725 / 21.885 / 91.476 (1133-08-14) | 597 · 0.015905 / 21.588 / −82.984 (1538-10-22) | 597 · −0.16604 / 6.2343 / −18.595 (1089-04-12) |
| Pluto · E | 299 · −0.22025 / 1.6097 / 5.6328 (1611-04-02) | 299 · −0.23438 / 17.118 / 71.986 (1670-10-03) | 299 · 0.39784 / 16.401 / −80.296 (1804-11-21) | 299 · −0.094584 / 1.6372 / −4.5491 (1611-05-18) |
| Pluto · F | 200 · −0.15242 / 1.4641 / −4.544 (2001-12-01) | 200 · −1.341 / 12.946 / −53.475 (1936-10-30) | 200 · −0.054714 / 13.721 / 54.38 (1900-02-27) | 200 · −0.14798 / 1.4351 / −4.5582 (1999-12-06) |
| Pluto · G | 398 · −0.20658 / 1.8274 / −5.4867 (2439-07-21) | 397 · −0.25766 / 15.992 / 84.391 (2396-09-23) | 398 · 0.18993 / 15.496 / 93.437 (2400-03-09) | 398 · −0.16807 / 1.8628 / −6.2986 (2228-10-20) |
| Pluto · H | 497 · −0.1403 / 6.8374 / −17.59 (2868-05-04) | 498 · 0.042136 / 22.402 / 91.189 (2896-10-03) | 498 · −1.0359 / 21.669 / 81.795 (2900-03-20) | 498 · 0.059978 / 6.8484 / 20.374 (2885-07-06) |
| Chiron · E | 293 · −0.087 / 0.53533 / −1.7825 (1679-03-28) | 293 · 0.37476 / 5.411 / −35.757 (1734-08-22) | 293 · −0.36045 / 5.7187 / −23.524 (1823-12-21) | 293 · −0.060835 / 0.51774 / −1.6879 (1630-04-08) |
| Chiron · F | 198 · −0.062938 / 0.45395 / −1.1944 (2028-04-18) | 197 · 0.17629 / 5.7977 / −20.55 (2018-07-05) | 197 · 0.26235 / 5.3635 / 18.975 (2058-10-23) | 197 · −0.042557 / 0.4503 / −1.3526 (1952-12-20) |
| Chiron · G | 389 · −0.10018 / 0.67074 / −3.0905 (2456-03-15) | 390 · −0.33821 / 5.7167 / −28.215 (2377-09-22) | 390 · −0.21517 / 6.0656 / −30.662 (2343-07-22) | 390 · −0.07119 / 0.63497 / 2.3767 (2492-01-06) |

</details>

## Catalogue frames

### What is being moved

[Roman’s VI/42](https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/42/ReadMe) specifies the lookup. [Davenhall and Leggett’s VI/49](https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/49/ReadMe) supplies boundaries for drawing charts. Both describe the Delporte grid at B1875.0. A constellation boundary is a fixed line on the sky. Applying a **star** catalogue transformation, including E-terms of aberration and fictitious proper motion, to that line is a modelling choice. I tested it explicitly and checked the result against the separate J2000 file. There is no unique published FK4 proper motion for a boundary.

[The catalogue probe](../23-probes/W5/catalog.h) reads the 357 Roman bands independently, restores whole seconds of time and arcminutes confirmed by VI/49, and reads all 1,565 original and 12,948 J2000 rows. The sign edges are found by scanning Roman labels on the J2000 ecliptic in 0.1° steps, bisecting the transitions and identifying the corresponding VI/49 meridian or parallel. The 13 lines agree with [study 22 §9](../22-constellations.md). Scorpius and Pisces enter across declinations −20° and −4°. All others enter across meridians. The probe never uses the library’s list of 13 lines as its reference.

For a true ecliptic direction I first remove **the same 2000B longitude nutation** used by the public catalogue calls. This holds the input convention fixed. Let L(t) map the mean ecliptic of date to the library’s B1875 axes, B be SOFA `iauPmat06` at `iauEpb2jd(1875)`, and E(t) be `iauEcm06`, from ICRS to the mean ecliptic of date. Matrix products act right to left.

| Comparison | Mapping used for the reference | What it isolates |
| --- | --- | --- |
| FK4 only | F Bᵀ L(t) | Keep the library date rotation exactly, then replace the fixed endpoint. |
| SOFA date only | B E(t)ᵀ | Use the SOFA date rotation and keep a direct B1875 endpoint. |
| SOFA date + FK4 | F E(t)ᵀ | Independent modern date reduction followed by the historical endpoint. |
| VI/49 chart | L(t) intersected with the locally interpolated VI/49 J2000 curve | Sensitivity to the chart actually distributed by CDS, holding the library’s date rotation fixed. |

**F** takes an ICRS direction into FK5 at J2000 via the transpose of `iauFk5hip`’s orientation, with zero FK5 proper motion and parallax. SOFA `iauFk54z` (calling `iauFk524`) gives B1950 FK4 axes at the **fixed epoch B1875**. I then use Roman’s `HGTPRC` Herget precession from B1950 to B1875. I never propagate a fictitious star motion from −2000 to +3000. I also ran epoch B1950, corresponding to the zero-motion `iauFk524` position without the epoch correction. This is a sensitivity test for the choice in [study 22 R4](../22-constellations.md).

**VI/49 chart.** I treated the J2000 coordinates as mean equatorial J2000 directions as in study 22. I rotated those points back to the direct B1875 grid, selected the two adjacent constellation names within 20″ of the edge and within 5° along it, and interpolated the signed departure from the line as a function of distance along it. Each root had chart points on both sides. This preserves the curvature of a parallel and avoids connecting the file in its current row order. It estimates the chart crossing between printed samples. It does not turn the chart into an exact analytic boundary.

### J2000 cross-check

[The anchor test](../23-probes/W5/anchor.cpp) matched nonpolar printed B1875 entries to the nearest J2000 **original** vertex of the same three-letter region within 60″ of the direct prediction. This gives the same 1,533 comparisons as study 22. It uses printed B1875 values here to reproduce that test, then checks the restored grid separately. These are angular separations, always nonnegative. Every date is J2000.

| J2000 interpretation and endpoint | N | Mean / RMS / largest, printed (″) | Mean / RMS / largest, restored (″) |
| --- | --- | --- | --- |
| Mean J2000, direct | 1,533 | 0.323 / 0.340 / 0.514 | 0.323 / 0.355 / 0.675 |
| Mean J2000, FK4 at 1875 | 1,533 | 0.431 / 0.487 / 0.860 | 0.435 / 0.497 / 1.035 |
| Mean J2000, FK4 at 1950 | 1,533 | 0.430 / 0.491 / 0.854 | 0.437 / 0.502 / 0.982 |
| J2000 treated directly as FK5, FK4 at 1875 | 1,533 | 0.424 / 0.481 / 0.849 | 0.429 / 0.490 / 1.026 |
| J2000 treated directly as FK5, FK4 at 1950 | 1,533 | 0.414 / 0.475 / 0.830 | 0.421 / 0.486 / 0.960 |

**The earlier +0.29″ RA trend is insufficient evidence to attribute the discrepancy to FK4.** Both FK4 variants increase the vertex RMS. In particular, FK4 alone moves some zodiac boundaries in the opposite direction from the VI/49 chart estimate. I would report both effects separately.

### Membership and distance into a sign

[The boundary run](../23-probes/W5/boundaries.cpp) uses 5,001 Julian-year epochs from J2000 −4,000 years to J2000 +1,000 years, clamping the first to the API limit. It closes each VI/49 polygon, preserving shared edges in both regions. I omitted two internal Octans 0 h seams and two zero-length records at the south pole. This leaves **1,561 nondegenerate segment midpoints** per epoch. Study 22’s 1,563 count included the two polar records.

For each midpoint I solved for displacement perpendicular to the original line, positive east on meridians and north on parallels. Distances on meridians include cos δ. At the midpoint of the strip between the two mappings, `mdcConstellation` changed label in **all 7,806,561** FK4-only tests. At both ±1″ controls the library and FK4 labels always agreed. These deliberately selected points measure the narrow strip. They give no sky-wide probability.

The fixed endpoint displacement is rotation invariant. Its largest magnitude at these midpoints was **+0.502″** at RA 6 h 30 m, Dec −56.5° (Carina/Pictor), tied at every epoch. With the SOFA date rotation as well, the largest was **−8.649″** at 21 h, +83° (Cepheus/Draco) at the lower limit. The reproducible `arcs.tsv` gives each midpoint and fixed shift. `boundaries.txt` rows keyed by the same zero-based index give each segment’s statistics by era.

The half-degree annual scan of the fully transformed ecliptic found 13 transitions at every epoch. I checked the two Roman labels at ±10⁻⁹ rad from every independently solved start. `mdcZodiacConstellation` on the midpoint between its start and the FK4 start changed sign in all **65,013** tests. The library identified the expected adjacent signs one arcsecond outside the two starts. At 0.01 rad inside each sign the offset error was the negative of the start error. When labels differ, the offset resets to a different sign and that small-error relationship ceases to apply.

| Series · era | FK4 only (″) | SOFA date + FK4 (″) | Sign offset (″) |
| --- | --- | --- | --- |
| All · A | 1,562,561 · 0.032195 / 0.22493 / 0.50151 (−2001-12-03) | 1,562,561 · −0.43598 / 2.7191 / −8.6491 (−2001-12-03) | 13,013 · 0.014125 / 0.33103 / 0.65961 (−1001-12-09) |
| All · B | 1,561,000 · 0.032195 / 0.22493 / 0.50151 (−1000-12-09) | 1,561,000 · −0.044061 / 0.41973 / −1.687 (−1000-12-09) | 13,000 · 0.014614 / 0.33215 / 0.66585 (−0001-12-17) |
| All · C | 1,561,000 · 0.032195 / 0.22493 / 0.50151 (0000-12-16) | 1,561,000 · 0.027194 / 0.21907 / 0.49952 (0999-12-24) | 13,000 · 0.015098 / 0.33326 / 0.67186 (0999-12-24) |
| All · D | 936,600 · 0.032195 / 0.22493 / 0.50151 (1000-12-24) | 936,600 · 0.03213 / 0.22483 / 0.50151 (1599-12-29) | 7,800 · 0.01548 / 0.33412 / 0.67533 (1599-12-29) |
| All · E | 468,300 · 0.032195 / 0.22493 / 0.50151 (1600-12-28) | 468,300 · 0.032195 / 0.22493 / 0.50151 (1814-12-31) | 3,900 · 0.015691 / 0.3346 / 0.67702 (1899-12-31) |
| All · F | 312,200 · 0.032195 / 0.22493 / 0.50151 (1900-12-31) | 312,200 · 0.032195 / 0.22493 / 0.50151 (1900-12-31) | 2,600 · 0.015806 / 0.33486 / 0.67813 (2100-01-01) |
| All · G | 622,839 · 0.032195 / 0.22493 / 0.50151 (2101-01-01) | 622,839 · 0.032194 / 0.22493 / 0.50151 (2101-01-01) | 5,187 · 0.015943 / 0.33517 / 0.6803 (2499-01-04) |
| All · H | 782,061 · 0.032195 / 0.22493 / 0.50151 (2500-01-04) | 782,061 · 0.032119 / 0.22482 / 0.50148 (2500-01-04) | 6,513 · 0.016146 / 0.33562 / 0.68294 (3000-01-08) |
| All | 7,806,561 · 0.032195 / 0.22493 / 0.50151 (−2001-12-03) | 7,806,561 · −0.077778 / 1.243 / −8.6491 (−2001-12-03) | 65,013 · 0.015089 / 0.33323 / 0.68294 (3000-01-08) |

For a less selective check I used public Moon, planet and Chiron longitudes and latitudes on the five-day grid, and the Sun at zero latitude (the public Sun call returns only longitude). I held every input direction fixed between lookups. The table counts label disagreements. The 13-sign column always sets latitude to zero. This is a test of frame sensitivity along these tracks, independent of the body-position errors. No Horizons constellation codes were used as truth.

| Era | Directions | 88 regions, FK4 only | 88 regions, SOFA date + FK4 | 13 signs, FK4 only |
| --- | --- | --- | --- | --- |
| A | 730,550 | 1 | 16 | 2 |
| B | 730,480 | 2 | 5 | 2 |
| C | 730,490 | 4 | 3 | 2 |
| D | 438,290 | 1 | 1 | 1 |
| E | 241,054 | 1 | 1 | 1 |
| F | 161,513 | 1 | 1 | 0 |
| G | 320,617 | 2 | 2 | 3 |
| H | 365,260 | 2 | 2 | 2 |
| All | 3,718,254 | 14 | 31 | 13 |

### Start longitudes

The effects are particularly clear at Scorpius. The intersection with the −20° parallel is oblique. At the lower limit the SOFA date rotation alone gives **+35.113″** in longitude. Combining it with FK4 gives **+34.460″**. This is the long extrapolation of the classical P03 angles in [frames.cpp](../../src/math/frames.cpp) versus SOFA’s Fukushima–Williams formulation, also seen in [R](R-chain.md). The historical segment of the transformation always spans just 75 years. By era F the maximum direct SOFA date difference across the starts is below 0.000001″.

| Series · era | FK4 only (″) | VI/49 chart (″) | SOFA date only (″) | SOFA date + FK4 (″) |
| --- | --- | --- | --- | --- |
| All · A | 13,013 · −0.014125 / 0.33103 / −0.65961 (−1001-12-09) | 13,013 · −0.46388 / 0.48257 / −0.63833 (−1001-12-09) | 13,013 · 1.4471 / 5.6705 / 35.113 (−2001-12-03) | 13,013 · 1.4329 / 5.4834 / 34.46 (−2001-12-03) |
| All · B | 13,000 · −0.014614 / 0.33215 / −0.66585 (−0001-12-17) | 13,000 · −0.46808 / 0.48712 / −0.63886 (−0001-12-17) | 13,000 · 0.19731 / 0.85854 / 5.8971 (−1000-12-09) | 13,000 · 0.1827 / 0.72751 / 5.2375 (−1000-12-09) |
| All · C | 13,000 · −0.015098 / 0.33326 / −0.67186 (0999-12-24) | 13,000 · −0.46636 / 0.48549 / −0.63899 (0999-12-24) | 13,000 · 0.010999 / 0.058127 / 0.46311 (0000-12-16) | 13,000 · −0.0040997 / 0.30925 / −0.6658 (0999-12-24) |
| All · D | 7,800 · −0.01548 / 0.33412 / −0.67533 (1599-12-29) | 7,800 · −0.46364 / 0.48266 / −0.64164 (1599-12-29) | 7,800 · 0.00012783 / 0.00075208 / 0.0060193 (1000-12-24) | 7,800 · −0.015352 / 0.33379 / −0.67531 (1599-12-29) |
| All · E | 3,900 · −0.015691 / 0.3346 / −0.67702 (1899-12-31) | 3,900 · −0.46206 / 0.48097 / −0.64286 (1899-12-31) | 3,900 · 7.517e−07 / 2.3457e−06 / 1.8813e−05 (1600-12-28) | 3,900 · −0.01569 / 0.3346 / −0.67702 (1899-12-31) |
| All · F | 2,600 · −0.015806 / 0.33486 / −0.67813 (2100-01-01) | 2,600 · −0.46136 / 0.48023 / −0.64363 (2100-01-01) | 2,600 · −1.7178e−07 / 2.3828e−07 / −6.7839e−07 (2100-01-01) | 2,600 · −0.015806 / 0.33486 / −0.67813 (2100-01-01) |
| All · G | 5,187 · −0.015943 / 0.33517 / −0.6803 (2499-01-04) | 5,187 · −0.46075 / 0.47963 / −0.64508 (2499-01-04) | 5,187 · 9.9715e−07 / 8.3593e−06 / 7.6636e−05 (2499-01-04) | 5,187 · −0.015942 / 0.33517 / −0.68025 (2499-01-04) |
| All · H | 6,513 · −0.016146 / 0.33562 / −0.68294 (3000-01-08) | 6,513 · −0.46028 / 0.47923 / −0.64672 (3000-01-08) | 6,513 · 8.9517e−05 / 0.0006351 / 0.0046931 (3000-01-08) | 6,513 · −0.016056 / 0.33533 / −0.68104 (2773-01-06) |
| All | 65,013 · −0.015089 / 0.33323 / −0.68294 (3000-01-08) | 65,013 · −0.46437 / 0.48333 / −0.64672 (3000-01-08) | 65,013 · 0.33132 / 2.5659 / 35.113 (−2001-12-03) | 65,013 · 0.31623 / 2.4876 / 34.46 (−2001-12-03) |

## Sign changes

[The event probe](../23-probes/W5/events.cpp) ran `mdcNextSunZodiacConstellation` and `mdcNextMoonZodiacConstellation` from the lower limit, continuing 60 s after every answer. It excluded the first answer beyond the upper limit. It found **64,999 solar** and **868,954 lunar** changes in range. For each answer it solved a separate moving-boundary equation, using the API time only as a numerical seed. The ecliptic point always has latitude zero. The Sun uses apparent longitude and the Moon uses instantaneous geometric longitude.

**Frame tests** hold the public body longitude fixed as a function of time. I subtract the catalogue’s 2000B nutation at every trial, including for the core’s five-term Sun and Moon. I intersect the resulting moving longitude with each alternative boundary. **End-to-end tests** replace the body with DE441 + SOFA and use the fully independent date and FK4 reduction. In this last equation the common nutation in longitude cancels, so I solve in mean ecliptic coordinates. This retains the effect of the public API’s unequal nutation models in the difference.

For the end-to-end roots I checked the initial and final Roman labels, sign sequence, strict order, gaps below 49 days for the Sun and 4.2 days for the Moon, and labels on opposite sides at ±8.64 s. The largest final numerical correction was under 0.000011 s. **No sequence failure was found.** The sequence check uses matched roots and continuity. It relies on the public sequence for its seeds. The frame-only differences include the public solver’s own stopping error.

### Fixed FK4 change by boundary

Signs are named by the constellation **entered**, in the order of the public indices 0–12. For instance, the negative Scorpius numbers mean the current API answers earlier than this FK4 model. The same 0.68″ shift represents many more seconds for the Sun than for the Moon.

| Series | Start (″) | Sun (s) | Moon (s) |
| --- | --- | --- | --- |
| ARI | 5,001 · 0.20155 / 0.20155 / 0.20187 (−2001-12-03) | 5,000 · 4.9659 / 4.9659 / 5.0014 (−2000-02-23) | 66,843 · 0.36711 / 0.36827 / 0.41154 (−1502-10-29) |
| TAU | 5,001 · 0.30491 / 0.30491 / 0.30514 (3000-01-08) | 5,000 · 7.607 / 7.607 / 7.6417 (−1967-03-20) | 66,842 · 0.55541 / 0.55715 / 0.62227 (2738-07-05) |
| GEM | 5,001 · 0.38391 / 0.38391 / 0.38476 (3000-01-08) | 5,000 · 9.6713 / 9.6713 / 9.6779 (−0414-05-19) | 66,842 · 0.69933 / 0.70153 / 0.78463 (2977-11-21) |
| CNC | 5,001 · 0.38658 / 0.38658 / 0.38713 (3000-01-08) | 5,000 · 9.7214 / 9.7215 / 9.7354 (2900-08-02) | 66,842 · 0.70419 / 0.7064 / 0.78945 (2836-12-18) |
| LEO | 5,001 · 0.35538 / 0.35538 / 0.35544 (1607-12-29) | 5,000 · 8.8828 / 8.8828 / 8.8988 (2936-08-23) | 66,842 · 0.64734 / 0.64937 / 0.72495 (1208-12-06) |
| VIR | 5,001 · 0.22098 / 0.22098 / 0.22145 (−2001-12-03) | 5,000 · 5.4243 / 5.4243 / 5.4356 (2995-09-30) | 66,842 · 0.40251 / 0.40378 / 0.45152 (−1472-06-24) |
| LIB | 5,001 · −0.049303 / 0.049303 / −0.049608 (−2001-12-03) | 5,000 · −1.1797 / 1.1797 / −1.1815 (−1858-09-07) | 66,843 · −0.0898 / 0.090083 / −0.10145 (−1577-03-29) |
| SCO | 5,001 · −0.66861 / 0.66867 / −0.68294 (3000-01-08) | 5,000 · −15.839 / 15.841 / −16.251 (2997-12-07) | 66,843 · −1.2178 / 1.2217 / −1.3911 (2848-10-22) |
| OPH | 5,001 · −0.21781 / 0.21781 / −0.21858 (−2001-12-03) | 5,000 · −5.1471 / 5.1471 / −5.1531 (2999-12-13) | 66,843 · −0.39669 / 0.39794 / −0.446 (−1904-08-25) |
| SGR | 5,001 · −0.27988 / 0.27988 / −0.28074 (−2001-12-03) | 5,000 · −6.5881 / 6.5881 / −6.5943 (−1922-10-24) | 66,843 · −0.50975 / 0.51135 / −0.57284 (−1868-12-07) |
| CAP | 5,001 · −0.27174 / 0.27174 / −0.2727 (−2001-12-03) | 4,999 · −6.4071 / 6.4071 / −6.434 (−1998-11-25) | 66,843 · −0.49492 / 0.49648 / −0.55642 (−1832-10-09) |
| AQR | 5,001 · −0.15682 / 0.15682 / −0.15754 (−2001-12-03) | 5,000 · −3.7328 / 3.7328 / −3.7612 (−1998-12-22) | 66,843 · −0.28562 / 0.28652 / −0.32148 (−1973-11-06) |
| PSC | 5,001 · −0.40529 / 0.4053 / −0.41055 (3000-01-08) | 5,000 · −9.7697 / 9.7699 / −9.8629 (2985-03-25) | 66,843 · −0.73819 / 0.74053 / −0.83719 (2993-02-16) |

| Series · era | Start (″) | Sun (s) | Moon (s) |
| --- | --- | --- | --- |
| All · A | 13,013 · −0.014125 / 0.33103 / −0.65961 (−1001-12-09) | 13,000 · −0.15514 / 8.0388 / −15.595 (−1003-10-10) | 173,802 · −0.025717 / 0.60485 / −1.345 (−1019-11-18) |
| All · B | 13,000 · −0.014614 / 0.33215 / −0.66585 (−0001-12-17) | 13,000 · −0.16883 / 8.0666 / −15.765 (−0002-10-25) | 173,787 · −0.026588 / 0.60689 / −1.3578 (−0081-12-05) |
| All · C | 13,000 · −0.015098 / 0.33326 / −0.67186 (0999-12-24) | 12,999 · −0.18283 / 8.0942 / −15.932 (0993-11-08) | 173,787 · −0.027456 / 0.60891 / −1.3683 (0999-03-14) |
| All · D | 7,800 · −0.01548 / 0.33412 / −0.67533 (1599-12-29) | 7,800 · −0.19535 / 8.1156 / −16.032 (1595-11-17) | 104,272 · −0.028093 / 0.61047 / −1.3778 (1565-12-28) |
| All · E | 3,900 · −0.015691 / 0.3346 / −0.67702 (1899-12-31) | 3,900 · −0.20228 / 8.1275 / −16.079 (1896-11-21) | 52,137 · −0.028582 / 0.61134 / −1.3795 (1733-10-11) |
| All · F | 2,600 · −0.015806 / 0.33486 / −0.67813 (2100-01-01) | 2,613 · −0.20617 / 8.134 / −16.111 (2094-11-24) | 34,931 · −0.029241 / 0.6119 / −1.3835 (2097-01-09) |
| All · G | 5,187 · −0.015943 / 0.33517 / −0.6803 (2499-01-04) | 5,187 · −0.21088 / 8.1418 / −16.174 (2495-11-30) | 69,341 · −0.028944 / 0.61241 / −1.3865 (2460-01-19) |
| All · H | 6,513 · −0.016146 / 0.33562 / −0.68294 (3000-01-08) | 6,500 · −0.21799 / 8.1532 / −16.251 (2997-12-07) | 86,897 · −0.029305 / 0.61325 / −1.3911 (2848-10-22) |
| All | 65,013 · −0.015089 / 0.33323 / −0.68294 (3000-01-08) | 64,999 · −0.18385 / 8.0935 / −16.251 (2997-12-07) | 868,954 · −0.027454 / 0.60887 / −1.3911 (2848-10-22) |

<details>
<summary>FK4 only, each boundary and both searches by era</summary>

| Series · era | Start (″) | Sun (s) | Moon (s) |
| --- | --- | --- | --- |
| ARI · A | 1,001 · 0.20179 / 0.20179 / 0.20187 (−2001-12-03) | 1,000 · 4.9925 / 4.9925 / 5.0014 (−2000-02-23) | 13,369 · 0.36756 / 0.36871 / 0.41154 (−1502-10-29) |
| ARI · B | 1,000 · 0.20165 / 0.20165 / 0.20172 (−1000-12-09) | 1,000 · 4.9788 / 4.9788 / 4.9876 (−0983-03-08) | 13,369 · 0.36732 / 0.36848 / 0.41136 (−0785-01-29) |
| ARI · C | 1,000 · 0.20153 / 0.20153 / 0.20159 (0000-12-16) | 1,000 · 4.9654 / 4.9654 / 4.9739 (0004-03-21) | 13,368 · 0.36707 / 0.36822 / 0.41096 (0321-11-18) |
| ARI · D | 600 · 0.20144 / 0.20144 / 0.20147 (1000-12-24) | 600 · 4.955 / 4.955 / 4.9607 (1005-04-05) | 8,021 · 0.36703 / 0.36819 / 0.41092 (1038-02-17) |
| ARI · E | 300 · 0.2014 / 0.2014 / 0.20141 (1600-12-28) | 300 · 4.9494 / 4.9494 / 4.9532 (1615-04-13) | 4,010 · 0.36692 / 0.36807 / 0.41061 (1790-12-16) |
| ARI · F | 200 · 0.20137 / 0.20137 / 0.20138 (1900-12-31) | 201 · 4.9463 / 4.9463 / 4.9492 (1905-04-18) | 2,687 · 0.36671 / 0.36786 / 0.41065 (1967-12-12) |
| ARI · G | 399 · 0.20135 / 0.20135 / 0.20137 (2101-01-01) | 399 · 4.9426 / 4.9426 / 4.9469 (2103-04-20) | 5,334 · 0.36681 / 0.36797 / 0.41057 (2339-03-14) |
| ARI · H | 501 · 0.20131 / 0.20131 / 0.20133 (2500-01-04) | 500 · 4.9372 / 4.9372 / 4.9422 (2518-04-26) | 6,685 · 0.3665 / 0.36765 / 0.41068 (2516-03-09) |
| TAU · A | 1,001 · 0.30479 / 0.30479 / 0.3048 (−1001-12-09) | 1,000 · 7.6324 / 7.6324 / 7.6417 (−1967-03-20) | 13,369 · 0.55519 / 0.55693 / 0.62164 (−1466-11-21) |
| TAU · B | 1,000 · 0.30482 / 0.30482 / 0.30485 (−0001-12-17) | 1,000 · 7.6196 / 7.6196 / 7.6294 (−0999-04-03) | 13,368 · 0.55526 / 0.55701 / 0.62174 (−0183-12-06) |
| TAU · C | 1,000 · 0.30488 / 0.30488 / 0.30492 (0999-12-24) | 1,000 · 7.6069 / 7.6069 / 7.6163 (0037-04-16) | 13,369 · 0.55536 / 0.5571 / 0.62176 (0729-06-02) |
| TAU · D | 600 · 0.30495 / 0.30495 / 0.30498 (1599-12-29) | 600 · 7.5967 / 7.5967 / 7.6035 (1008-04-30) | 8,021 · 0.55563 / 0.55737 / 0.6219 (1463-12-30) |
| TAU · E | 300 · 0.30499 / 0.30499 / 0.30501 (1899-12-31) | 300 · 7.5911 / 7.5911 / 7.5962 (1618-05-09) | 4,010 · 0.55568 / 0.55744 / 0.62192 (1827-01-08) |
| TAU · F | 200 · 0.30502 / 0.30502 / 0.30503 (2100-01-01) | 201 · 7.588 / 7.588 / 7.5923 (1900-05-13) | 2,687 · 0.55518 / 0.55692 / 0.62203 (2004-01-03) |
| TAU · G | 399 · 0.30505 / 0.30505 / 0.30508 (2499-01-04) | 399 · 7.5843 / 7.5843 / 7.5899 (2109-05-15) | 5,334 · 0.55577 / 0.55751 / 0.62199 (2366-04-14) |
| TAU · H | 501 · 0.30511 / 0.30511 / 0.30514 (3000-01-08) | 500 · 7.5787 / 7.5787 / 7.585 (2502-05-21) | 6,684 · 0.55563 / 0.55738 / 0.62227 (2738-07-05) |
| GEM · A | 1,001 · 0.38321 / 0.38321 / 0.38338 (−1001-12-09) | 1,000 · 9.6719 / 9.6719 / 9.6772 (−1111-05-09) | 13,369 · 0.69807 / 0.70027 / 0.78157 (−1040-06-15) |
| GEM · B | 1,000 · 0.38356 / 0.38356 / 0.38373 (−0001-12-17) | 1,000 · 9.6731 / 9.6731 / 9.6779 (−0414-05-19) | 13,368 · 0.69867 / 0.70086 / 0.78265 (−0147-10-08) |
| GEM · C | 1,000 · 0.38391 / 0.38391 / 0.38408 (0999-12-24) | 1,000 · 9.6728 / 9.6728 / 9.6778 (0028-05-24) | 13,369 · 0.69935 / 0.70155 / 0.78305 (0968-10-18) |
| GEM · D | 600 · 0.38419 / 0.38419 / 0.38429 (1599-12-29) | 600 · 9.6715 / 9.6715 / 9.6764 (1056-06-08) | 8,021 · 0.69997 / 0.70216 / 0.78384 (1518-02-01) |
| GEM · E | 300 · 0.38434 / 0.38434 / 0.38439 (1899-12-31) | 300 · 9.6703 / 9.6703 / 9.6752 (1685-06-16) | 4,010 · 0.70013 / 0.70235 / 0.78386 (1695-01-26) |
| GEM · F | 200 · 0.38443 / 0.38443 / 0.38446 (2100-01-01) | 201 · 9.6695 / 9.6695 / 9.6739 (1948-06-20) | 2,687 · 0.69942 / 0.70161 / 0.78378 (2049-02-12) |
| GEM · G | 399 · 0.38453 / 0.38453 / 0.38459 (2499-01-04) | 399 · 9.6685 / 9.6685 / 9.6736 (2127-06-23) | 5,334 · 0.70058 / 0.70277 / 0.78413 (2420-05-16) |
| GEM · H | 501 · 0.38468 / 0.38468 / 0.38476 (3000-01-08) | 500 · 9.6666 / 9.6666 / 9.6719 (2542-06-29) | 6,684 · 0.70082 / 0.70302 / 0.78463 (2977-11-21) |
| CNC · A | 1,001 · 0.38605 / 0.38605 / 0.3862 (−1001-12-09) | 1,000 · 9.7076 / 9.7076 / 9.7168 (−1016-06-08) | 13,369 · 0.70323 / 0.70544 / 0.7873 (−1004-07-07) |
| CNC · B | 1,000 · 0.38634 / 0.38634 / 0.38648 (−0001-12-17) | 1,000 · 9.717 / 9.717 / 9.7249 (−0056-06-22) | 13,368 · 0.70375 / 0.70596 / 0.78815 (−0111-10-30) |
| CNC · C | 1,000 · 0.38661 / 0.38661 / 0.38673 (0999-12-24) | 1,000 · 9.7239 / 9.7239 / 9.7309 (0999-07-06) | 13,369 · 0.70424 / 0.70645 / 0.78845 (0827-11-15) |
| CNC · D | 600 · 0.3868 / 0.3868 / 0.38686 (1599-12-29) | 600 · 9.7277 / 9.7277 / 9.733 (1525-07-14) | 8,020 · 0.70468 / 0.70691 / 0.78904 (1554-02-23) |
| CNC · E | 300 · 0.38689 / 0.38689 / 0.38693 (1899-12-31) | 300 · 9.7292 / 9.7292 / 9.7341 (1856-07-18) | 4,011 · 0.70462 / 0.70682 / 0.78878 (1731-02-18) |
| CNC · F | 200 · 0.38695 / 0.38695 / 0.38697 (2100-01-01) | 201 · 9.7298 / 9.7298 / 9.7343 (2043-07-21) | 2,687 · 0.704 / 0.70622 / 0.78868 (1934-09-04) |
| CNC · G | 399 · 0.387 / 0.387 / 0.38704 (2499-01-04) | 399 · 9.7303 / 9.7303 / 9.7349 (2458-07-26) | 5,334 · 0.70506 / 0.70728 / 0.78911 (2279-06-13) |
| CNC · H | 501 · 0.38709 / 0.38709 / 0.38713 (3000-01-08) | 500 · 9.7306 / 9.7306 / 9.7354 (2900-08-02) | 6,684 · 0.70538 / 0.70758 / 0.78945 (2836-12-18) |
| LEO · A | 1,001 · 0.35526 / 0.35526 / 0.35532 (−1001-12-09) | 1,000 · 8.8669 / 8.8669 / 8.8759 (−1007-06-29) | 13,369 · 0.64712 / 0.64915 / 0.72458 (−1154-08-12) |
| LEO · B | 1,000 · 0.35536 / 0.35536 / 0.35539 (−0001-12-17) | 1,000 · 8.8771 / 8.8771 / 8.8854 (−0020-07-13) | 13,368 · 0.64731 / 0.64935 / 0.72484 (−0438-11-12) |
| LEO · C | 1,000 · 0.35541 / 0.35541 / 0.35543 (0999-12-24) | 1,000 · 8.8851 / 8.8851 / 8.892 (0978-07-27) | 13,368 · 0.6474 / 0.64942 / 0.72478 (0297-06-10) |
| LEO · D | 600 · 0.35543 / 0.35543 / 0.35544 (1599-12-29) | 600 · 8.8899 / 8.8899 / 8.8952 (1561-08-04) | 8,021 · 0.64747 / 0.64952 / 0.72495 (1208-12-06) |
| LEO · E | 300 · 0.35544 / 0.35544 / 0.35544 (1607-12-29) | 300 · 8.8919 / 8.8919 / 8.8966 (1892-08-08) | 4,011 · 0.64725 / 0.64927 / 0.72465 (1758-03-20) |
| LEO · F | 200 · 0.35543 / 0.35543 / 0.35544 (1900-12-31) | 201 · 8.8928 / 8.8928 / 8.8971 (2079-08-11) | 2,687 · 0.64677 / 0.64881 / 0.72469 (1952-06-26) |
| LEO · G | 399 · 0.35543 / 0.35543 / 0.35543 (2101-01-01) | 399 · 8.8937 / 8.8937 / 8.8982 (2494-08-16) | 5,334 · 0.64748 / 0.64952 / 0.72476 (2138-09-29) |
| LEO · H | 501 · 0.35541 / 0.35541 / 0.35542 (2500-01-04) | 500 · 8.8946 / 8.8946 / 8.8988 (2936-08-23) | 6,684 · 0.64774 / 0.64976 / 0.72479 (2686-12-26) |
| VIR · A | 1,001 · 0.22137 / 0.22137 / 0.22145 (−2001-12-03) | 1,000 · 5.4149 / 5.4149 / 5.4201 (−1005-08-06) | 13,369 · 0.4032 / 0.40447 / 0.45152 (−1472-06-24) |
| VIR · B | 1,000 · 0.22119 / 0.22119 / 0.22128 (−1000-12-09) | 1,000 · 5.4204 / 5.4204 / 5.4252 (−0045-08-20) | 13,368 · 0.40289 / 0.40416 / 0.45125 (−0932-09-18) |
| VIR · C | 1,000 · 0.22099 / 0.22099 / 0.22109 (0000-12-16) | 1,000 · 5.4251 / 5.4251 / 5.4296 (0999-09-02) | 13,368 · 0.40253 / 0.40379 / 0.45087 (0006-10-05) |
| VIR · D | 600 · 0.22083 / 0.22083 / 0.22089 (1000-12-24) | 600 · 5.4283 / 5.4283 / 5.4318 (1593-09-11) | 8,021 · 0.40217 / 0.40343 / 0.45031 (1086-01-13) |
| VIR · E | 300 · 0.22074 / 0.22074 / 0.22077 (1600-12-28) | 300 · 5.4299 / 5.4299 / 5.4327 (1894-09-15) | 4,011 · 0.40194 / 0.40322 / 0.45018 (1820-08-11) |
| VIR · F | 200 · 0.22068 / 0.22068 / 0.2207 (1900-12-31) | 201 · 5.4307 / 5.4307 / 5.4333 (2035-09-17) | 2,687 · 0.40181 / 0.40307 / 0.45014 (1997-08-06) |
| VIR · G | 399 · 0.22062 / 0.22062 / 0.22066 (2101-01-01) | 399 · 5.4315 / 5.4315 / 5.4343 (2496-09-22) | 5,334 · 0.40182 / 0.40307 / 0.45 (2192-11-01) |
| VIR · H | 501 · 0.22052 / 0.22052 / 0.22058 (2500-01-04) | 500 · 5.4327 / 5.4327 / 5.4356 (2995-09-30) | 6,684 · 0.40193 / 0.4032 / 0.44966 (2732-02-07) |
| LIB · A | 1,001 · −0.049553 / 0.049553 / −0.049608 (−2001-12-03) | 1,000 · −1.1809 / 1.1809 / −1.1815 (−1858-09-07) | 13,370 · −0.090258 / 0.090543 / −0.10145 (−1577-03-29) |
| LIB · B | 1,000 · −0.049436 / 0.049436 / −0.049496 (−1000-12-09) | 1,000 · −1.1804 / 1.1804 / −1.1812 (−0993-09-20) | 13,368 · −0.090041 / 0.090323 / −0.10089 (−0869-11-11) |
| LIB · C | 1,000 · −0.04931 / 0.04931 / −0.049374 (0000-12-16) | 1,000 · −1.1798 / 1.1798 / −1.1806 (0054-10-04) | 13,368 · −0.089814 / 0.090097 / −0.10073 (0051-08-26) |
| LIB · D | 600 · −0.049204 / 0.049204 / −0.049244 (1000-12-24) | 600 · −1.1793 / 1.1793 / −1.18 (1014-10-18) | 8,021 · −0.089592 / 0.089873 / −0.10038 (1166-09-07) |
| LIB · E | 300 · −0.049142 / 0.049142 / −0.049163 (1600-12-28) | 300 · −1.1789 / 1.1789 / −1.1795 (1635-10-26) | 4,011 · −0.089486 / 0.089768 / −0.10028 (1697-09-18) |
| LIB · F | 200 · −0.049108 / 0.049108 / −0.049122 (1900-12-31) | 201 · −1.1787 / 1.1787 / −1.1792 (1974-10-31) | 2,687 · −0.089497 / 0.08978 / −0.10017 (2069-12-10) |
| LIB · G | 399 · −0.049066 / 0.049066 / −0.049094 (2101-01-01) | 399 · −1.1784 / 1.1784 / −1.179 (2115-11-02) | 5,334 · −0.089355 / 0.089636 / −0.10007 (2237-09-23) |
| LIB · H | 501 · −0.049002 / 0.049002 / −0.049038 (2500-01-04) | 500 · −1.178 / 1.178 / −1.1788 (2500-11-07) | 6,684 · −0.08929 / 0.08957 / −0.099922 (2600-12-23) |
| SCO · A | 1,001 · −0.65642 / 0.65642 / −0.65961 (−1001-12-09) | 1,000 · −15.502 / 15.502 / −15.595 (−1003-10-10) | 13,370 · −1.1956 / 1.1993 / −1.345 (−1019-11-18) |
| SCO · B | 1,000 · −0.66275 / 0.66275 / −0.66585 (−0001-12-17) | 1,000 · −15.675 / 15.675 / −15.765 (−0002-10-25) | 13,368 · −1.2071 / 1.2109 / −1.3578 (−0081-12-05) |
| SCO · C | 1,000 · −0.66888 / 0.66888 / −0.67186 (0999-12-24) | 1,000 · −15.844 / 15.844 / −15.932 (0993-11-08) | 13,368 · −1.2182 / 1.2221 / −1.3683 (0999-03-14) |
| SCO · D | 600 · −0.6736 / 0.6736 / −0.67533 (1599-12-29) | 600 · −15.977 / 15.977 / −16.032 (1595-11-17) | 8,021 · −1.2265 / 1.2303 / −1.3778 (1565-12-28) |
| SCO · E | 300 · −0.67618 / 0.67618 / −0.67702 (1899-12-31) | 300 · −16.05 / 16.05 / −16.079 (1896-11-21) | 4,011 · −1.2313 / 1.2352 / −1.3795 (1733-10-11) |
| SCO · F | 200 · −0.67758 / 0.67758 / −0.67813 (2100-01-01) | 201 · −16.09 / 16.09 / −16.111 (2094-11-24) | 2,687 · −1.2352 / 1.2391 / −1.3835 (2097-01-09) |
| SCO · G | 399 · −0.67922 / 0.67922 / −0.6803 (2499-01-04) | 399 · −16.137 / 16.137 / −16.174 (2495-11-30) | 5,334 · −1.2369 / 1.2408 / −1.3865 (2460-01-19) |
| SCO · H | 501 · −0.68163 / 0.68163 / −0.68294 (3000-01-08) | 500 · −16.206 / 16.207 / −16.251 (2997-12-07) | 6,684 · −1.2417 / 1.2456 / −1.3911 (2848-10-22) |
| OPH · A | 1,001 · −0.21842 / 0.21842 / −0.21858 (−2001-12-03) | 1,000 · −5.1456 / 5.1456 / −5.1479 (−1858-10-07) | 13,370 · −0.39782 / 0.39907 / −0.446 (−1904-08-25) |
| OPH · B | 1,000 · −0.21811 / 0.21811 / −0.21827 (−1000-12-09) | 1,000 · −5.1458 / 5.1458 / −5.1484 (−0125-10-31) | 13,368 · −0.39725 / 0.3985 / −0.44495 (−0621-09-10) |
| OPH · C | 1,000 · −0.2178 / 0.2178 / −0.21796 (0000-12-16) | 1,000 · −5.1466 / 5.1466 / −5.1493 (0930-11-15) | 13,368 · −0.39668 / 0.39793 / −0.44482 (0105-12-19) |
| OPH · D | 600 · −0.21756 / 0.21756 / −0.21765 (1000-12-24) | 600 · −5.1476 / 5.1476 / −5.1501 (1559-11-24) | 8,021 · −0.39612 / 0.39737 / −0.44394 (1025-10-04) |
| OPH · E | 300 · −0.21742 / 0.21742 / −0.21746 (1600-12-28) | 300 · −5.1483 / 5.1483 / −5.1507 (1879-11-28) | 4,011 · −0.39593 / 0.39717 / −0.44377 (1752-01-12) |
| OPH · F | 200 · −0.21734 / 0.21734 / −0.21737 (1900-12-31) | 201 · −5.1488 / 5.1488 / −5.1511 (1974-11-29) | 2,687 · −0.39623 / 0.39748 / −0.44353 (1929-01-07) |
| OPH · G | 399 · −0.21725 / 0.21725 / −0.21731 (2101-01-01) | 399 · −5.1494 / 5.1494 / −5.1518 (2484-12-05) | 5,334 · −0.39562 / 0.39687 / −0.44324 (2115-01-21) |
| OPH · H | 501 · −0.21711 / 0.21711 / −0.21719 (2500-01-04) | 500 · −5.1504 / 5.1504 / −5.1531 (2999-12-13) | 6,684 · −0.39548 / 0.39672 / −0.44262 (2680-10-19) |
| SGR · A | 1,001 · −0.28057 / 0.28057 / −0.28074 (−2001-12-03) | 1,000 · −6.5903 / 6.5903 / −6.5943 (−1922-10-24) | 13,370 · −0.51101 / 0.51261 / −0.57284 (−1868-12-07) |
| SGR · B | 1,000 · −0.28022 / 0.28022 / −0.2804 (−1000-12-09) | 1,000 · −6.5882 / 6.5882 / −6.5917 (−0943-11-07) | 13,368 · −0.51037 / 0.51198 / −0.57185 (−0417-10-06) |
| SGR · C | 1,000 · −0.27988 / 0.27988 / −0.28005 (0000-12-16) | 1,000 · −6.5871 / 6.5871 / −6.5905 (0017-11-20) | 13,368 · −0.50973 / 0.51133 / −0.57126 (0123-12-31) |
| SGR · D | 600 · −0.2796 / 0.2796 / −0.27971 (1000-12-24) | 600 · −6.5869 / 6.5869 / −6.59 (1061-12-05) | 8,021 · −0.50912 / 0.51072 / −0.57066 (1229-10-29) |
| SGR · E | 300 · −0.27945 / 0.27945 / −0.2795 (1600-12-28) | 300 · −6.5871 / 6.5871 / −6.5899 (1750-12-14) | 4,011 · −0.50897 / 0.51057 / −0.57042 (1602-01-19) |
| SGR · F | 200 · −0.27937 / 0.27937 / −0.2794 (1900-12-31) | 201 · −6.5873 / 6.5873 / −6.5904 (2097-12-18) | 2,687 · −0.50936 / 0.51095 / −0.57007 (1956-02-07) |
| SGR · G | 399 · −0.27927 / 0.27927 / −0.27933 (2101-01-01) | 399 · −6.5877 / 6.5877 / −6.5906 (2436-12-23) | 5,333 · −0.50857 / 0.51017 / −0.56981 (2133-02-01) |
| SGR · H | 501 · −0.27912 / 0.27912 / −0.2792 (2500-01-04) | 500 · −6.5884 / 6.5884 / −6.5917 (2973-12-31) | 6,685 · −0.50833 / 0.50992 / −0.5694 (2884-11-13) |
| CAP · A | 1,001 · −0.2725 / 0.2725 / −0.2727 (−2001-12-03) | 1,000 · −6.4257 / 6.4257 / −6.434 (−1998-11-25) | 13,370 · −0.49632 / 0.49788 / −0.55642 (−1832-10-09) |
| CAP · B | 1,000 · −0.27211 / 0.27211 / −0.27231 (−1000-12-09) | 1,000 · −6.4151 / 6.4151 / −6.4225 (−0984-12-09) | 13,368 · −0.4956 / 0.49716 / −0.55545 (−0726-10-29) |
| CAP · C | 1,000 · −0.27173 / 0.27173 / −0.27192 (0000-12-16) | 999 · −6.4058 / 6.4058 / −6.4129 (0006-12-23) | 13,368 · −0.4949 / 0.49646 / −0.55482 (0001-02-06) |
| CAP · D | 600 · −0.27143 / 0.27143 / −0.27154 (1000-12-24) | 600 · −6.3992 / 6.3992 / −6.4039 (1002-01-06) | 8,021 · −0.4943 / 0.49585 / −0.55412 (1097-11-17) |
| CAP · E | 300 · −0.27127 / 0.27127 / −0.27132 (1600-12-28) | 300 · −6.3959 / 6.3959 / −6.3996 (1615-01-14) | 4,010 · −0.4942 / 0.49577 / −0.55367 (1647-03-02) |
| CAP · F | 200 · −0.27118 / 0.27118 / −0.27121 (1900-12-31) | 201 · −6.3942 / 6.3942 / −6.3974 (1946-01-19) | 2,687 · −0.49441 / 0.49594 / −0.55294 (2001-02-20) |
| CAP · G | 399 · −0.27107 / 0.27107 / −0.27114 (2101-01-01) | 399 · −6.3923 / 6.3923 / −6.3961 (2106-01-21) | 5,334 · −0.49363 / 0.49518 / −0.55263 (2178-03-14) |
| CAP · H | 501 · −0.27091 / 0.27091 / −0.271 (2500-01-04) | 500 · −6.3896 / 6.3896 / −6.3934 (2510-01-27) | 6,685 · −0.49324 / 0.4948 / −0.55273 (2929-12-25) |
| AQR · A | 1,001 · −0.15738 / 0.15738 / −0.15754 (−2001-12-03) | 1,000 · −3.7536 / 3.7536 / −3.7612 (−1998-12-22) | 13,369 · −0.28666 / 0.28757 / −0.32148 (−1973-11-06) |
| AQR · B | 1,000 · −0.15708 / 0.15708 / −0.15723 (−1000-12-09) | 1,000 · −3.7422 / 3.7422 / −3.7493 (−0999-01-05) | 13,369 · −0.2861 / 0.287 / −0.32069 (−0867-11-26) |
| AQR · C | 1,000 · −0.1568 / 0.1568 / −0.15694 (0000-12-16) | 1,000 · −3.7317 / 3.7317 / −3.7382 (0007-01-19) | 13,368 · −0.28559 / 0.28649 / −0.32008 (0037-02-28) |
| AQR · D | 600 · −0.15659 / 0.15659 / −0.15666 (1000-12-24) | 600 · −3.7241 / 3.7241 / −3.7283 (1005-02-02) | 8,021 · −0.28521 / 0.28611 / −0.3196 (1133-12-10) |
| AQR · E | 300 · −0.15647 / 0.15647 / −0.15651 (1600-12-28) | 300 · −3.7201 / 3.7201 / −3.7228 (1615-02-11) | 4,010 · −0.28508 / 0.28598 / −0.31926 (1683-03-24) |
| AQR · F | 200 · −0.15641 / 0.15641 / −0.15643 (1900-12-31) | 201 · −3.718 / 3.718 / −3.7202 (1900-02-15) | 2,687 · −0.28512 / 0.28601 / −0.31869 (2037-04-10) |
| AQR · G | 399 · −0.15634 / 0.15634 / −0.15639 (2101-01-01) | 399 · −3.7155 / 3.7155 / −3.7186 (2125-02-17) | 5,334 · −0.28473 / 0.28562 / −0.31882 (2435-01-04) |
| AQR · H | 501 · −0.15623 / 0.15623 / −0.15629 (2500-01-04) | 500 · −3.7121 / 3.7121 / −3.7154 (2502-02-23) | 6,685 · −0.28439 / 0.28529 / −0.31877 (2611-12-31) |
| PSC · A | 1,001 · −0.40125 / 0.40125 / −0.4022 (−1001-12-09) | 1,000 · −9.7053 / 9.7053 / −9.7228 (−1023-01-28) | 13,369 · −0.73085 / 0.73315 / −0.82009 (−1008-12-22) |
| PSC · B | 1,000 · −0.40319 / 0.40319 / −0.40419 (−0001-12-17) | 1,000 · −9.7345 / 9.7345 / −9.7539 (−0014-02-12) | 13,369 · −0.73438 / 0.73668 / −0.82371 (−0123-12-25) |
| PSC · C | 1,000 · −0.40522 / 0.40522 / −0.40626 (0999-12-24) | 1,000 · −9.767 / 9.767 / −9.7875 (0981-02-25) | 13,368 · −0.73806 / 0.74039 / −0.82894 (0993-01-05) |
| PSC · D | 600 · −0.40689 / 0.40689 / −0.40753 (1599-12-29) | 600 · −9.7948 / 9.7948 / −9.8093 (1586-03-06) | 8,021 · −0.74126 / 0.7436 / −0.83078 (1524-01-20) |
| PSC · E | 300 · −0.40785 / 0.40785 / −0.40817 (1899-12-31) | 300 · −9.8113 / 9.8113 / −9.8206 (1895-03-11) | 4,010 · −0.74305 / 0.74536 / −0.83171 (1887-04-19) |
| PSC · F | 200 · −0.40838 / 0.40838 / −0.4086 (2100-01-01) | 201 · −9.8206 / 9.8206 / −9.828 (2085-03-12) | 2,687 · −0.74421 / 0.74657 / −0.83257 (2099-10-25) |
| PSC · G | 399 · −0.40903 / 0.40903 / −0.40946 (2499-01-04) | 399 · −9.8321 / 9.8321 / −9.8429 (2489-03-18) | 5,334 · −0.74505 / 0.7474 / −0.83513 (2462-02-03) |
| PSC · H | 501 · −0.41001 / 0.41001 / −0.41055 (3000-01-08) | 500 · −9.8495 / 9.8495 / −9.8629 (2985-03-25) | 6,685 · −0.7463 / 0.74863 / −0.83719 (2993-02-16) |

</details>

### VI/49 chart with the public date rotation

The chart estimates put the starts consistently east of the library’s. The maximum measured change in time is **15.73 s** for the Sun and **1.32 s** for the Moon. The opposite signs for some entries compared with the FK4 experiment are why the two estimates should remain distinct.

| Series · era | Start (″) | Sun (s) | Moon (s) |
| --- | --- | --- | --- |
| All · A | 13,013 · −0.46388 / 0.48257 / −0.63833 (−1001-12-09) | 13,000 · −11.22 / 11.651 / −15.635 (−1005-08-06) | 173,802 · −0.84492 / 0.88173 / −1.302 (−1109-09-23) |
| All · B | 13,000 · −0.46808 / 0.48712 / −0.63886 (−0001-12-17) | 13,000 · −11.321 / 11.759 / −15.676 (−0045-08-20) | 173,787 · −0.85258 / 0.89005 / −1.3028 (−0012-07-04) |
| All · C | 13,000 · −0.46636 / 0.48549 / −0.63899 (0999-12-24) | 12,999 · −11.283 / 11.726 / −15.706 (0999-09-02) | 173,787 · −0.84942 / 0.88705 / −1.3037 (0956-12-14) |
| All · D | 7,800 · −0.46364 / 0.48266 / −0.64164 (1599-12-29) | 7,800 · −11.221 / 11.663 / −15.717 (1593-09-11) | 104,272 · −0.84446 / 0.88184 / −1.3083 (1506-03-30) |
| All · E | 3,900 · −0.46206 / 0.48097 / −0.64286 (1899-12-31) | 3,900 · −11.185 / 11.626 / −15.721 (1894-09-15) | 52,137 · −0.84161 / 0.87879 / −1.3105 (1860-03-19) |
| All · F | 2,600 · −0.46136 / 0.48023 / −0.64363 (2100-01-01) | 2,613 · −11.169 / 11.61 / −15.723 (2054-09-17) | 34,931 · −0.84049 / 0.87769 / −1.3111 (2071-12-26) |
| All · G | 5,187 · −0.46075 / 0.47963 / −0.64508 (2499-01-04) | 5,187 · −11.156 / 11.597 / −15.726 (2412-09-22) | 69,341 · −0.8392 / 0.87632 / −1.3153 (2435-01-04) |
| All · H | 6,513 · −0.46028 / 0.47923 / −0.64672 (3000-01-08) | 6,500 · −11.146 / 11.589 / −15.728 (2759-09-27) | 86,897 · −0.83837 / 0.87561 / −1.3197 (2966-01-16) |
| All | 65,013 · −0.46437 / 0.48333 / −0.64672 (3000-01-08) | 64,999 · −11.236 / 11.675 / −15.728 (2759-09-27) | 868,954 · −0.84581 / 0.8831 / −1.3197 (2966-01-16) |

<details>
<summary>VI/49 chart, each boundary and both searches by era</summary>

| Series · era | Start (″) | Sun (s) | Moon (s) |
| --- | --- | --- | --- |
| ARI · A | 1,001 · −0.61922 / 0.61922 / −0.61962 (−2001-12-03) | 1,000 · −15.32 / 15.32 / −15.352 (−2000-02-23) | 13,369 · −1.1279 / 1.1314 / −1.2631 (−1882-03-23) |
| ARI · B | 1,000 · −0.61838 / 0.61838 / −0.61881 (−1000-12-09) | 1,000 · −15.268 / 15.268 / −15.3 (−0994-03-08) | 13,369 · −1.1264 / 1.13 / −1.2617 (−0785-01-29) |
| ARI · C | 1,000 · −0.61751 / 0.61751 / −0.61795 (0000-12-16) | 1,000 · −15.215 / 15.215 / −15.247 (0004-03-21) | 13,368 · −1.1248 / 1.1283 / −1.2595 (0144-11-22) |
| ARI · D | 600 · −0.61678 / 0.61678 / −0.61706 (1000-12-24) | 600 · −15.172 / 15.172 / −15.193 (1005-04-05) | 8,021 · −1.1238 / 1.1273 / −1.2585 (1038-02-17) |
| ARI · E | 300 · −0.61637 / 0.61637 / −0.61651 (1600-12-28) | 300 · −15.147 / 15.147 / −15.161 (1604-04-12) | 4,010 · −1.123 / 1.1265 / −1.2566 (1790-12-16) |
| ARI · F | 200 · −0.61614 / 0.61614 / −0.61623 (1900-12-31) | 201 · −15.134 / 15.134 / −15.145 (1905-04-18) | 2,687 · −1.122 / 1.1255 / −1.2565 (1967-12-12) |
| ARI · G | 399 · −0.61586 / 0.61586 / −0.61604 (2101-01-01) | 399 · −15.118 / 15.118 / −15.134 (2103-04-20) | 5,334 · −1.122 / 1.1255 / −1.2558 (2144-12-06) |
| ARI · H | 501 · −0.61543 / 0.61543 / −0.61567 (2500-01-04) | 500 · −15.094 / 15.094 / −15.113 (2518-04-26) | 6,685 · −1.1204 / 1.124 / −1.2559 (2516-03-09) |
| TAU · A | 1,001 · −0.25215 / 0.25215 / −0.2526 (−2001-12-03) | 1,000 · −6.3143 / 6.3143 / −6.3328 (−1994-03-20) | 13,369 · −0.45931 / 0.46075 / −0.51484 (−1997-11-08) |
| TAU · B | 1,000 · −0.25122 / 0.25122 / −0.25169 (−1000-12-09) | 1,000 · −6.2796 / 6.2797 / −6.3001 (−0999-04-03) | 13,368 · −0.45762 / 0.45906 / −0.51307 (−0926-02-25) |
| TAU · C | 1,000 · −0.25023 / 0.25023 / −0.25073 (0000-12-16) | 1,000 · −6.2434 / 6.2434 / −6.264 (0010-04-16) | 13,369 · −0.45582 / 0.45725 / −0.51092 (0003-11-22) |
| TAU · D | 600 · −0.24942 / 0.24942 / −0.24973 (1000-12-24) | 600 · −6.2134 / 6.2134 / −6.227 (1008-04-30) | 8,021 · −0.45446 / 0.45588 / −0.50899 (1074-03-11) |
| TAU · E | 300 · −0.24895 / 0.24895 / −0.24911 (1600-12-28) | 300 · −6.1963 / 6.1963 / −6.2044 (1602-05-08) | 4,010 · −0.45359 / 0.45502 / −0.50786 (1640-12-24) |
| TAU · F | 200 · −0.24869 / 0.24869 / −0.2488 (1900-12-31) | 201 · −6.1867 / 6.1867 / −6.1931 (1900-05-13) | 2,687 · −0.45266 / 0.45408 / −0.50716 (2004-01-03) |
| TAU · G | 399 · −0.24838 / 0.24838 / −0.24859 (2101-01-01) | 399 · −6.1751 / 6.1751 / −6.1852 (2101-05-15) | 5,334 · −0.45252 / 0.45393 / −0.50659 (2180-12-28) |
| TAU · H | 501 · −0.2479 / 0.2479 / −0.24816 (2500-01-04) | 500 · −6.1577 / 6.1577 / −6.17 (2502-05-21) | 6,684 · −0.45145 / 0.45288 / −0.50595 (2543-04-09) |
| GEM · A | 1,001 · −0.27328 / 0.27328 / −0.27443 (−2001-12-03) | 1,000 · −6.8973 / 6.8974 / −6.9313 (−1995-04-27) | 13,369 · −0.49782 / 0.49939 / −0.55962 (−1961-09-10) |
| GEM · B | 1,000 · −0.27197 / 0.27197 / −0.27219 (−1000-12-09) | 1,000 · −6.859 / 6.859 / −6.8699 (−0997-05-12) | 13,368 · −0.49541 / 0.49697 / −0.55475 (−0881-04-08) |
| GEM · C | 1,000 · −0.27154 / 0.27154 / −0.27176 (0000-12-16) | 1,000 · −6.8417 / 6.8417 / −6.8532 (0001-05-24) | 13,369 · −0.49466 / 0.49622 / −0.55416 (0030-10-03) |
| GEM · D | 600 · −0.2712 / 0.2712 / −0.27133 (1000-12-24) | 600 · −6.8271 / 6.8271 / −6.8354 (1007-06-08) | 8,021 · −0.49412 / 0.49566 / −0.55303 (1518-02-01) |
| GEM · E | 300 · −0.27101 / 0.27101 / −0.27107 (1600-12-28) | 300 · −6.8187 / 6.8187 / −6.8244 (1601-06-15) | 4,010 · −0.49368 / 0.49524 / −0.55279 (1695-01-26) |
| GEM · F | 200 · −0.2709 / 0.2709 / −0.27094 (1900-12-31) | 201 · −6.814 / 6.814 / −6.8184 (1902-06-21) | 2,687 · −0.49288 / 0.49442 / −0.55225 (2049-02-12) |
| GEM · G | 399 · −0.27077 / 0.27077 / −0.27086 (2101-01-01) | 399 · −6.8082 / 6.8082 / −6.8147 (2111-06-23) | 5,334 · −0.49333 / 0.49488 / −0.55209 (2252-08-02) |
| GEM · H | 501 · −0.27058 / 0.27058 / −0.27069 (2500-01-04) | 500 · −6.7995 / 6.7995 / −6.8068 (2504-06-28) | 6,684 · −0.49296 / 0.49451 / −0.55177 (2597-05-11) |
| CNC · A | 1,001 · −0.25428 / 0.25428 / −0.25499 (−2001-12-03) | 1,000 · −6.394 / 6.394 / −6.4134 (−1987-05-26) | 13,369 · −0.4632 / 0.46465 / −0.51995 (−1925-10-02) |
| CNC · B | 1,000 · −0.25287 / 0.25287 / −0.25356 (−1000-12-09) | 1,000 · −6.3599 / 6.3599 / −6.3793 (−0997-06-10) | 13,368 · −0.46062 / 0.46207 / −0.51663 (−0996-10-27) |
| CNC · C | 1,000 · −0.25151 / 0.25151 / −0.25218 (0000-12-16) | 1,000 · −6.3258 / 6.3258 / −6.3451 (0001-06-23) | 13,369 · −0.45815 / 0.45959 / −0.51382 (0066-10-25) |
| CNC · D | 600 · −0.25114 / 0.25114 / −0.2519 (1599-12-29) | 600 · −6.3159 / 6.3159 / −6.337 (1593-07-15) | 8,020 · −0.45753 / 0.45898 / −0.51352 (1554-02-23) |
| CNC · E | 300 · −0.25232 / 0.25232 / −0.25273 (1899-12-31) | 300 · −6.3449 / 6.3449 / −6.3573 (1899-07-19) | 4,011 · −0.45953 / 0.46096 / −0.51509 (1898-12-02) |
| CNC · F | 200 · −0.253 / 0.253 / −0.25327 (2100-01-01) | 201 · −6.3617 / 6.3617 / −6.3708 (2100-07-22) | 2,687 · −0.46031 / 0.46176 / −0.51605 (2085-03-07) |
| CNC · G | 399 · −0.2538 / 0.2538 / −0.25433 (2499-01-04) | 399 · −6.3813 / 6.3813 / −6.3963 (2493-07-26) | 5,334 · −0.4624 / 0.46385 / −0.51837 (2474-09-07) |
| CNC · H | 501 · −0.25498 / 0.25498 / −0.25561 (3000-01-08) | 500 · −6.4096 / 6.4096 / −6.4275 (2995-08-03) | 6,684 · −0.46464 / 0.46609 / −0.52047 (2996-06-11) |
| LEO · A | 1,001 · −0.47855 / 0.47855 / −0.48104 (−1001-12-09) | 1,000 · −11.944 / 11.944 / −12.016 (−1007-06-29) | 13,369 · −0.8717 / 0.87444 / −0.97948 (−1154-08-12) |
| LEO · B | 1,000 · −0.48339 / 0.48339 / −0.48566 (−0001-12-17) | 1,000 · −12.075 / 12.076 / −12.141 (−0001-07-14) | 13,368 · −0.88055 / 0.88333 / −0.98944 (−0065-03-02) |
| LEO · C | 1,000 · −0.48778 / 0.48778 / −0.48982 (0999-12-24) | 1,000 · −12.194 / 12.194 / −12.253 (0997-07-27) | 13,368 · −0.88852 / 0.89131 / −0.99737 (0854-12-15) |
| LEO · D | 600 · −0.49088 / 0.49089 / −0.49159 (1464-12-27) | 600 · −12.278 / 12.278 / −12.302 (1466-08-03) | 8,021 · −0.89422 / 0.89705 / −1.0019 (1571-12-15) |
| LEO · E | 300 · −0.49111 / 0.49111 / −0.49136 (1600-12-28) | 300 · −12.286 / 12.286 / −12.296 (1618-08-05) | 4,011 · −0.89433 / 0.89711 / −1.0012 (1758-03-20) |
| LEO · F | 200 · −0.49069 / 0.49069 / −0.49086 (1900-12-31) | 201 · −12.277 / 12.277 / −12.286 (1900-08-09) | 2,687 · −0.89292 / 0.89573 / −1.0006 (1952-06-26) |
| LEO · G | 399 · −0.49021 / 0.49021 / −0.49053 (2101-01-01) | 399 · −12.266 / 12.266 / −12.278 (2106-08-12) | 5,334 · −0.89303 / 0.89584 / −1.0001 (2138-09-29) |
| LEO · H | 501 · −0.48952 / 0.48952 / −0.4899 (2500-01-04) | 500 · −12.251 / 12.251 / −12.265 (2505-08-17) | 6,684 · −0.89216 / 0.89495 / −0.99872 (2509-12-31) |
| VIR · A | 1,001 · −0.63786 / 0.63786 / −0.63833 (−1001-12-09) | 1,000 · −15.603 / 15.603 / −15.635 (−1005-08-06) | 13,369 · −1.1618 / 1.1655 / −1.302 (−1109-09-23) |
| VIR · B | 1,000 · −0.63863 / 0.63863 / −0.63886 (−0001-12-17) | 1,000 · −15.65 / 15.65 / −15.676 (−0045-08-20) | 13,368 · −1.1633 / 1.1669 / −1.3028 (−0012-07-04) |
| VIR · C | 1,000 · −0.63895 / 0.63895 / −0.63897 (0713-12-23) | 1,000 · −15.685 / 15.685 / −15.706 (0999-09-02) | 13,368 · −1.1638 / 1.1675 / −1.3033 (0537-10-17) |
| VIR · D | 600 · −0.63889 / 0.63889 / −0.63896 (1000-12-24) | 600 · −15.705 / 15.705 / −15.717 (1593-09-11) | 8,021 · −1.1635 / 1.1672 / −1.3027 (1086-01-13) |
| VIR · E | 300 · −0.63875 / 0.63875 / −0.63881 (1600-12-28) | 300 · −15.712 / 15.712 / −15.721 (1894-09-15) | 4,011 · −1.1631 / 1.1668 / −1.3027 (1820-08-11) |
| VIR · F | 200 · −0.63863 / 0.63863 / −0.63868 (1900-12-31) | 201 · −15.716 / 15.716 / −15.723 (2054-09-17) | 2,687 · −1.1628 / 1.1664 / −1.3026 (1997-08-06) |
| VIR · G | 399 · −0.63844 / 0.63844 / −0.63857 (2101-01-01) | 399 · −15.718 / 15.718 / −15.726 (2412-09-22) | 5,334 · −1.1628 / 1.1665 / −1.3023 (2192-11-01) |
| VIR · H | 501 · −0.63811 / 0.63811 / −0.63831 (2500-01-04) | 500 · −15.72 / 15.72 / −15.728 (2759-09-27) | 6,684 · −1.163 / 1.1667 / −1.3012 (2732-02-07) |
| LIB · A | 1,001 · −0.46506 / 0.46506 / −0.4653 (−2001-12-03) | 1,000 · −11.083 / 11.083 / −11.092 (−1001-09-19) | 13,370 · −0.84706 / 0.84974 / −0.94914 (−1577-11-02) |
| LIB · B | 1,000 · −0.46458 / 0.46458 / −0.46482 (−1000-12-09) | 1,000 · −11.093 / 11.093 / −11.103 (−0014-10-03) | 13,368 · −0.84615 / 0.8488 / −0.94766 (−0869-11-11) |
| LIB · C | 1,000 · −0.46409 / 0.46409 / −0.46433 (0000-12-16) | 1,000 · −11.104 / 11.104 / −11.115 (0995-10-17) | 13,368 · −0.84529 / 0.84796 / −0.94746 (0051-08-26) |
| LIB · D | 600 · −0.46371 / 0.46371 / −0.46385 (1000-12-24) | 600 · −11.114 / 11.114 / −11.122 (1597-10-25) | 8,021 · −0.84433 / 0.84697 / −0.94583 (1166-09-07) |
| LIB · E | 300 · −0.4635 / 0.4635 / −0.46357 (1600-12-28) | 300 · −11.119 / 11.119 / −11.125 (1879-10-29) | 4,011 · −0.844 / 0.84665 / −0.94575 (1697-09-18) |
| LIB · F | 200 · −0.46338 / 0.46338 / −0.46343 (1900-12-31) | 201 · −11.122 / 11.122 / −11.127 (2085-10-31) | 2,687 · −0.84447 / 0.84715 / −0.94534 (2069-12-10) |
| LIB · G | 399 · −0.46324 / 0.46324 / −0.46334 (2101-01-01) | 399 · −11.126 / 11.126 / −11.132 (2484-11-06) | 5,334 · −0.84361 / 0.84626 / −0.94468 (2247-01-02) |
| LIB · H | 501 · −0.46304 / 0.46304 / −0.46315 (2500-01-04) | 500 · −11.131 / 11.131 / −11.139 (2999-11-14) | 6,684 · −0.84371 / 0.84636 / −0.94393 (2600-12-23) |
| SCO · A | 1,001 · −0.52953 / 0.52954 / −0.53655 (−1001-12-09) | 1,000 · −12.505 / 12.506 / −12.685 (−1003-10-10) | 13,370 · −0.96446 / 0.96753 / −1.0937 (−1019-11-18) |
| SCO · B | 1,000 · −0.54396 / 0.54397 / −0.55152 (−0001-12-17) | 1,000 · −12.865 / 12.865 / −13.058 (−0002-10-25) | 13,368 · −0.9907 / 0.99385 / −1.123 (−0081-12-05) |
| SCO · C | 1,000 · −0.54806 / 0.54806 / −0.55217 (0041-12-17) | 1,000 · −12.982 / 12.982 / −13.076 (0041-10-25) | 13,368 · −0.99819 / 1.0013 / −1.1257 (0087-12-08) |
| SCO · D | 600 · −0.54027 / 0.54027 / −0.54335 (1000-12-24) | 600 · −12.814 / 12.814 / −12.886 (1001-11-09) | 8,021 · −0.98372 / 0.98683 / −1.1072 (1016-10-12) |
| SCO · E | 300 · −0.53554 / 0.53554 / −0.53708 (1600-12-28) | 300 · −12.712 / 12.712 / −12.749 (1600-11-17) | 4,011 · −0.97524 / 0.97828 / −1.0929 (1733-10-11) |
| SCO · F | 200 · −0.5358 / 0.5358 / −0.53667 (2100-01-01) | 201 · −12.723 / 12.723 / −12.75 (2094-11-24) | 2,687 · −0.97675 / 0.97983 / −1.0949 (2097-01-09) |
| SCO · G | 399 · −0.53844 / 0.53844 / −0.5402 (2499-01-04) | 399 · −12.792 / 12.792 / −12.843 (2495-11-30) | 5,334 · −0.98053 / 0.98364 / −1.1006 (2460-01-19) |
| SCO · H | 501 · −0.54243 / 0.54243 / −0.54466 (3000-01-08) | 500 · −12.897 / 12.897 / −12.96 (2997-12-07) | 6,684 · −0.98813 / 0.99122 / −1.1087 (2999-04-25) |
| OPH · A | 1,001 · −0.58686 / 0.58687 / −0.59438 (−1001-12-09) | 1,000 · −13.825 / 13.826 / −14.018 (−1001-10-19) | 13,370 · −1.0689 / 1.0723 / −1.2119 (−1010-12-07) |
| OPH · B | 1,000 · −0.59951 / 0.59951 / −0.60408 (−0377-12-14) | 1,000 · −14.144 / 14.144 / −14.258 (−0380-10-27) | 13,368 · −1.0919 / 1.0953 / −1.2307 (−0426-12-06) |
| OPH · C | 1,000 · −0.58478 / 0.58481 / −0.59586 (0000-12-16) | 1,000 · −13.818 / 13.819 / −14.072 (0000-11-01) | 13,368 · −1.0651 / 1.0685 / −1.2118 (0087-09-17) |
| OPH · D | 600 · −0.56681 / 0.56682 / −0.57358 (1000-12-24) | 600 · −13.411 / 13.411 / −13.568 (1003-11-16) | 8,021 · −1.0321 / 1.0353 / −1.1688 (1025-10-04) |
| OPH · E | 300 · −0.55658 / 0.55658 / −0.55999 (1600-12-28) | 300 · −13.179 / 13.179 / −13.261 (1600-11-24) | 4,011 · −1.0136 / 1.0168 / −1.1385 (1601-07-11) |
| OPH · F | 200 · −0.55086 / 0.55086 / −0.55314 (1900-12-31) | 201 · −13.05 / 13.05 / −13.104 (1901-11-29) | 2,687 · −1.0043 / 1.0074 / −1.1274 (1919-10-26) |
| OPH · G | 399 · −0.54481 / 0.54481 / −0.54856 (2101-01-01) | 399 · −12.913 / 12.913 / −13.001 (2104-12-01) | 5,334 · −0.99211 / 0.99525 / −1.1184 (2106-01-29) |
| OPH · H | 501 · −0.54145 / 0.54145 / −0.5428 (2500-01-04) | 500 · −12.844 / 12.844 / −12.876 (2500-12-06) | 6,684 · −0.98627 / 0.98935 / −1.1062 (2503-10-25) |
| SGR · A | 1,001 · −0.46203 / 0.46204 / −0.46621 (−2001-12-03) | 1,000 · −10.853 / 10.853 / −10.95 (−1998-10-23) | 13,370 · −0.8415 / 0.84415 / −0.94928 (−1886-09-07) |
| SGR · B | 1,000 · −0.45354 / 0.45355 / −0.4578 (−1000-12-09) | 1,000 · −10.663 / 10.663 / −10.762 (−1000-11-06) | 13,368 · −0.82604 / 0.82866 / −0.93283 (−0983-12-11) |
| SGR · C | 1,000 · −0.44499 / 0.445 / −0.44926 (0000-12-16) | 1,000 · −10.473 / 10.473 / −10.571 (0006-11-20) | 13,368 · −0.81046 / 0.81301 / −0.91445 (0114-10-18) |
| SGR · D | 600 · −0.43817 / 0.43818 / −0.44072 (1000-12-24) | 600 · −10.323 / 10.323 / −10.381 (1004-12-04) | 8,021 · −0.79786 / 0.80038 / −0.89801 (1052-11-03) |
| SGR · E | 300 · −0.43435 / 0.43436 / −0.43562 (1600-12-28) | 300 · −10.238 / 10.238 / −10.269 (1601-12-12) | 4,011 · −0.79111 / 0.79359 / −0.88901 (1602-01-19) |
| SGR · F | 200 · −0.43224 / 0.43224 / −0.43308 (1900-12-31) | 201 · −10.192 / 10.192 / −10.214 (1902-12-17) | 2,687 · −0.78809 / 0.79055 / −0.88275 (1956-02-07) |
| SGR · G | 399 · −0.42972 / 0.42972 / −0.4314 (2101-01-01) | 399 · −10.137 / 10.137 / −10.177 (2105-12-19) | 5,333 · −0.78255 / 0.78502 / −0.87948 (2133-02-01) |
| SGR · H | 501 · −0.42596 / 0.42596 / −0.42805 (2500-01-04) | 500 · −10.054 / 10.054 / −10.103 (2501-12-25) | 6,685 · −0.77576 / 0.77819 / −0.87188 (2504-05-04) |
| CAP · A | 1,001 · −0.43341 / 0.43504 / −0.47182 (−1442-12-06) | 1,000 · −10.221 / 10.259 / −11.129 (−1442-12-02) | 13,370 · −0.78938 / 0.79483 / −0.96051 (−1442-07-30) |
| CAP · B | 1,000 · −0.46069 / 0.4607 / −0.46653 (−1000-12-09) | 1,000 · −10.861 / 10.861 / −11.003 (−1000-12-09) | 13,368 · −0.83906 / 0.84172 / −0.94906 (−0903-11-03) |
| CAP · C | 1,000 · −0.44935 / 0.44936 / −0.45492 (0000-12-16) | 999 · −10.593 / 10.593 / −10.727 (0006-12-23) | 13,368 · −0.81842 / 0.82101 / −0.92821 (0001-02-06) |
| CAP · D | 600 · −0.4407 / 0.44071 / −0.44388 (1000-12-24) | 600 · −10.39 / 10.39 / −10.468 (1002-01-06) | 8,021 · −0.80257 / 0.80509 / −0.90381 (1097-11-17) |
| CAP · E | 300 · −0.43602 / 0.43602 / −0.43756 (1600-12-28) | 300 · −10.281 / 10.281 / −10.319 (1604-01-14) | 4,010 · −0.79436 / 0.79689 / −0.89224 (1628-11-30) |
| CAP · F | 200 · −0.43349 / 0.43349 / −0.43449 (1900-12-31) | 201 · −10.222 / 10.222 / −10.248 (1900-01-18) | 2,687 · −0.79033 / 0.79278 / −0.88388 (2001-02-20) |
| CAP · G | 399 · −0.43051 / 0.43051 / −0.43248 (2101-01-01) | 399 · −10.152 / 10.152 / −10.201 (2106-01-21) | 5,334 · −0.78397 / 0.78642 / −0.87998 (2178-03-14) |
| CAP · H | 501 · −0.42616 / 0.42616 / −0.42855 (2500-01-04) | 500 · −10.051 / 10.051 / −10.11 (2502-01-27) | 6,685 · −0.77589 / 0.77834 / −0.87266 (2566-12-16) |
| AQR · A | 1,001 · −0.62492 / 0.62492 / −0.62814 (−1001-12-09) | 1,000 · −14.904 / 14.904 / −14.977 (−1007-01-04) | 13,369 · −1.1382 / 1.1418 / −1.28 (−1044-11-30) |
| AQR · B | 1,000 · −0.63112 / 0.63112 / −0.63395 (−0001-12-17) | 1,000 · −15.035 / 15.035 / −15.1 (−0001-01-19) | 13,369 · −1.1495 / 1.1531 / −1.2917 (−0140-03-05) |
| AQR · C | 1,000 · −0.63654 / 0.63654 / −0.63899 (0999-12-24) | 1,000 · −15.149 / 15.149 / −15.207 (0997-02-01) | 13,368 · −1.1594 / 1.163 / −1.3037 (0956-12-14) |
| AQR · D | 600 · −0.64034 / 0.64034 / −0.64164 (1599-12-29) | 600 · −15.229 / 15.229 / −15.263 (1599-02-11) | 8,021 · −1.1663 / 1.17 / −1.3083 (1506-03-30) |
| AQR · E | 300 · −0.64226 / 0.64226 / −0.64286 (1899-12-31) | 300 · −15.27 / 15.27 / −15.287 (1897-02-14) | 4,010 · −1.1701 / 1.1738 / −1.3105 (1860-03-19) |
| AQR · F | 200 · −0.64325 / 0.64325 / −0.64363 (2100-01-01) | 201 · −15.291 / 15.291 / −15.304 (2098-02-17) | 2,687 · −1.1726 / 1.1762 / −1.3111 (2071-12-26) |
| AQR · G | 399 · −0.64437 / 0.64437 / −0.64508 (2499-01-04) | 399 · −15.314 / 15.314 / −15.335 (2499-02-22) | 5,334 · −1.1736 / 1.1772 / −1.3153 (2435-01-04) |
| AQR · H | 501 · −0.64592 / 0.64592 / −0.64672 (3000-01-08) | 500 · −15.347 / 15.347 / −15.37 (2990-03-01) | 6,685 · −1.1758 / 1.1795 / −1.3197 (2966-01-16) |
| PSC · A | 1,001 · −0.41325 / 0.41325 / −0.41422 (−1001-12-09) | 1,000 · −9.9955 / 9.9955 / −10.013 (−1023-01-28) | 13,369 · −0.75271 / 0.75508 / −0.84459 (−1008-12-22) |
| PSC · B | 1,000 · −0.41523 / 0.41523 / −0.41625 (−0001-12-17) | 1,000 · −10.025 / 10.025 / −10.045 (−0014-02-12) | 13,369 · −0.75631 / 0.75868 / −0.84829 (−0123-12-25) |
| PSC · C | 1,000 · −0.41731 / 0.41731 / −0.41837 (0999-12-24) | 1,000 · −10.058 / 10.058 / −10.079 (0981-02-25) | 13,368 · −0.76008 / 0.76247 / −0.85366 (0993-01-05) |
| PSC · D | 600 · −0.41902 / 0.41902 / −0.41967 (1599-12-29) | 600 · −10.087 / 10.087 / −10.102 (1586-03-06) | 8,021 · −0.76336 / 0.76576 / −0.85555 (1524-01-20) |
| PSC · E | 300 · −0.42 / 0.42001 / −0.42033 (1899-12-31) | 300 · −10.104 / 10.104 / −10.113 (1895-03-11) | 4,010 · −0.7652 / 0.76758 / −0.8565 (1887-04-19) |
| PSC · F | 200 · −0.42056 / 0.42056 / −0.42078 (2100-01-01) | 201 · −10.113 / 10.113 / −10.121 (2085-03-12) | 2,687 · −0.76639 / 0.76882 / −0.85738 (2099-10-25) |
| PSC · G | 399 · −0.42122 / 0.42122 / −0.42166 (2499-01-04) | 399 · −10.125 / 10.125 / −10.136 (2489-03-18) | 5,334 · −0.76726 / 0.76968 / −0.86002 (2462-02-03) |
| PSC · H | 501 · −0.42223 / 0.42223 / −0.42279 (3000-01-08) | 500 · −10.143 / 10.143 / −10.157 (2985-03-25) | 6,685 · −0.76854 / 0.77094 / −0.86214 (2993-02-16) |

</details>

### SOFA date rotation and FK4, same body trajectory

The largest ancient changes occur at Scorpius, where declination changes slowly with longitude. The largest solar change is **+812.05 s** on −2000-09-26. The largest lunar change is **+69.43 s** on −2001-12-05, in the small extension down to the actual API limit. By 1900–2100 the fixed FK4 term accounts for nearly all the frame difference.

| Series · era | Start (″) | Sun (s) | Moon (s) |
| --- | --- | --- | --- |
| All · A | 13,013 · 1.4329 / 5.4834 / 34.46 (−2001-12-03) | 13,000 · 34.012 / 129.79 / 812.05 (−2000-09-26) | 173,802 · 2.6093 / 10.014 / 69.432 (−2001-12-05) |
| All · B | 13,000 · 0.1827 / 0.72751 / 5.2375 (−1000-12-09) | 13,000 · 4.4957 / 17.341 / 123.86 (−1000-10-11) | 173,787 · 0.33313 / 1.3303 / 10.485 (−0993-09-10) |
| All · C | 13,000 · −0.0040997 / 0.30925 / −0.6658 (0999-12-24) | 12,999 · 0.077254 / 7.5305 / −15.787 (0998-11-08) | 173,787 · −0.0073906 / 0.56499 / −1.3559 (0999-03-14) |
| All · D | 7,800 · −0.015352 / 0.33379 / −0.67531 (1599-12-29) | 7,800 · −0.19232 / 8.1077 / −16.031 (1595-11-17) | 104,272 · −0.02786 / 0.60986 / −1.3777 (1565-12-28) |
| All · E | 3,900 · −0.01569 / 0.3346 / −0.67702 (1899-12-31) | 3,900 · −0.20226 / 8.1275 / −16.079 (1896-11-21) | 52,137 · −0.028581 / 0.61134 / −1.3795 (1733-10-11) |
| All · F | 2,600 · −0.015806 / 0.33486 / −0.67813 (2100-01-01) | 2,613 · −0.20618 / 8.134 / −16.111 (2094-11-24) | 34,931 · −0.029241 / 0.6119 / −1.3835 (2097-01-09) |
| All · G | 5,187 · −0.015942 / 0.33517 / −0.68025 (2499-01-04) | 5,187 · −0.21086 / 8.1417 / −16.173 (2495-11-30) | 69,341 · −0.028942 / 0.6124 / −1.3865 (2460-01-19) |
| All · H | 6,513 · −0.016056 / 0.33533 / −0.68104 (2773-01-06) | 6,500 · −0.2159 / 8.1461 / −16.2 (2818-12-05) | 86,897 · −0.029143 / 0.61271 / −1.3886 (2848-10-22) |
| All | 65,013 · 0.31623 / 2.4876 / 34.46 (−2001-12-03) | 64,999 · 7.6353 / 58.881 / 812.05 (−2000-09-26) | 868,954 · 0.57559 / 4.5412 / 69.432 (−2001-12-05) |

<details>
<summary>SOFA date rotation and FK4, each boundary and both searches by era</summary>

| Series · era | Start (″) | Sun (s) | Moon (s) |
| --- | --- | --- | --- |
| ARI · A | 1,001 · −1.2549 / 1.4218 / −2.6669 (−2001-12-03) | 1,000 · −31.066 / 35.198 / −66.052 (−2000-02-23) | 13,369 · −2.2857 / 2.5978 / −5.3851 (−1997-04-02) |
| ARI · B | 1,000 · −0.017531 / 0.14073 / −0.33763 (−1000-12-09) | 1,000 · −0.44398 / 3.4821 / −8.3641 (−1000-03-08) | 13,369 · −0.03246 / 0.25761 / −0.68318 (−0998-07-24) |
| ARI · C | 1,000 · 0.18808 / 0.18852 / 0.20076 (0999-12-24) | 1,000 · 4.633 / 4.6438 / 4.9427 (0994-04-04) | 13,368 · 0.34253 / 0.3444 / 0.40787 (0879-05-24) |
| ARI · D | 600 · 0.20128 / 0.20128 / 0.20141 (1518-12-29) | 600 · 4.951 / 4.951 / 4.9554 (1379-04-10) | 8,021 · 0.36673 / 0.36789 / 0.41058 (1410-05-10) |
| ARI · E | 300 · 0.2014 / 0.2014 / 0.20141 (1600-12-28) | 300 · 4.9494 / 4.9494 / 4.9532 (1615-04-13) | 4,010 · 0.36692 / 0.36807 / 0.41061 (1790-12-16) |
| ARI · F | 200 · 0.20137 / 0.20137 / 0.20138 (1900-12-31) | 201 · 4.9463 / 4.9463 / 4.9492 (1905-04-18) | 2,687 · 0.36671 / 0.36786 / 0.41065 (1967-12-12) |
| ARI · G | 399 · 0.20135 / 0.20135 / 0.20137 (2101-01-01) | 399 · 4.9426 / 4.9426 / 4.9469 (2103-04-20) | 5,334 · 0.36681 / 0.36797 / 0.41057 (2339-03-14) |
| ARI · H | 501 · 0.20114 / 0.20114 / 0.20132 (2500-01-04) | 500 · 4.933 / 4.933 / 4.942 (2518-04-26) | 6,685 · 0.36619 / 0.36734 / 0.41066 (2516-03-09) |
| TAU · A | 1,001 · −0.66441 / 0.81263 / −1.6688 (−2001-12-03) | 1,000 · −16.647 / 20.357 / −41.816 (−2000-03-19) | 13,369 · −1.2101 / 1.4844 / −3.3775 (−1997-11-08) |
| TAU · B | 1,000 · 0.17092 / 0.19237 / 0.27738 (−0001-12-17) | 1,000 · 4.266 / 4.8034 / 6.9282 (−0001-04-17) | 13,368 · 0.31102 / 0.35128 / 0.56479 (−0006-12-01) |
| TAU · C | 1,000 · 0.29734 / 0.29743 / 0.30456 (0999-12-24) | 1,000 · 7.4181 / 7.4203 / 7.5944 (0997-04-29) | 13,369 · 0.54159 / 0.54346 / 0.62045 (0906-05-28) |
| TAU · D | 600 · 0.30487 / 0.30487 / 0.30498 (1599-12-29) | 600 · 7.5947 / 7.5947 / 7.5993 (1260-05-03) | 8,021 · 0.55548 / 0.55722 / 0.62189 (1463-12-30) |
| TAU · E | 300 · 0.30499 / 0.30499 / 0.30501 (1899-12-31) | 300 · 7.5911 / 7.5911 / 7.5962 (1618-05-09) | 4,010 · 0.55568 / 0.55744 / 0.62192 (1827-01-08) |
| TAU · F | 200 · 0.30502 / 0.30502 / 0.30503 (2100-01-01) | 201 · 7.588 / 7.588 / 7.5923 (1900-05-13) | 2,687 · 0.55518 / 0.55692 / 0.62203 (2004-01-03) |
| TAU · G | 399 · 0.30505 / 0.30505 / 0.30507 (2499-01-04) | 399 · 7.5843 / 7.5843 / 7.5898 (2109-05-15) | 5,334 · 0.55577 / 0.55751 / 0.62199 (2366-04-14) |
| TAU · H | 501 · 0.30504 / 0.30504 / 0.30508 (2603-01-06) | 500 · 7.577 / 7.577 / 7.585 (2502-05-21) | 6,684 · 0.5555 / 0.55726 / 0.62219 (2738-07-05) |
| GEM · A | 1,001 · 0.51662 / 0.5212 / 0.66795 (−2001-12-03) | 1,000 · 13.039 / 13.155 / 16.863 (−2000-04-27) | 13,369 · 0.94103 / 0.95235 / 1.3554 (−1996-03-27) |
| GEM · B | 1,000 · 0.39979 / 0.39994 / 0.42622 (−1000-12-09) | 1,000 · 10.083 / 10.087 / 10.758 (−1000-05-11) | 13,368 · 0.72827 / 0.73083 / 0.86375 (−0996-03-21) |
| GEM · C | 1,000 · 0.38473 / 0.38473 / 0.38677 (0000-12-16) | 1,000 · 9.6936 / 9.6936 / 9.7536 (0001-05-24) | 13,369 · 0.70084 / 0.70305 / 0.78817 (0030-10-03) |
| GEM · D | 600 · 0.3842 / 0.3842 / 0.38429 (1599-12-29) | 600 · 9.6718 / 9.6718 / 9.6773 (1007-06-08) | 8,021 · 0.7 / 0.70219 / 0.78385 (1518-02-01) |
| GEM · E | 300 · 0.38434 / 0.38434 / 0.38439 (1899-12-31) | 300 · 9.6703 / 9.6703 / 9.6752 (1685-06-16) | 4,010 · 0.70013 / 0.70235 / 0.78386 (1695-01-26) |
| GEM · F | 200 · 0.38443 / 0.38443 / 0.38446 (2100-01-01) | 201 · 9.6695 / 9.6695 / 9.6739 (1948-06-20) | 2,687 · 0.69942 / 0.70161 / 0.78378 (2049-02-12) |
| GEM · G | 399 · 0.38453 / 0.38453 / 0.3846 (2499-01-04) | 399 · 9.6685 / 9.6685 / 9.6736 (2127-06-23) | 5,334 · 0.70058 / 0.70277 / 0.78413 (2420-05-16) |
| GEM · H | 501 · 0.38468 / 0.38468 / 0.38477 (3000-01-08) | 500 · 9.6667 / 9.6667 / 9.6719 (2542-06-29) | 6,684 · 0.70083 / 0.70303 / 0.78465 (2977-11-21) |
| CNC · A | 1,001 · 0.75804 / 0.79155 / 1.2785 (−2001-12-03) | 1,000 · 19.058 / 19.899 / 32.131 (−2000-05-26) | 13,369 · 1.3805 / 1.4458 / 2.5732 (−1996-10-06) |
| CNC · B | 1,000 · 0.41325 / 0.41396 / 0.47528 (−1000-12-09) | 1,000 · 10.395 / 10.413 / 11.96 (−1000-06-09) | 13,368 · 0.75283 / 0.75648 / 0.96646 (−0996-10-27) |
| CNC · C | 1,000 · 0.38669 / 0.38669 / 0.38818 (0000-12-16) | 1,000 · 9.726 / 9.726 / 9.7671 (0001-06-23) | 13,369 · 0.70439 / 0.70661 / 0.78997 (0066-10-25) |
| CNC · D | 600 · 0.38678 / 0.38678 / 0.38686 (1599-12-29) | 600 · 9.7274 / 9.7274 / 9.733 (1525-07-14) | 8,020 · 0.70466 / 0.70688 / 0.78905 (1554-02-23) |
| CNC · E | 300 · 0.38689 / 0.38689 / 0.38693 (1899-12-31) | 300 · 9.7292 / 9.7292 / 9.7341 (1856-07-18) | 4,011 · 0.70462 / 0.70682 / 0.78878 (1731-02-18) |
| CNC · F | 200 · 0.38695 / 0.38695 / 0.38697 (2100-01-01) | 201 · 9.7298 / 9.7298 / 9.7343 (2043-07-21) | 2,687 · 0.704 / 0.70622 / 0.78868 (1934-09-04) |
| CNC · G | 399 · 0.387 / 0.387 / 0.38704 (2499-01-04) | 399 · 9.7303 / 9.7303 / 9.7349 (2458-07-26) | 5,334 · 0.70506 / 0.70728 / 0.78911 (2279-06-13) |
| CNC · H | 501 · 0.38703 / 0.38703 / 0.38706 (2680-01-06) | 500 · 9.7291 / 9.7291 / 9.735 (2580-07-28) | 6,684 · 0.70526 / 0.70747 / 0.78932 (2836-12-18) |
| LEO · A | 1,001 · 0.38764 / 0.39949 / 0.64226 (−2001-12-03) | 1,000 · 9.6719 / 9.966 / 16.013 (−2000-06-16) | 13,369 · 0.70585 / 0.72955 / 1.2882 (−1995-05-14) |
| LEO · B | 1,000 · 0.31955 / 0.31983 / 0.34172 (−0001-12-17) | 1,000 · 7.9821 / 7.9893 / 8.5425 (−0001-07-14) | 13,368 · 0.58205 / 0.58441 / 0.69357 (−0039-08-24) |
| LEO · C | 1,000 · 0.351 / 0.35102 / 0.35511 (0999-12-24) | 1,000 · 8.7746 / 8.7751 / 8.8833 (0997-07-27) | 13,368 · 0.63934 / 0.64139 / 0.72314 (0854-12-15) |
| LEO · D | 600 · 0.35536 / 0.35536 / 0.35544 (1599-12-29) | 600 · 8.8879 / 8.8879 / 8.8952 (1561-08-04) | 8,021 · 0.64733 / 0.64938 / 0.72478 (1208-12-06) |
| LEO · E | 300 · 0.35544 / 0.35544 / 0.35544 (1678-12-29) | 300 · 8.8919 / 8.8919 / 8.8966 (1892-08-08) | 4,011 · 0.64725 / 0.64927 / 0.72465 (1758-03-20) |
| LEO · F | 200 · 0.35543 / 0.35543 / 0.35544 (1900-12-31) | 201 · 8.8928 / 8.8928 / 8.8971 (2079-08-11) | 2,687 · 0.64677 / 0.64881 / 0.72469 (1952-06-26) |
| LEO · G | 399 · 0.35543 / 0.35543 / 0.35543 (2101-01-01) | 399 · 8.8937 / 8.8937 / 8.898 (2494-08-16) | 5,334 · 0.64747 / 0.64951 / 0.72476 (2138-09-29) |
| LEO · H | 501 · 0.35527 / 0.35527 / 0.35542 (2500-01-04) | 500 · 8.891 / 8.891 / 8.8981 (2521-08-17) | 6,684 · 0.64748 / 0.6495 / 0.72469 (2686-12-26) |
| VIR · A | 1,001 · −0.84467 / 0.94742 / −1.7079 (−2001-12-03) | 1,000 · −20.648 / 23.152 / −41.717 (−2000-07-23) | 13,369 · −1.5377 / 1.7295 / −3.4473 (−1994-06-03) |
| VIR · B | 1,000 · 0.029732 / 0.11827 / −0.22531 (−1000-12-09) | 1,000 · 0.72671 / 2.8992 / −5.5246 (−1000-08-06) | 13,368 · 0.05394 / 0.21613 / −0.44755 (−0995-12-16) |
| VIR · C | 1,000 · 0.20754 / 0.20792 / 0.22011 (0999-12-24) | 1,000 · 5.0946 / 5.104 / 5.4103 (0999-09-02) | 13,368 · 0.37799 / 0.37989 / 0.44765 (0918-04-01) |
| VIR · D | 600 · 0.22065 / 0.22065 / 0.22078 (1461-12-28) | 600 · 5.4237 / 5.4237 / 5.4317 (1593-09-11) | 8,021 · 0.40183 / 0.40309 / 0.45008 (1466-07-25) |
| VIR · E | 300 · 0.22074 / 0.22074 / 0.22077 (1600-12-28) | 300 · 5.4299 / 5.4299 / 5.4327 (1894-09-15) | 4,011 · 0.40194 / 0.40322 / 0.45019 (1820-08-11) |
| VIR · F | 200 · 0.22068 / 0.22068 / 0.2207 (1900-12-31) | 201 · 5.4307 / 5.4307 / 5.4332 (2035-09-17) | 2,687 · 0.40181 / 0.40307 / 0.45014 (1997-08-06) |
| VIR · G | 399 · 0.22062 / 0.22062 / 0.22066 (2101-01-01) | 399 · 5.4315 / 5.4315 / 5.4342 (2412-09-22) | 5,334 · 0.40181 / 0.40307 / 0.45 (2192-11-01) |
| VIR · H | 501 · 0.22028 / 0.22028 / 0.22056 (2500-01-04) | 500 · 5.4268 / 5.4268 / 5.4341 (2553-09-24) | 6,684 · 0.40149 / 0.40276 / 0.44956 (2546-11-19) |
| LIB · A | 1,001 · −1.3909 / 1.5261 / −2.7258 (−2001-12-03) | 1,000 · −33.118 / 36.324 / −64.807 (−2000-09-05) | 13,370 · −2.5325 / 2.7865 / −5.486 (−1993-07-22) |
| LIB · B | 1,000 · −0.24496 / 0.27554 / −0.53562 (−1000-12-09) | 1,000 · −5.8497 / 6.5786 / −12.779 (−1000-09-19) | 13,368 · −0.4464 / 0.50358 / −1.0759 (−0993-11-02) |
| LIB · C | 1,000 · −0.060956 / 0.061999 / −0.091001 (0000-12-16) | 1,000 · −1.4585 / 1.4834 / −2.1763 (0000-10-03) | 13,368 · −0.11105 / 0.1133 / −0.18308 (0007-11-22) |
| LIB · D | 600 · −0.04934 / 0.049341 / −0.049838 (1000-12-24) | 600 · −1.1825 / 1.1825 / −1.194 (1000-10-17) | 8,021 · −0.089842 / 0.090124 / −0.10146 (1007-12-13) |
| LIB · E | 300 · −0.049142 / 0.049142 / −0.049164 (1600-12-28) | 300 · −1.1789 / 1.1789 / −1.1795 (1608-10-25) | 4,011 · −0.089486 / 0.089767 / −0.10028 (1697-09-18) |
| LIB · F | 200 · −0.049108 / 0.049108 / −0.049122 (1900-12-31) | 201 · −1.1787 / 1.1787 / −1.1793 (1974-10-31) | 2,687 · −0.089497 / 0.089781 / −0.10017 (2069-12-10) |
| LIB · G | 399 · −0.049067 / 0.049067 / −0.049094 (2101-01-01) | 399 · −1.1784 / 1.1784 / −1.179 (2115-11-02) | 5,334 · −0.089357 / 0.089639 / −0.10007 (2237-09-23) |
| LIB · H | 501 · −0.049136 / 0.049136 / −0.049433 (3000-01-08) | 500 · −1.1812 / 1.1812 / −1.1894 (2999-11-14) | 6,684 · −0.089534 / 0.089815 / −0.10077 (2998-10-14) |
| SCO · A | 1,001 · 16.452 / 18.455 / 34.46 (−2001-12-03) | 1,000 · 388.14 / 435.25 / 812.05 (−2000-09-26) | 13,370 · 29.955 / 33.697 / 69.432 (−2001-12-05) |
| SCO · B | 1,000 · 1.6474 / 2.2548 / 5.2375 (−1000-12-09) | 1,000 · 38.966 / 53.324 / 123.86 (−1000-10-11) | 13,368 · 3.0038 / 4.1225 / 10.485 (−0993-09-10) |
| SCO · C | 1,000 · −0.54225 / 0.55689 / −0.6658 (0999-12-24) | 1,000 · −12.845 / 13.193 / −15.787 (0998-11-08) | 13,368 · −0.98728 / 1.0173 / −1.3559 (0999-03-14) |
| SCO · D | 600 · −0.67221 / 0.67222 / −0.67531 (1599-12-29) | 600 · −15.944 / 15.944 / −16.031 (1595-11-17) | 8,021 · −1.2239 / 1.2278 / −1.3777 (1565-12-28) |
| SCO · E | 300 · −0.67617 / 0.67617 / −0.67702 (1899-12-31) | 300 · −16.05 / 16.05 / −16.079 (1896-11-21) | 4,011 · −1.2313 / 1.2352 / −1.3795 (1733-10-11) |
| SCO · F | 200 · −0.67758 / 0.67758 / −0.67813 (2100-01-01) | 201 · −16.09 / 16.09 / −16.111 (2094-11-24) | 2,687 · −1.2352 / 1.2391 / −1.3835 (2097-01-09) |
| SCO · G | 399 · −0.67921 / 0.67921 / −0.68025 (2499-01-04) | 399 · −16.137 / 16.137 / −16.173 (2495-11-30) | 5,334 · −1.2369 / 1.2408 / −1.3865 (2460-01-19) |
| SCO · H | 501 · −0.68073 / 0.68073 / −0.68104 (2773-01-06) | 500 · −16.185 / 16.185 / −16.2 (2818-12-05) | 6,684 · −1.2401 / 1.2439 / −1.3886 (2848-10-22) |
| OPH · A | 1,001 · −0.73887 / 0.7829 / −1.2993 (−2001-12-03) | 1,000 · −17.394 / 18.426 / −30.546 (−2000-10-04) | 13,370 · −1.3454 / 1.4299 / −2.6299 (−2001-12-06) |
| OPH · B | 1,000 · −0.28609 / 0.28976 / −0.39382 (−1000-12-09) | 1,000 · −6.7496 / 6.8357 / −9.2827 (−1000-10-19) | 13,368 · −0.52117 / 0.5295 / −0.7967 (−0992-02-21) |
| OPH · C | 1,000 · −0.22138 / 0.22141 / −0.23121 (0000-12-16) | 1,000 · −5.2311 / 5.2318 / −5.4606 (0000-11-01) | 13,368 · −0.40321 / 0.40453 / −0.4669 (0008-03-13) |
| OPH · D | 600 · −0.21759 / 0.21759 / −0.2178 (1000-12-24) | 600 · −5.1484 / 5.1484 / −5.1527 (1014-11-16) | 8,021 · −0.39618 / 0.39743 / −0.4442 (1025-10-04) |
| OPH · E | 300 · −0.21742 / 0.21742 / −0.21746 (1600-12-28) | 300 · −5.1483 / 5.1483 / −5.1507 (1879-11-28) | 4,011 · −0.39593 / 0.39717 / −0.44376 (1752-01-12) |
| OPH · F | 200 · −0.21734 / 0.21734 / −0.21737 (1900-12-31) | 201 · −5.1488 / 5.1488 / −5.1511 (1974-11-29) | 2,687 · −0.39623 / 0.39748 / −0.44353 (1929-01-07) |
| OPH · G | 399 · −0.21725 / 0.21725 / −0.21731 (2101-01-01) | 399 · −5.1494 / 5.1494 / −5.1519 (2484-12-05) | 5,334 · −0.39562 / 0.39687 / −0.44324 (2115-01-21) |
| OPH · H | 501 · −0.21713 / 0.21713 / −0.21719 (2500-01-04) | 500 · −5.1509 / 5.1509 / −5.1548 (2999-12-13) | 6,684 · −0.39552 / 0.39676 / −0.44268 (2857-11-10) |
| SGR · A | 1,001 · −0.2409 / 0.2417 / −0.26683 (−1001-12-09) | 1,000 · −5.6595 / 5.6782 / −6.271 (−1003-11-05) | 13,370 · −0.43878 / 0.44161 / −0.54341 (−1001-09-09) |
| SGR · B | 1,000 · −0.27486 / 0.27488 / −0.27891 (−0001-12-17) | 1,000 · −6.4621 / 6.4627 / −6.5636 (−0002-11-20) | 13,368 · −0.5006 / 0.50222 / −0.56885 (−0045-12-27) |
| SGR · C | 1,000 · −0.27955 / 0.27955 / −0.27971 (0740-12-22) | 1,000 · −6.5793 / 6.5793 / −6.5888 (0966-12-03) | 13,368 · −0.50913 / 0.51073 / −0.57041 (0875-10-12) |
| SGR · D | 600 · −0.27959 / 0.27959 / −0.27968 (1000-12-24) | 600 · −6.5867 / 6.5867 / −6.5898 (1571-12-12) | 8,021 · −0.5091 / 0.51071 / −0.57064 (1229-10-29) |
| SGR · E | 300 · −0.27945 / 0.27945 / −0.2795 (1600-12-28) | 300 · −6.5871 / 6.5871 / −6.5899 (1750-12-14) | 4,011 · −0.50897 / 0.51057 / −0.57042 (1602-01-19) |
| SGR · F | 200 · −0.27937 / 0.27937 / −0.2794 (1900-12-31) | 201 · −6.5873 / 6.5874 / −6.5904 (2097-12-18) | 2,687 · −0.50936 / 0.51095 / −0.57007 (1956-02-07) |
| SGR · G | 399 · −0.27927 / 0.27927 / −0.27933 (2101-01-01) | 399 · −6.5877 / 6.5877 / −6.5906 (2436-12-23) | 5,333 · −0.50857 / 0.51017 / −0.56981 (2133-02-01) |
| SGR · H | 501 · −0.27911 / 0.27911 / −0.2792 (2500-01-04) | 500 · −6.5882 / 6.5882 / −6.5914 (2973-12-31) | 6,685 · −0.50832 / 0.50992 / −0.56938 (2884-11-13) |
| CAP · A | 1,001 · 0.086705 / 0.24079 / 0.60192 (−2001-12-03) | 1,000 · 2.0331 / 5.6638 / 14.153 (−2000-11-24) | 13,370 · 0.1578 / 0.43965 / 1.2242 (−2000-12-26) |
| CAP · B | 1,000 · −0.24845 / 0.24946 / −0.27111 (−0001-12-17) | 1,000 · −5.8573 / 5.8811 / −6.3931 (−0002-12-23) | 13,368 · −0.45243 / 0.4557 / −0.5529 (−0018-11-06) |
| CAP · C | 1,000 · −0.27192 / 0.27192 / −0.27221 (0346-12-20) | 999 · −6.4103 / 6.4103 / −6.4197 (0380-12-28) | 13,368 · −0.49525 / 0.49681 / −0.55498 (0346-02-05) |
| CAP · D | 600 · −0.27145 / 0.27145 / −0.27162 (1000-12-24) | 600 · −6.3997 / 6.3997 / −6.4057 (1002-01-06) | 8,021 · −0.49433 / 0.49588 / −0.55421 (1097-11-17) |
| CAP · E | 300 · −0.27127 / 0.27127 / −0.27132 (1600-12-28) | 300 · −6.3959 / 6.3959 / −6.3996 (1615-01-14) | 4,010 · −0.4942 / 0.49577 / −0.55367 (1647-03-02) |
| CAP · F | 200 · −0.27118 / 0.27118 / −0.27121 (1900-12-31) | 201 · −6.3942 / 6.3942 / −6.3974 (1946-01-19) | 2,687 · −0.49441 / 0.49594 / −0.55294 (2001-02-20) |
| CAP · G | 399 · −0.27107 / 0.27107 / −0.27114 (2101-01-01) | 399 · −6.3923 / 6.3923 / −6.3961 (2106-01-21) | 5,334 · −0.49363 / 0.49518 / −0.55263 (2178-03-14) |
| CAP · H | 501 · −0.27098 / 0.27098 / −0.27107 (3000-01-08) | 500 · −6.3912 / 6.3912 / −6.3967 (2998-02-02) | 6,685 · −0.49336 / 0.49492 / −0.55305 (2929-12-25) |
| AQR · A | 1,001 · −0.39549 / 0.39708 / −0.4333 (−1738-12-04) | 1,000 · −9.4345 / 9.4725 / −10.342 (−1743-12-26) | 13,369 · −0.72044 / 0.72563 / −0.88221 (−1777-02-01) |
| AQR · B | 1,000 · −0.23499 / 0.23833 / −0.31574 (−1000-12-09) | 1,000 · −5.6014 / 5.6813 / −7.5287 (−1000-01-05) | 13,369 · −0.42814 / 0.43562 / −0.64009 (−0999-08-25) |
| AQR · C | 1,000 · −0.16388 / 0.16401 / −0.17995 (0000-12-16) | 1,000 · −3.9008 / 3.9038 / −4.2848 (0001-01-19) | 13,368 · −0.29851 / 0.29969 / −0.3656 (0000-12-15) |
| AQR · D | 600 · −0.1567 / 0.1567 / −0.15713 (1000-12-24) | 600 · −3.7268 / 3.7268 / −3.7392 (1005-02-02) | 8,021 · −0.28542 / 0.28631 / −0.32001 (1133-12-10) |
| AQR · E | 300 · −0.15647 / 0.15647 / −0.15651 (1600-12-28) | 300 · −3.7201 / 3.7201 / −3.7228 (1615-02-11) | 4,010 · −0.28508 / 0.28598 / −0.31926 (1683-03-24) |
| AQR · F | 200 · −0.15641 / 0.15641 / −0.15643 (1900-12-31) | 201 · −3.718 / 3.718 / −3.7202 (1900-02-15) | 2,687 · −0.28512 / 0.28601 / −0.31869 (2037-04-10) |
| AQR · G | 399 · −0.15634 / 0.15634 / −0.15639 (2101-01-01) | 399 · −3.7156 / 3.7156 / −3.7187 (2125-02-17) | 5,334 · −0.28474 / 0.28563 / −0.31883 (2435-01-04) |
| AQR · H | 501 · −0.15641 / 0.15641 / −0.15682 (3000-01-08) | 500 · −3.7163 / 3.7163 / −3.7267 (2998-03-01) | 6,685 · −0.28472 / 0.28562 / −0.31986 (2984-04-18) |
| PSC · A | 1,001 · 5.957 / 6.5158 / 11.341 (−2001-12-03) | 1,000 · 144.18 / 157.71 / 274.5 (−2000-01-16) | 13,369 · 10.851 / 11.907 / 22.953 (−1999-11-23) |
| PSC · B | 1,000 · 0.70137 / 0.96819 / 2.1956 (−1000-12-09) | 1,000 · 16.99 / 23.441 / 53.137 (−1000-01-29) | 13,369 · 1.2801 / 1.7725 / 4.4639 (−0998-03-06) |
| PSC · C | 1,000 · −0.32873 / 0.33658 / −0.40177 (0999-12-24) | 1,000 · −7.9174 / 8.1069 / −9.6766 (0997-02-25) | 13,368 · −0.59847 / 0.61468 / −0.8194 (0993-01-05) |
| PSC · D | 600 · −0.40582 / 0.40582 / −0.40751 (1599-12-29) | 600 · −9.7689 / 9.769 / −9.8088 (1586-03-06) | 8,021 · −0.7393 / 0.74163 / −0.83068 (1524-01-20) |
| PSC · E | 300 · −0.40784 / 0.40784 / −0.40817 (1899-12-31) | 300 · −9.8112 / 9.8112 / −9.8206 (1895-03-11) | 4,010 · −0.74304 / 0.74535 / −0.83171 (1887-04-19) |
| PSC · F | 200 · −0.40838 / 0.40838 / −0.4086 (2100-01-01) | 201 · −9.8206 / 9.8206 / −9.828 (2085-03-12) | 2,687 · −0.74421 / 0.74657 / −0.83256 (2099-10-25) |
| PSC · G | 399 · −0.40901 / 0.40902 / −0.40938 (2499-01-04) | 399 · −9.8317 / 9.8317 / −9.8413 (2470-03-18) | 5,334 · −0.74502 / 0.74737 / −0.83503 (2462-02-03) |
| PSC · H | 501 · −0.40867 / 0.40867 / −0.40946 (2598-01-05) | 500 · −9.8175 / 9.8175 / −9.8428 (2535-03-20) | 6,685 · −0.74386 / 0.7462 / −0.83535 (2639-01-30) |

</details>

<details>
<summary>Alternative FK4 epoch B1950 with SOFA date rotation</summary>

This replaces the `iauFk54z` epoch argument alone, retaining the final B1950-to-B1875 precession. The spread between the FK4 conventions is a real choice in modelling the line.

| Series · era | Start (″) | Sun (s) | Moon (s) |
| --- | --- | --- | --- |
| All · A | 13,013 · 1.4683 / 5.7354 / 35.204 (−2001-12-03) | 13,000 · 34.818 / 135.81 / 829.61 (−2000-09-26) | 173,802 · 2.6737 / 10.474 / 70.932 (−2001-12-05) |
| All · B | 13,000 · 0.21825 / 0.95603 / 5.9859 (−1000-12-09) | 13,000 · 5.3051 / 22.777 / 141.55 (−1000-10-11) | 173,787 · 0.39788 / 1.7479 / 12.008 (−0993-09-10) |
| All · C | 13,000 · 0.03163 / 0.28486 / 0.67649 (0000-12-16) | 12,999 · 0.89031 / 6.8989 / 16.335 (0000-02-13) | 173,787 · 0.057675 / 0.52056 / 1.3688 (0002-03-26) |
| All · D | 7,800 · 0.02049 / 0.26663 / 0.4204 (1000-12-24) | 7,800 · 0.62279 / 6.4675 / 10.129 (1000-02-26) | 104,272 · 0.037407 / 0.48718 / 0.85755 (1002-04-17) |
| All · E | 3,900 · 0.020202 / 0.26653 / 0.418 (1899-12-31) | 3,900 · 0.61388 / 6.4642 / 10.057 (1895-03-11) | 52,137 · 0.036795 / 0.48701 / 0.85175 (1887-04-19) |
| All · F | 2,600 · 0.020108 / 0.26657 / 0.41846 (2100-01-01) | 2,613 · 0.61044 / 6.4647 / 10.065 (2085-03-12) | 34,931 · 0.036329 / 0.48713 / 0.85266 (2099-10-25) |
| All · G | 5,187 · 0.019995 / 0.26661 / 0.41943 (2499-01-04) | 5,187 · 0.60627 / 6.4652 / 10.082 (2489-03-18) | 69,341 · 0.036497 / 0.48714 / 0.85542 (2462-02-03) |
| All · H | 6,513 · 0.019906 / 0.26687 / 0.42516 (3000-01-08) | 6,500 · 0.60182 / 6.4704 / 10.213 (2999-03-26) | 86,897 · 0.03629 / 0.48754 / 0.86659 (2993-02-16) |
| All | 65,013 · 0.35192 / 2.6099 / 35.204 (−2001-12-03) | 64,999 · 8.4474 / 61.798 / 829.61 (−2000-09-26) | 868,954 · 0.64058 / 4.7647 / 70.932 (−2001-12-05) |

</details>

### End-to-end timing with independent trajectories

The entire comparison gives RMS **66.68 s** for the Sun and **5.22 s** for the Moon. The largest absolute differences, +759.74 s and +73.74 s, are both Scorpius entries. The period 1900–2100 gives RMS **15.95 s** and **2.14 s**. An ephemeris change and a boundary change can reinforce or cancel. Do not add these columns to the frame tests.

| Series · era | Sun (s) | Moon (s) |
| --- | --- | --- |
| All · A | 13,000 · 45.135 / 136 / 759.74 (−1988-09-26) | 173,802 · 2.6628 / 10.583 / 73.739 (−1993-07-23) |
| All · B | 13,000 · −21.672 / 47.579 / 199.79 (−0996-10-11) | 173,787 · −0.34976 / 2.9669 / 16.835 (−0975-10-16) |
| All · C | 12,999 · 11.757 / 28.984 / −110.86 (0006-02-12) | 173,787 · 0.0027336 / 2.0669 / −8.7538 (0044-02-08) |
| All · D | 7,800 · −6.8721 / 17.917 / −72.873 (1050-02-27) | 104,272 · 2.2798 / 2.7773 / 9.4828 (1450-10-30) |
| All · E | 3,900 · −3.0414 / 16.217 / −62.444 (1656-01-15) | 52,137 · 1.3061 / 2.0145 / 7.0772 (1612-02-12) |
| All · F | 2,613 · 4.3394 / 15.949 / 57.488 (2003-02-16) | 34,931 · 1.4821 / 2.1361 / 7.7518 (1954-05-03) |
| All · G | 5,187 · 1.9684 / 16.086 / −65.008 (2460-11-29) | 69,341 · 1.9084 / 2.4576 / 8.7204 (2325-04-10) |
| All · H | 6,500 · −10.613 / 20.269 / −75.751 (2824-03-23) | 86,897 · 0.5666 / 1.8721 / 8.0859 (2601-12-04) |
| All | 64,999 · 5.3069 / 66.681 / 759.74 (−1988-09-26) | 868,954 · 1.0837 / 5.2156 / 73.739 (−1993-07-23) |

<details>
<summary>DE441 and SOFA with FK4, both searches by entered sign and era</summary>

| Series · era | Sun (s) | Moon (s) |
| --- | --- | --- |
| ARI · A | 1,000 · −7.4423 / 62.748 / −161.44 (−1857-02-24) | 13,369 · −2.2438 / 4.8599 / −16.165 (−1856-07-21) |
| ARI · B | 1,000 · −39.348 / 51.71 / −117.25 (−0149-03-20) | 13,369 · −0.74731 / 2.5359 / 8.6798 (−0649-09-29) |
| ARI · C | 1,000 · 8.1537 / 29.179 / 90.028 (0709-04-01) | 13,368 · 0.32007 / 1.9997 / 7.4976 (0993-12-02) |
| ARI · D | 600 · −8.1356 / 18.066 / −54.581 (1058-04-05) | 8,021 · 2.629 / 2.967 / 9 (1281-04-25) |
| ARI · E | 300 · 0.33703 / 14.814 / 59.216 (1672-04-13) | 4,010 · 1.6515 / 2.1279 / 6.8954 (1839-05-11) |
| ARI · F | 201 · 4.7525 / 14.749 / 43.944 (2082-04-19) | 2,687 · 1.829 / 2.267 / 7.526 (1936-10-29) |
| ARI · G | 399 · 6.4577 / 15.987 / 46.1 (2114-04-20) | 5,334 · 2.2499 / 2.6285 / 7.7558 (2237-04-25) |
| ARI · H | 500 · −12.869 / 21.045 / −54.846 (2826-04-30) | 6,685 · 0.90605 / 1.8699 / 5.9406 (2571-09-09) |
| TAU · A | 1,000 · 10.52 / 61.817 / −156.75 (−1998-03-20) | 13,369 · −1.1648 / 4.2984 / −14.969 (−1856-08-20) |
| TAU · B | 1,000 · −27.259 / 44.566 / −106.91 (−0528-04-09) | 13,368 · −0.4003 / 2.5265 / −9.7022 (−0268-08-26) |
| TAU · C | 1,000 · 17.762 / 32.558 / 104.63 (0709-04-27) | 13,369 · 0.519 / 2.0716 / 8.0585 (0892-10-14) |
| TAU · D | 600 · −6.3058 / 17.479 / −49.386 (1169-05-02) | 8,021 · 2.8252 / 3.1752 / 9.4828 (1450-10-30) |
| TAU · E | 300 · 4.6426 / 15.686 / 44.634 (1610-05-08) | 4,010 · 1.8408 / 2.3172 / 7.0644 (1653-11-05) |
| TAU · F | 201 · 8.2604 / 16.373 / 41.296 (2041-05-14) | 2,687 · 2.0201 / 2.4605 / 7.7518 (1954-05-03) |
| TAU · G | 399 · 6.8704 / 15.726 / 44.25 (2120-05-15) | 5,334 · 2.4482 / 2.8233 / 7.7739 (2122-05-06) |
| TAU · H | 500 · −12.84 / 21.416 / −57.919 (2601-05-22) | 6,684 · 1.1026 / 2.0163 / 7.0188 (2526-01-24) |
| GEM · A | 1,000 · 3.6694 / 57.837 / 163 (−1390-05-06) | 13,369 · 1.0026 / 3.9091 / 12.102 (−1484-12-10) |
| GEM · B | 1,000 · −35.017 / 50.139 / −119.63 (−0361-05-20) | 13,368 · 0.039425 / 2.5888 / 9.9391 (−0926-12-25) |
| GEM · C | 1,000 · 14.074 / 29.646 / 102.34 (0709-06-04) | 13,369 · 0.70354 / 2.1675 / 7.7865 (0929-11-25) |
| GEM · D | 600 · −12.421 / 20.159 / −57.714 (1237-06-10) | 8,021 · 2.9961 / 3.3601 / 9.3571 (1309-11-27) |
| GEM · E | 300 · 4.3528 / 14.437 / 40.019 (1883-06-20) | 4,010 · 2.0301 / 2.5204 / 7.0772 (1612-02-12) |
| GEM · F | 201 · 10.046 / 16.423 / 45.766 (2041-06-21) | 2,687 · 2.1935 / 2.6451 / 6.7768 (2061-06-18) |
| GEM · G | 399 · 6.9314 / 16.501 / 49.015 (2120-06-22) | 5,334 · 2.6243 / 3.0227 / 7.4441 (2229-05-25) |
| GEM · H | 500 · −6.7852 / 16.751 / −52.527 (2617-06-30) | 6,684 · 1.2883 / 2.1638 / 8.0859 (2601-12-04) |
| CNC · A | 1,000 · 6.0348 / 55.203 / 146.04 (−1390-06-04) | 13,369 · 1.463 / 3.9741 / 12.575 (−1476-01-21) |
| CNC · B | 1,000 · −34.374 / 49.784 / −116.85 (−0408-06-17) | 13,368 · 0.09219 / 2.5808 / 9.0468 (−0925-01-23) |
| CNC · C | 1,000 · 12.89 / 27.246 / 83.614 (0425-06-28) | 13,369 · 0.73684 / 2.1684 / 7.6541 (0996-02-09) |
| CNC · D | 600 · −13.805 / 19.337 / −58.328 (1301-07-11) | 8,020 · 3.0362 / 3.3998 / 8.367 (1276-03-04) |
| CNC · E | 300 · 3.6659 / 13.623 / 39.806 (1678-07-15) | 4,011 · 2.0627 / 2.536 / 6.3254 (1633-10-24) |
| CNC · F | 201 · 11.208 / 15.961 / 43.266 (2088-07-20) | 2,687 · 2.2289 / 2.6714 / 7.0402 (1993-03-05) |
| CNC · G | 399 · 6.1809 / 15.119 / 45.736 (2120-07-22) | 5,334 · 2.6601 / 3.0544 / 8.3314 (2460-12-30) |
| CNC · H | 500 · −4.5361 / 14.338 / −49.754 (2665-07-29) | 6,684 · 1.3186 / 2.1884 / 7.3443 (2529-03-21) |
| LEO · A | 1,000 · 16.406 / 56.834 / 141.28 (−1390-06-25) | 13,369 · 0.8027 / 3.8004 / −11.14 (−1893-05-27) |
| LEO · B | 1,000 · −23.862 / 43.686 / −101.87 (−0373-07-09) | 13,368 · −0.05765 / 2.5184 / 9.0104 (−0688-02-15) |
| LEO · C | 1,000 · 17.892 / 28.793 / 95.506 (0425-07-19) | 13,368 · 0.68843 / 2.1267 / −8.208 (0063-07-12) |
| LEO · D | 600 · −10.093 / 16.32 / −42.408 (1284-07-30) | 8,021 · 2.9943 / 3.3516 / 9.4526 (1126-03-14) |
| LEO · E | 300 · 4.4101 / 13.472 / 39.252 (1757-08-07) | 4,011 · 2.0226 / 2.4855 / 6.7681 (1834-03-22) |
| LEO · F | 201 · 12.293 / 16.854 / 39.415 (1915-08-10) | 2,687 · 2.1889 / 2.6254 / 7.3608 (2029-03-26) |
| LEO · G | 399 · 4.5919 / 13.702 / 43.383 (2110-08-12) | 5,334 · 2.6147 / 2.9981 / 7.5003 (2124-07-13) |
| LEO · H | 500 · −7.3771 / 15.103 / −42.531 (2823-08-22) | 6,684 · 1.2749 / 2.1423 / 7.5997 (2529-03-22) |
| VIR · A | 1,000 · 8.3012 / 61.559 / −154.34 (−1998-07-23) | 13,369 · −1.433 / 4.2652 / −14.976 (−1860-05-24) |
| VIR · B | 1,000 · −15.709 / 39.578 / −108.63 (−0401-08-15) | 13,368 · −0.57076 / 2.4434 / −9.8466 (−0175-02-19) |
| VIR · C | 1,000 · 21.84 / 31.452 / 91.713 (0425-08-25) | 13,368 · 0.43322 / 2.0113 / −8.6272 (0063-07-15) |
| VIR · D | 600 · −2.7398 / 14.696 / −43.684 (1292-09-05) | 8,021 · 2.7551 / 3.0971 / 7.5949 (1282-03-30) |
| VIR · E | 300 · 4.8007 / 15.037 / 40.139 (1819-09-15) | 4,011 · 1.7802 / 2.2307 / 5.7744 (1670-10-11) |
| VIR · F | 201 · 13.174 / 19.086 / 47.391 (1998-09-16) | 2,687 · 1.944 / 2.3924 / 6.3263 (2043-04-20) |
| VIR · G | 399 · 2.3991 / 15.047 / 44.72 (2199-09-19) | 5,334 · 2.3778 / 2.7598 / 7.4622 (2160-09-01) |
| VIR · H | 500 · −12.345 / 19.38 / −55.071 (2680-09-25) | 6,684 · 1.0291 / 1.9563 / 7.2728 (2529-04-22) |
| LIB · A | 1,000 · −31.664 / 75.784 / −207.2 (−1998-09-06) | 13,370 · −2.458 / 4.8813 / −17.304 (−1857-07-19) |
| LIB · B | 1,000 · −33.282 / 47.517 / −117.29 (−0401-09-28) | 13,368 · −1.1005 / 2.6434 / −10.256 (−0220-08-19) |
| LIB · C | 1,000 · 7.8441 / 25.367 / 84.554 (0378-10-09) | 13,368 · −0.081894 / 1.976 / −8.6952 (0064-03-20) |
| LIB · D | 600 · −4.6718 / 15.96 / 45.121 (1183-10-20) | 8,021 · 2.2363 / 2.6603 / 7.3523 (1195-09-15) |
| LIB · E | 300 · −2.8875 / 15.491 / −41.078 (1602-10-25) | 4,011 · 1.2649 / 1.8573 / 5.7639 (1638-08-14) |
| LIB · F | 201 · 7.9312 / 16.799 / 46.818 (2038-10-31) | 2,687 · 1.4487 / 2.0053 / 5.8985 (1921-08-09) |
| LIB · G | 399 · 1.9692 / 16.196 / 49.474 (2117-11-01) | 5,334 · 1.8709 / 2.3309 / 7.1884 (2125-08-05) |
| LIB · H | 500 · −7.9076 / 19.704 / −63.831 (2622-11-09) | 6,684 · 0.5289 / 1.7256 / 6.2291 (2514-08-26) |
| SCO · A | 1,000 · 391.43 / 419.28 / 759.74 (−1988-09-26) | 13,370 · 30.005 / 33.465 / 73.739 (−1993-07-23) |
| SCO · B | 1,000 · 18.315 / 69.723 / 199.79 (−0996-10-11) | 13,368 · 2.3275 / 5.1506 / 16.835 (−0975-10-16) |
| SCO · C | 1,000 · −0.14801 / 22.434 / 71.678 (0378-10-31) | 13,368 · −0.97409 / 2.1083 / −8.4651 (0314-05-16) |
| SCO · D | 600 · −15.698 / 21.746 / −53.112 (1570-11-17) | 8,021 · 1.0913 / 1.8338 / 6.1198 (1195-10-14) |
| SCO · E | 300 · −18.618 / 23.357 / −52.821 (1698-11-18) | 4,011 · 0.1147 / 1.4076 / 5.0816 (1843-11-21) |
| SCO · F | 201 · −8.1602 / 15.334 / −55.517 (2018-11-23) | 2,687 · 0.28967 / 1.4621 / −5.7722 (1987-06-10) |
| SCO · G | 399 · −11.73 / 20.133 / −65.008 (2460-11-29) | 5,334 · 0.72066 / 1.6108 / 6.2498 (2125-09-04) |
| SCO · H | 500 · −19.175 / 26.605 / −72.972 (2665-12-02) | 6,684 · −0.62485 / 1.7889 / −7.3774 (2746-11-07) |
| OPH · A | 1,000 · −8.618 / 64.319 / −172.26 (−1870-10-07) | 13,370 · −1.304 / 4.1383 / −14.294 (−1845-04-19) |
| OPH · B | 1,000 · −21.931 / 40.758 / −98.864 (−0352-10-27) | 13,368 · −1.2045 / 2.7757 / −9.6279 (−0208-04-23) |
| OPH · C | 1,000 · 10.528 / 25.965 / 77.902 (0378-11-07) | 13,368 · −0.39419 / 2.0583 / −8.1264 (0064-09-02) |
| OPH · D | 600 · −2.9693 / 14.724 / −41.537 (1570-11-24) | 8,021 · 1.916 / 2.4221 / 7.1547 (1267-09-03) |
| OPH · E | 300 · −7.5135 / 16.07 / −48.891 (1781-11-26) | 4,011 · 0.94994 / 1.7048 / 5.9948 (1605-11-11) |
| OPH · F | 201 · 2.5125 / 14.404 / −45.508 (2018-11-30) | 2,687 · 1.1271 / 1.8229 / 5.5211 (1948-10-06) |
| OPH · G | 399 · −0.43102 / 15.7 / −59.985 (2460-12-05) | 5,334 · 1.5597 / 2.1236 / 7.1706 (2143-09-15) |
| OPH · H | 500 · −7.8448 / 20.257 / −72.813 (2665-12-09) | 6,684 · 0.22011 / 1.6986 / −6.7306 (2746-11-07) |
| SGR · A | 1,000 · 18.996 / 61.748 / 141.1 (−1247-11-03) | 13,370 · −0.41327 / 3.7837 / −12.984 (−1845-04-21) |
| SGR · B | 1,000 · −7.3237 / 36.075 / 123.3 (−0949-11-07) | 13,368 · −1.1972 / 2.825 / −9.0365 (−0208-05-22) |
| SGR · C | 1,000 · 18.397 / 29.909 / 82.346 (0439-11-26) | 13,368 · −0.50739 / 2.0941 / −8.7538 (0044-02-08) |
| SGR · D | 600 · 1.5226 / 14.556 / 44.717 (1150-12-06) | 8,021 · 1.7977 / 2.3486 / 7.5172 (1260-11-13) |
| SGR · E | 300 · −7.2696 / 14.816 / −46.655 (1655-12-13) | 4,011 · 0.83323 / 1.658 / 6.1262 (1764-11-24) |
| SGR · F | 201 · 1.1849 / 14.021 / −40.964 (1986-12-18) | 2,687 · 1.0171 / 1.7564 / 5.7835 (1972-12-06) |
| SGR · G | 399 · −0.69079 / 15.988 / −55.115 (2460-12-23) | 5,333 · 1.4421 / 2.0401 / 7.9141 (2127-12-04) |
| SGR · H | 500 · −9.0878 / 20.219 / −72.387 (2697-12-27) | 6,685 · 0.10568 / 1.6884 / −7.0012 (2992-01-23) |
| CAP · A | 1,000 · 34.596 / 64.66 / 150.22 (−1423-12-02) | 13,370 · 0.17332 / 3.6877 / −11.306 (−1860-02-15) |
| CAP · B | 1,000 · −3.1044 / 35.485 / 134.41 (−0949-12-10) | 13,368 · −1.1597 / 2.8345 / −9.0708 (−0235-12-28) |
| CAP · C | 999 · 23.169 / 34.256 / 98.571 (0439-12-29) | 13,368 · −0.49706 / 2.0862 / −8.156 (0050-01-08) |
| CAP · D | 600 · 5.6866 / 16.347 / 63.736 (1151-01-08) | 8,021 · 1.8108 / 2.3451 / 7.9457 (1174-03-07) |
| CAP · E | 300 · −4.5298 / 14.437 / −62.444 (1656-01-15) | 4,010 · 0.83637 / 1.6569 / 6.2913 (1843-12-23) |
| CAP · F | 201 · 1.4228 / 14.36 / −50.712 (2098-01-20) | 2,687 · 1.0204 / 1.7605 / 5.8762 (2054-04-29) |
| CAP · G | 399 · 2.5492 / 15.717 / −60.266 (2335-01-25) | 5,334 · 1.4489 / 2.0385 / 7.1684 (2325-03-12) |
| CAP · H | 500 · −9.4693 / 20.025 / −70.307 (2540-01-27) | 6,685 · 0.10776 / 1.6602 / −6.6641 (2944-02-14) |
| AQR · A | 1,000 · 0.79469 / 57.453 / −158.98 (−1859-12-24) | 13,369 · −0.69776 / 3.8502 / −12.22 (−1854-04-06) |
| AQR · B | 1,000 · −30.139 / 44.759 / −118.19 (−0328-01-14) | 13,369 · −1.137 / 2.7613 / 8.9429 (−0949-02-04) |
| AQR · C | 1,000 · 9.2682 / 29.063 / −88.344 (0078-01-19) | 13,368 · −0.30265 / 2.0241 / 8.3732 (0688-03-08) |
| AQR · D | 600 · −1.4359 / 16.111 / −57.787 (1293-02-05) | 8,021 · 2.0075 / 2.4666 / 7.1958 (1174-03-09) |
| AQR · E | 300 · −5.3572 / 15.373 / −48.869 (1893-02-14) | 4,010 · 1.0369 / 1.7261 / 5.5899 (1767-03-26) |
| AQR · F | 201 · 0.72215 / 14.846 / 57.488 (2003-02-16) | 2,687 · 1.2182 / 1.832 / 6.5109 (2013-07-24) |
| AQR · G | 399 · 4.7074 / 16.407 / −58.902 (2335-02-21) | 5,334 · 1.6339 / 2.1402 / 8.7204 (2325-04-10) |
| AQR · H | 500 · −8.7128 / 19.49 / −66.235 (2777-02-27) | 6,685 · 0.29597 / 1.6773 / −6.3411 (2980-03-07) |
| PSC · A | 1,000 · 143.73 / 149.36 / 264.46 (−1991-01-15) | 13,369 · 10.884 / 12.11 / 29.383 (−1990-09-21) |
| PSC · B | 1,000 · −28.704 / 54.385 / −128.8 (−0197-02-10) | 13,369 · 0.569 / 3.3296 / 13.237 (−0928-10-16) |
| PSC · C | 1,000 · −8.817 / 28.925 / −110.86 (0006-02-12) | 13,368 · −0.60844 / 1.964 / −7.7215 (0051-02-26) |
| PSC · D | 600 · −18.271 / 24.405 / −72.873 (1050-02-27) | 8,021 · 1.5427 / 2.0763 / 8.8126 (1281-03-27) |
| PSC · E | 300 · −15.572 / 21.066 / −48.455 (1703-03-08) | 4,010 · 0.55469 / 1.4533 / 7.0473 (1839-04-11) |
| PSC · F | 201 · −8.9356 / 17.326 / −46.59 (1972-03-11) | 2,687 · 0.74163 / 1.5347 / 5.258 (2013-08-22) |
| PSC · G | 399 · −4.2161 / 16.128 / −63.653 (2382-03-17) | 5,334 · 1.1576 / 1.7696 / 7.494 (2325-04-12) |
| PSC · H | 500 · −19.022 / 25.562 / −75.751 (2824-03-23) | 6,685 · −0.18702 / 1.6222 / −5.9472 (2976-03-22) |

</details>

## Numerical controls

W5 and R are compared at the same TT rounded to a common full Julian date, every fiftieth rate-grid point and the endpoint, on the eight planets, the apparent Sun and the geometric Moon. The derivative check uses h = 1/128 day. For the station check I evaluated a half-step derivative at every twentieth reference turn and every Chiron turn. Dividing by the local acceleration gives the equivalent remaining time correction in seconds. Chiron thinning gives the same diagnostic with every second input point in the local interpolation. Both use the local 2000B acceleration as the scale. These are numerical stability tests.

| Series · era | W5 vs R derivative (″/day) | Root step check (s) | Chiron thinning (s) |
| --- | --- | --- | --- |
| All · A | 14,620 · 1.0052e−11 / 6.3723e−09 / 3.2243e−08 (−1138-05-12) | 911 · −3.7655e−06 / 0.00012292 / 0.00090245 (−1844-12-02) | — |
| All · B | 14,610 · 3.4884e−11 / 6.3017e−09 / −3.322e−08 (−0366-06-14) | 911 · 4.8692e−06 / 9.8797e−05 / −0.00063003 (−0690-04-07) | — |
| All · C | 14,610 · 1.0274e−11 / 6.1529e−09 / −2.6381e−08 (0848-09-17) | 910 · −2.518e−08 / 8.0755e−05 / 0.00044017 (0821-06-05) | — |
| All · D | 8,760 · 1.7291e−11 / 5.9806e−09 / −3.2243e−08 (1479-02-12) | 546 · −7.2663e−07 / 6.8778e−05 / −0.00039431 (1190-05-29) | — |
| All · E | 4,380 · −1.951e−10 / 5.9412e−09 / −2.5404e−08 (1711-11-03) | 850 · −3.9009e−07 / 0.00054264 / −0.0098048 (1819-07-03) | 587 · −0.00078497 / 0.063024 / −0.95504 (1819-07-03) |
| All · F | 2,940 · −1.0346e−10 / 5.8923e−09 / −2.5648e−08 (2015-01-23) | 580 · 6.1092e−07 / 0.00044552 / −0.0076971 (2070-07-11) | 394 · −0.0072638 / 0.08712 / −1.4027 (2070-07-11) |
| All · G | 5,830 · 2.29e−10 / 6.0838e−09 / 3.2243e−08 (2462-01-09) | 1,136 · 2.4744e−05 / 0.00068998 / −0.0084842 (2358-06-27) | 782 · 0.0052855 / 0.095103 / 1.4164 (2358-06-27) |
| All · H | 7,310 · −6.2009e−11 / 6.1037e−09 / 3.2243e−08 (2934-12-31) | 455 · 6.4775e−07 / 6.7374e−05 / −0.0004095 (2989-03-20) | — |
| All | 73,060 · 9.3254e−12 / 6.1742e−09 / −3.322e−08 (−0366-06-14) | 6,299 · 4.6058e−06 / 0.00038619 / −0.0098048 (1819-07-03) | 1,763 · 0.00045977 / 0.083848 / 1.4164 (2358-06-27) |

## Inputs and reproduction

All astronomical inputs came from the shared caches. I verified the file hashes and ran the official `t_sofa_c` validation successfully before using SOFA. There were no new network requests. Dates are the recorded fetch dates. The decompressed chart is a local derivative of the compressed download.

| Source | Date | Bytes | SHA-256 |
| --- | --- | --- | --- |
| [JPL DE441](https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/linux_m13000p17000.441), bytes 1019848688–1490189119 | 2026-12-16 | 470,340,432 | `e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b` |
| [SOFA C 2023-10-11, sofa_c-20231011.zip](https://www.iausofa.org/2023-10-11c) | 2026-12-17 | 3,686,708 | `375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538` |
| [JPL Horizons, Chiron observations](https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND=%272060%3B%27&EPHEM_TYPE=OBSERVER&CENTER=%27500%40399%27&TIME_TYPE=%27TT%27&REF_SYSTEM=ICRF&START_TIME=%27JD2305448.5%27&STOP_TIME=%27JD2634166.5%27&STEP_SIZE=%275%20d%27&QUANTITIES=%271%2C20%2C45%27&CSV_FORMAT=YES&CAL_FORMAT=JD&ANG_FORMAT=DEG&EXTRA_PREC=YES), [R manifest](R-chain.md#horizons-response-manifest) | 2026-12-17 | 7,897,861 | `8d49b2c0665a17c202218aca9dfe3ce8b23582d80921812e482f8c3585af9fe3` |
| [CDS VI/42 data.dat](https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/42/data.dat) | 2026-12-16 | 10,710 | `daf9e2b39ec57446d862a445276ae2ea50490ee455540972906098f5f9187957` |
| [CDS VI/42 program.c](https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/42/program.c) | 2026-12-16 | 5,455 | `d73f51bc51b102bf319d699bb764f0879e356205a31d22896bc2361e3162de76` |
| [CDS VI/49 bound_18.dat](https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/49/bound_18.dat) | 2026-12-16 | 40,690 | `3f563d0e3002a410afbc551791db6297cbfc3d291a20deb18f1fd7b4df60d7b8` |
| [CDS VI/49 bound_20.dat.gz](https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/49/bound_20.dat.gz) | 2026-12-16 | 121,254 | `879cd6e7a1c908f1e19a5f5fe8cc75fb1d1077564e3890f9152a3680affe9aac` |
| `bound_20.dat`, expanded | 2026-12-16 | 401,388 | `425e75a944260d4b08819a6e12c9990890981288a44068f8c4499ac64986c513` |

Local [R implementation](../23-probes/R/refchain.cpp) used read-only on 2026-12-17, 6,018 B, SHA-256 `336d2c12ca26a3ba287a2d8f2d31068a98f2ef30079c32e138fa8e816055159f`. [Header](../23-probes/R/refchain.h), 1,764 B, `70e378c56b1b1fdbfa2ec57aad0d4a6552cca58483ba73d818791fff3bb32908`. Inputs and catalogue restoration also documented in [B](B-usno.md) and [tools/constellations](../../tools/constellations/README.md).

From the repository root, with the shared cache paths in [run.sh](../23-probes/W5/run.sh) and the [README](README.md) populated, run

```bash
W=_analysis/23-probes/W5
D="$TMPDIR/p23/W5"  # the same scratch directory run.sh uses
bash "$W/run.sh" nodes rates cycles joins spots anchor boundaries events control
python3 -B "$W/tables.py" "$D" > "$D/tables.md"
```

`rates` writes the independent brackets before `cycles` reads them. `spots` also reads the solved turns. Other probes read only shared inputs. The build, diagnostics, raw measures and regenerated tables stay in W5 scratch. Each statistics line gives measure, body/sign/segment or aggregate, era, N, signed mean, RMS, signed worst, Gregorian date and JD TT. Use the named component for mixed units such as node longitude and rate. The [table script](../23-probes/W5/tables.py) checks pooled counts, sums of squares, extrema, alternating turns and partial cycles before emitting the tables.
