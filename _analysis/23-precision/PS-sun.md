# PS · Apparent solar longitude, −2000 through +3000

Measured 2026-12-17 on `21337aa`. Probe only. [Comparison and Pareto front](#comparison-and-pareto-front) · [Method](#method) · [Century results](#century-results) · [Reproduction](#reproduction)

## What this means

**For maximum longitude precision with today's nutation, I recommend C720.** Fit the Sun's direction directly in the ecliptic of date, after light time and aberration but before nutation. Share 720 frequencies across longitude, latitude and retarded distance. Keep the existing Earth vector for the planets module. Over 1,826,578 daily positions, longitude RMS falls from **1.56138″ to 0.07624″**. Across all **60,012** tropical sign changes, the timing error falls from **38.025 to 1.857 seconds RMS** and the largest miss from **178.19 to 6.60 seconds**. The measured core grows from 36,204 to 59,916 B (1.65×) and the call takes 341 → 559 ns (1.64× at `-O2`).

**For a smaller change in cost, C320 is the practical alternative.** It uses 51,788 B and 329 ns (1.43× and 0.97×). Its crossing RMS is only 0.008 s higher, with a 6.83 s maximum. If the total 2× allowance is shared across the other precision tasks, C320 leaves 20,620 B of the measured core budget, C720 leaves 12,492 B. These are isolated PS builds. A combined build needs remeasurement.

- In 1900–2099, 2,400 crossings improve from 14.91 to 1.83 s RMS with C720. The largest change in those two centuries is 56.21 s earlier, on 2003-02-19. Across the whole range the largest change is 178.68 s later, on −1986-05-24. In total 59,626 crossings are within 5 s, up from 8,106. Rounding both instants to the nearest TT minute gives 58,481 matches, up from 34,170.
- The four seasons are a subset of the twelve crossings. For 20,004 equinoxes and solstices, C720 gives 2.037 s RMS, worst 6.600 s early at the March equinox of year 47. For the other 40,008 crossings it gives 1.760 s RMS, worst 5.655 s early on 0143-07-24. The present worst is the 60° crossing on −1986-05-24.
- The five-term nutation now sets the limit. Removing its difference from full 2000B leaves C720 with **0.00333″ RMS**. The small differences in final RMS among the largest fits include cancellation with this shared nutation error. For the smallest observed maximum miss with today's nutation, Y640 gives 6.496 s at 69,640 B and 455 ns. C720 wins on RMS. Its 0.000003″ advantage over C640 has no practical significance.
- **PN sensitivity only.** With full 2000B substituted, Z400 reaches 0.00407″ RMS and 0.099 s RMS, worst 0.531 s, at 61,960 B and 608 ns. This measures the room for improvement if PN changes nutation. No nutation terms were tuned here.
- These are differences from a specified dynamical model at TT. Calendar times still depend on the clock model. The probe changes no production code.

## Where the error comes from

**The Earth series dominates longitude in all 50 centuries and in year 3000.** Its century RMS ranges from 0.597″ to 3.087″. In −2000…−1801 the frame is second (0.336″ and 0.283″). From −1800 on the apparent-place shortcut is second (0.236–0.262″ per full century). The five-term nutation difference is 0.075–0.077″ RMS. The errors correlate. For example C720's final RMS is just below the RMS of the nutation difference alone.

**Latitude has a different cause.** Through −501 the difference between two IAU 2006 precession formulations dominates. In −2000…−1901 it contributes 5.619″ RMS, against 0.567″ from the series. From −500 through +3000 the series dominates. At the early end the two frame formulations differ by up to 8.552″ in β and 0.364″ in λ. This is a difference relative to SOFA's chosen axes over millennia. The core's classical ψ_A, ω_A, χ_A coefficients agree with SOFA `iauP06e`. SOFA `iauEcm06` instead uses the Fukushima–Williams angles. Switching just that part (FW) takes end β from 1.544″ to 0.341″ RMS.

### Signed error budget

All quantities below use the same reception instant. Start with the DE441 geometric Sun in the SOFA mean ecliptic. All angular differences are wrapped. The signed contributions add to the final residual before taking any RMS.

1. **Orbit** compares the current Earth series including both fitted corrections against DE441's geometric Earth–Sun vector, both projected with the core precession and mean obliquity. Apply SOFA's J2000 frame bias to the ICRF reference first. Negate the Earth position to get the Sun. Whole-range λ and β RMS are 1.52853″ and 0.34090″.
2. **Frame** sends that same DE vector through the core and SOFA rotations. The RMS differences are 0.08615″ and 1.49939″. The sum of orbit and frame gives 1.53737″ and 1.54405″ geometric RMS.
3. **Light time** moves the barycentric Sun back to emission while holding the geocentre at reception. Its reference λ shift is 0.006212″ RMS. Replacing the iterated time by 499.005 s for that Sun alone costs just 0.000076″ RMS, worst 0.000199″.
4. **Aberration** from Earth's barycentric velocity shifts λ by −20.48952″ on average. The implementation evaluates the *whole orbit and frame* at the earlier time. To separate this single operation, charge it the fixed-time Sun displacement above, then count the balance of the mean-coordinate change as its aberration proxy. This assigns orbit-rate and frame-retiming effects to the proxy. Its error is 0.250694″ RMS. Both steps together cost 0.250695″ RMS, worst 0.388588″. The simple combined correction −20.4898″/R on exact reception geometry leaves just 0.00653″ RMS. The fixed shift follows angular speed, roughly proportional to 1/R², while transverse speed divided by c scales roughly as 1/R.
5. **Nutation** is the core Δψ at the shifted TT minus SOFA Δψ at reception, 0.076282″ RMS, peak 0.270655″. Rotation back by true obliquity cancels Δε in these coordinates. The β contribution is zero. Full 2000B is the common benchmark throughout.

This also explains why the [existing Horizons table](../../docs/accuracy.md) is a different test. Here the six centuries starting at 1700 give 0.587, 0.579, 0.587, 0.638, 0.655 and 0.683″ λ RMS. Horizons quantity 31 uses a different ecliptic of date, and its grid differs. The rise to 1.140″ does not reproduce in this matched-frame comparison. The earlier [§§19–20 fits](../16-astrology-extension.md) measured the Earth in its series frame, before the large ancient β frame difference.

## Comparison and Pareto front

**★** marks the Pareto front for current nutation. **△** marks the separate full-2000B front, **·** the other ceiling runs. A build is dominated if another in its group is no worse on pooled λ RMS, total core bytes and `-O2` ns, and strictly better on at least one, using unrounded values. This is a numerical front, including diagnostics. Marginal timing wins can switch between runs. β, range semantics, maximum miss and portability are additional decision criteria.

λ, β and all crossings show **RMS / largest absolute error**. Max century RMS uses the 50 complete centuries. Seasons / other gives the two subset RMS values. Time is in seconds. Sizes are bytes. Timings are ns per `mdcSunEcliptic` call. The [build key](#build-key) explains each experiment.

| Build | λ ″ | Max century RMS λ ″ | β ″ | All crossings s | Seasons / other RMS s | Text + const B | Total B | O2 / Os ns |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| ★ Now | 1.561381 / 7.680080 | 3.10693 | 1.54405 / 9.55578 | 38.025 / 178.191 | 37.964 / 38.055 | 26484 + 9720 | 36204 | 341 / 368 |
| ★ Raw | 17.308619 / 82.124550 | 46.95586 | 94.43358 / 368.60604 | 417.912 / 1951.297 | 412.493 / 420.595 | 26440 + 9720 | 36160 | 313 / 334 |
| ★ Ab | 1.537282 / 7.492600 | 3.12286 | 1.54404 / 9.55647 | 37.434 / 169.954 | 37.428 / 37.437 | 26672 + 9720 | 36392 | 357 / 381 |
| ★ FixR | 1.536933 / 7.486531 | 3.12339 | 1.54405 / 9.55578 | 37.425 / 170.021 | 37.423 / 37.427 | 26516 + 9720 | 36236 | 481 / 535 |
| ★ FW | 1.552854 / 7.324152 | 3.10387 | 0.34090 / 1.42391 | 37.814 / 169.235 | 37.784 / 37.830 | 27080 + 9904 | 36984 | 262 / 279 |
| ★ FA | 1.528545 / 7.613612 | 3.08779 | 0.34090 / 1.42361 | 37.222 / 166.690 | 37.247 / 37.209 | 27084 + 9904 | 36988 | 261 / 280 |
| ★ Sec | 1.303087 / 5.945720 | 2.23297 | 1.54447 / 9.57009 | 31.749 / 124.187 | 31.617 / 31.815 | 26648 + 9816 | 36464 | 346 / 369 |
| Per | 1.508978 / 6.677857 | 3.02743 | 1.51552 / 8.85120 | 36.780 / 163.853 | 36.834 / 36.754 | 27644 + 10408 | 38052 | 381 / 414 |
| SP | 1.239716 / 5.144786 | 2.20907 | 1.51598 / 8.86482 | 30.220 / 126.833 | 30.292 / 30.183 | 27796 + 10504 | 38300 | 384 / 411 |
| ★ Plan | 0.660589 / 3.471935 | 0.95866 | 1.53311 / 9.27316 | 16.108 / 78.564 | 15.773 / 16.272 | 30088 + 11728 | 41816 | 489 / 499 |
| ★ Mix | 0.498165 / 2.753906 | 0.68005 | 1.50240 / 8.65154 | 12.149 / 66.966 | 12.332 / 12.056 | 31372 + 12504 | 43876 | 518 / 525 |
| ★ MixA | 0.419397 / 2.123840 | 0.45405 | 0.09474 / 0.39575 | 10.221 / 51.814 | 10.253 / 10.205 | 31972 + 12688 | 44660 | 436 / 433 |
| ★ V24 | 1.176065 / 5.678126 | 2.72410 | 1.52182 / 9.45676 | 28.752 / 141.472 | 28.293 / 28.979 | 26440 + 10376 | 36816 | 382 / 434 |
| ★ V72 | 1.044286 / 4.551931 | 2.47625 | 1.49412 / 8.64011 | 25.554 / 112.105 | 25.729 / 25.466 | 26440 + 11544 | 37984 | 537 / 578 |
| V200 | 1.045671 / 3.797221 | 2.62025 | 1.52164 / 8.68396 | 25.596 / 93.062 | 25.876 / 25.456 | 26440 + 14632 | 41072 | 898 / 918 |
| VFit | 0.340955 / 1.911569 | 0.38035 | 0.09477 / 0.39542 | 8.281 / 42.037 | 8.326 / 8.259 | 31820 + 13856 | 45676 | 561 / 574 |
| Full | 1.043629 / 3.730706 | 2.63823 | 1.51847 / 8.61304 | 25.552 / 90.594 | 25.722 / 25.466 | 26424 + 70192 | 96616 | 7760 / 8282 |
| H128 | 0.269170 / 0.633307 | 0.29481 | 0.01593 / 0.06333 | 6.551 / 14.210 | 6.876 / 6.382 | 29712 + 19168 | 48880 | 194 / 185 |
| G128 | 0.083971 / 0.414598 | 0.08777 | 0.01594 / 0.06269 | 2.044 / 8.312 | 2.208 / 1.958 | 29720 + 19168 | 48888 | 194 / 179 |
| ★ E96 | 0.093188 / 0.489878 | 0.09837 | 0.01768 / 0.06595 | 2.268 / 9.457 | 2.418 / 2.189 | 29876 + 17472 | 47348 | 413 / 692 |
| E128 | 0.080782 / 0.359865 | 0.08390 | 0.00587 / 0.02817 | 1.967 / 7.703 | 2.138 / 1.875 | 29876 + 19200 | 49076 | 427 / 716 |
| ★ S96 | 0.102058 / 0.636225 | 0.10695 | 0.02725 / 0.10890 | 2.483 / 10.586 | 2.624 / 2.409 | 28448 + 17456 | 45904 | 546 / 542 |
| ★ S112 | 0.089340 / 0.481325 | 0.09297 | 0.02582 / 0.09491 | 2.175 / 9.930 | 2.331 / 2.092 | 28448 + 18280 | 46728 | 618 / 609 |
| ★ S128 | 0.083708 / 0.413761 | 0.08747 | 0.01593 / 0.06334 | 2.038 / 8.243 | 2.202 / 1.951 | 28448 + 18984 | 47432 | 689 / 678 |
| ★ P128 | 0.083708 / 0.413766 | 0.08747 | 0.01593 / 0.06334 | 2.038 / 8.244 | 2.202 / 1.951 | 28576 + 19080 | 47656 | 379 / 383 |
| P192 | 0.077644 / 0.299586 | 0.07957 | 0.00685 / 0.02869 | 1.891 / 7.435 | 2.069 / 1.795 | 28576 + 21824 | 50400 | 516 / 512 |
| P256 | 0.076914 / 0.288283 | 0.07873 | 0.00294 / 0.01761 | 1.873 / 6.856 | 2.052 / 1.777 | 28580 + 24256 | 52836 | 641 / 640 |
| ★ D32 | 0.524973 / 2.485848 | 0.56546 | 0.09158 / 0.33337 | 12.774 / 55.911 | 12.801 / 12.761 | 29712 + 13840 | 43552 | 126 / 117 |
| ★ D64 | 0.166146 / 0.860244 | 0.17575 | 0.04508 / 0.16007 | 4.040 / 18.056 | 4.127 / 3.995 | 29564 + 15568 | 45132 | 141 / 132 |
| ★ D96 | 0.102058 / 0.636229 | 0.10695 | 0.02725 / 0.10890 | 2.483 / 10.585 | 2.624 / 2.409 | 29704 + 17552 | 47256 | 159 / 152 |
| ★ D128 | 0.083708 / 0.413766 | 0.08747 | 0.01593 / 0.06334 | 2.038 / 8.244 | 2.202 / 1.951 | 29704 + 19152 | 48856 | 178 / 173 |
| ★ D160 | 0.079139 / 0.333007 | 0.08084 | 0.00879 / 0.03440 | 1.927 / 7.525 | 2.102 / 1.834 | 29704 + 20560 | 50264 | 197 / 189 |
| ★ D192 | 0.077644 / 0.299587 | 0.07957 | 0.00685 / 0.02869 | 1.891 / 7.435 | 2.069 / 1.795 | 29704 + 22096 | 51800 | 216 / 209 |
| ★ D224 | 0.077151 / 0.297506 | 0.07914 | 0.00318 / 0.01890 | 1.879 / 6.943 | 2.058 / 1.783 | 29704 + 23184 | 52888 | 234 / 229 |
| D256 | 0.076914 / 0.288284 | 0.07873 | 0.00294 / 0.01761 | 1.873 / 6.856 | 2.052 / 1.777 | 29704 + 24528 | 54232 | 253 / 247 |
| ★ D320 | 0.076800 / 0.283819 | 0.07864 | 0.00205 / 0.01218 | 1.870 / 6.907 | 2.051 / 1.774 | 29704 + 26448 | 56152 | 286 / 276 |
| ★ D400 | 0.076580 / 0.282528 | 0.07843 | 0.00159 / 0.01007 | 1.865 / 6.859 | 2.045 / 1.768 | 29704 + 29328 | 59032 | 328 / 319 |
| D480 | 0.076567 / 0.281327 | 0.07840 | 0.00141 / 0.00946 | 1.865 / 6.819 | 2.045 / 1.768 | 29704 + 31888 | 61592 | 371 / 363 |
| F192 | 0.077644 / 0.299587 | 0.07957 | 0.00685 / 0.02869 | 1.891 / 7.435 | 2.069 / 1.795 | 29704 + 22096 | 51800 | 218 / 210 |
| ★ F256 | 0.076914 / 0.288284 | 0.07873 | 0.00294 / 0.01761 | 1.873 / 6.856 | 2.052 / 1.777 | 29704 + 24528 | 54232 | 252 / 246 |
| ★ X320 | 0.076626 / 0.278851 | 0.07788 | 0.00205 / 0.01074 | 1.866 / 6.750 | 2.047 / 1.769 | 30312 + 28864 | 59176 | 295 / 285 |
| X400 | 0.076542 / 0.277553 | 0.07776 | 0.00144 / 0.00747 | 1.864 / 6.666 | 2.044 / 1.767 | 30312 + 31648 | 61960 | 342 / 333 |
| ★ X480 | 0.076334 / 0.279181 | 0.07753 | 0.00108 / 0.00576 | 1.859 / 6.581 | 2.039 / 1.762 | 30312 + 34208 | 64520 | 374 / 371 |
| X560 | 0.076318 / 0.277100 | 0.07749 | 0.00081 / 0.00464 | 1.859 / 6.557 | 2.039 / 1.762 | 30312 + 36640 | 66952 | 419 / 409 |
| ★ Y256 | 0.076797 / 0.286255 | 0.07819 | 0.00283 / 0.01508 | 1.870 / 6.632 | 2.050 / 1.774 | 30312 + 26816 | 57128 | 265 / 254 |
| Y320 | 0.076626 / 0.278851 | 0.07788 | 0.00205 / 0.01074 | 1.866 / 6.750 | 2.047 / 1.769 | 30312 + 28864 | 59176 | 296 / 286 |
| ★ Y400 | 0.076542 / 0.277553 | 0.07776 | 0.00144 / 0.00747 | 1.864 / 6.666 | 2.044 / 1.767 | 30312 + 31648 | 61960 | 334 / 327 |
| Y480 | 0.076334 / 0.279181 | 0.07753 | 0.00108 / 0.00576 | 1.859 / 6.581 | 2.039 / 1.762 | 30312 + 34208 | 64520 | 382 / 369 |
| ★ Y560 | 0.076318 / 0.277100 | 0.07749 | 0.00081 / 0.00464 | 1.859 / 6.557 | 2.039 / 1.762 | 30312 + 36640 | 66952 | 415 / 410 |
| Y640 | 0.076311 / 0.275551 | 0.07747 | 0.00070 / 0.00439 | 1.859 / 6.496 | 2.039 / 1.761 | 30312 + 39328 | 69640 | 455 / 447 |
| Y720 | 0.076309 / 0.275673 | 0.07747 | 0.00069 / 0.00435 | 1.858 / 6.510 | 2.039 / 1.761 | 30312 + 41888 | 72200 | 510 / 501 |
| ★ C192 | 0.077576 / 0.304506 | 0.07928 | 0.00678 / 0.02719 | 1.889 / 7.523 | 2.068 / 1.793 | 30556 + 18144 | 48700 | 250 / 242 |
| ★ C256 | 0.076724 / 0.287495 | 0.07813 | 0.00283 / 0.01519 | 1.868 / 6.688 | 2.047 / 1.772 | 30556 + 19952 | 50508 | 295 / 286 |
| ★ C320 | 0.076555 / 0.279464 | 0.07782 | 0.00205 / 0.01097 | 1.864 / 6.831 | 2.044 / 1.768 | 30556 + 21232 | 51788 | 329 / 324 |
| ★ C480 | 0.076261 / 0.280593 | 0.07747 | 0.00108 / 0.00581 | 1.857 / 6.665 | 2.037 / 1.761 | 30556 + 24560 | 55116 | 415 / 409 |
| ★ C640 | 0.076243 / 0.278135 | 0.07739 | 0.00071 / 0.00432 | 1.857 / 6.587 | 2.037 / 1.760 | 30556 + 27760 | 58316 | 514 / 502 |
| ★ C720 | 0.076239 / 0.278181 | 0.07737 | 0.00070 / 0.00428 | 1.857 / 6.600 | 2.037 / 1.760 | 30556 + 29360 | 59916 | 559 / 549 |
| △ U96 | 0.067532 / 0.390072 | 0.07406 | 0.02725 / 0.10890 | 1.642 / 7.480 | 1.642 / 1.642 | 29704 + 17552 | 47256 | 426 / 480 |
| △ U256 | 0.008961 / 0.052237 | 0.01263 | 0.00294 / 0.01761 | 0.218 / 1.170 | 0.217 / 0.218 | 29704 + 24528 | 54232 | 521 / 570 |
| △ U320 | 0.007463 / 0.042914 | 0.01182 | 0.00205 / 0.01218 | 0.181 / 0.980 | 0.181 / 0.182 | 29704 + 26448 | 56152 | 551 / 615 |
| △ U400 | 0.006974 / 0.040052 | 0.01154 | 0.00159 / 0.01007 | 0.170 / 0.924 | 0.170 / 0.170 | 29704 + 29328 | 59032 | 594 / 654 |
| △ W320 | 0.005434 / 0.029584 | 0.00755 | 0.00205 / 0.01074 | 0.132 / 0.688 | 0.132 / 0.132 | 30312 + 28864 | 59176 | 559 / 611 |
| · W400 | 0.004075 / 0.021856 | 0.00602 | 0.00144 / 0.00747 | 0.099 / 0.531 | 0.099 / 0.099 | 30312 + 31648 | 61960 | 615 / 673 |
| △ W480 | 0.003386 / 0.021779 | 0.00540 | 0.00108 / 0.00576 | 0.082 / 0.526 | 0.082 / 0.082 | 30312 + 34208 | 64520 | 650 / 708 |
| △ W560 | 0.003005 / 0.018449 | 0.00490 | 0.00081 / 0.00464 | 0.073 / 0.432 | 0.073 / 0.073 | 30312 + 36640 | 66952 | 692 / 748 |
| △ Z256 | 0.007918 / 0.043789 | 0.01023 | 0.00283 / 0.01508 | 0.192 / 0.912 | 0.192 / 0.192 | 30312 + 26816 | 57128 | 532 / 592 |
| · Z320 | 0.005434 / 0.029584 | 0.00755 | 0.00205 / 0.01074 | 0.132 / 0.688 | 0.132 / 0.132 | 30312 + 28864 | 59176 | 565 / 624 |
| △ Z400 | 0.004075 / 0.021856 | 0.00602 | 0.00144 / 0.00747 | 0.099 / 0.531 | 0.099 / 0.099 | 30312 + 31648 | 61960 | 608 / 666 |
| △ K320 | 0.005642 / 0.028931 | 0.00778 | 0.00205 / 0.01097 | 0.137 / 0.697 | 0.137 / 0.137 | 30556 + 21232 | 51788 | 596 / 639 |

### Build key

- **Now** is the unchanged 51-row VSOP87 truncation with the shipped 7 β and 4 λ corrections. **Raw** bypasses both corrections. **Ab** applies −20.4898″/R to the reception longitude, **FixR** shifts the orbit by R/c using a first pass for R. **FW** replaces the frame as above with one Δψ evaluation. **FA** combines FW and Ab. The scalar and shifted-orbit experiments are angular diagnostics. Their returned ranges follow their respective evaluation epochs.
- **V24, V72, V200** add that many original VSOP87B angular rows to the 51. Rank unused rows by |A| times the RMS of tᵏ over −4 to +1 millennia. Bypass the old fits to avoid duplicating the restored terms. **Full** uses all 2,564 original L, B and R terms. Even the full series with the old apparent-place steps gives 1.044″ λ RMS at about 23× the call time.
- **Sec, Per, Plan** add separate least-squares fits of the remaining geometric error to the shipped model in the VSOP frame. Sec fits degrees 0–5 at zero frequency. Per uses n through 4n and the lunar D and F frequencies, degrees 5, 4, 3, 2, 3, 2, with n = 6283.0758499914 rad per millennium. Plan takes the next 32 distinct strong planetary frequencies, quadratic amplitudes for 12 and linear for 20. **SP** combines Sec and Per. **Mix** jointly fits all three. **MixA** adds the FA frame and aberration. **VFit** uses 48 extra original terms and fits all three afresh instead of the old corrections, also with FA. It achieves 0.341″ RMS within budget.
- **Numbered fits** below use the suffix as the number of frequencies including the secular polynomial. **H** fits geometric solar coordinates in the mean ecliptic of date and retains the fixed shift. **G** uses that form at reception with scalar aberration. **E** fits the geometric Sun seen from the Earth–Moon barycentre, adds the core Moon vector divided by 82.3005682214972 in the same frame and applies scalar aberration. The DE441 Earth already includes this wobble. Simply dropping the Moon costs 4.587″ λ RMS. Adding it to an Earth fit would count it twice. E128 improves on G128 by 0.0032″ RMS but more than doubles the runtime. D160 beats both.
- **D** fits the apparent direction before nutation. **S** uses the same fit with scalar library sine and cosine. **X** expands D with spectral peaks in the training residual. D, S and X use geometric range as controls. **F** and **Y** respectively refit D and X range to the light-time-retarded value used for semidiameter. **P** is the scalar C++17 version of F with polynomial trigonometry. **C** compresses Y's smaller coefficients to binary16, converting to float for arithmetic. F, Y, P and C retain apparent range. C720's distance residual against the retarded DE vector is 1.58 km RMS, peak 8.45 km on 2902-09-26, down from 4,021 km RMS over the entire interval.
- **U, W, Z and K** substitute the existing full 2000B once in D, X, Y and C respectively. Only the retarded-range versions are candidates for the current distance contract. None of the direct fits absorb nutation. A change to PN can be assessed independently.

### What buys the accuracy

The direct fit and **shared frequencies** give the best small, fast builds. A single time argument supplies both sine and cosine to three coordinates and to all orders of their amplitudes. Direct of-date coordinates also avoid reconstructing the true equator and rotating straight back out of it. With 128 frequencies, changing the fixed shift (H) to scalar aberration (G) cuts 0.269″ to 0.084″. Fitting the physical apparent direction (D) brings a small additional gain and keeps that correction out of the hot path. The earlier [table study](../21-nasa-sources.md) found even its 1″ full-domain Sun table needed 188,768 B of data alone. That exceeds this study's entire core budget. No shorter modern-only table was used.

C720 uses Clang vector extensions and half storage. Those timings apply to this arm64 build. P192 gives 0.07764″ and 1.891 s RMS at 50,400 B and 516 ns with ordinary scalar C++17. It is the fallback to test on platforms without those extensions. The probes keep the original Earth helper for `src/planets/apparent.cpp` and return a consistent apparent vector for `src/astro/eclipses.cpp`. Introducing the direct fit would separate those two paths. Eclipse, phase, sidereal and rise/set errors were outside PS. The old Earth helper gains no precision from the new apparent path.

## Method

### Reference and time

I used astronomical years, proleptic Gregorian, from −2000-01-01 inclusive to +3001-01-01 exclusive. This includes all of year 3000 as a separate partial century. The requested range follows the library's five millennia. [DE441](https://ssd.jpl.nasa.gov/planets/eph_export.html) spans JED −3100015.5 to 8000016.5 (−13200…+17191). The shared slice spans JD 979984.5 to 2828080.5. Extending beyond this task's years would extrapolate the core and its fit.

1. Evaluate daily at 00 h TT. At the geocentre convert TT to TDB with SOFA `iauDtdb`, using TT as the argument. Its maximum sampled correction is 1.84 ms. SOFA's nanosecond accuracy statement applies to 1950–2050. The calculation here is model-to-model agreement across the full domain.
2. Read ICRF positions and differentiated Chebyshev series with [the JPL reader](../../tools/planets/de441.py). Earth = EMB − geocentric Moon / (1 + EMRAT), likewise for velocity. Geometric direction comes from Sun(t) − Earth(t). For apparent direction iterate τ = |Sun(t−τ) − Earth(t)|/c three times starting from the geometric distance, c = 299792.458 km/s. Use that retarded vector's length for the apparent range. No solar self-deflection or topocentric corrections.
3. Apply SOFA `iauAb` with Earth's barycentric v/c and geometric solar range, then `iauEcm06` and add `iauNut00b` Δψ at reception. No other solar software is the reference. These are conventional model axes. The fit does not measure the physical accuracy of extrapolated precession or nutation thousands of years away.
4. Iterate UT = TT − model ΔT(UT) four times, then pass 86400 UT + 64 to the API, with UT in days from J2000. Measure β via the internal apparent result because the public API discards it. Check the public longitude and distance at every 113th valid grid index and at all 60,000 in-range event epochs for each build. Also check every in-range grid epoch for Now, C320, C720, Y320, Y640 and Z400. The API stops at +10 Julian centuries. The final 357 daily samples and final 12 event positions use the same internal path beyond that cutoff. All event *search starts* were valid.
5. For **every** multiple of 30°, bracket on consecutive unwrapped daily reference positions and polish by evaluating the DE441/SOFA chain at the trial TT, correcting by the bracket slope. The last reference residual was below 0.000002″. One arcsecond corresponds to 23.47–25.26 s on these brackets. For each probe call `mdcNextSunLongitude` 14 days before the reference event, capped at the public upper limit, and convert the result back to TT. Check independently with three slope corrections from the reference instant using the candidate longitude. Across the 69 builds the two RMS estimates agreed within 0.000001 s. The public search left below 0.000009″ at in-domain answers.
6. **ΔT separately.** The same bridge on both sides keeps clock bias out of position and event residuals. Converting the paired event differences to model UT changes them by at most 0.00015 s for Now, 0.000021 s for C720. For a civil-clock example, on 2026-01-01 the model adds 75.051 s. TT−UTC was 69.184 s from [IERS Bulletin C](https://datacenter.iers.org/data/latestVersion/16_BULLETIN_C16.txt) and TT−TAI = 32.184 s. A UTC input treated this way advances the argument by 5.87 s, making a predicted UTC crossing about that much early. This remains after the orbit improves. No historical or future UTC accuracy is inferred.

### Fit and implementation

Use 182,658 training epochs at a 10-day spacing beginning 0.371 day after the start. All daily test epochs are disjoint, as are the independent crossing solves. Both grids sample the same ephemeris and interval. They test interpolation and end behavior, with no out-of-range claim. The variants were compared on the daily grid, so selection is not blind.

With t in TT Julian millennia and x = (t + 1.5)/2.501, subtract 4.895 + 6283.32t radians from λ and wrap. Fit this residual, β and R−1 in scaled units as sums of polynomial multiples of cos(ωt) and sin(ωt). Solve linear least squares in Legendre polynomials of x, convert to powers for Horner evaluation. The angular targets include light time and aberration in direct fits, with Δψ added only at runtime.

- Start with 480 frequencies from the [VSOP87B Earth series](https://cdsarc.cds.unistra.fr/viz-bin/cat/VI/81), forcing the main harmonics and representing tight clusters by one frequency with varying amplitudes. Degrees range from zero to six. Fit jointly, rank by weighted coefficient energy with L, B and R weights 1, 0.55 and 0.14, then solve again on the selected set. The weights prioritize longitude while protecting latitude and range. The compact scalar head uses double precision for zero frequency, degree above four or a coefficient above eight scaled units.
- X and derivatives also admit 240 separate peaks from a zero-padded Fourier transform of the training λ residual between 60 and 45,000 radians per millennium, below the training Nyquist frequency. Refit together with the original terms, with 10⁻⁶ added to the unnormalized Gram diagonal. C320 selects 23 of the new frequencies, C720 all 240. The range refit keeps the angular basis fixed.
- For smaller terms trim trailing orders below 0.001 scaled units (0.00025 for the expanded set, with the axis weights in [direct.py](../23-probes/PS/direct.py)). Group by degree, reduce phase in double and evaluate degree 10/11 cosine/sine polynomials in four float lanes on [−π, π]. Every reported residual uses the compiled, rounded evaluator. Packing can slightly lower end RMS by cancellation with the fixed nutation residual. Treat tiny differences as ties in practice.

### Cost

Apple clang 21.0.0, arm64 M4 Max. Use the complete copied `MDC_CORE_SRCS` list, `clang++ -std=c++17 -Os -ffunction-sections -fdata-sections -Wl,-dead_strip -shared`, then `size -m`. I count `__text` and both `__const` sections, excluding segment padding. The `__DATA_CONST` share of the latter is 304 B except V24 and VFit (384), V72 (400), V200 (416) and Full (464). Now is 26,484 + 9,416 + 304 B. The [study README](README.md) records 26,872 + 9,392 B and 305 ns for the baseline. Rebuilt denominators keep toolchains and counting consistent. The existing full 2000B table stays linked in every dylib. Generated fit data and code are counted. The measurement harness and reference are excluded.

For the [performance method](../../docs/performance.md) I used the Sun row extracted from [bench.cpp](../../tests/bench/bench.cpp), direct linking, no LTO, the same running sink and 2,000-call warmup. Each timing is the median of three runs of best-of-seven × 20,000 calls starting at engine second 820454464 with a 0.027321582 day stride. Closing baseline 325 / 349 ns versus initial 341 / 368 ns. Treat differences below about 10% cautiously. This study uses approximately 2× each of combined core bytes and latency, with both optimization levels shown. No WASM or mobile runtime is implied.

## Reproduction

The [probe sources](../23-probes/PS/) generate copies in the PS scratch directory. From the repository root, with Python, NumPy 2.4.2, Apple clang and the shared DE file, run

```sh
p=_analysis/23-probes/PS
for script in setup truth rangefit fit extra study verify results
do
    python3 -B "$p/$script.py" || break
done
```

`PS_OUT` and `PS_DE` default to the README scratch locations. Setup checks hashes and reuses cached files. The code creates the alternative solar translation units in the scratch copy of `src/sun/`. After setup and fitting, `python3 -B "$p/direct.py" run C720 C320` rebuilds and checks just the two highlighted solar models. Run `python3 -B "$p/events.py" C720 C320` for the public event checks and `python3 -B "$p/build.py" C720 C320` for their timings. Each `.api` file contains century and era statistics including the seasonal split. The `.cost` and `.size` files retain individual runs and section sizes. `results.py` generates `table.md`, `stages.md` and `cases.md` there. Rerunning on the same machine can change front membership for close timings.

- [JPL linux_m13000p17000.441](https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/linux_m13000p17000.441), shared download dated 2026-12-16, byte range 1019848688–1490189119 inclusive, 470,340,432 B, SHA-256 `e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b`. [Slice instructions](../../tools/planets/README.md).
- [IAU SOFA ANSI C 2023-10-11](https://www.iausofa.org/2023-10-11c), [tarball](https://www.iausofa.org/s/sofa_c-20231011tar.gz) fetched 2026-12-17, 3,055,571 B, SHA-256 `d9c10833cae8b4d9361a0ffda31ec361fd1262362025bec4d4e51a880150ace2`. SOFA's own `t_sofa_c` passed.
- [CDS VI/81, VSOP87B.ear](https://vizier.cfa.harvard.edu/ftp/cats/6/81/VSOP87B.ear), fetched 2026-12-17, 343,406 B, SHA-256 `30a05a74b8bf65aeffffea7d329934b648dfbe186a06f6cce12b0d9403f896bb`. Source for candidate terms only.
- [IERS Bulletin C 72 snapshot](../19-data-provenance/data-provenance-src/sources/positions/iers-bulletin-c-72.txt), read 2026-12-03 from the bulletin URL above. The local copy including the provenance line is 1,689 B, SHA-256 `2c6f3646dd19ba9a7d848c11478a3c451f8f504dbc7b74c5c184ce476e3c6039`.

## Century results

**Reading the blocks.** Start is the inclusive astronomical year. Each row covers 100 years except 3000, which covers that one year. All pools the entire grid. Angular columns are arcseconds, event columns seconds. Each group gives signed mean, RMS about zero, signed largest absolute residual and its TT date. Positive means east, north or late. Dates for events refer to the reference crossing. Tiny signed values may round to zero.

**N for every build and budget component.** All uses 1,826,578 daily positions and 60,012 crossings. Each full century has 36,524 positions (36,525 if Start is divisible by 400) and 1,200 crossings including 400 seasons. Year 3000 has 365 positions and 12 crossings including 4 seasons. The two final lines of each build split the pooled events into 20,004 seasons and 40,008 other sign changes.

**Sampling of extrema.** The crossing list is exhaustive. Angular maxima below are daily sample maxima. An extra check at half-hour intervals within ±1 day of each century's two daily angular peaks, 9,894 epochs per checked build, found |λ| up to 7.68030″ for Now (−1986-05-07), 0.27962″ for C720 (0569-03-14) and 0.02192″ for Z400 (2994-10-23). Those local scans are separate from the common grid and give no continuous-time bound.

### Signed budget by century

Reference light time and aberration are physical shifts. The remaining stage errors use the allocation defined above. For an identically zero component the date is the first tied sample. The final budget block shows λ alone for the scalar correction residual and for replacing Earth by the uncorrected EMB.

<details>
<summary>Orbit</summary>

```text
Start        λ mean       RMS      peak        date       β mean       RMS      peak        date
  All   0.0618445  1.5285318 -7.6176306 -1390-04-07   0.0009077  0.3408993  1.4238804 -1901-06-30
-2000   2.4364119  2.8402084  6.9264950 -1986-05-07   0.0137452  0.5666733  1.4238804 -1901-06-30
-1900   2.3668396  2.7418003  7.1626205 -1858-01-02   0.0061184  0.5454917  1.3885127 -1877-07-06
-1800   0.9002853  1.7543713  5.3976275 -1763-12-21   0.0024427  0.5325841  1.2816877 -1704-11-05
-1700  -0.1128225  1.3217826 -4.3368932 -1674-07-18   0.0035611  0.5138469 -1.2803935 -1654-09-10
-1600  -1.0453880  1.7142530 -4.9687260 -1502-07-27  -0.0037268  0.5116756  1.3031182 -1524-02-24
-1500  -2.3102426  2.6299766 -6.8677452 -1438-03-25  -0.0017331  0.4913796  1.2565629 -1476-03-01
-1400  -2.2109688  2.5326311 -7.6176306 -1390-04-07  -0.0036766  0.4805573  1.2226269 -1321-03-03
-1300  -2.8633168  3.0870419 -6.5956153 -1280-12-11  -0.0055955  0.4650463  1.2986487 -1218-11-08
-1200  -2.2405920  2.5597343 -6.3093456 -1107-03-30  -0.0073435  0.4541020 -1.2446462 -1192-09-10
-1100  -1.7441152  2.0646546 -6.3453979 -1059-04-03  -0.0053635  0.4361907  1.1387360 -1039-11-25
-1000  -1.3864615  1.8143379 -5.6829039  -949-12-08  -0.0076453  0.4325510 -1.1120627  -909-05-14
 -900  -0.0766397  1.1235207  3.7815048  -862-02-02  -0.0071546  0.4131286  1.0851420  -859-03-26
 -800  -0.0327283  1.1330820  3.9920946  -707-02-04  -0.0024389  0.4048246  1.1457958  -732-11-14
 -700   1.1517910  1.6398690  5.0042506  -611-01-23  -0.0050938  0.3903613  1.0946560  -684-11-11
 -600   1.3863764  1.7821084  4.9119811  -595-01-25  -0.0028247  0.3843221  1.1057556  -553-11-27
 -500   1.8152026  2.1177256  5.4361271  -401-09-24  -0.0009395  0.3654023 -1.0131229  -483-01-28
 -400   2.3273152  2.5240414  5.5356320  -400-01-31  -0.0023148  0.3645765  1.0478075  -373-03-28
 -300   1.9043972  2.1184488  4.7813547  -229-02-04  -0.0007472  0.3458807  0.9742954  -246-11-16
 -200   2.2935110  2.4710624  5.8780633  -197-02-06   0.0012121  0.3403566  0.9699295  -115-12-01
 -100   1.3859522  1.6658122  4.5111125  -089-02-15   0.0004021  0.3278866  1.0999086  -067-12-07
    0   1.0913904  1.3950849  4.5940326  0078-01-28   0.0025441  0.3237999  0.9132658  0005-11-28
  100   0.3741184  1.0191284  3.8084780  0110-02-01   0.0038886  0.3077353  0.9378969  0113-03-28
  200  -0.5781481  0.9851810 -3.4987094  0202-12-13   0.0039477  0.3057873 -0.8430249  0290-10-10
  300  -0.6626649  1.0442698 -3.5058515  0378-10-06   0.0047112  0.2944996 -0.8597180  0314-09-25
  400  -1.4601180  1.6605543 -4.0882318  0425-08-03   0.0057060  0.2828760  0.9491890  0419-12-08
  500  -1.1254284  1.3627629 -3.5490912  0583-01-11   0.0050803  0.2776842 -0.7833978  0537-02-03
  600  -1.1017253  1.3271083 -4.1095432  0662-05-15   0.0053924  0.2702628  0.7671105  0638-12-15
  700  -0.8262592  1.1362662 -4.4194075  0709-05-09   0.0063029  0.2603722  0.7571331  0710-12-08
  800  -0.2238522  0.7314837 -2.7114541  0820-01-12   0.0042470  0.2554346  0.7753873  0881-12-07
  900  -0.2224649  0.7334688 -2.8498122  0914-01-17   0.0057237  0.2533577 -0.8388064  0979-10-17
 1000   0.3541807  0.7633714  2.6379305  1050-02-27   0.0034539  0.2396317  0.7277031  1084-12-29
 1100   0.1848101  0.7114077 -2.7394375  1151-01-08   0.0047315  0.2440301  0.7117190  1196-12-05
 1200   0.4104409  0.7909651  2.9300372  1293-02-17   0.0033495  0.2332246  0.7539958  1264-04-29
 1300   0.3218865  0.7119051  2.5179605  1325-02-19   0.0030624  0.2329081 -0.6869217  1393-10-24
 1400   0.2657390  0.6782886  2.4037205  1471-10-06   0.0029746  0.2233441 -0.7359797  1465-10-17
 1500   0.2905600  0.6693060  2.4664957  1536-01-29   0.0005197  0.2336182 -0.7067461  1596-11-15
 1600   0.1793408  0.6204099  2.7851817  1656-01-16   0.0008858  0.2167165 -0.6474731  1644-11-20
 1700   0.1270173  0.6077623  2.2188547  1781-12-10  -0.0017832  0.2304918 -0.6726632  1772-06-29
 1800   0.0371396  0.6126888  2.2380850  1861-01-04  -0.0008514  0.2255023  0.6840070  1822-04-29
 1900  -0.1284130  0.5976345 -2.1772172  1962-09-26  -0.0042274  0.2289596 -0.6845921  1927-10-16
 2000  -0.2326461  0.6303049 -2.3832526  2003-02-15  -0.0011520  0.2213652 -0.7537041  2082-11-26
 2100  -0.2526140  0.6290073 -2.2015147  2117-10-28  -0.0020645  0.2291943 -0.7411016  2130-11-20
 2200  -0.2789972  0.6488943 -2.6789000  2240-03-06  -0.0031251  0.2139991 -0.6443488  2238-01-07
 2300   0.0334924  0.5973562  2.5673117  2335-01-25   0.0003021  0.2255470  0.6424102  2308-05-25
 2400   0.2090625  0.6411583  2.8559351  2461-01-01  -0.0025548  0.2209868  0.6669042  2415-06-15
 2500   0.4584619  0.7867706  3.1687527  2540-02-10  -0.0002265  0.2259440 -0.6961378  2592-12-17
 2600   0.7387391  0.9667479  3.4026203  2697-12-23   0.0012726  0.2213677 -0.6785230  2616-12-17
 2700   0.5143701  0.8164211  2.7895232  2777-02-28   0.0042842  0.2396961 -0.8090295  2748-01-16
 2800   0.6215269  0.9016956  2.8206320  2856-04-23   0.0057421  0.2319469  0.6649914  2877-06-30
 2900   0.0291488  0.6870314  2.5741805  2903-01-08   0.0125374  0.2606909  0.8444310  2973-07-15
 3000  -0.0094151  0.5777416 -1.8989478  3000-12-30  -0.0163172  0.1953537  0.4046848  3000-07-11
```

</details>

<details>
<summary>Frame</summary>

```text
Start        λ mean       RMS      peak        date       β mean       RMS      peak        date
  All   0.0380816  0.0861493  0.3644715 -2000-01-14   0.0112101  1.4993929  8.5515528 -2000-03-12
-2000   0.3355818  0.3359787  0.3644715 -2000-01-14   0.1043293  5.6188500  8.5515528 -2000-03-12
-1900   0.2829108  0.2832632  0.3079338 -1900-01-07   0.0870358  4.8171753  7.3450255 -1900-03-13
-1800   0.2374300  0.2377418  0.2590335 -1800-01-01   0.0722615  4.1130274  6.2837990 -1800-03-13
-1700   0.1983147  0.1985896  0.2168699 -1700-01-01   0.0596708  3.4967470  5.3531544 -1700-03-14
-1600   0.1648157  0.1650572  0.1806721 -1600-01-01   0.0490124  2.9593270  4.5404904 -1600-03-13
-1500   0.1362543  0.1364656  0.1497597 -1500-01-12   0.0399432  2.4925885  3.8330459 -1500-03-13
-1400   0.1120170  0.1122011  0.1234590 -1400-01-08   0.0323707  2.0888263  3.2200288 -1400-03-14
-1300   0.0915507  0.0917105  0.1011995 -1300-01-02   0.0260426  1.7410863  2.6908545 -1300-03-14
-1200   0.0743584  0.0744965  0.0824517 -1200-01-01   0.0208163  1.4429624  2.2362277 -1200-03-14
-1100   0.0599966  0.0601153  0.0667321 -1100-01-01   0.0164774  1.1886739  1.8474737 -1100-03-14
-1000   0.0480700  0.0481716  0.0536534 -1000-01-13   0.0129473  0.9728699  1.5167174 -1000-03-15
 -900   0.0382272  0.0383135  0.0428292  -900-01-08   0.0100809  0.7907583  1.2368809  -900-03-15
 -800   0.0301581  0.0302312  0.0339227  -800-01-03   0.0077799  0.6379863  1.0014214  -800-03-15
 -700   0.0235902  0.0236516  0.0266467  -700-01-01   0.0059320  0.5106656  0.8046068  -700-03-15
 -600   0.0182849  0.0183361  0.0207463  -600-01-01   0.0044755  0.4052670  0.6411064  -600-03-16
 -500   0.0140343  0.0140768  0.0159986  -500-01-13   0.0033372  0.3186655  0.5063265  -500-03-16
 -400   0.0106587  0.0106936  0.0122143  -400-01-08   0.0024569  0.2480738  0.3960157  -400-03-15
 -300   0.0080032  0.0080317  0.0092232  -300-01-01   0.0017797  0.1910379  0.3065297  -300-03-16
 -200   0.0059358  0.0059588  0.0068816  -200-01-01   0.0012705  0.1453818  0.2345635  -200-03-16
 -100   0.0043439  0.0043623  0.0050689  -100-01-01   0.0008914  0.1092123  0.1772792  -100-03-17
    0   0.0031331  0.0031477  0.0036821  0000-01-13   0.0006144  0.0808797  0.1321602  0000-03-16
  100   0.0022243  0.0022357  0.0026343  0100-01-07   0.0004134  0.0589635  0.0970540  0100-03-17
  200   0.0015521  0.0015608  0.0018538  0200-01-02   0.0002721  0.0422410  0.0700906  0200-03-17
  300   0.0010627  0.0010694  0.0012810  0300-01-01   0.0001744  0.0296765  0.0496862  0300-03-18
  400   0.0007128  0.0007178  0.0008676  0400-01-01   0.0001086  0.0203968  0.0344935  0400-03-17
  500   0.0004674  0.0004711  0.0005752  0500-01-12   0.0000651  0.0136754  0.0233892  0500-03-18
  600   0.0002991  0.0003017  0.0003724  0600-01-07   0.0000376  0.0089126  0.0154394  0600-03-18
  700   0.0001865  0.0001883  0.0002351  0700-01-01   0.0000207  0.0056220  0.0098826  0700-03-19
  800   0.0001131  0.0001143  0.0001444  0800-01-01   0.0000108  0.0034138  0.0061033  0800-03-18
  900   0.0000667  0.0000675  0.0000862  0900-01-01   0.0000053  0.0019821  0.0036141  0900-03-19
 1000   0.0000383  0.0000388  0.0000501  1000-01-11   0.0000024  0.0010905  0.0020354  1000-03-19
 1100   0.0000215  0.0000218  0.0000284  1100-01-05   0.0000010  0.0005619  0.0010786  1100-03-20
 1200   0.0000120  0.0000122  0.0000158  1200-01-01   0.0000003  0.0002667  0.0005299  1200-03-19
 1300   0.0000067  0.0000068  0.0000088  1300-01-01   0.0000001  0.0001140  0.0002364  1300-03-19
 1400   0.0000038  0.0000038  0.0000049  1400-01-01   0.0000000  0.0000422  0.0000927  1400-03-20
 1500   0.0000022  0.0000022  0.0000028  1500-01-01   0.0000000  0.0000128  0.0000303  1500-03-19
 1600   0.0000012  0.0000012  0.0000016  1600-01-01  -0.0000000  0.0000027  0.0000074  1600-03-17
 1700   0.0000006  0.0000007  0.0000009  1700-01-03   0.0000000  0.0000003  0.0000009  1700-03-13
 1800   0.0000003  0.0000003  0.0000004  1800-01-03   0.0000000  0.0000001  0.0000002  1831-09-06
 1900   0.0000001  0.0000001  0.0000001  1900-01-01   0.0000000  0.0000001 -0.0000002  1900-02-18
 2000  -0.0000000  0.0000000 -0.0000000  2055-11-12  -0.0000000  0.0000001 -0.0000003  2099-07-27
 2100   0.0000000  0.0000000  0.0000001  2199-12-03  -0.0000000  0.0000003 -0.0000007  2199-08-01
 2200   0.0000002  0.0000002  0.0000003  2299-12-11  -0.0000000  0.0000009 -0.0000022  2299-08-28
 2300   0.0000005  0.0000005  0.0000007  2399-12-25  -0.0000001  0.0000037 -0.0000090  2399-09-16
 2400   0.0000009  0.0000009  0.0000012  2499-12-18  -0.0000002  0.0000140 -0.0000323  2499-09-22
 2500   0.0000015  0.0000015  0.0000019  2599-12-31  -0.0000005  0.0000435 -0.0000944  2599-09-25
 2600   0.0000024  0.0000024  0.0000028  2699-12-31  -0.0000012  0.0001145 -0.0002361  2699-09-26
 2700   0.0000034  0.0000034  0.0000039  2799-12-30  -0.0000028  0.0002645 -0.0005235  2799-09-27
 2800   0.0000044  0.0000044  0.0000049  2899-07-26  -0.0000059  0.0005525 -0.0010578  2899-09-27
 2900   0.0000050  0.0000050  0.0000051  2963-06-30  -0.0000117  0.0010660 -0.0019853  2999-09-27
 3000   0.0000050  0.0000050  0.0000050  3000-01-14  -0.0000160  0.0014105 -0.0019972  3000-09-27
```

</details>

<details>
<summary>Geometric sum</summary>

```text
Start        λ mean       RMS      peak        date       β mean       RMS      peak        date
  All   0.0999261  1.5373697 -7.4966179 -1390-04-07   0.0121178  1.5440528  9.5557832 -1992-03-06
-2000   2.7719937  3.1335582  7.2824385 -1986-05-07   0.1180746  5.6171771  9.5557832 -1992-03-06
-1900   2.6497504  2.9898086  7.4491185 -1858-01-02   0.0931542  4.8318880  8.2469340 -1879-03-12
-1800   1.1377154  1.8911854  5.6398810 -1763-12-21   0.0747042  4.1720537  7.3470232 -1791-03-06
-1700   0.0854922  1.3201780  4.2357035 -1679-02-04   0.0632319  3.5578862 -6.4124547 -1678-09-11
-1600  -0.8805723  1.6220205 -4.8185607 -1502-07-27   0.0452856  3.0594750 -5.6023847 -1595-09-10
-1500  -2.1739883  2.5114644 -6.7348453 -1438-03-25   0.0382102  2.5932558  4.9282547 -1500-03-04
-1400  -2.0989518  2.4355800 -7.4966179 -1390-04-07   0.0286941  2.1903627  4.3614803 -1393-03-13
-1300  -2.7717662  3.0025141 -6.4986164 -1280-12-11   0.0204470  1.8437582 -3.7536293 -1287-09-12
-1200  -2.1662336  2.4942399 -6.2416283 -1107-03-30   0.0134728  1.5329741 -3.4340838 -1192-09-10
-1100  -1.6841186  2.0143416 -6.2843501 -1059-04-03   0.0111139  1.2882208  2.8210843 -1078-03-17
-1000  -1.3383914  1.7771599 -5.6351332  -949-12-08   0.0053019  1.0624159 -2.5139596  -989-09-18
 -900  -0.0384125  1.1213031  3.8207305  -862-02-02   0.0029263  0.9027683  2.2325961  -883-03-18
 -800  -0.0025701  1.1323740  4.0191935  -707-02-04   0.0053409  0.7583015  1.9025361  -787-03-16
 -700   1.1753812  1.6561572  5.0255801  -611-01-23   0.0008382  0.6409578 -1.8153564  -682-09-17
 -600   1.4046613  1.7964477  4.9324595  -595-01-25   0.0016508  0.5684466 -1.5846799  -599-09-27
 -500   1.8292369  2.1296077  5.4483507  -401-09-24   0.0023977  0.4725423 -1.3278372  -479-09-24
 -400   2.3379738  2.5339150  5.5478433  -400-01-31   0.0001420  0.4395529  1.4102426  -373-03-28
 -300   1.9124004  2.1256427  4.7888539  -229-02-04   0.0010325  0.3908773 -1.2108160  -284-09-25
 -200   2.2994468  2.4765728  5.8848811  -197-02-06   0.0024826  0.3669108 -1.1242321  -196-09-17
 -100   1.3902961  1.6694899  4.5160078  -089-02-15   0.0012935  0.3506637 -1.1208585  -065-10-04
    0   1.0945236  1.3975369  4.5968713  0078-01-28   0.0031585  0.3375277 -0.9744691  0007-10-07
  100   0.3763427  1.0200363  3.8110226  0110-02-01   0.0043020  0.3196281  1.0294117  0113-03-28
  200  -0.5765961  0.9842815 -3.4968756  0202-12-13   0.0042198  0.3126741 -0.8912961  0290-10-10
  300  -0.6616022  1.0436187 -3.5049073  0378-10-06   0.0048856  0.2991182 -0.9067822  0314-09-25
  400  -1.4594052  1.6599324 -4.0874491  0425-08-03   0.0058145  0.2846384  0.9432061  0419-12-08
  500  -1.1249609  1.3623706 -3.5486895  0583-01-11   0.0051454  0.2782633  0.7851885  0599-04-06
  600  -1.1014262  1.3268622 -4.1092628  0662-05-15   0.0054300  0.2706615  0.7661089  0638-12-15
  700  -0.8260728  1.1361240 -4.4191826  0709-05-09   0.0063235  0.2602667  0.7581475  0778-04-30
  800  -0.2237392  0.7314499 -2.7113236  0820-01-12   0.0042578  0.2556978  0.7745440  0881-12-07
  900  -0.2223982  0.7334469 -2.8497321  0914-01-17   0.0057290  0.2534816 -0.8408883  0979-10-17
 1000   0.3542190  0.7633888  2.6379683  1050-02-27   0.0034563  0.2397108  0.7278989  1084-12-29
 1100   0.1848316  0.7114134 -2.7394164  1151-01-08   0.0047325  0.2441025  0.7115744  1196-12-05
 1200   0.4104528  0.7909710  2.9300464  1293-02-17   0.0033498  0.2332422  0.7542402  1264-04-29
 1300   0.3218932  0.7119083  2.5179681  1325-02-19   0.0030625  0.2329207 -0.6870054  1393-10-24
 1400   0.2657428  0.6782900  2.4037238  1471-10-06   0.0029747  0.2233490 -0.7360211  1465-10-17
 1500   0.2905622  0.6693070  2.4664980  1536-01-29   0.0005197  0.2336196 -0.7067505  1596-11-15
 1600   0.1793420  0.6204102  2.7851829  1656-01-16   0.0008858  0.2167170 -0.6474747  1644-11-20
 1700   0.1270179  0.6077624  2.2188552  1781-12-10  -0.0017832  0.2304919 -0.6726632  1772-06-29
 1800   0.0371399  0.6126888  2.2380852  1861-01-04  -0.0008514  0.2255022  0.6840069  1822-04-29
 1900  -0.1284130  0.5976344 -2.1772172  1962-09-26  -0.0042273  0.2289596 -0.6845920  1927-10-16
 2000  -0.2326461  0.6303049 -2.3832526  2003-02-15  -0.0011520  0.2213652 -0.7537040  2082-11-26
 2100  -0.2526140  0.6290073 -2.2015147  2117-10-28  -0.0020645  0.2291943 -0.7411015  2130-11-20
 2200  -0.2789970  0.6488942 -2.6788998  2240-03-06  -0.0031251  0.2139991 -0.6443479  2238-01-07
 2300   0.0334929  0.5973562  2.5673121  2335-01-25   0.0003021  0.2255474  0.6424104  2308-05-25
 2400   0.2090634  0.6411586  2.8559360  2461-01-01  -0.0025550  0.2209873  0.6669043  2415-06-15
 2500   0.4584635  0.7867715  3.1687541  2540-02-10  -0.0002269  0.2259470 -0.6961470  2592-12-17
 2600   0.7387414  0.9667497  3.4026232  2697-12-23   0.0012714  0.2213708 -0.6785369  2616-12-17
 2700   0.5143735  0.8164233  2.7895269  2777-02-28   0.0042814  0.2396772 -0.8089023  2748-01-16
 2800   0.6215313  0.9016986  2.8206365  2856-04-23   0.0057362  0.2318725  0.6649039  2877-06-30
 2900   0.0291538  0.6870316  2.5741854  2903-01-08   0.0125257  0.2603770  0.8438730  2973-07-15
 3000  -0.0094101  0.5777415 -1.8989427  3000-12-30  -0.0163332  0.1945321  0.4041752  3000-07-11
```

</details>

<details>
<summary>Reference light time</summary>

```text
Start        λ mean       RMS      peak        date       β mean       RMS      peak        date
  All  -0.0000623  0.0062123 -0.0113899 -1595-09-08  -0.0000000  0.0001588 -0.0003244 -1954-11-01
-2000  -0.0000692  0.0062101 -0.0111430 -1952-07-23   0.0000021  0.0001729 -0.0003244 -1954-11-01
-1900  -0.0000481  0.0061869 -0.0108624 -1833-08-10  -0.0000022  0.0001711  0.0003233 -1853-06-07
-1800  -0.0000843  0.0062256 -0.0113233 -1774-08-01   0.0000009  0.0001719  0.0003163 -1734-02-19
-1700  -0.0000380  0.0061822 -0.0108783 -1633-06-09   0.0000009  0.0001700  0.0003194 -1675-03-15
-1600  -0.0000892  0.0062116 -0.0113899 -1595-09-08  -0.0000046  0.0001706  0.0003099 -1557-12-05
-1500  -0.0000368  0.0062339 -0.0112689 -1416-10-15   0.0000086  0.0001720 -0.0003210 -1455-02-25
-1400  -0.0000792  0.0061910 -0.0108210 -1357-10-10  -0.0000101  0.0001698 -0.0003076 -1396-03-20
-1300  -0.0000564  0.0062227 -0.0111458 -1276-07-26   0.0000093  0.0001688 -0.0003202 -1278-12-07
-1200  -0.0000544  0.0062108 -0.0108069 -1157-08-12  -0.0000055  0.0001669  0.0003131 -1177-07-09
-1100  -0.0000875  0.0062226 -0.0112947 -1098-08-05  -0.0000015  0.0001664  0.0003157 -1058-04-01
-1000  -0.0000265  0.0062249 -0.0113540  -919-09-12   0.0000086  0.0001680  0.0003132  -999-04-13
 -900  -0.0001027  0.0062161 -0.0108510  -860-09-03  -0.0000133  0.0001685  0.0003133  -880-01-06
 -800  -0.0000257  0.0062033 -0.0112564  -741-09-20   0.0000148  0.0001667 -0.0003078  -779-03-31
 -700  -0.0000861  0.0062286 -0.0109304  -682-09-10  -0.0000123  0.0001656 -0.0003083  -601-01-11
 -600  -0.0000575  0.0062338 -0.0110885  -562-10-28   0.0000055  0.0001638 -0.0002981  -542-02-05
 -500  -0.0000473  0.0062047 -0.0110296  -422-08-08   0.0000029  0.0001627 -0.0003039  -483-10-02
 -400  -0.0000931  0.0062378 -0.0108574  -303-08-19  -0.0000093  0.0001646  0.0003056  -382-05-01
 -300  -0.0000230  0.0061963 -0.0110357  -243-09-15   0.0000132  0.0001633  0.0003068  -204-02-03
 -200  -0.0001034  0.0062147 -0.0109430  -185-08-05  -0.0000133  0.0001625  0.0002997  -145-03-28
 -100  -0.0000315  0.0062251 -0.0110889  -006-09-12   0.0000085  0.0001620  0.0003060  -086-05-02
    0  -0.0000783  0.0061935 -0.0110775  0053-09-04  -0.0000023  0.0001602  0.0003035  0092-02-03
  100  -0.0000600  0.0062222 -0.0110431  0172-09-19  -0.0000025  0.0001601 -0.0002974  0193-11-03
  200  -0.0000491  0.0062111 -0.0111423  0232-10-12   0.0000067  0.0001599  0.0002913  0269-11-11
  300  -0.0000863  0.0061971 -0.0109580  0351-10-29  -0.0000077  0.0001585 -0.0002982  0371-08-19
  400  -0.0000372  0.0062047 -0.0111324  0410-10-21   0.0000048  0.0001587  0.0002927  0412-08-26
  500  -0.0000893  0.0062064 -0.0110286  0589-11-27  -0.0000019  0.0001581  0.0003020  0590-05-31
  600  -0.0000375  0.0061903 -0.0111401  0669-08-14   0.0000003  0.0001565  0.0002927  0650-01-25
  700  -0.0000805  0.0062128 -0.0110418  0729-09-08   0.0000007  0.0001571  0.0003036  0768-03-06
  800  -0.0000495  0.0062033 -0.0112509  0848-09-22   0.0000005  0.0001562  0.0002904  0886-11-27
  900  -0.0000692  0.0061917 -0.0111799  0907-09-16  -0.0000035  0.0001553  0.0002961  0946-08-04
 1000  -0.0000651  0.0062284 -0.0112503  1086-10-24   0.0000049  0.0001559 -0.0002874  1047-09-23
 1100  -0.0000494  0.0061866 -0.0109785  1167-08-10  -0.0000035  0.0001534 -0.0002895  1165-12-09
 1200  -0.0000855  0.0062092 -0.0111160  1265-11-30   0.0000008  0.0001536  0.0002892  1266-07-01
 1300  -0.0000317  0.0062226 -0.0111502  1345-08-18   0.0000038  0.0001542  0.0002865  1385-03-24
 1400  -0.0000984  0.0061985 -0.0109147  1443-12-10  -0.0000098  0.0001536  0.0002943  1444-11-27
 1500  -0.0000295  0.0062251 -0.0112293  1524-09-26   0.0000125  0.0001537  0.0002891  1562-12-30
 1600  -0.0000823  0.0062047 -0.0107328  1665-08-04  -0.0000106  0.0001515  0.0002918  1622-09-07
 1700  -0.0000577  0.0062162 -0.0111063  1702-10-04   0.0000061  0.0001501  0.0002881  1740-11-09
 1800  -0.0000483  0.0062314 -0.0110083  1881-11-11   0.0000013  0.0001500  0.0002817  1800-06-14
 1900  -0.0000972  0.0062327 -0.0110542  1999-10-24  -0.0000101  0.0001512  0.0002810  1918-09-07
 2000  -0.0000191  0.0061997 -0.0109063  2021-08-21   0.0000150  0.0001510 -0.0002772  2020-05-31
 2100  -0.0001059  0.0062158 -0.0109809  2178-11-30  -0.0000150  0.0001505  0.0002782  2121-01-03
 2200  -0.0000257  0.0062222 -0.0109806  2200-09-29   0.0000117  0.0001484  0.0002819  2239-03-06
 2300  -0.0000804  0.0062182 -0.0109511  2378-10-07  -0.0000040  0.0001462  0.0002812  2357-10-23
 2400  -0.0000657  0.0062473 -0.0111774  2496-09-16  -0.0000052  0.0001475  0.0002856  2417-01-01
 2500  -0.0000424  0.0061936 -0.0109224  2534-12-18   0.0000111  0.0001465  0.0002835  2594-10-08
 2600  -0.0000958  0.0062166 -0.0113056  2675-10-27  -0.0000131  0.0001467 -0.0002696  2636-11-06
 2700  -0.0000246  0.0062181 -0.0108030  2794-11-13   0.0000115  0.0001465  0.0002778  2713-07-01
 2800  -0.0000962  0.0062032 -0.0113184  2853-11-03  -0.0000062  0.0001446 -0.0002742  2814-09-25
 2900  -0.0000381  0.0062174 -0.0109371  2994-09-12  -0.0000006  0.0001441 -0.0002723  2992-07-01
 3000   0.0002167  0.0050749 -0.0072765  3000-02-19   0.0000977  0.0000995  0.0001272  3000-01-01
```

</details>

<details>
<summary>Reference aberration</summary>

```text
Start        λ mean       RMS      peak        date       β mean       RMS      peak        date
  All  -20.4895191 20.4910527 -20.8879350 -1872-10-28   0.0000001  0.0005686  0.0012711 -1954-01-24
-2000  -20.4892050 20.4908956 -20.8864015 -1932-10-29  -0.0000025  0.0005802  0.0012711 -1954-01-24
-1900  -20.4892358 20.4909231 -20.8879350 -1872-10-28   0.0000020  0.0005776  0.0012479 -1871-12-16
-1800  -20.4892063 20.4908854 -20.8859615 -1753-11-02  -0.0000012  0.0005764 -0.0012012 -1735-08-05
-1700  -20.4892661 20.4909408 -20.8856169 -1634-11-06  -0.0000013  0.0005746 -0.0012645 -1676-07-11
-1600  -20.4892282 20.4908970 -20.8839840 -1517-11-04   0.0000044  0.0005740 -0.0012048 -1556-07-20
-1500  -20.4892914 20.4909510 -20.8841430 -1457-11-02  -0.0000087  0.0005737  0.0011801 -1456-03-15
-1400  -20.4892599 20.4909196 -20.8835446 -1314-11-11   0.0000102  0.0005726  0.0011891 -1396-01-12
-1300  -20.4892940 20.4909403 -20.8827754 -1219-11-11  -0.0000092  0.0005717  0.0011945 -1277-02-02
-1200  -20.4893160 20.4909631 -20.8809410 -1137-11-07   0.0000053  0.0005709 -0.0012040 -1118-07-25
-1100  -20.4892833 20.4909197 -20.8804067 -1018-11-11   0.0000014  0.0005707 -0.0011769 -1059-10-17
-1000  -20.4893609 20.4909907 -20.8793207  -959-11-18  -0.0000084  0.0005708  0.0011425  -922-02-07
 -900  -20.4892936 20.4909223 -20.8803197  -899-11-17   0.0000135  0.0005710  0.0011490  -803-02-28
 -800  -20.4893949 20.4910088 -20.8787009  -780-11-20  -0.0000147  0.0005703  0.0011514  -779-10-27
 -700  -20.4893361 20.4909538 -20.8778314  -698-11-16   0.0000124  0.0005701 -0.0011442  -620-11-07
 -600  -20.4893775 20.4909803 -20.8774241  -579-11-21  -0.0000056  0.0005695 -0.0011658  -525-09-11
 -500  -20.4893992 20.4909995 -20.8775020  -484-11-21  -0.0000027  0.0005689 -0.0011145  -442-10-08
 -400  -20.4893723 20.4909674 -20.8756839  -365-11-26   0.0000096  0.0005697  0.0011703  -305-05-16
 -300  -20.4894521 20.4910353 -20.8742160  -281-11-28  -0.0000131  0.0005692  0.0011659  -246-09-04
 -200  -20.4893803 20.4909652 -20.8756831  -164-11-26   0.0000135  0.0005690 -0.0011298  -146-11-07
 -100  -20.4894697 20.4910399 -20.8736704  -045-12-01  -0.0000084  0.0005688 -0.0011828  -027-12-25
    0  -20.4894395 20.4910084 -20.8732357  0074-12-05   0.0000025  0.0005683 -0.0011489  0092-12-17
  100  -20.4894645 20.4910245 -20.8714805  0134-12-03   0.0000028  0.0005683  0.0011433  0192-09-08
  200  -20.4894880 20.4910405 -20.8712591  0251-12-01  -0.0000065  0.0005683  0.0011364  0252-06-10
  300  -20.4894646 20.4910140 -20.8708903  0394-12-10   0.0000077  0.0005679  0.0011611  0312-09-19
  400  -20.4895374 20.4910761 -20.8705838  0489-12-09  -0.0000047  0.0005679 -0.0011598  0471-09-02
  500  -20.4894862 20.4910211 -20.8680538  0549-12-08   0.0000021  0.0005678 -0.0011749  0531-12-12
  600  -20.4895538 20.4910796 -20.8671810  0608-12-15  -0.0000000  0.0005674  0.0011178  0667-03-18
  700  -20.4895207 20.4910411 -20.8664878  0785-12-11  -0.0000004  0.0005674  0.0011453  0726-07-08
  800  -20.4895792 20.4910920 -20.8684434  0809-12-15  -0.0000005  0.0005672  0.0011371  0869-05-03
  900  -20.4895634 20.4910708 -20.8658993  0904-12-15   0.0000036  0.0005670  0.0011382  0929-08-12
 1000  -20.4895816 20.4910797 -20.8646751  1023-12-21  -0.0000047  0.0005671 -0.0011475  1089-01-06
 1100  -20.4896105 20.4911033 -20.8637985  1129-12-20   0.0000038  0.0005665 -0.0011357  1125-01-28
 1200  -20.4895954 20.4910809 -20.8638797  1224-12-19  -0.0000006  0.0005664  0.0011494  1284-07-20
 1300  -20.4896547 20.4911316 -20.8627617  1343-12-25  -0.0000037  0.0005668  0.0011487  1343-10-14
 1400  -20.4896011 20.4910757 -20.8616250  1403-12-24   0.0000098  0.0005665 -0.0011314  1443-12-16
 1500  -20.4896871 20.4911479 -20.8607917  1544-12-25  -0.0000123  0.0005665 -0.0011527  1563-02-02
 1600  -20.4896574 20.4911175 -20.8598652  1663-12-29   0.0000108  0.0005660 -0.0011627  1622-11-03
 1700  -20.4896859 20.4911343 -20.8588945  1723-12-28  -0.0000061  0.0005656  0.0011110  1782-04-26
 1800  -20.4897096 20.4911518 -20.8580224  1843-01-01  -0.0000012  0.0005655  0.0011396  1842-07-09
 1900  -20.4896741 20.4911131 -20.8566692  1959-12-31   0.0000102  0.0005659  0.0011483  1901-10-28
 2000  -20.4897781 20.4912023 -20.8561362  2079-01-04  -0.0000148  0.0005657 -0.0011443  2060-11-07
 2100  -20.4896965 20.4911222 -20.8564826  2163-01-05   0.0000154  0.0005658 -0.0011477  2121-01-19
 2200  -20.4897915 20.4912020 -20.8535906  2258-01-06  -0.0000115  0.0005650 -0.0011378  2240-02-10
 2300  -20.4897509 20.4911589 -20.8533311  2317-01-13   0.0000040  0.0005646  0.0011371  2375-05-17
 2400  -20.4897877 20.4911889 -20.8522335  2494-01-09   0.0000053  0.0005649  0.0011378  2435-08-25
 2500  -20.4898185 20.4912076 -20.8534361  2518-01-13  -0.0000110  0.0005646 -0.0011309  2595-02-15
 2600  -20.4897792 20.4911681 -20.8513479  2697-01-15   0.0000132  0.0005647 -0.0011240  2653-12-25
 2700  -20.4898678 20.4912414 -20.8499740  2732-01-19  -0.0000112  0.0005646 -0.0011258  2714-03-09
 2800  -20.4898184 20.4911906 -20.8487910  2816-01-20   0.0000061  0.0005641  0.0011372  2873-08-29
 2900  -20.4898819 20.4912444 -20.8491709  2933-01-18   0.0000007  0.0005641  0.0011309  2933-05-31
 3000  -20.4900940 20.4914101 -20.8285628  3000-01-26  -0.0000811  0.0005513 -0.0008875  3000-10-20
```

</details>

<details>
<summary>Fixed light time error</summary>

```text
Start        λ mean       RMS      peak        date       β mean       RMS      peak        date
  All   0.0000001  0.0000760 -0.0001992 -1237-11-16   0.0000000  0.0000019 -0.0000060 -1954-10-27
-2000  -0.0000010  0.0000798 -0.0001986 -1914-10-25   0.0000000  0.0000022 -0.0000060 -1954-10-27
-1900   0.0000013  0.0000793 -0.0001922 -1854-11-05  -0.0000000  0.0000022  0.0000058 -1854-10-29
-1800  -0.0000008  0.0000796 -0.0001938 -1736-10-31   0.0000000  0.0000022  0.0000057 -1735-10-31
-1700   0.0000008  0.0000789  0.0001919 -1634-11-12  -0.0000000  0.0000022 -0.0000057 -1634-11-01
-1600   0.0000005  0.0000792 -0.0001944 -1593-11-04   0.0000000  0.0000022  0.0000057 -1557-11-06
-1500  -0.0000024  0.0000795 -0.0001991 -1416-10-26  -0.0000000  0.0000022 -0.0000058 -1456-11-05
-1400   0.0000035  0.0000789 -0.0001939 -1356-11-07  -0.0000000  0.0000022 -0.0000056 -1337-11-09
-1300  -0.0000036  0.0000790 -0.0001992 -1237-11-16   0.0000000  0.0000021 -0.0000058 -1278-11-12
-1200   0.0000033  0.0000785 -0.0001942 -1178-11-13  -0.0000000  0.0000021  0.0000055 -1178-11-12
-1100  -0.0000012  0.0000784 -0.0001951 -1060-11-08   0.0000000  0.0000021  0.0000056 -1059-11-11
-1000  -0.0000015  0.0000784  0.0001919  -958-11-20  -0.0000000  0.0000021  0.0000055 -1000-11-12
 -900   0.0000036  0.0000784 -0.0001875  -882-11-14   0.0000000  0.0000021  0.0000056  -881-11-17
 -800  -0.0000047  0.0000782 -0.0001941  -739-11-16   0.0000000  0.0000021 -0.0000054  -780-11-15
 -700   0.0000050  0.0000784 -0.0001879  -680-11-14  -0.0000000  0.0000021 -0.0000055  -602-11-20
 -600  -0.0000031  0.0000779 -0.0001973  -561-11-23   0.0000000  0.0000020  0.0000053  -561-11-21
 -500   0.0000005  0.0000772 -0.0001879  -443-11-16  -0.0000000  0.0000020 -0.0000054  -424-11-23
 -400   0.0000018  0.0000776 -0.0001930  -383-11-28   0.0000000  0.0000021  0.0000054  -383-11-24
 -300  -0.0000035  0.0000771 -0.0001920  -265-11-21  -0.0000000  0.0000020  0.0000054  -205-11-27
 -200   0.0000046  0.0000774 -0.0001873  -146-11-30   0.0000000  0.0000020 -0.0000052  -128-11-28
 -100  -0.0000034  0.0000772 -0.0001903  -087-11-27   0.0000000  0.0000020  0.0000054  -027-11-29
    0   0.0000018  0.0000766 -0.0001874  0091-12-02  -0.0000000  0.0000020  0.0000053  0091-12-04
  100  -0.0000003  0.0000767 -0.0001872  0115-12-01   0.0000000  0.0000020 -0.0000052  0193-12-01
  200  -0.0000013  0.0000763 -0.0001876  0293-12-05  -0.0000000  0.0000020  0.0000051  0269-12-03
  300   0.0000023  0.0000761 -0.0001899  0352-12-03   0.0000000  0.0000019 -0.0000052  0311-12-08
  400  -0.0000016  0.0000761 -0.0001895  0411-11-29  -0.0000000  0.0000019 -0.0000051  0489-12-06
  500   0.0000012  0.0000759 -0.0001917  0589-12-03   0.0000000  0.0000019  0.0000053  0590-12-11
  600  -0.0000009  0.0000756  0.0001806  0631-12-07  -0.0000000  0.0000019  0.0000051  0649-12-11
  700   0.0000004  0.0000757 -0.0001890  0767-12-11   0.0000000  0.0000019  0.0000052  0768-12-10
  800  -0.0000003  0.0000754  0.0001836  0809-12-10   0.0000000  0.0000019  0.0000051  0886-12-15
  900   0.0000012  0.0000750  0.0001856  0987-12-16  -0.0000000  0.0000019  0.0000051  0945-12-18
 1000  -0.0000011  0.0000752 -0.0001828  1028-12-09   0.0000000  0.0000019 -0.0000049  1047-12-16
 1100   0.0000006  0.0000745  0.0001840  1165-12-23  -0.0000000  0.0000019 -0.0000050  1165-12-21
 1200   0.0000001  0.0000747 -0.0001862  1266-12-24   0.0000000  0.0000018  0.0000050  1266-12-22
 1300  -0.0000013  0.0000748 -0.0001836  1384-12-19  -0.0000000  0.0000019 -0.0000048  1343-12-22
 1400   0.0000031  0.0000745 -0.0001861  1444-12-31   0.0000000  0.0000018  0.0000050  1444-12-24
 1500  -0.0000034  0.0000745 -0.0001835  1562-12-25  -0.0000000  0.0000018  0.0000050  1562-12-27
 1600   0.0000028  0.0000739 -0.0001825  1621-12-24  -0.0000000  0.0000018  0.0000049  1621-12-29
 1700  -0.0000016  0.0000738 -0.0001796  1740-12-30   0.0000000  0.0000018  0.0000049  1740-12-29
 1800  -0.0000005  0.0000737  0.0001793  1841-12-30  -0.0000000  0.0000018 -0.0000048  1842-01-01
 1900   0.0000033  0.0000738 -0.0001774  1943-01-02   0.0000000  0.0000018  0.0000047  1919-01-03
 2000  -0.0000042  0.0000734 -0.0001777  2060-12-27  -0.0000000  0.0000018 -0.0000047  2020-01-04
 2100   0.0000043  0.0000734 -0.0001818  2121-01-07   0.0000000  0.0000018  0.0000047  2121-01-05
 2200  -0.0000035  0.0000731 -0.0001787  2239-01-02  -0.0000000  0.0000017  0.0000047  2239-01-11
 2300   0.0000011  0.0000726 -0.0001811  2358-01-08   0.0000000  0.0000017  0.0000047  2358-01-08
 2400   0.0000016  0.0000728 -0.0001789  2417-01-06  -0.0000000  0.0000017  0.0000048  2417-01-09
 2500  -0.0000030  0.0000722 -0.0001802  2536-01-14   0.0000000  0.0000017  0.0000046  2595-01-14
 2600   0.0000040  0.0000724  0.0001734  2637-01-12  -0.0000000  0.0000017 -0.0000045  2637-01-12
 2700  -0.0000037  0.0000723 -0.0001789  2714-01-20  -0.0000000  0.0000017  0.0000045  2773-01-17
 2800   0.0000021  0.0000717  0.0001749  2815-01-18   0.0000000  0.0000017 -0.0000045  2815-01-18
 2900  -0.0000002  0.0000716  0.0001766  2993-01-23  -0.0000000  0.0000017 -0.0000045  2993-01-20
 3000  -0.0000416  0.0000609 -0.0001132  3000-02-04   0.0000001  0.0000012  0.0000021  3000-01-18
```

</details>

<details>
<summary>Aberration proxy error</summary>

```text
Start        λ mean       RMS      peak        date       β mean       RMS      peak        date
  All  -0.0038271  0.2506945 -0.3887718 -1990-10-28  -0.0000001  0.0001724  0.0010603 -1992-07-23
-2000  -0.0041321  0.2632944 -0.3887718 -1990-10-28   0.0000005  0.0005749  0.0010603 -1992-07-23
-1900  -0.0041212  0.2628631 -0.3881003 -1884-10-28   0.0000004  0.0004989  0.0009375 -1897-07-22
-1800  -0.0041040  0.2624054 -0.3869236 -1705-11-02   0.0000003  0.0004350 -0.0008158 -1766-01-20
-1700  -0.0040970  0.2619381 -0.3866217 -1681-11-03   0.0000003  0.0003762  0.0007461 -1693-07-20
-1600  -0.0040879  0.2614889 -0.3856452 -1599-11-02   0.0000001  0.0003291 -0.0006591 -1546-01-20
-1500  -0.0040703  0.2609939 -0.3846320 -1494-11-07   0.0000002  0.0002851  0.0006003 -1490-07-26
-1400  -0.0040637  0.2605337 -0.3842737 -1399-11-07   0.0000001  0.0002481 -0.0005434 -1392-01-30
-1300  -0.0040442  0.2600467 -0.3837949 -1231-11-10   0.0000000  0.0002169  0.0004954 -1287-08-02
-1200  -0.0040479  0.2595679 -0.3829254 -1196-11-11   0.0000001  0.0001893 -0.0004541 -1191-01-28
-1100  -0.0040214  0.2590870 -0.3822001 -1076-11-12  -0.0000001  0.0001687  0.0004251 -1100-08-06
-1000  -0.0040125  0.2585959 -0.3810294  -981-11-13  -0.0000001  0.0001498 -0.0004013  -988-02-05
 -900  -0.0040019  0.2581109 -0.3807050  -876-11-17  -0.0000001  0.0001365 -0.0003463  -817-02-07
 -800  -0.0039911  0.2575947 -0.3801453  -781-11-17  -0.0000001  0.0001251  0.0003362  -728-08-06
 -700  -0.0039802  0.2571038 -0.3792269  -602-11-20  -0.0000002  0.0001155 -0.0003008  -614-02-13
 -600  -0.0039602  0.2565712 -0.3783226  -578-11-22   0.0000000  0.0001089 -0.0003013  -598-02-16
 -500  -0.0039505  0.2560631 -0.3773634  -461-11-23  -0.0000001  0.0001014 -0.0002931  -484-02-15
 -400  -0.0039462  0.2555457 -0.3766327  -399-11-25  -0.0000002  0.0000968 -0.0002773  -395-02-22
 -300  -0.0039242  0.2550117 -0.3758718  -271-11-27  -0.0000001  0.0000920 -0.0002638  -265-02-23
 -200  -0.0039156  0.2545053 -0.3753736  -187-11-26  -0.0000002  0.0000878  0.0002566  -170-08-21
 -100  -0.0038994  0.2539663 -0.3740401  -068-12-01  -0.0000001  0.0000845  0.0002330  -040-08-22
    0  -0.0038982  0.2534443 -0.3738125  0027-12-01  -0.0000002  0.0000807 -0.0002477  0091-02-21
  100  -0.0038757  0.2528986 -0.3726348  0133-12-01  -0.0000002  0.0000772  0.0002233  0110-12-28
  200  -0.0038616  0.2523591 -0.3723768  0203-12-06  -0.0000002  0.0000743 -0.0002244  0294-02-28
  300  -0.0038508  0.2518002 -0.3709437  0312-12-06  -0.0000001  0.0000708  0.0002206  0350-09-03
  400  -0.0038439  0.2512491 -0.3703761  0406-12-10  -0.0000002  0.0000680  0.0002151  0466-01-04
  500  -0.0038225  0.2506991 -0.3697792  0501-12-09  -0.0000002  0.0000652  0.0002038  0553-09-09
  600  -0.0038101  0.2501261 -0.3684252  0645-12-12  -0.0000002  0.0000623  0.0002124  0669-01-11
  700  -0.0037957  0.2495807 -0.3672741  0704-12-14  -0.0000002  0.0000600  0.0001846  0799-01-11
  800  -0.0037936  0.2490159 -0.3672368  0832-12-15  -0.0000001  0.0000571 -0.0001872  0852-03-14
  900  -0.0037725  0.2484496 -0.3661925  0927-12-16  -0.0000002  0.0000552  0.0001826  0909-09-08
 1000  -0.0037564  0.2478747 -0.3652365  1011-12-20  -0.0000002  0.0000527  0.0001737  1001-01-28
 1100  -0.0037470  0.2472996 -0.3647114  1106-12-20  -0.0000002  0.0000509 -0.0001662  1108-11-12
 1200  -0.0037409  0.2467185 -0.3634585  1247-12-21  -0.0000001  0.0000491 -0.0001595  1242-03-26
 1300  -0.0037184  0.2461174 -0.3625468  1306-12-24  -0.0000002  0.0000474 -0.0001530  1354-03-16
 1400  -0.0037084  0.2455419 -0.3620713  1402-12-25  -0.0000001  0.0000460 -0.0001521  1487-07-29
 1500  -0.0036889  0.2449326 -0.3611002  1521-12-25  -0.0000002  0.0000452 -0.0001459  1573-03-25
 1600  -0.0036908  0.2443557 -0.3599858  1605-12-29  -0.0000002  0.0000436 -0.0001394  1621-03-18
 1700  -0.0036635  0.2437530 -0.3593168  1700-12-28  -0.0000000  0.0000434 -0.0001322  1796-11-25
 1800  -0.0036511  0.2431522 -0.3580764  1876-12-31  -0.0000002  0.0000427 -0.0001446  1861-11-12
 1900  -0.0036401  0.2425565 -0.3575020  1901-01-03  -0.0000001  0.0000426 -0.0001424  1952-01-07
 2000  -0.0036307  0.2419368 -0.3563557  2080-01-06  -0.0000001  0.0000424 -0.0001340  2059-03-23
 2100  -0.0036148  0.2413297 -0.3553568  2115-01-08  -0.0000002  0.0000431 -0.0001392  2147-02-01
 2200  -0.0035937  0.2406947 -0.3542620  2221-01-08  -0.0000002  0.0000430  0.0001344  2258-03-19
 2300  -0.0035865  0.2400807 -0.3533381  2327-01-09  -0.0000000  0.0000439 -0.0001477  2347-10-14
 2400  -0.0035807  0.2394529 -0.3525574  2400-01-12  -0.0000002  0.0000448 -0.0001430  2462-01-27
 2500  -0.0035547  0.2388219 -0.3523266  2506-01-12  -0.0000001  0.0000457 -0.0001606  2590-10-05
 2600  -0.0035468  0.2382050 -0.3509462  2601-01-12  -0.0000001  0.0000468 -0.0001538  2677-06-18
 2700  -0.0035253  0.2375558 -0.3501238  2709-01-18  -0.0000002  0.0000490 -0.0001731  2725-06-13
 2800  -0.0035256  0.2369405 -0.3491247  2815-01-17  -0.0000001  0.0000499  0.0001599  2816-04-03
 2900  -0.0035015  0.2362820 -0.3476163  2956-01-19  -0.0000001  0.0000531  0.0001810  2902-12-16
 3000  -0.0033486  0.2358272 -0.3449683  3000-01-21  -0.0000001  0.0000555  0.0001325  3000-08-23
```

</details>

<details>
<summary>Combined shortcut error</summary>

```text
Start        λ mean       RMS      peak        date       β mean       RMS      peak        date
  All  -0.0038271  0.2506952 -0.3885881 -1990-10-28  -0.0000001  0.0001724  0.0010604 -1992-07-23
-2000  -0.0041331  0.2632955 -0.3885881 -1990-10-28   0.0000005  0.0005749  0.0010604 -1992-07-23
-1900  -0.0041198  0.2628635 -0.3879777 -1884-10-28   0.0000004  0.0004989  0.0009379 -1897-07-22
-1800  -0.0041049  0.2624067 -0.3867987 -1705-11-02   0.0000003  0.0004349 -0.0008157 -1766-01-20
-1700  -0.0040963  0.2619385 -0.3865250 -1681-11-03   0.0000003  0.0003762  0.0007475 -1693-07-20
-1600  -0.0040873  0.2614900 -0.3854861 -1599-11-02   0.0000001  0.0003291 -0.0006588 -1546-01-20
-1500  -0.0040727  0.2609946 -0.3845300 -1494-11-07   0.0000002  0.0002850  0.0006011 -1490-07-26
-1400  -0.0040602  0.2605343 -0.3841462 -1399-11-07   0.0000001  0.0002482 -0.0005432 -1392-01-30
-1300  -0.0040478  0.2600478 -0.3836486 -1231-11-10   0.0000000  0.0002169  0.0004954 -1287-08-02
-1200  -0.0040446  0.2595682 -0.3827432 -1196-11-11   0.0000001  0.0001893 -0.0004542 -1191-01-28
-1100  -0.0040226  0.2590884 -0.3820425 -1076-11-12  -0.0000001  0.0001687  0.0004258 -1100-08-06
-1000  -0.0040140  0.2585962 -0.3808947  -981-11-13  -0.0000001  0.0001497 -0.0004009  -988-02-05
 -900  -0.0039983  0.2581119 -0.3805544  -876-11-17  -0.0000001  0.0001366 -0.0003464  -817-02-07
 -800  -0.0039958  0.2575954 -0.3799606  -781-11-17  -0.0000001  0.0001250  0.0003354  -728-08-06
 -700  -0.0039751  0.2571044 -0.3790478  -602-11-20  -0.0000002  0.0001155 -0.0003010  -614-02-13
 -600  -0.0039634  0.2565723 -0.3781617  -578-11-22   0.0000000  0.0001089 -0.0003013  -598-02-16
 -500  -0.0039500  0.2560635 -0.3771983  -461-11-23  -0.0000001  0.0001014 -0.0002936  -484-02-15
 -400  -0.0039444  0.2555468 -0.3765233  -399-11-25  -0.0000002  0.0000968 -0.0002773  -395-02-22
 -300  -0.0039277  0.2550122 -0.3757378  -271-11-27  -0.0000001  0.0000920 -0.0002638  -281-02-21
 -200  -0.0039110  0.2545062 -0.3752176  -152-11-27  -0.0000002  0.0000878  0.0002559  -170-08-21
 -100  -0.0039028  0.2539671 -0.3738899  -068-12-01  -0.0000001  0.0000844  0.0002328  -040-08-22
    0  -0.0038964  0.2534450 -0.3737045  0027-12-01  -0.0000002  0.0000807 -0.0002470  0091-02-21
  100  -0.0038760  0.2528995 -0.3724584  0168-12-02  -0.0000002  0.0000771 -0.0002211  0109-03-04
  200  -0.0038628  0.2523597 -0.3722823  0203-12-06  -0.0000002  0.0000743 -0.0002239  0294-02-28
  300  -0.0038485  0.2518012 -0.3707863  0347-12-08  -0.0000001  0.0000707  0.0002205  0350-09-03
  400  -0.0038455  0.2512496 -0.3702314  0406-12-10  -0.0000002  0.0000680  0.0002117  0466-01-04
  500  -0.0038213  0.2507000 -0.3696627  0501-12-09  -0.0000002  0.0000652  0.0002038  0553-09-09
  600  -0.0038110  0.2501267 -0.3683708  0645-12-12  -0.0000002  0.0000623  0.0002087  0669-01-11
  700  -0.0037953  0.2495816 -0.3672037  0704-12-14  -0.0000002  0.0000599  0.0001829  0799-01-11
  800  -0.0037939  0.2490166 -0.3671014  0832-12-15  -0.0000001  0.0000571 -0.0001872  0852-03-14
  900  -0.0037713  0.2484503 -0.3660301  0927-12-16  -0.0000002  0.0000551  0.0001821  0909-09-08
 1000  -0.0037575  0.2478756 -0.3651269  1000-12-19  -0.0000002  0.0000527  0.0001722  1001-01-28
 1100  -0.0037464  0.2473001 -0.3645387  1106-12-20  -0.0000002  0.0000508 -0.0001683  1108-11-12
 1200  -0.0037408  0.2467195 -0.3633198  1247-12-21  -0.0000001  0.0000491 -0.0001598  1242-03-26
 1300  -0.0037197  0.2461180 -0.3624196  1306-12-24  -0.0000003  0.0000474 -0.0001531  1354-03-16
 1400  -0.0037053  0.2455428 -0.3618999  1402-12-25  -0.0000001  0.0000459 -0.0001487  1487-07-29
 1500  -0.0036923  0.2449332 -0.3609330  1521-12-25  -0.0000002  0.0000452 -0.0001458  1573-03-25
 1600  -0.0036880  0.2443565 -0.3598318  1605-12-29  -0.0000002  0.0000435 -0.0001388  1621-03-18
 1700  -0.0036652  0.2437538 -0.3591912  1700-12-28  -0.0000000  0.0000434 -0.0001321  1796-11-25
 1800  -0.0036516  0.2431528 -0.3579333  1876-12-31  -0.0000002  0.0000426 -0.0001431  1861-11-12
 1900  -0.0036369  0.2425573 -0.3573332  1901-01-03  -0.0000001  0.0000426 -0.0001415  1952-01-07
 2000  -0.0036349  0.2419373 -0.3561853  2080-01-06  -0.0000001  0.0000424 -0.0001335  2059-03-23
 2100  -0.0036105  0.2413306 -0.3552154  2115-01-08  -0.0000002  0.0000430 -0.0001383  2147-02-01
 2200  -0.0035972  0.2406953 -0.3541175  2221-01-08  -0.0000002  0.0000430 -0.0001351  2287-06-07
 2300  -0.0035854  0.2400816 -0.3532687  2327-01-09  -0.0000000  0.0000439 -0.0001476  2347-10-14
 2400  -0.0035790  0.2394535 -0.3523869  2400-01-12  -0.0000002  0.0000448  0.0001440  2464-12-09
 2500  -0.0035576  0.2388227 -0.3522183  2506-01-12  -0.0000001  0.0000457 -0.0001604  2590-10-05
 2600  -0.0035428  0.2382057 -0.3508060  2601-01-12  -0.0000001  0.0000467 -0.0001568  2677-06-18
 2700  -0.0035290  0.2375564 -0.3500232  2709-01-18  -0.0000002  0.0000490 -0.0001746  2725-06-13
 2800  -0.0035234  0.2369414 -0.3489498  2815-01-17  -0.0000001  0.0000498  0.0001616  2854-12-22
 2900  -0.0035017  0.2362824 -0.3474989  2956-01-19  -0.0000001  0.0000531  0.0001825  2902-12-16
 3000  -0.0033902  0.2358304 -0.3450756  3000-01-21  -0.0000001  0.0000556 -0.0001323  3000-05-26
```

</details>

<details>
<summary>Nutation error</summary>

```text
Start        λ mean       RMS      peak        date       β mean       RMS      peak        date
  All  -0.0009352  0.0762822 -0.2706548  0838-09-19   0.0000000  0.0000000  0.0000000 -2000-01-01
-2000  -0.0030467  0.0773681  0.2513630 -1926-03-10   0.0000000  0.0000000  0.0000000 -2000-01-01
-1900  -0.0030940  0.0771080  0.2562752 -1851-03-07   0.0000000  0.0000000  0.0000000 -1900-01-01
-1800  -0.0031970  0.0769626  0.2555382 -1776-03-04   0.0000000  0.0000000  0.0000000 -1800-01-01
-1700  -0.0031987  0.0773373  0.2582741 -1608-03-07   0.0000000  0.0000000  0.0000000 -1700-01-01
-1600  -0.0032021  0.0768158  0.2545093 -1515-03-13   0.0000000  0.0000000  0.0000000 -1600-01-01
-1500  -0.0032910  0.0770226 -0.2572946 -1489-09-19   0.0000000  0.0000000  0.0000000 -1500-01-01
-1400  -0.0032034  0.0771671  0.2546887 -1311-03-11   0.0000000  0.0000000  0.0000000 -1400-01-01
-1300  -0.0032645  0.0766358  0.2606258 -1236-03-07   0.0000000  0.0000000  0.0000000 -1300-01-01
-1200  -0.0032157  0.0770871  0.2590253 -1161-03-04   0.0000000  0.0000000  0.0000000 -1200-01-01
-1100  -0.0031903  0.0768848 -0.2623834 -1042-09-15   0.0000000  0.0000000  0.0000000 -1100-01-01
-1000  -0.0031475  0.0765529 -0.2631727  -967-09-12   0.0000000  0.0000000  0.0000000 -1000-01-01
 -900  -0.0030987  0.0771357 -0.2617216  -874-09-19   0.0000000  0.0000000  0.0000000  -900-01-01
 -800  -0.0030253  0.0764934 -0.2636147  -799-09-15   0.0000000  0.0000000  0.0000000  -800-01-01
 -700  -0.0029611  0.0766652 -0.2593904  -631-09-18   0.0000000  0.0000000  0.0000000  -700-01-01
 -600  -0.0028551  0.0769620 -0.2630301  -502-09-19   0.0000000  0.0000000  0.0000000  -600-01-01
 -500  -0.0027807  0.0762273 -0.2626024  -427-09-16   0.0000000  0.0000000  0.0000000  -500-01-01
 -400  -0.0026556  0.0768522 -0.2627612  -334-09-22   0.0000000  0.0000000  0.0000000  -400-01-01
 -300  -0.0025375  0.0765485 -0.2632263  -259-09-19   0.0000000  0.0000000  0.0000000  -300-01-01
 -200  -0.0024230  0.0762103  0.2626100  -121-03-18   0.0000000  0.0000000  0.0000000  -200-01-01
 -100  -0.0022808  0.0768784  0.2670106  -046-03-15   0.0000000  0.0000000  0.0000000  -100-01-01
    0  -0.0021430  0.0761298  0.2663278  0029-03-11   0.0000000  0.0000000  0.0000000  0000-01-01
  100  -0.0019585  0.0763744 -0.2691577  0148-09-22   0.0000000  0.0000000  0.0000000  0100-01-01
  200  -0.0018598  0.0766501  0.2639618  0290-03-21   0.0000000  0.0000000  0.0000000  0200-01-01
  300  -0.0016475  0.0758712 -0.2692998  0316-09-26   0.0000000  0.0000000  0.0000000  0300-01-01
  400  -0.0015012  0.0765939  0.2654041  0401-03-11   0.0000000  0.0000000  0.0000000  0400-01-01
  500  -0.0013161  0.0761902  0.2688142  0569-03-14   0.0000000  0.0000000  0.0000000  0500-01-01
  600  -0.0011529  0.0759228 -0.2678566  0688-09-26   0.0000000  0.0000000  0.0000000  0600-01-01
  700  -0.0009336  0.0765524 -0.2705350  0763-09-23   0.0000000  0.0000000  0.0000000  0700-01-01
  800  -0.0007783  0.0758201 -0.2706548  0838-09-19   0.0000000  0.0000000  0.0000000  0800-01-01
  900  -0.0005634  0.0761100 -0.2686176  0931-09-26   0.0000000  0.0000000  0.0000000  0900-01-01
 1000  -0.0003942  0.0762865 -0.2698415  1006-09-23   0.0000000  0.0000000  0.0000000  1000-01-01
 1100  -0.0001703  0.0756312 -0.2642961  1174-09-26   0.0000000  0.0000000  0.0000000  1100-01-01
 1200  -0.0000108  0.0762690 -0.2650924  1210-09-19   0.0000000  0.0000000  0.0000000  1200-01-01
 1300   0.0002235  0.0758989 -0.2671271  1303-09-27   0.0000000  0.0000000  0.0000000  1300-01-01
 1400   0.0003930  0.0756816 -0.2657298  1471-09-30   0.0000000  0.0000000  0.0000000  1400-01-01
 1500   0.0005833  0.0762045 -0.2656066  1546-09-27   0.0000000  0.0000000  0.0000000  1500-01-01
 1600   0.0007962  0.0756016  0.2640792  1684-03-24   0.0000000  0.0000000  0.0000000  1600-01-01
 1700   0.0009489  0.0758332  0.2681054  1759-03-22   0.0000000  0.0000000  0.0000000  1700-01-01
 1800   0.0011712  0.0759773  0.2674596  1834-03-19   0.0000000  0.0000000  0.0000000  1800-01-01
 1900   0.0013228  0.0754489 -0.2681581  1953-09-30   0.0000000  0.0000000  0.0000000  1900-01-01
 2000   0.0014940  0.0759078  0.2681879  2002-03-22   0.0000000  0.0000000  0.0000000  2000-01-01
 2100   0.0016946  0.0757280 -0.2670702  2121-10-03   0.0000000  0.0000000  0.0000000  2100-01-01
 2200   0.0018285  0.0754256  0.2640292  2206-03-19   0.0000000  0.0000000  0.0000000  2200-01-01
 2300   0.0019728  0.0758804  0.2661639  2374-03-22   0.0000000  0.0000000  0.0000000  2300-01-01
 2400   0.0022017  0.0754747  0.2639722  2449-03-18   0.0000000  0.0000000  0.0000000  2400-01-01
 2500   0.0022378  0.0754911 -0.2654396  2568-09-29   0.0000000  0.0000000  0.0000000  2500-01-01
 2600   0.0024487  0.0757902 -0.2650989  2643-09-27   0.0000000  0.0000000  0.0000000  2600-01-01
 2700   0.0025489  0.0752481 -0.2624220  2736-10-03   0.0000000  0.0000000  0.0000000  2700-01-01
 2800   0.0026540  0.0755746 -0.2631570  2811-09-30   0.0000000  0.0000000  0.0000000  2800-01-01
 2900   0.0027769  0.0756073  0.2571627  2914-03-26   0.0000000  0.0000000  0.0000000  2900-01-01
 3000   0.0033699  0.0665360 -0.1946950  3000-09-25   0.0000000  0.0000000  0.0000000  3000-01-01
```

</details>

<details>
<summary>Scalar correction residual and effect of ignoring the Moon</summary>

```text
Start    Scalar mean       RMS      peak        date      EMB mean       RMS      peak        date
  All  -0.0001983  0.0065330 -0.0105421 -1834-09-13  -0.0000157  4.5872945 -6.8943354 -1928-10-23
-2000  -0.0005139  0.0065472 -0.0105183 -1949-08-25  -0.0006830  4.5875045 -6.8943354 -1928-10-23
-1900  -0.0005012  0.0065461 -0.0105421 -1834-09-13   0.0016562  4.5874778  6.8927931 -1808-11-01
-1800  -0.0004910  0.0065459 -0.0105118 -1727-10-01   0.0002853  4.5870631 -6.8939573 -1715-11-09
-1700  -0.0004798  0.0065446 -0.0105165 -1639-09-19  -0.0004797  4.5874512  6.8925337 -1622-11-17
-1600  -0.0004687  0.0065438 -0.0105034 -1551-08-08   0.0008237  4.5873975 -6.8905319 -1583-10-22
-1500  -0.0004551  0.0065434 -0.0104636 -1444-09-24  -0.0008438  4.5870676  6.8915618 -1463-10-31
-1400  -0.0004419  0.0065418 -0.0104444 -1356-09-12  -0.0016418  4.5874855 -6.8929744 -1370-11-08
-1300  -0.0004309  0.0065413 -0.0104478 -1287-06-04   0.0013937  4.5874187  6.8915220 -1277-11-16
-1200  -0.0004185  0.0065409 -0.0104414 -1169-11-14   0.0014651  4.5871210 -6.8877041 -1184-11-22
-1100  -0.0004078  0.0065395 -0.0104397 -1065-08-09  -0.0009413  4.5875197 -6.8869178 -1025-11-06
-1000  -0.0003948  0.0065391 -0.0103950  -993-09-22  -0.0004978  4.5872948 -6.8874344  -972-11-20
 -900  -0.0003812  0.0065385 -0.0104130  -886-10-10   0.0003335  4.5870819  6.8861528  -879-11-28
 -800  -0.0003668  0.0065372 -0.0103737  -798-09-27  -0.0010834  4.5874668  6.8895871  -720-11-10
 -700  -0.0003557  0.0065368 -0.0104113  -683-10-16   0.0000618  4.5873514 -6.8918219  -627-11-18
 -600  -0.0003437  0.0065365 -0.0103812  -507-08-23   0.0021502  4.5870663  6.8911927  -534-11-26
 -500  -0.0003314  0.0065351 -0.0103555  -488-10-22  -0.0002001  4.5876906 -6.8876296  -441-12-04
 -400  -0.0003189  0.0065351 -0.0103581  -400-10-09  -0.0017334  4.5872019  6.8888480  -375-11-09
 -300  -0.0003041  0.0065344 -0.0102980  -266-12-27   0.0001575  4.5871241 -6.8915113  -282-11-17
 -200  -0.0002903  0.0065333 -0.0102951  -125-11-30   0.0004562  4.5875078  6.8911213  -189-11-25
 -100  -0.0002776  0.0065332 -0.0103145  -002-10-22  -0.0005099  4.5871263 -6.8884316  -069-12-04
    0  -0.0002662  0.0065328 -0.0103174  0086-09-10   0.0010226  4.5871811  6.8886701  0024-12-10
  100  -0.0002524  0.0065315 -0.0102551  0174-08-29   0.0010719  4.5876030  6.8867282  0156-11-22
  200  -0.0002395  0.0065318 -0.0102644  0281-09-16  -0.0019434  4.5871083 -6.8868959  0276-12-01
  300  -0.0002244  0.0065311 -0.0102259  0350-07-07  -0.0010431  4.5873206  6.8878453  0369-12-09
  400  -0.0002110  0.0065302 -0.0102525  0488-01-16   0.0014732  4.5874965 -6.8859247  0462-12-16
  500  -0.0001984  0.0065304 -0.0102132  0556-11-05   0.0003138  4.5870729  6.8813011  0555-12-24
  600  -0.0001860  0.0065298 -0.0102351  0644-09-25  -0.0003372  4.5872388 -6.8817179  0656-12-03
  700  -0.0001728  0.0065291 -0.0102038  0751-11-12   0.0009115  4.5874689  6.8830347  0714-12-08
  800  -0.0001574  0.0065293 -0.0101605  0839-10-01  -0.0005324  4.5871019 -6.8856131  0869-12-19
  900  -0.0001430  0.0065287 -0.0101623  0954-11-18  -0.0019644  4.5872586  6.8856051  0962-12-27
 1000  -0.0001278  0.0065281 -0.0101585  1061-12-06   0.0009962  4.5875588 -6.8833475  1056-01-04
 1100  -0.0001163  0.0065286 -0.0101564  1149-11-24   0.0017936  4.5870102  6.8835044  1121-12-11
 1200  -0.0001022  0.0065277 -0.0101631  1237-10-13  -0.0007859  4.5873776 -6.8874646  1214-12-18
 1300  -0.0000893  0.0065275 -0.0101247  1325-10-01  -0.0004655  4.5873979  6.8883109  1307-12-26
 1400  -0.0000744  0.0065279 -0.0100898  1432-10-19   0.0003658  4.5869777 -6.8859654  1401-01-02
 1500  -0.0000581  0.0065272 -0.0100842  1501-08-09  -0.0011394  4.5873934 -6.8853342  1559-12-17
 1600  -0.0000449  0.0065271 -0.0100673  1619-12-21  -0.0003960  4.5874351  6.8868860  1652-12-23
 1700  -0.0000313  0.0065277 -0.0100656  1795-10-28   0.0021677  4.5869563 -6.8851450  1745-12-31
 1800  -0.0000179  0.0065268 -0.0100233  1830-11-01   0.0003741  4.5875526  6.8802401  1839-01-08
 1900  -0.0000030  0.0065272 -0.0100368  1918-10-20  -0.0018705  4.5872584  6.8814080  1997-12-22
 2000   0.0000112  0.0065274  0.0100238  2049-01-04   0.0000513  4.5870440 -6.8804697  2090-12-29
 2100   0.0000279  0.0065269  0.0100569  2154-12-05   0.0004434  4.5874060 -6.8768437  2109-01-09
 2200   0.0000416  0.0065272  0.0100180  2293-08-03  -0.0006535  4.5872341  6.8780063  2211-01-08
 2300   0.0000540  0.0065276  0.0100926  2359-01-30   0.0009396  4.5870532 -6.8780223  2304-01-16
 2400   0.0000689  0.0065272  0.0100698  2464-12-29   0.0014023  4.5874928 -6.8773460  2498-01-01
 2500   0.0000836  0.0065277  0.0100996  2534-12-07  -0.0015703  4.5872473  6.8781205  2591-01-09
 2600   0.0000988  0.0065282  0.0101075  2640-11-06  -0.0015150  4.5870874  6.8768673  2609-01-20
 2700   0.0001153  0.0065277  0.0101126  2710-10-15   0.0012859  4.5875233 -6.8776452  2711-01-19
 2800   0.0001296  0.0065286  0.0101302  2848-04-25   0.0004430  4.5871320  6.8798617  2804-01-26
 2900   0.0001424  0.0065288  0.0101587  2917-02-13  -0.0003688  4.5870384  6.8768074  2954-01-18
 3000   0.0001830  0.0064971  0.0099650  3000-08-22  -0.1428089  4.6150555  6.8024315  3000-03-20
```

</details>

### Apparent coordinates and crossings by build

<details>
<summary>Now</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All  0.0952  1.5614  7.6801 -1986-05-08  0.0121  1.5441  9.5558 -1992-03-06 -2.316 38.025 -178.191 -1986-05-24
-2000  2.7648  3.1069  7.6801 -1986-05-08  0.1181  5.6172  9.5558 -1992-03-06 -67.307 75.777 -178.191 -1986-05-24
-1900  2.6425  2.9664  7.2814 -1858-01-02  0.0932  4.8319  8.2469 -1879-03-12 -64.337 72.199 -169.866 -1890-05-24
-1800  1.1304  1.8766  5.4085 -1763-12-22  0.0747  4.1721  7.3470 -1791-03-06 -27.476 45.899 -131.864 -1798-05-24
-1700  0.0782  1.3228  4.2700 -1679-02-04  0.0632  3.5579 -6.4124 -1678-09-11 -1.936 32.146 -92.646 -1654-05-24
-1600 -0.8879  1.6468 -5.0117 -1506-11-14  0.0453  3.0595 -5.6024 -1595-09-10 21.611 39.960 114.894 -1517-12-20
-1500 -2.1814  2.5359 -6.6688 -1423-11-28  0.0382  2.5933  4.9282 -1500-03-04 53.097 61.738 154.317 -1438-03-21
-1400 -2.1062  2.4589 -7.1791 -1390-04-07  0.0287  2.1904  4.3615 -1393-03-13 51.288 59.657 155.518 -1390-03-22
-1300 -2.7791  3.0196 -6.8126 -1280-12-10  0.0204  1.8438 -3.7536 -1287-09-12 67.694 73.411 138.567 -1235-07-25
-1200 -2.1735  2.5133 -6.3295 -1200-11-16  0.0135  1.5330 -3.4341 -1192-09-10 52.942 61.039 143.469 -1200-11-20
-1100 -1.6913  2.0379 -6.0975 -1092-11-26  0.0111  1.2882  2.8211 -1078-03-17 41.146 49.394 133.999 -1059-03-21
-1000 -1.3456  1.8136 -5.9488  -949-12-08  0.0053  1.0624 -2.5140  -989-09-18 32.756 44.075 136.139  -949-11-21
 -900 -0.0455  1.1999  3.8165  -862-02-01  0.0029  0.9028  2.2326  -883-03-18  1.097 29.170 -75.700  -814-01-19
 -800 -0.0096  1.2335  3.9922  -707-02-04  0.0053  0.7583  1.9025  -787-03-16  0.241 29.967 -84.073  -755-02-18
 -700  1.1684  1.7356  4.8885  -611-01-23  0.0008  0.6410 -1.8154  -682-09-17 -28.428 42.450 -116.589  -611-02-18
 -600  1.3978  1.8691  4.8213  -528-03-09  0.0017  0.5684 -1.5847  -599-09-27 -34.045 45.813 -113.284  -527-05-22
 -500  1.8225  2.1795  5.6738  -408-06-05  0.0024  0.4725 -1.3278  -479-09-24 -44.407 53.405 -139.757  -408-05-22
 -400  2.3314  2.5617  5.5125  -400-01-30  0.0001  0.4396  1.4103  -373-03-28 -56.765 62.644 -125.439  -361-05-23
 -300  1.9059  2.1427  4.8058  -277-06-25  0.0010  0.3909 -1.2108  -284-09-25 -46.398 52.311 -119.614  -277-06-23
 -200  2.2931  2.4801  5.8690  -197-02-06  0.0025  0.3669 -1.1242  -196-09-17 -55.826 60.438 -137.199  -149-02-19
 -100  1.3841  1.6689  4.6538  -042-03-10  0.0013  0.3507 -1.1209  -065-10-04 -33.670 40.704 -103.154  -078-02-19
    0  1.0885  1.4029  4.4768  0006-02-12  0.0032  0.3375 -0.9745  0007-10-07 -26.536 34.216 -94.813  0038-02-18
  100  0.3705  1.0453  3.6167  0110-02-11  0.0043  0.3196  1.0294  0113-03-28 -9.026 25.571 -77.189  0125-02-18
  200 -0.5823  1.0312 -3.7858  0202-12-13  0.0042  0.3127 -0.8913  0290-10-10 14.183 24.945 84.116  0234-12-21
  300 -0.6671  1.0958 -3.7852  0378-11-17  0.0049  0.2991 -0.9068  0314-09-25 16.262 26.492 81.179  0378-10-23
  400 -1.4648  1.6897 -4.4896  0439-12-28  0.0058  0.2846  0.9432  0419-12-08 35.681 41.003 94.429  0486-12-20
  500 -1.1301  1.3904 -3.9521  0583-01-11  0.0051  0.2783  0.7852  0599-04-06 27.524 33.735 86.069  0583-01-19
  600 -1.1064  1.3453 -4.0716  0676-12-18  0.0054  0.2707  0.7661  0638-12-15 26.905 32.748 94.723  0629-12-21
  700 -0.8308  1.1558 -4.1851  0709-05-08  0.0063  0.2603  0.7582  0778-04-30 20.222 27.986 94.791  0709-05-22
  800 -0.2283  0.7680 -3.0166  0820-01-12  0.0043  0.2557  0.7746  0881-12-07  5.566 18.505 63.291  0866-12-21
  900 -0.2267  0.7998 -3.1901  0914-01-04  0.0057  0.2535 -0.8409  0979-10-18  5.528 19.380 70.554  0913-12-21
 1000  0.3501  0.8574 -2.7878  1072-01-11  0.0035  0.2397  0.7279  1084-12-29 -8.507 21.003 -57.622  1087-06-22
 1100  0.1809  0.8327 -2.9725  1151-01-08  0.0047  0.2441  0.7116  1196-12-05 -4.413 20.464 63.088  1119-01-20
 1200  0.4067  0.9144  2.8539  1205-06-24  0.0033  0.2332  0.7542  1264-04-29 -9.932 22.389 -68.856  1205-06-21
 1300  0.3184  0.8282  2.7150  1301-07-11  0.0031  0.2329 -0.6870  1393-10-24 -7.752 20.117 -61.927  1301-07-23
 1400  0.2624  0.7681  2.5203  1418-06-14  0.0030  0.2233 -0.7360  1465-10-17 -6.393 18.686 56.076  1435-03-21
 1500  0.2875  0.7168 -2.2972  1593-02-13  0.0005  0.2336 -0.7067  1596-11-15 -6.993 17.654 -49.611  1527-08-24
 1600  0.1765  0.6219  2.4087  1656-01-16  0.0009  0.2167 -0.6475  1644-11-20 -4.276 15.263 54.364  1672-03-19
 1700  0.1243  0.5873 -2.1190  1798-02-28 -0.0018  0.2305 -0.6727  1772-06-29 -3.048 14.247 47.065  1704-03-20
 1800  0.0347  0.5794 -2.0285  1868-10-18 -0.0009  0.2255  0.6840  1822-04-29 -0.855 13.896 -45.887  1803-02-19
 1900 -0.1307  0.5872 -2.1898  1962-09-26 -0.0042  0.2290 -0.6846  1927-10-16  3.186 14.080 51.287  1962-09-23
 2000 -0.2348  0.6383 -2.5824  2003-02-16 -0.0012  0.2214 -0.7537  2082-11-26  5.723 15.693 56.296  2003-02-19
 2100 -0.2545  0.6548 -2.4636  2117-10-29 -0.0021  0.2292 -0.7411  2130-11-20  6.214 16.087 47.470  2176-02-19
 2200 -0.2808  0.6826 -2.7632  2240-03-06 -0.0031  0.2140 -0.6443  2238-01-07  6.850 16.611 62.933  2240-02-19
 2300  0.0319  0.6158 -2.4384  2304-12-02  0.0003  0.2255  0.6424  2308-05-25 -0.795 14.812 -52.575  2335-02-19
 2400  0.2077  0.6531  2.5077  2461-01-01 -0.0026  0.2210  0.6669  2415-06-15 -5.066 15.722 -52.805  2460-12-21
 2500  0.4571  0.7811  2.8643  2540-02-10 -0.0002  0.2259 -0.6961  2592-12-17 -11.133 19.088 -65.406  2569-05-20
 2600  0.7376  0.9718  3.2159  2619-04-06  0.0013  0.2214 -0.6785  2616-12-17 -17.956 23.854 -74.053  2665-12-21
 2700  0.5134  0.8409  2.7701  2777-03-28  0.0043  0.2397 -0.8089  2748-01-16 -12.470 20.504 -57.198  2700-06-21
 2800  0.6207  0.9443  2.9517  2824-04-22  0.0057  0.2319  0.6649  2877-06-30 -15.114 22.997 -69.313  2824-04-19
 2900  0.0284  0.7756 -2.8277  2970-01-03  0.0125  0.2604  0.8439  2973-07-15 -0.704 18.679 57.030  2969-12-21
 3000 -0.0094  0.6878 -2.1430  3000-12-30 -0.0163  0.1945  0.4042  3000-07-11  1.547 16.900 41.490  3000-12-22
Seasons, all years   -2.222  37.964 155.518 -1390-03-22
Other 8, all years   -2.363  38.055 -178.191 -1986-05-24
```

</details>

<details>
<summary>Raw</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All  9.6870 17.3086 82.1245 -1998-12-14 -12.7653 94.4336 -368.6060 -1999-07-22 -235.869 417.912 -1951.297 -1999-12-20
-2000 38.4530 46.9559 82.1245 -1998-12-14 -34.4062 230.2254 -368.6060 -1999-07-22 -936.265 1133.007 -1951.297 -1999-12-20
-1900 36.4380 44.1872 77.3024 -1883-12-28 -33.5024 218.5642 -351.3802 -1899-07-22 -887.234 1066.339 -1834.703 -1883-12-20
-1800 33.0909 40.3814 72.4106 -1795-12-20 -32.5838 207.2525 -333.9386 -1800-07-24 -805.694 974.463 -1722.867 -1795-12-20
-1700 30.2601 36.9923 65.4177 -1679-01-05 -31.6588 196.2193 -316.7229 -1700-07-24 -736.843 892.787 -1536.442 -1700-12-21
-1600 27.5720 33.7959 61.5077 -1600-12-26 -30.7348 185.5518 -300.3859 -1598-07-24 -671.349 815.613 -1444.434 -1600-12-20
-1500 24.6105 30.4283 54.8458 -1495-01-08 -29.8136 175.1625 -284.6820 -1499-07-27 -599.264 734.395 -1280.201 -1496-12-20
-1400 23.0734 28.2930 51.4946 -1380-01-03 -28.8892 165.0947 -269.2888 -1400-07-29 -561.817 682.865 -1194.563 -1396-01-20
-1300 20.8430 25.7084 47.8815 -1300-01-06 -27.9650 155.3618 -254.2475 -1300-07-29 -507.486 620.484 -1134.062 -1300-01-19
-1200 19.9457 24.2059 44.3802 -1169-01-08 -27.0366 145.9197 -239.2564 -1199-08-01 -485.631 584.291 -1028.779 -1193-01-19
-1100 18.9777 22.7509 41.9104 -1097-01-13 -26.1152 136.8207 -225.1432 -1099-07-31 -462.128 549.344 -1004.039 -1097-01-20
-1000 17.9271 21.2185 37.7888  -990-01-14 -25.1943 128.0158 -211.6490  -997-08-01 -436.518 512.426 -888.869  -990-01-19
 -900 17.8837 20.5810 36.6761  -862-01-05 -24.2723 119.5390 -198.5942  -900-08-02 -435.464 497.260 -870.794  -885-01-20
 -800 16.6290 18.9595 34.4095  -798-01-17 -23.3447 111.3563 -185.4056  -796-08-04 -404.886 458.182 -820.236  -798-01-19
 -700 16.5676 18.4102 31.9709  -643-01-19 -22.4342 103.4805 -173.2859  -699-08-05 -403.387 445.142 -765.259  -643-01-19
 -600 15.6096 17.1777 31.0828  -595-01-24 -21.5178 95.9243 -161.3285  -599-08-04 -380.090 415.504 -733.275  -595-01-19
 -500 14.8980 16.1945 27.3293  -432-01-28 -20.6048 88.6375 -149.6993  -500-08-07 -362.784 391.868 -640.082  -464-01-20
 -400 14.3215 15.4201 27.2125  -400-01-30 -19.6960 81.6927 -138.8170  -398-08-07 -348.708 373.202 -624.189  -400-01-20
 -300 12.8605 13.8522 23.2820  -296-01-20 -18.7928 75.0286 -128.0303  -299-08-11 -313.131 335.252 -555.487  -296-01-20
 -200 12.2621 13.0989 23.3268  -197-02-05 -17.8908 68.6653 -117.8368  -197-08-12 -298.563 317.124 -528.490  -197-01-20
 -100 10.4170 11.2173 19.6584  -089-02-14 -16.9958 62.6228 -108.4278  -100-08-12 -253.612 271.517 -460.748  -089-01-20
    0  9.2343  9.9060 18.2682  0006-02-11 -16.1008 56.8410 -98.9309  0000-08-10 -224.875 239.895 -417.184  0006-02-18
  100  7.6775  8.3042 16.1261  0110-01-31 -15.2144 51.3698 -89.8439  0101-08-16 -186.943 201.111 -362.946  0110-01-19
  200  5.9340  6.4808 12.8208  0201-02-17 -14.3327 46.1729 -81.6548  0201-08-13 -144.483 156.928 -305.280  0201-02-18
  300  5.1063  5.5599 11.8708  0321-02-17 -13.4558 41.2621 -73.3837  0300-08-18 -124.313 134.663 -284.409  0321-02-19
  400  3.6129  4.0739  9.4168  0409-02-06 -12.5834 36.6378 -65.8700  0402-08-17 -87.952 98.661 -207.180  0409-02-18
  500  3.2984  3.6458  8.1818  0524-02-24 -11.7202 32.3027 -58.5569  0501-08-22 -80.306 88.331 -188.334  0524-02-19
  600  2.7194  3.0563  6.9662  0612-02-13 -10.8611 28.2654 -51.7018  0600-08-26 -66.248 74.160 -154.272  0611-02-19
  700  2.4381  2.7104  5.9967  0775-02-05 -10.0078 24.5032 -45.3673  0705-08-21 -59.372 65.713 -141.707  0799-02-18
  800  2.5292  2.7373  6.1835  0815-02-19 -9.1638 21.0544 -39.8065  0800-08-18 -61.575 66.415 -148.523  0815-02-18
  900  2.0644  2.2543  5.6433  0962-03-09 -8.3240 17.8676 -33.8776  0906-08-25 -50.257 54.797 -127.666  0994-02-18
 1000  2.2193  2.3620  5.3496  1026-02-25 -7.4946 14.9640 -28.9753  1003-08-27 -54.021 57.550 -115.261  1002-03-21
 1100  1.6725  1.8534  4.4623  1105-03-22 -6.6688 12.3504 -24.2305  1102-09-02 -40.731 45.305 -108.503  1105-03-21
 1200  1.5643  1.7375  4.1436  1293-02-17 -5.8532  9.9899 -19.7391  1204-08-30 -38.118 42.510 -98.589  1293-02-17
 1300  1.1852  1.3988  3.6799  1325-02-19 -5.0449  7.9249 -16.0599  1303-09-06 -28.858 34.139 -88.024  1325-02-18
 1400  0.8814  1.1218  3.0019  1418-05-17 -4.2444  6.1208 -12.6937  1400-09-07 -21.464 27.392 -67.406  1418-05-22
 1500  0.7009  0.9589  2.7689  1536-01-29 -3.4545  4.5737 -9.6825  1505-09-01 -17.059 23.541 -62.142  1527-08-24
 1600  0.4263  0.7349  2.6570  1656-01-16 -2.6704  3.2787 -7.1346  1601-09-13 -10.360 18.003 -54.695  1656-01-20
 1700  0.2522  0.6278  2.1646  1739-06-11 -1.8983  2.1973 -4.9912  1700-08-22 -6.161 15.247 -47.647  1739-06-22
 1800  0.0816  0.5867  2.0869  1803-02-18 -1.1318  1.3091 -3.1283  1804-09-22 -1.998 14.078 -48.166  1803-02-19
 1900 -0.1240  0.5858 -2.1864  1962-09-26 -0.3792  0.6470 -2.0247  1903-08-05  3.023 14.045 51.204  1962-09-23
 2000 -0.2281  0.6360 -2.5824  2003-02-16  0.3703  0.6373  1.8913  2081-02-04  5.561 15.639 56.295  2003-02-19
 2100 -0.2081  0.6381 -2.4354  2117-10-29  1.1060  1.2795  3.1431  2195-03-29  5.084 15.690 46.385  2161-01-19
 2200 -0.1553  0.6460 -2.6311  2240-03-06  1.8313  2.1243  4.6945  2291-03-15  3.794 15.734 60.027  2240-02-19
 2300  0.2754  0.6871  2.6154  2382-04-16  2.5505  3.1691  6.9672  2396-03-07 -6.725 16.613 -60.086  2382-03-20
 2400  0.6078  0.8851  2.8062  2491-09-20  3.2526  4.4085  9.3451  2495-03-12 -14.808 21.483 -64.631  2491-09-22
 2500  1.0518  1.2520  3.5172  2586-10-16  3.9490  5.9076 12.3388  2599-03-16 -25.614 30.594 -80.345  2569-05-20
 2600  1.5645  1.7105  4.0598  2619-04-06  4.6333  7.6500 15.6664  2698-03-21 -38.091 41.857 -90.391  2680-09-22
 2700  1.6097  1.7897  4.0487  2777-03-28  5.3076  9.6460 19.1475  2793-03-19 -39.165 43.727 -97.223  2776-09-22
 2800  2.0232  2.2111  4.4176  2856-04-22  5.9685 11.9232 22.9694  2899-03-25 -49.265 54.062 -104.287  2824-04-19
 2900  1.7735  2.0675  4.4651  2975-09-10  6.6224 14.4486 27.4530  2997-03-17 -43.196 50.624 -107.460  2975-09-22
 3000  1.9214  2.2338  3.7220  3000-10-01  6.9088 15.7663 27.1629  3000-03-11 -45.447 53.319 -76.131  3000-09-22
Seasons, all years  -235.813 412.493 -1951.297 -1999-12-20
Other 8, all years  -235.897 420.595 -1803.357 -1998-01-19
```

</details>

<details>
<summary>Ab</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All  0.0986  1.5373 -7.4926 -1390-04-07  0.0121  1.5440  9.5565 -1992-03-06 -2.399 37.434 -169.954 -1986-05-24
-2000  2.7679  3.1229  7.3307 -1986-05-08  0.1181  5.6172  9.5565 -1992-03-06 -67.382 76.009 -169.954 -1986-05-24
-1900  2.6456  2.9792  7.4542 -1858-01-02  0.0932  4.8319  8.2474 -1879-03-12 -64.412 72.358 -161.791 -1890-05-24
-1800  1.1335  1.8792  5.6545 -1763-12-22  0.0747  4.1720  7.3471 -1791-03-06 -27.551 45.850 -134.163 -1763-12-20
-1700  0.0813  1.3083  4.2556 -1679-02-04  0.0632  3.5579 -6.4130 -1678-09-11 -2.012 31.770 93.522 -1674-03-22
-1600 -0.8847  1.6166 -4.8191 -1502-07-28  0.0453  3.0595 -5.6030 -1595-09-10 21.534 39.297 113.665 -1502-07-24
-1500 -2.1782  2.5108 -6.6822 -1438-03-24  0.0382  2.5932  4.9275 -1500-03-04 53.020 61.271 162.826 -1438-04-22
-1400 -2.1031  2.4349 -7.4926 -1390-04-07  0.0287  2.1903  4.3622 -1393-03-13 51.211 59.212 163.641 -1390-04-22
-1300 -2.7759  3.0032 -6.4962 -1280-12-10  0.0204  1.8437 -3.7543 -1287-09-12 67.618 73.161 141.318 -1235-07-25
-1200 -2.1703  2.4945 -6.1952 -1107-03-29  0.0135  1.5330 -3.4348 -1192-09-10 52.865 60.722 142.645 -1107-03-20
-1100 -1.6881  2.0146 -6.2186 -1059-04-03  0.0111  1.2882  2.8217 -1078-03-17 41.069 48.961 139.340 -1059-03-21
-1000 -1.3423  1.7781 -5.6058  -949-12-08  0.0053  1.0624 -2.5146  -989-09-18 32.677 43.334 127.304  -949-11-21
 -900 -0.0423  1.1214  3.9072  -862-02-01  0.0029  0.9028  2.2319  -883-03-18  1.018 27.280 -79.732  -814-01-19
 -800 -0.0063  1.1345  4.0728  -707-02-04  0.0053  0.7583  1.9030  -787-03-16  0.162 27.571 -83.774  -755-02-18
 -700  1.1717  1.6559  5.0554  -611-01-23  0.0008  0.6410 -1.8146  -682-09-17 -28.507 40.421 -116.712  -611-02-18
 -600  1.4011  1.7963  4.9687  -595-01-24  0.0017  0.5684 -1.5850  -599-09-27 -34.124 43.944 -106.066  -595-02-19
 -500  1.8258  2.1283  5.3295  -408-06-05  0.0024  0.4725 -1.3272  -479-09-24 -44.487 52.044 -131.075  -408-05-22
 -400  2.3347  2.5320  5.6646  -400-01-30  0.0001  0.4396  1.4110  -373-03-28 -56.846 61.787 -117.368  -328-01-19
 -300  1.9092  2.1236  4.8261  -221-02-04  0.0010  0.3909 -1.2107  -284-09-25 -46.480 51.718 -111.911  -277-06-23
 -200  2.2964  2.4743  6.0010  -197-02-06  0.0025  0.3669 -1.1235  -196-09-17 -55.907 60.165 -138.512  -149-02-19
 -100  1.3875  1.6689  4.6059  -089-02-15  0.0013  0.3507 -1.1201  -065-10-04 -33.750 40.583 -104.510  -078-02-19
    0  1.0918  1.3980  4.6381  0078-01-28  0.0032  0.3375 -0.9752  0007-10-07 -26.617 34.002 -96.572  0038-02-18
  100  0.3739  1.0250  3.7919  0110-01-31  0.0043  0.3196  1.0300  0113-03-28 -9.108 25.037 -79.189  0125-02-18
  200 -0.5789  0.9915 -3.4257  0202-12-13  0.0042  0.3127 -0.8905  0290-10-10 14.100 24.075 75.962  0234-12-21
  300 -0.6637  1.0499 -3.5311  0378-10-05  0.0049  0.2991 -0.9075  0314-09-25 16.179 25.483 76.068  0378-09-23
  400 -1.4613  1.6643 -4.1411  0439-12-28  0.0058  0.2846  0.9426  0419-12-08 35.598 40.527 95.208  0425-05-21
  500 -1.1267  1.3658 -3.6460  0583-01-11  0.0051  0.2783  0.7844  0599-04-06 27.441 33.268 84.448  0506-04-21
  600 -1.1030  1.3311 -4.0403  0662-05-14  0.0054  0.2706  0.7660  0638-12-15 26.821 32.542 91.952  0662-05-22
  700 -0.8274  1.1407 -4.4683  0709-05-08  0.0063  0.2603  0.7588  0778-04-30 20.138 27.726 102.672  0709-05-22
  800 -0.2248  0.7405 -2.7030  0820-01-12  0.0043  0.2557  0.7739  0881-12-07  5.481 17.887 54.742  0866-12-21
  900 -0.2233  0.7440 -2.8373  0914-01-04  0.0057  0.2535 -0.8401  0979-10-18  5.443 18.080 63.231  0914-01-20
 1000  0.3536  0.7728  2.7772  1050-02-26  0.0035  0.2397  0.7286  1084-12-29 -8.592 18.898 -57.080  1097-03-20
 1100  0.1844  0.7214 -2.6369  1151-01-09  0.0047  0.2441  0.7110  1196-12-05 -4.498 17.767 -56.830  1105-03-21
 1200  0.4102  0.7968  2.9402  1293-02-16  0.0033  0.2332  0.7550  1264-04-29 -10.018 19.476 -69.501  1293-02-17
 1300  0.3219  0.7174  2.6000  1325-02-19  0.0031  0.2329 -0.6862  1393-10-24 -7.839 17.348 -62.267  1325-02-18
 1400  0.2660  0.6822  2.3425  1471-10-06  0.0030  0.2233 -0.7355  1465-10-17 -6.480 16.548 55.643  1435-03-21
 1500  0.2910  0.6739  2.5600  1536-01-29  0.0005  0.2336 -0.7075  1596-11-15 -7.080 16.572 -44.760  1570-11-22
 1600  0.1800  0.6271  2.7419  1656-01-16  0.0009  0.2167 -0.6468  1644-11-20 -4.363 15.352 -56.464  1656-01-20
 1700  0.1279  0.6152  2.2749  1781-12-11 -0.0018  0.2305 -0.6731  1772-06-29 -3.135 14.901 49.709  1704-04-20
 1800  0.0383  0.6227  2.2707  1861-01-04 -0.0009  0.2255  0.6833  1822-04-29 -0.943 14.948 -51.510  1803-02-19
 1900 -0.1271  0.6057 -2.2356  1962-09-26 -0.0042  0.2289 -0.6838  1927-10-16  3.097 14.571 52.825  1962-09-23
 2000 -0.2311  0.6377 -2.3342  2003-02-16 -0.0012  0.2213 -0.7530  2082-11-26  5.634 15.723 50.697  2003-02-19
 2100 -0.2509  0.6336 -2.3295  2117-10-29 -0.0021  0.2292 -0.7403  2130-11-20  6.125 15.644 45.338  2120-06-21
 2200 -0.2771  0.6503 -2.5840  2240-03-06 -0.0031  0.2140 -0.6437  2238-01-07  6.761 15.883 56.640  2240-02-19
 2300  0.0356  0.5994  2.6447  2335-01-25  0.0003  0.2255  0.6416  2308-05-25 -0.884 14.398 -59.007  2335-02-19
 2400  0.2114  0.6417  2.8468  2461-01-01 -0.0026  0.2210  0.6662  2415-06-15 -5.156 15.401 -60.504  2460-12-21
 2500  0.4609  0.7895  3.1805  2540-02-10 -0.0002  0.2259 -0.6954  2592-12-17 -11.225 19.217 -62.222  2587-03-20
 2600  0.7414  0.9693  3.4694  2665-12-21  0.0013  0.2213 -0.6779  2616-12-17 -18.048 23.701 -81.575  2665-12-21
 2700  0.5171  0.8190  2.8965  2777-02-27  0.0043  0.2397 -0.8096  2748-01-16 -12.561 19.901 -55.479  2777-01-20
 2800  0.6244  0.9034  2.9354  2824-04-21  0.0057  0.2319  0.6657  2877-06-30 -15.205 21.914 -69.270  2824-04-19
 2900  0.0322  0.6828  2.5272  2903-01-09  0.0125  0.2604  0.8446  2973-07-15 -0.796 16.399 -52.033  2903-01-20
 3000 -0.0058  0.5584 -1.8298  3000-12-30 -0.0163  0.1945  0.4041  3000-07-11  1.331 13.233 34.282  3000-12-22
Seasons, all years   -2.306  37.428 161.566 -1390-03-22
Other 8, all years   -2.446  37.437 -169.954 -1986-05-24
```

</details>

<details>
<summary>FixR</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All  0.0984  1.5369 -7.4865 -1390-04-07  0.0121  1.5441  9.5558 -1992-03-06 -2.395 37.425 -170.021 -1986-05-24
-2000  2.7687  3.1234  7.3261 -1986-05-08  0.1181  5.6172  9.5558 -1992-03-06 -67.401 76.021 -170.021 -1986-05-24
-1900  2.6464  2.9796  7.4436 -1858-01-02  0.0932  4.8319  8.2469 -1879-03-12 -64.432 72.370 -161.592 -1890-05-24
-1800  1.1342  1.8789  5.6442 -1763-12-22  0.0747  4.1721  7.3470 -1791-03-06 -27.569 45.840 -133.920 -1763-12-20
-1700  0.0820  1.3073  4.2450 -1679-02-04  0.0632  3.5579 -6.4124 -1678-09-11 -2.029 31.748 93.334 -1674-03-22
-1600 -0.8841  1.6154 -4.8194 -1502-07-28  0.0453  3.0595 -5.6024 -1595-09-10 21.519 39.269 113.804 -1502-07-24
-1500 -2.1776  2.5097 -6.6742 -1438-03-24  0.0382  2.5933  4.9282 -1500-03-04 53.006 61.243 162.604 -1438-04-22
-1400 -2.1025  2.4340 -7.4865 -1390-04-07  0.0287  2.1904  4.3615 -1393-03-13 51.197 59.191 163.823 -1390-04-22
-1300 -2.7754  3.0023 -6.4867 -1280-12-10  0.0204  1.8438 -3.7536 -1287-09-12 67.604 73.139 141.104 -1235-07-25
-1200 -2.1698  2.4936 -6.1876 -1107-03-29  0.0135  1.5330 -3.4341 -1192-09-10 52.852 60.698 142.626 -1107-03-20
-1100 -1.6877  2.0136 -6.2118 -1059-04-03  0.0111  1.2882  2.8211 -1078-03-17 41.057 48.939 139.573 -1059-03-21
-1000 -1.3419  1.7771 -5.6008  -949-12-08  0.0053  1.0624 -2.5140  -989-09-18 32.667 43.307 127.285  -949-11-21
 -900 -0.0419  1.1202  3.8999  -862-02-01  0.0029  0.9028  2.2326  -883-03-18  1.009 27.253 -79.565  -814-01-19
 -800 -0.0060  1.1334  4.0643  -707-02-04  0.0053  0.7583  1.9025  -787-03-16  0.154 27.546 -83.577  -755-02-18
 -700  1.1720  1.6554  5.0454  -611-01-23  0.0008  0.6410 -1.8154  -682-09-17 -28.515 40.408 -116.489  -611-02-18
 -600  1.4014  1.7960  4.9590  -595-01-24  0.0017  0.5684 -1.5847  -599-09-27 -34.131 43.937 -105.957  -595-02-19
 -500  1.8260  2.1281  5.3327  -401-09-24  0.0024  0.4725 -1.3278  -479-09-24 -44.493 52.039 -130.969  -408-05-22
 -400  2.3349  2.5318  5.6552  -400-01-30  0.0001  0.4396  1.4103  -373-03-28 -56.850 61.784 -117.195  -328-01-19
 -300  1.9094  2.1234  4.8167  -221-02-04  0.0010  0.3909 -1.2108  -284-09-25 -46.482 51.714 -111.761  -277-06-23
 -200  2.2965  2.4742  5.9917  -197-02-06  0.0025  0.3669 -1.1242  -196-09-17 -55.909 60.161 -138.292  -149-02-19
 -100  1.3875  1.6686  4.5964  -089-02-15  0.0013  0.3507 -1.1209  -065-10-04 -33.753 40.579 -104.429  -078-02-19
    0  1.0919  1.3977  4.6287  0078-01-28  0.0032  0.3375 -0.9745  0007-10-07 -26.618 33.991 -96.361  0038-02-18
  100  0.3739  1.0245  3.7886  0110-01-31  0.0043  0.3196  1.0294  0113-03-28 -9.107 25.024 -78.965  0125-02-18
  200 -0.5790  0.9911 -3.4192  0202-12-13  0.0042  0.3127 -0.8913  0290-10-10 14.103 24.073 75.777  0234-12-21
  300 -0.6638  1.0497 -3.5360  0378-10-05  0.0049  0.2991 -0.9068  0314-09-25 16.182 25.472 75.818  0378-09-23
  400 -1.4615  1.6643 -4.1451  0439-12-28  0.0058  0.2846  0.9432  0419-12-08 35.602 40.527 95.025  0425-05-21
  500 -1.1269  1.3658 -3.6422  0583-01-11  0.0051  0.2783  0.7852  0599-04-06 27.445 33.269 84.310  0506-04-21
  600 -1.1032  1.3311 -4.0328  0662-05-14  0.0054  0.2707  0.7661  0638-12-15 26.827 32.537 92.087  0662-05-22
  700 -0.8276  1.1407 -4.4644  0709-05-08  0.0063  0.2603  0.7581  0778-04-30 20.145 27.732 102.809  0709-05-22
  800 -0.2251  0.7403 -2.6964  0820-01-12  0.0043  0.2557  0.7746  0881-12-07  5.490 17.883 54.786  0866-12-21
  900 -0.2236  0.7439 -2.8474  0914-01-04  0.0057  0.2535 -0.8409  0979-10-18  5.452 18.074 63.032  0914-01-20
 1000  0.3532  0.7725  2.7703  1050-02-26  0.0035  0.2397  0.7279  1084-12-29 -8.583 18.894 -56.870  1097-03-20
 1100  0.1840  0.7211 -2.6303  1151-01-09  0.0047  0.2441  0.7116  1196-12-05 -4.488 17.755 -56.657  1105-03-21
 1200  0.4098  0.7965  2.9312  1293-02-16  0.0033  0.2332  0.7542  1264-04-29 -10.006 19.469 -69.325  1293-02-17
 1300  0.3214  0.7171  2.5916  1325-02-19  0.0031  0.2329 -0.6870  1393-10-24 -7.825 17.342 -62.076  1325-02-18
 1400  0.2654  0.6819  2.3506  1471-10-06  0.0030  0.2233 -0.7360  1465-10-17 -6.466 16.537 55.447  1435-03-21
 1500  0.2904  0.6736  2.5526  1536-01-29  0.0005  0.2336 -0.7068  1596-11-15 -7.065 16.566 -44.961  1570-11-22
 1600  0.1794  0.6269  2.7474  1656-01-16  0.0009  0.2167 -0.6475  1644-11-20 -4.348 15.343 -56.397  1656-01-20
 1700  0.1272  0.6150  2.2691  1781-12-11 -0.0018  0.2305 -0.6727  1772-06-29 -3.119 14.898 49.490  1704-04-20
 1800  0.0375  0.6226  2.2704  1861-01-04 -0.0009  0.2255  0.6840  1822-04-29 -0.925 14.946 -51.285  1803-02-19
 1900 -0.1279  0.6059 -2.2434  1962-09-26 -0.0042  0.2290 -0.6846  1927-10-16  3.117 14.571 52.940  1962-09-23
 2000 -0.2320  0.6380 -2.3260  2003-02-16 -0.0012  0.2214 -0.7537  2082-11-26  5.654 15.736 50.519  2003-02-19
 2100 -0.2517  0.6339 -2.3381  2117-10-29 -0.0021  0.2292 -0.7411  2130-11-20  6.146 15.646 45.465  2120-06-21
 2200 -0.2780  0.6507 -2.5779  2240-03-06 -0.0031  0.2140 -0.6443  2238-01-07  6.783 15.891 56.823  2240-02-19
 2300  0.0346  0.5993  2.6341  2335-01-25  0.0003  0.2255  0.6424  2308-05-25 -0.862 14.403 -58.837  2335-02-19
 2400  0.2104  0.6413  2.8524  2461-01-01 -0.0026  0.2210  0.6669  2415-06-15 -5.132 15.385 -60.511  2460-12-21
 2500  0.4598  0.7889  3.1709  2540-02-10 -0.0002  0.2259 -0.6961  2592-12-17 -11.199 19.204 -62.300  2587-03-20
 2600  0.7403  0.9685  3.4698  2665-12-21  0.0013  0.2214 -0.6785  2616-12-17 -18.021 23.681 -81.541  2665-12-21
 2700  0.5160  0.8182  2.8878  2777-02-27  0.0043  0.2397 -0.8089  2748-01-16 -12.534 19.876 -55.608  2777-01-20
 2800  0.6233  0.9025  2.9250  2824-04-21  0.0057  0.2319  0.6649  2877-06-30 -15.177 21.898 -69.026  2824-04-19
 2900  0.0310  0.6827  2.5317  2903-01-09  0.0125  0.2604  0.8439  2973-07-15 -0.767 16.396 -51.785  2903-01-20
 3000 -0.0070  0.5583 -1.8242  3000-12-30 -0.0163  0.1945  0.4042  3000-07-11  1.490 13.259 34.456  3000-12-22
Seasons, all years   -2.301  37.423 161.803 -1390-03-22
Other 8, all years   -2.442  37.427 -170.021 -1986-05-24
```

</details>

<details>
<summary>FW</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All  0.0571  1.5529  7.3242 -1986-05-08  0.0009  0.3409  1.4239 -1901-06-30 -1.389 37.814 -169.235 -1986-05-24
-2000  2.4292  2.8117  7.3242 -1986-05-08  0.0137  0.5667  1.4239 -1901-06-30 -59.136 68.598 -169.235 -1986-05-24
-1900  2.3596  2.7170  6.9949 -1858-01-02  0.0061  0.5455  1.3885 -1877-07-06 -57.449 66.119 -162.254 -1890-05-24
-1800  0.8930  1.7396  5.1662 -1763-12-22  0.0024  0.5326  1.2817 -1704-11-05 -21.695 42.573 -125.372 -1798-05-24
-1700 -0.1201  1.3255 -4.1217 -1674-07-31  0.0036  0.5138 -1.2804 -1654-09-10  2.893 32.186 93.811 -1674-07-25
-1600 -1.0527  1.7384 -5.1629 -1506-11-14 -0.0037  0.5117  1.3031 -1524-02-24 25.624 42.179 118.562 -1517-12-20
-1500 -2.3176  2.6537 -6.7977 -1423-11-28 -0.0017  0.4914  1.2565 -1476-03-01 56.415 64.596 157.637 -1438-03-21
-1400 -2.2182  2.5554 -7.3001 -1390-04-07 -0.0037  0.4806  1.2226 -1321-03-03 54.016 62.007 158.539 -1390-03-22
-1300 -2.8706  3.1039 -6.9096 -1280-12-10 -0.0056  0.4650  1.2987 -1218-11-08 69.924 75.463 140.746 -1235-07-25
-1200 -2.2479  2.5785 -6.4118 -1200-11-16 -0.0073  0.4541 -1.2447 -1192-09-10 54.752 62.628 145.404 -1200-11-20
-1100 -1.7513  2.0879 -6.1630 -1092-11-26 -0.0054  0.4362  1.1387 -1039-11-25 42.607 50.611 135.518 -1059-03-21
-1000 -1.3936  1.8503 -5.9965  -949-12-08 -0.0076  0.4326 -1.1121  -909-05-14 33.926 44.963 137.262  -949-11-21
 -900 -0.0837  1.2022  3.7773  -862-02-01 -0.0072  0.4131  1.0851  -859-03-26  2.028 29.217 -74.859  -814-01-19
 -800 -0.0397  1.2343  3.9651  -707-02-04 -0.0024  0.4048  1.1458  -732-11-14  0.976 29.979 84.266  -776-11-20
 -700  1.1449  1.7202  4.8672  -611-01-23 -0.0051  0.3904  1.0947  -684-11-11 -27.854 42.070 -116.070  -611-02-18
 -600  1.3796  1.8554  4.8041  -528-03-09 -0.0028  0.3843  1.1057  -553-11-27 -33.600 45.477 -112.851  -527-05-22
 -500  1.8085  2.1679  5.6613  -408-06-05 -0.0009  0.3654 -1.0131  -483-01-28 -44.066 53.122 -139.443  -408-05-22
 -400  2.3207  2.5520  5.5003  -400-01-30 -0.0023  0.3646  1.0478  -373-03-28 -56.506 62.406 -125.163  -361-05-23
 -300  1.8979  2.1356  4.7972  -277-06-25 -0.0007  0.3459  0.9743  -246-11-16 -46.203 52.137 -119.398  -277-06-23
 -200  2.2872  2.4746  5.8622  -197-02-06  0.0012  0.3404  0.9699  -115-12-01 -55.681 60.304 -137.056  -149-02-19
 -100  1.3798  1.6652  4.6496  -042-03-10  0.0004  0.3279  1.0999  -067-12-07 -33.564 40.615 -103.039  -078-02-19
    0  1.0854  1.4004  4.4732  0006-02-12  0.0025  0.3238  0.9133  0005-11-28 -26.459 34.156 -94.735  0038-02-18
  100  0.3683  1.0444  3.6142  0110-02-11  0.0039  0.3077  0.9379  0113-03-28 -8.971 25.550 -77.131  0125-02-18
  200 -0.5839  1.0321 -3.7876  0202-12-13  0.0039  0.3058 -0.8430  0290-10-10 14.221 24.966 84.154  0234-12-21
  300 -0.6682  1.0964 -3.7861  0378-11-17  0.0047  0.2945 -0.8597  0314-09-25 16.288 26.507 81.201  0378-10-23
  400 -1.4655  1.6903 -4.4903  0439-12-28  0.0057  0.2829  0.9492  0419-12-08 35.699 41.018 94.443  0486-12-20
  500 -1.1306  1.3908 -3.9525  0583-01-11  0.0051  0.2777 -0.7834  0537-02-03 27.535 33.744 86.078  0583-01-19
  600 -1.1067  1.3456 -4.0719  0676-12-18  0.0054  0.2703  0.7671  0638-12-15 26.912 32.753 94.731  0629-12-21
  700 -0.8310  1.1560 -4.1853  0709-05-08  0.0063  0.2604  0.7572  0710-12-08 20.227 27.989 94.797  0709-05-22
  800 -0.2284  0.7680 -3.0167  0820-01-12  0.0042  0.2554  0.7754  0881-12-07  5.569 18.506 63.293  0866-12-21
  900 -0.2268  0.7998 -3.1901  0914-01-04  0.0057  0.2534 -0.8388  0979-10-18  5.530 19.380 70.556  0913-12-21
 1000  0.3500  0.8574 -2.7879  1072-01-11  0.0035  0.2396  0.7277  1084-12-29 -8.506 21.002 -57.621  1087-06-22
 1100  0.1809  0.8326 -2.9725  1151-01-08  0.0047  0.2440  0.7117  1196-12-05 -4.413 20.464 63.089  1119-01-20
 1200  0.4067  0.9144  2.8539  1205-06-24  0.0033  0.2332  0.7540  1264-04-29 -9.932 22.389 -68.855  1205-06-21
 1300  0.3184  0.8282  2.7150  1301-07-11  0.0031  0.2329 -0.6869  1393-10-24 -7.752 20.117 -61.927  1301-07-23
 1400  0.2624  0.7681  2.5203  1418-06-14  0.0030  0.2233 -0.7360  1465-10-17 -6.393 18.686 56.077  1435-03-21
 1500  0.2875  0.7168 -2.2972  1593-02-13  0.0005  0.2336 -0.7067  1596-11-15 -6.993 17.654 -49.611  1527-08-24
 1600  0.1764  0.6219  2.4087  1656-01-16  0.0009  0.2167 -0.6475  1644-11-20 -4.276 15.263 54.364  1672-03-19
 1700  0.1243  0.5873 -2.1190  1798-02-28 -0.0018  0.2305 -0.6727  1772-06-29 -3.048 14.247 47.065  1704-03-20
 1800  0.0347  0.5794 -2.0285  1868-10-18 -0.0009  0.2255  0.6840  1822-04-29 -0.855 13.896 -45.887  1803-02-19
 1900 -0.1307  0.5872 -2.1898  1962-09-26 -0.0042  0.2290 -0.6846  1927-10-16  3.186 14.080 51.287  1962-09-23
 2000 -0.2348  0.6383 -2.5824  2003-02-16 -0.0012  0.2214 -0.7537  2082-11-26  5.723 15.693 56.296  2003-02-19
 2100 -0.2545  0.6548 -2.4636  2117-10-29 -0.0021  0.2292 -0.7411  2130-11-20  6.214 16.087 47.470  2176-02-19
 2200 -0.2808  0.6826 -2.7632  2240-03-06 -0.0031  0.2140 -0.6443  2238-01-07  6.850 16.611 62.933  2240-02-19
 2300  0.0319  0.6158 -2.4384  2304-12-02  0.0003  0.2255  0.6424  2308-05-25 -0.795 14.812 -52.575  2335-02-19
 2400  0.2077  0.6531  2.5077  2461-01-01 -0.0026  0.2210  0.6669  2415-06-15 -5.066 15.722 -52.805  2460-12-21
 2500  0.4571  0.7811  2.8643  2540-02-10 -0.0002  0.2259 -0.6961  2592-12-17 -11.133 19.088 -65.406  2569-05-20
 2600  0.7376  0.9718  3.2159  2619-04-06  0.0013  0.2214 -0.6785  2616-12-17 -17.956 23.854 -74.053  2665-12-21
 2700  0.5134  0.8409  2.7701  2777-03-28  0.0043  0.2397 -0.8090  2748-01-16 -12.470 20.504 -57.198  2700-06-21
 2800  0.6207  0.9443  2.9516  2824-04-22  0.0057  0.2319  0.6650  2877-06-30 -15.114 22.997 -69.313  2824-04-19
 2900  0.0284  0.7756 -2.8277  2970-01-03  0.0125  0.2607  0.8444  2973-07-15 -0.704 18.679 57.030  2969-12-21
 3000 -0.0094  0.6878 -2.1430  3000-12-30 -0.0163  0.1954  0.4047  3000-07-11  1.547 16.900 41.490  3000-12-22
Seasons, all years   -1.295  37.784 158.539 -1390-03-22
Other 8, all years   -1.436  37.830 -169.235 -1986-05-24
```

</details>

<details>
<summary>FA</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All  0.0605  1.5285 -7.6136 -1390-04-07  0.0009  0.3409  1.4236 -1901-06-30 -1.472 37.222 166.690 -1390-04-22
-2000  2.4323  2.8289  6.9748 -1986-05-08  0.0137  0.5667  1.4236 -1901-06-30 -59.211 68.866 -160.998 -1986-05-24
-1900  2.3627  2.7307  7.1677 -1858-01-02  0.0061  0.5455  1.3894 -1877-07-06 -57.524 66.302 -154.179 -1890-05-24
-1800  0.8961  1.7420  5.4122 -1763-12-22  0.0024  0.5326  1.2809 -1704-11-05 -21.769 42.532 -128.402 -1763-12-20
-1700 -0.1170  1.3106 -4.2347 -1674-07-18  0.0036  0.5139 -1.2811 -1654-09-10  2.817 31.824 98.700 -1674-03-22
-1600 -1.0495  1.7095 -4.9692 -1502-07-28 -0.0037  0.5117  1.3037 -1524-02-24 25.547 41.561 117.349 -1502-07-24
-1500 -2.3145  2.6296 -6.8151 -1438-03-24 -0.0017  0.4914  1.2558 -1476-03-01 56.337 64.154 166.177 -1438-04-22
-1400 -2.2151  2.5322 -7.6136 -1390-04-07 -0.0037  0.4806  1.2234 -1321-03-03 53.939 61.583 166.690 -1390-04-22
-1300 -2.8675  3.0878 -6.5932 -1280-12-10 -0.0056  0.4651  1.2984 -1218-11-08 69.847 75.222 143.497 -1235-07-25
-1200 -2.2447  2.5601 -6.2629 -1107-03-29 -0.0073  0.4541 -1.2454 -1192-09-10 54.675 62.321 144.332 -1107-03-20
-1100 -1.7481  2.0650 -6.2797 -1059-04-03 -0.0054  0.4362  1.1391 -1039-11-25 42.529 50.191 140.859 -1059-03-21
-1000 -1.3904  1.8154 -5.6536  -949-12-08 -0.0076  0.4326 -1.1128  -909-05-14 33.847 44.240 128.427  -949-11-21
 -900 -0.0805  1.1237  3.8680  -862-02-01 -0.0072  0.4131  1.0854  -859-03-26  1.949 27.332 -78.891  -814-01-19
 -800 -0.0365  1.1354  4.0457  -707-02-04 -0.0024  0.4048  1.1465  -732-11-14  0.897 27.585 -83.031  -755-02-18
 -700  1.1481  1.6396  5.0341  -611-01-23 -0.0051  0.3904  1.0951  -684-11-11 -27.932 40.023 -116.193  -611-02-18
 -600  1.3828  1.7820  4.9482  -595-01-24 -0.0028  0.3843  1.1065  -553-11-27 -33.679 43.594 -105.567  -595-02-19
 -500  1.8117  2.1164  5.3171  -408-06-05 -0.0009  0.3654 -1.0137  -483-01-28 -44.146 51.755 -130.761  -408-05-22
 -400  2.3240  2.5221  5.6523  -400-01-30 -0.0023  0.3646  1.0486  -373-03-28 -56.587 61.547 -117.129  -328-01-19
 -300  1.9012  2.1164  4.8188  -221-02-04 -0.0007  0.3459  0.9747  -246-11-16 -46.285 51.543 -111.695  -277-06-23
 -200  2.2905  2.4688  5.9942  -197-02-06  0.0012  0.3404  0.9706  -115-12-01 -55.762 60.031 -138.369  -149-02-19
 -100  1.3831  1.6652  4.6010  -089-02-15  0.0004  0.3279  1.1003  -067-11-28 -33.645 40.494 -104.395  -078-02-19
    0  1.0887  1.3956  4.6352  0078-01-28  0.0025  0.3238  0.9125  0005-11-28 -26.540 33.943 -96.493  0038-02-18
  100  0.3716  1.0241  3.7893  0110-01-31  0.0039  0.3077  0.9385  0113-03-28 -9.054 25.016 -79.131  0125-02-18
  200 -0.5805  0.9924 -3.4275  0202-12-13  0.0039  0.3058 -0.8422  0290-10-10 14.138 24.096 76.001  0234-12-21
  300 -0.6648  1.0506 -3.5320  0378-10-05  0.0047  0.2945 -0.8605  0314-09-25 16.205 25.499 76.091  0378-09-23
  400 -1.4620  1.6650 -4.1418  0439-12-28  0.0057  0.2829  0.9486  0419-12-08 35.616 40.542 95.227  0425-05-21
  500 -1.1271  1.3662 -3.6464  0583-01-11  0.0051  0.2777 -0.7828  0537-02-03 27.452 33.278 84.462  0506-04-21
  600 -1.1033  1.3314 -4.0406  0662-05-14  0.0054  0.2702  0.7670  0638-12-15 26.829 32.548 91.959  0662-05-22
  700 -0.8275  1.1409 -4.4686  0709-05-08  0.0063  0.2604  0.7566  0710-12-08 20.142 27.729 102.678  0709-05-22
  800 -0.2250  0.7405 -2.7031  0820-01-12  0.0042  0.2554  0.7747  0881-12-07  5.484 17.888 54.744  0866-12-21
  900 -0.2233  0.7440 -2.8373  0914-01-04  0.0057  0.2533 -0.8381  0979-10-18  5.445 18.081 63.233  0914-01-20
 1000  0.3535  0.7728  2.7772  1050-02-26  0.0035  0.2396  0.7284  1084-12-29 -8.591 18.898 -57.079  1097-03-20
 1100  0.1844  0.7214 -2.6370  1151-01-09  0.0047  0.2440  0.7111  1196-12-05 -4.497 17.767 -56.829  1105-03-21
 1200  0.4102  0.7968  2.9402  1293-02-16  0.0033  0.2332  0.7547  1264-04-29 -10.018 19.476 -69.501  1293-02-17
 1300  0.3219  0.7174  2.6000  1325-02-19  0.0031  0.2329 -0.6862  1393-10-24 -7.839 17.348 -62.267  1325-02-18
 1400  0.2660  0.6822  2.3425  1471-10-06  0.0030  0.2233 -0.7354  1465-10-17 -6.480 16.548 55.643  1435-03-21
 1500  0.2910  0.6739  2.5600  1536-01-29  0.0005  0.2336 -0.7075  1596-11-15 -7.080 16.572 -44.760  1570-11-22
 1600  0.1800  0.6271  2.7419  1656-01-16  0.0009  0.2167 -0.6468  1644-11-20 -4.363 15.352 -56.464  1656-01-20
 1700  0.1279  0.6152  2.2749  1781-12-11 -0.0018  0.2305 -0.6731  1772-06-29 -3.135 14.901 49.709  1704-04-20
 1800  0.0383  0.6227  2.2707  1861-01-04 -0.0009  0.2255  0.6833  1822-04-29 -0.943 14.948 -51.510  1803-02-19
 1900 -0.1271  0.6057 -2.2356  1962-09-26 -0.0042  0.2289 -0.6838  1927-10-16  3.097 14.571 52.825  1962-09-23
 2000 -0.2311  0.6377 -2.3342  2003-02-16 -0.0012  0.2213 -0.7530  2082-11-26  5.634 15.723 50.697  2003-02-19
 2100 -0.2509  0.6336 -2.3295  2117-10-29 -0.0021  0.2292 -0.7403  2130-11-20  6.125 15.644 45.338  2120-06-21
 2200 -0.2771  0.6503 -2.5840  2240-03-06 -0.0031  0.2140 -0.6437  2238-01-07  6.761 15.883 56.640  2240-02-19
 2300  0.0356  0.5994  2.6447  2335-01-25  0.0003  0.2255  0.6416  2308-05-25 -0.884 14.398 -59.007  2335-02-19
 2400  0.2114  0.6417  2.8467  2461-01-01 -0.0026  0.2210  0.6662  2415-06-15 -5.156 15.401 -60.504  2460-12-21
 2500  0.4609  0.7895  3.1805  2540-02-10 -0.0002  0.2259 -0.6954  2592-12-17 -11.225 19.217 -62.222  2587-03-20
 2600  0.7414  0.9693  3.4694  2665-12-21  0.0013  0.2213 -0.6779  2616-12-17 -18.048 23.701 -81.575  2665-12-21
 2700  0.5171  0.8190  2.8965  2777-02-27  0.0043  0.2397 -0.8097  2748-01-16 -12.561 19.901 -55.479  2777-01-20
 2800  0.6244  0.9034  2.9354  2824-04-21  0.0057  0.2319  0.6658  2877-06-30 -15.205 21.914 -69.270  2824-04-19
 2900  0.0322  0.6828  2.5272  2903-01-09  0.0125  0.2607  0.8452  2973-07-15 -0.796 16.399 -52.033  2903-01-20
 3000 -0.0058  0.5584 -1.8298  3000-12-30 -0.0163  0.1953  0.4046  3000-07-11  1.331 13.233 34.282  3000-12-22
Seasons, all years   -1.378  37.247 164.587 -1390-03-22
Other 8, all years   -1.519  37.209 166.690 -1390-04-22
```

</details>

<details>
<summary>Sec</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All  0.0334  1.3031  5.9457 -1810-01-06  0.0111  1.5445  9.5701 -1992-03-06 -0.812 31.749 -124.187  -408-05-22
-2000 -0.1336  1.4594 -4.7849 -1991-03-17  0.1069  5.6310  9.5701 -1992-03-06  3.263 35.824 113.886 -1991-02-18
-1900  1.2732  1.8757  5.9457 -1810-01-06  0.0864  4.8384  8.2512 -1879-03-12 -30.999 45.598 -123.520 -1855-05-23
-1800  0.8950  1.6669  5.0697 -1763-12-22  0.0716  4.1732  7.3473 -1791-03-06 -21.745 40.803 -120.097 -1763-12-20
-1700  0.6424  1.4724  4.9245 -1607-05-18  0.0630  3.5553 -6.4106 -1678-09-11 -15.677 35.850 -113.482 -1607-04-22
-1600  0.1974  1.3602  4.8495 -1571-05-11  0.0474  3.0545 -5.5949 -1595-09-10 -4.816 33.107 -105.888 -1571-05-23
-1500 -0.8035  1.5188 -5.2367 -1423-11-28  0.0420  2.5871  4.9221 -1500-03-04 19.548 37.157 119.149 -1438-03-21
-1400 -0.6191  1.4119 -5.7095 -1390-04-07  0.0336  2.1839  4.3565 -1393-03-13 15.079 34.193 118.841 -1390-03-22
-1300 -1.3257  1.7769 -5.3320 -1280-12-10  0.0261  1.8376  3.7424 -1297-03-10 32.305 43.171 103.451 -1247-10-23
-1200 -0.8610  1.5163 -4.9327 -1200-11-16  0.0194  1.5276 -3.4192 -1192-09-10 20.983 36.778 110.630 -1200-11-20
-1100 -0.5955  1.2886 -4.9028 -1092-11-26  0.0170  1.2839  2.8203 -1078-03-17 14.464 31.188 108.453 -1013-11-21
-1000 -0.5150  1.2982 -5.1226  -949-12-08  0.0109  1.0593 -2.5027  -989-09-18 12.533 31.622 116.723  -949-11-21
 -900  0.4946  1.2927  4.3922  -862-02-01  0.0080  0.9008  2.2343  -883-03-18 -12.053 31.556 -86.947  -894-05-24
 -800  0.2345  1.2498  4.1105  -707-02-04  0.0097  0.7575  1.9052  -787-03-16 -5.701 30.427 -90.365  -755-02-18
 -700  1.1272  1.6935  4.8541  -683-02-05  0.0043  0.6411 -1.8113  -682-09-17 -27.422 41.419 -113.809  -627-02-18
 -600  1.0949  1.6608  4.6115  -595-01-24  0.0042  0.5693 -1.5825  -599-09-27 -26.667 40.701 -104.179  -527-05-22
 -500  1.2915  1.7501  5.0562  -408-06-05  0.0039  0.4737 -1.3283  -479-09-24 -31.476 42.908 -124.187  -408-05-22
 -400  1.6132  1.9349  4.8804  -400-01-30  0.0007  0.4409  1.4139  -373-03-28 -39.277 47.354 -107.733  -361-05-23
 -300  1.0462  1.4331  3.9770  -277-06-25  0.0005  0.3922 -1.2146  -284-09-25 -25.464 34.980 -98.796  -277-06-23
 -200  1.3398  1.6395  4.9515  -197-02-06  0.0010  0.3681 -1.1296  -196-09-17 -32.614 39.912 -114.027  -149-02-19
 -100  0.3856  1.0107  3.6518  -042-03-10 -0.0011  0.3518 -1.1269  -065-10-04 -9.357 24.654 -79.106  -078-02-19
    0  0.0916  0.8897  3.4717  0006-02-12 -0.0001  0.3384 -0.9809  0007-10-07 -2.262 21.599 -70.590  0038-02-18
  100 -0.5811  1.1303 -4.1674  0187-12-30  0.0003  0.3204  1.0292  0113-03-28 14.145 27.524 88.672  0187-12-21
  200 -1.4495  1.6801 -4.6988  0202-12-13 -0.0004  0.3132 -0.8986  0290-10-10 35.299 40.735 104.930  0234-12-21
  300 -1.4164  1.6576 -4.4962  0378-11-17 -0.0002  0.2994 -0.9145  0314-09-25 34.508 40.168 98.077  0378-10-23
  400 -2.0694  2.2330 -5.1106  0439-12-28  0.0004  0.2847  0.9383  0419-12-08 50.404 54.231 107.293  0486-12-20
  500 -1.5706  1.7718 -4.3358  0583-01-11 -0.0005  0.2783  0.7804  0599-04-06 38.249 43.015 95.172  0583-01-19
  600 -1.3710  1.5686 -4.3630  0630-01-05 -0.0003  0.2706  0.7606  0638-12-15 33.348 38.162 101.795  0629-12-21
  700 -0.9159  1.2316 -4.3430  0709-05-08  0.0007  0.2602  0.7526  0778-04-30 22.294 29.835 98.760  0709-05-22
  800 -0.1383  0.7456 -2.9777  0820-01-12 -0.0011  0.2557  0.7692  0881-12-07  3.375 17.968 60.485  0866-12-21
  900  0.0261  0.7757 -2.9932  0914-01-04  0.0007  0.2534 -0.8453  0979-10-18 -0.628 18.844 65.923  0913-12-21
 1000  0.7461  1.0836  3.0436  1050-02-26 -0.0011  0.2396  0.7231  1084-12-29 -18.150 26.566 -68.820  1087-06-22
 1100  0.6937  1.0681  3.1172  1181-05-27  0.0008  0.2440  0.7080  1196-12-05 -16.899 26.293 -75.322  1181-06-22
 1200  1.0040  1.2973  3.4193  1205-06-24  0.0001  0.2332  0.7504  1264-04-29 -24.476 31.838 -83.093  1205-06-21
 1300  0.9632  1.2291  3.3432  1301-07-11  0.0005  0.2328 -0.6885  1393-10-24 -23.453 30.045 -77.685  1301-07-23
 1400  0.9145  1.1648  3.1764  1418-06-14  0.0012  0.2233 -0.7370  1465-10-17 -22.271 28.481 -71.965  1418-05-22
 1500  0.9047  1.1189  2.8788  1536-01-29 -0.0004  0.2336 -0.7070  1596-11-15 -22.023 27.455 -65.263  1527-08-24
 1600  0.7169  0.9335  2.9448  1656-01-16  0.0008  0.2167 -0.6475  1644-11-20 -17.434 22.841 -61.292  1656-01-20
 1700  0.5479  0.7951  2.5086  1739-06-11 -0.0011  0.2304 -0.6718  1772-06-29 -13.362 19.350 -56.266  1739-06-22
 1800  0.3059  0.6609  2.3399  1803-02-18  0.0005  0.2255  0.6851  1822-04-29 -7.459 15.912 -54.177  1803-02-19
 1900 -0.0405  0.5779 -2.1481  1998-10-18 -0.0024  0.2289 -0.6828  1927-10-16  0.991 13.849 49.663  1962-09-23
 2000 -0.3448  0.6893 -2.5964  2003-02-16  0.0011  0.2214 -0.7513  2082-11-26  8.402 16.910 56.629  2003-02-19
 2100 -0.5713  0.8347 -2.7142  2117-10-29  0.0004  0.2292 -0.7386  2130-11-20 13.927 20.406 56.356  2193-10-22
 2200 -0.7951  1.0099 -3.2601  2240-03-06 -0.0008  0.2139 -0.6420  2238-01-07 19.374 24.538 74.733  2240-02-19
 2300 -0.6516  0.8933 -3.0522  2304-12-02  0.0023  0.2255  0.6444  2308-05-25 15.849 21.548 54.200  2396-01-20
 2400 -0.5939  0.8574 -2.9077  2477-03-22 -0.0014  0.2209  0.6683  2415-06-15 14.452 20.651 66.653  2477-03-19
 2500 -0.3846  0.7415 -2.4502  2556-11-02 -0.0002  0.2259 -0.6967  2592-12-17  9.363 18.061 54.766  2519-02-19
 2600 -0.0357  0.6317  2.4024  2619-04-06 -0.0004  0.2213 -0.6795  2616-12-17  0.875 15.581 -56.183  2665-12-21
 2700 -0.0479  0.6780 -2.3301  2746-12-08  0.0003  0.2397 -0.8131  2748-01-16  1.195 16.468 48.188  2714-06-21
 2800  0.4550  0.8404  2.7383  2856-04-22 -0.0011  0.2318  0.6572  2877-06-30 -11.081 20.422 -62.671  2856-04-19
 2900  0.4862  0.8936  2.8899  2999-05-05  0.0021  0.2599  0.8321  2973-07-15 -11.852 21.691 -67.550  2984-06-19
 3000  0.8526  1.0950  1.8564  3000-06-22 -0.0289  0.1952  0.3912  3000-07-11 -19.441 25.934 -45.709  3000-06-20
Seasons, all years   -0.720  31.617 -120.097 -1763-12-20
Other 8, all years   -0.858  31.815 -124.187  -408-05-22
```

</details>

<details>
<summary>Per</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All  0.0951  1.5090  6.6779 -1986-05-09  0.0122  1.5155  8.8512 -1992-03-08 -2.316 36.780 163.853 -1390-04-22
-2000  2.7654  3.0274  6.6779 -1986-05-09  0.1165  5.5953  8.8512 -1992-03-08 -67.310 74.027 -157.939 -1986-05-24
-1900  2.6430  2.8908  6.3534 -1858-01-03  0.0920  4.7992  7.6385 -1879-03-15 -64.369 70.560 -145.194 -1857-02-19
-1800  1.1307  1.7759  4.8560 -1791-06-24  0.0739  4.1303  6.6381 -1791-03-06 -27.513 43.334 -120.909 -1791-06-24
-1700  0.0784  1.1789  4.0919 -1679-03-07  0.0627  3.5081 -5.7606 -1678-09-12 -1.948 28.671 -89.640 -1679-02-19
-1600 -0.8878  1.5343 -4.6163 -1517-12-22  0.0451  3.0032 -4.9928 -1595-09-21 21.628 37.262 109.002 -1517-12-20
-1500 -2.1814  2.4637 -6.1937 -1438-05-03  0.0382  2.5313  4.3002 -1500-03-03 53.121 59.954 152.270 -1438-04-22
-1400 -2.1063  2.3879 -6.5737 -1390-04-08  0.0289  2.1236  3.7159 -1393-03-15 51.294 58.059 163.853 -1390-04-22
-1300 -2.7792  2.9649 -6.2449 -1279-01-08  0.0208  1.7724  3.1532 -1297-03-11 67.679 72.145 146.989 -1247-09-23
-1200 -2.1736  2.4515 -5.9940 -1200-10-17  0.0139  1.4573 -2.8082 -1192-09-10 52.926 59.558 129.083 -1200-10-22
-1100 -1.6914  1.9551 -5.7150 -1059-03-06  0.0116  1.2084  2.2691 -1078-03-19 41.148 47.526 131.064 -1059-03-21
-1000 -1.3457  1.7115 -4.9761  -949-12-07  0.0059  0.9771  1.9789  -990-03-02 32.774 41.632 113.132  -949-11-21
 -900 -0.0456  1.0204 -3.5526  -837-09-28  0.0035  0.8142  1.7537  -859-03-28  1.114 24.897 78.122  -837-09-24
 -800 -0.0097  1.0469 -3.7961  -773-10-01  0.0060  0.6647  1.4368  -787-03-08  0.243 25.496 -79.890  -706-04-21
 -700  1.1683  1.6170  4.0830  -635-03-21  0.0015  0.5421 -1.3271  -682-09-17 -28.439 39.516 -101.245  -635-03-21
 -600  1.3978  1.7678  4.5849  -528-04-09  0.0023  0.4694 -1.1742  -551-10-06 -34.053 43.402 -101.769  -528-04-21
 -500  1.8224  2.1135  5.3935  -408-06-06  0.0030  0.3635 -0.9188  -479-10-09 -44.403 51.792 -131.506  -408-05-22
 -400  2.3313  2.5139  5.0257  -361-07-30  0.0007  0.3340  1.0269  -373-03-28 -56.753 61.436 -117.641  -361-04-21
 -300  1.9059  2.0932  4.6853  -277-06-26  0.0016  0.2828 -0.8236  -284-10-22 -46.390 51.086 -114.915  -277-06-23
 -200  2.2930  2.4414  4.9738  -197-02-06  0.0030  0.2629 -0.7682  -196-09-15 -55.827 59.462 -114.216  -149-02-19
 -100  1.3840  1.6060  4.0448  -042-03-11  0.0017  0.2534 -0.7975  -017-10-25 -33.676 39.197 -89.334  -078-03-21
    0  1.0884  1.3350  3.8989  0078-01-28  0.0036  0.2482 -0.6759  0007-10-20 -26.539 32.548 -89.688  0054-05-22
  100  0.3705  0.9492  3.1751  0110-01-03  0.0047  0.2356  0.7760  0113-02-27 -9.021 23.233 -74.365  0101-04-21
  200 -0.5824  0.9484 -3.2155  0252-02-13  0.0045  0.2371  0.6786  0292-05-01 14.191 23.007 67.310  0234-12-21
  300 -0.6672  1.0336 -4.0081  0378-10-06  0.0052  0.2302 -0.6425  0314-09-23 16.266 24.980 85.216  0378-10-23
  400 -1.4648  1.6578 -3.9752  0439-12-28  0.0060  0.2209 -0.6835  0421-10-31 35.680 40.283 91.921  0471-03-20
  500 -1.1302  1.3636 -3.7463  0519-02-05  0.0053  0.2229  0.6506  0599-01-28 27.521 33.148 83.820  0583-02-18
  600 -1.1065  1.3182 -3.6785  0677-01-16  0.0056  0.2225 -0.7096  0600-11-24 26.905 32.102 86.184  0662-06-22
  700 -0.8309  1.1278 -4.0724  0709-05-08  0.0064  0.2192  0.6449  0778-05-01 20.226 27.348 95.142  0709-05-22
  800 -0.2284  0.7211 -2.8245  0820-02-09  0.0044  0.2200 -0.5895  0800-06-18  5.571 17.367 55.475  0852-11-21
  900 -0.2268  0.7531 -2.8983  0914-01-17  0.0058  0.2242  0.6540  0929-12-01  5.531 18.268 65.570  0914-01-20
 1000  0.3500  0.8158 -2.4878  1072-01-11  0.0035  0.2143 -0.6570  1086-12-04 -8.506 20.030 -57.628  1097-04-20
 1100  0.1808  0.7939 -2.6763  1151-01-09  0.0048  0.2228 -0.6577  1134-11-29 -4.412 19.536 59.347  1119-01-20
 1200  0.4066  0.8886  2.7330  1205-06-24  0.0034  0.2182  0.6476  1264-05-10 -9.930 21.768 -65.947  1205-06-21
 1300  0.3183  0.8103  2.6318  1301-07-11  0.0031  0.2203  0.5881  1336-05-16 -7.749 19.683 -61.338  1301-07-23
 1400  0.2624  0.7587  2.5734  1418-05-17  0.0030  0.2140  0.6638  1415-12-01 -6.391 18.469 58.997  1435-03-21
 1500  0.2874  0.7139 -2.3355  1593-02-13  0.0005  0.2269 -0.6799  1596-12-13 -6.992 17.597 -51.095  1527-08-24
 1600  0.1764  0.6216  2.4732  1656-01-16  0.0009  0.2081 -0.6257  1620-12-06 -4.275 15.260 55.963  1672-03-19
 1700  0.1243  0.5897 -2.1830  1798-02-28 -0.0018  0.2222 -0.6394  1772-06-28 -3.047 14.303 48.467  1704-03-20
 1800  0.0346  0.5865 -2.0718  1868-10-18 -0.0008  0.2151  0.6076  1822-05-15 -0.854 14.074 -44.649  1803-02-19
 1900 -0.1307  0.6033 -2.2058  1962-09-26 -0.0042  0.2205 -0.6303  1951-10-27  3.186 14.474 51.614  1962-09-23
 2000 -0.2348  0.6637 -2.6400  2003-02-16 -0.0012  0.2127 -0.7086  2082-11-26  5.723 16.290 57.624  2003-02-19
 2100 -0.2545  0.6882 -2.5092  2117-10-29 -0.0021  0.2234 -0.6973  2130-11-20  6.213 16.868 50.685  2161-01-19
 2200 -0.2807  0.7194 -2.8338  2240-02-06 -0.0031  0.2092 -0.6167  2262-01-17  6.849 17.486 64.702  2240-02-19
 2300  0.0319  0.6491 -2.5374  2304-12-02  0.0003  0.2192  0.6099  2308-05-25 -0.796 15.643 -52.103  2382-03-20
 2400  0.2077  0.6801  2.3425  2461-01-01 -0.0026  0.2156  0.6155  2459-11-16 -5.067 16.407 -50.726  2428-07-21
 2500  0.4572  0.7936  2.7562  2572-02-11 -0.0003  0.2177  0.6577  2567-01-02 -11.134 19.414 -64.022  2569-05-20
 2600  0.7377  0.9780  3.1994  2619-04-06  0.0012  0.2102  0.6468  2614-12-28 -17.956 24.025 -73.707  2665-12-21
 2700  0.5134  0.8350  2.7673  2777-03-28  0.0042  0.2222 -0.6723  2748-01-17 -12.470 20.365 -58.825  2700-06-21
 2800  0.6206  0.9156  2.7855  2824-04-21  0.0057  0.2080 -0.5674  2816-06-15 -15.114 22.300 -65.667  2824-04-19
 2900  0.0283  0.6933 -2.5185  2970-01-03  0.0125  0.2183  0.6168  2925-06-23 -0.703 16.672 58.162  2998-05-20
 3000 -0.0098  0.4979 -1.7226  3000-12-30 -0.0168  0.0601 -0.1242  3000-02-16  1.846 12.101 31.584  3000-12-22
Seasons, all years   -2.329  36.834 -151.159 -1998-03-22
Other 8, all years   -2.309  36.754 163.853 -1390-04-22
```

</details>

<details>
<summary>SP</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All  0.0333  1.2397  5.1448 -1810-01-05  0.0112  1.5160  8.8648 -1992-03-08 -0.811 30.220 126.833 -1390-04-22
-2000 -0.1337  1.2799 -4.2390 -1944-12-25  0.1053  5.6094  8.8648 -1992-03-08  3.278 31.350 99.079 -1993-11-21
-1900  1.2731  1.7528  5.1448 -1810-01-05  0.0852  4.8058  7.6422 -1879-03-15 -31.018 42.779 -114.498 -1810-01-19
-1800  0.8949  1.5526  4.4514 -1763-12-21  0.0708  4.1315  6.6384 -1791-03-06 -21.775 37.874 -105.794 -1763-12-20
-1700  0.6425  1.3449  4.4700 -1679-03-07  0.0625  3.5055 -5.7588 -1678-09-12 -15.685 32.797 -108.388 -1607-03-21
-1600  0.1974  1.2217  3.7611 -1571-05-12  0.0471  2.9982 -4.9862 -1595-09-21 -4.797 29.772 -88.211 -1571-05-23
-1500 -0.8035  1.3949 -4.7860 -1438-05-03  0.0419  2.5251  4.2940 -1500-03-03 19.571 34.039 116.774 -1438-04-22
-1400 -0.6191  1.2842 -5.1049 -1390-04-08  0.0338  2.1170  3.7111 -1393-03-15 15.081 31.234 126.833 -1390-04-22
-1300 -1.3257  1.6820 -4.7749 -1247-09-25  0.0264  1.7661  3.1488 -1297-03-11 32.287 40.920 112.424 -1247-09-23
-1200 -0.8610  1.4112 -4.5953 -1200-10-17  0.0198  1.4519 -2.7933 -1192-09-10 20.964 34.187 96.162 -1200-10-22
-1100 -0.5955  1.1527 -4.5970 -1059-03-06  0.0175  1.2039  2.2685 -1078-03-19 14.463 28.033 103.241 -1059-03-21
-1000 -0.5150  1.1506 -4.1490  -949-12-07  0.0115  0.9738  1.9785  -990-03-02 12.548 28.025 93.681  -949-11-21
 -900  0.4946  1.1275  3.5538  -862-01-04  0.0086  0.8122  1.7561  -859-03-28 -12.039 27.595 -74.957  -847-04-22
 -800  0.2344  1.0655 -3.4863  -773-10-01  0.0103  0.6639  1.4394  -787-03-08 -5.701 26.008 -82.765  -706-04-21
 -700  1.1271  1.5714  3.9984  -635-03-21  0.0050  0.5423 -1.3230  -682-09-17 -27.434 38.402 -99.148  -635-03-21
 -600  1.0948  1.5458  4.2263  -528-04-09  0.0048  0.4704 -1.1729  -551-10-06 -26.675 37.974 -92.766  -528-04-21
 -500  1.2914  1.6671  4.7763  -408-06-06  0.0045  0.3649 -0.9188  -479-10-09 -31.472 40.901 -115.944  -408-05-22
 -400  1.6131  1.8710  4.3229  -361-07-30  0.0012  0.3357  1.0306  -373-03-28 -39.264 45.769 -100.352  -361-08-24
 -300  1.0461  1.3579  3.8570  -277-06-26  0.0011  0.2846 -0.8259  -284-10-22 -25.454 33.156 -94.111  -277-06-23
 -200  1.3397  1.5804  4.0557  -197-02-06  0.0015  0.2644 -0.7736  -196-09-15 -32.614 38.443 -91.031  -149-02-19
 -100  0.3855  0.9031  3.0430  -042-03-11 -0.0007  0.2550 -0.8026  -017-10-25 -9.362 22.114 -64.860  -078-03-21
    0  0.0915  0.7786  2.9085  0078-01-28  0.0003  0.2494 -0.6815  0007-10-20 -2.264 18.893 -64.567  0054-05-22
  100 -0.5812  1.0423 -3.7537  0188-01-28  0.0007  0.2366  0.7765  0113-02-27 14.151 25.407 84.798  0187-10-23
  200 -1.4496  1.6308 -4.1042  0220-02-11 -0.0001  0.2378  0.6751  0292-05-01 35.308 39.603 88.124  0234-12-21
  300 -1.4166  1.6173 -4.7194  0378-10-06  0.0001  0.2306 -0.6503  0314-09-23 34.514 39.207 102.132  0378-10-23
  400 -2.0695  2.2091 -4.5960  0439-12-28  0.0006  0.2211 -0.6900  0421-10-31 50.404 53.699 105.938  0471-03-20
  500 -1.5707  1.7509 -4.2399  0519-02-05 -0.0003  0.2229  0.6459  0599-01-28 38.248 42.565 94.325  0519-02-19
  600 -1.3711  1.5454 -3.9193  0630-01-06 -0.0001  0.2225 -0.7154  0600-11-24 33.349 37.616 92.285  0662-06-22
  700 -0.9160  1.2054 -4.2305  0709-05-08  0.0008  0.2191  0.6394  0778-05-01 22.298 29.241 99.124  0709-05-22
  800 -0.1384  0.6972 -2.7856  0820-02-09 -0.0010  0.2200 -0.5950  0800-06-18  3.379 16.790 53.240  0852-11-21
  900  0.0260  0.7275 -2.7009  0914-01-17  0.0008  0.2241  0.6489  0929-12-01 -0.626 17.689 60.897  0914-01-20
 1000  0.7460  1.0509  2.8711  1058-05-07 -0.0010  0.2143 -0.6613  1086-12-04 -18.150 25.793 -68.940  1097-04-20
 1100  0.6936  1.0380  3.1157  1181-05-27  0.0008  0.2227 -0.6616  1134-11-29 -16.899 25.565 -72.212  1181-06-22
 1200  1.0040  1.2792  3.2979  1205-06-24  0.0001  0.2182  0.6439  1264-05-10 -24.475 31.394 -80.170  1205-06-21
 1300  0.9632  1.2170  3.2600  1301-07-11  0.0005  0.2203 -0.5890  1393-11-07 -23.452 29.748 -77.100  1301-07-23
 1400  0.9145  1.1585  3.2287  1418-05-17  0.0012  0.2141  0.6619  1415-12-01 -22.270 28.335 -73.418  1418-05-22
 1500  0.9047  1.1171  2.9341  1536-01-29 -0.0004  0.2269 -0.6804  1596-12-13 -22.023 27.420 -66.742  1527-08-24
 1600  0.7169  0.9333  3.0095  1656-01-16  0.0008  0.2081 -0.6260  1620-12-06 -17.435 22.847 -62.603  1656-01-20
 1700  0.5479  0.7968  2.5473  1739-06-11 -0.0012  0.2222 -0.6386  1772-06-28 -13.362 19.403 -56.849  1739-06-22
 1800  0.3059  0.6670  2.2908  1803-02-18  0.0005  0.2151  0.6087  1822-05-15 -7.459 16.079 -52.933  1803-02-19
 1900 -0.0405  0.5943 -2.1863  1998-10-18 -0.0024  0.2204 -0.6284  1951-10-27  0.991 14.256 49.990  1962-09-23
 2000 -0.3448  0.7129 -2.6543  2003-02-16  0.0011  0.2127 -0.7063  2082-11-26  8.402 17.458 57.965  2003-02-19
 2100 -0.5713  0.8612 -2.7600  2117-10-29  0.0003  0.2234 -0.6949  2130-11-20 13.927 21.009 58.702  2161-01-19
 2200 -0.7951  1.0352 -3.3310  2240-02-06 -0.0008  0.2092 -0.6145  2262-01-17 19.374 25.112 76.512  2240-02-19
 2300 -0.6516  0.9167 -3.1514  2304-12-02  0.0022  0.2192  0.6119  2308-05-25 15.849 22.084 58.342  2396-01-20
 2400 -0.5939  0.8782 -2.9206  2445-02-21 -0.0014  0.2156  0.6172  2459-11-16 14.453 21.127 66.743  2445-02-18
 2500 -0.3847  0.7547 -2.4651  2556-11-02 -0.0003  0.2177  0.6572  2567-01-02  9.365 18.356 56.350  2519-02-19
 2600 -0.0358  0.6413  2.3910  2665-12-21 -0.0005  0.2101  0.6457  2614-12-28  0.876 15.808 -55.842  2665-12-21
 2700 -0.0479  0.6707  2.2870  2777-03-28  0.0003  0.2222 -0.6765  2748-01-17  1.196 16.291 47.118  2714-03-21
 2800  0.4549  0.8080  2.5868  2856-03-24 -0.0011  0.2079 -0.5732  2816-06-15 -11.082 19.637 -58.977  2856-04-19
 2900  0.4861  0.8229  2.5092  2903-01-09  0.0021  0.2179  0.6074  2925-06-23 -11.854 19.937 -60.986  2984-06-19
 3000  0.8524  0.9865  1.5879  3000-06-22 -0.0292  0.0639 -0.1352  3000-02-16 -19.147 22.722 -38.635  3000-06-20
Seasons, all years   -0.828  30.292 -114.065 -1811-12-20
Other 8, all years   -0.802  30.183 126.833 -1390-04-22
```

</details>

<details>
<summary>Plan</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All  0.1036  0.6606  3.4719 -1960-05-15  0.0120  1.5331  9.2732 -1994-03-04 -2.522 16.108 -78.564 -1928-04-21
-2000  0.3359  0.9587  3.4719 -1960-05-15  0.1054  5.6344  9.2732 -1994-03-04 -8.175 23.670 -78.564 -1928-04-21
-1900  0.2981  0.9047  2.8420 -1881-05-12  0.0848  4.8605  8.1900 -1890-03-07 -7.247 21.939 -70.209 -1877-05-24
-1800  0.2501  0.8388  3.1141 -1797-05-14  0.0708  4.1831  7.0991 -1794-03-05 -6.046 20.763 -74.757 -1771-05-24
-1700  0.2458  0.8152  2.9108 -1677-05-10  0.0591  3.5574  6.1508 -1698-03-06 -5.993 19.912 -63.156 -1687-05-24
-1600  0.2067  0.7898  2.8432 -1514-05-07  0.0472  3.0420  5.3716 -1591-03-08 -5.046 19.124 -65.491 -1546-05-23
-1500  0.2227  0.7602  2.6953 -1466-05-14  0.0390  2.5551  4.5962 -1492-03-09 -5.463 18.826 -61.726 -1466-05-23
-1400  0.2328  0.7590  2.6447 -1309-05-22  0.0312  2.1562  3.9855 -1388-03-10 -5.661 18.377 -64.660 -1309-05-23
-1300  0.2045  0.7556  2.4479 -1215-05-04  0.0250  1.8144  3.5223 -1284-03-13 -4.964 18.558 -59.090 -1271-05-24
-1200  0.2102  0.7697 -2.3356 -1139-11-18  0.0177  1.5094 -2.9492 -1192-09-10 -5.091 18.889 52.572 -1139-11-20
-1100  0.1784  0.8178  2.5625 -1012-05-11  0.0159  1.2792  2.6307 -1081-03-19 -4.356 19.691 -57.445 -1012-05-22
-1000  0.1872  0.8372  2.5690  -918-05-23  0.0101  1.0489 -2.2128  -994-09-09 -4.577 20.499 -64.739  -918-05-23
 -900  0.2025  0.8703 -2.4857  -888-11-30  0.0080  0.8829  1.9176  -894-03-23 -4.953 21.157 -57.860  -807-05-23
 -800  0.2035  0.8855  2.6282  -793-05-25  0.0072  0.7275  1.7310  -798-03-13 -4.947 21.593 -65.665  -793-05-23
 -700  0.2439  0.8864  2.4113  -681-05-14  0.0046  0.6027  1.4376  -667-03-16 -5.922 21.716 -57.022  -682-05-23
 -600  0.2676  0.8696  2.5005  -550-06-03  0.0031  0.5175  1.3773  -595-03-20 -6.509 21.116 -60.655  -598-05-23
 -500  0.2792  0.8307 -2.2118  -413-12-08  0.0027  0.4308 -1.1142  -490-09-20 -6.802 20.279 -52.395  -456-05-23
 -400  0.3081  0.8024  2.1507  -400-02-27  0.0026  0.3900 -1.0029  -359-09-19 -7.519 19.554 -49.874  -361-05-23
 -300  0.2755  0.7632  2.2281  -267-05-28  0.0004  0.3432 -0.8824  -287-09-24 -6.703 18.610 -53.914  -283-05-22
 -200  0.3081  0.7441 -2.0855  -176-12-27  0.0029  0.3134  0.8618  -181-03-27 -7.500 18.185 -48.497  -141-02-19
 -100  0.2885  0.6962  2.1235  -046-02-17  0.0010  0.2908 -0.7612  -100-09-29 -7.004 16.904 -49.692  -088-05-22
    0  0.2592  0.6618  2.1786  0038-02-22  0.0013  0.2645 -0.7237  0055-10-01 -6.316 16.050 -48.743  0038-02-18
  100  0.2616  0.6399  2.2659  0157-02-23  0.0018  0.2506 -0.6907  0127-10-04 -6.367 15.597 -54.623  0171-05-22
  200  0.1692  0.5965  2.1781  0203-05-26  0.0017  0.2311  0.6091  0251-12-05 -4.131 14.528 -52.960  0203-05-23
  300  0.1860  0.5831  1.9249  0329-02-23  0.0010  0.2175  0.6009  0305-04-05 -4.515 14.285 -45.753  0328-06-23
  400  0.1171  0.5524  1.7805  0448-02-20  0.0013  0.2032  0.5430  0484-04-06 -2.851 13.464 -42.871  0448-02-18
  500  0.1286  0.5548  1.9294  0502-04-23  0.0030  0.1906  0.5491  0556-04-07 -3.125 13.460 -47.227  0502-04-21
  600  0.1435  0.5611  1.7467  0681-05-25  0.0012  0.1800 -0.5370  0613-10-15 -3.505 13.713 -42.067  0681-06-22
  700  0.1120  0.5712  1.9298  0743-06-27  0.0045  0.1692  0.5213  0785-12-09 -2.725 13.810 -46.114  0743-06-23
  800  0.1277  0.5741 -1.8333  0867-01-01  0.0044  0.1598  0.4660  0857-12-13 -3.114 13.977 -42.334  0860-06-21
  900  0.0792  0.5855  1.8043  0932-06-05  0.0049  0.1491  0.4678  0970-04-16 -1.924 14.316 -42.583  0932-05-21
 1000  0.0400  0.5967 -2.1947  1072-01-17  0.0055  0.1400  0.4606  1042-04-06 -0.976 14.436 51.190  1072-01-20
 1100 -0.0033  0.5912 -2.0911  1119-01-11  0.0065  0.1331  0.4340  1173-04-23  0.082 14.434 45.379  1119-01-20
 1200 -0.0481  0.5957  1.7541  1213-06-23  0.0048  0.1252  0.4148  1271-12-19  1.167 14.508 -44.025  1213-06-21
 1300 -0.0975  0.5806 -2.0450  1356-01-08  0.0045  0.1231 -0.3935  1345-06-16  2.371 14.070 46.772  1353-12-21
 1400 -0.0867  0.5561  2.1214  1418-06-06  0.0046  0.1134  0.4145  1408-04-22  2.109 13.524 -48.021  1418-05-22
 1500 -0.1507  0.5261 -1.7672  1593-02-16  0.0013  0.1086  0.4108  1528-05-01  3.665 12.774 40.443  1593-02-18
 1600 -0.0894  0.4654 -1.5740  1603-01-08  0.0022  0.1067  0.4087  1600-04-19  2.178 11.305 -32.312  1645-06-21
 1700 -0.1216  0.4548 -1.6681  1722-01-09  0.0008  0.1035  0.3607  1731-04-11  2.956 10.967 36.864  1722-01-20
 1800 -0.0912  0.4239 -1.4368  1830-02-13  0.0004  0.1118 -0.3525  1831-07-13  2.225 10.355 32.762  1861-06-21
 1900 -0.0608  0.4059 -1.4620  1956-02-24 -0.0005  0.1105  0.3547  1966-04-09  1.478  9.826 33.078  1909-05-21
 2000 -0.1033  0.4239 -1.6170  2003-02-25  0.0016  0.1119  0.3812  2086-03-21  2.524 10.344 37.556  2003-02-19
 2100 -0.0683  0.4064 -1.4116  2161-01-22  0.0006  0.1120 -0.3445  2173-08-27  1.661  9.966 32.094  2161-01-19
 2200 -0.0892  0.4308 -1.6689  2208-01-21  0.0010  0.1072 -0.3562  2250-11-30  2.176 10.531 39.318  2208-01-21
 2300 -0.0595  0.4346  1.6369  2302-06-24  0.0024  0.1080  0.3580  2380-06-09  1.446 10.625 -40.286  2302-06-22
 2400 -0.0454  0.4391  1.5426  2460-06-16  0.0001  0.1066  0.3465  2428-07-01  1.109 10.633 -34.032  2491-09-22
 2500 -0.0691  0.4508 -1.7352  2556-11-03  0.0008  0.1113  0.3607  2559-06-23  1.685 10.914 38.183  2556-11-21
 2600 -0.0618  0.4800  1.5775  2601-05-22  0.0001  0.1146  0.3904  2679-07-02  1.507 11.597 -38.390  2601-05-21
 2700 -0.1021  0.5014 -1.6514  2746-12-08  0.0002  0.1243  0.3832  2751-07-18  2.493 12.179 36.115  2714-03-21
 2800 -0.0478  0.5027 -2.0625  2887-03-09 -0.0011  0.1333  0.4241  2866-07-06  1.162 12.202 39.349  2840-03-19
 2900  0.0005  0.5418  1.5261  2953-09-17  0.0026  0.1602  0.5123  2973-07-24 -0.011 13.197 34.697  2905-01-20
 3000  0.3022  0.6438  1.3823  3000-10-03 -0.0590  0.1661 -0.3442  3000-12-29 -7.410 15.938 -29.403  3000-09-22
Seasons, all years   -2.430  15.773 -55.273 -1885-09-23
Other 8, all years   -2.568  16.272 -78.564 -1928-04-21
```

</details>

<details>
<summary>Mix</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All  0.0333  0.4982  2.7539 -1928-04-14  0.0112  1.5024 -8.6515 -1996-09-13 -0.811 12.149 -66.966 -1928-03-21
-2000  0.3250  0.6801  2.7539 -1928-04-14  0.1045  5.6011 -8.6515 -1996-09-13 -7.897 16.686 -66.966 -1928-03-21
-1900  0.2838  0.5902  1.9220 -1896-03-28  0.0865  4.8150  7.4819 -1898-03-13 -6.922 14.484 -45.760 -1896-03-21
-1800  0.2274  0.5259  1.8906 -1797-05-06  0.0732  4.1293  6.4144 -1794-03-06 -5.523 12.871 -42.259 -1755-03-22
-1700  0.2008  0.4940  1.8723 -1691-11-13  0.0613  3.4997  5.5003 -1698-03-19 -4.905 12.065 -43.549 -1645-03-22
-1600  0.1363  0.4852  1.8954 -1597-03-25  0.0488  2.9842  4.7230 -1591-03-11 -3.313 11.809 -45.717 -1597-03-22
-1500  0.1292  0.4622  1.8977 -1466-04-14  0.0401  2.4977  3.9862 -1500-03-17 -3.163 11.392 -46.941 -1466-04-22
-1400  0.1209  0.4705  1.5558 -1309-06-18  0.0322  2.0977  3.3570 -1388-03-17 -2.932 11.507 -35.910 -1309-05-23
-1300  0.0785  0.4713  1.8052 -1239-04-23  0.0262  1.7514  2.9101 -1284-03-13 -1.916 11.550 -45.458 -1239-04-22
-1200  0.0786  0.4820 -1.6761 -1153-09-26  0.0193  1.4391  2.3465 -1193-03-20 -1.905 11.825 -41.014 -1135-03-21
-1100  0.0400  0.5147  1.8502 -1044-04-29  0.0179  1.2010  2.0907 -1081-03-20 -0.987 12.420 -41.772 -1012-05-22
-1000  0.0386  0.5253  1.7927  -956-04-15  0.0123  0.9616  1.6888  -990-03-27 -0.943 12.788 -42.058  -956-04-21
 -900  0.0351  0.5584  1.7969  -886-04-23  0.0102  0.7899  1.4236  -894-03-25 -0.862 13.622 -45.175  -886-04-22
 -800  0.0141  0.5840  1.9484  -713-04-14  0.0092  0.6280  1.2487  -798-03-12 -0.337 14.251 -46.975  -777-04-21
 -700  0.0238  0.6079  1.9579  -681-04-10  0.0062  0.4966  1.0089  -691-03-31 -0.576 14.862 -44.543  -681-04-22
 -600  0.0176  0.5952  1.9492  -518-04-22  0.0042  0.4077  0.9369  -595-03-20 -0.433 14.546 -48.957  -518-04-21
 -500  0.0055  0.5760 -1.9880  -459-01-17  0.0032  0.3094  0.7095  -488-04-08 -0.134 14.017 45.858  -459-01-19
 -400  0.0137  0.5340  1.5862  -339-05-31  0.0026  0.2673  0.6147  -360-03-01 -0.340 12.967 -34.872  -331-05-22
 -300 -0.0261  0.5010 -1.9655  -223-12-31 -0.0001  0.2127  0.5238  -253-04-08  0.647 12.263 -42.648  -267-04-21
 -200  0.0060  0.4815 -1.9251  -175-01-23  0.0021  0.1812  0.5169  -181-03-27 -0.148 11.672 43.941  -175-01-19
 -100  0.0029  0.4278  1.5795  -088-05-25 -0.0000  0.1600 -0.4293  -076-10-09 -0.059 10.464 -39.159  -088-05-22
    0 -0.0064  0.4400  1.5724  0013-09-27  0.0002  0.1310  0.4020  0070-03-25  0.147 10.630 -34.593  0013-09-23
  100  0.0258  0.4216  1.9302  0171-04-28  0.0006  0.1259 -0.4206  0127-10-17 -0.622 10.238 -44.964  0171-05-22
  200 -0.0291  0.4365  1.8392  0203-04-27  0.0005  0.1074  0.3438  0227-12-22  0.702 10.690 -44.920  0203-05-23
  300  0.0113  0.4308  1.4505  0328-06-23 -0.0003  0.1037  0.3585  0305-03-26 -0.260 10.555 -36.486  0328-06-23
  400 -0.0315  0.4281  1.6172  0454-04-21 -0.0003  0.0961  0.3171  0484-04-16  0.766 10.501 -40.310  0454-04-20
  500 -0.0057  0.4482  1.8626  0502-04-23  0.0008  0.0924  0.3450  0556-04-22  0.142 10.931 -45.608  0502-04-21
  600  0.0115  0.4478  1.5558  0681-05-24 -0.0017  0.0927 -0.3187  0613-10-16 -0.291 10.927 -37.598  0681-05-21
  700 -0.0144  0.4802 -1.7930  0788-02-08  0.0008  0.0930  0.3162  0785-12-08  0.353 11.583 -39.255  0743-06-23
  800  0.0156  0.4887  1.5667  0884-05-30 -0.0001  0.0929 -0.3075  0859-07-04 -0.383 11.863 -38.670  0884-05-20
  900 -0.0122  0.5234  1.7033  0932-05-19 -0.0003  0.0917  0.2827  0988-12-14  0.301 12.823 -41.318  0932-05-21
 1000 -0.0133  0.5524 -2.0576  1072-01-22  0.0000  0.0918  0.3070  1042-05-03  0.320 13.390 48.202  1072-01-20
 1100 -0.0025  0.5585  1.8894  1191-05-18  0.0009  0.0900  0.3002  1180-11-03  0.060 13.654 -44.495  1191-05-22
 1200 -0.0026  0.5704  1.7127  1213-06-18 -0.0004  0.0931 -0.3054  1278-11-19  0.058 13.926 -42.640  1213-06-21
 1300 -0.0119  0.5534  1.9013  1370-06-18 -0.0001  0.0921 -0.3177  1345-06-05  0.288 13.444 -44.973  1370-06-21
 1400  0.0283  0.5387  2.2229  1418-06-06  0.0008  0.0910  0.2892  1403-01-07 -0.691 13.159 -52.245  1418-05-22
 1500 -0.0340  0.5040 -1.7068  1593-02-16 -0.0016  0.0905  0.2866  1528-05-02  0.823 12.293 39.312  1593-02-18
 1600  0.0163  0.4662  1.6082  1655-06-01  0.0002  0.0896  0.2932  1600-04-08 -0.393 11.355 -36.523  1605-05-21
 1700 -0.0182  0.4569 -1.5488  1722-01-09 -0.0004  0.0912 -0.3024  1764-11-18  0.437 11.032 34.056  1722-01-20
 1800 -0.0067  0.4341  1.4942  1832-06-26 -0.0003  0.0922  0.3063  1894-05-31  0.167 10.611 -34.872  1832-06-21
 1900  0.0172  0.4248 -1.4863  1956-02-24 -0.0010  0.0920 -0.3071  1903-06-21 -0.421 10.300 30.777  1971-01-20
 2000 -0.0144  0.4270 -1.6329  2003-02-25  0.0011  0.0912  0.2879  2086-04-18  0.358 10.422 37.976  2003-02-19
 2100  0.0053  0.4195 -1.4655  2161-01-22 -0.0001  0.0907  0.2940  2145-05-03 -0.132 10.283 33.411  2161-01-19
 2200 -0.0157  0.4440 -1.7206  2208-01-21  0.0001  0.0909 -0.2974  2250-11-30  0.385 10.860 40.530  2208-01-21
 2300  0.0058  0.4509  1.7979  2302-06-24  0.0015  0.0912 -0.3031  2389-06-29 -0.144 11.038 -44.139  2302-06-22
 2400  0.0101  0.4613  1.6729  2460-06-16 -0.0008  0.0926  0.3004  2452-05-17 -0.243 11.195 -36.676  2460-06-20
 2500 -0.0145  0.4710 -1.7273  2556-11-02  0.0003  0.0926  0.2781  2500-05-11  0.354 11.419 -40.038  2569-06-20
 2600  0.0097  0.4944  1.6235  2617-07-10 -0.0000  0.0912  0.2911  2679-06-04 -0.231 11.978 -38.816  2601-05-21
 2700 -0.0135  0.4907  1.6754  2748-07-28  0.0004  0.0903  0.3159  2751-05-13  0.334 11.953 -39.561  2796-07-21
 2800  0.0057  0.4611 -1.8713  2887-03-09 -0.0008  0.0916 -0.3056  2808-11-15 -0.142 11.242 -40.978  2828-06-20
 2900 -0.0037  0.4450 -1.3592  2905-01-23  0.0021  0.0931  0.2981  2954-05-19  0.089 10.862 30.835  2905-01-20
 3000  0.2250  0.4120  0.8616  3000-10-04 -0.0602  0.0995 -0.2165  3000-11-29 -5.241  9.728 -15.666  3000-09-22
Seasons, all years   -0.828  12.332 -66.966 -1928-03-21
Other 8, all years   -0.803  12.056 -60.766 -1928-04-21
```

</details>

<details>
<summary>MixA</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0013  0.4194  2.1238 -1928-03-19  0.0000  0.0947  0.3958 -1410-11-19  0.033 10.221 -51.814 -1928-03-21
-2000 -0.0075  0.4540  2.1238 -1928-03-19  0.0002  0.1045  0.3602 -1944-10-17  0.198 11.066 -51.814 -1928-03-21
-1900  0.0040  0.4150 -1.4246 -1894-08-28 -0.0005  0.1024  0.3710 -1896-11-19 -0.108 10.117 32.284 -1894-08-24
-1800 -0.0070  0.4068 -1.3969 -1752-05-31  0.0009  0.1010 -0.3267 -1731-07-29  0.183  9.903 -30.296 -1795-12-20
-1700  0.0056  0.4126  2.0385 -1691-11-13  0.0016  0.0986  0.3451 -1645-11-10 -0.152 10.038 -38.838 -1691-11-21
-1600 -0.0254  0.4344 -1.7653 -1548-01-11 -0.0002  0.1046  0.3609 -1597-12-13  0.624 10.529 38.304 -1548-01-19
-1500 -0.0039  0.4204 -1.4556 -1485-05-04  0.0001  0.1010  0.3958 -1410-11-19  0.077 10.381 -34.841 -1466-04-22
-1400  0.0120  0.4187 -1.3424 -1311-01-03 -0.0002  0.1009 -0.3263 -1336-06-15 -0.282 10.198 -30.973 -1327-09-23
-1300 -0.0098  0.4273 -1.5142 -1258-05-05  0.0001  0.0981  0.3386 -1207-11-26  0.236 10.467 -34.691 -1239-04-22
-1200  0.0075  0.4092 -1.4912 -1153-09-26 -0.0015  0.0966  0.3307 -1159-11-18 -0.171 10.040 -33.725 -1135-03-21
-1100 -0.0168  0.4292  1.4498 -1044-04-29  0.0014  0.0968  0.3188 -1081-03-21  0.396 10.296 33.241 -1031-05-23
-1000 -0.0062  0.4153  1.4340  -956-04-15 -0.0006  0.0988  0.3307  -924-11-18  0.149 10.103 -32.829  -956-04-21
 -900  0.0001  0.4273  1.6151  -807-12-21  0.0001  0.0988 -0.3094  -850-05-18 -0.010 10.417 -38.187  -807-12-20
 -800 -0.0128  0.4405 -1.8501  -790-09-08  0.0014  0.0979  0.3181  -793-11-20  0.318 10.745 -38.317  -777-04-21
 -700  0.0035  0.4529  1.6627  -681-04-10  0.0002  0.0981  0.3148  -625-11-23 -0.080 11.102 -36.117  -681-04-22
 -600  0.0026  0.4462  1.6296  -518-04-21 -0.0003  0.0949  0.3055  -595-03-20 -0.067 10.922 -40.939  -518-04-21
 -500 -0.0053  0.4359 -1.7915  -459-01-18 -0.0001  0.0980  0.3125  -438-11-28  0.128 10.612 41.391  -459-01-19
 -400  0.0063  0.4168 -1.3525  -301-09-07  0.0002  0.0963 -0.3100  -364-05-25 -0.161 10.106 30.358  -348-08-23
 -300 -0.0308  0.4152 -1.6776  -222-01-01 -0.0019  0.0950  0.3323  -259-12-21  0.761 10.174 -35.153  -267-04-21
 -200  0.0034  0.4215 -1.7377  -175-01-23  0.0008  0.0941  0.3169  -187-12-01 -0.084 10.212 39.044  -175-01-19
 -100  0.0019  0.4102 -1.4170  -083-06-15 -0.0009  0.0948  0.3035  -067-12-08 -0.034 10.020 32.605  -097-04-22
    0 -0.0062  0.4366  1.7423  0078-01-06 -0.0005  0.0941  0.3049  0070-04-22  0.142 10.563 -37.986  0013-09-23
  100  0.0270  0.4278  1.6490  0171-04-28  0.0002  0.0967 -0.3422  0127-10-17 -0.650 10.379 -36.998  0171-04-21
  200 -0.0272  0.4418  1.5708  0203-04-27  0.0002  0.0944  0.3404  0227-12-22  0.657 10.824 -37.703  0203-04-21
  300  0.0136  0.4272 -1.7549  0389-05-17 -0.0005  0.0942  0.3109  0305-03-26 -0.317 10.457 38.990  0389-05-22
  400 -0.0288  0.4234  1.5532  0408-12-18 -0.0005  0.0918  0.3082  0430-12-28  0.701 10.404 -34.588  0408-12-20
  500 -0.0028  0.4248  1.6300  0502-04-23  0.0007  0.0914  0.3304  0556-04-22  0.071 10.357 -39.948  0502-04-21
  600  0.0146  0.4138  1.3739  0678-10-30 -0.0018  0.0916 -0.3062  0613-10-16 -0.367 10.116 -29.648  0681-05-21
  700 -0.0111  0.4148 -1.5927  0788-03-01  0.0008  0.0935  0.3182  0785-12-08  0.273  9.964 33.784  0788-02-19
  800  0.0190  0.4095 -1.3724  0847-09-12 -0.0001  0.0929 -0.3072  0859-07-04 -0.465  9.924 -30.719  0884-05-20
  900 -0.0088  0.4206 -1.4743  0978-10-09 -0.0003  0.0919  0.2837  0988-12-14  0.218 10.344 -33.539  0932-05-21
 1000 -0.0098  0.4282 -1.7572  1072-01-23  0.0000  0.0920  0.3051  1042-05-03  0.236 10.348 41.022  1072-01-20
 1100  0.0010  0.4321  1.5982  1191-05-18  0.0009  0.0900  0.2998  1180-11-03 -0.024 10.606 -36.980  1191-05-22
 1200  0.0009  0.4277  1.3791  1213-05-22 -0.0004  0.0931 -0.3060  1278-11-19 -0.027 10.461 -34.512  1213-05-21
 1300 -0.0084  0.4264  1.5814  1370-06-01 -0.0001  0.0921 -0.3185  1345-06-05  0.201 10.348 -36.363  1370-06-21
 1400  0.0319  0.4226  1.9051  1418-06-06  0.0008  0.0910  0.2884  1403-01-07 -0.778 10.339 -45.204  1418-05-22
 1500 -0.0304  0.4035 -1.4908  1593-02-16 -0.0016  0.0905  0.2858  1528-05-02  0.736  9.862 34.429  1593-02-18
 1600  0.0198  0.3974  1.7210  1656-01-05  0.0002  0.0896  0.2939  1600-04-08 -0.480  9.678 -30.648  1656-01-20
 1700 -0.0146  0.4024 -1.3347  1798-03-02 -0.0004  0.0912 -0.3032  1764-11-18  0.350  9.705 -28.535  1763-02-18
 1800 -0.0030  0.4139 -1.4876  1861-06-23 -0.0003  0.0922  0.3070  1894-05-31  0.079 10.111 36.994  1861-06-21
 1900  0.0208  0.4069 -1.4848  1909-05-28 -0.0010  0.0920 -0.3078  1903-06-21 -0.510  9.872 34.834  1909-05-21
 2000 -0.0107  0.4237  1.5385  2018-11-24  0.0011  0.0912  0.2880  2014-05-12  0.268 10.333 -35.836  2018-11-22
 2100  0.0090  0.4083  1.3197  2160-10-16 -0.0001  0.0907  0.2948  2145-05-03 -0.221 10.021 -28.687  2160-10-22
 2200 -0.0120  0.4123  1.4456  2270-11-24  0.0001  0.0909 -0.2966  2250-11-30  0.296 10.094 -33.586  2270-11-22
 2300  0.0095  0.4150 -1.6859  2347-06-24  0.0015  0.0912 -0.3031  2322-11-06 -0.233 10.164 41.321  2347-06-21
 2400  0.0138  0.3875  1.3832  2460-06-16 -0.0008  0.0926  0.3012  2452-05-17 -0.333  9.390 32.445  2477-04-19
 2500 -0.0107  0.3972 -1.6133  2556-11-01  0.0003  0.0926  0.2788  2500-05-11  0.263  9.620 34.114  2556-10-22
 2600  0.0134  0.4000  1.4048  2601-05-22 -0.0000  0.0912  0.2904  2679-06-04 -0.323  9.660 -34.163  2601-05-21
 2700 -0.0097  0.4025 -1.3882  2714-05-12  0.0004  0.0904  0.3164  2751-05-13  0.243  9.813 -31.542  2796-07-21
 2800  0.0095  0.3957 -1.6463  2887-03-09 -0.0008  0.0916 -0.3045  2808-11-15 -0.232  9.645 -33.563  2828-06-20
 2900  0.0001  0.4046 -1.4136  2994-10-03  0.0021  0.0932  0.2979  2954-05-19 -0.003  9.885 34.323  2998-05-20
 3000  0.2287  0.3716  0.7537  3000-10-05 -0.0602  0.0987 -0.2163  3000-11-29 -5.452  7.798 -13.653  3000-03-20
Seasons, all years    0.015  10.253 -51.814 -1928-03-21
Other 8, all years    0.041  10.205 -45.204  1418-05-22
```

</details>

<details>
<summary>V24</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All  0.5531  1.1761  5.6781 -1882-04-27  0.0748  1.5218  9.4568 -1992-03-05 -13.467 28.752 -141.472 -1890-05-24
-2000  2.5474  2.7241  5.4002 -1938-05-10  0.4862  5.5696  9.4568 -1992-03-05 -62.019 66.623 -132.774 -1939-04-21
-1900  2.3129  2.4980  5.6781 -1882-04-27  0.4299  4.7902  8.0928 -1878-03-04 -56.311 60.963 -141.472 -1890-05-24
-1800  1.7606  1.9975  5.0043 -1741-03-31  0.3818  4.1312  7.2719 -1791-03-04 -42.830 48.885 -124.296 -1702-04-22
-1700  2.1795  2.3781  5.3757 -1670-04-25  0.3423  3.5136  6.2927 -1695-02-25 -53.096 58.151 -134.203 -1670-04-23
-1600  1.1326  1.4332  4.2550 -1591-04-21  0.2982  3.0188  5.6002 -1595-02-23 -27.590 35.127 -106.065 -1591-04-22
-1500  1.8274  2.0171  4.6573 -1403-05-15  0.2664  2.5462  4.9420 -1500-02-21 -44.517 49.546 -115.935 -1404-05-22
-1400  1.2455  1.5025  4.2365 -1386-04-09  0.2337  2.1477  4.2105 -1393-02-19 -30.318 36.748 -101.201 -1388-05-23
-1300  1.5178  1.7028  4.4074 -1207-04-13  0.2040  1.7987  3.6678 -1297-03-01 -36.943 41.625 -95.049 -1207-04-21
-1200  1.7736  1.9210  4.5390 -1183-04-15  0.1768  1.4897  3.0537 -1198-02-25 -43.161 46.956 -99.238 -1167-04-21
-1100  1.3803  1.5622  3.7219 -1025-05-05  0.1558  1.2490  2.6967 -1085-03-02 -33.650 38.133 -87.936 -1002-03-21
-1000  1.8557  1.9894  4.3678  -918-04-26  0.1327  1.0208  2.4580  -990-03-02 -45.193 48.722 -107.689  -918-05-23
 -900  1.2406  1.4738  3.7937  -886-04-28  0.1143  0.8673  2.1872  -859-03-01 -30.213 36.156 -87.300  -839-04-21
 -800  1.2766  1.5467  4.2518  -713-04-13  0.1020  0.7199  1.8205  -800-03-04 -31.076 37.857 -89.645  -739-06-23
 -700  0.9265  1.2980  3.7712  -681-05-13  0.0841  0.6021  1.5538  -688-02-29 -22.531 31.884 -84.897  -681-04-22
 -600  0.6192  1.0762  3.6144  -598-05-03  0.0726  0.5298  1.4549  -592-03-15 -15.086 26.412 -82.563  -519-05-22
 -500  0.7301  1.1106  3.6220  -440-05-24  0.0622  0.4232  1.2680  -480-03-06 -17.801 27.372 -90.742  -440-05-22
 -400  0.3704  0.7882  2.8328  -361-05-20  0.0499  0.3918  1.3325  -373-02-28 -9.021 19.360 -69.362  -361-04-21
 -300  0.7039  0.9433  3.3151  -235-04-12  0.0417  0.3361  0.9715  -242-03-19 -17.129 23.046 -63.799  -203-05-22
 -200  0.5095  0.7969  2.5989  -109-01-24  0.0351  0.3116  0.9277  -154-03-09 -12.395 19.315 -57.902  -171-05-22
 -100  0.5705  0.8149  2.5427  -040-05-17  0.0269  0.3005  0.8517  -018-03-07 -13.867 19.847 -58.510  -030-03-21
    0  0.5364  0.7961  2.7655  0002-03-03  0.0225  0.2875  0.8223  0065-02-06 -13.087 19.515 -52.467  0002-02-18
  100  0.2201  0.6374  2.2555  0157-03-24  0.0183  0.2736  0.9965  0113-02-27 -5.368 15.624 -50.280  0157-03-20
  200  0.2035  0.6382  2.3744  0203-03-29  0.0136  0.2677  0.7697  0244-03-17 -4.952 15.525 -46.155  0239-03-21
  300 -0.0608  0.6072 -2.3479  0378-10-20  0.0104  0.2559  0.7304  0332-03-08  1.498 14.642 48.918  0378-10-23
  400 -0.0352  0.6327 -2.1802  0457-02-28  0.0081  0.2407 -0.7453  0445-10-12  0.871 15.386 -45.096  0454-04-20
  500 -0.0118  0.6373 -2.3960  0551-02-08  0.0049  0.2372  0.7274  0599-02-25  0.294 15.637 53.348  0504-09-23
  600  0.1457  0.6143 -2.2985  0615-11-05  0.0031  0.2350  0.7249  0671-03-14 -3.583 15.141 -50.158  0649-06-22
  700  0.2793  0.6670  2.3386  0743-06-27  0.0025  0.2265  0.6747  0778-05-01 -6.804 16.151 -52.539  0743-06-23
  800  0.3654  0.6978  2.2674  0880-04-22 -0.0005  0.2322 -0.6409  0800-06-19 -8.893 16.890 -53.960  0885-05-21
  900  0.3913  0.7535  2.8389  0932-05-17  0.0003  0.2338 -0.7070  0979-10-18 -9.518 18.448 -61.227  0932-05-21
 1000  0.2898  0.7634  2.5387  1003-05-14 -0.0022  0.2229  0.6876  1085-01-11 -7.040 18.714 -57.469  1087-06-22
 1100  0.1267  0.7426  2.4277  1181-05-27 -0.0008  0.2329 -0.6636  1134-11-28 -3.093 18.272 -53.956  1181-06-22
 1200  0.0249  0.7523 -2.5299  1232-11-23 -0.0019  0.2221  0.6905  1264-04-29 -0.630 18.345 -57.621  1213-06-21
 1300 -0.1726  0.7247 -2.8301  1356-01-25 -0.0017  0.2256 -0.6391  1393-11-07  4.203 17.380 62.317  1356-01-20
 1400 -0.1206  0.6759  2.4298  1418-05-17 -0.0011  0.2184 -0.6630  1465-10-26  2.935 16.346 56.526  1435-03-21
 1500 -0.1903  0.6357 -2.4415  1593-02-13 -0.0028  0.2305 -0.7082  1596-11-15  4.639 15.622 52.303  1511-01-21
 1600 -0.0527  0.5523 -2.1971  1672-03-19 -0.0016  0.2155 -0.6381  1620-12-06  1.302 13.554 52.644  1672-03-19
 1700 -0.0720  0.5345 -2.0350  1798-02-28 -0.0034  0.2300 -0.6558  1772-06-28  1.732 12.948 44.320  1704-03-20
 1800 -0.0275  0.5449  2.0796  1896-04-16 -0.0017  0.2252  0.6494  1822-04-18  0.660 13.043 -43.264  1896-04-19
 1900 -0.1331  0.5526 -1.9767  1962-09-26 -0.0045  0.2287 -0.6873  1951-10-27  3.245 13.228 45.982  1962-09-23
 2000 -0.2426  0.6095 -2.3101  2003-02-16 -0.0010  0.2211 -0.7394  2082-11-26  5.913 15.000 49.821  2003-02-19
 2100 -0.3490  0.6708 -2.5258  2117-10-29 -0.0016  0.2287 -0.7348  2130-11-20  8.514 16.461 52.905  2193-11-21
 2200 -0.4094  0.7160 -2.5994  2240-03-06 -0.0027  0.2130  0.6051  2260-04-22  9.982 17.410 59.377  2240-02-19
 2300 -0.3194  0.6545 -2.6027  2304-12-02  0.0004  0.2245  0.6652  2308-04-27  7.758 15.747 44.962  2351-12-22
 2400 -0.1639  0.6035 -2.2616  2401-02-27 -0.0032  0.2180 -0.6367  2437-09-28  3.983 14.438 49.696  2445-02-18
 2500 -0.0032  0.5672 -2.2195  2556-11-02 -0.0020  0.2240 -0.6710  2592-12-04  0.078 13.847 -50.024  2569-05-20
 2600  0.2024  0.6106  2.2911  2697-12-23 -0.0022  0.2184 -0.6796  2616-11-19 -4.923 15.081 -53.389  2697-12-21
 2700  0.2616  0.6571  2.3195  2712-06-30 -0.0013  0.2307  0.7097  2794-04-27 -6.341 16.065 -54.842  2748-07-22
 2800  0.2769  0.6965  2.4966  2806-05-10 -0.0026  0.2210 -0.5859  2811-11-17 -6.745 16.868 -52.345  2870-06-20
 2900  0.2178  0.7226  2.2979  2902-07-22  0.0008  0.2287 -0.6845  2923-10-08 -5.316 17.499 -57.533  2902-07-22
 3000  0.2116  0.7183 -1.8955  3000-12-30 -0.0305  0.0912 -0.1982  3000-11-01 -3.848 17.985 34.790  3000-12-22
Seasons, all years  -13.341  28.293 -132.388 -1928-03-21
Other 8, all years  -13.530  28.979 -141.472 -1890-05-24
```

</details>

<details>
<summary>V72</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All  0.6870  1.0443  4.5519 -1909-03-02  0.0012  1.4941 -8.6401 -2000-09-12 -16.728 25.554 -112.105 -1909-03-21
-2000  2.3894  2.4763  4.5519 -1909-03-02  0.0464  5.5275 -8.6401 -2000-09-12 -58.167 60.419 -112.105 -1909-03-21
-1900  1.9521  2.0566  3.9231 -1877-02-26  0.0358  4.7536 -7.4271 -1893-09-10 -47.538 50.255 -92.118 -1877-03-22
-1800  1.7867  1.9088  3.8214 -1704-03-16  0.0269  4.0888 -6.5258 -1797-09-19 -43.490 46.727 -91.040 -1704-03-21
-1700  1.7632  1.8671  3.5926 -1690-03-30  0.0237  3.4789  5.5713 -1699-03-12 -42.949 45.724 -84.762 -1658-03-22
-1600  1.5596  1.6677  3.1268 -1578-03-26  0.0138  2.9829 -4.8287 -1594-09-11 -37.967 40.841 -76.532 -1578-04-22
-1500  1.8675  1.9403  3.5290 -1420-04-07  0.0120  2.5053 -4.0931 -1498-09-15 -45.492 47.515 -87.048 -1420-04-21
-1400  1.7034  1.7705  3.2169 -1388-04-20  0.0069  2.1099  3.5016 -1392-03-03 -41.468 43.322 -79.553 -1388-04-22
-1300  1.8276  1.8863  3.4745 -1263-04-02  0.0028  1.7597 -3.0405 -1287-09-12 -44.502 46.113 -83.441 -1215-04-22
-1200  1.7326  1.7967  3.4819 -1183-03-20  0.0003  1.4451  2.4693 -1189-03-11 -42.180 43.922 -85.651 -1183-03-21
-1100  1.5233  1.6118  3.3503 -1025-04-09 -0.0013  1.2110 -2.1321 -1084-09-18 -37.106 39.410 -77.529 -1025-04-21
-1000  1.4698  1.5683  3.0863  -978-04-15 -0.0021  0.9777 -1.7712  -988-09-07 -35.788 38.368 -74.281  -978-04-22
 -900  1.2290  1.3479  2.6986  -820-03-28 -0.0046  0.8204 -1.4727  -873-09-23 -29.933 33.057 -65.267  -820-04-21
 -800  1.1898  1.3049  2.6665  -761-03-26 -0.0007  0.6721  1.4447  -799-02-23 -28.967 32.013 -64.976  -788-04-21
 -700  1.0565  1.1627  2.5806  -694-04-26 -0.0039  0.5477 -1.1028  -670-09-03 -25.723 28.548 -62.216  -662-04-21
 -600  1.0385  1.1232  2.3283  -531-04-02 -0.0039  0.4622 -1.0253  -598-09-19 -25.290 27.509 -51.219  -583-03-21
 -500  0.9950  1.0603  2.2253  -472-05-03 -0.0027  0.3598  0.8235  -444-03-01 -24.228 25.944 -49.879  -472-06-23
 -400  0.8468  0.9109  1.9421  -331-05-04 -0.0051  0.3113  0.7598  -372-02-18 -20.624 22.302 -46.669  -331-05-22
 -300  0.8015  0.8793  2.1360  -299-03-31 -0.0042  0.2549  0.6975  -241-03-09 -19.506 21.483 -49.503  -291-03-21
 -200  0.6100  0.7070  1.8804  -112-04-04 -0.0044  0.2252  0.6229  -169-02-25 -14.851 17.336 -43.389  -112-04-20
 -100  0.5356  0.6608  1.7497  -053-04-03 -0.0036  0.2137 -0.5476  -064-09-23 -13.034 16.178 -37.522  -053-04-22
    0  0.4395  0.5895  1.4553  0029-04-07 -0.0045  0.1892  0.5084  0018-02-28 -10.710 14.412 -35.599  0078-05-22
  100  0.3823  0.5644  1.5270  0123-04-06 -0.0023  0.1872  0.5430  0114-02-17 -9.299 13.883 -36.214  0155-05-22
  200  0.3499  0.5362  1.4811  0238-05-28 -0.0024  0.1613  0.5081  0245-03-08 -8.524 13.192 -34.046  0238-05-22
  300  0.3944  0.5546  1.4119  0315-06-05 -0.0033  0.1507  0.4862  0317-02-24 -9.589 13.692 -33.796  0316-06-23
  400  0.3737  0.5133  1.3943  0441-06-22 -0.0016  0.1321  0.4049  0448-03-15 -9.104 12.647 -35.085  0441-06-22
  500  0.4194  0.5431  1.5521  0505-06-11 -0.0032  0.1182  0.3781  0551-01-06 -10.210 13.345 -35.703  0505-05-22
  600  0.4379  0.5513  1.3728  0679-06-04 -0.0031  0.1165  0.3503  0683-02-26 -10.674 13.516 -30.422  0646-05-22
  700  0.4185  0.5425  1.4587  0743-05-29 -0.0027  0.1073 -0.3488  0787-07-16 -10.187 13.275 -34.614  0743-06-23
  800  0.4254  0.5537  1.6310  0884-04-25 -0.0028  0.1138 -0.3888  0859-07-04 -10.362 13.552 -37.807  0884-05-20
  900  0.4204  0.5518  1.4262  0980-07-05 -0.0031  0.1101 -0.3370  0907-07-09 -10.233 13.578 -33.049  0967-05-21
 1000  0.3859  0.5305  1.4444  1039-06-04 -0.0026  0.1077  0.3339  1084-12-30 -9.397 13.032 -33.636  1007-05-22
 1100  0.3992  0.5172  1.3248  1153-07-22 -0.0015  0.1057  0.3107  1169-02-25 -9.721 12.719 -32.880  1153-07-23
 1200  0.3778  0.5040  1.3964  1247-07-06 -0.0030  0.0991 -0.3223  1278-11-19 -9.206 12.442 -30.816  1295-06-21
 1300  0.3089  0.4372  1.3598  1389-06-29 -0.0013  0.0996 -0.3227  1345-07-03 -7.526 10.717 -30.575  1389-06-21
 1400  0.2646  0.4066  1.3325  1437-07-03 -0.0020  0.0960 -0.3270  1417-06-21 -6.444  9.995 -29.503  1437-06-22
 1500  0.1428  0.3352  1.1527  1501-06-11 -0.0031  0.0970  0.3134  1523-01-17 -3.481  8.227 -25.551  1525-06-22
 1600  0.0842  0.3081  1.1881  1656-06-18 -0.0019  0.1010  0.2935  1659-05-04 -2.046  7.495 -28.298  1656-06-20
 1700 -0.0088  0.3118 -0.9088  1719-02-13 -0.0027  0.1002  0.3066  1758-01-15  0.209  7.525 -19.668  1710-07-23
 1800 -0.0466  0.3106 -1.2066  1878-10-30 -0.0027  0.1110 -0.3210  1879-11-19  1.137  7.485 21.575  1878-10-23
 1900 -0.0669  0.3199 -1.2450  1956-02-24 -0.0031  0.1051 -0.3247  1927-11-14  1.627  7.740 24.972  1956-03-20
 2000 -0.0938  0.3130 -1.1848  2068-12-10 -0.0014  0.1057 -0.3170  2058-12-12  2.290  7.596 26.635  2068-11-21
 2100 -0.0522  0.3114 -1.0639  2128-01-24 -0.0021  0.0993 -0.3398  2130-12-18  1.272  7.594 23.073  2128-01-20
 2200 -0.0659  0.3278 -1.3056  2240-02-16 -0.0021  0.0929 -0.2997  2250-11-29  1.608  8.093 27.879  2240-02-19
 2300  0.0176  0.3086  1.1846  2302-06-24 -0.0007  0.0956 -0.3147  2322-11-06 -0.430  7.526 -28.832  2302-06-22
 2400  0.0605  0.3288  1.2520  2492-07-07 -0.0028  0.0937 -0.3112  2453-11-24 -1.472  7.985 -27.475  2492-06-19
 2500  0.0833  0.3007  0.9721  2540-07-31 -0.0021  0.1018 -0.3278  2544-12-12 -2.026  7.304 -22.620  2564-07-21
 2600  0.1278  0.3357  1.0806  2652-07-12 -0.0020  0.1022  0.3302  2679-05-07 -3.109  8.109 -26.927  2628-06-20
 2700  0.1352  0.3187  1.1266  2700-07-05 -0.0026  0.1085  0.3473  2751-05-13 -3.287  7.769 -25.042  2729-07-22
 2800  0.1609  0.3184  1.3452  2823-06-27 -0.0025  0.1119 -0.3656  2808-11-04 -3.919  7.826 -29.385  2823-07-22
 2900  0.2013  0.3490  1.2219  2967-07-25 -0.0019  0.1121 -0.3913  2939-11-08 -4.900  8.600 -29.638  2967-07-22
 3000  0.1342  0.2360  0.5553  3000-09-06 -0.0274  0.1052 -0.2376  3000-01-06 -3.424  6.228 -10.057  3000-06-20
Seasons, all years  -16.702  25.729 -112.105 -1909-03-21
Other 8, all years  -16.740  25.466 -109.147 -1941-02-18
```

</details>

<details>
<summary>V200</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All  0.7037  1.0457  3.7972 -1925-03-28  0.0012  1.5216 -8.6840 -2000-09-11 -17.135 25.596 -93.062 -1917-03-21
-2000  2.5670  2.6203  3.7972 -1925-03-28  0.0471  5.6655 -8.6840 -2000-09-11 -62.496 64.021 -93.062 -1917-03-21
-1900  2.2162  2.2822  3.5551 -1885-03-23  0.0363  4.8641 -7.4473 -1896-09-15 -53.973 55.821 -89.018 -1885-03-22
-1800  2.1034  2.1640  3.3383 -1705-03-28  0.0283  4.1747 -6.5620 -1800-09-12 -51.197 52.931 -79.453 -1720-04-21
-1700  2.0187  2.0778  3.3657 -1682-03-29  0.0222  3.5394 -5.4835 -1694-09-12 -49.169 50.867 -79.613 -1682-03-22
-1600  1.7654  1.8178  2.7951 -1501-03-24  0.0137  3.0260 -4.7321 -1597-09-14 -42.978 44.484 -69.114 -1501-04-21
-1500  1.9032  1.9471  2.9489 -1479-04-04  0.0116  2.5351 -3.9787 -1491-09-14 -46.364 47.640 -72.839 -1422-03-21
-1400  1.6591  1.7057  2.7013 -1383-03-23  0.0053  2.1310 -3.3565 -1396-09-14 -40.388 41.715 -67.035 -1383-03-22
-1300  1.7109  1.7560  2.6779 -1240-04-05  0.0026  1.7790 -2.8248 -1290-09-15 -41.660 42.939 -63.923 -1202-03-21
-1200  1.6017  1.6548  2.5590 -1196-03-28  0.0007  1.4609 -2.3338 -1196-09-19 -38.987 40.479 -63.358 -1187-03-21
-1100  1.4283  1.4866  2.3185 -1068-03-10 -0.0013  1.2261 -1.9742 -1089-09-15 -34.784 36.402 -55.403 -1035-04-21
-1000  1.4169  1.4740  2.3721  -953-03-29 -0.0016  0.9965 -1.6356  -993-09-10 -34.501 36.099 -57.307  -976-04-21
 -900  1.2177  1.2763  2.1210  -900-03-15 -0.0031  0.8399 -1.3962  -886-09-19 -29.658 31.277 -51.526  -897-03-22
 -800  1.2015  1.2540  2.0040  -742-04-24 -0.0017  0.6889  1.1980  -799-02-25 -29.251 30.730 -49.333  -709-04-21
 -700  1.0644  1.1113  1.8745  -686-04-19 -0.0041  0.5640  0.9697  -691-03-03 -25.912 27.225 -46.143  -686-03-21
 -600  1.0493  1.0900  1.7194  -590-04-08 -0.0032  0.4693  0.8182  -596-03-03 -25.550 26.699 -42.530  -537-04-21
 -500  0.9741  1.0148  1.7031  -475-03-29 -0.0037  0.3588  0.6664  -496-03-06 -23.715 24.862 -40.983  -490-04-22
 -400  0.8442  0.8880  1.5596  -386-04-04 -0.0052  0.3015 -0.5482  -399-09-14 -20.562 21.767 -35.186  -386-04-21
 -300  0.8024  0.8577  1.5214  -300-05-05 -0.0033  0.2300  0.4529  -277-03-17 -19.534 21.033 -37.170  -267-04-21
 -200  0.6343  0.7053  1.4231  -192-04-18 -0.0048  0.1894  0.3785  -181-03-06 -15.450 17.318 -34.966  -192-03-21
 -100  0.5845  0.6650  1.2612  -015-04-14 -0.0033  0.1660 -0.3317  -092-09-06 -14.225 16.347 -30.307  -047-04-21
    0  0.5045  0.5969  1.1759  0012-04-15 -0.0035  0.1310  0.2901  0054-02-18 -12.295 14.683 -27.261  0047-03-21
  100  0.4169  0.5244  1.0996  0171-04-29 -0.0027  0.1256 -0.2685  0158-10-02 -10.142 12.918 -24.942  0136-05-22
  200  0.4138  0.5182  1.0714  0230-05-20 -0.0030  0.0945  0.2330  0209-03-16 -10.083 12.756 -25.788  0230-04-21
  300  0.3876  0.4856  1.0561  0347-06-25 -0.0031  0.0822 -0.2057  0361-10-16 -9.428 11.947 -26.310  0347-06-23
  400  0.4034  0.4967  1.0173  0461-06-22 -0.0022  0.0649  0.1757  0400-03-06 -9.829 12.227 -25.670  0461-06-22
  500  0.4132  0.4941  0.9750  0566-05-26 -0.0038  0.0493 -0.1500  0598-10-09 -10.056 12.155 -23.681  0566-06-22
  600  0.4320  0.5123  1.0054  0694-04-12 -0.0024  0.0543 -0.1671  0645-09-19 -10.528 12.612 -24.137  0645-05-22
  700  0.4223  0.5051  1.0555  0722-07-04 -0.0030  0.0477  0.1338  0791-03-06 -10.278 12.431 -24.580  0724-05-22
  800  0.3926  0.4729  0.9499  0815-06-13 -0.0030  0.0569  0.1486  0819-01-28 -9.563 11.630 -23.831  0814-06-22
  900  0.3792  0.4635  0.9985  0961-07-03 -0.0020  0.0573 -0.1541  0929-09-07 -9.230 11.403 -21.975  0900-06-22
 1000  0.3251  0.4155  0.9166  1054-07-11 -0.0025  0.0540  0.1476  1058-03-01 -7.916 10.225 -20.645  1084-05-21
 1100  0.3172  0.4070  0.9027  1144-07-09 -0.0020  0.0560 -0.1444  1166-10-23 -7.720 10.020 -20.710  1142-06-22
 1200  0.3110  0.4008  0.9299  1240-07-24 -0.0026  0.0425 -0.1296  1262-10-13 -7.573  9.866 -22.604  1240-07-22
 1300  0.2638  0.3641  0.8480  1319-07-22 -0.0017  0.0433 -0.1450  1309-11-12 -6.422  8.962 -20.100  1319-06-22
 1400  0.2320  0.3369  0.8098  1412-07-27 -0.0028  0.0351  0.1037  1412-02-18 -5.650  8.293 -18.803  1483-07-23
 1500  0.1756  0.2984  0.7398  1561-07-02 -0.0024  0.0361 -0.1129  1546-11-04 -4.279  7.329 -17.027  1562-06-22
 1600  0.1099  0.2703  0.6953  1634-07-08 -0.0020  0.0420  0.1153  1615-02-26 -2.675  6.641 -16.181  1644-06-21
 1700  0.0678  0.2501  0.6638  1727-07-15 -0.0034  0.0415 -0.1450  1702-07-16 -1.651  6.130 -15.096  1726-07-23
 1800  0.0181  0.2379  0.6100  1820-07-22 -0.0017  0.0508 -0.1411  1831-11-26 -0.435  5.821 -14.664  1820-07-23
 1900 -0.0071  0.2419 -0.6319  1958-01-17 -0.0025  0.0449 -0.1155  1940-08-26  0.171  5.868 12.680  1946-01-20
 2000 -0.0279  0.2359 -0.6031  2050-02-02 -0.0021  0.0484 -0.1316  2082-12-01  0.683  5.729 -12.662  2055-07-22
 2100 -0.0397  0.2437 -0.6345  2121-01-30 -0.0017  0.0413 -0.1182  2114-11-16  0.962  5.898 14.240  2169-01-19
 2200 -0.0432  0.2484 -0.6573  2287-01-16 -0.0021  0.0366 -0.1131  2273-11-21  1.053  6.049 14.184  2228-01-21
 2300 -0.0163  0.2372 -0.6405  2306-01-18 -0.0016  0.0356 -0.1178  2305-12-03  0.392  5.759 14.788  2365-01-20
 2400  0.0225  0.2405  0.6863  2492-07-06 -0.0027  0.0318  0.1042  2481-06-08 -0.545  5.876 -13.802  2470-07-22
 2500  0.0411  0.2370  0.6048  2510-07-18 -0.0016  0.0391 -0.1195  2556-11-12 -1.001  5.777 -14.130  2564-07-21
 2600  0.0798  0.2385  0.6765  2674-07-22 -0.0028  0.0408 -0.1168  2697-11-20 -1.943  5.844 -17.025  2674-07-22
 2700  0.1178  0.2497  0.6898  2728-07-26 -0.0022  0.0462 -0.1423  2793-11-08 -2.867  6.135 -15.750  2792-07-21
 2800  0.1365  0.2563  0.7338  2899-08-07 -0.0016  0.0509 -0.1341  2875-11-09 -3.328  6.300 -15.913  2827-07-22
 2900  0.1789  0.2820  0.7170  2970-07-08 -0.0024  0.0491 -0.1596  2984-01-15 -4.354  6.941 -16.741  2913-07-22
 3000  0.2099  0.3045  0.6318  3000-07-12 -0.0004  0.0523 -0.1025  3000-01-08 -4.764  7.857 -14.523  3000-07-22
Seasons, all years  -17.164  25.876 -93.062 -1917-03-21
Other 8, all years  -17.121  25.456 -88.621 -1917-02-18
```

</details>

<details>
<summary>VFit</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0013  0.3410  1.9116 -1691-11-13  0.0000  0.0948  0.3954 -1410-11-19  0.033  8.281 42.037  1072-01-20
-2000 -0.0025  0.3797  1.4470 -1928-03-18 -0.0001  0.1046  0.3601 -1944-10-17  0.077  9.219 -34.390 -1928-03-21
-1900 -0.0078  0.3514 -1.3376 -1847-09-27 -0.0008  0.1025  0.3706 -1896-11-19  0.179  8.546 30.366 -1847-09-22
-1800 -0.0006  0.3388 -1.2590 -1721-01-25  0.0006  0.1011 -0.3281 -1731-07-29  0.028  8.194 28.371 -1721-01-19
-1700  0.0071  0.3409  1.9116 -1691-11-13  0.0014  0.0987  0.3450 -1645-11-10 -0.189  8.278 -36.874 -1691-11-21
-1600 -0.0243  0.3552  1.3216 -1533-11-05 -0.0004  0.1046  0.3588 -1597-12-13  0.597  8.534 -26.608 -1512-12-19
-1500 -0.0060  0.3462  1.5412 -1439-11-11 -0.0000  0.1011  0.3954 -1410-11-19  0.131  8.566 -33.171 -1439-10-22
-1400  0.0087  0.3346  1.3224 -1392-11-09 -0.0003  0.1010 -0.3261 -1317-07-14 -0.200  8.155 -26.495 -1360-10-22
-1300 -0.0057  0.3471  1.4721 -1202-10-24  0.0001  0.0981  0.3388 -1207-11-25  0.137  8.461 -34.583 -1202-10-23
-1200  0.0073  0.3277 -1.5776 -1153-09-26 -0.0015  0.0967  0.3309 -1159-11-18 -0.170  8.027 34.877 -1153-09-23
-1100 -0.0190  0.3461 -1.5080 -1027-09-17  0.0014  0.0968  0.3194 -1081-03-21  0.450  8.228 29.765 -1027-09-23
-1000 -0.0058  0.3368 -1.3104  -963-10-08 -0.0006  0.0988  0.3302  -924-11-18  0.138  8.137 27.421  -963-09-23
 -900  0.0008  0.3464 -1.5100  -822-09-06  0.0001  0.0989 -0.3092  -850-05-18 -0.027  8.396 -34.985  -807-12-20
 -800 -0.0097  0.3664 -1.8547  -790-09-08  0.0015  0.0980  0.3180  -793-11-20  0.240  8.930 36.669  -743-09-22
 -700 -0.0017  0.3803  1.3852  -681-04-10  0.0003  0.0981  0.3147  -625-11-23  0.045  9.324 31.432  -637-11-21
 -600  0.0055  0.3708  1.3430  -523-12-07 -0.0002  0.0949  0.3052  -595-03-20 -0.135  9.044 27.453  -538-08-24
 -500 -0.0090  0.3564  1.3149  -472-06-28 -0.0000  0.0980  0.3128  -438-11-28  0.218  8.645 29.456  -459-01-19
 -400  0.0137  0.3449  1.3264  -350-11-19  0.0003  0.0963  0.3099  -366-11-06 -0.340  8.324 -29.399  -350-11-21
 -300 -0.0375  0.3289 -1.3934  -223-12-31 -0.0018  0.0951  0.3329  -259-12-21  0.923  8.043 25.379  -284-11-21
 -200  0.0073  0.3380 -1.6527  -175-01-23  0.0009  0.0941  0.3171  -187-12-01 -0.178  8.134 36.613  -175-01-19
 -100 -0.0012  0.3368 -1.3077  -079-11-10 -0.0008  0.0948  0.3034  -008-12-22  0.041  8.214 28.151  -079-10-23
    0 -0.0009  0.3474  1.5386  0013-10-14 -0.0003  0.0941  0.3061  0070-04-22  0.013  8.338 -35.620  0013-10-23
  100  0.0216  0.3579  1.4826  0125-01-29  0.0004  0.0967 -0.3411  0127-10-17 -0.519  8.637 -30.800  0125-01-19
  200 -0.0271  0.3634  1.2544  0213-12-15  0.0004  0.0944  0.3403  0227-12-22  0.653  8.892 -27.219  0282-11-21
  300  0.0141  0.3350  1.4442  0329-12-22 -0.0003  0.0942  0.3117  0305-03-26 -0.327  8.205 -33.970  0329-12-21
  400 -0.0263  0.3512  1.3362  0408-12-18 -0.0003  0.0918  0.3089  0430-12-28  0.638  8.642 -29.849  0408-12-20
  500 -0.0018  0.3382  1.4252  0566-12-05  0.0009  0.0914  0.3307  0556-04-22  0.049  8.211 -30.188  0534-12-21
  600  0.0098  0.3313  1.3113  0692-12-03 -0.0016  0.0916 -0.3056  0613-10-16 -0.251  8.063 -27.442  0692-12-20
  700 -0.0068  0.3294  1.3868  0739-12-08  0.0010  0.0935  0.3181  0785-12-08  0.170  7.850 -27.984  0771-11-22
  800  0.0170  0.3328  1.4382  0897-11-12  0.0001  0.0929 -0.3067  0859-07-04 -0.417  7.989 -30.331  0897-11-21
  900 -0.0043  0.3369 -1.4318  0978-11-05 -0.0001  0.0919  0.2840  0988-12-14  0.108  8.284 33.586  0978-10-23
 1000 -0.0191  0.3502 -1.7946  1072-01-22  0.0002  0.0920  0.3054  1042-05-03  0.463  8.419 42.037  1072-01-20
 1100  0.0070  0.3551 -1.3170  1119-01-12  0.0010  0.0900  0.3000  1180-11-03 -0.171  8.721 28.971  1119-01-20
 1200 -0.0022  0.3449 -1.2532  1262-11-09 -0.0003  0.0931 -0.3060  1278-11-19  0.049  8.426 -28.399  1213-06-21
 1300 -0.0010  0.3516 -1.3331  1356-01-08 -0.0000  0.0921 -0.3182  1345-06-05  0.019  8.483 28.924  1323-12-22
 1400  0.0244  0.3402 -1.4176  1467-10-29  0.0009  0.0910  0.2886  1403-01-07 -0.595  8.334 -32.033  1418-05-22
 1500 -0.0281  0.3215 -1.1594  1593-03-16 -0.0016  0.0905  0.2860  1528-05-02  0.679  7.839 25.956  1546-02-19
 1600  0.0189  0.3173  1.5276  1656-01-06  0.0003  0.0896  0.2940  1600-04-08 -0.456  7.687 -27.881  1656-01-20
 1700 -0.0108  0.3135  1.2454  1781-12-01 -0.0003  0.0912 -0.3032  1764-11-18  0.257  7.498 -24.903  1738-10-23
 1800 -0.0069  0.3405  1.3289  1828-11-29 -0.0003  0.0922  0.3070  1894-05-31  0.172  8.296 -28.006  1893-03-20
 1900  0.0202  0.3260 -1.4920  1956-02-24 -0.0010  0.0920 -0.3076  1903-06-21 -0.494  7.856 -30.468  1917-11-22
 2000 -0.0085  0.3415  1.4279  2018-11-24  0.0011  0.0912  0.2881  2014-05-12  0.214  8.308 -32.997  2018-11-22
 2100  0.0104  0.3335  1.1970  2130-03-06 -0.0001  0.0907  0.2949  2145-05-03 -0.255  8.184 26.026  2114-10-23
 2200 -0.0118  0.3306 -1.4987  2240-02-16 -0.0000  0.0909 -0.2967  2250-11-30  0.290  8.099 32.076  2240-02-19
 2300  0.0054  0.3314 -1.3584  2304-12-02  0.0013  0.0912 -0.3034  2322-11-06 -0.132  8.100 -31.927  2302-06-22
 2400  0.0134  0.3194 -1.2182  2477-04-01 -0.0009  0.0926  0.3008  2452-05-17 -0.323  7.710 28.108  2477-04-19
 2500 -0.0066  0.3115 -1.5659  2556-11-02  0.0001  0.0926 -0.2789  2525-11-12  0.162  7.513 33.724  2556-11-21
 2600  0.0100  0.3289 -1.2580  2603-11-01 -0.0002  0.0912  0.2898  2679-06-04 -0.240  7.853 -27.308  2669-10-23
 2700 -0.0031  0.3269 -1.1265  2719-11-08  0.0002  0.0904  0.3162  2751-05-13  0.082  7.958 24.173  2714-03-21
 2800 -0.0013  0.3208 -1.4293  2840-03-10 -0.0011  0.0916 -0.3049  2808-11-15  0.030  7.822 27.573  2840-03-19
 2900  0.0079  0.3293  1.4199  2902-12-29  0.0018  0.0932  0.2975  2954-05-19 -0.195  8.019 -29.805  2902-12-22
 3000  0.0077  0.1882  0.4628  3000-10-05 -0.0607  0.0987 -0.2167  3000-11-29 -0.090  2.823 -4.953  3000-10-23
Seasons, all years    0.015   8.326  36.669  -743-09-22
Other 8, all years    0.041   8.259  42.037  1072-01-20
```

</details>

<details>
<summary>Full</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All  0.7035  1.0436  3.7307 -1965-03-09  0.0101  1.5185 -8.6130 -2000-09-13 -17.129 25.552 -90.594 -1919-02-18
-2000  2.5831  2.6382  3.7307 -1965-03-09  0.0967  5.6570 -8.6130 -2000-09-13 -62.891 64.479 -90.594 -1919-02-18
-1900  2.2109  2.2804  3.5518 -1886-03-05  0.0804  4.8574 -7.4094 -1900-09-13 -53.837 55.792 -87.828 -1884-03-21
-1800  2.0928  2.1543  3.1690 -1705-03-28  0.0666  4.1512  6.3400 -1800-03-11 -50.945 52.712 -78.038 -1716-03-21
-1700  2.0192  2.0757  3.2011 -1683-03-12  0.0546  3.5380 -5.4200 -1700-09-15 -49.172 50.804 -79.005 -1681-03-22
-1600  1.7364  1.7849  2.5798 -1600-04-01  0.0452  3.0007 -4.6166 -1600-09-14 -42.281 43.693 -63.359 -1555-03-21
-1500  1.8897  1.9250  2.7462 -1422-03-20  0.0363  2.5344 -3.8966 -1500-09-13 -46.028 47.083 -68.091 -1422-03-21
-1400  1.6653  1.7044  2.5977 -1390-03-16  0.0295  2.1321  3.2893 -1400-03-12 -40.542 41.677 -63.598 -1398-03-22
-1300  1.6773  1.7162  2.4512 -1236-04-03  0.0236  1.7829  2.7562 -1300-03-12 -40.840 41.964 -59.069 -1246-03-22
-1200  1.5711  1.6197  2.4349 -1197-03-11  0.0185  1.4865  2.2974 -1200-03-11 -38.246 39.621 -59.810 -1187-03-21
-1100  1.4219  1.4763  2.2534 -1032-03-31  0.0147  1.2303 -1.9178 -1100-09-14 -34.625 36.151 -53.956 -1035-03-21
-1000  1.3891  1.4486  2.2319  -980-03-27  0.0111  1.0156 -1.5811 -1000-09-13 -33.828 35.493 -54.122  -980-04-21
 -900  1.1844  1.2500  2.0036  -886-03-26  0.0088  0.8334  1.3031  -900-03-12 -28.844 30.651 -49.101  -886-04-22
 -800  1.2284  1.2851  1.9427  -768-03-23  0.0064  0.6801 -1.0632  -799-09-14 -29.910 31.504 -48.687  -757-04-21
 -700  1.0713  1.1270  1.8921  -696-04-07  0.0049  0.5536  0.8716  -698-03-09 -26.079 27.628 -44.940  -697-03-22
 -600  1.0536  1.0999  1.6577  -511-04-03  0.0037  0.4464 -0.7029  -598-09-15 -25.658 26.958 -41.337  -514-04-21
 -500  1.0034  1.0488  1.6261  -475-03-29  0.0025  0.3603 -0.5691  -500-09-12 -24.428 25.699 -39.548  -491-04-22
 -400  0.8432  0.8953  1.4461  -396-03-24  0.0019  0.2891  0.4631  -399-03-05 -20.540 21.964 -35.634  -396-04-21
 -300  0.8195  0.8762  1.4095  -254-04-14  0.0010  0.2320 -0.3675  -298-09-07 -19.946 21.494 -35.354  -271-04-21
 -200  0.6658  0.7401  1.3165  -175-04-10  0.0007  0.1867 -0.2956  -200-09-14 -16.218 18.184 -31.740  -192-03-21
 -100  0.5954  0.6799  1.1874  -081-04-09  0.0003  0.1500  0.2383  -100-03-02 -14.489 16.713 -29.394  -032-04-21
    0  0.5012  0.6018  1.1246  0012-04-14 -0.0000  0.1224 -0.1940  0002-09-10 -12.213 14.811 -27.495  0003-05-22
  100  0.4209  0.5301  0.9936  0100-05-01 -0.0000  0.1001 -0.1581  0102-09-06 -10.241 13.059 -24.546  0108-06-22
  200  0.3972  0.5036  0.9776  0204-06-12 -0.0003  0.0831 -0.1298  0212-08-29 -9.679 12.403 -23.918  0214-06-23
  300  0.3618  0.4631  0.9002  0311-07-01 -0.0002  0.0703  0.1107  0312-02-28 -8.801 11.407 -21.712  0347-06-23
  400  0.4024  0.4877  0.9196  0461-06-23 -0.0003  0.0600  0.0936  0400-02-25 -9.803 11.999 -23.168  0461-06-22
  500  0.3993  0.4812  0.8922  0554-06-30 -0.0002  0.0534  0.0827  0502-02-24 -9.720 11.844 -21.826  0590-06-22
  600  0.4102  0.4902  0.9114  0683-07-01 -0.0002  0.0477  0.0735  0604-02-23 -9.994 12.066 -22.027  0676-06-22
  700  0.4117  0.4929  0.9217  0722-07-04 -0.0004  0.0439  0.0679  0704-02-22 -10.023 12.134 -22.858  0700-06-22
  800  0.3886  0.4749  0.9079  0833-06-23 -0.0002  0.0407 -0.0612  0803-09-06 -9.463 11.689 -22.491  0833-06-22
  900  0.3772  0.4663  0.9025  0926-07-01 -0.0005  0.0383 -0.0591  0901-09-02 -9.185 11.478 -22.061  0947-06-22
 1000  0.3543  0.4468  0.8958  1001-06-27 -0.0002  0.0364 -0.0551  1019-09-02 -8.625 10.999 -21.526  1001-07-24
 1100  0.3332  0.4273  0.8717  1129-07-07 -0.0003  0.0346  0.0521  1114-03-04 -8.115 10.523 -20.822  1111-07-24
 1200  0.3088  0.4035  0.8469  1204-07-03 -0.0003  0.0332 -0.0500  1205-08-30 -7.515  9.942 -20.286  1240-07-22
 1300  0.2781  0.3761  0.7990  1355-07-15 -0.0001  0.0321  0.0484  1309-03-14 -6.776  9.264 -19.140  1319-06-22
 1400  0.2344  0.3422  0.7610  1430-07-11 -0.0002  0.0315 -0.0469  1403-09-13 -5.702  8.427 -17.799  1483-07-23
 1500  0.1827  0.3083  0.7223  1501-07-08 -0.0000  0.0306  0.0463  1528-03-11 -4.457  7.577 -16.356  1502-07-24
 1600  0.1275  0.2789  0.6599  1612-07-25 -0.0002  0.0298 -0.0449  1608-09-18 -3.097  6.860 -15.995  1616-07-22
 1700  0.0747  0.2586  0.6050  1727-07-15 -0.0001  0.0290  0.0433  1796-03-21 -1.826  6.333 -14.595  1726-07-23
 1800  0.0280  0.2496  0.5631  1802-07-12 -0.0002  0.0286 -0.0430  1824-09-25 -0.672  6.115 -13.305  1820-07-23
 1900 -0.0075  0.2481  0.5336  1930-07-22 -0.0002  0.0283 -0.0425  1903-10-03  0.175  6.016 12.362  1993-01-20
 2000 -0.0286  0.2489 -0.5429  2086-01-26  0.0000  0.0280 -0.0421  2050-10-07  0.703  6.051 12.158  2079-01-19
 2100 -0.0390  0.2498 -0.5540  2165-01-22 -0.0001  0.0278  0.0415  2162-03-30  0.941  6.040 12.754  2126-01-20
 2200 -0.0353  0.2476 -0.5577  2236-01-20  0.0002  0.0277 -0.0418  2255-10-11  0.865  6.029 12.948  2236-01-21
 2300 -0.0212  0.2459 -0.5443  2329-01-27  0.0001  0.0278  0.0426  2341-04-17  0.508  5.971 12.530  2365-01-20
 2400  0.0039  0.2447  0.5567  2470-07-25  0.0001  0.0280  0.0427  2490-04-22 -0.090  5.968 -12.983  2435-07-22
 2500  0.0406  0.2457  0.5910  2563-08-01  0.0002  0.0281 -0.0427  2572-10-28 -0.991  5.988 -14.179  2545-07-22
 2600  0.0806  0.2528  0.6173  2638-07-29 -0.0000  0.0285 -0.0445  2678-10-28 -1.959  6.193 -15.421  2674-07-22
 2700  0.1259  0.2661  0.6679  2788-07-21  0.0002  0.0292 -0.0443  2757-10-27 -3.067  6.538 -16.516  2788-07-21
 2800  0.1597  0.2808  0.6898  2881-07-28 -0.0000  0.0303 -0.0465  2888-11-06 -3.889  6.913 -16.151  2898-07-21
 2900  0.1856  0.2954  0.7072  2974-08-04  0.0003  0.0317  0.0489  2988-05-09 -4.520  7.271 -17.555  2917-07-22
 3000  0.1913  0.2949  0.5850  3000-07-12  0.0003  0.0325  0.0479  3000-05-09 -4.429  7.783 -13.687  3000-07-22
Seasons, all years  -17.150  25.722 -90.297 -1920-03-21
Other 8, all years  -17.119  25.466 -90.594 -1919-02-18
```

</details>

<details>
<summary>H128</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0048  0.2692 -0.6333 -1771-10-14  0.0000  0.0159 -0.0633  2444-02-10  0.117  6.551 14.210 -1807-09-22
-2000 -0.0073  0.2900 -0.6231 -1918-10-02 -0.0000  0.0161  0.0557 -1959-04-11  0.187  7.065 13.693 -1940-09-22
-1900 -0.0074  0.2936 -0.6132 -1807-09-22  0.0001  0.0163 -0.0563 -1880-11-30  0.173  7.135 14.210 -1807-09-22
-1800 -0.0050  0.2908 -0.6333 -1771-10-14 -0.0001  0.0161  0.0578 -1798-09-09  0.131  7.089 -13.700 -1775-03-22
-1700 -0.0097  0.2884 -0.6269 -1657-10-13  0.0000  0.0162  0.0533 -1643-09-23  0.226  7.003 13.666 -1674-09-23
-1600 -0.0092  0.2880 -0.6168 -1507-10-05 -0.0000  0.0163  0.0580 -1507-08-24  0.230  7.021 13.853 -1510-11-20
-1500 -0.0077  0.2872 -0.6118 -1432-10-01  0.0000  0.0161 -0.0548 -1437-12-27  0.177  6.974 12.989 -1435-09-22
-1400 -0.0031  0.2948 -0.6187 -1360-11-13  0.0000  0.0163  0.0604 -1352-09-08  0.084  7.187 13.208 -1381-11-21
-1300 -0.0050  0.2870 -0.6197 -1232-09-29 -0.0000  0.0161 -0.0586 -1202-12-25  0.120  6.979 -13.091 -1258-04-22
-1200 -0.0131  0.2899 -0.6096 -1153-09-25 -0.0000  0.0162  0.0574 -1117-09-19  0.326  7.057 -13.908 -1129-04-21
-1100 -0.0105  0.2918 -0.6079 -1081-10-11  0.0000  0.0161  0.0624 -1085-09-10  0.251  7.092 -13.776 -1015-04-21
-1000 -0.0036  0.2790 -0.5517  -931-10-03 -0.0001  0.0161 -0.0537  -903-12-18  0.087  6.798 -12.935  -989-06-24
 -900  0.0006  0.2838 -0.6076  -842-12-05  0.0000  0.0161  0.0596  -882-09-18 -0.019  6.905 12.991  -895-11-22
 -800 -0.0106  0.2861 -0.6057  -727-09-29 -0.0000  0.0159 -0.0532  -707-01-13  0.259  6.962 13.470  -727-12-20
 -700 -0.0137  0.2823 -0.6309  -695-12-16  0.0000  0.0162  0.0536  -647-09-15  0.338  6.862 13.772  -613-12-21
 -600 -0.0055  0.2856 -0.6285  -506-11-14  0.0000  0.0160 -0.0536  -585-11-17  0.131  6.937 -13.476  -507-06-23
 -500 -0.0016  0.2846 -0.5883  -435-12-08 -0.0000  0.0162 -0.0542  -472-01-13  0.043  6.937 13.056  -413-11-22
 -400 -0.0041  0.2809 -0.5741  -377-11-14  0.0000  0.0161  0.0547  -356-09-27  0.094  6.828 -12.674  -346-05-22
 -300 -0.0153  0.2846 -0.6118  -241-09-30  0.0000  0.0160 -0.0610  -237-01-23  0.380  6.936 13.344  -245-12-21
 -200 -0.0068  0.2822 -0.5725  -191-11-28 -0.0000  0.0161  0.0574  -153-10-06  0.161  6.853 13.080  -127-12-21
 -100 -0.0030  0.2741 -0.5821  -095-12-15  0.0001  0.0159 -0.0533  -082-02-07  0.078  6.681 -13.178  -021-06-23
    0 -0.0010  0.2698  0.5756  0015-07-14 -0.0000  0.0161 -0.0587  0014-01-10  0.015  6.553 -12.660  0089-06-22
  100 -0.0062  0.2747 -0.5590  0110-12-30 -0.0000  0.0159  0.0525  0114-10-07  0.159  6.700 13.002  0127-12-21
  200 -0.0107  0.2731 -0.6156  0277-12-15 -0.0000  0.0160 -0.0533  0249-01-21  0.256  6.634 12.781  0256-12-21
  300 -0.0046  0.2734 -0.5803  0306-01-12  0.0000  0.0160 -0.0567  0393-10-28  0.122  6.665 -13.121  0347-06-23
  400 -0.0065  0.2791 -0.5831  0459-12-29  0.0000  0.0159  0.0527  0439-11-29  0.153  6.775 -14.083  0461-06-22
  500 -0.0026  0.2699 -0.5649  0552-12-08 -0.0000  0.0161 -0.0578  0540-01-07  0.066  6.572 -12.661  0598-06-22
  600 -0.0059  0.2714 -0.5881  0632-01-02 -0.0000  0.0159 -0.0568  0679-02-15  0.138  6.605 13.335  0637-12-21
  700 -0.0035  0.2707 -0.5795  0741-11-07  0.0000  0.0159 -0.0614  0743-01-15  0.089  6.603 12.945  0742-12-22
  800 -0.0043  0.2606 -0.5839  0813-12-19 -0.0000  0.0160 -0.0567  0807-01-09  0.105  6.337 -13.092  0814-06-22
  900 -0.0074  0.2618  0.5629  0961-07-03  0.0000  0.0158 -0.0573  0978-01-12  0.180  6.366 12.561  0985-12-21
 1000 -0.0038  0.2609 -0.5768  1020-12-25  0.0000  0.0159 -0.0631  1010-01-16  0.095  6.347 13.102  1025-01-20
 1100 -0.0035  0.2604 -0.5718  1132-01-13 -0.0000  0.0158 -0.0541  1107-06-21  0.083  6.334 -13.068  1130-07-24
 1200 -0.0000  0.2612 -0.5872  1262-01-02  0.0000  0.0159 -0.0545  1245-01-13  0.006  6.368 -13.431  1244-07-22
 1300 -0.0048  0.2641 -0.6089  1321-12-29  0.0000  0.0158 -0.0521  1396-12-18  0.113  6.419 13.043  1326-01-20
 1400 -0.0063  0.2583 -0.5683  1452-01-17 -0.0000  0.0158  0.0524  1483-05-21  0.157  6.288 -12.752  1429-06-22
 1500 -0.0023  0.2567 -0.5816  1560-12-29  0.0000  0.0159 -0.0549  1536-01-28  0.046  6.229 13.685  1511-01-21
 1600 -0.0011  0.2579  0.5752  1687-07-21 -0.0000  0.0157  0.0545  1671-11-11  0.035  6.289 -12.938  1640-07-22
 1700  0.0002  0.2503 -0.5763  1736-01-09  0.0000  0.0158 -0.0554  1739-02-03 -0.013  6.089 -12.942  1726-07-23
 1800 -0.0095  0.2462 -0.5685  1808-01-25 -0.0000  0.0157 -0.0574  1894-02-17  0.242  6.013 -12.665  1855-07-23
 1900 -0.0014  0.2523 -0.5847  1958-01-17  0.0000  0.0157 -0.0592  1926-02-08  0.028  6.121 13.588  1993-01-20
 2000 -0.0014  0.2457 -0.5578  2061-01-08  0.0000  0.0158  0.0562  2002-10-26  0.041  5.989 -13.096  2079-07-22
 2100  0.0026  0.2495  0.5854  2138-07-18  0.0000  0.0157 -0.0591  2129-02-15 -0.072  6.055 -13.326  2192-07-21
 2200 -0.0037  0.2522 -0.5704  2275-01-22 -0.0000  0.0158  0.0547  2237-11-06  0.094  6.158 -13.406  2208-07-22
 2300 -0.0034  0.2413  0.5802  2323-07-15  0.0000  0.0157  0.0589  2325-10-16  0.075  5.867 13.555  2365-01-20
 2400 -0.0021  0.2450 -0.5784  2479-01-19  0.0000  0.0157 -0.0633  2444-02-10  0.057  5.972 13.187  2479-01-20
 2500 -0.0008  0.2428 -0.5618  2533-01-23 -0.0000  0.0156  0.0561  2528-10-23  0.017  5.892 -13.204  2560-07-21
 2600  0.0010  0.2391  0.5671  2634-07-29  0.0000  0.0157 -0.0559  2687-02-02 -0.022  5.825 -13.410  2674-07-22
 2700 -0.0011  0.2388 -0.5616  2740-01-30 -0.0000  0.0156 -0.0546  2783-01-20  0.026  5.815 -12.786  2788-07-21
 2800 -0.0009  0.2402  0.5755  2823-07-25  0.0000  0.0156 -0.0545  2834-02-21  0.022  5.854 12.886  2851-01-20
 2900 -0.0023  0.2386 -0.5891  2904-02-03  0.0000  0.0156 -0.0562  2986-01-26  0.056  5.809 -13.498  2917-07-22
 3000  0.0126  0.2209  0.4261  3000-07-12 -0.0005  0.0141 -0.0332  3000-08-14  0.002  6.064 -9.373  3000-07-22
Seasons, all years    0.099   6.876  14.210 -1807-09-22
Other 8, all years    0.125   6.382 -13.908 -1129-04-21
```

</details>

<details>
<summary>G128</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0011  0.0840 -0.4146  -241-09-30  0.0000  0.0159 -0.0627  2444-02-10  0.028  2.044 -8.312  2488-03-19
-2000 -0.0037  0.0851  0.3072 -1979-02-25 -0.0000  0.0161  0.0558 -1959-04-11  0.098  2.081  6.223 -1940-09-22
-1900 -0.0038  0.0845 -0.3239 -1878-08-29  0.0001  0.0163 -0.0559 -1880-11-30  0.085  2.061  6.985 -1807-09-22
-1800 -0.0013  0.0841  0.3753 -1776-03-03 -0.0001  0.0161  0.0575 -1798-09-09  0.043  2.029 -6.691 -1775-03-22
-1700 -0.0060  0.0846  0.3285 -1625-03-15  0.0000  0.0162  0.0528 -1643-09-23  0.138  2.047  7.004 -1693-08-25
-1600 -0.0056  0.0838  0.3025 -1590-03-17 -0.0000  0.0163  0.0588 -1507-08-24  0.141  2.057  6.850 -1560-08-23
-1500 -0.0040  0.0850 -0.2985 -1432-10-01  0.0000  0.0161 -0.0542 -1437-12-27  0.087  2.084 -6.763 -1441-02-19
-1400  0.0005  0.0856 -0.3245 -1392-08-29  0.0000  0.0163  0.0610 -1352-09-08 -0.005  2.085  6.336 -1302-09-23
-1300 -0.0014  0.0841  0.3560 -1236-03-07 -0.0000  0.0161 -0.0582 -1202-12-25  0.032  2.027  7.270 -1207-08-24
-1200 -0.0095  0.0855 -0.3719 -1135-09-08 -0.0000  0.0163  0.0566 -1117-09-19  0.238  2.063 -7.618 -1183-03-21
-1100 -0.0068  0.0859  0.3285 -1015-03-24  0.0000  0.0161  0.0618 -1085-09-10  0.162  2.093  7.402 -1063-09-23
-1000 -0.0000  0.0827 -0.3226  -949-09-23 -0.0001  0.0161 -0.0530  -903-12-18 -0.002  2.039 -7.016  -971-02-18
 -900  0.0043  0.0839  0.3392  -882-03-25  0.0000  0.0162  0.0589  -882-09-18 -0.108  2.051  6.656  -881-05-24
 -800 -0.0070  0.0847 -0.3738  -799-09-15 -0.0000  0.0159 -0.0538  -707-01-13  0.171  2.053 -6.969  -732-02-18
 -700 -0.0101  0.0841  0.3277  -679-03-04  0.0000  0.0162  0.0533  -647-09-15  0.251  2.027 -6.559  -678-03-21
 -600 -0.0019  0.0856  0.3367  -529-03-24  0.0000  0.0160 -0.0532  -541-07-05  0.043  2.073  6.558  -585-09-24
 -500  0.0020  0.0846  0.3432  -457-03-12 -0.0000  0.0162 -0.0550  -472-01-13 -0.046  2.087  6.930  -471-09-23
 -400 -0.0005  0.0836 -0.3342  -391-09-09  0.0000  0.0161  0.0554  -356-09-27  0.005  2.049 -6.596  -360-02-18
 -300 -0.0117  0.0878 -0.4146  -241-09-30  0.0000  0.0160 -0.0602  -237-01-23  0.291  2.133  7.522  -209-09-23
 -200 -0.0032  0.0848 -0.3368  -188-09-15 -0.0000  0.0161  0.0580  -153-10-06  0.072  2.033 -7.845  -192-03-21
 -100  0.0007  0.0840 -0.3344  -091-09-23  0.0001  0.0159 -0.0526  -082-02-07 -0.010  2.035  7.278  -091-09-24
    0  0.0026  0.0836  0.3721  0029-03-10 -0.0000  0.0161 -0.0594  0014-01-10 -0.073  2.051 -7.873  0047-03-21
  100 -0.0026  0.0833 -0.3516  0112-09-28 -0.0000  0.0159  0.0520  0114-10-07  0.071  2.039  7.350  0148-09-23
  200 -0.0071  0.0844 -0.3582  0245-09-29 -0.0000  0.0160 -0.0534  0299-11-21  0.166  2.057 -7.216  0286-03-21
  300 -0.0010  0.0837  0.3506  0348-03-25  0.0000  0.0160 -0.0562  0393-10-28  0.033  2.021  7.582  0387-09-24
  400 -0.0029  0.0854  0.3219  0419-03-22  0.0000  0.0159  0.0525  0439-11-29  0.065  2.060  7.740  0406-09-23
  500  0.0010  0.0838  0.3292  0515-03-11 -0.0000  0.0161 -0.0582  0540-01-07 -0.022  2.037  7.496  0520-09-23
  600 -0.0022  0.0844 -0.3624  0688-09-26 -0.0000  0.0159 -0.0575  0679-02-15  0.050  2.083  7.812  0634-09-23
  700  0.0001  0.0866 -0.3924  0741-10-10  0.0000  0.0159 -0.0616  0743-01-15  0.000  2.126  7.857  0759-09-24
  800 -0.0007  0.0826 -0.3507  0838-09-19 -0.0000  0.0160 -0.0560  0807-01-09  0.016  1.982  7.488  0873-09-22
  900 -0.0038  0.0844 -0.3332  0971-09-19  0.0000  0.0158 -0.0579  0978-01-12  0.092  2.048 -8.099  0905-03-20
 1000 -0.0002  0.0829 -0.3442  1006-09-23  0.0000  0.0159 -0.0623  1010-01-17  0.007  2.023  7.847  1006-09-24
 1100  0.0002  0.0822  0.3149  1179-03-25 -0.0000  0.0158 -0.0545  1107-06-21 -0.004  2.021 -7.213  1144-03-20
 1200  0.0036  0.0846  0.3383  1294-03-14  0.0000  0.0159 -0.0539  1245-01-13 -0.083  2.064 -7.785  1258-03-20
 1300 -0.0012  0.0827  0.3192  1391-03-21  0.0000  0.0158 -0.0523  1396-12-18  0.024  2.004 -7.742  1391-03-20
 1400 -0.0027  0.0828 -0.3430  1431-10-07 -0.0000  0.0158  0.0525  1483-05-21  0.068  2.003  6.056  1488-09-22
 1500  0.0014  0.0853 -0.3466  1546-09-27  0.0000  0.0159 -0.0555  1536-01-28 -0.043  2.071  7.795  1546-10-24
 1600  0.0025  0.0830  0.3300  1666-03-14 -0.0000  0.0157  0.0553  1671-11-11 -0.053  2.022 -7.013  1630-03-20
 1700  0.0039  0.0840 -0.3839  1732-10-10  0.0000  0.0159 -0.0557  1739-02-03 -0.100  2.067 -7.737  1763-03-20
 1800 -0.0059  0.0843 -0.3559  1882-10-03 -0.0000  0.0157 -0.0575  1894-02-17  0.153  2.058  7.787  1864-09-22
 1900  0.0022  0.0827 -0.3445  1917-10-07  0.0000  0.0157 -0.0599  1926-02-08 -0.061  1.995  6.469  1918-10-24
 2000  0.0023  0.0820  0.3419  2056-03-25  0.0000  0.0158  0.0569  2002-10-26 -0.048  1.985 -7.990  2002-03-20
 2100  0.0062  0.0832  0.3258  2135-03-22  0.0000  0.0157 -0.0596  2129-02-15 -0.160  2.017 -7.353  2135-03-21
 2200 -0.0001  0.0828 -0.3396  2271-09-26 -0.0000  0.0158 -0.0551  2209-01-29  0.006  2.049  7.275  2271-10-23
 2300  0.0003  0.0836  0.3212  2374-03-22  0.0000  0.0157  0.0597  2325-10-16 -0.013  2.043  7.167  2342-09-23
 2400  0.0015  0.0835  0.3478  2488-03-20  0.0000  0.0157 -0.0627  2444-02-10 -0.032  2.028 -8.312  2488-03-19
 2500  0.0028  0.0827  0.3420  2559-03-18 -0.0000  0.0156  0.0569  2528-10-23 -0.072  1.983  6.693  2589-09-22
 2600  0.0047  0.0827 -0.3041  2678-09-29  0.0000  0.0157 -0.0564  2687-02-02 -0.111  2.018 -5.782  2621-03-20
 2700  0.0025  0.0819  0.3714  2710-03-30 -0.0000  0.0156 -0.0551  2783-01-20 -0.062  2.011 -6.878  2746-04-20
 2800  0.0027  0.0827  0.3566  2896-03-14  0.0000  0.0156 -0.0540  2802-03-17 -0.066  2.033 -7.674  2860-03-19
 2900  0.0014  0.0826 -0.3350  2979-10-03  0.0000  0.0157 -0.0564  2986-01-26 -0.032  2.002  6.636  2961-09-22
 3000  0.0161  0.0698 -0.1966  3000-09-26 -0.0006  0.0141 -0.0339  3000-08-14 -0.206  1.749  3.083  3000-09-22
Seasons, all years    0.010   2.208  -8.312  2488-03-19
Other 8, all years    0.037   1.958   7.795  1546-10-24
```

</details>

<details>
<summary>E96</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0011  0.0932 -0.4899  -241-09-29 -0.0000  0.0177  0.0660  -324-09-07  0.028  2.268  9.457  1621-09-22
-2000 -0.0058  0.0958 -0.4381 -1918-09-05 -0.0001  0.0177  0.0558 -1945-08-05  0.149  2.343  7.545 -1917-09-22
-1900 -0.0025  0.0923 -0.3367 -1830-08-24  0.0001  0.0178  0.0616 -1830-09-05  0.055  2.253  8.121 -1830-08-24
-1800  0.0004  0.0913  0.3311 -1736-02-26 -0.0001  0.0177  0.0592 -1702-08-07 -0.000  2.205 -7.107 -1704-02-19
-1700 -0.0050  0.0941 -0.3542 -1668-12-31 -0.0000  0.0178 -0.0565 -1680-12-30  0.113  2.274  7.285 -1678-09-23
-1600 -0.0064  0.0965 -0.3727 -1548-01-12  0.0001  0.0179  0.0633 -1531-08-25  0.160  2.359  7.262 -1560-08-23
-1500 -0.0061  0.0984 -0.4350 -1488-10-06 -0.0000  0.0178  0.0562 -1475-08-11  0.137  2.417  8.776 -1490-12-21
-1400 -0.0029  0.0953  0.3446 -1344-07-13 -0.0000  0.0180  0.0626 -1384-09-19  0.079  2.316 -7.569 -1326-07-25
-1300  0.0011  0.0925 -0.3554 -1231-12-12  0.0000  0.0176 -0.0648 -1233-01-14 -0.026  2.236  7.185 -1252-12-20
-1200 -0.0022  0.0955 -0.4151 -1153-09-25 -0.0001  0.0180  0.0615 -1125-09-18  0.061  2.315  8.882 -1153-09-23
-1100 -0.0057  0.0983 -0.3778 -1095-09-02  0.0001  0.0178  0.0617 -1029-08-27  0.134  2.381  8.432 -1059-09-23
-1000 -0.0052  0.0923 -0.3745  -914-09-25 -0.0000  0.0178 -0.0591  -934-01-01  0.123  2.274  7.987  -914-09-23
 -900 -0.0013  0.0915  0.3419  -882-03-25 -0.0000  0.0179  0.0602  -826-09-09  0.028  2.229  7.723  -820-09-23
 -800 -0.0080  0.0922 -0.4122  -727-09-29  0.0000  0.0176 -0.0593  -731-01-14  0.196  2.234 -7.257  -711-07-23
 -700 -0.0069  0.0914 -0.3569  -654-01-05  0.0000  0.0178  0.0624  -623-09-21  0.172  2.212  6.698  -675-09-23
 -600  0.0048  0.0946  0.3578  -525-02-25 -0.0000  0.0179 -0.0572  -528-01-28 -0.120  2.292  7.617  -557-09-24
 -500  0.0055  0.0926 -0.3589  -412-09-17  0.0000  0.0179 -0.0553  -472-01-15 -0.131  2.273 -7.211  -431-03-21
 -400 -0.0045  0.0904 -0.3773  -391-09-09 -0.0000  0.0177  0.0660  -324-09-07  0.103  2.209  7.520  -395-05-22
 -300 -0.0187  0.0946 -0.4899  -241-09-29  0.0000  0.0178 -0.0599  -229-01-13  0.462  2.301  8.382  -209-09-23
 -200 -0.0074  0.0951  0.3443  -160-03-15 -0.0000  0.0178 -0.0588  -173-01-05  0.173  2.293 -8.436  -192-03-21
 -100  0.0023  0.0959  0.3700  -047-02-25  0.0000  0.0176  0.0632  -065-09-09 -0.050  2.330  7.897  -056-09-23
    0  0.0085  0.0920  0.3540  0064-03-13 -0.0000  0.0179 -0.0626  0014-01-13 -0.216  2.246 -8.437  0051-03-21
  100  0.0039  0.0918  0.3521  0123-03-09 -0.0000  0.0176  0.0588  0122-09-20 -0.086  2.245 -6.667  0147-07-24
  200 -0.0054  0.0952 -0.3537  0255-10-10 -0.0001  0.0176  0.0583  0234-08-30  0.125  2.317 -8.359  0294-03-20
  300 -0.0074  0.0958 -0.4293  0373-09-12  0.0001  0.0179  0.0611  0325-10-05  0.190  2.330 -7.755  0361-10-23
  400 -0.0121  0.0955 -0.3611  0459-12-29 -0.0000  0.0176  0.0568  0437-09-10  0.290  2.305 -7.843  0419-03-21
  500 -0.0028  0.0916 -0.3483  0520-09-22 -0.0000  0.0177  0.0580  0528-10-18  0.071  2.209  8.231  0520-09-23
  600  0.0032  0.0933  0.3604  0648-07-25  0.0000  0.0178  0.0584  0624-09-19 -0.082  2.307 -8.625  0648-07-23
  700  0.0103  0.0977  0.3584  0723-03-08 -0.0000  0.0177 -0.0555  0719-01-28 -0.248  2.398  7.797  0763-09-24
  800  0.0049  0.0934  0.3903  0884-03-28 -0.0000  0.0177  0.0584  0827-10-03 -0.119  2.244  7.293  0892-09-22
  900 -0.0062  0.0951 -0.3401  0924-05-31  0.0000  0.0176 -0.0572  0946-02-01  0.151  2.311 -7.595  0901-03-21
 1000 -0.0112  0.0908 -0.3437  1028-10-03 -0.0000  0.0176  0.0574  1086-10-07  0.276  2.208  7.165  1006-09-24
 1100 -0.0088  0.0880 -0.3204  1120-09-22  0.0000  0.0175  0.0583  1182-09-09  0.213  2.161  7.373  1135-09-24
 1200  0.0075  0.0931  0.3576  1201-03-07 -0.0000  0.0177 -0.0539  1205-01-30 -0.178  2.274 -7.777  1273-03-20
 1300  0.0104  0.0933  0.3614  1391-03-21  0.0000  0.0176  0.0568  1385-09-24 -0.259  2.257 -8.769  1391-03-20
 1400  0.0039  0.0900 -0.3555  1431-10-07  0.0000  0.0176  0.0543  1481-08-28 -0.092  2.187 -7.794  1497-11-21
 1500 -0.0009  0.0917 -0.3599  1542-09-27 -0.0000  0.0177 -0.0624  1595-02-28  0.012  2.226 -7.401  1516-03-21
 1600 -0.0058  0.0911 -0.3890  1621-09-22  0.0000  0.0174 -0.0645  1651-02-14  0.150  2.220  9.457  1621-09-22
 1700 -0.0037  0.0950 -0.3695  1732-10-10  0.0000  0.0176 -0.0631  1798-03-12  0.083  2.333  7.511  1785-10-22
 1800 -0.0046  0.0942 -0.3756  1860-08-26 -0.0001  0.0176 -0.0610  1894-02-16  0.122  2.292 -8.502  1873-03-20
 1900  0.0121  0.0919  0.3423  1985-03-29  0.0001  0.0174 -0.0582  1950-02-04 -0.301  2.228 -6.929  1998-11-22
 2000  0.0075  0.0918  0.4118  2056-03-25 -0.0000  0.0175 -0.0614  2097-02-28 -0.176  2.223 -8.035  2096-03-19
 2100  0.0021  0.0958  0.3660  2156-03-14  0.0000  0.0176 -0.0656  2153-02-16 -0.060  2.328  7.873  2190-06-20
 2200 -0.0066  0.0945  0.3414  2209-03-01  0.0000  0.0176 -0.0605  2209-02-01  0.167  2.335  7.168  2271-10-23
 2300 -0.0002  0.0945 -0.3921  2347-09-14 -0.0000  0.0176 -0.0610  2356-02-29 -0.001  2.286  8.055  2346-09-23
 2400  0.0040  0.0921 -0.3400  2439-09-29  0.0000  0.0176 -0.0651  2452-02-05 -0.091  2.244 -7.647  2484-11-21
 2500  0.0059  0.0902 -0.3591  2550-09-19 -0.0000  0.0174 -0.0589  2599-03-02 -0.148  2.183  6.473  2585-09-22
 2600  0.0041  0.0906 -0.3550  2622-10-04 -0.0000  0.0174 -0.0619  2655-02-17 -0.098  2.202 -6.671  2652-04-19
 2700 -0.0009  0.0896  0.3669  2747-11-24  0.0001  0.0176 -0.0636  2711-02-03  0.021  2.190 -8.516  2747-11-23
 2800  0.0023  0.0897 -0.3370  2808-05-07 -0.0000  0.0173 -0.0624  2802-03-15 -0.057  2.201  7.754  2878-10-22
 2900  0.0036  0.0883 -0.3185  2979-10-03  0.0000  0.0174 -0.0571  2954-02-03 -0.088  2.141 -6.971  2913-07-22
 3000  0.0051  0.0733 -0.2068  3000-09-26  0.0007  0.0176 -0.0286  3000-05-24  0.039  2.396  3.936  3000-10-23
Seasons, all years    0.010   2.418   9.457  1621-09-22
Other 8, all years    0.037   2.189  -8.625  0648-07-23
```

</details>

<details>
<summary>E128</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0011  0.0808 -0.3599  -241-09-29 -0.0000  0.0059  0.0282 -1531-08-27  0.028  1.967  7.703  -209-09-23
-2000 -0.0041  0.0822 -0.2800 -1918-09-04 -0.0000  0.0060 -0.0224 -1929-06-21  0.107  2.015  5.888 -1957-12-20
-1900 -0.0035  0.0817  0.3074 -1847-03-07  0.0000  0.0059  0.0245 -1830-09-06  0.078  1.987  6.127 -1807-09-22
-1800 -0.0013  0.0810  0.3047 -1736-02-26 -0.0000  0.0059  0.0258 -1790-08-30  0.042  1.954 -5.671 -1794-03-22
-1700 -0.0058  0.0814  0.2828 -1665-03-22  0.0000  0.0059  0.0218 -1619-09-19  0.133  1.966 -6.850 -1665-03-22
-1600 -0.0056  0.0812 -0.2871 -1510-09-26  0.0000  0.0060  0.0282 -1531-08-27  0.141  1.996  6.006 -1527-04-21
-1500 -0.0040  0.0816 -0.3126 -1432-09-04 -0.0000  0.0058  0.0220 -1468-02-25  0.086  1.997 -6.067 -1422-03-21
-1400  0.0009  0.0824  0.2929 -1382-03-15  0.0000  0.0059  0.0255 -1312-09-07 -0.014  2.013  5.985 -1342-12-20
-1300 -0.0017  0.0809 -0.2933 -1232-09-29 -0.0000  0.0058  0.0238 -1288-08-30  0.041  1.954  6.317 -1207-08-24
-1200 -0.0093  0.0824 -0.3303 -1153-09-25  0.0000  0.0059  0.0241 -1109-09-19  0.234  1.991  6.828 -1153-09-23
-1100 -0.0072  0.0826 -0.3189 -1024-09-25  0.0000  0.0059  0.0260 -1061-09-04  0.172  2.008 -6.678 -1050-03-21
-1000 -0.0001  0.0795 -0.2956  -967-09-12 -0.0000  0.0059  0.0235  -906-09-30 -0.000  1.961 -6.508  -921-03-21
 -900  0.0039  0.0803  0.2899  -883-03-07  0.0000  0.0059  0.0233  -898-09-26 -0.097  1.967 -6.202  -807-03-21
 -800 -0.0066  0.0810 -0.3212  -727-09-29  0.0000  0.0057 -0.0210  -778-07-18  0.161  1.962  6.195  -706-09-22
 -700 -0.0103  0.0809 -0.2880  -635-09-18 -0.0000  0.0060  0.0235  -607-09-17  0.255  1.951  6.059  -621-12-21
 -600 -0.0016  0.0818 -0.3118  -538-09-26  0.0000  0.0058  0.0267  -575-09-10  0.037  1.979 -6.982  -568-03-21
 -500  0.0022  0.0811 -0.3048  -431-09-16 -0.0000  0.0059  0.0270  -487-08-16 -0.050  2.002 -6.586  -435-03-21
 -400 -0.0002  0.0806 -0.3296  -352-09-11  0.0000  0.0059  0.0259  -316-09-04 -0.003  1.975  6.305  -395-05-22
 -300 -0.0117  0.0839 -0.3599  -241-09-29  0.0000  0.0058 -0.0245  -237-01-14  0.292  2.043  7.703  -209-09-23
 -200 -0.0033  0.0818  0.2955  -192-03-21 -0.0000  0.0059  0.0235  -129-09-26  0.073  1.962 -7.331  -192-03-21
 -100  0.0008  0.0807 -0.2982  -091-09-23  0.0000  0.0059  0.0232  -041-09-02 -0.012  1.953  6.481  -091-09-24
    0  0.0021  0.0804 -0.3233  0055-09-15 -0.0000  0.0059 -0.0267  0014-01-13 -0.061  1.972 -7.628  0047-03-21
  100 -0.0026  0.0798 -0.2995  0112-09-29 -0.0000  0.0058  0.0218  0162-09-12  0.072  1.957  6.289  0148-09-23
  200 -0.0074  0.0814 -0.3037  0220-10-07  0.0000  0.0060  0.0240  0277-10-19  0.173  1.986 -6.041  0290-03-21
  300 -0.0009  0.0804  0.3065  0361-11-20  0.0000  0.0059  0.0249  0365-09-25  0.030  1.943 -6.110  0361-10-23
  400 -0.0030  0.0817 -0.3078  0409-10-03  0.0000  0.0059 -0.0248  0492-01-21  0.069  1.970  6.489  0406-09-23
  500  0.0015  0.0808 -0.3077  0541-09-15 -0.0000  0.0059  0.0252  0576-10-04 -0.033  1.964 -6.493  0533-03-20
  600 -0.0021  0.0812 -0.3157  0630-09-23 -0.0000  0.0059  0.0248  0608-09-30  0.047  2.002  7.286  0630-09-23
  700  0.0003  0.0828 -0.3322  0741-10-10  0.0000  0.0059 -0.0239  0767-01-18 -0.005  2.031  7.023  0763-09-24
  800 -0.0008  0.0797 -0.3157  0895-10-02 -0.0000  0.0060 -0.0221  0898-02-13  0.018  1.913  6.513  0873-09-22
  900 -0.0036  0.0807 -0.2780  0971-09-19  0.0000  0.0059 -0.0224  0938-02-06  0.086  1.963 -6.612  0905-03-20
 1000 -0.0004  0.0799  0.2852  1055-03-15  0.0000  0.0058 -0.0209  1010-01-21  0.013  1.944  6.483  1025-09-23
 1100 -0.0000  0.0789  0.2941  1131-03-30 -0.0000  0.0059 -0.0221  1141-02-17 -0.001  1.940 -6.633  1144-03-20
 1200  0.0035  0.0814  0.3070  1294-03-14  0.0000  0.0058 -0.0226  1237-01-24 -0.081  1.987 -7.220  1258-03-20
 1300 -0.0014  0.0796  0.2879  1387-03-22  0.0000  0.0059 -0.0214  1352-02-27  0.029  1.925 -6.858  1387-03-20
 1400 -0.0027  0.0798 -0.3186  1467-09-30 -0.0000  0.0058 -0.0260  1440-02-07  0.069  1.942  6.364  1488-09-22
 1500  0.0013  0.0818 -0.3243  1542-09-27  0.0000  0.0058 -0.0235  1595-03-02 -0.041  1.987  7.295  1546-10-24
 1600  0.0029  0.0801 -0.3046  1621-09-22 -0.0000  0.0058 -0.0246  1683-02-05 -0.064  1.948  7.394  1621-09-22
 1700  0.0036  0.0811 -0.3172  1732-10-10  0.0000  0.0059 -0.0255  1715-02-01 -0.095  1.993 -6.465  1759-03-20
 1800 -0.0055  0.0809 -0.3048  1843-10-01  0.0000  0.0058 -0.0227  1894-02-18  0.144  1.978  6.957  1864-09-22
 1900  0.0023  0.0793 -0.3126  1917-10-07 -0.0000  0.0058 -0.0216  1927-08-05 -0.063  1.915  6.368  1993-09-23
 2000  0.0023  0.0793 -0.2816  2028-09-26  0.0000  0.0059  0.0236  2002-10-26 -0.050  1.922  6.174  2007-05-21
 2100  0.0058  0.0799  0.2814  2112-03-21 -0.0000  0.0058 -0.0226  2129-02-21 -0.150  1.933 -6.636  2112-03-20
 2200  0.0001  0.0798 -0.2833  2218-10-10 -0.0000  0.0059  0.0217  2253-10-25  0.004  1.969  6.183  2236-09-22
 2300  0.0001  0.0805 -0.2926  2347-10-11  0.0000  0.0058 -0.0226  2324-03-09 -0.009  1.972  6.319  2346-09-23
 2400  0.0015  0.0806 -0.2876  2475-09-23 -0.0000  0.0058 -0.0239  2412-02-12 -0.031  1.954  7.126  2475-09-22
 2500  0.0029  0.0796 -0.2966  2550-09-19 -0.0000  0.0058  0.0215  2583-04-14 -0.075  1.914  6.068  2585-09-22
 2600  0.0045  0.0801  0.3030  2635-04-02  0.0000  0.0059 -0.0244  2687-02-07 -0.106  1.958  6.353  2622-05-21
 2700  0.0025  0.0790  0.3194  2710-03-29 -0.0000  0.0058 -0.0240  2746-03-30 -0.062  1.938  6.577  2718-09-23
 2800  0.0026  0.0793  0.2947  2896-03-14  0.0000  0.0058 -0.0249  2866-02-24 -0.064  1.947  6.523  2847-09-22
 2900  0.0018  0.0797 -0.2796  2979-10-03 -0.0000  0.0060 -0.0226  2914-02-12 -0.043  1.931  6.047  2953-09-22
 3000  0.0029  0.0762 -0.2400  3000-09-25 -0.0002  0.0044 -0.0121  3000-05-23  0.086  2.093  4.144  3000-09-22
Seasons, all years    0.010   2.138   7.703  -209-09-23
Other 8, all years    0.037   1.875   7.295  1546-10-24
```

</details>

<details>
<summary>S96</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.1021 -0.6362  -241-09-30 -0.0000  0.0273  0.1089  -882-09-17  0.023  2.483 -10.586  1391-03-20
-2000 -0.0057  0.1051 -0.4485 -1918-09-05 -0.0001  0.0272 -0.0925 -1929-06-06  0.152  2.563 -8.200 -1998-03-22
-1900 -0.0019  0.1042 -0.4539 -1878-08-29  0.0001  0.0275 -0.0924 -1827-12-14  0.031  2.549  9.501 -1830-08-24
-1800  0.0013  0.1012 -0.4875 -1772-08-28 -0.0001  0.0274 -0.0957 -1782-06-28 -0.017  2.459 -9.170 -1704-02-19
-1700 -0.0042  0.1034  0.3945 -1626-03-24 -0.0000  0.0275 -0.0974 -1640-12-19  0.088  2.495  8.558 -1693-08-25
-1600 -0.0064  0.1064 -0.4723 -1595-08-22  0.0001  0.0275  0.0975 -1555-09-01  0.165  2.573  9.964 -1595-08-24
-1500 -0.0062  0.1057 -0.4428 -1489-08-22 -0.0000  0.0275 -0.0938 -1437-12-26  0.137  2.602 -8.897 -1475-06-24
-1400 -0.0021  0.1037 -0.4707 -1392-08-29 -0.0000  0.0276  0.0994 -1352-09-08  0.063  2.550 -8.729 -1326-07-25
-1300  0.0021  0.1027 -0.4427 -1213-10-01  0.0000  0.0272  0.0944 -1272-09-05 -0.056  2.492 -7.933 -1220-07-24
-1200 -0.0019  0.1045 -0.4951 -1153-08-29 -0.0001  0.0277 -0.0975 -1138-12-20  0.056  2.521  9.993 -1153-09-23
-1100 -0.0058  0.1070 -0.4129 -1083-09-04  0.0001  0.0274  0.1006 -1085-09-10  0.134  2.584 -9.285 -1085-02-19
-1000 -0.0049  0.1040 -0.4510  -914-09-25 -0.0000  0.0273 -0.0933  -935-12-28  0.122  2.542  9.537  -914-09-23
 -900 -0.0004  0.1014  0.4059  -884-07-31 -0.0001  0.0275  0.1089  -882-09-17  0.005  2.469  8.095  -816-09-23
 -800 -0.0073  0.1012 -0.5182  -727-09-29  0.0001  0.0274 -0.0932  -778-06-30  0.182  2.484 -9.468  -732-02-18
 -700 -0.0068  0.1016 -0.3737  -695-12-16  0.0000  0.0274  0.0900  -698-08-14  0.168  2.456  8.185  -671-09-23
 -600  0.0047  0.1023 -0.3863  -594-09-03 -0.0000  0.0275 -0.0922  -575-07-07 -0.117  2.450  8.496  -557-09-24
 -500  0.0059  0.1018 -0.4216  -436-09-25 -0.0000  0.0275 -0.1060  -472-01-13 -0.141  2.498  9.702  -436-09-23
 -400 -0.0037  0.0996  0.4314  -378-03-07 -0.0000  0.0272  0.0888  -324-09-02  0.086  2.457  9.540  -338-09-23
 -300 -0.0181  0.1032 -0.6362  -241-09-30  0.0000  0.0274 -0.0932  -205-01-14  0.448  2.514  9.205  -209-09-23
 -200 -0.0075  0.1048 -0.4473  -152-09-09  0.0000  0.0274  0.0918  -162-01-18  0.178  2.525 -10.433  -113-02-18
 -100  0.0022  0.1059 -0.4522  -055-09-16  0.0000  0.0272  0.0980  -067-12-09 -0.047  2.554  8.941  -056-09-23
    0  0.0091  0.1022 -0.4132  0034-09-23 -0.0000  0.0274  0.0997  0082-10-03 -0.234  2.481  9.869  0034-09-23
  100  0.0046  0.1007 -0.3897  0188-01-12 -0.0000  0.0273  0.0925  0178-09-04 -0.102  2.470  8.354  0148-09-23
  200 -0.0052  0.1046  0.4239  0269-03-29 -0.0001  0.0271  0.0919  0281-03-13  0.121  2.553 -9.126  0294-03-20
  300 -0.0077  0.1039  0.4226  0329-02-25  0.0001  0.0275 -0.0931  0331-11-12  0.199  2.515 -8.327  0314-11-22
  400 -0.0120  0.1031 -0.4058  0431-01-12 -0.0000  0.0273  0.0885  0428-04-02  0.285  2.483  9.509  0406-09-23
  500 -0.0021  0.1006 -0.4232  0504-10-01 -0.0000  0.0271 -0.0970  0587-12-31  0.057  2.445  9.984  0520-09-23
  600  0.0037  0.1027 -0.4589  0634-09-23  0.0000  0.0274 -0.1040  0679-02-15 -0.098  2.536 10.497  0634-09-23
  700  0.0102  0.1056 -0.4188  0741-10-10 -0.0000  0.0273  0.1012  0755-10-20 -0.242  2.580  9.094  0759-09-24
  800  0.0046  0.1033  0.4508  0861-03-28  0.0000  0.0272 -0.0941  0855-01-02 -0.115  2.486  8.343  0892-09-22
  900 -0.0061  0.1044 -0.4080  0909-09-16  0.0000  0.0272  0.0915  0930-04-05  0.152  2.529 -8.336  0905-03-20
 1000 -0.0105  0.0993 -0.3923  1006-09-23 -0.0000  0.0273 -0.0932  1058-01-09  0.254  2.413  9.263  1006-09-24
 1100 -0.0085  0.0979 -0.3896  1120-09-22  0.0000  0.0271 -0.0966  1149-02-23  0.209  2.398  8.781  1120-09-23
 1200  0.0071  0.1014  0.4686  1241-03-28 -0.0000  0.0272 -0.1004  1245-01-13 -0.173  2.481  8.083  1299-10-23
 1300  0.0101  0.0996  0.4384  1391-03-21  0.0000  0.0273 -0.0929  1333-01-19 -0.246  2.418 -10.586  1391-03-20
 1400  0.0043  0.0995 -0.4136  1467-10-28  0.0000  0.0270  0.0931  1432-04-05 -0.106  2.408 -9.322  1497-11-21
 1500 -0.0004  0.1001  0.4234  1596-03-08 -0.0001  0.0272 -0.0912  1578-11-05  0.006  2.426 -8.857  1516-03-21
 1600 -0.0058  0.0991  0.4049  1666-03-14  0.0000  0.0271  0.0995  1635-04-12  0.142  2.418  8.628  1617-09-23
 1700 -0.0041  0.1041 -0.4432  1767-10-14  0.0000  0.0271  0.0932  1799-10-04  0.099  2.554 -9.045  1755-03-20
 1800 -0.0048  0.1030  0.4557  1833-03-28 -0.0000  0.0271 -0.0894  1838-03-01  0.122  2.504  8.451  1864-09-22
 1900  0.0125  0.1003  0.4187  1913-03-15  0.0000  0.0271 -0.1028  1926-02-08 -0.307  2.422  7.422  1970-09-23
 2000  0.0078  0.1005  0.4652  2038-03-15 -0.0000  0.0270  0.1000  2002-10-12 -0.187  2.412 -9.194  2096-03-19
 2100  0.0019  0.1035 -0.3979  2121-01-30  0.0000  0.0270 -0.0937  2193-02-08 -0.051  2.527 -8.308  2116-03-20
 2200 -0.0070  0.1011 -0.3881  2290-05-13  0.0000  0.0272 -0.0946  2209-02-11  0.172  2.522  7.830  2227-01-20
 2300 -0.0005  0.1025  0.4698  2392-04-01 -0.0001  0.0270 -0.1032  2396-02-16  0.008  2.477  9.206  2342-09-23
 2400  0.0045  0.0995 -0.4018  2440-10-17  0.0000  0.0271 -0.0993  2412-02-07 -0.107  2.413 -8.978  2413-12-21
 2500  0.0062  0.0977 -0.4201  2528-10-06 -0.0000  0.0270 -0.0951  2580-01-13 -0.151  2.355 -7.535  2598-03-20
 2600  0.0034  0.0992  0.4236  2639-03-05 -0.0000  0.0270  0.0909  2698-06-05 -0.083  2.406  8.351  2695-09-22
 2700 -0.0013  0.0985  0.4296  2712-12-18  0.0001  0.0270  0.0880  2702-12-06  0.034  2.419 -8.951  2746-04-20
 2800  0.0026  0.0984 -0.4031  2882-09-26 -0.0001  0.0270  0.0920  2859-09-22 -0.066  2.412  8.737  2882-10-22
 2900  0.0036  0.0955 -0.3475  2935-10-10  0.0000  0.0269  0.0939  2950-11-07 -0.086  2.302  7.662  2961-09-22
 3000 -0.0051  0.0779 -0.2192  3000-10-23  0.0008  0.0262 -0.0616  3000-08-26  0.494  2.681  5.239  3000-10-23
Seasons, all years    0.052   2.624 -10.586  1391-03-20
Other 8, all years    0.009   2.409 -10.433  -113-02-18
```

</details>

<details>
<summary>S112</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0893 -0.4813  -241-09-30  0.0000  0.0258  0.0949 -1085-09-10  0.023  2.175  9.930  0759-09-24
-2000 -0.0027  0.0909 -0.3668 -1918-09-05 -0.0001  0.0259  0.0816 -1945-08-20  0.079  2.226  7.954 -1921-09-22
-1900 -0.0033  0.0891 -0.3432 -1878-08-29  0.0001  0.0260  0.0866 -1889-11-11  0.066  2.180  7.603 -1826-08-24
-1800 -0.0014  0.0881 -0.3621 -1772-08-28 -0.0001  0.0259  0.0813 -1742-08-28  0.051  2.123 -6.942 -1775-03-22
-1700 -0.0052  0.0896  0.3513 -1625-03-15 -0.0000  0.0260 -0.0839 -1640-12-19  0.113  2.168  7.870 -1674-09-23
-1600 -0.0036  0.0893 -0.3431 -1595-08-22  0.0000  0.0261  0.0930 -1555-09-01  0.098  2.178  7.215 -1560-08-23
-1500 -0.0043  0.0913  0.3442 -1475-03-07 -0.0000  0.0259 -0.0836 -1437-12-26  0.091  2.251 -8.404 -1403-03-21
-1400 -0.0032  0.0904 -0.3768 -1392-08-29 -0.0000  0.0261  0.0880 -1352-09-08  0.090  2.204  6.676 -1302-01-19
-1300 -0.0008  0.0890 -0.3868 -1232-09-29  0.0000  0.0258  0.0892 -1272-09-05  0.014  2.137  6.730 -1278-01-20
-1200 -0.0028  0.0910 -0.3953 -1153-08-29 -0.0001  0.0261 -0.0874 -1138-12-20  0.077  2.196  7.412 -1153-09-23
-1100 -0.0040  0.0925 -0.3708 -1063-09-23  0.0001  0.0260  0.0949 -1085-09-10  0.090  2.254  8.730 -1063-09-23
-1000 -0.0027  0.0877 -0.3590  -913-09-16 -0.0000  0.0259 -0.0789  -935-12-27  0.068  2.160  7.838  -935-04-21
 -900 -0.0004  0.0893  0.3321  -864-03-08 -0.0000  0.0260  0.0924  -882-09-17  0.004  2.168  7.299  -820-09-23
 -800 -0.0098  0.0906 -0.4421  -727-09-29  0.0001  0.0258  0.0822  -776-11-01  0.243  2.200 -7.860  -732-02-18
 -700 -0.0085  0.0883 -0.3699  -694-01-13 -0.0000  0.0260  0.0801  -631-01-28  0.208  2.135  7.472  -675-09-23
 -600  0.0058  0.0902  0.3277  -582-03-11 -0.0000  0.0260  0.0843  -583-09-11 -0.142  2.180  7.012  -585-09-24
 -500  0.0084  0.0905 -0.3650  -471-09-23  0.0000  0.0260 -0.0907  -472-01-13 -0.202  2.230 -8.518  -431-03-21
 -400 -0.0029  0.0886 -0.4172  -391-09-09 -0.0000  0.0259  0.0818  -365-01-11  0.067  2.171  7.696  -330-08-23
 -300 -0.0198  0.0927 -0.4813  -241-09-30  0.0000  0.0259 -0.0843  -269-01-20  0.490  2.250  7.733  -209-09-23
 -200 -0.0089  0.0900  0.3727  -192-03-22 -0.0000  0.0260  0.0803  -162-01-19  0.212  2.166 -9.262  -192-03-21
 -100  0.0022  0.0896  0.3607  -042-03-15  0.0000  0.0258  0.0864  -067-12-09 -0.048  2.172  7.761  -091-09-24
    0  0.0109  0.0876  0.3833  0029-03-10  0.0000  0.0260  0.0891  0082-10-03 -0.277  2.146  8.553  0034-09-23
  100  0.0057  0.0885 -0.3620  0112-09-29 -0.0000  0.0258 -0.0798  0170-07-26 -0.129  2.166 -7.500  0180-03-20
  200 -0.0056  0.0899 -0.3837  0299-10-04 -0.0001  0.0257  0.0802  0226-01-10  0.129  2.192 -8.718  0294-03-20
  300 -0.0092  0.0903  0.3777  0348-03-25  0.0001  0.0260  0.0866  0375-12-05  0.236  2.189 -7.772  0361-10-23
  400 -0.0126  0.0908  0.3465  0419-03-22 -0.0000  0.0258  0.0797  0437-09-13  0.299  2.190  8.356  0406-09-23
  500 -0.0009  0.0877 -0.3829  0520-09-22 -0.0000  0.0258  0.0879  0525-11-27  0.027  2.121  9.089  0520-09-23
  600  0.0054  0.0911 -0.3933  0617-09-02  0.0000  0.0259 -0.0910  0679-02-15 -0.138  2.248  8.718  0634-09-23
  700  0.0099  0.0930 -0.4208  0759-09-23 -0.0000  0.0258  0.0892  0755-10-20 -0.235  2.287  9.930  0759-09-24
  800  0.0030  0.0881 -0.3625  0873-09-21  0.0000  0.0258  0.0833  0882-01-03 -0.077  2.119  7.849  0873-09-22
  900 -0.0077  0.0921 -0.3677  0971-10-17  0.0000  0.0258 -0.0883  0978-01-12  0.191  2.231 -8.847  0905-03-20
 1000 -0.0096  0.0892 -0.3527  1042-10-14 -0.0000  0.0258 -0.0813  1042-01-07  0.233  2.175  7.934  1006-09-24
 1100 -0.0066  0.0869  0.3714  1188-03-15  0.0000  0.0257 -0.0838  1149-02-23  0.164  2.132  7.402  1120-09-23
 1200  0.0082  0.0904  0.3960  1294-03-14 -0.0000  0.0258 -0.0888  1245-01-13 -0.199  2.207  7.316  1282-05-21
 1300  0.0083  0.0887  0.3878  1391-03-21  0.0000  0.0258  0.0814  1377-02-12 -0.202  2.151 -9.347  1391-03-20
 1400  0.0018  0.0876 -0.3738  1431-10-07  0.0000  0.0257 -0.0870  1482-12-15 -0.046  2.122 -7.688  1497-11-21
 1500 -0.0006  0.0896 -0.3627  1502-10-04 -0.0001  0.0258 -0.0821  1536-01-28  0.011  2.168 -7.709  1516-03-21
 1600 -0.0035  0.0879  0.3611  1630-03-21  0.0000  0.0256  0.0846  1635-04-12  0.087  2.137 -8.668  1630-03-20
 1700 -0.0023  0.0892 -0.4518  1732-10-10  0.0000  0.0258  0.0875  1703-11-15  0.056  2.206 -7.234  1755-03-20
 1800 -0.0059  0.0889 -0.3654  1882-10-03 -0.0001  0.0257 -0.0780  1838-03-01  0.150  2.164  8.897  1856-09-22
 1900  0.0099  0.0871  0.3415  1913-03-15  0.0001  0.0256 -0.0912  1926-02-08 -0.242  2.101  6.431  1970-09-23
 2000  0.0074  0.0880  0.3955  2056-03-25 -0.0000  0.0257  0.0857  2002-10-12 -0.175  2.128 -7.441  2002-03-20
 2100  0.0034  0.0898  0.3363  2116-03-21 -0.0000  0.0257 -0.0880  2193-02-08 -0.088  2.184 -8.155  2116-03-20
 2200 -0.0048  0.0886 -0.3826  2290-09-27  0.0000  0.0257  0.0836  2277-10-23  0.118  2.188  6.874  2209-09-23
 2300 -0.0008  0.0889  0.3674  2391-03-15 -0.0000  0.0257 -0.0898  2396-02-16  0.017  2.155  7.961  2342-09-23
 2400  0.0026  0.0895 -0.3484  2432-09-20  0.0000  0.0257 -0.0926  2412-02-07 -0.060  2.187 -7.851  2488-03-19
 2500  0.0043  0.0879 -0.3604  2528-10-06  0.0000  0.0256  0.0848  2560-10-26 -0.105  2.119  7.000  2589-09-22
 2600  0.0056  0.0882 -0.3401  2643-09-27 -0.0000  0.0256  0.0805  2698-05-08 -0.136  2.143 -6.694  2621-03-20
 2700  0.0012  0.0869 -0.3774  2740-10-03  0.0001  0.0257  0.0811  2763-11-03 -0.028  2.128 -7.419  2747-11-23
 2800  0.0027  0.0882 -0.3777  2811-09-30 -0.0000  0.0255  0.0808  2859-09-22 -0.068  2.168 -8.216  2860-03-19
 2900  0.0014  0.0876 -0.3340  2979-10-03  0.0000  0.0256  0.0867  2950-11-07 -0.032  2.134  7.018  2961-09-22
 3000  0.0118  0.0628 -0.1689  3000-09-25 -0.0001  0.0253 -0.0606  3000-07-29  0.103  1.828  3.158  3000-10-23
Seasons, all years    0.005   2.331   9.930  0759-09-24
Other 8, all years    0.032   2.092  -7.860  -732-02-18
```

</details>

<details>
<summary>S128</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0837 -0.4138  -241-09-30  0.0000  0.0159 -0.0633  2444-02-10  0.023  2.038 -8.243  2488-03-19
-2000 -0.0032  0.0848  0.3109 -1979-02-25 -0.0000  0.0161  0.0557 -1959-04-11  0.086  2.075  6.284 -1940-09-22
-1900 -0.0033  0.0843 -0.3252 -1878-08-29  0.0001  0.0163 -0.0563 -1880-11-30  0.072  2.054  7.025 -1807-09-22
-1800 -0.0008  0.0839  0.3766 -1776-03-03 -0.0001  0.0161  0.0578 -1798-09-09  0.030  2.025 -6.735 -1775-03-22
-1700 -0.0056  0.0843  0.3293 -1625-03-15  0.0000  0.0162  0.0533 -1643-09-23  0.126  2.038  7.012 -1693-08-25
-1600 -0.0051  0.0835 -0.3031 -1595-08-22 -0.0000  0.0163  0.0580 -1507-08-24  0.130  2.051  6.846 -1560-08-23
-1500 -0.0036  0.0848 -0.3019 -1432-10-01  0.0000  0.0161 -0.0548 -1437-12-27  0.077  2.077 -6.732 -1441-02-19
-1400  0.0010  0.0853 -0.3252 -1392-08-29  0.0000  0.0163  0.0604 -1352-09-08 -0.016  2.080  6.433 -1342-12-20
-1300 -0.0009  0.0839  0.3576 -1236-03-07 -0.0000  0.0161 -0.0586 -1202-12-25  0.021  2.022  7.258 -1207-08-24
-1200 -0.0091  0.0852 -0.3732 -1135-09-08 -0.0000  0.0162  0.0574 -1117-09-19  0.227  2.054 -7.680 -1183-03-21
-1100 -0.0064  0.0857  0.3291 -1015-03-24  0.0000  0.0161  0.0624 -1085-09-10  0.152  2.086  7.457 -1063-09-23
-1000  0.0004  0.0825 -0.3224  -949-09-23 -0.0001  0.0161 -0.0537  -903-12-18 -0.011  2.033 -7.108  -971-02-18
 -900  0.0047  0.0836  0.3379  -882-03-25  0.0000  0.0161  0.0596  -882-09-18 -0.116  2.044  6.509  -881-05-24
 -800 -0.0066  0.0844 -0.3731  -799-09-15 -0.0000  0.0159 -0.0533  -707-01-13  0.162  2.047 -7.091  -732-02-18
 -700 -0.0097  0.0838  0.3310  -679-03-04  0.0000  0.0162  0.0536  -647-09-15  0.241  2.020 -6.578  -678-03-21
 -600 -0.0015  0.0853  0.3347  -529-03-24  0.0000  0.0160 -0.0536  -585-11-17  0.034  2.066  6.667  -585-09-24
 -500  0.0024  0.0843  0.3464  -457-03-12 -0.0000  0.0162 -0.0542  -472-01-13 -0.054  2.082  7.019  -471-09-23
 -400 -0.0002  0.0833 -0.3369  -391-09-09  0.0000  0.0161  0.0547  -356-09-27 -0.002  2.043 -6.707  -360-02-18
 -300 -0.0114  0.0875 -0.4138  -241-09-30  0.0000  0.0160 -0.0610  -237-01-23  0.284  2.126  7.523  -205-09-23
 -200 -0.0029  0.0846 -0.3384  -188-09-16 -0.0000  0.0161  0.0574  -153-10-06  0.065  2.027 -7.829  -192-03-21
 -100  0.0010  0.0837 -0.3331  -091-09-23  0.0001  0.0159 -0.0533  -082-02-07 -0.017  2.029  7.301  -091-09-24
    0  0.0029  0.0833  0.3726  0029-03-10 -0.0000  0.0161 -0.0587  0014-01-10 -0.080  2.046 -7.875  0047-03-21
  100 -0.0023  0.0830 -0.3497  0112-09-29 -0.0000  0.0159  0.0525  0114-10-07  0.065  2.033  7.403  0148-09-23
  200 -0.0068  0.0842 -0.3549  0245-09-29 -0.0000  0.0160 -0.0533  0249-01-21  0.161  2.051 -7.236  0286-03-21
  300 -0.0008  0.0835  0.3498  0348-03-25  0.0000  0.0160 -0.0567  0393-10-28  0.028  2.017  7.656  0387-09-24
  400 -0.0027  0.0851 -0.3249  0406-09-24  0.0000  0.0159  0.0527  0439-11-29  0.059  2.053  7.804  0406-09-23
  500  0.0012  0.0835  0.3290  0515-03-11 -0.0000  0.0161 -0.0578  0540-01-07 -0.027  2.031  7.545  0520-09-23
  600 -0.0021  0.0842 -0.3630  0688-09-26 -0.0000  0.0159 -0.0568  0679-02-15  0.045  2.078  7.841  0634-09-23
  700  0.0003  0.0863 -0.3909  0741-10-10  0.0000  0.0159 -0.0614  0743-01-15 -0.003  2.119  7.930  0759-09-24
  800 -0.0005  0.0824 -0.3507  0838-09-19 -0.0000  0.0160 -0.0567  0807-01-09  0.013  1.978  7.536  0873-09-22
  900 -0.0036  0.0841  0.3336  0905-03-22  0.0000  0.0158 -0.0574  0978-01-12  0.088  2.041 -8.068  0905-03-20
 1000 -0.0000  0.0826 -0.3432  1006-09-23  0.0000  0.0159 -0.0631  1010-01-16  0.003  2.016  7.871  1006-09-24
 1100  0.0003  0.0819  0.3150  1179-03-25 -0.0000  0.0158 -0.0540  1107-06-21 -0.008  2.014 -7.196  1144-03-20
 1200  0.0037  0.0843  0.3394  1294-03-14  0.0000  0.0159 -0.0545  1245-01-13 -0.085  2.056 -7.746  1258-03-20
 1300 -0.0011  0.0824  0.3173  1391-03-21  0.0000  0.0158 -0.0521  1396-12-18  0.022  2.000 -7.682  1391-03-20
 1400 -0.0026  0.0825 -0.3414  1431-10-07 -0.0000  0.0158  0.0524  1483-05-21  0.067  1.995 -6.190  1497-11-21
 1500  0.0014  0.0850 -0.3460  1546-09-27  0.0000  0.0159 -0.0549  1536-01-28 -0.044  2.063  7.668  1546-10-24
 1600  0.0025  0.0828  0.3306  1666-03-14 -0.0000  0.0157  0.0545  1671-11-11 -0.055  2.017 -6.968  1630-03-20
 1700  0.0039  0.0837 -0.3818  1732-10-10  0.0000  0.0158 -0.0554  1739-02-03 -0.102  2.060 -7.665  1763-03-20
 1800 -0.0058  0.0840 -0.3533  1882-10-03 -0.0000  0.0157 -0.0574  1894-02-17  0.153  2.052  7.773  1864-09-22
 1900  0.0022  0.0825 -0.3423  1917-10-07  0.0000  0.0157 -0.0592  1926-02-08 -0.060  1.990  6.334  1918-10-24
 2000  0.0023  0.0818  0.3435  2056-03-25  0.0000  0.0158  0.0562  2002-10-26 -0.047  1.978 -7.947  2002-03-20
 2100  0.0062  0.0829  0.3244  2135-03-22  0.0000  0.0157 -0.0591  2129-02-15 -0.160  2.011 -7.276  2135-03-21
 2200 -0.0001  0.0826 -0.3379  2271-09-26 -0.0000  0.0158  0.0547  2237-11-06  0.006  2.043  7.153  2271-10-23
 2300  0.0002  0.0833  0.3210  2374-03-22  0.0000  0.0157  0.0589  2325-10-16 -0.013  2.036  7.198  2342-09-23
 2400  0.0015  0.0833  0.3457  2488-03-20  0.0000  0.0157 -0.0633  2444-02-10 -0.030  2.023 -8.243  2488-03-19
 2500  0.0028  0.0825  0.3420  2559-03-18 -0.0000  0.0156  0.0561  2528-10-23 -0.069  1.976  6.664  2589-09-22
 2600  0.0046  0.0824 -0.3022  2678-09-29  0.0000  0.0157 -0.0559  2687-02-02 -0.108  2.011 -5.835  2617-03-20
 2700  0.0024  0.0816  0.3710  2710-03-30 -0.0000  0.0156 -0.0546  2783-01-20 -0.059  2.005 -6.852  2746-04-20
 2800  0.0026  0.0825  0.3574  2896-03-14  0.0000  0.0156 -0.0545  2834-02-21 -0.064  2.026 -7.598  2860-03-19
 2900  0.0012  0.0823 -0.3324  2979-10-03  0.0000  0.0156 -0.0562  2986-01-26 -0.029  1.997  6.621  2953-09-22
 3000  0.0159  0.0693 -0.2000  3000-09-26 -0.0005  0.0141 -0.0332  3000-08-14 -0.077  1.750  3.295  3000-09-22
Seasons, all years    0.005   2.202  -8.243  2488-03-19
Other 8, all years    0.032   1.951   7.668  1546-10-24
```

</details>

<details>
<summary>P128</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0837 -0.4138  -241-09-30  0.0000  0.0159 -0.0633  2444-02-10  0.023  2.038 -8.244  2488-03-19
-2000 -0.0032  0.0848  0.3109 -1979-02-25 -0.0000  0.0161  0.0557 -1959-04-11  0.085  2.075  6.284 -1940-09-22
-1900 -0.0033  0.0843 -0.3252 -1878-08-29  0.0001  0.0163 -0.0563 -1880-11-30  0.072  2.054  7.025 -1807-09-22
-1800 -0.0008  0.0839  0.3766 -1776-03-03 -0.0001  0.0161  0.0578 -1798-09-09  0.030  2.025 -6.736 -1775-03-22
-1700 -0.0056  0.0843  0.3293 -1625-03-15  0.0000  0.0162  0.0533 -1643-09-23  0.126  2.038  7.012 -1693-08-25
-1600 -0.0051  0.0835 -0.3031 -1595-08-22 -0.0000  0.0163  0.0580 -1507-08-24  0.130  2.051  6.845 -1560-08-23
-1500 -0.0036  0.0848 -0.3019 -1432-10-01  0.0000  0.0161 -0.0548 -1437-12-27  0.077  2.077 -6.732 -1441-02-19
-1400  0.0010  0.0853 -0.3252 -1392-08-29  0.0000  0.0163  0.0604 -1352-09-08 -0.016  2.080  6.433 -1342-12-20
-1300 -0.0009  0.0839  0.3576 -1236-03-07 -0.0000  0.0161 -0.0586 -1202-12-25  0.021  2.022  7.258 -1207-08-24
-1200 -0.0091  0.0852 -0.3732 -1135-09-08 -0.0000  0.0162  0.0574 -1117-09-19  0.227  2.054 -7.679 -1183-03-21
-1100 -0.0064  0.0857  0.3291 -1015-03-24  0.0000  0.0161  0.0624 -1085-09-10  0.152  2.086  7.457 -1063-09-23
-1000  0.0004  0.0825 -0.3224  -949-09-23 -0.0001  0.0161 -0.0537  -903-12-18 -0.011  2.033 -7.108  -971-02-18
 -900  0.0047  0.0836  0.3379  -882-03-25  0.0000  0.0161  0.0596  -882-09-18 -0.116  2.044  6.509  -881-05-24
 -800 -0.0066  0.0844 -0.3731  -799-09-15 -0.0000  0.0159 -0.0533  -707-01-13  0.162  2.047 -7.091  -732-02-18
 -700 -0.0097  0.0838  0.3310  -679-03-04  0.0000  0.0162  0.0536  -647-09-15  0.241  2.020 -6.578  -678-03-21
 -600 -0.0015  0.0853  0.3347  -529-03-24  0.0000  0.0160 -0.0536  -585-11-17  0.034  2.066  6.667  -585-09-24
 -500  0.0024  0.0843  0.3463  -457-03-12 -0.0000  0.0162 -0.0542  -472-01-13 -0.054  2.082  7.019  -471-09-23
 -400 -0.0002  0.0833 -0.3369  -391-09-09  0.0000  0.0161  0.0547  -356-09-27 -0.002  2.043 -6.706  -360-02-18
 -300 -0.0114  0.0875 -0.4138  -241-09-30  0.0000  0.0160 -0.0610  -237-01-23  0.284  2.126  7.523  -205-09-23
 -200 -0.0029  0.0846 -0.3384  -188-09-16 -0.0000  0.0161  0.0574  -153-10-06  0.065  2.027 -7.829  -192-03-21
 -100  0.0010  0.0837 -0.3331  -091-09-23  0.0001  0.0159 -0.0533  -082-02-07 -0.017  2.029  7.301  -091-09-24
    0  0.0029  0.0833  0.3725  0029-03-10 -0.0000  0.0161 -0.0587  0014-01-10 -0.080  2.046 -7.875  0047-03-21
  100 -0.0023  0.0830 -0.3497  0112-09-29 -0.0000  0.0159  0.0525  0114-10-07  0.065  2.033  7.404  0148-09-23
  200 -0.0068  0.0842 -0.3549  0245-09-29 -0.0000  0.0160 -0.0533  0249-01-21  0.161  2.051 -7.236  0286-03-21
  300 -0.0008  0.0835  0.3498  0348-03-25  0.0000  0.0160 -0.0567  0393-10-28  0.028  2.017  7.655  0387-09-24
  400 -0.0027  0.0851 -0.3249  0406-09-24  0.0000  0.0159  0.0527  0439-11-29  0.059  2.053  7.805  0406-09-23
  500  0.0012  0.0835  0.3290  0515-03-11 -0.0000  0.0161 -0.0578  0540-01-07 -0.027  2.031  7.545  0520-09-23
  600 -0.0021  0.0842 -0.3630  0688-09-26 -0.0000  0.0159 -0.0568  0679-02-15  0.045  2.078  7.841  0634-09-23
  700  0.0003  0.0863 -0.3909  0741-10-10  0.0000  0.0159 -0.0614  0743-01-15 -0.003  2.119  7.930  0759-09-24
  800 -0.0005  0.0824 -0.3507  0838-09-19 -0.0000  0.0160 -0.0567  0807-01-09  0.013  1.978  7.536  0873-09-22
  900 -0.0036  0.0841  0.3336  0905-03-22  0.0000  0.0158 -0.0574  0978-01-12  0.088  2.041 -8.068  0905-03-20
 1000 -0.0000  0.0826 -0.3432  1006-09-23  0.0000  0.0159 -0.0631  1010-01-16  0.003  2.016  7.871  1006-09-24
 1100  0.0003  0.0819  0.3150  1179-03-25 -0.0000  0.0158 -0.0540  1107-06-21 -0.008  2.014 -7.196  1144-03-20
 1200  0.0037  0.0843  0.3394  1294-03-14  0.0000  0.0159 -0.0545  1245-01-13 -0.085  2.056 -7.746  1258-03-20
 1300 -0.0011  0.0824  0.3173  1391-03-21  0.0000  0.0158 -0.0521  1396-12-18  0.022  2.000 -7.682  1391-03-20
 1400 -0.0026  0.0825 -0.3414  1431-10-07 -0.0000  0.0158  0.0524  1483-05-21  0.067  1.995 -6.190  1497-11-21
 1500  0.0014  0.0850 -0.3460  1546-09-27  0.0000  0.0159 -0.0549  1536-01-28 -0.044  2.063  7.668  1546-10-24
 1600  0.0025  0.0828  0.3306  1666-03-14 -0.0000  0.0157  0.0545  1671-11-11 -0.055  2.017 -6.968  1630-03-20
 1700  0.0039  0.0837 -0.3818  1732-10-10  0.0000  0.0158 -0.0554  1739-02-03 -0.102  2.060 -7.665  1763-03-20
 1800 -0.0058  0.0840 -0.3533  1882-10-03 -0.0000  0.0157 -0.0574  1894-02-17  0.153  2.052  7.773  1864-09-22
 1900  0.0022  0.0825 -0.3423  1917-10-07  0.0000  0.0157 -0.0592  1926-02-08 -0.060  1.990  6.334  1918-10-24
 2000  0.0023  0.0818  0.3435  2056-03-25  0.0000  0.0158  0.0562  2002-10-26 -0.047  1.978 -7.947  2002-03-20
 2100  0.0062  0.0829  0.3244  2135-03-22  0.0000  0.0157 -0.0591  2129-02-15 -0.160  2.011 -7.276  2135-03-21
 2200 -0.0001  0.0826 -0.3379  2271-09-26 -0.0000  0.0158  0.0547  2237-11-06  0.006  2.043  7.153  2271-10-23
 2300  0.0002  0.0833  0.3210  2374-03-22  0.0000  0.0157  0.0589  2325-10-16 -0.013  2.036  7.198  2342-09-23
 2400  0.0015  0.0833  0.3457  2488-03-20  0.0000  0.0157 -0.0633  2444-02-10 -0.030  2.023 -8.244  2488-03-19
 2500  0.0028  0.0825  0.3420  2559-03-18 -0.0000  0.0156  0.0561  2528-10-23 -0.069  1.976  6.664  2589-09-22
 2600  0.0046  0.0824 -0.3022  2678-09-29  0.0000  0.0157 -0.0559  2687-02-02 -0.108  2.011 -5.835  2617-03-20
 2700  0.0024  0.0816  0.3710  2710-03-30 -0.0000  0.0156 -0.0546  2783-01-20 -0.059  2.005 -6.852  2746-04-20
 2800  0.0026  0.0825  0.3574  2896-03-14  0.0000  0.0156 -0.0545  2834-02-21 -0.064  2.026 -7.597  2860-03-19
 2900  0.0012  0.0823 -0.3324  2979-10-03  0.0000  0.0156 -0.0562  2986-01-26 -0.029  1.997  6.621  2953-09-22
 3000  0.0159  0.0693 -0.2000  3000-09-26 -0.0005  0.0141 -0.0332  3000-08-14 -0.077  1.750  3.295  3000-09-22
Seasons, all years    0.005   2.202  -8.244  2488-03-19
Other 8, all years    0.032   1.951   7.668  1546-10-24
```

</details>

<details>
<summary>P192</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0776  0.2996  0047-03-21  0.0000  0.0068  0.0287 -1846-09-14  0.023  1.891 -7.435  0047-03-21
-2000 -0.0031  0.0796  0.2734 -1944-02-28 -0.0000  0.0072  0.0251 -1915-05-21  0.083  1.957 -5.894 -1908-03-21
-1900 -0.0026  0.0785  0.2745 -1847-03-07  0.0000  0.0072  0.0287 -1846-09-14  0.055  1.903 -5.394 -1829-02-19
-1800 -0.0030  0.0783 -0.2671 -1750-09-09 -0.0000  0.0072 -0.0258 -1787-11-29  0.084  1.891 -5.448 -1775-03-22
-1700 -0.0040  0.0787 -0.2886 -1657-09-16  0.0000  0.0071  0.0264 -1643-09-22  0.090  1.899 -5.804 -1665-03-22
-1600 -0.0035  0.0777  0.2782 -1572-02-29 -0.0000  0.0072  0.0256 -1595-09-16  0.090  1.907 -5.486 -1590-02-18
-1500 -0.0037  0.0788  0.2791 -1405-03-13 -0.0000  0.0070  0.0239 -1425-12-19  0.078  1.933  5.436 -1435-09-22
-1400 -0.0011  0.0783 -0.2662 -1325-09-22  0.0000  0.0071 -0.0242 -1301-11-28  0.034  1.915  5.978 -1325-09-23
-1300 -0.0039  0.0779 -0.2705 -1264-09-08 -0.0000  0.0069  0.0221 -1271-11-19  0.093  1.878 -6.161 -1293-03-22
-1200 -0.0042  0.0788 -0.2822 -1153-09-25 -0.0000  0.0070 -0.0253 -1146-12-12  0.109  1.900 -5.767 -1183-03-21
-1100 -0.0045  0.0778 -0.2720 -1060-09-04  0.0000  0.0070 -0.0242 -1058-12-05  0.105  1.895 -6.062 -1050-03-21
-1000 -0.0013  0.0776 -0.2816  -967-09-12 -0.0000  0.0069  0.0253  -938-10-09  0.029  1.915 -6.251  -940-03-21
 -900 -0.0026  0.0777  0.2773  -900-03-15  0.0000  0.0069  0.0260  -855-11-07  0.062  1.899 -6.224  -807-03-21
 -800 -0.0026  0.0780 -0.2789  -763-09-08  0.0000  0.0068  0.0238  -735-10-18  0.065  1.893 -5.575  -732-02-18
 -700 -0.0042  0.0782  0.2761  -679-03-04 -0.0000  0.0070 -0.0242  -687-11-18  0.107  1.885 -6.450  -678-03-21
 -600 -0.0036  0.0778  0.2781  -511-03-07  0.0000  0.0069 -0.0226  -538-06-01  0.084  1.885 -6.159  -568-03-21
 -500 -0.0023  0.0777 -0.2839  -427-09-15 -0.0000  0.0069  0.0256  -492-10-26  0.061  1.918 -6.334  -435-03-21
 -400 -0.0014  0.0777 -0.2875  -352-09-11  0.0000  0.0068 -0.0228  -335-06-09  0.027  1.899 -6.233  -325-03-21
 -300 -0.0022  0.0785 -0.2771  -206-10-02 -0.0000  0.0069  0.0251  -209-10-17  0.062  1.910  6.108  -205-09-23
 -200 -0.0050  0.0780 -0.2753  -109-09-12 -0.0000  0.0069 -0.0255  -197-01-07  0.115  1.876 -6.561  -192-03-21
 -100 -0.0030  0.0780 -0.2928  -091-09-23  0.0000  0.0069  0.0271  -006-10-25  0.080  1.888  6.338  -091-09-24
    0  0.0009  0.0775  0.2996  0047-03-21 -0.0000  0.0069 -0.0279  0006-01-15 -0.031  1.899 -7.435  0047-03-21
  100  0.0004  0.0774 -0.2918  0188-09-15 -0.0000  0.0068 -0.0225  0125-12-26 -0.002  1.896  6.207  0148-09-23
  200 -0.0043  0.0791 -0.2902  0223-09-20  0.0000  0.0069  0.0245  0277-10-16  0.098  1.929 -6.600  0290-03-21
  300 -0.0050  0.0772 -0.2873  0316-09-26 -0.0000  0.0068 -0.0269  0336-12-31  0.131  1.866  6.095  0391-09-23
  400 -0.0007  0.0781 -0.2754  0485-09-19  0.0000  0.0069 -0.0275  0408-12-16  0.012  1.882  6.152  0410-09-23
  500  0.0016  0.0778  0.2994  0533-03-21 -0.0000  0.0068  0.0256  0528-10-18 -0.036  1.892 -7.330  0533-03-20
  600 -0.0006  0.0771 -0.2858  0630-09-23 -0.0000  0.0068 -0.0234  0659-12-20  0.010  1.905  6.590  0653-09-23
  700 -0.0024  0.0787  0.2952  0737-03-18  0.0000  0.0068 -0.0248  0743-01-17  0.062  1.931  6.415  0763-09-24
  800 -0.0018  0.0769  0.2926  0812-03-14 -0.0000  0.0068 -0.0242  0815-01-03  0.045  1.847  5.883  0892-09-22
  900 -0.0008  0.0773  0.2715  0976-03-18  0.0000  0.0068 -0.0258  0986-01-25  0.018  1.877 -6.410  0905-03-20
 1000  0.0007  0.0778  0.2976  1055-03-15  0.0000  0.0068 -0.0242  1018-01-12 -0.014  1.890  6.420  1025-09-23
 1100  0.0016  0.0768  0.2839  1109-03-19 -0.0000  0.0068 -0.0231  1145-12-19 -0.041  1.891 -6.596  1144-03-20
 1200 -0.0017  0.0778  0.2849  1294-03-14  0.0000  0.0067 -0.0237  1293-01-06  0.045  1.907  6.106  1264-09-22
 1300 -0.0005  0.0768  0.2770  1352-03-18  0.0000  0.0068 -0.0230  1317-01-08  0.008  1.856 -6.636  1387-03-20
 1400  0.0001  0.0774  0.2894  1462-03-18 -0.0000  0.0067 -0.0247  1440-02-09  0.002  1.877  5.990  1488-09-22
 1500  0.0026  0.0774 -0.2851  1546-09-27  0.0000  0.0068 -0.0258  1592-01-05 -0.072  1.880 -6.387  1520-03-20
 1600  0.0009  0.0767  0.2812  1684-03-24 -0.0000  0.0067 -0.0238  1643-02-17 -0.015  1.867  6.796  1621-09-22
 1700 -0.0004  0.0773  0.2704  1798-03-24  0.0000  0.0067 -0.0250  1715-02-03  0.002  1.903  6.585  1750-09-23
 1800  0.0000  0.0767  0.2814  1870-03-12  0.0000  0.0067 -0.0233  1844-06-21  0.010  1.877  6.232  1864-09-22
 1900  0.0024  0.0771 -0.2756  1953-09-30 -0.0000  0.0066 -0.0253  1998-01-24 -0.065  1.861  6.299  1993-09-23
 2000  0.0021  0.0769  0.2806  2002-03-22  0.0000  0.0067 -0.0233  2046-01-18 -0.043  1.864 -6.452  2002-03-20
 2100  0.0019  0.0768 -0.2708  2121-10-03 -0.0000  0.0067 -0.0258  2129-02-16 -0.056  1.859  6.285  2103-09-23
 2200  0.0015  0.0767 -0.2665  2289-10-06 -0.0000  0.0067 -0.0259  2201-02-03 -0.032  1.895  6.328  2236-09-22
 2300  0.0013  0.0771 -0.2639  2346-09-23  0.0000  0.0066  0.0233  2372-01-18 -0.038  1.888  6.437  2346-09-23
 2400  0.0025  0.0771  0.2741  2413-03-24 -0.0000  0.0066 -0.0240  2452-02-05 -0.055  1.870  6.578  2475-09-22
 2500  0.0019  0.0765  0.2753  2559-03-18 -0.0000  0.0066 -0.0232  2508-01-17 -0.050  1.843  6.236  2585-09-22
 2600  0.0033  0.0772  0.2872  2635-04-02  0.0000  0.0067 -0.0248  2687-02-02 -0.077  1.883 -6.439  2617-03-20
 2700  0.0028  0.0767  0.2802  2710-03-30 -0.0000  0.0067 -0.0247  2735-01-27 -0.070  1.880  6.495  2718-09-23
 2800  0.0019  0.0767  0.2818  2839-03-29  0.0000  0.0066  0.0224  2898-01-15 -0.046  1.885  6.580  2847-09-22
 2900  0.0028  0.0776  0.2760  2953-03-28 -0.0000  0.0067 -0.0240  2930-02-09 -0.069  1.882  6.124  2957-09-22
 3000  0.0042  0.0711 -0.2189  3000-09-26 -0.0002  0.0063  0.0158  3000-01-14  0.156  2.176  3.723  3000-09-22
Seasons, all years    0.006   2.069  -7.435  0047-03-21
Other 8, all years    0.031   1.795   6.025  1282-05-21
```

</details>

<details>
<summary>P256</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0769 -0.2883  0391-09-23 -0.0000  0.0029  0.0176 -1846-09-14  0.023  1.873 -6.856  0047-03-21
-2000 -0.0032  0.0787  0.2660 -1980-03-06 -0.0000  0.0036  0.0137 -1932-01-05  0.086  1.940 -5.573 -1908-03-21
-1900 -0.0023  0.0781 -0.2628 -1825-09-12  0.0000  0.0036  0.0176 -1846-09-14  0.049  1.894 -5.505 -1829-02-19
-1800 -0.0035  0.0779  0.2657 -1758-03-14 -0.0000  0.0033  0.0127 -1790-08-27  0.095  1.881 -5.479 -1775-03-22
-1700 -0.0037  0.0780 -0.2671 -1657-09-16  0.0000  0.0034  0.0129 -1610-12-24  0.081  1.882 -5.986 -1665-03-22
-1600 -0.0033  0.0772  0.2559 -1572-02-29 -0.0000  0.0032  0.0153 -1595-09-15  0.085  1.899 -5.577 -1590-02-18
-1500 -0.0035  0.0776 -0.2769 -1414-09-15 -0.0000  0.0031  0.0113 -1429-11-19  0.075  1.903 -5.767 -1422-03-21
-1400 -0.0020  0.0779  0.2719 -1311-03-11  0.0000  0.0031 -0.0130 -1301-11-30  0.057  1.904  5.723 -1325-09-23
-1300 -0.0031  0.0771 -0.2685 -1246-09-19 -0.0000  0.0030  0.0138 -1274-12-31  0.075  1.861 -5.859 -1293-03-22
-1200 -0.0039  0.0777 -0.2680 -1135-09-08 -0.0000  0.0030  0.0119 -1109-09-22  0.101  1.877 -5.904 -1179-03-21
-1100 -0.0044  0.0772  0.2613 -1068-03-10  0.0000  0.0029  0.0120 -1061-09-08  0.102  1.880 -6.063 -1050-03-21
-1000 -0.0023  0.0767  0.2644  -993-03-08 -0.0000  0.0029  0.0124  -906-09-30  0.053  1.890 -6.195  -940-03-21
 -900 -0.0023  0.0774  0.2625  -825-03-11  0.0000  0.0029  0.0121  -858-09-17  0.054  1.893 -6.169  -807-03-21
 -800 -0.0025  0.0770 -0.2666  -799-09-15 -0.0000  0.0028  0.0124  -786-09-02  0.062  1.871  5.464  -706-09-22
 -700 -0.0042  0.0772  0.2675  -661-03-15 -0.0000  0.0028  0.0119  -695-10-17  0.105  1.857 -6.145  -678-03-21
 -600 -0.0043  0.0772 -0.2702  -595-09-12  0.0000  0.0028  0.0119  -572-10-31  0.100  1.869 -5.820  -568-03-21
 -500 -0.0015  0.0767 -0.2833  -427-09-15 -0.0000  0.0028  0.0141  -492-10-25  0.040  1.894 -6.408  -435-03-21
 -400 -0.0018  0.0772 -0.2644  -352-09-11  0.0000  0.0029 -0.0120  -400-01-01  0.037  1.893 -6.221  -325-03-21
 -300 -0.0023  0.0773 -0.2716  -259-09-19  0.0000  0.0028  0.0126  -289-11-01  0.064  1.878  5.821  -205-09-23
 -200 -0.0045  0.0772 -0.2690  -109-09-12 -0.0000  0.0028 -0.0107  -161-11-04  0.103  1.856 -6.307  -192-03-21
 -100 -0.0023  0.0775 -0.2814  -091-09-23  0.0000  0.0028  0.0134  -006-10-24  0.062  1.876  6.198  -095-09-24
    0 -0.0005  0.0766  0.2776  0029-03-11 -0.0000  0.0028  0.0130  0042-10-17  0.003  1.878 -6.856  0047-03-21
  100 -0.0000  0.0770  0.2831  0122-03-18 -0.0000  0.0028  0.0123  0197-10-30  0.009  1.888  6.164  0148-09-23
  200 -0.0033  0.0776 -0.2789  0223-09-20  0.0000  0.0028 -0.0129  0249-01-20  0.075  1.892 -6.281  0290-03-21
  300 -0.0042  0.0768 -0.2883  0391-09-23 -0.0000  0.0028 -0.0134  0337-01-01  0.112  1.859  6.466  0391-09-23
  400 -0.0022  0.0774  0.2737  0458-03-24  0.0000  0.0028  0.0109  0491-12-22  0.048  1.868 -6.233  0400-03-20
  500  0.0014  0.0768  0.2824  0569-03-14  0.0000  0.0029 -0.0140  0571-12-31 -0.032  1.867 -6.588  0533-03-20
  600  0.0005  0.0766 -0.2794  0688-09-26 -0.0000  0.0028  0.0122  0694-12-29 -0.017  1.892  6.314  0630-09-23
  700 -0.0022  0.0775  0.2824  0737-03-18  0.0000  0.0028  0.0120  0755-10-18  0.057  1.898  6.438  0763-09-24
  800 -0.0029  0.0767 -0.2834  0838-09-19 -0.0000  0.0029 -0.0132  0823-01-01  0.070  1.847  6.022  0892-09-22
  900 -0.0003  0.0765 -0.2661  0988-09-11  0.0000  0.0028 -0.0119  0902-12-25  0.006  1.854 -6.014  0901-03-21
 1000  0.0012  0.0769  0.2857  1055-03-15  0.0000  0.0028 -0.0116  1010-01-14 -0.026  1.864 -6.361  1015-03-21
 1100  0.0012  0.0763  0.2715  1144-03-22 -0.0000  0.0028  0.0112  1149-03-17 -0.030  1.877 -6.343  1144-03-20
 1200 -0.0020  0.0769 -0.2735  1228-09-29  0.0000  0.0028 -0.0115  1237-01-23  0.053  1.888 -6.086  1277-03-20
 1300 -0.0002  0.0764 -0.2707  1303-09-27  0.0000  0.0028 -0.0114  1352-02-29 -0.000  1.847 -6.258  1387-03-20
 1400  0.0001  0.0762  0.2663  1462-03-18 -0.0000  0.0028 -0.0113  1480-01-28  0.002  1.846  6.183  1488-09-22
 1500  0.0019  0.0767 -0.2735  1546-09-27  0.0000  0.0028  0.0106  1520-02-20 -0.055  1.859 -6.216  1520-03-20
 1600  0.0012  0.0762 -0.2682  1696-09-18 -0.0000  0.0028  0.0125  1671-11-13 -0.022  1.857  6.337  1617-09-23
 1700  0.0005  0.0763  0.2632  1798-03-24 -0.0000  0.0028 -0.0128  1723-02-02 -0.018  1.884  6.298  1750-09-23
 1800 -0.0003  0.0762  0.2681  1834-03-19  0.0000  0.0028  0.0111  1878-01-23  0.018  1.860  6.245  1860-09-22
 1900  0.0021  0.0760 -0.2698  1935-09-20 -0.0000  0.0028 -0.0137  1926-02-10 -0.057  1.832  6.148  1993-09-23
 2000  0.0024  0.0767  0.2781  2002-03-22  0.0000  0.0029 -0.0136  2053-12-30 -0.051  1.858 -6.363  2002-03-20
 2100  0.0022  0.0760 -0.2782  2121-10-03 -0.0000  0.0029 -0.0123  2129-02-16 -0.062  1.846  6.252  2103-09-23
 2200  0.0009  0.0757 -0.2665  2271-09-26 -0.0000  0.0029 -0.0115  2209-02-01 -0.017  1.871  6.406  2232-09-22
 2300  0.0013  0.0766 -0.2685  2346-09-23  0.0000  0.0029  0.0114  2337-02-12 -0.038  1.872  6.554  2346-09-23
 2400  0.0025  0.0761  0.2657  2413-03-24 -0.0000  0.0029 -0.0127  2460-02-02 -0.054  1.843  6.181  2475-09-22
 2500  0.0025  0.0764 -0.2656  2568-09-29 -0.0000  0.0029  0.0119  2583-04-11 -0.063  1.844  6.355  2585-09-22
 2600  0.0028  0.0765  0.2706  2617-03-22  0.0000  0.0030 -0.0128  2695-02-09 -0.065  1.864 -6.105  2617-03-20
 2700  0.0027  0.0760 -0.2688  2771-10-07 -0.0000  0.0032  0.0139  2786-04-19 -0.067  1.862  6.332  2718-09-23
 2800  0.0020  0.0764 -0.2758  2847-09-23  0.0000  0.0031  0.0118  2834-04-12 -0.048  1.875  6.695  2847-09-22
 2900  0.0032  0.0768  0.2677  2989-03-22  0.0000  0.0033 -0.0129  2966-02-01 -0.077  1.866  6.201  2980-09-21
 3000 -0.0042  0.0718 -0.2157  3000-09-26 -0.0010  0.0032  0.0085  3000-08-30  0.367  2.224  3.765  3000-10-23
Seasons, all years    0.006   2.052  -6.856  0047-03-21
Other 8, all years    0.031   1.777  -5.577 -1590-02-18
```

</details>

<details>
<summary>D32</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.5250  2.4858 -1691-11-11  0.0000  0.0916  0.3334  1042-05-02  0.023 12.774 -55.911 -1928-03-21
-2000 -0.0124  0.5023  2.2724 -1928-03-23  0.0007  0.0909  0.2850 -1968-12-01  0.324 12.407 -55.911 -1928-03-21
-1900 -0.0051  0.4965 -1.7701 -1879-02-08 -0.0010  0.0932  0.2964 -1842-04-07  0.106 12.293 32.777 -1836-05-23
-1800 -0.0469  0.4915 -1.8548 -1785-01-18  0.0001  0.0907  0.2962 -1776-10-22  1.156 11.723 41.936 -1785-01-20
-1700  0.0923  0.5061  2.4858 -1691-11-11  0.0009  0.0898  0.2983 -1639-04-04 -2.285 12.217 -48.469 -1691-11-21
-1600  0.0408  0.5136 -2.2854 -1548-01-09 -0.0008  0.0908 -0.3279 -1539-06-07 -0.986 12.442 48.356 -1548-01-19
-1500 -0.0055  0.5063 -1.7609 -1423-12-27  0.0000  0.0918  0.3118 -1482-12-13  0.141 12.567 -41.634 -1482-04-22
-1400 -0.1263  0.5290 -2.2097 -1311-01-07  0.0001  0.0932 -0.2900 -1336-06-14  3.086 13.046 45.877 -1344-12-20
-1300 -0.0673  0.5137  2.1079 -1202-10-27  0.0005  0.0919  0.2767 -1218-10-08  1.638 12.423 -44.903 -1202-10-23
-1200 -0.0183  0.5169 -1.8423 -1142-04-26 -0.0012  0.0917 -0.2947 -1168-10-30  0.447 12.467 40.445 -1142-04-21
-1100  0.0449  0.5249  2.0226 -1044-09-20  0.0014  0.0893 -0.3028 -1053-06-17 -1.132 12.668 -43.601 -1044-09-22
-1000  0.0987  0.5107  2.0052  -918-04-26 -0.0011  0.0917 -0.3200  -922-06-08 -2.395 12.512 -41.295  -918-04-21
 -900  0.1215  0.5283  2.3165  -807-12-20 -0.0002  0.0928 -0.3110  -850-05-27 -2.952 13.054 -53.926  -807-12-20
 -800  0.0161  0.5182 -2.3577  -790-09-10  0.0007  0.0925  0.2939  -745-12-13 -0.384 12.498 46.492  -790-08-24
 -700 -0.0577  0.5257  2.0525  -681-04-15  0.0000  0.0911  0.2976  -667-03-15  1.418 12.693 -44.227  -681-04-22
 -600 -0.1352  0.5487 -2.0209  -585-08-30 -0.0003  0.0902  0.3079  -595-03-31  3.274 13.370 46.446  -506-08-24
 -500 -0.1034  0.5304 -2.2453  -459-01-06  0.0002  0.0909 -0.3099  -431-10-31  2.498 13.000 48.720  -459-01-19
 -400 -0.1045  0.5154 -2.0389  -348-03-14  0.0006  0.0928 -0.2853  -364-05-25  2.553 12.651 44.251  -395-03-21
 -300  0.0073  0.5125  1.8592  -206-10-27 -0.0014  0.0936 -0.3025  -292-05-31 -0.160 12.464 40.897  -226-05-22
 -200  0.1386  0.5378  2.0956  -160-11-29  0.0012  0.0921  0.3024  -187-11-30 -3.370 12.821 45.826  -175-01-19
 -100  0.1263  0.5492  1.8940  -040-05-17 -0.0009  0.0911  0.2999  -008-12-22 -3.057 13.408 -36.858  -040-05-22
    0  0.1362  0.5437  2.4819  0077-12-31 -0.0002  0.0915 -0.2966  0050-06-18 -3.345 13.269 -46.590  0077-12-20
  100  0.0629  0.5402  2.3160  0171-04-26  0.0002  0.0919 -0.3243  0127-10-18 -1.536 13.233 -53.348  0171-05-22
  200 -0.0968  0.5337  2.1644  0203-04-27  0.0005  0.0927  0.3088  0227-12-22  2.365 13.011 -45.345  0203-05-23
  300 -0.1390  0.5371 -1.9263  0378-03-05 -0.0003  0.0933  0.3085  0305-04-23  3.404 12.854 41.371  0378-02-18
  400 -0.1794  0.5559 -2.2227  0457-02-28  0.0001  0.0904  0.2937  0484-04-17  4.382 13.558 45.681  0457-02-18
  500 -0.1168  0.5553 -2.2517  0551-02-08  0.0010  0.0918  0.3149  0556-04-22  2.845 13.676 49.185  0583-02-18
  600  0.0300  0.5252  2.0264  0692-11-11 -0.0015  0.0903  0.2939  0622-11-17 -0.765 12.907 41.868  0662-05-22
  700  0.0564  0.5319  2.0673  0724-11-12  0.0009  0.0935 -0.3245  0787-06-29 -1.373 12.827 41.594  0708-04-21
  800  0.2309  0.5655  1.8802  0897-11-14 -0.0005  0.0928 -0.3259  0859-07-04 -5.618 13.517 -42.339  0807-02-18
  900  0.1092  0.5345  2.1231  0929-10-30 -0.0003  0.0929  0.2937  0965-01-01 -2.649 13.027 -43.847  0929-11-22
 1000  0.0718  0.5250  2.0108  1087-06-18 -0.0004  0.0909  0.3334  1042-05-02 -1.732 12.892 -46.975  1087-06-22
 1100 -0.0223  0.5424 -1.8658  1183-09-23  0.0010  0.0905  0.2904  1114-04-10  0.533 13.395 44.741  1183-09-23
 1200 -0.1371  0.5445 -1.9654  1232-11-23 -0.0003  0.0922 -0.3288  1278-11-19  3.312 13.250 44.428  1232-11-21
 1300 -0.1911  0.5484 -1.9681  1356-01-25 -0.0000  0.0929 -0.3013  1345-06-05  4.653 13.069 41.630  1356-01-20
 1400 -0.0693  0.5126  2.2082  1418-05-17  0.0013  0.0915  0.2816  1456-05-25  1.687 12.407 -47.660  1418-05-22
 1500 -0.0697  0.5078 -2.0153  1593-03-14 -0.0015  0.0912  0.2811  1528-05-02  1.703 12.591 45.107  1593-03-20
 1600  0.1128  0.5186  2.4727  1656-01-16  0.0006  0.0901  0.2760  1666-11-02 -2.728 12.746 -50.009  1656-01-20
 1700  0.1208  0.5266  1.9095  1781-12-11 -0.0002  0.0914 -0.2924  1764-11-18 -2.964 12.732 -40.608  1779-02-18
 1800  0.1744  0.5634  1.9899  1811-02-19 -0.0002  0.0924  0.3080  1894-05-31 -4.257 13.516 -47.607  1811-02-19
 1900  0.0568  0.5078  1.8478  1940-01-01 -0.0008  0.0921 -0.3112  1903-06-21 -1.381 12.126 38.916  1956-02-19
 2000 -0.0671  0.5075 -2.0062  2003-02-16  0.0011  0.0913  0.2887  2014-05-12  1.643 12.592 42.817  2003-02-19
 2100 -0.1129  0.5168 -1.8856  2117-10-29 -0.0001  0.0903  0.2965  2145-05-03  2.765 12.815 38.849  2193-11-21
 2200 -0.1407  0.5361 -2.2780  2240-03-06 -0.0003  0.0912 -0.2936  2250-11-30  3.438 13.101 52.021  2208-01-21
 2300 -0.0954  0.5102 -1.8927  2304-12-02  0.0012  0.0907 -0.3074  2389-06-29  2.304 12.245 -42.629  2302-07-23
 2400  0.1239  0.5268  1.9601  2461-01-01 -0.0011  0.0923 -0.2997  2496-07-07 -3.024 12.580 -39.927  2460-06-20
 2500  0.1522  0.5146  2.1603  2540-02-10 -0.0001  0.0918  0.2743  2567-01-02 -3.704 12.575 -44.637  2569-06-20
 2600  0.0737  0.4953  2.0594  2619-04-06  0.0000  0.0903  0.2881  2679-06-04 -1.790 12.301 -43.179  2665-12-21
 2700 -0.1097  0.5173  2.0068  2777-03-28  0.0006  0.0898  0.3248  2751-05-13  2.701 12.675 45.634  2761-10-23
 2800 -0.0457  0.5011 -2.1291  2840-10-16 -0.0010  0.0909 -0.3118  2808-11-16  1.109 11.949 42.988  2804-09-22
 2900  0.0275  0.5106 -1.9650  2998-06-03  0.0011  0.0914  0.2869  2909-01-20 -0.688 12.216 42.415  2998-05-20
 3000  0.2754  0.5068  1.3356  3000-10-01 -0.0505  0.0912 -0.1877  3000-11-30 -5.048  8.330 -15.550  3000-10-23
Seasons, all years    0.052  12.801 -55.911 -1928-03-21
Other 8, all years    0.009  12.761 -53.348  0171-05-22
```

</details>

<details>
<summary>D64</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.1661 -0.8602 -1548-01-11  0.0000  0.0451 -0.1601  0835-12-04  0.023  4.040 18.056  0426-09-23
-2000 -0.0007  0.1578 -0.6457 -1942-09-05  0.0004  0.0421  0.1435 -1944-08-10  0.031  3.793 13.000 -1942-08-24
-1900 -0.0058  0.1619 -0.7588 -1878-08-30 -0.0006  0.0424  0.1388 -1848-07-01  0.127  3.894 -12.003 -1818-03-21
-1800 -0.0091  0.1607 -0.6907 -1753-08-30 -0.0000  0.0458 -0.1448 -1743-06-21  0.236  3.837 10.932 -1706-08-24
-1700  0.0077  0.1681  0.7613 -1691-11-13  0.0008  0.0480 -0.1575 -1635-07-18 -0.203  4.012 -14.172 -1644-09-23
-1600 -0.0091  0.1731 -0.8602 -1548-01-11 -0.0005  0.0476 -0.1554 -1563-11-07  0.230  4.210 17.942 -1548-01-19
-1500 -0.0037  0.1632 -0.6927 -1436-09-04 -0.0004  0.0452  0.1470 -1429-11-17  0.073  4.138 13.254 -1469-08-24
-1400  0.0043  0.1749 -0.8354 -1390-01-04  0.0006  0.0438 -0.1465 -1329-02-01 -0.095  4.396 16.877 -1390-01-19
-1300 -0.0140  0.1692 -0.8028 -1213-10-01 -0.0003  0.0439 -0.1393 -1288-10-21  0.335  4.151 -17.289 -1202-10-23
-1200  0.0075  0.1695 -0.6998 -1106-01-17 -0.0004  0.0462 -0.1556 -1138-12-20 -0.176  4.108 15.953 -1106-01-18
-1100 -0.0136  0.1739 -0.7132 -1060-12-23  0.0009  0.0465 -0.1475 -1084-11-15  0.321  4.089 16.104 -1060-12-20
-1000 -0.0019  0.1700 -0.6690  -948-01-11 -0.0003  0.0460  0.1497  -901-08-06  0.046  3.962 14.742  -922-09-23
 -900  0.0074  0.1639  0.7403  -807-11-24 -0.0006  0.0452 -0.1360  -838-09-28 -0.187  3.954 -16.078  -807-11-21
 -800 -0.0124  0.1668 -0.7620  -742-09-28  0.0008  0.0440 -0.1487  -778-06-30  0.303  4.153 14.524  -742-09-23
 -700  0.0003  0.1675  0.5799  -669-08-25 -0.0001  0.0449  0.1533  -618-07-12 -0.007  4.179 -14.088  -669-08-24
 -600 -0.0088  0.1657 -0.6091  -505-09-10 -0.0006  0.0451  0.1487  -516-01-29  0.212  4.066 13.116  -585-09-24
 -500  0.0075  0.1669 -0.6810  -459-01-18  0.0007  0.0460 -0.1512  -484-08-21 -0.180  4.119 15.720  -459-01-19
 -400  0.0013  0.1562 -0.5400  -395-12-29 -0.0001  0.0459 -0.1548  -381-02-27 -0.035  3.767 -11.068  -336-02-18
 -300 -0.0225  0.1657  0.6346  -290-02-24 -0.0006  0.0454 -0.1481  -292-07-09  0.558  4.013 -11.958  -290-02-18
 -200  0.0042  0.1691 -0.7979  -175-01-30  0.0006  0.0450 -0.1529  -178-03-06 -0.107  4.107 15.075  -175-01-19
 -100 -0.0010  0.1687 -0.8001  -063-09-17  0.0002  0.0444  0.1492  -067-12-09  0.034  4.045 15.988  -063-09-23
    0  0.0008  0.1590  0.6665  0047-08-05 -0.0007  0.0451  0.1439  0029-09-30 -0.028  3.716 14.617  0050-09-23
  100  0.0142  0.1648  0.6349  0171-11-11  0.0005  0.0459  0.1376  0131-04-19 -0.335  3.964 -12.406  0171-11-22
  200 -0.0257  0.1695 -0.6992  0221-09-28  0.0003  0.0461  0.1425  0232-11-05  0.621  4.189 13.310  0280-04-20
  300  0.0144  0.1644 -0.7280  0379-09-22 -0.0007  0.0454  0.1458  0346-07-31 -0.337  4.133 16.330  0379-09-24
  400 -0.0228  0.1735 -0.7675  0426-09-25  0.0004  0.0444  0.1311  0490-10-26  0.548  4.343 18.056  0426-09-23
  500  0.0017  0.1675 -0.6731  0584-09-18  0.0003  0.0448  0.1458  0550-08-25 -0.036  4.169 14.730  0583-02-18
  600  0.0136  0.1702  0.7001  0682-02-23 -0.0008  0.0449  0.1391  0629-07-05 -0.339  4.057 -12.669  0682-02-18
  700 -0.0073  0.1726 -0.7108  0756-01-17  0.0003  0.0461  0.1475  0731-01-22  0.185  4.010 14.914  0756-01-20
  800  0.0097  0.1758  0.6356  0883-03-12  0.0005  0.0462 -0.1601  0835-12-04 -0.242  4.149 14.140  0892-09-22
  900 -0.0032  0.1640  0.6812  0929-11-24 -0.0007  0.0450 -0.1413  0931-10-24  0.078  3.984 -15.009  0929-11-22
 1000 -0.0220  0.1700 -0.7403  1072-01-23  0.0001  0.0448 -0.1449  1039-12-30  0.533  4.200 16.363  1072-01-20
 1100  0.0114  0.1595  0.5203  1166-05-25  0.0006  0.0443  0.1523  1180-12-01 -0.277  3.966 -12.187  1166-06-22
 1200 -0.0020  0.1682 -0.6866  1274-01-10 -0.0007  0.0452  0.1429  1276-08-14  0.046  4.193 13.969  1275-02-18
 1300  0.0123  0.1606 -0.6687  1388-11-01  0.0000  0.0457 -0.1403  1345-08-10 -0.301  3.892 12.844  1378-09-23
 1400  0.0085  0.1640 -0.7425  1468-10-18  0.0007  0.0456 -0.1444  1495-05-28 -0.211  3.987 15.008  1436-10-23
 1500 -0.0193  0.1548 -0.6284  1514-01-30 -0.0007  0.0453 -0.1476  1596-11-15  0.464  3.816 13.807  1514-04-21
 1600  0.0109  0.1666  0.6283  1655-03-13 -0.0000  0.0444  0.1384  1684-09-06 -0.265  4.024 12.559  1687-10-23
 1700 -0.0168  0.1590 -0.6155  1799-10-05  0.0008  0.0441  0.1412  1780-08-07  0.406  3.745 -10.506  1766-06-21
 1800  0.0068  0.1681  0.6867  1833-03-27 -0.0006  0.0443  0.1409  1882-02-12 -0.160  3.979 -12.222  1813-06-21
 1900  0.0157  0.1625  0.7638  1986-11-30 -0.0001  0.0456 -0.1498  1945-04-18 -0.384  3.912 -14.715  1986-11-22
 2000  0.0020  0.1643  0.6524  2033-11-27  0.0007  0.0462 -0.1447  2082-11-26 -0.045  4.005 12.747  2087-09-22
 2100  0.0018  0.1645 -0.6806  2194-11-05 -0.0004  0.0455 -0.1452  2106-08-05 -0.047  4.135 14.793  2108-06-21
 2200 -0.0153  0.1715 -0.7827  2240-02-17 -0.0003  0.0441 -0.1498  2209-01-30  0.376  4.387 16.646  2240-02-19
 2300 -0.0002  0.1730 -0.6940  2352-11-19  0.0007  0.0427 -0.1454  2305-01-02  0.005  4.242 15.138  2352-11-22
 2400  0.0193  0.1671 -0.6104  2445-02-02 -0.0004  0.0447  0.1419  2427-11-24 -0.465  3.978 13.971  2477-04-19
 2500 -0.0055  0.1666  0.6299  2540-02-17 -0.0005  0.0467 -0.1485  2503-03-25  0.137  3.915 -14.234  2540-01-20
 2600  0.0217  0.1731 -0.7187  2603-11-01  0.0008  0.0474  0.1522  2613-12-09 -0.527  4.073 -13.894  2697-07-21
 2700 -0.0221  0.1594  0.6321  2712-12-18 -0.0002  0.0456  0.1446  2709-10-29  0.540  3.791 11.357  2714-03-21
 2800  0.0102  0.1665  0.6694  2824-01-31 -0.0005  0.0417 -0.1362  2850-07-26 -0.249  4.113 12.440  2840-04-19
 2900  0.0023  0.1500 -0.5841  2971-11-01  0.0007  0.0417  0.1366  2962-04-01 -0.052  3.762 11.895  2900-06-20
 3000  0.0299  0.1091  0.3014  3000-12-23 -0.0413  0.0486 -0.1041  3000-08-26 -1.079  3.554 -7.142  3000-12-22
Seasons, all years    0.051   4.127  18.056  0426-09-23
Other 8, all years    0.009   3.995  17.942 -1548-01-19
```

</details>

<details>
<summary>D96</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.1021 -0.6362  -241-09-30  0.0000  0.0273  0.1089  -882-09-17  0.023  2.483 -10.585  1391-03-20
-2000 -0.0057  0.1051 -0.4485 -1918-09-05 -0.0001  0.0272 -0.0925 -1929-06-06  0.152  2.563 -8.200 -1998-03-22
-1900 -0.0019  0.1042 -0.4539 -1878-08-29  0.0001  0.0275 -0.0924 -1827-12-14  0.031  2.549  9.501 -1830-08-24
-1800  0.0013  0.1012 -0.4875 -1772-08-28 -0.0001  0.0274 -0.0957 -1782-06-28 -0.017  2.459 -9.170 -1704-02-19
-1700 -0.0042  0.1034  0.3945 -1626-03-24 -0.0000  0.0275 -0.0974 -1640-12-19  0.088  2.495  8.558 -1693-08-25
-1600 -0.0064  0.1064 -0.4723 -1595-08-22  0.0001  0.0275  0.0975 -1555-09-01  0.165  2.573  9.964 -1595-08-24
-1500 -0.0062  0.1057 -0.4428 -1489-08-22 -0.0000  0.0275 -0.0938 -1437-12-26  0.137  2.602 -8.896 -1475-06-24
-1400 -0.0021  0.1037 -0.4707 -1392-08-29 -0.0000  0.0276  0.0994 -1352-09-08  0.063  2.550 -8.729 -1326-07-25
-1300  0.0021  0.1027 -0.4427 -1213-10-01  0.0000  0.0272  0.0944 -1272-09-05 -0.056  2.492 -7.933 -1220-07-24
-1200 -0.0019  0.1045 -0.4951 -1153-08-29 -0.0001  0.0277 -0.0975 -1138-12-20  0.056  2.521  9.993 -1153-09-23
-1100 -0.0058  0.1070 -0.4129 -1083-09-04  0.0001  0.0274  0.1006 -1085-09-10  0.134  2.584 -9.285 -1085-02-19
-1000 -0.0049  0.1040 -0.4510  -914-09-25 -0.0000  0.0273 -0.0933  -935-12-28  0.122  2.542  9.537  -914-09-23
 -900 -0.0004  0.1014  0.4059  -884-07-31 -0.0001  0.0275  0.1089  -882-09-17  0.005  2.469  8.095  -816-09-23
 -800 -0.0073  0.1012 -0.5182  -727-09-29  0.0001  0.0274 -0.0932  -778-06-30  0.182  2.484 -9.468  -732-02-18
 -700 -0.0068  0.1016 -0.3737  -695-12-16  0.0000  0.0274  0.0900  -698-08-14  0.168  2.456  8.185  -671-09-23
 -600  0.0047  0.1023 -0.3863  -594-09-03 -0.0000  0.0275 -0.0922  -575-07-07 -0.117  2.450  8.496  -557-09-24
 -500  0.0059  0.1018 -0.4216  -436-09-25 -0.0000  0.0275 -0.1060  -472-01-13 -0.141  2.498  9.702  -436-09-23
 -400 -0.0037  0.0996  0.4314  -378-03-07 -0.0000  0.0272  0.0888  -324-09-02  0.087  2.457  9.541  -338-09-23
 -300 -0.0181  0.1032 -0.6362  -241-09-30  0.0000  0.0274 -0.0932  -205-01-14  0.448  2.514  9.205  -209-09-23
 -200 -0.0075  0.1048 -0.4473  -152-09-09  0.0000  0.0274  0.0918  -162-01-18  0.178  2.525 -10.433  -113-02-18
 -100  0.0022  0.1059 -0.4522  -055-09-16  0.0000  0.0272  0.0980  -067-12-09 -0.047  2.554  8.942  -056-09-23
    0  0.0091  0.1022 -0.4132  0034-09-23 -0.0000  0.0274  0.0997  0082-10-03 -0.234  2.481  9.869  0034-09-23
  100  0.0046  0.1007 -0.3897  0188-01-12 -0.0000  0.0273  0.0925  0178-09-04 -0.102  2.470  8.354  0148-09-23
  200 -0.0052  0.1046  0.4239  0269-03-29 -0.0001  0.0271  0.0919  0281-03-13  0.121  2.553 -9.126  0294-03-20
  300 -0.0077  0.1039  0.4226  0329-02-25  0.0001  0.0275 -0.0931  0331-11-12  0.199  2.515 -8.327  0314-11-22
  400 -0.0121  0.1031 -0.4058  0431-01-12 -0.0000  0.0273  0.0885  0428-04-02  0.285  2.483  9.510  0406-09-23
  500 -0.0021  0.1006 -0.4232  0504-10-01 -0.0000  0.0271 -0.0970  0587-12-31  0.057  2.445  9.985  0520-09-23
  600  0.0037  0.1027 -0.4589  0634-09-23  0.0000  0.0274 -0.1040  0679-02-15 -0.098  2.536 10.498  0634-09-23
  700  0.0102  0.1056 -0.4189  0741-10-10 -0.0000  0.0273  0.1012  0755-10-20 -0.242  2.580  9.094  0759-09-24
  800  0.0046  0.1033  0.4508  0861-03-28  0.0000  0.0272 -0.0941  0855-01-02 -0.114  2.486  8.343  0892-09-22
  900 -0.0061  0.1044 -0.4080  0909-09-16  0.0000  0.0272  0.0915  0930-04-05  0.152  2.529 -8.336  0905-03-20
 1000 -0.0105  0.0993 -0.3923  1006-09-23 -0.0000  0.0273 -0.0932  1058-01-09  0.254  2.413  9.263  1006-09-24
 1100 -0.0085  0.0979 -0.3896  1120-09-22  0.0000  0.0271 -0.0966  1149-02-23  0.209  2.398  8.781  1120-09-23
 1200  0.0071  0.1014  0.4686  1241-03-28 -0.0000  0.0272 -0.1004  1245-01-13 -0.173  2.481  8.083  1299-10-23
 1300  0.0101  0.0996  0.4384  1391-03-21  0.0000  0.0273 -0.0929  1333-01-19 -0.246  2.418 -10.585  1391-03-20
 1400  0.0043  0.0995 -0.4136  1467-10-28  0.0000  0.0270  0.0931  1432-04-05 -0.106  2.408 -9.322  1497-11-21
 1500 -0.0004  0.1001  0.4234  1596-03-08 -0.0001  0.0272 -0.0912  1578-11-05  0.005  2.426 -8.857  1516-03-21
 1600 -0.0058  0.0991  0.4049  1666-03-14  0.0000  0.0271  0.0995  1635-04-12  0.142  2.418  8.627  1617-09-23
 1700 -0.0042  0.1041 -0.4432  1767-10-14  0.0000  0.0271  0.0932  1799-10-04  0.099  2.554 -9.045  1755-03-20
 1800 -0.0048  0.1030  0.4557  1833-03-28 -0.0000  0.0271 -0.0894  1838-03-01  0.122  2.504  8.451  1864-09-22
 1900  0.0125  0.1003  0.4187  1913-03-15  0.0000  0.0271 -0.1028  1926-02-08 -0.308  2.423  7.422  1970-09-23
 2000  0.0078  0.1005  0.4652  2038-03-15 -0.0000  0.0270  0.1000  2002-10-12 -0.187  2.412 -9.194  2096-03-19
 2100  0.0019  0.1035 -0.3979  2121-01-30  0.0000  0.0270 -0.0937  2193-02-08 -0.051  2.527 -8.308  2116-03-20
 2200 -0.0071  0.1011 -0.3881  2290-05-13  0.0000  0.0272 -0.0946  2209-02-11  0.172  2.522  7.830  2227-01-20
 2300 -0.0005  0.1025  0.4699  2392-04-01 -0.0001  0.0270 -0.1032  2396-02-16  0.008  2.477  9.206  2342-09-23
 2400  0.0045  0.0995 -0.4018  2440-10-17  0.0000  0.0271 -0.0993  2412-02-07 -0.107  2.413 -8.978  2413-12-21
 2500  0.0062  0.0977 -0.4202  2528-10-06 -0.0000  0.0270 -0.0951  2580-01-13 -0.151  2.355 -7.535  2598-03-20
 2600  0.0034  0.0992  0.4236  2639-03-05 -0.0000  0.0270  0.0909  2698-06-05 -0.083  2.406  8.351  2695-09-22
 2700 -0.0013  0.0985  0.4296  2712-12-18  0.0001  0.0270  0.0880  2702-12-06  0.034  2.419 -8.951  2746-04-20
 2800  0.0026  0.0984 -0.4031  2882-09-26 -0.0001  0.0270  0.0920  2859-09-22 -0.066  2.412  8.738  2882-10-22
 2900  0.0036  0.0955 -0.3475  2935-10-10  0.0000  0.0269  0.0939  2950-11-07 -0.086  2.302  7.662  2961-09-22
 3000 -0.0051  0.0779 -0.2192  3000-10-23  0.0008  0.0262 -0.0616  3000-08-26  0.494  2.681  5.239  3000-10-23
Seasons, all years    0.052   2.624 -10.585  1391-03-20
Other 8, all years    0.009   2.409 -10.433  -113-02-18
```

</details>

<details>
<summary>D128</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0837 -0.4138  -241-09-30  0.0000  0.0159 -0.0633  2444-02-10  0.023  2.038 -8.244  2488-03-19
-2000 -0.0032  0.0848  0.3109 -1979-02-25 -0.0000  0.0161  0.0557 -1959-04-11  0.085  2.075  6.284 -1940-09-22
-1900 -0.0033  0.0843 -0.3252 -1878-08-29  0.0001  0.0163 -0.0563 -1880-11-30  0.072  2.054  7.025 -1807-09-22
-1800 -0.0008  0.0839  0.3766 -1776-03-03 -0.0001  0.0161  0.0578 -1798-09-09  0.030  2.025 -6.736 -1775-03-22
-1700 -0.0056  0.0843  0.3293 -1625-03-15  0.0000  0.0162  0.0533 -1643-09-23  0.126  2.038  7.012 -1693-08-25
-1600 -0.0051  0.0835 -0.3031 -1595-08-22 -0.0000  0.0163  0.0580 -1507-08-24  0.130  2.051  6.845 -1560-08-23
-1500 -0.0036  0.0848 -0.3019 -1432-10-01  0.0000  0.0161 -0.0548 -1437-12-27  0.077  2.077 -6.732 -1441-02-19
-1400  0.0010  0.0853 -0.3252 -1392-08-29  0.0000  0.0163  0.0604 -1352-09-08 -0.016  2.080  6.433 -1342-12-20
-1300 -0.0009  0.0839  0.3576 -1236-03-07 -0.0000  0.0161 -0.0586 -1202-12-25  0.021  2.022  7.258 -1207-08-24
-1200 -0.0091  0.0852 -0.3732 -1135-09-08 -0.0000  0.0162  0.0574 -1117-09-19  0.227  2.054 -7.679 -1183-03-21
-1100 -0.0064  0.0857  0.3291 -1015-03-24  0.0000  0.0161  0.0624 -1085-09-10  0.152  2.086  7.457 -1063-09-23
-1000  0.0004  0.0825 -0.3224  -949-09-23 -0.0001  0.0161 -0.0537  -903-12-18 -0.011  2.033 -7.108  -971-02-18
 -900  0.0047  0.0836  0.3379  -882-03-25  0.0000  0.0161  0.0596  -882-09-18 -0.116  2.044  6.509  -881-05-24
 -800 -0.0066  0.0844 -0.3731  -799-09-15 -0.0000  0.0159 -0.0533  -707-01-13  0.162  2.047 -7.091  -732-02-18
 -700 -0.0097  0.0838  0.3310  -679-03-04  0.0000  0.0162  0.0536  -647-09-15  0.241  2.020 -6.578  -678-03-21
 -600 -0.0015  0.0853  0.3347  -529-03-24  0.0000  0.0160 -0.0536  -585-11-17  0.034  2.066  6.667  -585-09-24
 -500  0.0024  0.0843  0.3463  -457-03-12 -0.0000  0.0162 -0.0542  -472-01-13 -0.054  2.082  7.019  -471-09-23
 -400 -0.0002  0.0833 -0.3369  -391-09-09  0.0000  0.0161  0.0547  -356-09-27 -0.002  2.043 -6.706  -360-02-18
 -300 -0.0114  0.0875 -0.4138  -241-09-30  0.0000  0.0160 -0.0610  -237-01-23  0.284  2.126  7.523  -205-09-23
 -200 -0.0029  0.0846 -0.3384  -188-09-16 -0.0000  0.0161  0.0574  -153-10-06  0.065  2.027 -7.830  -192-03-21
 -100  0.0010  0.0837 -0.3331  -091-09-23  0.0001  0.0159 -0.0533  -082-02-07 -0.017  2.029  7.301  -091-09-24
    0  0.0029  0.0833  0.3725  0029-03-10 -0.0000  0.0161 -0.0587  0014-01-10 -0.080  2.046 -7.875  0047-03-21
  100 -0.0023  0.0830 -0.3497  0112-09-29 -0.0000  0.0159  0.0525  0114-10-07  0.065  2.033  7.404  0148-09-23
  200 -0.0068  0.0842 -0.3549  0245-09-29 -0.0000  0.0160 -0.0533  0249-01-21  0.161  2.051 -7.236  0286-03-21
  300 -0.0008  0.0835  0.3498  0348-03-25  0.0000  0.0160 -0.0567  0393-10-28  0.028  2.017  7.655  0387-09-24
  400 -0.0027  0.0851 -0.3249  0406-09-24  0.0000  0.0159  0.0527  0439-11-29  0.059  2.053  7.805  0406-09-23
  500  0.0012  0.0835  0.3290  0515-03-11 -0.0000  0.0161 -0.0578  0540-01-07 -0.027  2.031  7.545  0520-09-23
  600 -0.0021  0.0842 -0.3630  0688-09-26 -0.0000  0.0159 -0.0568  0679-02-15  0.045  2.078  7.841  0634-09-23
  700  0.0003  0.0863 -0.3909  0741-10-10  0.0000  0.0159 -0.0614  0743-01-15 -0.003  2.119  7.930  0759-09-24
  800 -0.0005  0.0824 -0.3507  0838-09-19 -0.0000  0.0160 -0.0567  0807-01-09  0.013  1.978  7.536  0873-09-22
  900 -0.0036  0.0841  0.3336  0905-03-22  0.0000  0.0158 -0.0574  0978-01-12  0.088  2.041 -8.068  0905-03-20
 1000 -0.0000  0.0826 -0.3432  1006-09-23  0.0000  0.0159 -0.0631  1010-01-16  0.003  2.016  7.871  1006-09-24
 1100  0.0003  0.0819  0.3150  1179-03-25 -0.0000  0.0158 -0.0540  1107-06-21 -0.008  2.014 -7.196  1144-03-20
 1200  0.0037  0.0843  0.3394  1294-03-14  0.0000  0.0159 -0.0545  1245-01-13 -0.085  2.056 -7.746  1258-03-20
 1300 -0.0011  0.0824  0.3173  1391-03-21  0.0000  0.0158 -0.0521  1396-12-18  0.022  2.000 -7.682  1391-03-20
 1400 -0.0026  0.0825 -0.3414  1431-10-07 -0.0000  0.0158  0.0524  1483-05-21  0.067  1.995 -6.190  1497-11-21
 1500  0.0014  0.0850 -0.3460  1546-09-27  0.0000  0.0159 -0.0549  1536-01-28 -0.044  2.063  7.668  1546-10-24
 1600  0.0025  0.0828  0.3306  1666-03-14 -0.0000  0.0157  0.0545  1671-11-11 -0.055  2.017 -6.968  1630-03-20
 1700  0.0039  0.0837 -0.3818  1732-10-10  0.0000  0.0158 -0.0554  1739-02-03 -0.102  2.060 -7.665  1763-03-20
 1800 -0.0058  0.0840 -0.3533  1882-10-03 -0.0000  0.0157 -0.0574  1894-02-17  0.153  2.052  7.773  1864-09-22
 1900  0.0022  0.0825 -0.3423  1917-10-07  0.0000  0.0157 -0.0592  1926-02-08 -0.060  1.990  6.334  1918-10-24
 2000  0.0023  0.0818  0.3435  2056-03-25  0.0000  0.0158  0.0562  2002-10-26 -0.047  1.978 -7.947  2002-03-20
 2100  0.0062  0.0829  0.3244  2135-03-22  0.0000  0.0157 -0.0591  2129-02-15 -0.160  2.011 -7.276  2135-03-21
 2200 -0.0001  0.0826 -0.3379  2271-09-26 -0.0000  0.0158  0.0547  2237-11-06  0.006  2.043  7.153  2271-10-23
 2300  0.0002  0.0833  0.3210  2374-03-22  0.0000  0.0157  0.0589  2325-10-16 -0.013  2.036  7.198  2342-09-23
 2400  0.0015  0.0833  0.3457  2488-03-20  0.0000  0.0157 -0.0633  2444-02-10 -0.030  2.023 -8.244  2488-03-19
 2500  0.0028  0.0825  0.3420  2559-03-18 -0.0000  0.0156  0.0561  2528-10-23 -0.069  1.976  6.664  2589-09-22
 2600  0.0046  0.0824 -0.3022  2678-09-29  0.0000  0.0157 -0.0559  2687-02-02 -0.108  2.011 -5.835  2617-03-20
 2700  0.0024  0.0816  0.3710  2710-03-30 -0.0000  0.0156 -0.0546  2783-01-20 -0.059  2.005 -6.852  2746-04-20
 2800  0.0026  0.0825  0.3574  2896-03-14  0.0000  0.0156 -0.0545  2834-02-21 -0.064  2.026 -7.597  2860-03-19
 2900  0.0012  0.0823 -0.3324  2979-10-03  0.0000  0.0156 -0.0562  2986-01-26 -0.029  1.997  6.621  2953-09-22
 3000  0.0159  0.0693 -0.2001  3000-09-26 -0.0005  0.0141 -0.0332  3000-08-14 -0.077  1.750  3.295  3000-09-22
Seasons, all years    0.005   2.202  -8.244  2488-03-19
Other 8, all years    0.032   1.951   7.668  1546-10-24
```

</details>

<details>
<summary>D160</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0791 -0.3330  -241-09-30  0.0000  0.0088  0.0344 -1846-09-14  0.023  1.927 -7.525  0047-03-21
-2000 -0.0033  0.0807  0.2773 -1961-03-08 -0.0000  0.0090 -0.0303 -1996-05-14  0.090  1.981 -6.023 -1908-03-21
-1900 -0.0029  0.0799  0.2955 -1847-03-07  0.0000  0.0091  0.0344 -1846-09-14  0.062  1.938 -5.661 -1829-02-19
-1800 -0.0020  0.0795  0.2812 -1776-03-04 -0.0000  0.0090 -0.0280 -1793-05-23  0.058  1.922 -5.612 -1775-03-22
-1700 -0.0048  0.0807 -0.2819 -1657-09-16  0.0000  0.0090  0.0304 -1643-09-22  0.107  1.951  6.432 -1693-08-25
-1600 -0.0037  0.0792  0.2824 -1572-02-29 -0.0000  0.0091 -0.0289 -1590-05-31  0.094  1.940 -5.854 -1536-03-21
-1500 -0.0031  0.0799  0.3104 -1440-03-10 -0.0000  0.0089  0.0282 -1467-05-17  0.064  1.955 -6.001 -1422-03-21
-1400 -0.0017  0.0808  0.2858 -1369-03-08  0.0000  0.0091  0.0303 -1304-09-02  0.049  1.977 -5.445 -1312-03-21
-1300 -0.0028  0.0789 -0.2827 -1232-09-29 -0.0000  0.0088  0.0292 -1288-08-30  0.066  1.903  6.087 -1207-08-24
-1200 -0.0059  0.0803 -0.3185 -1153-09-25 -0.0000  0.0090  0.0287 -1101-09-11  0.150  1.939  6.440 -1153-09-23
-1100 -0.0029  0.0804  0.2851 -1086-03-01  0.0000  0.0089  0.0311 -1085-09-08  0.066  1.959 -6.641 -1050-03-21
-1000 -0.0029  0.0782 -0.2926  -967-09-12 -0.0000  0.0088  0.0293  -946-10-16  0.069  1.931  5.883  -949-09-23
 -900 -0.0006  0.0795  0.2941  -883-03-07  0.0000  0.0089  0.0292  -882-09-17  0.011  1.942  5.939  -877-05-24
 -800 -0.0042  0.0799 -0.3042  -799-09-15  0.0000  0.0087 -0.0268  -722-09-16  0.104  1.938 -5.703  -715-07-24
 -700 -0.0040  0.0790  0.2934  -696-03-11 -0.0000  0.0090  0.0304  -695-10-18  0.101  1.910 -6.476  -678-03-21
 -600 -0.0029  0.0800  0.3058  -511-03-07  0.0000  0.0089 -0.0267  -596-12-04  0.067  1.936 -6.507  -564-03-21
 -500 -0.0035  0.0792 -0.2950  -427-09-15 -0.0000  0.0089  0.0328  -492-10-26  0.091  1.954 -6.063  -458-03-21
 -400  0.0006  0.0786 -0.2975  -352-09-11  0.0000  0.0088  0.0299  -365-01-11 -0.021  1.928 -5.871  -321-03-21
 -300 -0.0049  0.0804 -0.3330  -241-09-30 -0.0000  0.0088 -0.0298  -237-01-22  0.127  1.953  6.701  -209-09-23
 -200 -0.0027  0.0800 -0.3096  -109-09-12 -0.0000  0.0089 -0.0292  -174-12-30  0.060  1.918 -7.266  -192-03-21
 -100 -0.0040  0.0793 -0.3148  -091-09-23  0.0000  0.0089  0.0265  -033-11-13  0.103  1.922  6.911  -091-09-24
    0  0.0008  0.0794  0.3060  0065-03-31 -0.0000  0.0088 -0.0301  0014-01-11 -0.028  1.948 -7.525  0047-03-21
  100  0.0011  0.0790 -0.3015  0148-09-22 -0.0000  0.0088  0.0289  0114-10-05 -0.020  1.937  6.730  0148-09-23
  200 -0.0058  0.0802 -0.3251  0298-09-15  0.0000  0.0088 -0.0282  0249-01-21  0.137  1.956  6.070  0281-09-23
  300 -0.0024  0.0789  0.2968  0348-03-25 -0.0000  0.0088 -0.0320  0336-12-31  0.068  1.906  6.022  0387-09-24
  400 -0.0036  0.0801  0.3041  0401-03-11  0.0000  0.0088  0.0284  0456-10-31  0.081  1.930 -6.924  0400-03-20
  500  0.0034  0.0789  0.2937  0533-03-21 -0.0000  0.0088 -0.0322  0588-01-01 -0.079  1.920 -7.190  0533-03-20
  600 -0.0014  0.0790 -0.3017  0634-09-22 -0.0000  0.0088 -0.0276  0604-01-01  0.030  1.953  6.771  0630-09-23
  700 -0.0012  0.0805  0.3220  0737-03-18  0.0000  0.0087 -0.0327  0743-01-17  0.032  1.974  6.491  0763-09-24
  800 -0.0026  0.0779 -0.2907  0820-10-05 -0.0000  0.0088 -0.0292  0807-01-08  0.064  1.867  6.572  0892-09-22
  900 -0.0020  0.0790 -0.2916  0971-09-19  0.0000  0.0088 -0.0288  0994-01-18  0.049  1.920 -7.003  0905-03-20
 1000  0.0031  0.0791  0.2920  1055-03-15  0.0000  0.0087 -0.0303  1010-01-17 -0.072  1.926  6.282  1006-09-24
 1100 -0.0003  0.0776  0.2960  1144-03-22 -0.0000  0.0088 -0.0287  1192-06-24  0.004  1.906 -6.953  1144-03-20
 1200 -0.0003  0.0801  0.2991  1277-03-21  0.0000  0.0087  0.0311  1268-12-08  0.012  1.960 -6.922  1277-03-20
 1300 -0.0021  0.0782  0.2863  1391-03-21  0.0000  0.0088  0.0273  1370-12-07  0.047  1.892 -6.909  1391-03-20
 1400  0.0013  0.0783  0.3302  1462-03-18 -0.0000  0.0086  0.0281  1434-11-30 -0.029  1.899  5.825  1488-09-22
 1500  0.0028  0.0795 -0.3186  1546-09-27  0.0000  0.0087  0.0265  1500-11-05 -0.078  1.933  6.456  1546-10-24
 1600 -0.0007  0.0780 -0.3028  1653-10-13 -0.0000  0.0087  0.0279  1671-11-11  0.022  1.898  7.037  1621-09-22
 1700  0.0016  0.0788 -0.3091  1732-10-10  0.0000  0.0087  0.0291  1703-11-14 -0.046  1.936  6.591  1750-09-23
 1800 -0.0021  0.0790 -0.2958  1864-09-22  0.0000  0.0087  0.0293  1878-01-23  0.062  1.932  6.998  1864-09-22
 1900  0.0045  0.0784 -0.2942  1953-09-30 -0.0000  0.0086 -0.0287  1926-02-09 -0.117  1.895  5.972  1989-09-23
 2000  0.0004  0.0779  0.2896  2056-03-25  0.0000  0.0087 -0.0305  2054-01-01 -0.003  1.890 -6.410  2002-03-20
 2100  0.0029  0.0786  0.2946  2152-03-14 -0.0000  0.0087 -0.0325  2177-02-09 -0.079  1.900 -6.394  2116-03-20
 2200  0.0008  0.0779 -0.2896  2218-09-13 -0.0000  0.0087 -0.0287  2225-01-26 -0.015  1.927  6.555  2236-09-22
 2300  0.0022  0.0789  0.2996  2374-03-22  0.0000  0.0087 -0.0302  2380-02-19 -0.060  1.931 -6.631  2374-03-20
 2400  0.0018  0.0788 -0.2840  2493-10-03 -0.0000  0.0086 -0.0316  2444-02-09 -0.039  1.908  6.911  2475-09-22
 2500  0.0017  0.0776  0.2937  2577-03-28 -0.0000  0.0086 -0.0276  2508-01-16 -0.045  1.868  6.202  2585-09-22
 2600  0.0038  0.0783 -0.2886  2661-10-07  0.0000  0.0087 -0.0285  2615-02-16 -0.090  1.911  6.082  2608-09-22
 2700  0.0026  0.0779  0.3136  2710-03-30 -0.0000  0.0086 -0.0293  2711-01-26 -0.064  1.912  6.352  2718-09-23
 2800  0.0025  0.0780  0.2932  2896-03-14  0.0000  0.0087  0.0301  2858-01-16 -0.062  1.915  6.882  2847-09-22
 2900  0.0021  0.0782 -0.2753  2979-10-03 -0.0000  0.0086 -0.0300  2986-01-28 -0.050  1.901  5.888  2957-09-22
 3000  0.0055  0.0740 -0.2319  3000-09-25 -0.0003  0.0077 -0.0178  3000-07-20  0.140  2.018  4.118  3000-09-22
Seasons, all years    0.005   2.102  -7.525  0047-03-21
Other 8, all years    0.032   1.834   6.456  1546-10-24
```

</details>

<details>
<summary>D192</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0776  0.2996  0047-03-21  0.0000  0.0068  0.0287 -1846-09-14  0.023  1.891 -7.435  0047-03-21
-2000 -0.0031  0.0796  0.2734 -1944-02-28 -0.0000  0.0072  0.0251 -1915-05-21  0.083  1.957 -5.894 -1908-03-21
-1900 -0.0026  0.0785  0.2745 -1847-03-07  0.0000  0.0072  0.0287 -1846-09-14  0.055  1.903 -5.394 -1829-02-19
-1800 -0.0030  0.0783 -0.2671 -1750-09-09 -0.0000  0.0072 -0.0258 -1787-11-29  0.084  1.891 -5.448 -1775-03-22
-1700 -0.0040  0.0787 -0.2886 -1657-09-16  0.0000  0.0071  0.0264 -1643-09-22  0.090  1.899 -5.804 -1665-03-22
-1600 -0.0035  0.0777  0.2782 -1572-02-29 -0.0000  0.0072  0.0256 -1595-09-16  0.090  1.907 -5.486 -1590-02-18
-1500 -0.0037  0.0788  0.2791 -1405-03-13 -0.0000  0.0070  0.0239 -1425-12-19  0.078  1.933  5.436 -1435-09-22
-1400 -0.0011  0.0783 -0.2662 -1325-09-22  0.0000  0.0071 -0.0242 -1301-11-28  0.034  1.915  5.978 -1325-09-23
-1300 -0.0039  0.0779 -0.2705 -1264-09-08 -0.0000  0.0069  0.0221 -1271-11-19  0.093  1.878 -6.161 -1293-03-22
-1200 -0.0042  0.0788 -0.2822 -1153-09-25 -0.0000  0.0070 -0.0253 -1146-12-12  0.109  1.900 -5.767 -1183-03-21
-1100 -0.0045  0.0778 -0.2720 -1060-09-04  0.0000  0.0070 -0.0242 -1058-12-05  0.105  1.895 -6.062 -1050-03-21
-1000 -0.0013  0.0776 -0.2816  -967-09-12 -0.0000  0.0069  0.0253  -938-10-09  0.029  1.915 -6.251  -940-03-21
 -900 -0.0026  0.0777  0.2773  -900-03-15  0.0000  0.0069  0.0260  -855-11-07  0.062  1.899 -6.224  -807-03-21
 -800 -0.0026  0.0780 -0.2789  -763-09-08  0.0000  0.0068  0.0238  -735-10-18  0.065  1.893 -5.575  -732-02-18
 -700 -0.0042  0.0782  0.2761  -679-03-04 -0.0000  0.0070 -0.0242  -687-11-18  0.107  1.885 -6.450  -678-03-21
 -600 -0.0036  0.0778  0.2781  -511-03-07  0.0000  0.0069 -0.0226  -538-06-01  0.084  1.885 -6.159  -568-03-21
 -500 -0.0023  0.0777 -0.2839  -427-09-15 -0.0000  0.0069  0.0256  -492-10-26  0.061  1.918 -6.334  -435-03-21
 -400 -0.0014  0.0777 -0.2875  -352-09-11  0.0000  0.0068 -0.0228  -335-06-09  0.027  1.899 -6.233  -325-03-21
 -300 -0.0022  0.0785 -0.2771  -206-10-02 -0.0000  0.0069  0.0251  -209-10-17  0.062  1.910  6.107  -205-09-23
 -200 -0.0050  0.0780 -0.2753  -109-09-12 -0.0000  0.0069 -0.0255  -197-01-07  0.115  1.876 -6.561  -192-03-21
 -100 -0.0030  0.0780 -0.2928  -091-09-23  0.0000  0.0069  0.0271  -006-10-25  0.080  1.888  6.338  -091-09-24
    0  0.0009  0.0775  0.2996  0047-03-21 -0.0000  0.0069 -0.0279  0006-01-15 -0.031  1.899 -7.435  0047-03-21
  100  0.0004  0.0774 -0.2918  0188-09-15 -0.0000  0.0068 -0.0225  0125-12-26 -0.002  1.896  6.207  0148-09-23
  200 -0.0043  0.0791 -0.2902  0223-09-20  0.0000  0.0069  0.0245  0277-10-16  0.098  1.929 -6.600  0290-03-21
  300 -0.0050  0.0772 -0.2873  0316-09-26 -0.0000  0.0068 -0.0269  0336-12-31  0.131  1.866  6.095  0391-09-23
  400 -0.0007  0.0781 -0.2754  0485-09-19  0.0000  0.0069 -0.0275  0408-12-16  0.012  1.882  6.152  0410-09-23
  500  0.0016  0.0778  0.2994  0533-03-21 -0.0000  0.0068  0.0256  0528-10-18 -0.036  1.892 -7.330  0533-03-20
  600 -0.0006  0.0771 -0.2858  0630-09-23 -0.0000  0.0068 -0.0234  0659-12-20  0.010  1.905  6.590  0653-09-23
  700 -0.0024  0.0787  0.2952  0737-03-18  0.0000  0.0068 -0.0248  0743-01-17  0.062  1.931  6.415  0763-09-24
  800 -0.0018  0.0769  0.2926  0812-03-14 -0.0000  0.0068 -0.0242  0815-01-03  0.045  1.847  5.883  0892-09-22
  900 -0.0008  0.0773  0.2715  0976-03-18  0.0000  0.0068 -0.0258  0986-01-25  0.018  1.877 -6.410  0905-03-20
 1000  0.0007  0.0778  0.2976  1055-03-15  0.0000  0.0068 -0.0242  1018-01-12 -0.014  1.890  6.420  1025-09-23
 1100  0.0016  0.0768  0.2839  1109-03-19 -0.0000  0.0068 -0.0231  1145-12-19 -0.041  1.891 -6.596  1144-03-20
 1200 -0.0017  0.0778  0.2849  1294-03-14  0.0000  0.0067 -0.0237  1293-01-06  0.045  1.907  6.106  1264-09-22
 1300 -0.0005  0.0768  0.2770  1352-03-18  0.0000  0.0068 -0.0230  1317-01-08  0.008  1.856 -6.636  1387-03-20
 1400  0.0001  0.0774  0.2894  1462-03-18 -0.0000  0.0067 -0.0247  1440-02-09  0.002  1.877  5.990  1488-09-22
 1500  0.0026  0.0774 -0.2851  1546-09-27  0.0000  0.0068 -0.0258  1592-01-05 -0.072  1.880 -6.387  1520-03-20
 1600  0.0009  0.0767  0.2812  1684-03-24 -0.0000  0.0067 -0.0238  1643-02-17 -0.015  1.867  6.796  1621-09-22
 1700 -0.0004  0.0773  0.2704  1798-03-24  0.0000  0.0067 -0.0250  1715-02-03  0.002  1.903  6.585  1750-09-23
 1800  0.0000  0.0767  0.2814  1870-03-12  0.0000  0.0067 -0.0233  1844-06-21  0.010  1.877  6.232  1864-09-22
 1900  0.0024  0.0771 -0.2756  1953-09-30 -0.0000  0.0066 -0.0253  1998-01-24 -0.065  1.861  6.299  1993-09-23
 2000  0.0021  0.0769  0.2806  2002-03-22  0.0000  0.0067 -0.0233  2046-01-18 -0.043  1.864 -6.452  2002-03-20
 2100  0.0019  0.0768 -0.2708  2121-10-03 -0.0000  0.0067 -0.0258  2129-02-16 -0.056  1.859  6.285  2103-09-23
 2200  0.0015  0.0767 -0.2665  2289-10-06 -0.0000  0.0067 -0.0259  2201-02-03 -0.032  1.895  6.328  2236-09-22
 2300  0.0013  0.0771 -0.2639  2346-09-23  0.0000  0.0066  0.0233  2372-01-18 -0.038  1.888  6.438  2346-09-23
 2400  0.0025  0.0771  0.2741  2413-03-24 -0.0000  0.0066 -0.0240  2452-02-05 -0.055  1.870  6.578  2475-09-22
 2500  0.0019  0.0765  0.2753  2559-03-18 -0.0000  0.0066 -0.0232  2508-01-17 -0.050  1.843  6.236  2585-09-22
 2600  0.0033  0.0772  0.2872  2635-04-02  0.0000  0.0067 -0.0248  2687-02-02 -0.077  1.883 -6.439  2617-03-20
 2700  0.0028  0.0767  0.2802  2710-03-30 -0.0000  0.0067 -0.0247  2735-01-27 -0.070  1.880  6.495  2718-09-23
 2800  0.0019  0.0767  0.2818  2839-03-29  0.0000  0.0066  0.0224  2898-01-15 -0.046  1.885  6.580  2847-09-22
 2900  0.0028  0.0776  0.2760  2953-03-28 -0.0000  0.0067 -0.0240  2930-02-09 -0.069  1.882  6.124  2957-09-22
 3000  0.0042  0.0711 -0.2189  3000-09-26 -0.0002  0.0063  0.0158  3000-01-14  0.156  2.176  3.723  3000-09-22
Seasons, all years    0.006   2.069  -7.435  0047-03-21
Other 8, all years    0.031   1.795   6.025  1282-05-21
```

</details>

<details>
<summary>D224</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0772  0.2975  0569-03-14 -0.0000  0.0032  0.0189 -1846-09-14  0.023  1.879 -6.943  0533-03-20
-2000 -0.0031  0.0791  0.2717 -1944-02-28 -0.0000  0.0038  0.0152 -1918-10-04  0.085  1.947 -5.692 -1908-03-21
-1900 -0.0026  0.0781  0.2598 -1847-03-07  0.0000  0.0038  0.0189 -1846-09-14  0.054  1.894 -5.632 -1829-02-19
-1800 -0.0031  0.0778  0.2598 -1758-03-14 -0.0000  0.0035  0.0141 -1790-08-27  0.086  1.881 -5.300 -1775-03-22
-1700 -0.0039  0.0784 -0.2750 -1657-09-16  0.0000  0.0035  0.0148 -1643-09-22  0.085  1.891 -6.002 -1665-03-22
-1600 -0.0037  0.0773  0.2648 -1572-02-29 -0.0000  0.0035  0.0172 -1595-09-15  0.094  1.899  5.401 -1564-09-22
-1500 -0.0034  0.0782  0.2753 -1404-03-03 -0.0000  0.0034  0.0135 -1416-10-02  0.072  1.918 -5.603 -1422-03-21
-1400 -0.0012  0.0777  0.2720 -1311-03-11  0.0000  0.0034  0.0155 -1344-09-15  0.037  1.900  6.042 -1325-09-23
-1300 -0.0036  0.0773 -0.2725 -1246-09-19 -0.0000  0.0032  0.0131 -1249-02-19  0.086  1.865 -5.947 -1293-03-22
-1200 -0.0044  0.0782 -0.2725 -1135-09-08 -0.0000  0.0032  0.0144 -1109-09-22  0.112  1.884 -5.732 -1183-03-21
-1100 -0.0044  0.0775 -0.2676 -1060-09-04  0.0000  0.0032  0.0146 -1085-09-08  0.104  1.886 -6.082 -1050-03-21
-1000 -0.0014  0.0772  0.2635  -918-03-04 -0.0000  0.0032  0.0152  -906-09-30  0.034  1.904 -6.118  -940-03-21
 -900 -0.0026  0.0771  0.2689  -825-03-11  0.0000  0.0031  0.0135  -858-09-17  0.061  1.887 -6.018  -807-03-21
 -800 -0.0029  0.0775 -0.2766  -799-09-15  0.0000  0.0030  0.0129  -786-09-02  0.072  1.878 -5.664  -732-02-18
 -700 -0.0041  0.0777  0.2653  -679-03-04 -0.0000  0.0031  0.0138  -623-09-21  0.102  1.870 -6.432  -678-03-21
 -600 -0.0037  0.0772  0.2696  -582-03-11  0.0000  0.0031  0.0138  -575-09-14  0.087  1.872 -5.952  -568-03-21
 -500 -0.0021  0.0772 -0.2832  -427-09-15 -0.0000  0.0031  0.0160  -492-10-25  0.056  1.905 -6.507  -435-03-21
 -400 -0.0014  0.0771 -0.2781  -352-09-11  0.0000  0.0030  0.0130  -396-09-14  0.028  1.886 -6.071  -325-03-21
 -300 -0.0019  0.0779 -0.2819  -241-09-29 -0.0000  0.0030  0.0141  -209-10-16  0.055  1.896  5.881  -205-09-23
 -200 -0.0051  0.0774 -0.2713  -109-09-12 -0.0000  0.0031  0.0127  -113-09-15  0.119  1.864 -6.561  -192-03-21
 -100 -0.0029  0.0775 -0.2823  -091-09-23  0.0000  0.0031  0.0149  -006-10-24  0.077  1.877  6.238  -095-09-24
    0  0.0007  0.0770  0.2855  0029-03-11 -0.0000  0.0030  0.0149  0042-10-17 -0.026  1.886 -6.937  0047-03-21
  100  0.0006  0.0770  0.2867  0122-03-18 -0.0000  0.0030  0.0140  0197-10-30 -0.006  1.888 -6.131  0180-03-20
  200 -0.0045  0.0784 -0.2833  0223-09-20  0.0000  0.0031 -0.0147  0289-01-07  0.105  1.913 -6.481  0290-03-21
  300 -0.0050  0.0767 -0.2845  0391-09-23 -0.0000  0.0031 -0.0162  0337-01-01  0.132  1.854  6.374  0391-09-23
  400 -0.0008  0.0775 -0.2703  0485-09-19  0.0000  0.0031 -0.0125  0452-01-28  0.014  1.868 -6.097  0419-03-21
  500  0.0017  0.0772  0.2975  0569-03-14 -0.0000  0.0031 -0.0152  0571-12-31 -0.040  1.878 -6.943  0533-03-20
  600 -0.0007  0.0767 -0.2818  0630-09-23 -0.0000  0.0030  0.0128  0600-10-04  0.012  1.897  6.455  0630-09-23
  700 -0.0021  0.0781  0.2858  0737-03-18  0.0000  0.0031  0.0143  0755-10-18  0.053  1.914  6.614  0763-09-24
  800 -0.0019  0.0764 -0.2839  0838-09-19 -0.0000  0.0032 -0.0139  0823-01-01  0.046  1.836  5.965  0873-09-22
  900 -0.0006  0.0769  0.2688  0980-03-17  0.0000  0.0031 -0.0127  0902-12-25  0.016  1.866 -6.272  0905-03-20
 1000  0.0004  0.0773  0.2883  1055-03-15  0.0000  0.0030 -0.0133  1010-01-14 -0.009  1.876  6.375  1006-09-24
 1100  0.0017  0.0764  0.2800  1126-03-12 -0.0000  0.0031 -0.0126  1157-02-09 -0.043  1.882 -6.485  1148-03-20
 1200 -0.0018  0.0773 -0.2784  1228-09-29  0.0000  0.0031  0.0131  1265-10-19  0.048  1.894 -6.016  1277-03-20
 1300 -0.0005  0.0763 -0.2724  1356-10-10  0.0000  0.0031 -0.0127  1309-01-09  0.008  1.843 -6.186  1387-03-20
 1400 -0.0002  0.0769  0.2721  1445-03-25 -0.0000  0.0031 -0.0139  1480-01-28  0.008  1.866  6.189  1488-09-22
 1500  0.0027  0.0769 -0.2746  1546-09-27  0.0000  0.0030 -0.0127  1512-01-20 -0.076  1.867 -6.343  1520-03-20
 1600  0.0008  0.0761 -0.2692  1696-09-18 -0.0000  0.0031  0.0144  1671-11-13 -0.012  1.853  6.375  1621-09-22
 1700 -0.0001  0.0767 -0.2692  1732-09-12  0.0000  0.0031 -0.0139  1723-02-02 -0.006  1.889  6.347  1750-09-23
 1800 -0.0000  0.0763  0.2719  1834-03-19  0.0000  0.0031  0.0117  1878-01-23  0.011  1.867  6.044  1860-09-22
 1900  0.0026  0.0767 -0.2775  1953-09-30 -0.0000  0.0031 -0.0150  1926-02-10 -0.070  1.853  6.369  1993-09-23
 2000  0.0018  0.0766  0.2858  2002-03-22  0.0000  0.0031 -0.0144  2053-12-30 -0.037  1.854 -6.562  2002-03-20
 2100  0.0021  0.0762 -0.2731  2121-10-03 -0.0000  0.0032 -0.0152  2129-02-16 -0.061  1.845  6.042  2103-09-23
 2200  0.0011  0.0762  0.2716  2245-03-21 -0.0000  0.0032 -0.0133  2209-02-01 -0.024  1.884 -6.448  2245-03-20
 2300  0.0015  0.0766 -0.2745  2346-09-23  0.0000  0.0031  0.0132  2300-04-12 -0.043  1.876  6.701  2346-09-23
 2400  0.0022  0.0766  0.2685  2413-03-24 -0.0000  0.0031 -0.0145  2460-02-02 -0.047  1.858  6.340  2475-09-22
 2500  0.0021  0.0761  0.2645  2542-03-25 -0.0000  0.0032  0.0126  2583-04-11 -0.054  1.831  6.339  2585-09-22
 2600  0.0031  0.0769  0.2788  2617-03-22  0.0000  0.0033 -0.0144  2695-02-09 -0.073  1.877 -6.317  2617-03-20
 2700  0.0030  0.0763  0.2726  2710-03-30 -0.0000  0.0034  0.0138  2786-04-19 -0.074  1.870  6.351  2718-09-23
 2800  0.0017  0.0763 -0.2792  2847-09-23  0.0000  0.0032  0.0122  2834-04-12 -0.041  1.874  6.778  2847-09-22
 2900  0.0030  0.0772  0.2738  2953-03-28 -0.0000  0.0034  0.0130  2989-04-25 -0.073  1.873  5.921  2980-09-21
 3000  0.0066  0.0713 -0.2064  3000-09-26 -0.0005  0.0029  0.0091  3000-08-30  0.105  2.159  3.486  3000-10-23
Seasons, all years    0.006   2.058  -6.943  0533-03-20
Other 8, all years    0.031   1.783  -5.794  0122-02-18
```

</details>

<details>
<summary>D256</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0769 -0.2883  0391-09-23 -0.0000  0.0029  0.0176 -1846-09-14  0.023  1.873 -6.856  0047-03-21
-2000 -0.0032  0.0787  0.2660 -1980-03-06 -0.0000  0.0036  0.0137 -1932-01-05  0.086  1.940 -5.573 -1908-03-21
-1900 -0.0023  0.0781 -0.2628 -1825-09-12  0.0000  0.0036  0.0176 -1846-09-14  0.049  1.894 -5.505 -1829-02-19
-1800 -0.0035  0.0779  0.2657 -1758-03-14 -0.0000  0.0033  0.0127 -1790-08-27  0.095  1.881 -5.479 -1775-03-22
-1700 -0.0037  0.0780 -0.2671 -1657-09-16  0.0000  0.0034  0.0129 -1610-12-24  0.081  1.882 -5.986 -1665-03-22
-1600 -0.0033  0.0772  0.2559 -1572-02-29 -0.0000  0.0032  0.0153 -1595-09-15  0.085  1.899 -5.577 -1590-02-18
-1500 -0.0035  0.0776 -0.2769 -1414-09-15 -0.0000  0.0031  0.0113 -1429-11-19  0.075  1.903 -5.767 -1422-03-21
-1400 -0.0020  0.0779  0.2719 -1311-03-11  0.0000  0.0031 -0.0130 -1301-11-30  0.057  1.904  5.723 -1325-09-23
-1300 -0.0031  0.0771 -0.2685 -1246-09-19 -0.0000  0.0030  0.0138 -1274-12-31  0.075  1.861 -5.859 -1293-03-22
-1200 -0.0039  0.0777 -0.2680 -1135-09-08 -0.0000  0.0030  0.0119 -1109-09-22  0.101  1.877 -5.904 -1179-03-21
-1100 -0.0044  0.0772  0.2613 -1068-03-10  0.0000  0.0029  0.0120 -1061-09-08  0.102  1.880 -6.062 -1050-03-21
-1000 -0.0023  0.0767  0.2644  -993-03-08 -0.0000  0.0029  0.0124  -906-09-30  0.053  1.890 -6.195  -940-03-21
 -900 -0.0023  0.0774  0.2625  -825-03-11  0.0000  0.0029  0.0121  -858-09-17  0.054  1.893 -6.169  -807-03-21
 -800 -0.0025  0.0770 -0.2666  -799-09-15 -0.0000  0.0028  0.0124  -786-09-02  0.062  1.871  5.464  -706-09-22
 -700 -0.0042  0.0772  0.2675  -661-03-15 -0.0000  0.0028  0.0119  -695-10-17  0.105  1.857 -6.145  -678-03-21
 -600 -0.0043  0.0772 -0.2702  -595-09-12  0.0000  0.0028  0.0119  -572-10-31  0.100  1.869 -5.820  -568-03-21
 -500 -0.0015  0.0767 -0.2833  -427-09-15 -0.0000  0.0028  0.0141  -492-10-25  0.040  1.894 -6.408  -435-03-21
 -400 -0.0018  0.0772 -0.2644  -352-09-11  0.0000  0.0029 -0.0120  -400-01-01  0.037  1.893 -6.222  -325-03-21
 -300 -0.0023  0.0773 -0.2716  -259-09-19  0.0000  0.0028  0.0126  -289-11-01  0.064  1.878  5.821  -205-09-23
 -200 -0.0045  0.0772 -0.2690  -109-09-12 -0.0000  0.0028 -0.0107  -161-11-04  0.103  1.856 -6.307  -192-03-21
 -100 -0.0023  0.0775 -0.2814  -091-09-23  0.0000  0.0028  0.0134  -006-10-24  0.062  1.876  6.198  -095-09-24
    0 -0.0005  0.0766  0.2776  0029-03-11 -0.0000  0.0028  0.0130  0042-10-17  0.003  1.878 -6.856  0047-03-21
  100 -0.0000  0.0770  0.2831  0122-03-18 -0.0000  0.0028  0.0123  0197-10-30  0.009  1.888  6.164  0148-09-23
  200 -0.0033  0.0776 -0.2789  0223-09-20  0.0000  0.0028 -0.0129  0249-01-20  0.075  1.892 -6.281  0290-03-21
  300 -0.0042  0.0768 -0.2883  0391-09-23 -0.0000  0.0028 -0.0134  0337-01-01  0.112  1.859  6.466  0391-09-23
  400 -0.0022  0.0774  0.2737  0458-03-24  0.0000  0.0028  0.0109  0491-12-22  0.048  1.868 -6.233  0400-03-20
  500  0.0014  0.0768  0.2824  0569-03-14  0.0000  0.0029 -0.0140  0571-12-31 -0.032  1.867 -6.588  0533-03-20
  600  0.0005  0.0766 -0.2794  0688-09-26 -0.0000  0.0028  0.0122  0694-12-29 -0.017  1.892  6.314  0630-09-23
  700 -0.0022  0.0775  0.2824  0737-03-18  0.0000  0.0028  0.0120  0755-10-18  0.057  1.898  6.438  0763-09-24
  800 -0.0029  0.0767 -0.2834  0838-09-19 -0.0000  0.0029 -0.0132  0823-01-01  0.070  1.847  6.022  0892-09-22
  900 -0.0003  0.0765 -0.2661  0988-09-11  0.0000  0.0028 -0.0119  0902-12-25  0.006  1.854 -6.014  0901-03-21
 1000  0.0012  0.0769  0.2857  1055-03-15  0.0000  0.0028 -0.0116  1010-01-14 -0.026  1.864 -6.361  1015-03-21
 1100  0.0012  0.0763  0.2715  1144-03-22 -0.0000  0.0028  0.0112  1149-03-17 -0.030  1.877 -6.343  1144-03-20
 1200 -0.0020  0.0769 -0.2735  1228-09-29  0.0000  0.0028 -0.0115  1237-01-23  0.053  1.888 -6.086  1277-03-20
 1300 -0.0002  0.0764 -0.2707  1303-09-27  0.0000  0.0028 -0.0114  1352-02-29 -0.000  1.847 -6.258  1387-03-20
 1400  0.0001  0.0762  0.2663  1462-03-18 -0.0000  0.0028 -0.0113  1480-01-28  0.002  1.846  6.183  1488-09-22
 1500  0.0019  0.0767 -0.2735  1546-09-27  0.0000  0.0028  0.0106  1520-02-20 -0.055  1.859 -6.216  1520-03-20
 1600  0.0012  0.0762 -0.2682  1696-09-18 -0.0000  0.0028  0.0125  1671-11-13 -0.022  1.857  6.337  1617-09-23
 1700  0.0005  0.0763  0.2632  1798-03-24 -0.0000  0.0028 -0.0128  1723-02-02 -0.018  1.884  6.298  1750-09-23
 1800 -0.0003  0.0762  0.2681  1834-03-19  0.0000  0.0028  0.0111  1878-01-23  0.018  1.860  6.245  1860-09-22
 1900  0.0021  0.0760 -0.2698  1935-09-20 -0.0000  0.0028 -0.0137  1926-02-10 -0.057  1.832  6.148  1993-09-23
 2000  0.0024  0.0767  0.2781  2002-03-22  0.0000  0.0029 -0.0136  2053-12-30 -0.051  1.858 -6.363  2002-03-20
 2100  0.0022  0.0760 -0.2782  2121-10-03 -0.0000  0.0029 -0.0123  2129-02-16 -0.062  1.846  6.252  2103-09-23
 2200  0.0009  0.0757 -0.2665  2271-09-26 -0.0000  0.0029 -0.0115  2209-02-01 -0.017  1.871  6.406  2232-09-22
 2300  0.0013  0.0766 -0.2685  2346-09-23  0.0000  0.0029  0.0114  2337-02-12 -0.038  1.872  6.554  2346-09-23
 2400  0.0025  0.0761  0.2657  2413-03-24 -0.0000  0.0029 -0.0127  2460-02-02 -0.054  1.843  6.181  2475-09-22
 2500  0.0025  0.0764 -0.2656  2568-09-29 -0.0000  0.0029  0.0119  2583-04-11 -0.063  1.844  6.355  2585-09-22
 2600  0.0028  0.0765  0.2706  2617-03-22  0.0000  0.0030 -0.0128  2695-02-09 -0.065  1.864 -6.105  2617-03-20
 2700  0.0027  0.0760 -0.2688  2771-10-07 -0.0000  0.0032  0.0139  2786-04-19 -0.067  1.862  6.332  2718-09-23
 2800  0.0020  0.0764 -0.2758  2847-09-23  0.0000  0.0031  0.0118  2834-04-12 -0.048  1.875  6.694  2847-09-22
 2900  0.0032  0.0768  0.2677  2989-03-22  0.0000  0.0033 -0.0129  2966-02-01 -0.077  1.866  6.202  2980-09-21
 3000 -0.0042  0.0718 -0.2157  3000-09-26 -0.0010  0.0032  0.0085  3000-08-30  0.367  2.224  3.765  3000-10-23
Seasons, all years    0.006   2.052  -6.856  0047-03-21
Other 8, all years    0.031   1.777  -5.577 -1590-02-18
```

</details>

<details>
<summary>D320</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0768 -0.2838  1228-09-29 -0.0000  0.0020  0.0122 -1846-09-15  0.023  1.870 -6.907  0047-03-21
-2000 -0.0034  0.0786  0.2594 -1980-03-06 -0.0000  0.0029  0.0109 -1939-09-29  0.089  1.938 -5.541 -1908-03-21
-1900 -0.0022  0.0781 -0.2681 -1825-09-12  0.0000  0.0029  0.0122 -1846-09-15  0.046  1.895 -5.503 -1829-02-19
-1800 -0.0034  0.0776  0.2659 -1758-03-14 -0.0000  0.0026 -0.0110 -1747-09-17  0.093  1.874 -5.404 -1775-03-22
-1700 -0.0036  0.0780 -0.2712 -1657-09-16  0.0000  0.0026  0.0109 -1667-10-05  0.080  1.881 -6.042 -1665-03-22
-1600 -0.0034  0.0773  0.2607 -1572-02-29 -0.0000  0.0024 -0.0094 -1565-12-08  0.088  1.901 -5.529 -1590-02-18
-1500 -0.0034  0.0774 -0.2736 -1414-09-15 -0.0000  0.0023  0.0103 -1416-10-04  0.074  1.900 -5.958 -1422-03-21
-1400 -0.0020  0.0777  0.2734 -1311-03-11  0.0000  0.0023  0.0109 -1384-09-26  0.056  1.897  5.590 -1325-09-23
-1300 -0.0032  0.0772 -0.2631 -1246-09-19 -0.0000  0.0021  0.0094 -1273-01-01  0.077  1.862 -5.835 -1293-03-22
-1200 -0.0042  0.0775 -0.2637 -1135-09-08 -0.0000  0.0021  0.0089 -1181-10-03  0.107  1.873 -5.845 -1179-03-21
-1100 -0.0042  0.0771  0.2620 -1068-03-10  0.0000  0.0020  0.0100 -1085-09-09  0.099  1.876 -6.103 -1050-03-21
-1000 -0.0023  0.0767  0.2646  -993-03-08 -0.0000  0.0020  0.0083  -938-10-11  0.053  1.889 -6.121  -940-03-21
 -900 -0.0020  0.0772  0.2592  -825-03-11  0.0000  0.0019  0.0088  -882-09-26  0.048  1.889 -6.246  -807-03-21
 -800 -0.0028  0.0768 -0.2652  -799-09-15 -0.0000  0.0018  0.0085  -786-09-02  0.068  1.866 -5.547  -732-02-18
 -700 -0.0041  0.0771 -0.2657  -670-09-16 -0.0000  0.0018  0.0081  -679-10-03  0.103  1.855 -6.184  -678-03-21
 -600 -0.0041  0.0772 -0.2746  -595-09-12  0.0000  0.0018  0.0080  -540-10-31  0.096  1.867 -5.954  -568-03-21
 -500 -0.0015  0.0766  0.2740  -418-03-14 -0.0000  0.0018  0.0085  -492-10-25  0.041  1.891 -6.397  -435-03-21
 -400 -0.0018  0.0772 -0.2663  -352-09-11  0.0000  0.0019  0.0084  -396-09-24  0.036  1.890 -6.418  -325-03-21
 -300 -0.0026  0.0769 -0.2672  -277-09-09  0.0000  0.0018  0.0083  -289-11-01  0.072  1.870  5.822  -205-09-23
 -200 -0.0043  0.0769 -0.2653  -109-09-12 -0.0000  0.0018  0.0075  -129-09-25  0.099  1.851 -6.422  -192-03-21
 -100 -0.0024  0.0774 -0.2781  -091-09-23  0.0000  0.0019  0.0077  -006-10-24  0.066  1.875 -6.174  -082-03-21
    0 -0.0003  0.0767  0.2783  0047-03-21 -0.0000  0.0018  0.0079  0042-10-17 -0.002  1.879 -6.907  0047-03-21
  100 -0.0005  0.0768  0.2832  0122-03-18 -0.0000  0.0017  0.0077  0197-10-30  0.019  1.886  6.035  0148-09-23
  200 -0.0028  0.0774 -0.2742  0223-09-20  0.0000  0.0018  0.0081  0293-10-17  0.063  1.885 -6.348  0290-03-21
  300 -0.0046  0.0767 -0.2765  0391-09-23 -0.0000  0.0019  0.0085  0316-02-09  0.122  1.858  6.125  0391-09-23
  400 -0.0015  0.0771  0.2686  0494-03-18  0.0000  0.0018 -0.0075  0476-10-23  0.032  1.860 -6.123  0419-03-21
  500  0.0008  0.0768  0.2752  0569-03-14  0.0000  0.0019 -0.0087  0572-01-01 -0.018  1.868 -6.690  0533-03-20
  600  0.0010  0.0766 -0.2746  0688-09-26 -0.0000  0.0019 -0.0075  0611-06-11 -0.028  1.891 -6.275  0662-03-21
  700 -0.0027  0.0773 -0.2764  0763-09-23  0.0000  0.0019  0.0093  0755-10-18  0.068  1.894  6.415  0763-09-24
  800 -0.0025  0.0764  0.2720  0812-03-14 -0.0000  0.0019 -0.0083  0807-01-07  0.061  1.839  6.315  0892-09-22
  900 -0.0009  0.0765 -0.2620  0949-10-06  0.0000  0.0018 -0.0075  0902-12-25  0.021  1.854 -6.148  0905-03-20
 1000  0.0017  0.0767  0.2793  1055-03-15  0.0000  0.0018 -0.0080  1010-01-14 -0.039  1.860 -6.324  1015-03-21
 1100  0.0007  0.0764  0.2723  1109-03-19 -0.0000  0.0019 -0.0080  1153-12-15 -0.018  1.880  6.459  1135-09-24
 1200 -0.0013  0.0768 -0.2838  1228-09-29  0.0000  0.0018 -0.0077  1293-01-05  0.037  1.885 -6.158  1277-03-20
 1300 -0.0008  0.0762 -0.2704  1303-09-27  0.0000  0.0019 -0.0076  1308-12-29  0.014  1.843  6.395  1378-09-23
 1400  0.0005  0.0759 -0.2696  1471-09-30 -0.0000  0.0019  0.0079  1444-11-09 -0.009  1.840  6.098  1488-09-22
 1500  0.0017  0.0766 -0.2728  1546-09-27  0.0000  0.0019 -0.0082  1544-01-07 -0.051  1.857 -6.315  1520-03-20
 1600  0.0015  0.0761 -0.2697  1696-09-18 -0.0000  0.0019 -0.0080  1663-12-18 -0.029  1.855  6.405  1617-09-23
 1700  0.0001  0.0761 -0.2668  1710-09-30 -0.0000  0.0019 -0.0081  1715-01-29 -0.009  1.878  6.300  1750-09-23
 1800 -0.0001  0.0762  0.2705  1834-03-19  0.0000  0.0019  0.0069  1859-01-22  0.014  1.862  6.298  1860-09-22
 1900  0.0018  0.0757  0.2705  1927-03-26 -0.0000  0.0019 -0.0078  1962-12-03 -0.050  1.824  6.190  1993-09-23
 2000  0.0027  0.0766  0.2788  2002-03-22  0.0000  0.0019 -0.0089  2053-12-30 -0.059  1.853 -6.418  2002-03-20
 2100  0.0019  0.0760 -0.2730  2121-10-03 -0.0000  0.0020  0.0077  2169-03-08 -0.056  1.847  6.455  2103-09-23
 2200  0.0008  0.0757  0.2726  2206-03-19 -0.0000  0.0020 -0.0083  2225-01-22 -0.016  1.869  6.315  2232-09-22
 2300  0.0014  0.0763 -0.2755  2346-09-23  0.0000  0.0020 -0.0083  2327-05-13 -0.042  1.865  6.701  2346-09-23
 2400  0.0025  0.0761  0.2643  2449-03-18 -0.0000  0.0020 -0.0087  2460-02-01 -0.055  1.844  6.335  2475-09-22
 2500  0.0026  0.0762 -0.2680  2568-09-29 -0.0000  0.0021  0.0084  2512-12-26 -0.066  1.837  6.079  2585-09-22
 2600  0.0027  0.0765  0.2701  2617-03-22  0.0000  0.0022 -0.0088  2695-01-30 -0.063  1.865  6.074  2608-09-22
 2700  0.0027  0.0758  0.2670  2785-03-25 -0.0000  0.0024 -0.0099  2791-01-16 -0.066  1.856  6.430  2718-09-23
 2800  0.0020  0.0763 -0.2729  2847-09-23  0.0000  0.0023  0.0099  2858-03-30 -0.048  1.873  6.614  2847-09-22
 2900  0.0032  0.0768  0.2704  2989-03-22  0.0000  0.0025  0.0087  2930-03-19 -0.077  1.864  6.077  2957-09-22
 3000 -0.0048  0.0716 -0.2198  3000-09-26 -0.0012  0.0025 -0.0062  3000-05-25  0.375  2.225  3.797  3000-10-23
Seasons, all years    0.006   2.051  -6.907  0047-03-21
Other 8, all years    0.031   1.774  -5.629  0126-02-18
```

</details>

<details>
<summary>D400</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0766  0.2825  0122-03-18 -0.0000  0.0016  0.0101 -1846-09-14  0.023  1.865 -6.859  0047-03-21
-2000 -0.0034  0.0784  0.2583 -1980-03-06 -0.0000  0.0026 -0.0093 -1982-09-20  0.091  1.935 -5.616 -1908-03-21
-1900 -0.0021  0.0779 -0.2652 -1825-09-12  0.0000  0.0026  0.0101 -1846-09-14  0.045  1.888 -5.387 -1829-02-19
-1800 -0.0033  0.0774  0.2618 -1758-03-14 -0.0000  0.0023 -0.0090 -1747-09-17  0.091  1.866 -5.346 -1775-03-22
-1700 -0.0038  0.0778  0.2691 -1683-03-11  0.0000  0.0022  0.0090 -1666-12-20  0.085  1.875 -5.981 -1665-03-22
-1600 -0.0035  0.0771  0.2584 -1572-02-29 -0.0000  0.0020  0.0084 -1531-08-25  0.089  1.899 -5.554 -1590-02-18
-1500 -0.0032  0.0771 -0.2725 -1414-09-15 -0.0000  0.0019  0.0080 -1440-10-10  0.069  1.897 -5.881 -1422-03-21
-1400 -0.0019  0.0775  0.2715 -1311-03-11  0.0000  0.0018  0.0079 -1384-09-26  0.054  1.891 -5.697 -1347-02-18
-1300 -0.0033  0.0770 -0.2602 -1246-09-19 -0.0000  0.0017  0.0077 -1213-10-17  0.080  1.855 -5.888 -1293-03-22
-1200 -0.0043  0.0773 -0.2616 -1117-09-19  0.0000  0.0016  0.0075 -1141-10-03  0.110  1.864 -5.889 -1179-03-21
-1100 -0.0040  0.0769  0.2610 -1068-03-10  0.0000  0.0015  0.0068 -1085-09-09  0.095  1.871 -6.092 -1050-03-21
-1000 -0.0024  0.0765  0.2643  -993-03-08 -0.0000  0.0014  0.0073  -946-10-17  0.055  1.888 -6.097  -940-03-21
 -900 -0.0019  0.0770 -0.2592  -874-09-19  0.0000  0.0014  0.0070  -882-09-28  0.043  1.886 -6.260  -807-03-21
 -800 -0.0028  0.0767 -0.2644  -799-09-15 -0.0000  0.0013  0.0061  -711-10-15  0.070  1.859  5.508  -710-09-22
 -700 -0.0043  0.0769 -0.2622  -670-09-16 -0.0000  0.0013  0.0064  -679-10-05  0.109  1.845 -6.111  -678-03-21
 -600 -0.0039  0.0769 -0.2702  -595-09-12  0.0000  0.0013  0.0057  -540-10-31  0.090  1.862 -5.991  -568-03-21
 -500 -0.0013  0.0763  0.2708  -418-03-14 -0.0000  0.0013  0.0061  -452-10-11  0.037  1.889 -6.327  -435-03-21
 -400 -0.0019  0.0770 -0.2690  -352-09-11  0.0000  0.0013  0.0059  -380-09-27  0.040  1.887 -6.343  -325-03-21
 -300 -0.0026  0.0767 -0.2641  -277-09-09 -0.0000  0.0013  0.0058  -209-10-16  0.070  1.866  5.793  -205-09-23
 -200 -0.0044  0.0767 -0.2659  -109-09-12 -0.0000  0.0012  0.0056  -153-10-07  0.101  1.842 -6.368  -192-03-21
 -100 -0.0025  0.0772 -0.2730  -020-09-19  0.0000  0.0012  0.0044  -006-10-24  0.066  1.866 -6.193  -082-03-21
    0 -0.0001  0.0764  0.2763  0047-03-21 -0.0000  0.0012  0.0046  0058-01-09 -0.007  1.875 -6.859  0047-03-21
  100 -0.0004  0.0766  0.2825  0122-03-18 -0.0000  0.0013  0.0047  0197-10-30  0.019  1.884 -5.968  0180-03-20
  200 -0.0031  0.0772 -0.2724  0223-09-20  0.0000  0.0012 -0.0046  0249-01-20  0.071  1.881 -6.352  0290-03-21
  300 -0.0045  0.0765 -0.2725  0316-09-26 -0.0000  0.0013 -0.0058  0337-01-02  0.118  1.849  5.959  0391-09-23
  400 -0.0015  0.0769  0.2699  0476-03-07  0.0000  0.0013 -0.0047  0476-10-22  0.030  1.853 -6.102  0400-03-20
  500  0.0008  0.0766  0.2757  0569-03-14  0.0000  0.0013 -0.0051  0588-01-02 -0.016  1.862 -6.701  0533-03-20
  600  0.0011  0.0764 -0.2716  0688-09-26 -0.0000  0.0013 -0.0046  0604-02-15 -0.033  1.889 -6.270  0662-03-21
  700 -0.0030  0.0771 -0.2752  0763-09-23  0.0000  0.0013  0.0055  0755-10-17  0.075  1.892  6.383  0763-09-24
  800 -0.0025  0.0761  0.2779  0812-03-14 -0.0000  0.0014 -0.0057  0807-01-06  0.062  1.833  6.283  0892-09-22
  900 -0.0006  0.0763 -0.2629  0949-10-06  0.0000  0.0013  0.0050  0914-08-08  0.015  1.845 -6.102  0905-03-20
 1000  0.0016  0.0765  0.2778  1055-03-15  0.0000  0.0013 -0.0061  1074-01-01 -0.037  1.851 -6.395  1015-03-21
 1100  0.0006  0.0761  0.2724  1109-03-19 -0.0000  0.0013 -0.0049  1104-05-01 -0.016  1.877  6.460  1135-09-24
 1200 -0.0013  0.0766 -0.2791  1228-09-29  0.0000  0.0013 -0.0051  1237-01-21  0.037  1.884 -6.149  1277-03-20
 1300 -0.0008  0.0760 -0.2687  1303-09-27  0.0000  0.0013  0.0050  1391-04-15  0.015  1.839  6.387  1378-09-23
 1400  0.0006  0.0757 -0.2711  1471-09-30 -0.0000  0.0013 -0.0058  1480-01-28 -0.010  1.833  6.125  1488-09-22
 1500  0.0019  0.0764  0.2706  1555-03-25  0.0000  0.0013 -0.0051  1544-01-08 -0.056  1.848 -6.266  1520-03-20
 1600  0.0013  0.0759  0.2690  1684-03-24 -0.0000  0.0014 -0.0061  1631-12-19 -0.024  1.848 -6.329  1630-03-20
 1700 -0.0001  0.0759  0.2706  1759-03-22 -0.0000  0.0014 -0.0056  1739-01-21 -0.005  1.875 -6.183  1759-03-20
 1800  0.0001  0.0760  0.2692  1834-03-19  0.0000  0.0014 -0.0056  1834-12-26  0.008  1.860  6.353  1860-09-22
 1900  0.0017  0.0755  0.2725  1927-03-26 -0.0000  0.0014 -0.0055  1959-09-28 -0.049  1.819  6.182  1993-09-23
 2000  0.0028  0.0763  0.2772  2002-03-22  0.0000  0.0014 -0.0062  2050-11-09 -0.060  1.844 -6.386  2002-03-20
 2100  0.0019  0.0758 -0.2734  2121-10-03 -0.0000  0.0015 -0.0064  2199-11-13 -0.055  1.839  6.378  2103-09-23
 2200  0.0007  0.0755  0.2695  2206-03-19 -0.0000  0.0015 -0.0063  2225-01-21 -0.012  1.864  6.329  2232-09-22
 2300  0.0015  0.0761 -0.2725  2346-09-23  0.0000  0.0016  0.0059  2322-10-07 -0.045  1.864  6.626  2346-09-23
 2400  0.0027  0.0759  0.2636  2449-03-18 -0.0000  0.0016  0.0070  2417-01-07 -0.059  1.840  6.242  2475-09-22
 2500  0.0026  0.0760 -0.2700  2568-09-29 -0.0000  0.0017 -0.0062  2536-11-09 -0.066  1.829  6.085  2585-09-22
 2600  0.0025  0.0763  0.2655  2617-03-22  0.0000  0.0018  0.0068  2668-01-09 -0.058  1.856  6.076  2608-09-22
 2700  0.0027  0.0756  0.2653  2785-03-25 -0.0000  0.0019 -0.0082  2790-12-31 -0.067  1.851  6.424  2718-09-23
 2800  0.0020  0.0761 -0.2685  2847-09-23  0.0000  0.0019  0.0075  2866-03-22 -0.050  1.871  6.502  2847-09-22
 2900  0.0031  0.0765  0.2732  2989-03-22  0.0000  0.0022 -0.0076  2983-04-23 -0.074  1.863  6.109  2980-09-21
 3000 -0.0059  0.0718 -0.2216  3000-09-25 -0.0010  0.0020 -0.0052  3000-05-14  0.407  2.235  3.858  3000-10-23
Seasons, all years    0.006   2.045  -6.859  0047-03-21
Other 8, all years    0.031   1.768  -5.697 -1347-02-18
```

</details>

<details>
<summary>D480</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0766  0.2813  0122-03-18 -0.0000  0.0014  0.0095 -1916-01-14  0.023  1.865 -6.819  0047-03-21
-2000 -0.0034  0.0784  0.2572 -1980-03-06 -0.0000  0.0025  0.0095 -1916-01-14  0.091  1.935 -5.539 -1908-03-21
-1900 -0.0022  0.0779 -0.2649 -1825-09-12  0.0000  0.0025  0.0089 -1864-07-08  0.045  1.887 -5.393 -1829-02-19
-1800 -0.0033  0.0774  0.2620 -1758-03-14  0.0000  0.0022  0.0083 -1721-02-09  0.091  1.864 -5.274 -1775-03-22
-1700 -0.0038  0.0778  0.2680 -1683-03-11 -0.0000  0.0021  0.0085 -1666-12-19  0.084  1.875 -5.949 -1665-03-22
-1600 -0.0035  0.0771  0.2571 -1572-02-29  0.0000  0.0019  0.0071 -1512-11-02  0.090  1.899 -5.550 -1590-02-18
-1500 -0.0032  0.0771 -0.2725 -1414-09-15 -0.0000  0.0018  0.0069 -1416-10-06  0.067  1.897 -5.835 -1422-03-21
-1400 -0.0020  0.0774  0.2694 -1311-03-11  0.0000  0.0017  0.0063 -1368-09-29  0.057  1.890 -5.668 -1347-02-18
-1300 -0.0032  0.0770 -0.2608 -1246-09-19  0.0000  0.0016  0.0069 -1213-10-16  0.078  1.854 -5.903 -1293-03-22
-1200 -0.0043  0.0772 -0.2605 -1135-09-08 -0.0000  0.0015  0.0060 -1141-10-03  0.110  1.863 -5.855 -1179-03-21
-1100 -0.0041  0.0769  0.2597 -1068-03-10  0.0000  0.0013 -0.0049 -1018-09-22  0.095  1.872 -6.080 -1050-03-21
-1000 -0.0024  0.0765  0.2637  -993-03-08  0.0000  0.0012  0.0058  -946-10-16  0.056  1.889 -6.143  -940-03-21
 -900 -0.0018  0.0770 -0.2593  -874-09-19 -0.0000  0.0012  0.0052  -882-09-28  0.041  1.886 -6.234  -807-03-21
 -800 -0.0029  0.0767 -0.2629  -799-09-15  0.0000  0.0011  0.0044  -711-10-13  0.071  1.859  5.523  -710-09-22
 -700 -0.0043  0.0768 -0.2618  -670-09-16 -0.0000  0.0011  0.0048  -639-10-04  0.108  1.843 -6.085  -678-03-21
 -600 -0.0039  0.0769 -0.2717  -595-09-12  0.0000  0.0011  0.0040  -559-09-16  0.092  1.862 -6.047  -568-03-21
 -500 -0.0013  0.0764  0.2712  -418-03-14  0.0000  0.0010  0.0046  -452-10-10  0.036  1.889 -6.345  -435-03-21
 -400 -0.0020  0.0770 -0.2682  -352-09-11 -0.0000  0.0011  0.0038  -380-09-28  0.041  1.886 -6.334  -325-03-21
 -300 -0.0026  0.0768 -0.2645  -277-09-09 -0.0000  0.0010  0.0042  -217-10-26  0.070  1.867  5.821  -205-09-23
 -200 -0.0043  0.0766 -0.2650  -109-09-12  0.0000  0.0010 -0.0038  -169-12-04  0.099  1.841 -6.400  -192-03-21
 -100 -0.0025  0.0772 -0.2730  -020-09-19  0.0000  0.0010 -0.0037  -032-08-09  0.068  1.866 -6.220  -082-03-21
    0 -0.0002  0.0764  0.2748  0047-03-21  0.0000  0.0010  0.0037  0025-11-22 -0.006  1.874 -6.819  0047-03-21
  100 -0.0004  0.0766  0.2813  0122-03-18 -0.0000  0.0010  0.0035  0106-10-06  0.018  1.884 -6.016  0180-03-20
  200 -0.0030  0.0772 -0.2734  0223-09-20 -0.0000  0.0010  0.0035  0284-12-10  0.069  1.881 -6.362  0290-03-21
  300 -0.0046  0.0765 -0.2728  0316-09-26  0.0000  0.0011  0.0037  0337-07-23  0.121  1.850  5.924  0391-09-23
  400 -0.0014  0.0769  0.2709  0476-03-07  0.0000  0.0010  0.0035  0432-10-28  0.029  1.853 -6.130  0419-03-21
  500  0.0007  0.0766  0.2749  0569-03-14  0.0000  0.0011 -0.0042  0553-09-02 -0.015  1.861 -6.652  0533-03-20
  600  0.0013  0.0764  0.2709  0644-03-11 -0.0000  0.0011 -0.0037  0610-05-10 -0.036  1.889 -6.275  0662-03-21
  700 -0.0031  0.0771 -0.2743  0763-09-23 -0.0000  0.0011 -0.0040  0792-09-03  0.078  1.891  6.342  0763-09-24
  800 -0.0024  0.0761  0.2800  0812-03-14 -0.0000  0.0012 -0.0043  0880-08-11  0.059  1.834  6.275  0892-09-22
  900 -0.0007  0.0763 -0.2645  0949-10-06  0.0000  0.0011  0.0043  0965-01-30  0.016  1.845 -6.086  0905-03-20
 1000  0.0016  0.0765  0.2750  1055-03-15  0.0000  0.0011 -0.0043  1074-01-01 -0.037  1.852 -6.380  1015-03-21
 1100  0.0005  0.0761  0.2715  1109-03-19 -0.0000  0.0011  0.0045  1196-12-08 -0.015  1.875  6.462  1135-09-24
 1200 -0.0012  0.0766 -0.2758  1228-09-29 -0.0000  0.0011  0.0043  1276-11-07  0.035  1.884 -6.177  1277-03-20
 1300 -0.0009  0.0759 -0.2710  1303-09-27  0.0000  0.0011 -0.0046  1390-10-29  0.017  1.838  6.425  1378-09-23
 1400  0.0006  0.0757 -0.2711  1471-09-30  0.0000  0.0011  0.0047  1431-12-20 -0.010  1.833  6.145  1488-09-22
 1500  0.0020  0.0764  0.2694  1555-03-26  0.0000  0.0011  0.0047  1519-11-28 -0.057  1.849 -6.188  1520-03-20
 1600  0.0013  0.0758  0.2676  1684-03-24 -0.0000  0.0012 -0.0044  1642-10-19 -0.025  1.848 -6.322  1630-03-20
 1700 -0.0001  0.0759  0.2706  1759-03-22 -0.0000  0.0012 -0.0047  1779-01-05 -0.005  1.876 -6.167  1759-03-20
 1800  0.0001  0.0759  0.2666  1834-03-19  0.0000  0.0012  0.0047  1850-10-29  0.010  1.859  6.371  1860-09-22
 1900  0.0018  0.0755  0.2719  1927-03-26  0.0000  0.0012 -0.0059  1956-10-26 -0.051  1.819  6.192  1993-09-23
 2000  0.0028  0.0763  0.2775  2002-03-22 -0.0000  0.0013 -0.0053  2058-10-24 -0.059  1.843 -6.406  2002-03-20
 2100  0.0019  0.0758 -0.2728  2121-10-03 -0.0000  0.0014 -0.0054  2106-10-18 -0.055  1.839  6.373  2103-09-23
 2200  0.0007  0.0755  0.2716  2206-03-19  0.0000  0.0014 -0.0051  2288-12-22 -0.011  1.864  6.385  2232-09-22
 2300  0.0016  0.0761 -0.2706  2346-09-23  0.0000  0.0015  0.0055  2322-10-07 -0.046  1.864  6.577  2346-09-23
 2400  0.0026  0.0758  0.2651  2449-03-18  0.0000  0.0015 -0.0054  2456-11-26 -0.058  1.840  6.291  2475-09-22
 2500  0.0027  0.0760 -0.2717  2568-09-29 -0.0000  0.0015 -0.0056  2552-10-17 -0.068  1.828  6.051  2585-09-22
 2600  0.0024  0.0763  0.2693  2617-03-22 -0.0000  0.0017 -0.0072  2699-11-07 -0.056  1.856  6.071  2608-09-22
 2700  0.0028  0.0756  0.2650  2785-03-25  0.0000  0.0018 -0.0082  2790-12-31 -0.068  1.851  6.389  2718-09-23
 2800  0.0020  0.0761 -0.2669  2847-09-23  0.0000  0.0018 -0.0063  2839-06-11 -0.048  1.871  6.459  2847-09-22
 2900  0.0031  0.0765  0.2741  2989-03-22  0.0000  0.0021 -0.0082  2934-11-04 -0.075  1.862  6.090  2980-09-21
 3000 -0.0058  0.0718 -0.2223  3000-09-26 -0.0007  0.0017 -0.0044  3000-05-16  0.405  2.230  3.864  3000-10-23
Seasons, all years    0.006   2.045  -6.819  0047-03-21
Other 8, all years    0.031   1.768  -5.668 -1347-02-18
```

</details>

<details>
<summary>F192</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0776  0.2996  0047-03-21  0.0000  0.0068  0.0287 -1846-09-14  0.023  1.891 -7.435  0047-03-21
-2000 -0.0031  0.0796  0.2734 -1944-02-28 -0.0000  0.0072  0.0251 -1915-05-21  0.083  1.957 -5.894 -1908-03-21
-1900 -0.0026  0.0785  0.2745 -1847-03-07  0.0000  0.0072  0.0287 -1846-09-14  0.055  1.903 -5.394 -1829-02-19
-1800 -0.0030  0.0783 -0.2671 -1750-09-09 -0.0000  0.0072 -0.0258 -1787-11-29  0.084  1.891 -5.448 -1775-03-22
-1700 -0.0040  0.0787 -0.2886 -1657-09-16  0.0000  0.0071  0.0264 -1643-09-22  0.090  1.899 -5.804 -1665-03-22
-1600 -0.0035  0.0777  0.2782 -1572-02-29 -0.0000  0.0072  0.0256 -1595-09-16  0.090  1.907 -5.486 -1590-02-18
-1500 -0.0037  0.0788  0.2791 -1405-03-13 -0.0000  0.0070  0.0239 -1425-12-19  0.078  1.933  5.436 -1435-09-22
-1400 -0.0011  0.0783 -0.2662 -1325-09-22  0.0000  0.0071 -0.0242 -1301-11-28  0.034  1.915  5.978 -1325-09-23
-1300 -0.0039  0.0779 -0.2705 -1264-09-08 -0.0000  0.0069  0.0221 -1271-11-19  0.093  1.878 -6.161 -1293-03-22
-1200 -0.0042  0.0788 -0.2822 -1153-09-25 -0.0000  0.0070 -0.0253 -1146-12-12  0.109  1.900 -5.767 -1183-03-21
-1100 -0.0045  0.0778 -0.2720 -1060-09-04  0.0000  0.0070 -0.0242 -1058-12-05  0.105  1.895 -6.062 -1050-03-21
-1000 -0.0013  0.0776 -0.2816  -967-09-12 -0.0000  0.0069  0.0253  -938-10-09  0.029  1.915 -6.251  -940-03-21
 -900 -0.0026  0.0777  0.2773  -900-03-15  0.0000  0.0069  0.0260  -855-11-07  0.062  1.899 -6.224  -807-03-21
 -800 -0.0026  0.0780 -0.2789  -763-09-08  0.0000  0.0068  0.0238  -735-10-18  0.065  1.893 -5.575  -732-02-18
 -700 -0.0042  0.0782  0.2761  -679-03-04 -0.0000  0.0070 -0.0242  -687-11-18  0.107  1.885 -6.450  -678-03-21
 -600 -0.0036  0.0778  0.2781  -511-03-07  0.0000  0.0069 -0.0226  -538-06-01  0.084  1.885 -6.159  -568-03-21
 -500 -0.0023  0.0777 -0.2839  -427-09-15 -0.0000  0.0069  0.0256  -492-10-26  0.061  1.918 -6.334  -435-03-21
 -400 -0.0014  0.0777 -0.2875  -352-09-11  0.0000  0.0068 -0.0228  -335-06-09  0.027  1.899 -6.233  -325-03-21
 -300 -0.0022  0.0785 -0.2771  -206-10-02 -0.0000  0.0069  0.0251  -209-10-17  0.062  1.910  6.107  -205-09-23
 -200 -0.0050  0.0780 -0.2753  -109-09-12 -0.0000  0.0069 -0.0255  -197-01-07  0.115  1.876 -6.561  -192-03-21
 -100 -0.0030  0.0780 -0.2928  -091-09-23  0.0000  0.0069  0.0271  -006-10-25  0.080  1.888  6.338  -091-09-24
    0  0.0009  0.0775  0.2996  0047-03-21 -0.0000  0.0069 -0.0279  0006-01-15 -0.031  1.899 -7.435  0047-03-21
  100  0.0004  0.0774 -0.2918  0188-09-15 -0.0000  0.0068 -0.0225  0125-12-26 -0.002  1.896  6.207  0148-09-23
  200 -0.0043  0.0791 -0.2902  0223-09-20  0.0000  0.0069  0.0245  0277-10-16  0.098  1.929 -6.600  0290-03-21
  300 -0.0050  0.0772 -0.2873  0316-09-26 -0.0000  0.0068 -0.0269  0336-12-31  0.131  1.866  6.095  0391-09-23
  400 -0.0007  0.0781 -0.2754  0485-09-19  0.0000  0.0069 -0.0275  0408-12-16  0.012  1.882  6.152  0410-09-23
  500  0.0016  0.0778  0.2994  0533-03-21 -0.0000  0.0068  0.0256  0528-10-18 -0.036  1.892 -7.330  0533-03-20
  600 -0.0006  0.0771 -0.2858  0630-09-23 -0.0000  0.0068 -0.0234  0659-12-20  0.010  1.905  6.590  0653-09-23
  700 -0.0024  0.0787  0.2952  0737-03-18  0.0000  0.0068 -0.0248  0743-01-17  0.062  1.931  6.415  0763-09-24
  800 -0.0018  0.0769  0.2926  0812-03-14 -0.0000  0.0068 -0.0242  0815-01-03  0.045  1.847  5.883  0892-09-22
  900 -0.0008  0.0773  0.2715  0976-03-18  0.0000  0.0068 -0.0258  0986-01-25  0.018  1.877 -6.410  0905-03-20
 1000  0.0007  0.0778  0.2976  1055-03-15  0.0000  0.0068 -0.0242  1018-01-12 -0.014  1.890  6.420  1025-09-23
 1100  0.0016  0.0768  0.2839  1109-03-19 -0.0000  0.0068 -0.0231  1145-12-19 -0.041  1.891 -6.596  1144-03-20
 1200 -0.0017  0.0778  0.2849  1294-03-14  0.0000  0.0067 -0.0237  1293-01-06  0.045  1.907  6.106  1264-09-22
 1300 -0.0005  0.0768  0.2770  1352-03-18  0.0000  0.0068 -0.0230  1317-01-08  0.008  1.856 -6.636  1387-03-20
 1400  0.0001  0.0774  0.2894  1462-03-18 -0.0000  0.0067 -0.0247  1440-02-09  0.002  1.877  5.990  1488-09-22
 1500  0.0026  0.0774 -0.2851  1546-09-27  0.0000  0.0068 -0.0258  1592-01-05 -0.072  1.880 -6.387  1520-03-20
 1600  0.0009  0.0767  0.2812  1684-03-24 -0.0000  0.0067 -0.0238  1643-02-17 -0.015  1.867  6.796  1621-09-22
 1700 -0.0004  0.0773  0.2704  1798-03-24  0.0000  0.0067 -0.0250  1715-02-03  0.002  1.903  6.585  1750-09-23
 1800  0.0000  0.0767  0.2814  1870-03-12  0.0000  0.0067 -0.0233  1844-06-21  0.010  1.877  6.232  1864-09-22
 1900  0.0024  0.0771 -0.2756  1953-09-30 -0.0000  0.0066 -0.0253  1998-01-24 -0.065  1.861  6.299  1993-09-23
 2000  0.0021  0.0769  0.2806  2002-03-22  0.0000  0.0067 -0.0233  2046-01-18 -0.043  1.864 -6.452  2002-03-20
 2100  0.0019  0.0768 -0.2708  2121-10-03 -0.0000  0.0067 -0.0258  2129-02-16 -0.056  1.859  6.285  2103-09-23
 2200  0.0015  0.0767 -0.2665  2289-10-06 -0.0000  0.0067 -0.0259  2201-02-03 -0.032  1.895  6.328  2236-09-22
 2300  0.0013  0.0771 -0.2639  2346-09-23  0.0000  0.0066  0.0233  2372-01-18 -0.038  1.888  6.438  2346-09-23
 2400  0.0025  0.0771  0.2741  2413-03-24 -0.0000  0.0066 -0.0240  2452-02-05 -0.055  1.870  6.578  2475-09-22
 2500  0.0019  0.0765  0.2753  2559-03-18 -0.0000  0.0066 -0.0232  2508-01-17 -0.050  1.843  6.236  2585-09-22
 2600  0.0033  0.0772  0.2872  2635-04-02  0.0000  0.0067 -0.0248  2687-02-02 -0.077  1.883 -6.439  2617-03-20
 2700  0.0028  0.0767  0.2802  2710-03-30 -0.0000  0.0067 -0.0247  2735-01-27 -0.070  1.880  6.495  2718-09-23
 2800  0.0019  0.0767  0.2818  2839-03-29  0.0000  0.0066  0.0224  2898-01-15 -0.046  1.885  6.580  2847-09-22
 2900  0.0028  0.0776  0.2760  2953-03-28 -0.0000  0.0067 -0.0240  2930-02-09 -0.069  1.882  6.124  2957-09-22
 3000  0.0042  0.0711 -0.2189  3000-09-26 -0.0002  0.0063  0.0158  3000-01-14  0.156  2.176  3.723  3000-09-22
Seasons, all years    0.006   2.069  -7.435  0047-03-21
Other 8, all years    0.031   1.795   6.025  1282-05-21
```

</details>

<details>
<summary>F256</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0769 -0.2883  0391-09-23 -0.0000  0.0029  0.0176 -1846-09-14  0.023  1.873 -6.856  0047-03-21
-2000 -0.0032  0.0787  0.2660 -1980-03-06 -0.0000  0.0036  0.0137 -1932-01-05  0.086  1.940 -5.573 -1908-03-21
-1900 -0.0023  0.0781 -0.2628 -1825-09-12  0.0000  0.0036  0.0176 -1846-09-14  0.049  1.894 -5.505 -1829-02-19
-1800 -0.0035  0.0779  0.2657 -1758-03-14 -0.0000  0.0033  0.0127 -1790-08-27  0.095  1.881 -5.479 -1775-03-22
-1700 -0.0037  0.0780 -0.2671 -1657-09-16  0.0000  0.0034  0.0129 -1610-12-24  0.081  1.882 -5.986 -1665-03-22
-1600 -0.0033  0.0772  0.2559 -1572-02-29 -0.0000  0.0032  0.0153 -1595-09-15  0.085  1.899 -5.577 -1590-02-18
-1500 -0.0035  0.0776 -0.2769 -1414-09-15 -0.0000  0.0031  0.0113 -1429-11-19  0.075  1.903 -5.767 -1422-03-21
-1400 -0.0020  0.0779  0.2719 -1311-03-11  0.0000  0.0031 -0.0130 -1301-11-30  0.057  1.904  5.723 -1325-09-23
-1300 -0.0031  0.0771 -0.2685 -1246-09-19 -0.0000  0.0030  0.0138 -1274-12-31  0.075  1.861 -5.859 -1293-03-22
-1200 -0.0039  0.0777 -0.2680 -1135-09-08 -0.0000  0.0030  0.0119 -1109-09-22  0.101  1.877 -5.904 -1179-03-21
-1100 -0.0044  0.0772  0.2613 -1068-03-10  0.0000  0.0029  0.0120 -1061-09-08  0.102  1.880 -6.062 -1050-03-21
-1000 -0.0023  0.0767  0.2644  -993-03-08 -0.0000  0.0029  0.0124  -906-09-30  0.053  1.890 -6.195  -940-03-21
 -900 -0.0023  0.0774  0.2625  -825-03-11  0.0000  0.0029  0.0121  -858-09-17  0.054  1.893 -6.169  -807-03-21
 -800 -0.0025  0.0770 -0.2666  -799-09-15 -0.0000  0.0028  0.0124  -786-09-02  0.062  1.871  5.464  -706-09-22
 -700 -0.0042  0.0772  0.2675  -661-03-15 -0.0000  0.0028  0.0119  -695-10-17  0.105  1.857 -6.145  -678-03-21
 -600 -0.0043  0.0772 -0.2702  -595-09-12  0.0000  0.0028  0.0119  -572-10-31  0.100  1.869 -5.820  -568-03-21
 -500 -0.0015  0.0767 -0.2833  -427-09-15 -0.0000  0.0028  0.0141  -492-10-25  0.040  1.894 -6.408  -435-03-21
 -400 -0.0018  0.0772 -0.2644  -352-09-11  0.0000  0.0029 -0.0120  -400-01-01  0.037  1.893 -6.222  -325-03-21
 -300 -0.0023  0.0773 -0.2716  -259-09-19  0.0000  0.0028  0.0126  -289-11-01  0.064  1.878  5.821  -205-09-23
 -200 -0.0045  0.0772 -0.2690  -109-09-12 -0.0000  0.0028 -0.0107  -161-11-04  0.103  1.856 -6.307  -192-03-21
 -100 -0.0023  0.0775 -0.2814  -091-09-23  0.0000  0.0028  0.0134  -006-10-24  0.062  1.876  6.198  -095-09-24
    0 -0.0005  0.0766  0.2776  0029-03-11 -0.0000  0.0028  0.0130  0042-10-17  0.003  1.878 -6.856  0047-03-21
  100 -0.0000  0.0770  0.2831  0122-03-18 -0.0000  0.0028  0.0123  0197-10-30  0.009  1.888  6.164  0148-09-23
  200 -0.0033  0.0776 -0.2789  0223-09-20  0.0000  0.0028 -0.0129  0249-01-20  0.075  1.892 -6.281  0290-03-21
  300 -0.0042  0.0768 -0.2883  0391-09-23 -0.0000  0.0028 -0.0134  0337-01-01  0.112  1.859  6.466  0391-09-23
  400 -0.0022  0.0774  0.2737  0458-03-24  0.0000  0.0028  0.0109  0491-12-22  0.048  1.868 -6.233  0400-03-20
  500  0.0014  0.0768  0.2824  0569-03-14  0.0000  0.0029 -0.0140  0571-12-31 -0.032  1.867 -6.588  0533-03-20
  600  0.0005  0.0766 -0.2794  0688-09-26 -0.0000  0.0028  0.0122  0694-12-29 -0.017  1.892  6.314  0630-09-23
  700 -0.0022  0.0775  0.2824  0737-03-18  0.0000  0.0028  0.0120  0755-10-18  0.057  1.898  6.438  0763-09-24
  800 -0.0029  0.0767 -0.2834  0838-09-19 -0.0000  0.0029 -0.0132  0823-01-01  0.070  1.847  6.022  0892-09-22
  900 -0.0003  0.0765 -0.2661  0988-09-11  0.0000  0.0028 -0.0119  0902-12-25  0.006  1.854 -6.014  0901-03-21
 1000  0.0012  0.0769  0.2857  1055-03-15  0.0000  0.0028 -0.0116  1010-01-14 -0.026  1.864 -6.361  1015-03-21
 1100  0.0012  0.0763  0.2715  1144-03-22 -0.0000  0.0028  0.0112  1149-03-17 -0.030  1.877 -6.343  1144-03-20
 1200 -0.0020  0.0769 -0.2735  1228-09-29  0.0000  0.0028 -0.0115  1237-01-23  0.053  1.888 -6.086  1277-03-20
 1300 -0.0002  0.0764 -0.2707  1303-09-27  0.0000  0.0028 -0.0114  1352-02-29 -0.000  1.847 -6.258  1387-03-20
 1400  0.0001  0.0762  0.2663  1462-03-18 -0.0000  0.0028 -0.0113  1480-01-28  0.002  1.846  6.183  1488-09-22
 1500  0.0019  0.0767 -0.2735  1546-09-27  0.0000  0.0028  0.0106  1520-02-20 -0.055  1.859 -6.216  1520-03-20
 1600  0.0012  0.0762 -0.2682  1696-09-18 -0.0000  0.0028  0.0125  1671-11-13 -0.022  1.857  6.337  1617-09-23
 1700  0.0005  0.0763  0.2632  1798-03-24 -0.0000  0.0028 -0.0128  1723-02-02 -0.018  1.884  6.298  1750-09-23
 1800 -0.0003  0.0762  0.2681  1834-03-19  0.0000  0.0028  0.0111  1878-01-23  0.018  1.860  6.245  1860-09-22
 1900  0.0021  0.0760 -0.2698  1935-09-20 -0.0000  0.0028 -0.0137  1926-02-10 -0.057  1.832  6.148  1993-09-23
 2000  0.0024  0.0767  0.2781  2002-03-22  0.0000  0.0029 -0.0136  2053-12-30 -0.051  1.858 -6.363  2002-03-20
 2100  0.0022  0.0760 -0.2782  2121-10-03 -0.0000  0.0029 -0.0123  2129-02-16 -0.062  1.846  6.252  2103-09-23
 2200  0.0009  0.0757 -0.2665  2271-09-26 -0.0000  0.0029 -0.0115  2209-02-01 -0.017  1.871  6.406  2232-09-22
 2300  0.0013  0.0766 -0.2685  2346-09-23  0.0000  0.0029  0.0114  2337-02-12 -0.038  1.872  6.554  2346-09-23
 2400  0.0025  0.0761  0.2657  2413-03-24 -0.0000  0.0029 -0.0127  2460-02-02 -0.054  1.843  6.181  2475-09-22
 2500  0.0025  0.0764 -0.2656  2568-09-29 -0.0000  0.0029  0.0119  2583-04-11 -0.063  1.844  6.355  2585-09-22
 2600  0.0028  0.0765  0.2706  2617-03-22  0.0000  0.0030 -0.0128  2695-02-09 -0.065  1.864 -6.105  2617-03-20
 2700  0.0027  0.0760 -0.2688  2771-10-07 -0.0000  0.0032  0.0139  2786-04-19 -0.067  1.862  6.332  2718-09-23
 2800  0.0020  0.0764 -0.2758  2847-09-23  0.0000  0.0031  0.0118  2834-04-12 -0.048  1.875  6.694  2847-09-22
 2900  0.0032  0.0768  0.2677  2989-03-22  0.0000  0.0033 -0.0129  2966-02-01 -0.077  1.866  6.202  2980-09-21
 3000 -0.0042  0.0718 -0.2157  3000-09-26 -0.0010  0.0032  0.0085  3000-08-30  0.367  2.224  3.765  3000-10-23
Seasons, all years    0.006   2.052  -6.856  0047-03-21
Other 8, all years    0.031   1.777  -5.577 -1590-02-18
```

</details>

<details>
<summary>X320</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0766 -0.2789  0838-09-19  0.0000  0.0020  0.0107 -1846-09-14  0.023  1.866 -6.750  0047-03-21
-2000 -0.0029  0.0779  0.2560 -1980-03-06 -0.0000  0.0022  0.0088 -1918-10-05  0.078  1.913 -5.599 -1908-03-21
-1900 -0.0028  0.0775 -0.2510 -1825-09-12  0.0000  0.0021  0.0107 -1846-09-14  0.061  1.885  5.439 -1899-04-22
-1800 -0.0035  0.0773 -0.2561 -1785-09-06 -0.0000  0.0021  0.0085 -1771-11-01  0.095  1.862 -5.366 -1775-03-22
-1700 -0.0036  0.0778 -0.2669 -1657-09-16  0.0000  0.0021  0.0097 -1643-09-21  0.079  1.879 -5.932 -1665-03-22
-1600 -0.0032  0.0771  0.2545 -1572-02-29 -0.0000  0.0021  0.0090 -1595-09-15  0.083  1.896 -5.476 -1590-02-18
-1500 -0.0035  0.0774  0.2650 -1404-03-03 -0.0000  0.0021  0.0079 -1416-10-01  0.075  1.898 -5.847 -1422-03-21
-1400 -0.0022  0.0775  0.2641 -1311-03-11  0.0000  0.0021 -0.0091 -1352-08-17  0.061  1.894  5.345 -1325-09-23
-1300 -0.0030  0.0769 -0.2596 -1210-09-12 -0.0000  0.0021  0.0101 -1274-12-31  0.071  1.853 -5.903 -1293-03-22
-1200 -0.0042  0.0777 -0.2600 -1135-09-08 -0.0000  0.0021 -0.0080 -1180-01-07  0.108  1.877 -5.725 -1183-03-21
-1100 -0.0037  0.0773  0.2604 -1068-03-10  0.0000  0.0021 -0.0096 -1077-10-08  0.087  1.879 -6.327 -1050-03-21
-1000 -0.0028  0.0767  0.2663  -918-03-04 -0.0000  0.0021  0.0088  -962-10-20  0.066  1.891 -5.964  -940-03-21
 -900 -0.0019  0.0774  0.2642  -807-03-21  0.0000  0.0020 -0.0091  -863-12-06  0.044  1.892 -6.497  -807-03-21
 -800 -0.0031  0.0768 -0.2613  -799-09-15 -0.0000  0.0020  0.0098  -786-09-02  0.076  1.864  5.619  -710-09-22
 -700 -0.0039  0.0770 -0.2725  -631-09-18 -0.0000  0.0021  0.0091  -679-10-11  0.098  1.851 -6.059  -678-03-21
 -600 -0.0042  0.0773 -0.2711  -595-09-12  0.0000  0.0020 -0.0085  -580-12-06  0.098  1.872 -6.145  -568-03-21
 -500 -0.0014  0.0765 -0.2722  -427-09-15 -0.0000  0.0021  0.0104  -492-10-25  0.039  1.888 -6.346  -435-03-21
 -400 -0.0017  0.0770  0.2651  -378-03-07  0.0000  0.0020 -0.0085  -310-12-07  0.034  1.888 -6.341  -325-03-21
 -300 -0.0026  0.0768 -0.2685  -224-09-21  0.0000  0.0020  0.0093  -241-10-25  0.071  1.866  5.761  -205-09-23
 -200 -0.0044  0.0769  0.2683  -139-03-07 -0.0000  0.0021 -0.0085  -199-05-07  0.101  1.850 -6.265  -192-03-21
 -100 -0.0024  0.0772 -0.2782  -091-09-23  0.0000  0.0021  0.0102  -006-10-24  0.064  1.871  6.035  -091-09-24
    0 -0.0004  0.0765  0.2753  0029-03-11 -0.0000  0.0021 -0.0088  0074-11-09  0.000  1.872 -6.750  0047-03-21
  100 -0.0002  0.0766 -0.2755  0148-09-22 -0.0000  0.0020  0.0081  0125-09-16  0.013  1.884  6.142  0148-09-23
  200 -0.0032  0.0770 -0.2655  0298-09-15  0.0000  0.0020 -0.0101  0289-01-07  0.072  1.872 -6.355  0290-03-21
  300 -0.0044  0.0763 -0.2760  0391-09-23 -0.0000  0.0021  0.0096  0316-02-09  0.116  1.849  6.107  0391-09-23
  400 -0.0019  0.0770  0.2695  0494-03-18  0.0000  0.0020  0.0086  0491-12-22  0.042  1.858 -6.199  0419-03-21
  500  0.0013  0.0766  0.2752  0569-03-14  0.0000  0.0020 -0.0087  0512-11-15 -0.030  1.862 -6.435  0533-03-20
  600  0.0005  0.0762 -0.2782  0688-09-26 -0.0000  0.0020  0.0083  0631-03-18 -0.018  1.883 -6.476  0662-03-21
  700 -0.0024  0.0771 -0.2787  0763-09-23  0.0000  0.0020  0.0094  0755-10-18  0.060  1.884  6.463  0763-09-24
  800 -0.0027  0.0761 -0.2789  0838-09-19 -0.0000  0.0021 -0.0097  0807-01-06  0.066  1.835  6.148  0892-09-22
  900 -0.0006  0.0763  0.2673  0980-03-17  0.0000  0.0020 -0.0082  0952-06-08  0.013  1.850 -6.298  0905-03-20
 1000  0.0016  0.0766  0.2750  1055-03-15  0.0000  0.0020 -0.0097  1010-01-14 -0.037  1.858  6.208  1006-09-24
 1100  0.0005  0.0760 -0.2708  1174-09-26 -0.0000  0.0020  0.0086  1145-11-26 -0.014  1.871  6.270  1135-09-24
 1200 -0.0013  0.0765 -0.2761  1228-09-29  0.0000  0.0020 -0.0097  1293-01-05  0.037  1.877 -6.035  1277-03-20
 1300 -0.0007  0.0764  0.2700  1312-03-25  0.0000  0.0020 -0.0085  1380-12-17  0.012  1.850  6.510  1378-09-23
 1400  0.0007  0.0760 -0.2664  1413-09-26 -0.0000  0.0020 -0.0087  1440-02-10 -0.013  1.838  5.998  1488-09-22
 1500  0.0015  0.0764 -0.2661  1546-09-27  0.0000  0.0020 -0.0080  1583-12-26 -0.045  1.854 -6.139  1520-03-20
 1600  0.0013  0.0760 -0.2643  1656-09-25 -0.0000  0.0020  0.0088  1611-01-25 -0.026  1.851  6.316  1617-09-23
 1700  0.0001  0.0762 -0.2627  1710-09-30 -0.0000  0.0020 -0.0090  1723-02-02 -0.009  1.881  6.290  1750-09-23
 1800  0.0001  0.0763 -0.2673  1843-10-01  0.0000  0.0020 -0.0078  1865-04-23  0.008  1.862  6.240  1860-09-22
 1900  0.0020  0.0758  0.2652  1927-03-26 -0.0000  0.0020  0.0091  1954-11-14 -0.056  1.827  6.247  1993-09-23
 2000  0.0026  0.0763  0.2692  2002-03-22  0.0000  0.0020 -0.0095  2053-12-30 -0.055  1.846 -6.188  2002-03-20
 2100  0.0019  0.0758  0.2667  2131-03-23 -0.0000  0.0020 -0.0089  2101-12-24 -0.055  1.844  6.399  2103-09-23
 2200  0.0008  0.0758 -0.2719  2289-10-06 -0.0000  0.0020  0.0093  2241-02-24 -0.016  1.870  6.248  2232-09-22
 2300  0.0014  0.0763  0.2750  2374-03-22  0.0000  0.0020  0.0079  2392-11-18 -0.040  1.866  6.426  2346-09-23
 2400  0.0025  0.0758  0.2679  2449-03-18 -0.0000  0.0020 -0.0093  2444-02-08 -0.054  1.836  6.439  2475-09-22
 2500  0.0026  0.0759  0.2681  2542-03-25 -0.0000  0.0020 -0.0090  2532-01-21 -0.065  1.831  5.928  2585-09-22
 2600  0.0028  0.0763  0.2690  2692-03-18  0.0000  0.0020  0.0086  2687-01-10 -0.066  1.860 -5.936  2617-03-20
 2700  0.0024  0.0755  0.2626  2710-03-30 -0.0000  0.0021  0.0087  2728-10-28 -0.058  1.846  6.434  2718-09-23
 2800  0.0021  0.0760 -0.2651  2847-09-23  0.0000  0.0021  0.0080  2840-12-27 -0.052  1.871  6.416  2847-09-22
 2900  0.0032  0.0761  0.2612  2989-03-22 -0.0000  0.0021 -0.0097  2970-01-26 -0.079  1.842  6.070  2957-09-22
 3000  0.0031  0.0692 -0.2019  3000-09-26 -0.0006  0.0022 -0.0061  3000-01-09  0.182  2.174  3.361  3000-10-23
Seasons, all years    0.006   2.047  -6.750  0047-03-21
Other 8, all years    0.031   1.769  -5.578  -732-02-18
```

</details>

<details>
<summary>X400</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0765  0.2776  0569-03-14  0.0000  0.0014  0.0075  -006-10-24  0.023  1.864 -6.666  0047-03-21
-2000 -0.0031  0.0778  0.2581 -1944-02-28 -0.0000  0.0016  0.0063 -1918-10-04  0.083  1.910 -5.556 -1908-03-21
-1900 -0.0026  0.0774 -0.2540 -1825-09-12  0.0000  0.0015  0.0071 -1846-09-15  0.057  1.882  5.411 -1899-04-22
-1800 -0.0034  0.0771  0.2583 -1776-03-04 -0.0000  0.0015 -0.0064 -1792-12-09  0.092  1.858 -5.381 -1775-03-22
-1700 -0.0038  0.0776 -0.2637 -1657-09-16  0.0000  0.0015  0.0066 -1667-10-04  0.084  1.875 -5.920 -1665-03-22
-1600 -0.0032  0.0772  0.2604 -1515-03-13 -0.0000  0.0015 -0.0063 -1587-08-17  0.083  1.898 -5.496 -1536-03-21
-1500 -0.0032  0.0773  0.2633 -1440-03-10 -0.0000  0.0015  0.0069 -1416-10-03  0.069  1.895 -5.829 -1422-03-21
-1400 -0.0022  0.0774  0.2579 -1311-03-11  0.0000  0.0015  0.0066 -1384-09-26  0.060  1.892 -5.363 -1347-02-18
-1300 -0.0031  0.0768 -0.2616 -1210-09-12 -0.0000  0.0015  0.0063 -1273-01-01  0.073  1.853 -5.997 -1293-03-22
-1200 -0.0047  0.0775  0.2588 -1161-03-04  0.0000  0.0015  0.0057 -1171-01-27  0.120  1.873 -5.813 -1183-03-21
-1100 -0.0036  0.0771  0.2615 -1068-03-10  0.0000  0.0014 -0.0066 -1031-12-02  0.085  1.875 -6.369 -1050-03-21
-1000 -0.0025  0.0768  0.2642  -918-03-04 -0.0000  0.0014  0.0063  -962-10-19  0.059  1.894 -5.978  -940-03-21
 -900 -0.0016  0.0773  0.2636  -807-03-21  0.0000  0.0014 -0.0062  -807-10-09  0.038  1.891 -6.483  -807-03-21
 -800 -0.0033  0.0767 -0.2609  -799-09-15 -0.0000  0.0014  0.0063  -786-09-02  0.081  1.861  5.534  -710-09-22
 -700 -0.0040  0.0769 -0.2643  -631-09-18 -0.0000  0.0014  0.0065  -679-10-10  0.101  1.850 -6.118  -678-03-21
 -600 -0.0040  0.0772 -0.2647  -595-09-12  0.0000  0.0014 -0.0059  -555-09-30  0.092  1.869 -6.181  -568-03-21
 -500 -0.0013  0.0764 -0.2690  -427-09-15 -0.0000  0.0014  0.0074  -492-10-25  0.037  1.886 -6.283  -435-03-21
 -400 -0.0017  0.0770  0.2656  -378-03-07  0.0000  0.0014  0.0062  -396-10-01  0.035  1.888 -6.396  -325-03-21
 -300 -0.0028  0.0768 -0.2650  -259-09-19  0.0000  0.0014  0.0064  -241-10-25  0.076  1.864  5.773  -205-09-23
 -200 -0.0045  0.0767  0.2644  -139-03-07 -0.0000  0.0014 -0.0063  -174-12-28  0.104  1.846 -6.199  -196-03-21
 -100 -0.0021  0.0771 -0.2714  -091-09-23  0.0000  0.0015  0.0075  -006-10-24  0.059  1.870 -6.067  -082-03-21
    0 -0.0005  0.0764  0.2710  0029-03-11 -0.0000  0.0014 -0.0064  0062-01-04  0.002  1.870 -6.666  0047-03-21
  100 -0.0003  0.0765 -0.2732  0148-09-22 -0.0000  0.0014  0.0056  0151-07-10  0.015  1.882 -6.088  0180-03-20
  200 -0.0033  0.0769 -0.2651  0298-09-15  0.0000  0.0014  0.0069  0293-10-17  0.075  1.869 -6.449  0290-03-21
  300 -0.0041  0.0763 -0.2717  0391-09-23 -0.0000  0.0014  0.0069  0365-10-05  0.110  1.849  6.010  0391-09-23
  400 -0.0017  0.0768  0.2642  0494-03-18  0.0000  0.0014  0.0056  0469-07-05  0.035  1.853 -6.117  0419-03-21
  500  0.0012  0.0765  0.2776  0569-03-14  0.0000  0.0014 -0.0057  0524-09-18 -0.027  1.860 -6.467  0533-03-20
  600  0.0004  0.0762 -0.2736  0688-09-26 -0.0000  0.0014  0.0056  0602-05-23 -0.015  1.883 -6.478  0662-03-21
  700 -0.0025  0.0769 -0.2722  0763-09-23  0.0000  0.0014  0.0067  0755-10-18  0.063  1.879  6.321  0763-09-24
  800 -0.0027  0.0760 -0.2757  0838-09-19 -0.0000  0.0014 -0.0068  0870-12-23  0.067  1.835  6.215  0892-09-22
  900 -0.0005  0.0763 -0.2636  0931-09-26  0.0000  0.0014  0.0058  0944-07-07  0.013  1.848 -6.272  0905-03-20
 1000  0.0017  0.0765  0.2704  1055-03-15  0.0000  0.0014 -0.0063  1010-01-14 -0.039  1.856 -6.219  1015-03-21
 1100  0.0005  0.0759 -0.2716  1174-09-26 -0.0000  0.0014 -0.0057  1198-10-03 -0.013  1.869  6.372  1135-09-24
 1200 -0.0015  0.0765 -0.2737  1228-09-29  0.0000  0.0014 -0.0069  1293-01-05  0.042  1.876 -6.034  1277-03-20
 1300 -0.0006  0.0762 -0.2677  1378-09-22  0.0000  0.0014 -0.0056  1332-12-25  0.011  1.845  6.446  1378-09-23
 1400  0.0009  0.0759  0.2698  1462-03-18 -0.0000  0.0014 -0.0056  1459-04-10 -0.017  1.837  6.163  1488-09-22
 1500  0.0017  0.0764 -0.2681  1546-09-27  0.0000  0.0014 -0.0054  1544-01-07 -0.050  1.856 -6.122  1520-03-20
 1600  0.0014  0.0759  0.2677  1666-03-15 -0.0000  0.0014 -0.0059  1663-12-18 -0.028  1.849  6.350  1617-09-23
 1700 -0.0003  0.0760  0.2653  1759-03-22 -0.0000  0.0014 -0.0057  1723-02-03 -0.001  1.875  6.247  1750-09-23
 1800 -0.0000  0.0763  0.2696  1834-03-19  0.0000  0.0014 -0.0053  1865-04-23  0.011  1.863  6.300  1860-09-22
 1900  0.0021  0.0757 -0.2667  1953-09-30 -0.0000  0.0014  0.0063  1954-11-13 -0.058  1.824  6.238  1993-09-23
 2000  0.0028  0.0762  0.2697  2002-03-22  0.0000  0.0014 -0.0066  2053-12-30 -0.060  1.843 -6.188  2002-03-20
 2100  0.0017  0.0759 -0.2677  2121-10-03 -0.0000  0.0014  0.0058  2169-03-08 -0.051  1.847  6.328  2103-09-23
 2200  0.0007  0.0757 -0.2688  2289-10-06 -0.0000  0.0014 -0.0061  2220-04-03 -0.012  1.867  6.303  2232-09-22
 2300  0.0016  0.0762  0.2672  2374-03-22  0.0000  0.0014  0.0057  2380-03-19 -0.046  1.863  6.299  2346-09-23
 2400  0.0027  0.0757  0.2697  2449-03-18 -0.0000  0.0014 -0.0064  2444-02-08 -0.059  1.834  6.510  2475-09-22
 2500  0.0025  0.0758  0.2652  2542-03-25 -0.0000  0.0014 -0.0059  2508-01-17 -0.063  1.828  5.892  2585-09-22
 2600  0.0027  0.0761  0.2630  2692-03-18  0.0000  0.0014  0.0062  2679-03-03 -0.063  1.858  5.987  2608-09-22
 2700  0.0023  0.0755  0.2597  2785-03-25 -0.0000  0.0015  0.0060  2727-02-25 -0.057  1.844  6.398  2718-09-23
 2800  0.0024  0.0759 -0.2666  2811-09-30  0.0000  0.0015  0.0059  2866-03-17 -0.058  1.869  6.322  2847-09-22
 2900  0.0030  0.0759  0.2605  2989-03-22 -0.0000  0.0015  0.0068  2963-07-19 -0.073  1.838  6.086  2957-09-22
 3000  0.0008  0.0693 -0.2068  3000-09-26 -0.0005  0.0018 -0.0053  3000-09-20  0.237  2.173  3.450  3000-10-23
Seasons, all years    0.006   2.044  -6.666  0047-03-21
Other 8, all years    0.031   1.767  -5.619  0143-07-24
```

</details>

<details>
<summary>X480</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0763  0.2792  0569-03-14  0.0000  0.0011  0.0058 -1918-10-03  0.023  1.859 -6.581  0047-03-21
-2000 -0.0030  0.0775  0.2541 -1944-02-28 -0.0000  0.0013  0.0058 -1918-10-03  0.081  1.907 -5.678 -1908-03-21
-1900 -0.0027  0.0772  0.2541 -1851-03-07  0.0000  0.0012 -0.0056 -1838-08-17  0.059  1.876  5.390 -1807-09-22
-1800 -0.0034  0.0770  0.2550 -1776-03-04 -0.0000  0.0012 -0.0048 -1792-12-10  0.092  1.850 -5.311 -1775-03-22
-1700 -0.0037  0.0774  0.2603 -1608-03-07  0.0000  0.0012  0.0045 -1667-10-03  0.083  1.869 -5.922 -1665-03-22
-1600 -0.0034  0.0770  0.2599 -1515-03-13 -0.0000  0.0012 -0.0046 -1539-08-09  0.087  1.895 -5.628 -1536-03-21
-1500 -0.0031  0.0770 -0.2597 -1489-09-19 -0.0000  0.0011  0.0053 -1424-10-11  0.066  1.893 -5.838 -1422-03-21
-1400 -0.0022  0.0772  0.2562 -1311-03-11  0.0000  0.0011  0.0049 -1384-09-27  0.062  1.886 -5.399 -1347-02-18
-1300 -0.0031  0.0767 -0.2612 -1210-09-12 -0.0000  0.0011  0.0050 -1251-06-19  0.074  1.846 -5.988 -1293-03-22
-1200 -0.0046  0.0773  0.2597 -1161-03-04  0.0000  0.0011  0.0048 -1173-10-09  0.118  1.864 -5.863 -1183-03-21
-1100 -0.0035  0.0769  0.2594 -1068-03-10  0.0000  0.0011  0.0047 -1085-09-08  0.083  1.871 -6.242 -1050-03-21
-1000 -0.0027  0.0766 -0.2626  -967-09-12 -0.0000  0.0010  0.0050  -978-10-25  0.064  1.893 -5.940  -940-03-21
 -900 -0.0016  0.0771  0.2644  -807-03-21  0.0000  0.0010  0.0041  -898-10-01  0.036  1.888 -6.504  -807-03-21
 -800 -0.0033  0.0765 -0.2618  -799-09-15 -0.0000  0.0010  0.0044  -786-09-01  0.080  1.854 -5.514  -732-02-18
 -700 -0.0041  0.0767 -0.2641  -670-09-16 -0.0000  0.0010  0.0047  -679-10-06  0.103  1.841 -6.023  -678-03-21
 -600 -0.0038  0.0769 -0.2641  -595-09-12  0.0000  0.0010  0.0044  -524-10-25  0.089  1.863 -6.158  -568-03-21
 -500 -0.0014  0.0762 -0.2641  -427-09-15 -0.0000  0.0010  0.0056  -492-10-24  0.039  1.883 -6.239  -435-03-21
 -400 -0.0018  0.0768  0.2624  -378-03-07  0.0000  0.0010  0.0041  -396-09-28  0.038  1.886 -6.361  -325-03-21
 -300 -0.0027  0.0766 -0.2636  -259-09-19  0.0000  0.0010  0.0044  -241-10-25  0.074  1.860  5.827  -205-09-23
 -200 -0.0044  0.0764  0.2637  -139-03-07 -0.0000  0.0010  0.0043  -153-10-07  0.100  1.836 -6.229  -196-03-21
 -100 -0.0024  0.0770 -0.2671  -091-09-23  0.0000  0.0010  0.0047  -006-10-24  0.064  1.862 -6.137  -082-03-21
    0 -0.0004  0.0762  0.2678  0029-03-11 -0.0000  0.0010 -0.0040  0002-09-25 -0.000  1.866 -6.581  0047-03-21
  100 -0.0003  0.0763  0.2710  0197-03-14 -0.0000  0.0010  0.0037  0146-09-18  0.016  1.880 -6.009  0180-03-20
  200 -0.0034  0.0767 -0.2664  0298-09-15  0.0000  0.0010 -0.0040  0289-01-07  0.077  1.865 -6.405  0290-03-21
  300 -0.0039  0.0760 -0.2718  0316-09-26 -0.0000  0.0010  0.0046  0317-10-11  0.104  1.841  5.866  0391-09-23
  400 -0.0017  0.0767  0.2641  0494-03-18  0.0000  0.0010  0.0043  0484-02-12  0.037  1.845 -6.168  0419-03-21
  500  0.0009  0.0763  0.2792  0569-03-14  0.0000  0.0010 -0.0039  0563-12-28 -0.020  1.854 -6.445  0533-03-20
  600  0.0007  0.0760 -0.2724  0688-09-26 -0.0000  0.0010  0.0037  0632-09-18 -0.022  1.881 -6.448  0662-03-21
  700 -0.0025  0.0767 -0.2712  0763-09-23  0.0000  0.0010 -0.0049  0775-01-08  0.064  1.878  6.284  0763-09-24
  800 -0.0028  0.0758 -0.2746  0856-09-29 -0.0000  0.0010 -0.0046  0807-01-06  0.067  1.828  6.204  0892-09-22
  900 -0.0004  0.0761 -0.2645  0931-09-26 -0.0000  0.0010  0.0042  0974-11-04  0.010  1.840 -6.325  0905-03-20
 1000  0.0014  0.0762 -0.2669  1006-09-23  0.0000  0.0010 -0.0037  1034-01-14 -0.032  1.847 -6.215  1015-03-21
 1100  0.0005  0.0757 -0.2714  1174-09-26 -0.0000  0.0010  0.0041  1112-07-12 -0.014  1.865  6.366  1135-09-24
 1200 -0.0012  0.0763 -0.2676  1228-09-29  0.0000  0.0010 -0.0050  1293-01-05  0.035  1.875 -6.041  1277-03-20
 1300 -0.0009  0.0760 -0.2716  1303-09-27  0.0000  0.0010 -0.0041  1317-01-06  0.016  1.842  6.388  1378-09-23
 1400  0.0009  0.0757  0.2690  1462-03-18 -0.0000  0.0010 -0.0041  1480-01-26 -0.017  1.830  6.103  1488-09-22
 1500  0.0018  0.0762  0.2654  1591-03-19  0.0000  0.0010 -0.0047  1583-12-26 -0.053  1.847 -6.088  1520-03-20
 1600  0.0012  0.0757  0.2654  1666-03-15 -0.0000  0.0010 -0.0044  1631-12-19 -0.023  1.843  6.220  1617-09-23
 1700 -0.0001  0.0758  0.2684  1759-03-22 -0.0000  0.0010 -0.0042  1779-01-06 -0.004  1.873  6.198  1750-09-23
 1800  0.0000  0.0760  0.2685  1834-03-19  0.0000  0.0010 -0.0041  1830-04-21  0.010  1.861  6.312  1860-09-22
 1900  0.0020  0.0755  0.2675  1927-03-26 -0.0000  0.0010 -0.0042  1990-01-19 -0.056  1.819  6.218  1993-09-23
 2000  0.0027  0.0760  0.2673  2002-03-22  0.0000  0.0010 -0.0046  2038-01-11 -0.059  1.834 -6.140  2002-03-20
 2100  0.0018  0.0757 -0.2650  2121-10-03  0.0000  0.0011  0.0050  2121-03-16 -0.053  1.840  6.241  2103-09-23
 2200  0.0007  0.0755 -0.2700  2289-10-06 -0.0000  0.0011 -0.0047  2289-01-11 -0.012  1.865  6.315  2232-09-22
 2300  0.0016  0.0760  0.2686  2374-03-22  0.0000  0.0011  0.0041  2364-03-25 -0.045  1.861  6.285  2346-09-23
 2400  0.0027  0.0755  0.2690  2449-03-18 -0.0000  0.0011 -0.0045  2444-02-07 -0.060  1.832  6.412  2475-09-22
 2500  0.0025  0.0756  0.2662  2542-03-25  0.0000  0.0011  0.0049  2557-06-20 -0.063  1.820  5.869  2585-09-22
 2600  0.0027  0.0759  0.2608  2692-03-18  0.0000  0.0011  0.0044  2679-03-03 -0.063  1.848  5.965  2608-09-22
 2700  0.0024  0.0753  0.2580  2785-03-25 -0.0000  0.0012 -0.0051  2799-01-04 -0.058  1.838  6.370  2718-09-23
 2800  0.0024  0.0757 -0.2666  2811-09-30  0.0000  0.0012  0.0052  2898-03-19 -0.058  1.867  6.285  2847-09-22
 2900  0.0029  0.0757 -0.2601  2940-09-30 -0.0000  0.0013  0.0056  2963-07-19 -0.071  1.837  6.036  2957-09-22
 3000  0.0016  0.0691 -0.2027  3000-09-26 -0.0004  0.0014 -0.0044  3000-09-19  0.217  2.171  3.368  3000-10-23
Seasons, all years    0.006   2.039  -6.581  0047-03-21
Other 8, all years    0.032   1.762  -5.593  0143-07-24
```

</details>

<details>
<summary>X560</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0763  0.2771  0569-03-14  0.0000  0.0008 -0.0046 -1838-08-17  0.023  1.859 -6.557  0047-03-21
-2000 -0.0029  0.0775  0.2536 -1980-03-06 -0.0000  0.0011  0.0046 -1918-10-03  0.079  1.906 -5.609 -1908-03-21
-1900 -0.0028  0.0772  0.2537 -1851-03-07  0.0000  0.0010 -0.0046 -1838-08-17  0.061  1.876  5.432 -1807-09-22
-1800 -0.0034  0.0769  0.2541 -1776-03-04 -0.0000  0.0010 -0.0041 -1799-03-11  0.091  1.849 -5.248 -1775-03-22
-1700 -0.0038  0.0774  0.2595 -1608-03-07  0.0000  0.0010  0.0037 -1683-10-08  0.084  1.869 -5.849 -1665-03-22
-1600 -0.0034  0.0769  0.2601 -1515-03-13 -0.0000  0.0009 -0.0039 -1555-08-08  0.087  1.894 -5.627 -1536-03-21
-1500 -0.0030  0.0770 -0.2593 -1489-09-19 -0.0000  0.0009  0.0043 -1440-10-12  0.062  1.893 -5.784 -1422-03-21
-1400 -0.0024  0.0771  0.2547 -1311-03-11  0.0000  0.0009 -0.0042 -1392-08-30  0.066  1.886 -5.417 -1347-02-18
-1300 -0.0030  0.0767  0.2611 -1236-03-07 -0.0000  0.0009  0.0039 -1213-10-18  0.072  1.846 -5.976 -1293-03-22
-1200 -0.0046  0.0772  0.2599 -1161-03-04  0.0000  0.0008  0.0034 -1157-10-04  0.117  1.863 -5.808 -1183-03-21
-1100 -0.0036  0.0769  0.2587 -1068-03-10  0.0000  0.0008  0.0037 -1085-09-07  0.084  1.871 -6.174 -1050-03-21
-1000 -0.0027  0.0766 -0.2649  -967-09-12 -0.0000  0.0008  0.0039  -978-10-26  0.063  1.893 -5.984  -940-03-21
 -900 -0.0015  0.0770  0.2619  -807-03-21  0.0000  0.0008  0.0032  -842-09-13  0.035  1.887 -6.451  -807-03-21
 -800 -0.0034  0.0765 -0.2634  -799-09-15 -0.0000  0.0007  0.0028  -711-10-18  0.082  1.855  5.567  -710-09-22
 -700 -0.0040  0.0767 -0.2629  -670-09-16 -0.0000  0.0007  0.0038  -679-10-07  0.101  1.840 -5.983  -678-03-21
 -600 -0.0039  0.0769 -0.2635  -520-09-08  0.0000  0.0008 -0.0028  -590-03-11  0.090  1.863 -6.215  -568-03-21
 -500 -0.0014  0.0762  0.2647  -418-03-14 -0.0000  0.0008  0.0039  -492-10-24  0.038  1.883 -6.197  -435-03-21
 -400 -0.0018  0.0768 -0.2618  -352-09-11  0.0000  0.0007 -0.0032  -381-01-05  0.037  1.885 -6.337  -325-03-21
 -300 -0.0027  0.0766  0.2635  -214-03-11  0.0000  0.0007  0.0033  -209-10-15  0.074  1.861  5.782  -205-09-23
 -200 -0.0044  0.0764  0.2613  -139-03-07 -0.0000  0.0007  0.0029  -193-10-09  0.100  1.835 -6.170  -192-03-21
 -100 -0.0024  0.0770  0.2656  -046-03-15  0.0000  0.0007  0.0031  -006-10-23  0.064  1.863 -6.184  -082-03-21
    0 -0.0005  0.0761  0.2694  0029-03-11 -0.0000  0.0007 -0.0028  0082-02-22  0.002  1.865 -6.557  0047-03-21
  100 -0.0002  0.0763  0.2695  0197-03-14 -0.0000  0.0007  0.0026  0108-04-02  0.013  1.881 -6.047  0180-03-20
  200 -0.0034  0.0767 -0.2652  0298-09-15  0.0000  0.0007  0.0030  0241-02-07  0.076  1.864 -6.415  0290-03-21
  300 -0.0040  0.0760 -0.2727  0316-09-26 -0.0000  0.0007  0.0030  0333-10-06  0.106  1.841  5.827  0391-09-23
  400 -0.0017  0.0766  0.2660  0494-03-18  0.0000  0.0007  0.0026  0463-03-15  0.035  1.844 -6.174  0419-03-21
  500  0.0008  0.0763  0.2771  0569-03-14  0.0000  0.0007 -0.0029  0548-01-04 -0.018  1.854 -6.412  0533-03-20
  600  0.0007  0.0760 -0.2710  0688-09-26 -0.0000  0.0007  0.0029  0685-03-24 -0.023  1.881 -6.463  0662-03-21
  700 -0.0026  0.0767 -0.2724  0763-09-23  0.0000  0.0007  0.0030  0795-10-15  0.064  1.877  6.299  0763-09-24
  800 -0.0027  0.0758 -0.2725  0838-09-19 -0.0000  0.0007 -0.0029  0807-01-06  0.066  1.829  6.148  0892-09-22
  900 -0.0004  0.0761 -0.2683  0931-09-26  0.0000  0.0007  0.0029  0985-03-07  0.010  1.839 -6.344  0905-03-20
 1000  0.0014  0.0763 -0.2652  1006-09-23  0.0000  0.0007  0.0030  1058-02-01 -0.032  1.848 -6.222  1015-03-21
 1100  0.0003  0.0756 -0.2708  1174-09-26 -0.0000  0.0007 -0.0029  1105-12-21 -0.010  1.864  6.386  1135-09-24
 1200 -0.0010  0.0763 -0.2657  1228-09-29  0.0000  0.0007 -0.0035  1216-04-05  0.028  1.875 -6.091  1277-03-20
 1300 -0.0011  0.0760 -0.2730  1303-09-27  0.0000  0.0008  0.0033  1392-03-12  0.021  1.842  6.450  1378-09-23
 1400  0.0009  0.0757  0.2674  1462-03-18 -0.0000  0.0007 -0.0029  1419-04-13 -0.019  1.829  6.046  1488-09-22
 1500  0.0018  0.0762  0.2649  1591-03-19  0.0000  0.0007 -0.0032  1583-12-26 -0.052  1.847  6.099  1507-09-24
 1600  0.0012  0.0756  0.2647  1666-03-15 -0.0000  0.0007 -0.0030  1631-12-19 -0.023  1.841  6.223  1617-09-23
 1700 -0.0001  0.0758  0.2704  1759-03-22 -0.0000  0.0007 -0.0032  1779-01-05 -0.005  1.874  6.183  1750-09-23
 1800  0.0000  0.0760  0.2654  1834-03-19  0.0000  0.0007  0.0034  1878-03-11  0.010  1.859  6.304  1860-09-22
 1900  0.0020  0.0755  0.2670  1927-03-26 -0.0000  0.0007  0.0028  1910-03-05 -0.056  1.820  6.239  1993-09-23
 2000  0.0028  0.0759  0.2679  2002-03-22  0.0000  0.0008 -0.0031  2077-12-30 -0.060  1.834 -6.174  2002-03-20
 2100  0.0017  0.0757 -0.2645  2121-10-03 -0.0000  0.0008  0.0035  2121-03-17 -0.051  1.839  6.208  2103-09-23
 2200  0.0007  0.0755 -0.2672  2289-10-06 -0.0000  0.0008 -0.0032  2289-01-11 -0.012  1.864  6.373  2232-09-22
 2300  0.0017  0.0760 -0.2686  2364-10-03  0.0000  0.0008 -0.0036  2328-12-29 -0.048  1.861  6.255  2346-09-23
 2400  0.0026  0.0755  0.2693  2449-03-18 -0.0000  0.0008  0.0033  2492-02-26 -0.057  1.831  6.451  2475-09-22
 2500  0.0026  0.0756  0.2662  2542-03-25  0.0000  0.0009 -0.0044  2532-01-06 -0.065  1.820  5.852  2585-09-22
 2600  0.0026  0.0759 -0.2606  2643-09-27  0.0000  0.0009 -0.0038  2664-12-07 -0.061  1.848  5.950  2608-09-22
 2700  0.0024  0.0752 -0.2586  2736-10-03 -0.0000  0.0010 -0.0039  2795-10-30 -0.060  1.837  6.389  2718-09-23
 2800  0.0024  0.0757 -0.2669  2811-09-30  0.0000  0.0010  0.0043  2866-03-18 -0.057  1.867  6.200  2847-09-22
 2900  0.0029  0.0757 -0.2617  2940-09-30 -0.0000  0.0011  0.0042  2955-10-31 -0.071  1.836  5.968  2957-09-22
 3000  0.0016  0.0688 -0.2022  3000-09-26 -0.0005  0.0012 -0.0029  3000-09-19  0.224  2.169  3.347  3000-10-23
Seasons, all years    0.006   2.039  -6.557  0047-03-21
Other 8, all years    0.032   1.762  -5.587  0143-07-24
```

</details>

<details>
<summary>Y256</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0768  0.2863  0569-03-14  0.0000  0.0028  0.0151 -1846-09-14  0.023  1.870 -6.632  0662-03-21
-2000 -0.0030  0.0782  0.2694 -1980-03-06 -0.0000  0.0029 -0.0117 -1907-12-19  0.081  1.920 -5.561 -1908-03-21
-1900 -0.0028  0.0775  0.2531 -1847-03-07  0.0000  0.0029  0.0151 -1846-09-14  0.061  1.887  5.587 -1899-04-22
-1800 -0.0034  0.0776  0.2587 -1776-03-04 -0.0000  0.0029  0.0107 -1758-08-26  0.092  1.868 -5.501 -1775-03-22
-1700 -0.0036  0.0779 -0.2661 -1657-09-16  0.0000  0.0029  0.0136 -1643-09-21  0.080  1.882 -5.929 -1665-03-22
-1600 -0.0032  0.0773  0.2556 -1572-02-29 -0.0000  0.0029  0.0143 -1595-09-15  0.083  1.901  5.607 -1564-09-22
-1500 -0.0035  0.0774  0.2660 -1404-03-03 -0.0000  0.0029 -0.0122 -1421-12-19  0.075  1.899 -5.626 -1422-03-21
-1400 -0.0021  0.0776  0.2635 -1311-03-11  0.0000  0.0029  0.0133 -1392-09-22  0.060  1.897  5.571 -1325-09-23
-1300 -0.0030  0.0770 -0.2639 -1246-09-19 -0.0000  0.0028 -0.0113 -1253-11-24  0.071  1.856 -6.106 -1293-03-22
-1200 -0.0041  0.0780 -0.2702 -1135-09-08 -0.0000  0.0029  0.0111 -1157-09-29  0.107  1.885  5.766 -1192-09-22
-1100 -0.0039  0.0773 -0.2629 -1060-09-04  0.0000  0.0028 -0.0117 -1098-12-07  0.091  1.881 -6.264 -1050-03-21
-1000 -0.0026  0.0766 -0.2658  -967-09-12 -0.0000  0.0028  0.0114  -906-09-30  0.062  1.889 -6.006  -940-03-21
 -900 -0.0020  0.0774  0.2647  -825-03-11  0.0000  0.0028  0.0124  -858-09-17  0.047  1.893 -6.338  -807-03-21
 -800 -0.0029  0.0772 -0.2674  -799-09-15 -0.0000  0.0028  0.0125  -786-09-02  0.071  1.873 -5.561  -732-02-18
 -700 -0.0040  0.0774 -0.2735  -631-09-18 -0.0000  0.0029  0.0117  -695-10-17  0.101  1.861 -6.213  -678-03-21
 -600 -0.0043  0.0771 -0.2717  -560-09-15  0.0000  0.0028  0.0124  -572-10-31  0.101  1.869 -5.970  -568-03-21
 -500 -0.0013  0.0765 -0.2776  -427-09-15 -0.0000  0.0029  0.0150  -492-10-24  0.036  1.885 -6.354  -435-03-21
 -400 -0.0018  0.0773 -0.2680  -392-09-18  0.0000  0.0028 -0.0116  -400-01-01  0.038  1.896 -6.271  -325-03-21
 -300 -0.0024  0.0775 -0.2771  -241-09-29  0.0000  0.0028  0.0124  -241-10-25  0.066  1.882  5.746  -224-09-22
 -200 -0.0046  0.0770  0.2631  -139-03-07 -0.0000  0.0029  0.0115  -169-10-05  0.106  1.852 -6.355  -192-03-21
 -100 -0.0022  0.0771 -0.2734  -091-09-23  0.0000  0.0028  0.0148  -006-10-24  0.061  1.867 -6.077  -082-03-21
    0 -0.0007  0.0764  0.2768  0029-03-11 -0.0000  0.0029  0.0132  0082-10-05  0.007  1.872 -6.609  0047-03-21
  100  0.0002  0.0770 -0.2791  0148-09-22 -0.0000  0.0028  0.0115  0197-10-30  0.003  1.894  6.187  0148-09-23
  200 -0.0036  0.0776 -0.2748  0223-09-20  0.0000  0.0028 -0.0145  0289-01-07  0.082  1.885 -6.301  0290-03-21
  300 -0.0038  0.0763 -0.2802  0391-09-23 -0.0000  0.0028  0.0127  0317-10-12  0.103  1.849  6.270  0391-09-23
  400 -0.0025  0.0770  0.2703  0458-03-24  0.0000  0.0028 -0.0116  0452-01-28  0.056  1.856 -6.110  0419-03-21
  500  0.0018  0.0768  0.2863  0569-03-14  0.0000  0.0028 -0.0131  0571-12-31 -0.042  1.866 -6.587  0533-03-20
  600  0.0001  0.0767 -0.2779  0688-09-26 -0.0000  0.0028  0.0119  0631-03-18 -0.008  1.895 -6.632  0662-03-21
  700 -0.0019  0.0771 -0.2822  0763-09-23  0.0000  0.0028  0.0117  0755-10-18  0.049  1.886  6.620  0763-09-24
  800 -0.0031  0.0762 -0.2841  0838-09-19 -0.0000  0.0028 -0.0133  0823-01-01  0.076  1.839  5.949  0892-09-22
  900 -0.0001  0.0764 -0.2695  0988-09-11  0.0000  0.0028 -0.0119  0902-12-25  0.003  1.850 -6.321  0905-03-20
 1000  0.0011  0.0771  0.2825  1055-03-15  0.0000  0.0028 -0.0118  1010-01-14 -0.024  1.869 -6.269  1015-03-21
 1100  0.0011  0.0761  0.2708  1144-03-22 -0.0000  0.0028  0.0122  1149-03-17 -0.028  1.873 -6.321  1144-03-20
 1200 -0.0019  0.0765 -0.2737  1228-09-29  0.0000  0.0028 -0.0120  1261-01-14  0.052  1.878 -6.044  1277-03-20
 1300 -0.0002  0.0764 -0.2702  1303-09-27  0.0000  0.0028 -0.0113  1352-02-29 -0.000  1.848 -6.254  1387-03-20
 1400  0.0002  0.0764  0.2683  1462-03-18 -0.0000  0.0028 -0.0120  1440-02-10 -0.002  1.849  6.119  1488-09-22
 1500  0.0018  0.0768 -0.2797  1546-09-27  0.0000  0.0028 -0.0106  1592-01-01 -0.054  1.864 -6.053  1520-03-20
 1600  0.0011  0.0760  0.2706  1666-03-15 -0.0000  0.0028  0.0131  1671-11-13 -0.021  1.852  6.211  1617-09-23
 1700  0.0004  0.0761 -0.2631  1749-10-02 -0.0000  0.0028 -0.0135  1723-02-02 -0.016  1.881  6.284  1750-09-23
 1800 -0.0003  0.0763  0.2696  1834-03-19  0.0000  0.0028  0.0110  1834-12-03  0.017  1.864  6.104  1860-09-22
 1900  0.0023  0.0763 -0.2653  1935-09-20 -0.0000  0.0028 -0.0141  1926-02-10 -0.063  1.838  6.282  1993-09-23
 2000  0.0023  0.0765  0.2752  2002-03-22  0.0000  0.0028 -0.0127  2053-12-30 -0.049  1.852 -6.301  2002-03-20
 2100  0.0021  0.0758 -0.2743  2121-10-03 -0.0000  0.0028 -0.0123  2177-02-09 -0.061  1.843  6.214  2103-09-23
 2200  0.0008  0.0758 -0.2722  2289-10-06 -0.0000  0.0028 -0.0125  2209-02-01 -0.015  1.870 -6.392  2245-03-20
 2300  0.0013  0.0767  0.2718  2374-03-22  0.0000  0.0028 -0.0109  2390-01-06 -0.039  1.874  6.358  2346-09-23
 2400  0.0025  0.0760  0.2645  2413-03-24 -0.0000  0.0028 -0.0133  2412-02-09 -0.055  1.839  6.308  2475-09-22
 2500  0.0024  0.0761 -0.2633  2568-09-29 -0.0000  0.0028 -0.0127  2532-01-21 -0.062  1.837  6.069  2585-09-22
 2600  0.0029  0.0763  0.2711  2692-03-18  0.0000  0.0028 -0.0116  2695-02-08 -0.067  1.860 -5.925  2617-03-20
 2700  0.0024  0.0758  0.2625  2710-03-30 -0.0000  0.0028  0.0122  2786-04-19 -0.060  1.853  6.364  2718-09-23
 2800  0.0021  0.0762 -0.2688  2847-09-23  0.0000  0.0028 -0.0118  2859-08-29 -0.051  1.877  6.521  2847-09-22
 2900  0.0032  0.0763  0.2678  2953-03-28 -0.0000  0.0029 -0.0123  2954-01-31 -0.077  1.847  6.011  2957-09-22
 3000  0.0046  0.0705 -0.1976  3000-09-26 -0.0005  0.0027  0.0075  3000-06-16  0.151  2.132  3.210  3000-10-23
Seasons, all years    0.006   2.050  -6.632  0662-03-21
Other 8, all years    0.031   1.774   5.587 -1899-04-22
```

</details>

<details>
<summary>Y320</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0766 -0.2789  0838-09-19  0.0000  0.0020  0.0107 -1846-09-14  0.023  1.866 -6.750  0047-03-21
-2000 -0.0029  0.0779  0.2560 -1980-03-06 -0.0000  0.0022  0.0088 -1918-10-05  0.078  1.913 -5.599 -1908-03-21
-1900 -0.0028  0.0775 -0.2510 -1825-09-12  0.0000  0.0021  0.0107 -1846-09-14  0.061  1.885  5.439 -1899-04-22
-1800 -0.0035  0.0773 -0.2561 -1785-09-06 -0.0000  0.0021  0.0085 -1771-11-01  0.095  1.862 -5.366 -1775-03-22
-1700 -0.0036  0.0778 -0.2669 -1657-09-16  0.0000  0.0021  0.0097 -1643-09-21  0.079  1.879 -5.932 -1665-03-22
-1600 -0.0032  0.0771  0.2545 -1572-02-29 -0.0000  0.0021  0.0090 -1595-09-15  0.083  1.896 -5.476 -1590-02-18
-1500 -0.0035  0.0774  0.2650 -1404-03-03 -0.0000  0.0021  0.0079 -1416-10-01  0.075  1.898 -5.847 -1422-03-21
-1400 -0.0022  0.0775  0.2641 -1311-03-11  0.0000  0.0021 -0.0091 -1352-08-17  0.061  1.894  5.345 -1325-09-23
-1300 -0.0030  0.0769 -0.2596 -1210-09-12 -0.0000  0.0021  0.0101 -1274-12-31  0.071  1.853 -5.903 -1293-03-22
-1200 -0.0042  0.0777 -0.2600 -1135-09-08 -0.0000  0.0021 -0.0080 -1180-01-07  0.108  1.877 -5.725 -1183-03-21
-1100 -0.0037  0.0773  0.2604 -1068-03-10  0.0000  0.0021 -0.0096 -1077-10-08  0.087  1.879 -6.327 -1050-03-21
-1000 -0.0028  0.0767  0.2663  -918-03-04 -0.0000  0.0021  0.0088  -962-10-20  0.066  1.891 -5.964  -940-03-21
 -900 -0.0019  0.0774  0.2642  -807-03-21  0.0000  0.0020 -0.0091  -863-12-06  0.044  1.892 -6.497  -807-03-21
 -800 -0.0031  0.0768 -0.2613  -799-09-15 -0.0000  0.0020  0.0098  -786-09-02  0.076  1.864  5.619  -710-09-22
 -700 -0.0039  0.0770 -0.2725  -631-09-18 -0.0000  0.0021  0.0091  -679-10-11  0.098  1.851 -6.059  -678-03-21
 -600 -0.0042  0.0773 -0.2711  -595-09-12  0.0000  0.0020 -0.0085  -580-12-06  0.098  1.872 -6.145  -568-03-21
 -500 -0.0014  0.0765 -0.2722  -427-09-15 -0.0000  0.0021  0.0104  -492-10-25  0.039  1.888 -6.346  -435-03-21
 -400 -0.0017  0.0770  0.2651  -378-03-07  0.0000  0.0020 -0.0085  -310-12-07  0.034  1.888 -6.341  -325-03-21
 -300 -0.0026  0.0768 -0.2685  -224-09-21  0.0000  0.0020  0.0093  -241-10-25  0.071  1.866  5.761  -205-09-23
 -200 -0.0044  0.0769  0.2683  -139-03-07 -0.0000  0.0021 -0.0085  -199-05-07  0.101  1.850 -6.265  -192-03-21
 -100 -0.0024  0.0772 -0.2782  -091-09-23  0.0000  0.0021  0.0102  -006-10-24  0.064  1.871  6.035  -091-09-24
    0 -0.0004  0.0765  0.2753  0029-03-11 -0.0000  0.0021 -0.0088  0074-11-09  0.000  1.872 -6.750  0047-03-21
  100 -0.0002  0.0766 -0.2755  0148-09-22 -0.0000  0.0020  0.0081  0125-09-16  0.013  1.884  6.142  0148-09-23
  200 -0.0032  0.0770 -0.2655  0298-09-15  0.0000  0.0020 -0.0101  0289-01-07  0.072  1.872 -6.355  0290-03-21
  300 -0.0044  0.0763 -0.2760  0391-09-23 -0.0000  0.0021  0.0096  0316-02-09  0.116  1.849  6.107  0391-09-23
  400 -0.0019  0.0770  0.2695  0494-03-18  0.0000  0.0020  0.0086  0491-12-22  0.042  1.858 -6.199  0419-03-21
  500  0.0013  0.0766  0.2752  0569-03-14  0.0000  0.0020 -0.0087  0512-11-15 -0.030  1.862 -6.435  0533-03-20
  600  0.0005  0.0762 -0.2782  0688-09-26 -0.0000  0.0020  0.0083  0631-03-18 -0.018  1.883 -6.476  0662-03-21
  700 -0.0024  0.0771 -0.2787  0763-09-23  0.0000  0.0020  0.0094  0755-10-18  0.060  1.884  6.463  0763-09-24
  800 -0.0027  0.0761 -0.2789  0838-09-19 -0.0000  0.0021 -0.0097  0807-01-06  0.066  1.835  6.148  0892-09-22
  900 -0.0006  0.0763  0.2673  0980-03-17  0.0000  0.0020 -0.0082  0952-06-08  0.013  1.850 -6.298  0905-03-20
 1000  0.0016  0.0766  0.2750  1055-03-15  0.0000  0.0020 -0.0097  1010-01-14 -0.037  1.858  6.208  1006-09-24
 1100  0.0005  0.0760 -0.2708  1174-09-26 -0.0000  0.0020  0.0086  1145-11-26 -0.014  1.871  6.270  1135-09-24
 1200 -0.0013  0.0765 -0.2761  1228-09-29  0.0000  0.0020 -0.0097  1293-01-05  0.037  1.877 -6.035  1277-03-20
 1300 -0.0007  0.0764  0.2700  1312-03-25  0.0000  0.0020 -0.0085  1380-12-17  0.012  1.850  6.510  1378-09-23
 1400  0.0007  0.0760 -0.2664  1413-09-26 -0.0000  0.0020 -0.0087  1440-02-10 -0.013  1.838  5.998  1488-09-22
 1500  0.0015  0.0764 -0.2661  1546-09-27  0.0000  0.0020 -0.0080  1583-12-26 -0.045  1.854 -6.139  1520-03-20
 1600  0.0013  0.0760 -0.2643  1656-09-25 -0.0000  0.0020  0.0088  1611-01-25 -0.026  1.851  6.316  1617-09-23
 1700  0.0001  0.0762 -0.2627  1710-09-30 -0.0000  0.0020 -0.0090  1723-02-02 -0.009  1.881  6.290  1750-09-23
 1800  0.0001  0.0763 -0.2673  1843-10-01  0.0000  0.0020 -0.0078  1865-04-23  0.008  1.862  6.240  1860-09-22
 1900  0.0020  0.0758  0.2652  1927-03-26 -0.0000  0.0020  0.0091  1954-11-14 -0.056  1.827  6.247  1993-09-23
 2000  0.0026  0.0763  0.2692  2002-03-22  0.0000  0.0020 -0.0095  2053-12-30 -0.055  1.846 -6.188  2002-03-20
 2100  0.0019  0.0758  0.2667  2131-03-23 -0.0000  0.0020 -0.0089  2101-12-24 -0.055  1.844  6.399  2103-09-23
 2200  0.0008  0.0758 -0.2719  2289-10-06 -0.0000  0.0020  0.0093  2241-02-24 -0.016  1.870  6.248  2232-09-22
 2300  0.0014  0.0763  0.2750  2374-03-22  0.0000  0.0020  0.0079  2392-11-18 -0.040  1.866  6.426  2346-09-23
 2400  0.0025  0.0758  0.2679  2449-03-18 -0.0000  0.0020 -0.0093  2444-02-08 -0.054  1.836  6.439  2475-09-22
 2500  0.0026  0.0759  0.2681  2542-03-25 -0.0000  0.0020 -0.0090  2532-01-21 -0.065  1.831  5.928  2585-09-22
 2600  0.0028  0.0763  0.2690  2692-03-18  0.0000  0.0020  0.0086  2687-01-10 -0.066  1.860 -5.936  2617-03-20
 2700  0.0024  0.0755  0.2626  2710-03-30 -0.0000  0.0021  0.0087  2728-10-28 -0.058  1.846  6.434  2718-09-23
 2800  0.0021  0.0760 -0.2651  2847-09-23  0.0000  0.0021  0.0080  2840-12-27 -0.052  1.871  6.416  2847-09-22
 2900  0.0032  0.0761  0.2612  2989-03-22 -0.0000  0.0021 -0.0097  2970-01-26 -0.079  1.842  6.070  2957-09-22
 3000  0.0031  0.0692 -0.2019  3000-09-26 -0.0006  0.0022 -0.0061  3000-01-09  0.182  2.174  3.361  3000-10-23
Seasons, all years    0.006   2.047  -6.750  0047-03-21
Other 8, all years    0.031   1.769  -5.578  -732-02-18
```

</details>

<details>
<summary>Y400</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0765  0.2776  0569-03-14  0.0000  0.0014  0.0075  -006-10-24  0.023  1.864 -6.666  0047-03-21
-2000 -0.0031  0.0778  0.2581 -1944-02-28 -0.0000  0.0016  0.0063 -1918-10-04  0.083  1.910 -5.556 -1908-03-21
-1900 -0.0026  0.0774 -0.2540 -1825-09-12  0.0000  0.0015  0.0071 -1846-09-15  0.057  1.882  5.411 -1899-04-22
-1800 -0.0034  0.0771  0.2583 -1776-03-04 -0.0000  0.0015 -0.0064 -1792-12-09  0.092  1.858 -5.381 -1775-03-22
-1700 -0.0038  0.0776 -0.2637 -1657-09-16  0.0000  0.0015  0.0066 -1667-10-04  0.084  1.875 -5.920 -1665-03-22
-1600 -0.0032  0.0772  0.2604 -1515-03-13 -0.0000  0.0015 -0.0063 -1587-08-17  0.083  1.898 -5.496 -1536-03-21
-1500 -0.0032  0.0773  0.2633 -1440-03-10 -0.0000  0.0015  0.0069 -1416-10-03  0.069  1.895 -5.829 -1422-03-21
-1400 -0.0022  0.0774  0.2579 -1311-03-11  0.0000  0.0015  0.0066 -1384-09-26  0.060  1.892 -5.363 -1347-02-18
-1300 -0.0031  0.0768 -0.2616 -1210-09-12 -0.0000  0.0015  0.0063 -1273-01-01  0.073  1.853 -5.997 -1293-03-22
-1200 -0.0047  0.0775  0.2588 -1161-03-04  0.0000  0.0015  0.0057 -1171-01-27  0.120  1.873 -5.813 -1183-03-21
-1100 -0.0036  0.0771  0.2615 -1068-03-10  0.0000  0.0014 -0.0066 -1031-12-02  0.085  1.875 -6.369 -1050-03-21
-1000 -0.0025  0.0768  0.2642  -918-03-04 -0.0000  0.0014  0.0063  -962-10-19  0.059  1.894 -5.978  -940-03-21
 -900 -0.0016  0.0773  0.2636  -807-03-21  0.0000  0.0014 -0.0062  -807-10-09  0.038  1.891 -6.483  -807-03-21
 -800 -0.0033  0.0767 -0.2609  -799-09-15 -0.0000  0.0014  0.0063  -786-09-02  0.081  1.861  5.534  -710-09-22
 -700 -0.0040  0.0769 -0.2643  -631-09-18 -0.0000  0.0014  0.0065  -679-10-10  0.101  1.850 -6.118  -678-03-21
 -600 -0.0040  0.0772 -0.2647  -595-09-12  0.0000  0.0014 -0.0059  -555-09-30  0.092  1.869 -6.181  -568-03-21
 -500 -0.0013  0.0764 -0.2690  -427-09-15 -0.0000  0.0014  0.0074  -492-10-25  0.037  1.886 -6.283  -435-03-21
 -400 -0.0017  0.0770  0.2656  -378-03-07  0.0000  0.0014  0.0062  -396-10-01  0.035  1.888 -6.396  -325-03-21
 -300 -0.0028  0.0768 -0.2650  -259-09-19  0.0000  0.0014  0.0064  -241-10-25  0.076  1.864  5.773  -205-09-23
 -200 -0.0045  0.0767  0.2644  -139-03-07 -0.0000  0.0014 -0.0063  -174-12-28  0.104  1.846 -6.199  -196-03-21
 -100 -0.0021  0.0771 -0.2714  -091-09-23  0.0000  0.0015  0.0075  -006-10-24  0.059  1.870 -6.067  -082-03-21
    0 -0.0005  0.0764  0.2710  0029-03-11 -0.0000  0.0014 -0.0064  0062-01-04  0.002  1.870 -6.666  0047-03-21
  100 -0.0003  0.0765 -0.2732  0148-09-22 -0.0000  0.0014  0.0056  0151-07-10  0.015  1.882 -6.088  0180-03-20
  200 -0.0033  0.0769 -0.2651  0298-09-15  0.0000  0.0014  0.0069  0293-10-17  0.075  1.869 -6.449  0290-03-21
  300 -0.0041  0.0763 -0.2717  0391-09-23 -0.0000  0.0014  0.0069  0365-10-05  0.110  1.849  6.010  0391-09-23
  400 -0.0017  0.0768  0.2642  0494-03-18  0.0000  0.0014  0.0056  0469-07-05  0.035  1.853 -6.117  0419-03-21
  500  0.0012  0.0765  0.2776  0569-03-14  0.0000  0.0014 -0.0057  0524-09-18 -0.027  1.860 -6.467  0533-03-20
  600  0.0004  0.0762 -0.2736  0688-09-26 -0.0000  0.0014  0.0056  0602-05-23 -0.015  1.883 -6.478  0662-03-21
  700 -0.0025  0.0769 -0.2722  0763-09-23  0.0000  0.0014  0.0067  0755-10-18  0.063  1.879  6.321  0763-09-24
  800 -0.0027  0.0760 -0.2757  0838-09-19 -0.0000  0.0014 -0.0068  0870-12-23  0.067  1.835  6.215  0892-09-22
  900 -0.0005  0.0763 -0.2636  0931-09-26  0.0000  0.0014  0.0058  0944-07-07  0.013  1.848 -6.272  0905-03-20
 1000  0.0017  0.0765  0.2704  1055-03-15  0.0000  0.0014 -0.0063  1010-01-14 -0.039  1.856 -6.219  1015-03-21
 1100  0.0005  0.0759 -0.2716  1174-09-26 -0.0000  0.0014 -0.0057  1198-10-03 -0.013  1.869  6.372  1135-09-24
 1200 -0.0015  0.0765 -0.2737  1228-09-29  0.0000  0.0014 -0.0069  1293-01-05  0.042  1.876 -6.034  1277-03-20
 1300 -0.0006  0.0762 -0.2677  1378-09-22  0.0000  0.0014 -0.0056  1332-12-25  0.011  1.845  6.446  1378-09-23
 1400  0.0009  0.0759  0.2698  1462-03-18 -0.0000  0.0014 -0.0056  1459-04-10 -0.017  1.837  6.163  1488-09-22
 1500  0.0017  0.0764 -0.2681  1546-09-27  0.0000  0.0014 -0.0054  1544-01-07 -0.050  1.856 -6.122  1520-03-20
 1600  0.0014  0.0759  0.2677  1666-03-15 -0.0000  0.0014 -0.0059  1663-12-18 -0.028  1.849  6.350  1617-09-23
 1700 -0.0003  0.0760  0.2653  1759-03-22 -0.0000  0.0014 -0.0057  1723-02-03 -0.001  1.875  6.247  1750-09-23
 1800 -0.0000  0.0763  0.2696  1834-03-19  0.0000  0.0014 -0.0053  1865-04-23  0.011  1.863  6.300  1860-09-22
 1900  0.0021  0.0757 -0.2667  1953-09-30 -0.0000  0.0014  0.0063  1954-11-13 -0.058  1.824  6.238  1993-09-23
 2000  0.0028  0.0762  0.2697  2002-03-22  0.0000  0.0014 -0.0066  2053-12-30 -0.060  1.843 -6.188  2002-03-20
 2100  0.0017  0.0759 -0.2677  2121-10-03 -0.0000  0.0014  0.0058  2169-03-08 -0.051  1.847  6.328  2103-09-23
 2200  0.0007  0.0757 -0.2688  2289-10-06 -0.0000  0.0014 -0.0061  2220-04-03 -0.012  1.867  6.303  2232-09-22
 2300  0.0016  0.0762  0.2672  2374-03-22  0.0000  0.0014  0.0057  2380-03-19 -0.046  1.863  6.299  2346-09-23
 2400  0.0027  0.0757  0.2697  2449-03-18 -0.0000  0.0014 -0.0064  2444-02-08 -0.059  1.834  6.510  2475-09-22
 2500  0.0025  0.0758  0.2652  2542-03-25 -0.0000  0.0014 -0.0059  2508-01-17 -0.063  1.828  5.892  2585-09-22
 2600  0.0027  0.0761  0.2630  2692-03-18  0.0000  0.0014  0.0062  2679-03-03 -0.063  1.858  5.987  2608-09-22
 2700  0.0023  0.0755  0.2597  2785-03-25 -0.0000  0.0015  0.0060  2727-02-25 -0.057  1.844  6.398  2718-09-23
 2800  0.0024  0.0759 -0.2666  2811-09-30  0.0000  0.0015  0.0059  2866-03-17 -0.058  1.869  6.322  2847-09-22
 2900  0.0030  0.0759  0.2605  2989-03-22 -0.0000  0.0015  0.0068  2963-07-19 -0.073  1.838  6.086  2957-09-22
 3000  0.0008  0.0693 -0.2068  3000-09-26 -0.0005  0.0018 -0.0053  3000-09-20  0.237  2.173  3.450  3000-10-23
Seasons, all years    0.006   2.044  -6.666  0047-03-21
Other 8, all years    0.031   1.767  -5.619  0143-07-24
```

</details>

<details>
<summary>Y480</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0763  0.2792  0569-03-14  0.0000  0.0011  0.0058 -1918-10-03  0.023  1.859 -6.581  0047-03-21
-2000 -0.0030  0.0775  0.2541 -1944-02-28 -0.0000  0.0013  0.0058 -1918-10-03  0.081  1.907 -5.678 -1908-03-21
-1900 -0.0027  0.0772  0.2541 -1851-03-07  0.0000  0.0012 -0.0056 -1838-08-17  0.059  1.876  5.390 -1807-09-22
-1800 -0.0034  0.0770  0.2550 -1776-03-04 -0.0000  0.0012 -0.0048 -1792-12-10  0.092  1.850 -5.311 -1775-03-22
-1700 -0.0037  0.0774  0.2603 -1608-03-07  0.0000  0.0012  0.0045 -1667-10-03  0.083  1.869 -5.922 -1665-03-22
-1600 -0.0034  0.0770  0.2599 -1515-03-13 -0.0000  0.0012 -0.0046 -1539-08-09  0.087  1.895 -5.628 -1536-03-21
-1500 -0.0031  0.0770 -0.2597 -1489-09-19 -0.0000  0.0011  0.0053 -1424-10-11  0.066  1.893 -5.838 -1422-03-21
-1400 -0.0022  0.0772  0.2562 -1311-03-11  0.0000  0.0011  0.0049 -1384-09-27  0.062  1.886 -5.399 -1347-02-18
-1300 -0.0031  0.0767 -0.2612 -1210-09-12 -0.0000  0.0011  0.0050 -1251-06-19  0.074  1.846 -5.988 -1293-03-22
-1200 -0.0046  0.0773  0.2597 -1161-03-04  0.0000  0.0011  0.0048 -1173-10-09  0.118  1.864 -5.863 -1183-03-21
-1100 -0.0035  0.0769  0.2594 -1068-03-10  0.0000  0.0011  0.0047 -1085-09-08  0.083  1.871 -6.242 -1050-03-21
-1000 -0.0027  0.0766 -0.2626  -967-09-12 -0.0000  0.0010  0.0050  -978-10-25  0.064  1.893 -5.940  -940-03-21
 -900 -0.0016  0.0771  0.2644  -807-03-21  0.0000  0.0010  0.0041  -898-10-01  0.036  1.888 -6.504  -807-03-21
 -800 -0.0033  0.0765 -0.2618  -799-09-15 -0.0000  0.0010  0.0044  -786-09-01  0.080  1.854 -5.514  -732-02-18
 -700 -0.0041  0.0767 -0.2641  -670-09-16 -0.0000  0.0010  0.0047  -679-10-06  0.103  1.841 -6.023  -678-03-21
 -600 -0.0038  0.0769 -0.2641  -595-09-12  0.0000  0.0010  0.0044  -524-10-25  0.089  1.863 -6.158  -568-03-21
 -500 -0.0014  0.0762 -0.2641  -427-09-15 -0.0000  0.0010  0.0056  -492-10-24  0.039  1.883 -6.239  -435-03-21
 -400 -0.0018  0.0768  0.2624  -378-03-07  0.0000  0.0010  0.0041  -396-09-28  0.038  1.886 -6.361  -325-03-21
 -300 -0.0027  0.0766 -0.2636  -259-09-19  0.0000  0.0010  0.0044  -241-10-25  0.074  1.860  5.827  -205-09-23
 -200 -0.0044  0.0764  0.2637  -139-03-07 -0.0000  0.0010  0.0043  -153-10-07  0.100  1.836 -6.229  -196-03-21
 -100 -0.0024  0.0770 -0.2671  -091-09-23  0.0000  0.0010  0.0047  -006-10-24  0.064  1.862 -6.137  -082-03-21
    0 -0.0004  0.0762  0.2678  0029-03-11 -0.0000  0.0010 -0.0040  0002-09-25 -0.000  1.866 -6.581  0047-03-21
  100 -0.0003  0.0763  0.2710  0197-03-14 -0.0000  0.0010  0.0037  0146-09-18  0.016  1.880 -6.009  0180-03-20
  200 -0.0034  0.0767 -0.2664  0298-09-15  0.0000  0.0010 -0.0040  0289-01-07  0.077  1.865 -6.405  0290-03-21
  300 -0.0039  0.0760 -0.2718  0316-09-26 -0.0000  0.0010  0.0046  0317-10-11  0.104  1.841  5.866  0391-09-23
  400 -0.0017  0.0767  0.2641  0494-03-18  0.0000  0.0010  0.0043  0484-02-12  0.037  1.845 -6.168  0419-03-21
  500  0.0009  0.0763  0.2792  0569-03-14  0.0000  0.0010 -0.0039  0563-12-28 -0.020  1.854 -6.445  0533-03-20
  600  0.0007  0.0760 -0.2724  0688-09-26 -0.0000  0.0010  0.0037  0632-09-18 -0.022  1.881 -6.448  0662-03-21
  700 -0.0025  0.0767 -0.2712  0763-09-23  0.0000  0.0010 -0.0049  0775-01-08  0.064  1.878  6.284  0763-09-24
  800 -0.0028  0.0758 -0.2746  0856-09-29 -0.0000  0.0010 -0.0046  0807-01-06  0.067  1.828  6.204  0892-09-22
  900 -0.0004  0.0761 -0.2645  0931-09-26 -0.0000  0.0010  0.0042  0974-11-04  0.010  1.840 -6.325  0905-03-20
 1000  0.0014  0.0762 -0.2669  1006-09-23  0.0000  0.0010 -0.0037  1034-01-14 -0.032  1.847 -6.215  1015-03-21
 1100  0.0005  0.0757 -0.2714  1174-09-26 -0.0000  0.0010  0.0041  1112-07-12 -0.014  1.865  6.366  1135-09-24
 1200 -0.0012  0.0763 -0.2676  1228-09-29  0.0000  0.0010 -0.0050  1293-01-05  0.035  1.875 -6.041  1277-03-20
 1300 -0.0009  0.0760 -0.2716  1303-09-27  0.0000  0.0010 -0.0041  1317-01-06  0.016  1.842  6.388  1378-09-23
 1400  0.0009  0.0757  0.2690  1462-03-18 -0.0000  0.0010 -0.0041  1480-01-26 -0.017  1.830  6.103  1488-09-22
 1500  0.0018  0.0762  0.2654  1591-03-19  0.0000  0.0010 -0.0047  1583-12-26 -0.053  1.847 -6.088  1520-03-20
 1600  0.0012  0.0757  0.2654  1666-03-15 -0.0000  0.0010 -0.0044  1631-12-19 -0.023  1.843  6.220  1617-09-23
 1700 -0.0001  0.0758  0.2684  1759-03-22 -0.0000  0.0010 -0.0042  1779-01-06 -0.004  1.873  6.198  1750-09-23
 1800  0.0000  0.0760  0.2685  1834-03-19  0.0000  0.0010 -0.0041  1830-04-21  0.010  1.861  6.312  1860-09-22
 1900  0.0020  0.0755  0.2675  1927-03-26 -0.0000  0.0010 -0.0042  1990-01-19 -0.056  1.819  6.218  1993-09-23
 2000  0.0027  0.0760  0.2673  2002-03-22  0.0000  0.0010 -0.0046  2038-01-11 -0.059  1.834 -6.140  2002-03-20
 2100  0.0018  0.0757 -0.2650  2121-10-03  0.0000  0.0011  0.0050  2121-03-16 -0.053  1.840  6.241  2103-09-23
 2200  0.0007  0.0755 -0.2700  2289-10-06 -0.0000  0.0011 -0.0047  2289-01-11 -0.012  1.865  6.315  2232-09-22
 2300  0.0016  0.0760  0.2686  2374-03-22  0.0000  0.0011  0.0041  2364-03-25 -0.045  1.861  6.285  2346-09-23
 2400  0.0027  0.0755  0.2690  2449-03-18 -0.0000  0.0011 -0.0045  2444-02-07 -0.060  1.832  6.412  2475-09-22
 2500  0.0025  0.0756  0.2662  2542-03-25  0.0000  0.0011  0.0049  2557-06-20 -0.063  1.820  5.869  2585-09-22
 2600  0.0027  0.0759  0.2608  2692-03-18  0.0000  0.0011  0.0044  2679-03-03 -0.063  1.848  5.965  2608-09-22
 2700  0.0024  0.0753  0.2580  2785-03-25 -0.0000  0.0012 -0.0051  2799-01-04 -0.058  1.838  6.370  2718-09-23
 2800  0.0024  0.0757 -0.2666  2811-09-30  0.0000  0.0012  0.0052  2898-03-19 -0.058  1.867  6.285  2847-09-22
 2900  0.0029  0.0757 -0.2601  2940-09-30 -0.0000  0.0013  0.0056  2963-07-19 -0.071  1.837  6.036  2957-09-22
 3000  0.0016  0.0691 -0.2027  3000-09-26 -0.0004  0.0014 -0.0044  3000-09-19  0.217  2.171  3.368  3000-10-23
Seasons, all years    0.006   2.039  -6.581  0047-03-21
Other 8, all years    0.032   1.762  -5.593  0143-07-24
```

</details>

<details>
<summary>Y560</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0763  0.2771  0569-03-14  0.0000  0.0008 -0.0046 -1838-08-17  0.023  1.859 -6.557  0047-03-21
-2000 -0.0029  0.0775  0.2536 -1980-03-06 -0.0000  0.0011  0.0046 -1918-10-03  0.079  1.906 -5.609 -1908-03-21
-1900 -0.0028  0.0772  0.2537 -1851-03-07  0.0000  0.0010 -0.0046 -1838-08-17  0.061  1.876  5.432 -1807-09-22
-1800 -0.0034  0.0769  0.2541 -1776-03-04 -0.0000  0.0010 -0.0041 -1799-03-11  0.091  1.849 -5.248 -1775-03-22
-1700 -0.0038  0.0774  0.2595 -1608-03-07  0.0000  0.0010  0.0037 -1683-10-08  0.084  1.869 -5.849 -1665-03-22
-1600 -0.0034  0.0769  0.2601 -1515-03-13 -0.0000  0.0009 -0.0039 -1555-08-08  0.087  1.894 -5.627 -1536-03-21
-1500 -0.0030  0.0770 -0.2593 -1489-09-19 -0.0000  0.0009  0.0043 -1440-10-12  0.062  1.893 -5.784 -1422-03-21
-1400 -0.0024  0.0771  0.2547 -1311-03-11  0.0000  0.0009 -0.0042 -1392-08-30  0.066  1.886 -5.417 -1347-02-18
-1300 -0.0030  0.0767  0.2611 -1236-03-07 -0.0000  0.0009  0.0039 -1213-10-18  0.072  1.846 -5.976 -1293-03-22
-1200 -0.0046  0.0772  0.2599 -1161-03-04  0.0000  0.0008  0.0034 -1157-10-04  0.117  1.863 -5.808 -1183-03-21
-1100 -0.0036  0.0769  0.2587 -1068-03-10  0.0000  0.0008  0.0037 -1085-09-07  0.084  1.871 -6.174 -1050-03-21
-1000 -0.0027  0.0766 -0.2649  -967-09-12 -0.0000  0.0008  0.0039  -978-10-26  0.063  1.893 -5.984  -940-03-21
 -900 -0.0015  0.0770  0.2619  -807-03-21  0.0000  0.0008  0.0032  -842-09-13  0.035  1.887 -6.451  -807-03-21
 -800 -0.0034  0.0765 -0.2634  -799-09-15 -0.0000  0.0007  0.0028  -711-10-18  0.082  1.855  5.567  -710-09-22
 -700 -0.0040  0.0767 -0.2629  -670-09-16 -0.0000  0.0007  0.0038  -679-10-07  0.101  1.840 -5.983  -678-03-21
 -600 -0.0039  0.0769 -0.2635  -520-09-08  0.0000  0.0008 -0.0028  -590-03-11  0.090  1.863 -6.215  -568-03-21
 -500 -0.0014  0.0762  0.2647  -418-03-14 -0.0000  0.0008  0.0039  -492-10-24  0.038  1.883 -6.197  -435-03-21
 -400 -0.0018  0.0768 -0.2618  -352-09-11  0.0000  0.0007 -0.0032  -381-01-05  0.037  1.885 -6.337  -325-03-21
 -300 -0.0027  0.0766  0.2635  -214-03-11  0.0000  0.0007  0.0033  -209-10-15  0.074  1.861  5.782  -205-09-23
 -200 -0.0044  0.0764  0.2613  -139-03-07 -0.0000  0.0007  0.0029  -193-10-09  0.100  1.835 -6.170  -192-03-21
 -100 -0.0024  0.0770  0.2656  -046-03-15  0.0000  0.0007  0.0031  -006-10-23  0.064  1.863 -6.184  -082-03-21
    0 -0.0005  0.0761  0.2694  0029-03-11 -0.0000  0.0007 -0.0028  0082-02-22  0.002  1.865 -6.557  0047-03-21
  100 -0.0002  0.0763  0.2695  0197-03-14 -0.0000  0.0007  0.0026  0108-04-02  0.013  1.881 -6.047  0180-03-20
  200 -0.0034  0.0767 -0.2652  0298-09-15  0.0000  0.0007  0.0030  0241-02-07  0.076  1.864 -6.415  0290-03-21
  300 -0.0040  0.0760 -0.2727  0316-09-26 -0.0000  0.0007  0.0030  0333-10-06  0.106  1.841  5.827  0391-09-23
  400 -0.0017  0.0766  0.2660  0494-03-18  0.0000  0.0007  0.0026  0463-03-15  0.035  1.844 -6.174  0419-03-21
  500  0.0008  0.0763  0.2771  0569-03-14  0.0000  0.0007 -0.0029  0548-01-04 -0.018  1.854 -6.412  0533-03-20
  600  0.0007  0.0760 -0.2710  0688-09-26 -0.0000  0.0007  0.0029  0685-03-24 -0.023  1.881 -6.463  0662-03-21
  700 -0.0026  0.0767 -0.2724  0763-09-23  0.0000  0.0007  0.0030  0795-10-15  0.064  1.877  6.299  0763-09-24
  800 -0.0027  0.0758 -0.2725  0838-09-19 -0.0000  0.0007 -0.0029  0807-01-06  0.066  1.829  6.148  0892-09-22
  900 -0.0004  0.0761 -0.2683  0931-09-26  0.0000  0.0007  0.0029  0985-03-07  0.010  1.839 -6.344  0905-03-20
 1000  0.0014  0.0763 -0.2652  1006-09-23  0.0000  0.0007  0.0030  1058-02-01 -0.032  1.848 -6.222  1015-03-21
 1100  0.0003  0.0756 -0.2708  1174-09-26 -0.0000  0.0007 -0.0029  1105-12-21 -0.010  1.864  6.386  1135-09-24
 1200 -0.0010  0.0763 -0.2657  1228-09-29  0.0000  0.0007 -0.0035  1216-04-05  0.028  1.875 -6.091  1277-03-20
 1300 -0.0011  0.0760 -0.2730  1303-09-27  0.0000  0.0008  0.0033  1392-03-12  0.021  1.842  6.450  1378-09-23
 1400  0.0009  0.0757  0.2674  1462-03-18 -0.0000  0.0007 -0.0029  1419-04-13 -0.019  1.829  6.046  1488-09-22
 1500  0.0018  0.0762  0.2649  1591-03-19  0.0000  0.0007 -0.0032  1583-12-26 -0.052  1.847  6.099  1507-09-24
 1600  0.0012  0.0756  0.2647  1666-03-15 -0.0000  0.0007 -0.0030  1631-12-19 -0.023  1.841  6.223  1617-09-23
 1700 -0.0001  0.0758  0.2704  1759-03-22 -0.0000  0.0007 -0.0032  1779-01-05 -0.005  1.874  6.183  1750-09-23
 1800  0.0000  0.0760  0.2654  1834-03-19  0.0000  0.0007  0.0034  1878-03-11  0.010  1.859  6.304  1860-09-22
 1900  0.0020  0.0755  0.2670  1927-03-26 -0.0000  0.0007  0.0028  1910-03-05 -0.056  1.820  6.239  1993-09-23
 2000  0.0028  0.0759  0.2679  2002-03-22  0.0000  0.0008 -0.0031  2077-12-30 -0.060  1.834 -6.174  2002-03-20
 2100  0.0017  0.0757 -0.2645  2121-10-03 -0.0000  0.0008  0.0035  2121-03-17 -0.051  1.839  6.208  2103-09-23
 2200  0.0007  0.0755 -0.2672  2289-10-06 -0.0000  0.0008 -0.0032  2289-01-11 -0.012  1.864  6.373  2232-09-22
 2300  0.0017  0.0760 -0.2686  2364-10-03  0.0000  0.0008 -0.0036  2328-12-29 -0.048  1.861  6.255  2346-09-23
 2400  0.0026  0.0755  0.2693  2449-03-18 -0.0000  0.0008  0.0033  2492-02-26 -0.057  1.831  6.451  2475-09-22
 2500  0.0026  0.0756  0.2662  2542-03-25  0.0000  0.0009 -0.0044  2532-01-06 -0.065  1.820  5.852  2585-09-22
 2600  0.0026  0.0759 -0.2606  2643-09-27  0.0000  0.0009 -0.0038  2664-12-07 -0.061  1.848  5.950  2608-09-22
 2700  0.0024  0.0752 -0.2586  2736-10-03 -0.0000  0.0010 -0.0039  2795-10-30 -0.060  1.837  6.389  2718-09-23
 2800  0.0024  0.0757 -0.2669  2811-09-30  0.0000  0.0010  0.0043  2866-03-18 -0.057  1.867  6.200  2847-09-22
 2900  0.0029  0.0757 -0.2617  2940-09-30 -0.0000  0.0011  0.0042  2955-10-31 -0.071  1.836  5.968  2957-09-22
 3000  0.0016  0.0688 -0.2022  3000-09-26 -0.0005  0.0012 -0.0029  3000-09-19  0.224  2.169  3.347  3000-10-23
Seasons, all years    0.006   2.039  -6.557  0047-03-21
Other 8, all years    0.032   1.762  -5.587  0143-07-24
```

</details>

<details>
<summary>Y640</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0763  0.2756  0569-03-14  0.0000  0.0007  0.0044 -1823-02-10  0.023  1.859 -6.496  0047-03-21
-2000 -0.0029  0.0775  0.2525 -1944-02-28 -0.0000  0.0010 -0.0041 -1999-02-05  0.078  1.906 -5.581 -1908-03-21
-1900 -0.0028  0.0772  0.2541 -1851-03-07  0.0000  0.0009  0.0044 -1823-02-10  0.061  1.875  5.424 -1807-09-22
-1800 -0.0034  0.0769  0.2537 -1776-03-04 -0.0000  0.0009 -0.0041 -1776-12-17  0.091  1.849 -5.164 -1775-03-22
-1700 -0.0038  0.0774  0.2601 -1608-03-07  0.0000  0.0009 -0.0035 -1682-01-15  0.083  1.868 -5.837 -1665-03-22
-1600 -0.0035  0.0769  0.2604 -1515-03-13  0.0000  0.0008 -0.0039 -1562-02-21  0.090  1.894 -5.649 -1536-03-21
-1500 -0.0029  0.0770 -0.2583 -1489-09-19 -0.0000  0.0008  0.0037 -1424-10-12  0.060  1.893 -5.831 -1422-03-21
-1400 -0.0024  0.0771  0.2539 -1311-03-11  0.0000  0.0008 -0.0034 -1392-08-29  0.067  1.886 -5.393 -1347-02-18
-1300 -0.0030  0.0767  0.2610 -1236-03-07  0.0000  0.0008  0.0035 -1213-10-18  0.072  1.846 -5.960 -1293-03-22
-1200 -0.0045  0.0772 -0.2602 -1135-09-08 -0.0000  0.0007  0.0029 -1132-06-23  0.116  1.862 -5.851 -1183-03-21
-1100 -0.0036  0.0769  0.2579 -1068-03-10  0.0000  0.0007 -0.0027 -1080-05-05  0.085  1.871 -6.182 -1050-03-21
-1000 -0.0027  0.0766 -0.2653  -967-09-12 -0.0000  0.0006  0.0037  -978-10-25  0.063  1.892 -5.957  -940-03-21
 -900 -0.0015  0.0770  0.2611  -807-03-21 -0.0000  0.0006  0.0025  -882-09-29  0.035  1.888 -6.429  -807-03-21
 -800 -0.0034  0.0765 -0.2612  -799-09-15  0.0000  0.0006  0.0026  -703-10-18  0.083  1.855  5.564  -710-09-22
 -700 -0.0040  0.0767 -0.2629  -670-09-16 -0.0000  0.0006  0.0033  -679-10-07  0.101  1.840 -5.988  -678-03-21
 -600 -0.0039  0.0769 -0.2633  -595-09-12  0.0000  0.0006  0.0025  -572-11-15  0.090  1.863 -6.224  -568-03-21
 -500 -0.0014  0.0762  0.2660  -418-03-14  0.0000  0.0006  0.0032  -492-10-24  0.038  1.883 -6.237  -435-03-21
 -400 -0.0018  0.0768 -0.2618  -352-09-11 -0.0000  0.0006 -0.0030  -381-01-09  0.038  1.884 -6.337  -325-03-21
 -300 -0.0027  0.0766 -0.2621  -259-09-19 -0.0000  0.0006  0.0026  -233-10-23  0.073  1.861  5.772  -205-09-23
 -200 -0.0044  0.0764 -0.2610  -149-09-19  0.0000  0.0006 -0.0024  -174-12-27  0.100  1.835 -6.214  -196-03-21
 -100 -0.0024  0.0770  0.2664  -046-03-15  0.0000  0.0006  0.0025  -006-10-24  0.064  1.863 -6.215  -082-03-21
    0 -0.0005  0.0761  0.2710  0029-03-11  0.0000  0.0006  0.0026  0010-10-29  0.002  1.865 -6.496  0047-03-21
  100 -0.0003  0.0763  0.2701  0197-03-14 -0.0000  0.0006 -0.0022  0181-09-02  0.014  1.880 -6.038  0161-03-20
  200 -0.0033  0.0767 -0.2654  0298-09-15 -0.0000  0.0006  0.0022  0261-10-19  0.074  1.864 -6.452  0290-03-21
  300 -0.0040  0.0760 -0.2721  0316-09-26  0.0000  0.0006  0.0025  0349-09-27  0.107  1.840  5.822  0391-09-23
  400 -0.0017  0.0767  0.2663  0494-03-18  0.0000  0.0006  0.0022  0499-08-21  0.035  1.845 -6.190  0419-03-21
  500  0.0009  0.0762  0.2756  0569-03-14 -0.0000  0.0006 -0.0025  0532-01-13 -0.019  1.853 -6.392  0533-03-20
  600  0.0007  0.0760 -0.2708  0688-09-26  0.0000  0.0006  0.0024  0674-06-20 -0.022  1.881 -6.445  0662-03-21
  700 -0.0026  0.0766 -0.2718  0763-09-23 -0.0000  0.0006 -0.0024  0775-01-08  0.065  1.876  6.286  0763-09-24
  800 -0.0027  0.0758 -0.2719  0838-09-19 -0.0000  0.0006  0.0023  0819-10-05  0.067  1.829  6.159  0892-09-22
  900 -0.0004  0.0761 -0.2687  0931-09-26  0.0000  0.0006 -0.0024  0984-11-24  0.009  1.838 -6.359  0905-03-20
 1000  0.0014  0.0763 -0.2684  1006-09-23 -0.0000  0.0006 -0.0027  1018-01-12 -0.031  1.848 -6.196  1015-03-21
 1100  0.0003  0.0756 -0.2696  1174-09-26  0.0000  0.0006  0.0022  1128-10-01 -0.010  1.864  6.390  1135-09-24
 1200 -0.0010  0.0763  0.2653  1219-03-18  0.0000  0.0006 -0.0027  1293-01-04  0.030  1.875 -6.101  1277-03-20
 1300 -0.0010  0.0760 -0.2716  1303-09-27 -0.0000  0.0006 -0.0029  1301-01-02  0.019  1.841  6.459  1378-09-23
 1400  0.0009  0.0757  0.2671  1462-03-18 -0.0000  0.0006  0.0023  1488-02-10 -0.018  1.829  6.084  1488-09-22
 1500  0.0018  0.0762  0.2663  1591-03-19  0.0000  0.0006 -0.0026  1583-12-26 -0.053  1.847 -6.060  1520-03-20
 1600  0.0012  0.0756  0.2658  1666-03-15  0.0000  0.0006 -0.0027  1631-12-19 -0.023  1.842  6.181  1617-09-23
 1700 -0.0001  0.0758  0.2695  1759-03-22 -0.0000  0.0006 -0.0029  1779-01-05 -0.005  1.874  6.226  1750-09-23
 1800  0.0000  0.0759  0.2659  1834-03-19 -0.0000  0.0006  0.0029  1815-11-23  0.011  1.859  6.286  1860-09-22
 1900  0.0020  0.0755  0.2660  1927-03-26 -0.0000  0.0006 -0.0025  1956-10-26 -0.055  1.819  6.243  1993-09-23
 2000  0.0028  0.0759  0.2696  2002-03-22  0.0000  0.0006 -0.0029  2006-01-12 -0.061  1.833 -6.214  2002-03-20
 2100  0.0017  0.0757 -0.2653  2196-09-29 -0.0000  0.0007  0.0026  2153-03-14 -0.050  1.838  6.239  2103-09-23
 2200  0.0007  0.0755 -0.2681  2289-10-06  0.0000  0.0007 -0.0029  2265-01-10 -0.012  1.864  6.401  2232-09-22
 2300  0.0017  0.0760  0.2683  2374-03-22 -0.0000  0.0007 -0.0030  2321-01-01 -0.048  1.861  6.251  2346-09-23
 2400  0.0025  0.0755  0.2678  2449-03-18  0.0000  0.0007 -0.0031  2468-01-20 -0.056  1.831  6.468  2475-09-22
 2500  0.0026  0.0756  0.2686  2542-03-25  0.0000  0.0008 -0.0036  2532-01-06 -0.067  1.820  5.855  2585-09-22
 2600  0.0026  0.0759 -0.2619  2643-09-27 -0.0000  0.0008 -0.0032  2603-12-20 -0.060  1.847  5.939  2608-09-22
 2700  0.0024  0.0752 -0.2594  2736-10-03  0.0000  0.0009 -0.0037  2767-01-14 -0.058  1.837  6.402  2718-09-23
 2800  0.0024  0.0757 -0.2651  2811-09-30 -0.0000  0.0009  0.0036  2855-05-29 -0.059  1.867  6.176  2847-09-22
 2900  0.0029  0.0756 -0.2600  2940-09-30  0.0000  0.0010  0.0039  2986-02-24 -0.071  1.836  5.984  2957-09-22
 3000  0.0014  0.0688 -0.2033  3000-09-26 -0.0001  0.0010 -0.0025  3000-09-20  0.229  2.165  3.365  3000-10-23
Seasons, all years    0.006   2.039  -6.496  0047-03-21
Other 8, all years    0.032   1.761  -5.614  0143-07-24
```

</details>

<details>
<summary>Y720</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0763  0.2757  0569-03-14 -0.0000  0.0007  0.0044 -1823-02-10  0.023  1.858 -6.510  0047-03-21
-2000 -0.0029  0.0775  0.2527 -1926-03-10 -0.0000  0.0010 -0.0040 -1999-02-05  0.078  1.906 -5.568 -1908-03-21
-1900 -0.0028  0.0772  0.2546 -1851-03-07  0.0000  0.0009  0.0044 -1823-02-10  0.061  1.875  5.418 -1807-09-22
-1800 -0.0034  0.0769  0.2544 -1776-03-04 -0.0000  0.0009 -0.0039 -1776-12-17  0.091  1.849 -5.178 -1775-03-22
-1700 -0.0038  0.0774  0.2598 -1608-03-07  0.0000  0.0009 -0.0037 -1682-01-15  0.083  1.868 -5.824 -1665-03-22
-1600 -0.0035  0.0769  0.2603 -1515-03-13  0.0000  0.0008 -0.0037 -1562-02-21  0.090  1.894 -5.654 -1536-03-21
-1500 -0.0029  0.0770  0.2580 -1404-03-03 -0.0000  0.0008  0.0036 -1424-10-12  0.060  1.892 -5.815 -1422-03-21
-1400 -0.0024  0.0771  0.2535 -1311-03-11  0.0000  0.0008 -0.0032 -1392-08-29  0.067  1.886 -5.406 -1347-02-18
-1300 -0.0030  0.0767  0.2616 -1236-03-07  0.0000  0.0008  0.0033 -1213-10-19  0.072  1.845 -5.962 -1293-03-22
-1200 -0.0045  0.0772  0.2598 -1161-03-04 -0.0000  0.0007  0.0028 -1132-06-23  0.116  1.862 -5.860 -1183-03-21
-1100 -0.0036  0.0769  0.2584 -1068-03-10  0.0000  0.0007  0.0026 -1062-01-26  0.085  1.871 -6.171 -1050-03-21
-1000 -0.0027  0.0766 -0.2647  -967-09-12 -0.0000  0.0006  0.0036  -978-10-25  0.062  1.893 -5.950  -940-03-21
 -900 -0.0016  0.0770  0.2601  -807-03-21 -0.0000  0.0006  0.0025  -887-11-20  0.037  1.887 -6.406  -807-03-21
 -800 -0.0034  0.0765 -0.2607  -799-09-15  0.0000  0.0006  0.0026  -719-10-24  0.082  1.854  5.558  -710-09-22
 -700 -0.0040  0.0767 -0.2624  -670-09-16 -0.0000  0.0006  0.0031  -679-10-07  0.101  1.840 -5.966  -678-03-21
 -600 -0.0039  0.0769 -0.2631  -595-09-12  0.0000  0.0006 -0.0025  -530-02-04  0.090  1.863 -6.230  -568-03-21
 -500 -0.0014  0.0762  0.2657  -418-03-14  0.0000  0.0006  0.0029  -492-10-24  0.038  1.883 -6.234  -435-03-21
 -400 -0.0018  0.0768 -0.2622  -352-09-11 -0.0000  0.0006 -0.0028  -381-01-09  0.038  1.885 -6.368  -325-03-21
 -300 -0.0027  0.0766 -0.2621  -259-09-19  0.0000  0.0006  0.0024  -233-10-23  0.074  1.861  5.777  -205-09-23
 -200 -0.0044  0.0764 -0.2604  -149-09-19  0.0000  0.0006  0.0022  -137-09-28  0.100  1.834 -6.211  -196-03-21
 -100 -0.0024  0.0769  0.2665  -046-03-15  0.0000  0.0006  0.0023  -006-10-24  0.065  1.862 -6.221  -082-03-21
    0 -0.0005  0.0761  0.2710  0029-03-11 -0.0000  0.0006  0.0024  0010-10-29  0.001  1.866 -6.510  0047-03-21
  100 -0.0003  0.0763  0.2700  0197-03-14 -0.0000  0.0006  0.0021  0127-08-21  0.015  1.880 -6.034  0161-03-20
  200 -0.0033  0.0767 -0.2658  0298-09-15  0.0000  0.0006  0.0021  0262-10-07  0.075  1.864 -6.433  0290-03-21
  300 -0.0040  0.0760 -0.2718  0316-09-26  0.0000  0.0006  0.0024  0349-09-27  0.107  1.840  5.835  0391-09-23
  400 -0.0017  0.0766  0.2667  0494-03-18 -0.0000  0.0006  0.0022  0499-08-21  0.035  1.844 -6.200  0419-03-21
  500  0.0009  0.0762  0.2757  0569-03-14 -0.0000  0.0006 -0.0023  0532-01-13 -0.019  1.853 -6.376  0533-03-20
  600  0.0007  0.0760 -0.2709  0688-09-26  0.0000  0.0006 -0.0023  0672-09-23 -0.022  1.881 -6.443  0662-03-21
  700 -0.0026  0.0766 -0.2719  0763-09-23 -0.0000  0.0006 -0.0022  0701-07-22  0.065  1.876  6.289  0763-09-24
  800 -0.0027  0.0758 -0.2723  0838-09-19 -0.0000  0.0006 -0.0023  0840-09-26  0.066  1.829  6.157  0892-09-22
  900 -0.0004  0.0761 -0.2687  0931-09-26  0.0000  0.0006 -0.0022  0978-01-15  0.010  1.839 -6.360  0905-03-20
 1000  0.0014  0.0763 -0.2680  1006-09-23 -0.0000  0.0006 -0.0025  1018-01-12 -0.032  1.848 -6.197  1015-03-21
 1100  0.0004  0.0756 -0.2695  1174-09-26  0.0000  0.0006 -0.0021  1152-11-28 -0.011  1.863  6.372  1135-09-24
 1200 -0.0010  0.0763 -0.2654  1228-09-29  0.0000  0.0006 -0.0025  1293-01-04  0.030  1.875 -6.106  1277-03-20
 1300 -0.0010  0.0760 -0.2715  1303-09-27 -0.0000  0.0006 -0.0027  1301-01-02  0.019  1.841  6.463  1378-09-23
 1400  0.0009  0.0757  0.2664  1462-03-18 -0.0000  0.0006  0.0021  1496-06-13 -0.018  1.829  6.074  1488-09-22
 1500  0.0018  0.0763  0.2673  1591-03-19  0.0000  0.0006 -0.0024  1583-12-26 -0.053  1.847 -6.075  1520-03-20
 1600  0.0012  0.0756  0.2667  1666-03-15  0.0000  0.0006 -0.0024  1631-12-19 -0.023  1.842 -6.185  1630-03-20
 1700 -0.0001  0.0758  0.2688  1759-03-22 -0.0000  0.0006 -0.0028  1779-01-05 -0.005  1.874  6.201  1750-09-23
 1800  0.0000  0.0759  0.2661  1834-03-19 -0.0000  0.0006  0.0028  1815-11-23  0.010  1.859  6.321  1860-09-22
 1900  0.0020  0.0755  0.2670  1927-03-26 -0.0000  0.0006 -0.0024  1956-10-26 -0.054  1.819  6.257  1993-09-23
 2000  0.0028  0.0759  0.2696  2002-03-22  0.0000  0.0006 -0.0027  2006-01-12 -0.060  1.834 -6.213  2002-03-20
 2100  0.0017  0.0757 -0.2646  2196-09-29  0.0000  0.0007 -0.0024  2101-12-23 -0.051  1.839  6.248  2103-09-23
 2200  0.0007  0.0755  0.2668  2206-03-19  0.0000  0.0007 -0.0029  2288-12-27 -0.012  1.864  6.388  2232-09-22
 2300  0.0017  0.0759  0.2688  2374-03-22 -0.0000  0.0007 -0.0028  2321-01-01 -0.048  1.861  6.272  2346-09-23
 2400  0.0025  0.0755  0.2666  2449-03-18  0.0000  0.0007 -0.0030  2468-01-19 -0.056  1.831  6.463  2475-09-22
 2500  0.0027  0.0756  0.2685  2542-03-25  0.0000  0.0008 -0.0035  2532-01-06 -0.068  1.820  5.859  2585-09-22
 2600  0.0026  0.0759 -0.2624  2643-09-27 -0.0000  0.0008 -0.0033  2664-12-18 -0.060  1.847  5.953  2608-09-22
 2700  0.0024  0.0752 -0.2607  2736-10-03  0.0000  0.0009 -0.0036  2751-01-11 -0.058  1.837  6.388  2718-09-23
 2800  0.0024  0.0757 -0.2664  2811-09-30 -0.0000  0.0009  0.0037  2856-05-17 -0.059  1.867  6.147  2847-09-22
 2900  0.0029  0.0756  0.2603  2989-03-22  0.0000  0.0010  0.0037  2986-02-24 -0.071  1.835  5.997  2957-09-22
 3000  0.0002  0.0688 -0.2048  3000-09-26 -0.0001  0.0009 -0.0025  3000-09-20  0.258  2.168  3.407  3000-10-23
Seasons, all years    0.006   2.039  -6.510  0047-03-21
Other 8, all years    0.032   1.761  -5.618  0143-07-24
```

</details>

<details>
<summary>C192</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0008  0.0776  0.3045  0533-03-21  0.0000  0.0068  0.0272  -006-10-25  0.021  1.889 -7.523  0047-03-21
-2000 -0.0027  0.0793  0.2751 -1944-02-28 -0.0000  0.0070  0.0251 -1918-09-27  0.074  1.946 -5.929 -1908-03-21
-1900 -0.0023  0.0783  0.2784 -1847-03-07  0.0000  0.0070  0.0272 -1846-09-14  0.047  1.903  5.405 -1807-09-22
-1800 -0.0017  0.0782  0.2637 -1794-02-22 -0.0000  0.0070  0.0244 -1715-10-07  0.051  1.884 -5.586 -1775-03-22
-1700 -0.0021  0.0786 -0.2881 -1657-09-16  0.0000  0.0069  0.0262 -1643-09-23  0.043  1.900  5.803 -1693-08-25
-1600 -0.0017  0.0777  0.2793 -1572-02-29 -0.0000  0.0070 -0.0248 -1584-12-06  0.047  1.904 -5.668 -1536-03-21
-1500 -0.0017  0.0787 -0.2834 -1471-09-29 -0.0000  0.0069  0.0227 -1464-10-09  0.032  1.932 -5.558 -1422-03-21
-1400  0.0002  0.0782  0.2727 -1386-03-15  0.0000  0.0070  0.0246 -1312-09-07  0.003  1.914  5.776 -1325-09-23
-1300 -0.0027  0.0780  0.2776 -1236-03-07 -0.0000  0.0069 -0.0226 -1214-05-13  0.065  1.880 -6.341 -1293-03-22
-1200 -0.0038  0.0790 -0.2783 -1153-08-29 -0.0000  0.0070 -0.0248 -1181-11-08  0.100  1.907 -5.810 -1183-03-21
-1100 -0.0046  0.0778 -0.2657 -1060-09-04  0.0000  0.0070 -0.0239 -1058-12-05  0.109  1.895 -6.119 -1050-03-21
-1000 -0.0021  0.0777 -0.2863  -967-09-12 -0.0000  0.0069 -0.0244  -992-05-21  0.050  1.918 -6.069  -940-03-21
 -900 -0.0042  0.0779  0.2875  -900-03-15  0.0000  0.0069  0.0257  -855-11-07  0.100  1.905 -6.217  -807-03-21
 -800 -0.0041  0.0782 -0.2780  -799-09-15  0.0000  0.0068 -0.0238  -775-11-25  0.101  1.899  5.545  -710-09-22
 -700 -0.0063  0.0784  0.2790  -679-03-04 -0.0000  0.0070 -0.0247  -687-11-18  0.156  1.888 -6.541  -678-03-21
 -600 -0.0050  0.0778  0.2777  -511-03-07  0.0000  0.0069 -0.0233  -537-11-11  0.118  1.888 -6.175  -568-03-21
 -500 -0.0035  0.0777 -0.2840  -427-09-15 -0.0000  0.0069  0.0253  -492-10-26  0.089  1.916 -6.102  -435-03-21
 -400 -0.0022  0.0778 -0.2791  -352-09-11  0.0000  0.0068 -0.0227  -335-06-09  0.048  1.902 -6.371  -325-03-21
 -300 -0.0025  0.0785 -0.2838  -241-09-30 -0.0000  0.0068 -0.0249  -201-11-18  0.068  1.909  5.976  -205-09-23
 -200 -0.0048  0.0777 -0.2769  -109-09-12 -0.0000  0.0069 -0.0256  -197-01-07  0.110  1.867 -6.623  -192-03-21
 -100 -0.0019  0.0777 -0.2928  -091-09-23  0.0000  0.0069  0.0272  -006-10-25  0.053  1.884  6.364  -091-09-24
    0  0.0020  0.0774  0.3031  0047-03-21 -0.0000  0.0068 -0.0269  0006-01-15 -0.058  1.893 -7.523  0047-03-21
  100  0.0021  0.0774 -0.2917  0188-09-15 -0.0000  0.0067 -0.0230  0125-12-26 -0.043  1.901 -6.312  0180-03-20
  200 -0.0026  0.0789 -0.2843  0223-09-20  0.0000  0.0068 -0.0254  0289-01-05  0.058  1.918 -6.490  0290-03-21
  300 -0.0037  0.0769 -0.2851  0316-09-26 -0.0000  0.0068 -0.0245  0336-12-31  0.099  1.861  5.967  0391-09-23
  400  0.0007  0.0780  0.2781  0401-03-11  0.0000  0.0069 -0.0264  0408-12-16 -0.023  1.881  6.146  0410-09-23
  500  0.0020  0.0777  0.3045  0533-03-21 -0.0000  0.0068 -0.0249  0540-01-08 -0.047  1.889 -7.454  0533-03-20
  600 -0.0003  0.0770 -0.2872  0653-09-23 -0.0000  0.0068 -0.0242  0611-12-26  0.002  1.905  6.794  0653-09-23
  700 -0.0029  0.0784  0.2999  0737-03-18  0.0000  0.0067 -0.0247  0783-01-16  0.072  1.918  6.413  0763-09-24
  800 -0.0029  0.0767 -0.2875  0838-09-19 -0.0000  0.0068 -0.0244  0897-12-04  0.069  1.846  5.891  0892-09-22
  900 -0.0020  0.0772 -0.2772  0988-09-11 -0.0000  0.0068 -0.0245  0986-01-25  0.048  1.873 -6.440  0905-03-20
 1000 -0.0009  0.0777  0.2984  1055-03-15  0.0000  0.0067 -0.0239  1018-01-12  0.025  1.888  6.349  1025-09-23
 1100  0.0002  0.0767  0.2809  1144-03-22 -0.0000  0.0068 -0.0228  1189-02-04 -0.005  1.889 -6.585  1144-03-20
 1200 -0.0032  0.0777  0.2838  1294-03-14  0.0000  0.0067 -0.0238  1293-01-06  0.082  1.900  6.265  1264-09-22
 1300 -0.0013  0.0767  0.2742  1387-03-21  0.0000  0.0067 -0.0231  1348-12-26  0.028  1.858 -6.583  1387-03-20
 1400 -0.0005  0.0774  0.2896  1462-03-18 -0.0000  0.0067 -0.0255  1440-02-09  0.015  1.875  5.935  1488-09-22
 1500  0.0023  0.0774 -0.2870  1546-09-27  0.0000  0.0067 -0.0259  1592-01-05 -0.065  1.881 -6.240  1520-03-20
 1600  0.0014  0.0767  0.2849  1684-03-24 -0.0000  0.0067 -0.0245  1643-02-16 -0.027  1.865  6.631  1621-09-22
 1700  0.0002  0.0772 -0.2785  1732-09-12  0.0000  0.0067 -0.0249  1715-02-03 -0.012  1.900  6.682  1750-09-23
 1800  0.0013  0.0768  0.2767  1870-03-12  0.0000  0.0066  0.0226  1886-01-18 -0.022  1.880  6.225  1864-09-22
 1900  0.0038  0.0772  0.2797  1984-03-11 -0.0000  0.0066 -0.0254  1998-01-24 -0.099  1.861  6.283  1989-09-23
 2000  0.0036  0.0769  0.2839  2002-03-22  0.0000  0.0067 -0.0234  2046-01-18 -0.080  1.865 -6.533  2002-03-20
 2100  0.0032  0.0768 -0.2712  2139-10-14 -0.0000  0.0066 -0.0250  2177-02-09 -0.086  1.859  6.342  2103-09-23
 2200  0.0025  0.0768  0.2754  2205-03-29 -0.0000  0.0067 -0.0264  2201-02-02 -0.057  1.894  6.412  2236-09-22
 2300  0.0021  0.0771  0.2703  2374-03-22  0.0000  0.0065  0.0236  2372-01-18 -0.057  1.889  6.193  2346-09-23
 2400  0.0026  0.0770 -0.2727  2475-09-23 -0.0000  0.0066 -0.0243  2452-02-05 -0.056  1.866  6.754  2475-09-22
 2500  0.0019  0.0764  0.2799  2559-03-18 -0.0000  0.0066 -0.0238  2508-01-17 -0.049  1.841  6.069  2585-09-22
 2600  0.0024  0.0771  0.2861  2635-04-02  0.0000  0.0066 -0.0249  2687-02-02 -0.056  1.880 -6.283  2617-03-20
 2700  0.0017  0.0766  0.2797  2710-03-30 -0.0000  0.0066 -0.0256  2735-01-27 -0.041  1.873  6.392  2718-09-23
 2800  0.0006  0.0765 -0.2735  2883-10-14  0.0000  0.0065 -0.0227  2837-07-18 -0.016  1.888  6.622  2847-09-22
 2900  0.0015  0.0772  0.2791  2953-03-28 -0.0000  0.0066 -0.0233  2906-02-17 -0.035  1.867  6.085  2961-09-22
 3000  0.0076  0.0709 -0.2122  3000-09-25  0.0003  0.0061  0.0147  3000-01-14  0.091  2.116  3.627  3000-09-22
Seasons, all years    0.003   2.068  -7.523  0047-03-21
Other 8, all years    0.029   1.793   5.861  2136-05-20
```

</details>

<details>
<summary>C256</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0010  0.0767  0.2875  0569-03-14  0.0000  0.0028  0.0152 -1846-09-14  0.023  1.868 -6.688  0047-03-21
-2000 -0.0032  0.0781  0.2698 -1980-03-06 -0.0000  0.0029  0.0117 -1926-09-29  0.087  1.920 -5.592 -1908-03-21
-1900 -0.0031  0.0775 -0.2535 -1825-09-12  0.0000  0.0029  0.0152 -1846-09-14  0.067  1.884  5.577 -1899-04-22
-1800 -0.0038  0.0775 -0.2606 -1732-09-18 -0.0000  0.0029  0.0106 -1758-08-26  0.103  1.867 -5.436 -1775-03-22
-1700 -0.0032  0.0778 -0.2680 -1657-09-16  0.0000  0.0029  0.0137 -1643-09-21  0.069  1.880 -5.924 -1665-03-22
-1600 -0.0036  0.0773 -0.2551 -1542-09-04 -0.0000  0.0029  0.0145 -1595-09-15  0.093  1.898  5.601 -1564-09-22
-1500 -0.0029  0.0773  0.2679 -1404-03-03 -0.0000  0.0029 -0.0122 -1421-12-19  0.059  1.899 -5.699 -1422-03-21
-1400 -0.0021  0.0776  0.2616 -1311-03-11  0.0000  0.0029  0.0134 -1392-09-22  0.059  1.894  5.569 -1325-09-23
-1300 -0.0027  0.0769 -0.2659 -1246-09-19 -0.0000  0.0028 -0.0113 -1253-11-24  0.064  1.855 -6.092 -1293-03-22
-1200 -0.0036  0.0780 -0.2707 -1135-09-08 -0.0000  0.0029  0.0112 -1157-09-29  0.093  1.882 -5.738 -1183-03-21
-1100 -0.0041  0.0772 -0.2622 -1003-09-17  0.0000  0.0028 -0.0118 -1098-12-07  0.096  1.879 -6.190 -1050-03-21
-1000 -0.0021  0.0765 -0.2645  -967-09-12 -0.0000  0.0029  0.0117  -906-09-30  0.050  1.888 -6.012  -940-03-21
 -900 -0.0024  0.0774  0.2622  -883-03-07  0.0000  0.0029  0.0126  -858-09-17  0.056  1.890 -6.337  -807-03-21
 -800 -0.0028  0.0771 -0.2655  -799-09-15 -0.0000  0.0028  0.0125  -786-09-02  0.069  1.873  5.515  -706-09-22
 -700 -0.0043  0.0773 -0.2738  -631-09-18 -0.0000  0.0029  0.0117  -695-10-17  0.107  1.858 -6.259  -678-03-21
 -600 -0.0047  0.0771 -0.2719  -560-09-15  0.0000  0.0028  0.0123  -572-10-31  0.110  1.868 -5.957  -568-03-21
 -500 -0.0012  0.0764 -0.2790  -427-09-15 -0.0000  0.0029  0.0150  -492-10-24  0.034  1.883 -6.290  -435-03-21
 -400 -0.0024  0.0772 -0.2697  -392-09-18  0.0000  0.0028 -0.0116  -400-01-01  0.052  1.894 -6.239  -325-03-21
 -300 -0.0021  0.0774 -0.2740  -241-09-29  0.0000  0.0028  0.0124  -241-10-25  0.058  1.881  5.745  -224-09-22
 -200 -0.0048  0.0769  0.2642  -157-03-25 -0.0000  0.0029  0.0114  -113-09-15  0.111  1.849 -6.421  -192-03-21
 -100 -0.0021  0.0770 -0.2748  -091-09-23  0.0000  0.0028  0.0150  -006-10-24  0.057  1.867  6.115  -095-09-24
    0 -0.0003  0.0763  0.2770  0011-03-01 -0.0000  0.0029  0.0133  0042-10-17 -0.003  1.869 -6.688  0047-03-21
  100  0.0002  0.0770 -0.2803  0148-09-22 -0.0000  0.0028  0.0116  0197-10-30  0.003  1.893  6.216  0148-09-23
  200 -0.0029  0.0775  0.2766  0215-03-26  0.0000  0.0028 -0.0146  0289-01-07  0.065  1.883 -6.248  0290-03-21
  300 -0.0038  0.0762 -0.2821  0391-09-23 -0.0000  0.0028  0.0126  0317-10-12  0.103  1.847  6.313  0391-09-23
  400 -0.0020  0.0769  0.2717  0458-03-24  0.0000  0.0028 -0.0116  0452-01-28  0.043  1.856 -6.052  0419-03-21
  500  0.0019  0.0767  0.2875  0569-03-14  0.0000  0.0028 -0.0131  0540-01-09 -0.044  1.863 -6.645  0533-03-20
  600 -0.0000  0.0766 -0.2777  0688-09-26 -0.0000  0.0028  0.0118  0631-03-18 -0.005  1.895 -6.628  0662-03-21
  700 -0.0018  0.0771  0.2829  0737-03-18  0.0000  0.0028  0.0118  0755-10-18  0.046  1.883  6.589  0763-09-24
  800 -0.0039  0.0762 -0.2836  0838-09-19 -0.0000  0.0029 -0.0132  0823-01-01  0.094  1.839  5.970  0892-09-22
  900 -0.0002  0.0763 -0.2704  0988-09-11  0.0000  0.0028 -0.0119  0902-12-25  0.006  1.848 -6.245  0905-03-20
 1000  0.0003  0.0770  0.2838  1055-03-15  0.0000  0.0028 -0.0117  1010-01-14 -0.004  1.866  6.271  1006-09-24
 1100  0.0005  0.0761  0.2678  1144-03-22 -0.0000  0.0028  0.0123  1149-03-17 -0.015  1.873 -6.273  1148-03-20
 1200 -0.0024  0.0765 -0.2725  1228-09-29  0.0000  0.0028 -0.0119  1261-01-14  0.062  1.875 -6.081  1277-03-20
 1300 -0.0009  0.0763 -0.2721  1303-09-27  0.0000  0.0028 -0.0114  1352-02-29  0.018  1.849 -6.251  1387-03-20
 1400  0.0003  0.0764  0.2684  1462-03-18 -0.0000  0.0028 -0.0121  1440-02-10 -0.003  1.847  6.066  1488-09-22
 1500  0.0015  0.0768 -0.2811  1546-09-27  0.0000  0.0028 -0.0106  1560-01-13 -0.044  1.862 -6.028  1520-03-20
 1600  0.0016  0.0759  0.2697  1666-03-15 -0.0000  0.0028  0.0130  1671-11-13 -0.032  1.852  6.250  1617-09-23
 1700  0.0008  0.0761 -0.2624  1749-10-02 -0.0000  0.0028 -0.0134  1723-02-02 -0.026  1.878  6.247  1750-09-23
 1800  0.0004  0.0763  0.2704  1834-03-19  0.0000  0.0028  0.0111  1834-12-03  0.001  1.864  6.123  1860-09-22
 1900  0.0036  0.0762  0.2686  1967-03-19 -0.0000  0.0028 -0.0141  1926-02-10 -0.093  1.835  6.254  1993-09-23
 2000  0.0029  0.0764  0.2780  2002-03-22  0.0000  0.0028 -0.0126  2053-12-30 -0.063  1.852 -6.367  2002-03-20
 2100  0.0035  0.0758 -0.2738  2121-10-03 -0.0000  0.0028 -0.0124  2177-02-09 -0.094  1.842  6.224  2103-09-23
 2200  0.0013  0.0757 -0.2720  2289-10-06 -0.0000  0.0028 -0.0124  2209-02-01 -0.028  1.868 -6.333  2245-03-20
 2300  0.0018  0.0766  0.2726  2374-03-22  0.0000  0.0028 -0.0110  2390-01-06 -0.052  1.873  6.370  2346-09-23
 2400  0.0028  0.0759  0.2639  2413-03-24 -0.0000  0.0028 -0.0133  2412-02-09 -0.062  1.835  6.298  2475-09-22
 2500  0.0018  0.0760 -0.2609  2568-09-29 -0.0000  0.0028 -0.0128  2532-01-21 -0.047  1.836  6.074  2585-09-22
 2600  0.0026  0.0762  0.2719  2692-03-18  0.0000  0.0028 -0.0115  2695-02-08 -0.059  1.856 -5.937  2617-03-20
 2700  0.0010  0.0757  0.2601  2710-03-30 -0.0000  0.0028  0.0122  2786-04-19 -0.024  1.851  6.364  2718-09-23
 2800  0.0011  0.0761 -0.2690  2847-09-23  0.0000  0.0028 -0.0117  2859-08-29 -0.026  1.874  6.526  2847-09-22
 2900  0.0016  0.0762 -0.2662  2979-10-03 -0.0000  0.0029 -0.0123  2954-01-31 -0.038  1.844  6.061  2980-09-21
 3000  0.0022  0.0702 -0.2008  3000-09-26 -0.0005  0.0027  0.0074  3000-06-16  0.215  2.133  3.322  3000-10-23
Seasons, all years    0.006   2.047  -6.688  0047-03-21
Other 8, all years    0.032   1.772   5.577 -1899-04-22
```

</details>

<details>
<summary>C320</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0766 -0.2795  -091-09-23  0.0000  0.0021  0.0110 -1846-09-14  0.023  1.864 -6.831  0047-03-21
-2000 -0.0032  0.0778  0.2569 -1980-03-06 -0.0000  0.0022  0.0089 -1918-10-05  0.086  1.913 -5.629 -1908-03-21
-1900 -0.0028  0.0774 -0.2521 -1825-09-12  0.0000  0.0021  0.0110 -1846-09-14  0.061  1.881  5.436 -1899-04-22
-1800 -0.0035  0.0772  0.2585 -1758-03-14 -0.0000  0.0021  0.0084 -1705-02-02  0.095  1.861 -5.319 -1775-03-22
-1700 -0.0033  0.0777 -0.2696 -1657-09-16  0.0000  0.0021  0.0097 -1643-09-21  0.071  1.877 -5.920 -1665-03-22
-1600 -0.0028  0.0770  0.2554 -1590-03-18 -0.0000  0.0021  0.0091 -1595-09-15  0.073  1.892 -5.511 -1590-02-18
-1500 -0.0031  0.0773  0.2663 -1404-03-03 -0.0000  0.0021  0.0080 -1416-10-01  0.065  1.898 -5.911 -1422-03-21
-1400 -0.0018  0.0774  0.2629 -1311-03-11  0.0000  0.0021 -0.0092 -1352-08-17  0.051  1.890  5.331 -1325-09-23
-1300 -0.0027  0.0768 -0.2599 -1210-09-12 -0.0000  0.0021  0.0101 -1274-12-31  0.063  1.853 -5.906 -1293-03-22
-1200 -0.0040  0.0776 -0.2611 -1135-09-08  0.0000  0.0021 -0.0080 -1149-08-24  0.103  1.875 -5.752 -1183-03-21
-1100 -0.0037  0.0772  0.2614 -1068-03-10  0.0000  0.0021 -0.0096 -1077-10-08  0.088  1.877 -6.256 -1050-03-21
-1000 -0.0029  0.0766  0.2673  -918-03-04 -0.0000  0.0021  0.0089  -962-10-20  0.067  1.890 -5.956  -940-03-21
 -900 -0.0022  0.0773  0.2643  -807-03-21  0.0000  0.0021 -0.0091  -863-12-06  0.051  1.889 -6.501  -807-03-21
 -800 -0.0035  0.0767 -0.2630  -781-09-26 -0.0000  0.0020  0.0099  -786-09-02  0.085  1.865  5.645  -710-09-22
 -700 -0.0042  0.0769 -0.2726  -631-09-18 -0.0000  0.0021  0.0090  -679-10-11  0.106  1.848 -6.098  -678-03-21
 -600 -0.0046  0.0772 -0.2724  -595-09-12  0.0000  0.0020 -0.0084  -580-12-06  0.108  1.872 -6.144  -568-03-21
 -500 -0.0017  0.0765 -0.2734  -427-09-15 -0.0000  0.0021  0.0104  -492-10-25  0.046  1.885 -6.268  -435-03-21
 -400 -0.0018  0.0770  0.2664  -378-03-07  0.0000  0.0021 -0.0085  -310-12-07  0.038  1.886 -6.314  -325-03-21
 -300 -0.0027  0.0767 -0.2688  -224-09-21  0.0000  0.0021 -0.0093  -269-01-22  0.073  1.865  5.741  -224-09-22
 -200 -0.0044  0.0768  0.2659  -139-03-07 -0.0000  0.0021 -0.0084  -199-05-07  0.100  1.846 -6.326  -192-03-21
 -100 -0.0021  0.0771 -0.2795  -091-09-23  0.0000  0.0021  0.0103  -006-10-24  0.057  1.871  6.066  -091-09-24
    0 -0.0001  0.0764  0.2752  0047-03-21 -0.0000  0.0021  0.0089  0042-10-18 -0.007  1.869 -6.831  0047-03-21
  100  0.0002  0.0766 -0.2761  0148-09-22 -0.0000  0.0020  0.0081  0197-10-30  0.003  1.883  6.157  0148-09-23
  200 -0.0027  0.0769  0.2666  0215-03-26  0.0000  0.0020 -0.0102  0289-01-07  0.060  1.870 -6.297  0290-03-21
  300 -0.0040  0.0762 -0.2773  0391-09-23 -0.0000  0.0021  0.0095  0316-02-09  0.106  1.846  6.137  0391-09-23
  400 -0.0016  0.0769  0.2693  0494-03-18  0.0000  0.0020  0.0086  0491-12-22  0.033  1.858 -6.136  0419-03-21
  500  0.0015  0.0765  0.2772  0569-03-14  0.0000  0.0020 -0.0087  0512-11-15 -0.035  1.858 -6.501  0533-03-20
  600  0.0006  0.0762 -0.2781  0688-09-26 -0.0000  0.0020  0.0082  0631-03-18 -0.019  1.884 -6.477  0662-03-21
  700 -0.0026  0.0770 -0.2781  0763-09-23  0.0000  0.0020  0.0094  0755-10-18  0.065  1.881  6.446  0763-09-24
  800 -0.0030  0.0760 -0.2778  0838-09-19 -0.0000  0.0021 -0.0096  0807-01-06  0.073  1.834  6.169  0892-09-22
  900 -0.0010  0.0763  0.2665  0980-03-17  0.0000  0.0020 -0.0082  0978-01-14  0.024  1.849 -6.216  0905-03-20
 1000  0.0010  0.0765  0.2769  1055-03-15  0.0000  0.0020 -0.0097  1010-01-14 -0.021  1.855  6.223  1006-09-24
 1100 -0.0000  0.0759 -0.2712  1174-09-26 -0.0000  0.0020  0.0086  1145-11-26 -0.002  1.871  6.264  1135-09-24
 1200 -0.0019  0.0764 -0.2752  1228-09-29  0.0000  0.0020 -0.0097  1293-01-05  0.052  1.873 -6.069  1277-03-20
 1300 -0.0012  0.0764 -0.2706  1303-09-27  0.0000  0.0020 -0.0084  1380-12-17  0.023  1.850  6.535  1378-09-23
 1400  0.0005  0.0759  0.2667  1480-03-28 -0.0000  0.0020 -0.0089  1440-02-10 -0.007  1.836  5.949  1488-09-22
 1500  0.0013  0.0763 -0.2675  1546-09-27  0.0000  0.0020 -0.0080  1583-12-26 -0.041  1.852 -6.114  1520-03-20
 1600  0.0015  0.0759  0.2649  1648-03-31 -0.0000  0.0020 -0.0087  1663-12-18 -0.029  1.850  6.364  1617-09-23
 1700  0.0004  0.0761 -0.2621  1710-09-30 -0.0000  0.0020 -0.0090  1723-02-02 -0.017  1.878  6.253  1750-09-23
 1800  0.0007  0.0762  0.2681  1834-03-19  0.0000  0.0020 -0.0079  1865-04-23 -0.005  1.862  6.261  1860-09-22
 1900  0.0027  0.0757  0.2648  1967-03-19 -0.0000  0.0020 -0.0091  1926-02-10 -0.073  1.824  6.214  1993-09-23
 2000  0.0034  0.0763  0.2720  2002-03-22  0.0000  0.0020 -0.0095  2053-12-30 -0.075  1.846 -6.258  2002-03-20
 2100  0.0027  0.0757  0.2681  2131-03-23 -0.0000  0.0020 -0.0089  2101-12-24 -0.075  1.843  6.421  2103-09-23
 2200  0.0015  0.0758  0.2713  2224-03-29 -0.0000  0.0020  0.0094  2241-02-24 -0.032  1.868  6.210  2232-09-22
 2300  0.0020  0.0763  0.2757  2374-03-22  0.0000  0.0020  0.0078  2392-11-18 -0.056  1.866  6.434  2346-09-23
 2400  0.0027  0.0757  0.2658  2449-03-18 -0.0000  0.0020 -0.0093  2444-02-08 -0.060  1.832  6.421  2475-09-22
 2500  0.0025  0.0758  0.2648  2542-03-25 -0.0000  0.0020 -0.0090  2532-01-21 -0.064  1.830  5.918  2585-09-22
 2600  0.0025  0.0762  0.2706  2692-03-18  0.0000  0.0020  0.0086  2687-01-10 -0.058  1.857 -5.950  2617-03-20
 2700  0.0016  0.0754  0.2610  2710-03-30 -0.0000  0.0021  0.0086  2728-10-28 -0.039  1.844  6.419  2718-09-23
 2800  0.0012  0.0759 -0.2650  2847-09-23  0.0000  0.0021  0.0080  2840-12-27 -0.029  1.868  6.414  2847-09-22
 2900  0.0021  0.0760 -0.2608  2975-10-03 -0.0000  0.0021 -0.0096  2970-01-26 -0.052  1.839  6.113  2957-09-22
 3000  0.0022  0.0690 -0.2038  3000-09-25 -0.0006  0.0022 -0.0060  3000-01-09  0.211  2.173  3.442  3000-10-23
Seasons, all years    0.006   2.044  -6.831  0047-03-21
Other 8, all years    0.031   1.768  -5.579  0126-02-18
```

</details>

<details>
<summary>C480</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0763  0.2806  0569-03-14 -0.0000  0.0011  0.0058 -1918-10-03  0.021  1.857 -6.665  0047-03-21
-2000 -0.0029  0.0775  0.2563 -1944-02-28 -0.0000  0.0013  0.0058 -1918-10-03  0.078  1.907 -5.739 -1908-03-21
-1900 -0.0021  0.0771  0.2542 -1851-03-07  0.0000  0.0012  0.0056 -1846-09-14  0.043  1.872  5.312 -1807-09-22
-1800 -0.0028  0.0769  0.2539 -1758-03-14 -0.0000  0.0012 -0.0048 -1792-12-10  0.078  1.848 -5.266 -1775-03-22
-1700 -0.0024  0.0773  0.2618 -1683-03-11  0.0000  0.0012  0.0046 -1667-10-03  0.049  1.867 -5.932 -1665-03-22
-1600 -0.0026  0.0769  0.2613 -1515-03-13 -0.0000  0.0012 -0.0045 -1539-08-10  0.067  1.891 -5.603 -1536-03-21
-1500 -0.0018  0.0769  0.2601 -1404-03-03 -0.0000  0.0011  0.0054 -1424-10-11  0.035  1.892 -5.928 -1422-03-21
-1400 -0.0016  0.0771  0.2547 -1311-03-11  0.0000  0.0012  0.0049 -1384-09-27  0.047  1.882 -5.371 -1347-02-18
-1300 -0.0026  0.0766  0.2626 -1236-03-07 -0.0000  0.0011  0.0051 -1251-06-19  0.062  1.845 -5.992 -1293-03-22
-1200 -0.0042  0.0772  0.2593 -1161-03-04  0.0000  0.0011  0.0049 -1173-10-09  0.109  1.862 -5.899 -1183-03-21
-1100 -0.0041  0.0768  0.2593 -1068-03-10  0.0000  0.0011  0.0048 -1085-09-08  0.096  1.869 -6.155 -1050-03-21
-1000 -0.0028  0.0765 -0.2620  -967-09-12 -0.0000  0.0011  0.0050  -978-10-25  0.065  1.892 -5.939  -940-03-21
 -900 -0.0026  0.0770  0.2634  -807-03-21  0.0000  0.0010 -0.0040  -831-12-06  0.062  1.885 -6.480  -807-03-21
 -800 -0.0039  0.0765 -0.2604  -799-09-15 -0.0000  0.0010  0.0044  -786-09-01  0.096  1.855  5.539  -710-09-22
 -700 -0.0050  0.0767 -0.2633  -670-09-16 -0.0000  0.0010  0.0048  -679-10-06  0.125  1.839 -6.065  -678-03-21
 -600 -0.0048  0.0769 -0.2663  -595-09-12  0.0000  0.0010  0.0044  -524-10-25  0.113  1.864 -6.133  -568-03-21
 -500 -0.0018  0.0761 -0.2656  -427-09-15 -0.0000  0.0010  0.0056  -492-10-24  0.049  1.882 -6.167  -435-03-21
 -400 -0.0026  0.0768 -0.2633  -392-09-18  0.0000  0.0010  0.0041  -396-09-28  0.056  1.884 -6.318  -325-03-21
 -300 -0.0024  0.0765 -0.2636  -259-09-19  0.0000  0.0010  0.0044  -241-10-25  0.067  1.860  5.794  -205-09-23
 -200 -0.0045  0.0764  0.2611  -139-03-07 -0.0000  0.0010  0.0044  -153-10-07  0.103  1.833 -6.186  -196-03-21
 -100 -0.0018  0.0769 -0.2682  -091-09-23  0.0000  0.0010  0.0047  -006-10-24  0.049  1.862 -6.145  -082-03-21
    0  0.0003  0.0761  0.2684  0047-03-21 -0.0000  0.0010 -0.0039  0002-09-25 -0.018  1.863 -6.665  0047-03-21
  100  0.0001  0.0762  0.2722  0197-03-14 -0.0000  0.0010  0.0037  0146-09-18  0.005  1.879 -6.029  0180-03-20
  200 -0.0023  0.0766 -0.2660  0298-09-15  0.0000  0.0010 -0.0040  0289-01-07  0.050  1.863 -6.360  0290-03-21
  300 -0.0037  0.0759 -0.2699  0316-09-26 -0.0000  0.0010  0.0046  0333-10-06  0.099  1.838  5.905  0391-09-23
  400 -0.0010  0.0766  0.2643  0494-03-18  0.0000  0.0010  0.0043  0484-02-12  0.019  1.845 -6.115  0419-03-21
  500  0.0010  0.0762  0.2806  0569-03-14  0.0000  0.0010 -0.0041  0563-12-28 -0.023  1.850 -6.516  0533-03-20
  600  0.0007  0.0759 -0.2720  0688-09-26 -0.0000  0.0010  0.0038  0632-09-18 -0.022  1.881 -6.443  0662-03-21
  700 -0.0025  0.0766  0.2713  0737-03-18  0.0000  0.0010 -0.0048  0775-01-08  0.063  1.875 -6.266  0772-03-20
  800 -0.0034  0.0757 -0.2768  0856-09-29 -0.0000  0.0010 -0.0046  0807-01-06  0.084  1.828  6.227  0892-09-22
  900 -0.0004  0.0761 -0.2625  0931-09-26 -0.0000  0.0010  0.0043  0974-11-04  0.011  1.839 -6.244  0905-03-20
 1000  0.0005  0.0762  0.2681  1055-03-15  0.0000  0.0010 -0.0038  1073-12-31 -0.009  1.844 -6.167  1015-03-21
 1100  0.0002  0.0756 -0.2712  1174-09-26 -0.0000  0.0010  0.0040  1112-07-12 -0.007  1.866  6.360  1135-09-24
 1200 -0.0017  0.0762 -0.2662  1228-09-29  0.0000  0.0010 -0.0051  1293-01-05  0.047  1.872 -6.070  1277-03-20
 1300 -0.0015  0.0759 -0.2735  1303-09-27  0.0000  0.0010 -0.0042  1317-01-06  0.031  1.842  6.407  1378-09-23
 1400  0.0011  0.0757  0.2685  1462-03-18 -0.0000  0.0010 -0.0040  1459-04-11 -0.023  1.828  6.045  1488-09-22
 1500  0.0014  0.0762 -0.2662  1546-09-27  0.0000  0.0010 -0.0049  1583-12-26 -0.042  1.845  6.059  1507-09-24
 1600  0.0018  0.0756  0.2646  1684-03-24 -0.0000  0.0010 -0.0045  1631-12-19 -0.036  1.842  6.257  1617-09-23
 1700 -0.0001  0.0757  0.2655  1759-03-22 -0.0000  0.0010 -0.0043  1779-01-06 -0.006  1.870  6.173  1750-09-23
 1800  0.0004  0.0760  0.2692  1834-03-19  0.0000  0.0010 -0.0040  1830-04-21  0.001  1.861  6.339  1860-09-22
 1900  0.0025  0.0755  0.2664  1927-03-26 -0.0000  0.0010 -0.0041  1905-04-26 -0.068  1.816  6.200  1993-09-23
 2000  0.0027  0.0759  0.2696  2002-03-22  0.0000  0.0010 -0.0044  2053-12-30 -0.058  1.833 -6.196  2002-03-20
 2100  0.0025  0.0756 -0.2648  2121-10-03  0.0000  0.0011  0.0050  2121-03-16 -0.070  1.838  6.268  2103-09-23
 2200  0.0004  0.0754 -0.2703  2289-10-06 -0.0000  0.0011 -0.0047  2289-01-11 -0.005  1.862  6.299  2232-09-22
 2300  0.0020  0.0759  0.2691  2374-03-22  0.0000  0.0011  0.0042  2364-03-25 -0.056  1.860  6.295  2346-09-23
 2400  0.0027  0.0754  0.2664  2449-03-18 -0.0000  0.0011 -0.0046  2444-02-08 -0.059  1.828  6.417  2475-09-22
 2500  0.0023  0.0755  0.2626  2542-03-25  0.0000  0.0012  0.0051  2557-06-20 -0.058  1.820  5.848  2585-09-22
 2600  0.0030  0.0758 -0.2624  2661-10-07  0.0000  0.0012  0.0045  2679-03-03 -0.069  1.845  5.947  2608-09-22
 2700  0.0018  0.0752 -0.2566  2736-10-03 -0.0000  0.0012 -0.0051  2799-01-04 -0.044  1.837  6.356  2718-09-23
 2800  0.0027  0.0756 -0.2657  2811-09-30  0.0000  0.0012  0.0052  2898-03-19 -0.065  1.865  6.248  2847-09-22
 2900  0.0024  0.0756 -0.2611  2940-09-30 -0.0000  0.0013  0.0056  2963-07-19 -0.059  1.834  6.057  2957-09-22
 3000  0.0010  0.0689 -0.2042  3000-09-26 -0.0004  0.0014 -0.0043  3000-09-20  0.240  2.168  3.438  3000-10-23
Seasons, all years    0.004   2.037  -6.665  0047-03-21
Other 8, all years    0.030   1.761  -5.593  0143-07-24
```

</details>

<details>
<summary>C640</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0010  0.0762  0.2781  0569-03-14  0.0000  0.0007  0.0043 -1823-02-10  0.023  1.857 -6.587  0047-03-21
-2000 -0.0029  0.0774  0.2541 -1944-02-28 -0.0000  0.0010  0.0041 -1918-10-02  0.079  1.906 -5.607 -1908-03-21
-1900 -0.0025  0.0771  0.2537 -1851-03-07  0.0000  0.0009  0.0043 -1823-02-10  0.052  1.872  5.364 -1899-04-22
-1800 -0.0026  0.0768  0.2551 -1758-03-14 -0.0000  0.0010 -0.0040 -1776-12-17  0.074  1.846 -5.140 -1775-03-22
-1700 -0.0034  0.0773  0.2598 -1683-03-11  0.0000  0.0009  0.0035 -1651-10-12  0.074  1.867 -5.817 -1665-03-22
-1600 -0.0025  0.0768  0.2621 -1515-03-13  0.0000  0.0008 -0.0038 -1562-02-21  0.066  1.890 -5.627 -1536-03-21
-1500 -0.0025  0.0769  0.2587 -1404-03-03 -0.0000  0.0008  0.0038 -1424-10-12  0.051  1.892 -5.894 -1422-03-21
-1400 -0.0017  0.0770  0.2530 -1329-03-01  0.0000  0.0008 -0.0032 -1392-08-29  0.049  1.881 -5.363 -1347-02-18
-1300 -0.0027  0.0766  0.2632 -1236-03-07  0.0000  0.0008  0.0036 -1213-10-18  0.065  1.845 -5.976 -1293-03-22
-1200 -0.0045  0.0772 -0.2614 -1135-09-08 -0.0000  0.0007 -0.0030 -1194-11-20  0.115  1.861 -5.865 -1183-03-21
-1100 -0.0036  0.0768  0.2591 -1068-03-10  0.0000  0.0007  0.0027 -1085-09-07  0.083  1.869 -6.113 -1050-03-21
-1000 -0.0035  0.0766 -0.2654  -967-09-12 -0.0000  0.0007  0.0037  -978-10-25  0.083  1.892 -5.934  -940-03-21
 -900 -0.0019  0.0770  0.2612  -807-03-21 -0.0000  0.0006  0.0027  -882-09-28  0.044  1.885 -6.433  -807-03-21
 -800 -0.0045  0.0765 -0.2596  -781-09-26  0.0000  0.0006  0.0027  -719-10-24  0.110  1.857  5.622  -710-09-22
 -700 -0.0049  0.0767 -0.2621  -670-09-16 -0.0000  0.0006  0.0034  -679-10-06  0.123  1.838 -6.011  -678-03-21
 -600 -0.0046  0.0769 -0.2648  -595-09-12  0.0000  0.0006  0.0025  -572-11-15  0.108  1.863 -6.222  -568-03-21
 -500 -0.0023  0.0761  0.2657  -418-03-14  0.0000  0.0006  0.0031  -492-10-24  0.061  1.881 -6.147  -435-03-21
 -400 -0.0020  0.0767  0.2631  -343-03-10 -0.0000  0.0006 -0.0028  -381-01-09  0.042  1.882 -6.307  -325-03-21
 -300 -0.0031  0.0765 -0.2626  -259-09-19 -0.0000  0.0006  0.0027  -233-10-23  0.082  1.860  5.746  -205-09-23
 -200 -0.0038  0.0763  0.2620  -121-03-18  0.0000  0.0006 -0.0024  -174-12-27  0.087  1.831 -6.238  -192-03-21
 -100 -0.0019  0.0769  0.2674  -046-03-15  0.0000  0.0006  0.0026  -006-10-24  0.052  1.863 -6.238  -082-03-21
    0  0.0004  0.0761  0.2689  0029-03-11  0.0000  0.0006  0.0026  0010-10-29 -0.020  1.862 -6.587  0047-03-21
  100  0.0011  0.0762  0.2714  0197-03-14 -0.0000  0.0006 -0.0022  0181-09-02 -0.018  1.879 -6.043  0161-03-20
  200 -0.0025  0.0766 -0.2644  0298-09-15 -0.0000  0.0006  0.0022  0261-10-19  0.054  1.862 -6.407  0290-03-21
  300 -0.0026  0.0759 -0.2695  0316-09-26  0.0000  0.0006  0.0024  0333-10-06  0.072  1.836  5.825  0391-09-23
  400 -0.0010  0.0766  0.2659  0494-03-18 -0.0000  0.0006  0.0023  0469-06-05  0.020  1.845 -6.145  0419-03-21
  500  0.0015  0.0762  0.2781  0569-03-14 -0.0000  0.0006  0.0025  0528-10-17 -0.034  1.850 -6.464  0533-03-20
  600  0.0009  0.0759 -0.2710  0688-09-26  0.0000  0.0006  0.0024  0674-06-20 -0.026  1.882 -6.444  0662-03-21
  700 -0.0031  0.0766 -0.2714  0763-09-23 -0.0000  0.0006 -0.0024  0701-07-22  0.079  1.874  6.275  0763-09-24
  800 -0.0033  0.0758 -0.2712  0856-09-29 -0.0000  0.0006 -0.0024  0870-12-18  0.080  1.828  6.192  0892-09-22
  900 -0.0019  0.0760 -0.2685  0931-09-26  0.0000  0.0006 -0.0024  0984-11-23  0.046  1.838 -6.256  0905-03-20
 1000  0.0003  0.0762 -0.2698  1006-09-23 -0.0000  0.0006 -0.0027  1018-01-12 -0.004  1.845  6.144  1006-09-24
 1100 -0.0013  0.0756 -0.2714  1174-09-26  0.0000  0.0006  0.0022  1128-10-01  0.030  1.865  6.414  1135-09-24
 1200 -0.0023  0.0762 -0.2654  1228-09-29  0.0000  0.0006 -0.0028  1293-01-05  0.062  1.872 -6.124  1277-03-20
 1300 -0.0018  0.0759 -0.2729  1303-09-27 -0.0000  0.0006 -0.0030  1301-01-02  0.040  1.841  6.501  1378-09-23
 1400 -0.0000  0.0756  0.2662  1480-03-28 -0.0000  0.0006  0.0024  1488-02-10  0.004  1.826  6.040  1488-09-22
 1500  0.0021  0.0762  0.2670  1591-03-19  0.0000  0.0006 -0.0027  1583-12-26 -0.061  1.845 -6.041  1520-03-20
 1600  0.0015  0.0756  0.2640  1666-03-15  0.0000  0.0006 -0.0027  1631-12-19 -0.029  1.841  6.215  1617-09-23
 1700  0.0012  0.0757  0.2684  1759-03-22 -0.0000  0.0006 -0.0031  1779-01-05 -0.036  1.871  6.167  1750-09-23
 1800  0.0015  0.0759  0.2676  1834-03-19 -0.0000  0.0006  0.0029  1815-11-23 -0.026  1.859  6.289  1860-09-22
 1900  0.0036  0.0755  0.2655  1927-03-26 -0.0000  0.0006  0.0025  1974-02-14 -0.094  1.817  6.177  1993-09-23
 2000  0.0049  0.0760  0.2738  2002-03-22  0.0000  0.0007 -0.0030  2006-01-12 -0.112  1.835 -6.315  2002-03-20
 2100  0.0029  0.0756 -0.2640  2196-09-29 -0.0000  0.0007  0.0025  2153-03-14 -0.079  1.837  6.238  2103-09-23
 2200  0.0023  0.0755  0.2713  2206-03-19  0.0000  0.0007 -0.0030  2265-01-10 -0.052  1.862  6.338  2232-09-22
 2300  0.0020  0.0759  0.2682  2374-03-22 -0.0000  0.0007  0.0030  2335-07-12 -0.056  1.860  6.278  2346-09-23
 2400  0.0026  0.0754  0.2656  2449-03-18  0.0000  0.0008 -0.0032  2468-01-19 -0.056  1.828  6.460  2475-09-22
 2500  0.0021  0.0755  0.2655  2542-03-25  0.0000  0.0008 -0.0036  2532-01-06 -0.053  1.820  5.887  2585-09-22
 2600  0.0009  0.0758 -0.2640  2643-09-27  0.0000  0.0008 -0.0033  2664-12-18 -0.018  1.844  5.994  2608-09-22
 2700  0.0010  0.0751 -0.2602  2736-10-03  0.0000  0.0009 -0.0037  2767-01-14 -0.024  1.835  6.400  2718-09-23
 2800 -0.0001  0.0755 -0.2666  2811-09-30 -0.0000  0.0009  0.0036  2855-05-30  0.003  1.864  6.226  2847-09-22
 2900  0.0011  0.0755 -0.2628  2940-09-30 -0.0000  0.0010  0.0038  2986-02-12 -0.027  1.832  6.025  2957-09-22
 3000 -0.0003  0.0685 -0.2059  3000-09-26 -0.0001  0.0010 -0.0024  3000-09-20  0.277  2.165  3.466  3000-10-23
Seasons, all years    0.006   2.037  -6.587  0047-03-21
Other 8, all years    0.032   1.760  -5.645  0143-07-24
```

</details>

<details>
<summary>C720</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0009  0.0762  0.2782  0569-03-14  0.0000  0.0007  0.0043 -1823-02-10  0.022  1.857 -6.600  0047-03-21
-2000 -0.0021  0.0774  0.2553 -1944-02-28 -0.0000  0.0010 -0.0040 -1999-02-05  0.058  1.905 -5.622 -1908-03-21
-1900 -0.0017  0.0770  0.2553 -1851-03-07  0.0000  0.0009  0.0043 -1823-02-10  0.034  1.871  5.334 -1899-04-22
-1800 -0.0018  0.0768  0.2547 -1758-03-14  0.0000  0.0009 -0.0038 -1776-12-17  0.053  1.846 -5.172 -1775-03-22
-1700 -0.0026  0.0773  0.2599 -1683-03-11  0.0000  0.0009 -0.0036 -1682-01-15  0.054  1.867 -5.819 -1665-03-22
-1600 -0.0019  0.0768  0.2626 -1515-03-13  0.0000  0.0008 -0.0036 -1562-02-21  0.050  1.889 -5.654 -1536-03-21
-1500 -0.0020  0.0769  0.2593 -1404-03-03 -0.0000  0.0008  0.0038 -1424-10-12  0.039  1.892 -5.884 -1422-03-21
-1400 -0.0016  0.0771  0.2528 -1311-03-11  0.0000  0.0008 -0.0030 -1392-08-29  0.046  1.882 -5.386 -1347-02-18
-1300 -0.0025  0.0766  0.2639 -1236-03-07  0.0000  0.0008  0.0033 -1213-10-18  0.060  1.845 -5.991 -1293-03-22
-1200 -0.0049  0.0772 -0.2610 -1135-09-08 -0.0000  0.0007 -0.0029 -1194-11-20  0.124  1.861 -5.866 -1183-03-21
-1100 -0.0039  0.0768  0.2590 -1068-03-10  0.0000  0.0007  0.0026 -1034-11-15  0.091  1.869 -6.096 -1050-03-21
-1000 -0.0038  0.0766 -0.2653  -967-09-12 -0.0000  0.0007  0.0035  -978-10-25  0.091  1.893 -5.912  -940-03-21
 -900 -0.0027  0.0770  0.2595  -807-03-21 -0.0000  0.0006  0.0026  -887-11-20  0.063  1.884 -6.390  -807-03-21
 -800 -0.0049  0.0765 -0.2592  -799-09-15  0.0000  0.0006  0.0027  -719-10-24  0.119  1.856  5.617  -710-09-22
 -700 -0.0054  0.0767 -0.2626  -670-09-16 -0.0000  0.0006  0.0032  -679-10-06  0.135  1.839 -5.979  -678-03-21
 -600 -0.0050  0.0769 -0.2649  -595-09-12  0.0000  0.0006  0.0025  -572-11-15  0.117  1.863 -6.215  -568-03-21
 -500 -0.0026  0.0762  0.2650  -418-03-14 -0.0000  0.0006  0.0029  -492-10-24  0.067  1.881 -6.144  -435-03-21
 -400 -0.0020  0.0767  0.2631  -343-03-10 -0.0000  0.0006 -0.0026  -381-01-09  0.043  1.882 -6.347  -325-03-21
 -300 -0.0030  0.0766 -0.2627  -259-09-19  0.0000  0.0006  0.0025  -233-10-23  0.081  1.861  5.756  -205-09-23
 -200 -0.0038  0.0763  0.2623  -121-03-18  0.0000  0.0006  0.0023  -153-10-07  0.087  1.830 -6.239  -192-03-21
 -100 -0.0015  0.0769  0.2678  -046-03-15  0.0000  0.0006  0.0024  -006-10-24  0.042  1.862 -6.262  -082-03-21
    0  0.0006  0.0761  0.2694  0029-03-11 -0.0000  0.0006  0.0024  0010-10-30 -0.024  1.863 -6.600  0047-03-21
  100  0.0013  0.0762  0.2717  0197-03-14 -0.0000  0.0006  0.0021  0188-07-19 -0.025  1.880 -6.047  0161-03-20
  200 -0.0021  0.0766 -0.2649  0298-09-15  0.0000  0.0006  0.0021  0262-10-07  0.046  1.862 -6.394  0290-03-21
  300 -0.0025  0.0759 -0.2689  0316-09-26  0.0000  0.0006  0.0023  0381-09-29  0.070  1.836  5.843  0391-09-23
  400 -0.0008  0.0766  0.2664  0494-03-18 -0.0000  0.0006  0.0022  0469-06-05  0.015  1.844 -6.164  0419-03-21
  500  0.0015  0.0761  0.2782  0569-03-14 -0.0000  0.0006 -0.0023  0532-01-13 -0.035  1.849 -6.454  0533-03-20
  600  0.0009  0.0759 -0.2711  0688-09-26  0.0000  0.0006  0.0022  0674-06-20 -0.026  1.881 -6.436  0662-03-21
  700 -0.0032  0.0766 -0.2714  0763-09-23 -0.0000  0.0006 -0.0022  0701-07-22  0.081  1.874  6.274  0763-09-24
  800 -0.0032  0.0758 -0.2717  0856-09-29 -0.0000  0.0006 -0.0023  0840-09-26  0.079  1.828  6.190  0892-09-22
  900 -0.0020  0.0760 -0.2681  0931-09-26  0.0000  0.0006 -0.0022  0978-01-15  0.049  1.838 -6.250  0905-03-20
 1000  0.0002  0.0762 -0.2697  1006-09-23 -0.0000  0.0006 -0.0026  1018-01-12 -0.003  1.844  6.143  1006-09-24
 1100 -0.0012  0.0756 -0.2709  1174-09-26  0.0000  0.0006  0.0020  1128-10-01  0.027  1.864  6.389  1135-09-24
 1200 -0.0024  0.0762 -0.2656  1228-09-29  0.0000  0.0006 -0.0026  1293-01-04  0.064  1.872 -6.130  1277-03-20
 1300 -0.0018  0.0759 -0.2732  1303-09-27 -0.0000  0.0006 -0.0028  1301-01-02  0.038  1.842  6.500  1378-09-23
 1400  0.0001  0.0756  0.2661  1480-03-28 -0.0000  0.0006  0.0022  1496-06-13  0.002  1.826  6.025  1488-09-22
 1500  0.0021  0.0762  0.2683  1591-03-19  0.0000  0.0006 -0.0025  1583-12-26 -0.061  1.846 -6.050  1520-03-20
 1600  0.0015  0.0756  0.2647  1684-03-24  0.0000  0.0006 -0.0025  1631-12-19 -0.029  1.841  6.209  1617-09-23
 1700  0.0011  0.0757  0.2674  1759-03-22 -0.0000  0.0006 -0.0030  1779-01-05 -0.035  1.871  6.144  1750-09-23
 1800  0.0014  0.0759  0.2679  1834-03-19 -0.0000  0.0006  0.0027  1815-11-23 -0.024  1.859  6.330  1860-09-22
 1900  0.0033  0.0755  0.2659  1927-03-26 -0.0000  0.0006 -0.0024  1956-10-26 -0.087  1.817  6.194  1993-09-23
 2000  0.0047  0.0760  0.2740  2002-03-22  0.0000  0.0006 -0.0029  2006-01-12 -0.107  1.835 -6.319  2002-03-20
 2100  0.0026  0.0756 -0.2639  2196-09-29  0.0000  0.0007 -0.0024  2141-12-11 -0.072  1.837  6.254  2103-09-23
 2200  0.0019  0.0754  0.2705  2206-03-19 -0.0000  0.0007 -0.0030  2288-12-27 -0.041  1.862  6.340  2232-09-22
 2300  0.0019  0.0759  0.2684  2374-03-22 -0.0000  0.0007  0.0028  2335-07-12 -0.052  1.860  6.288  2346-09-23
 2400  0.0022  0.0754  0.2637  2449-03-18  0.0000  0.0008 -0.0032  2468-01-19 -0.048  1.828  6.470  2475-09-22
 2500  0.0021  0.0755  0.2650  2542-03-25  0.0000  0.0008 -0.0035  2532-01-06 -0.053  1.819  5.874  2585-09-22
 2600  0.0010  0.0757 -0.2638  2643-09-27 -0.0000  0.0008 -0.0034  2664-12-18 -0.022  1.843  5.990  2608-09-22
 2700  0.0012  0.0751 -0.2614  2736-10-03  0.0000  0.0009 -0.0037  2751-01-11 -0.029  1.835  6.396  2718-09-23
 2800  0.0005  0.0755 -0.2673  2811-09-30 -0.0000  0.0009  0.0037  2856-05-18 -0.011  1.864  6.178  2847-09-22
 2900  0.0017  0.0755 -0.2618  2940-09-30  0.0000  0.0010  0.0038  2986-02-12 -0.041  1.832  6.029  2957-09-22
 3000 -0.0006  0.0686 -0.2063  3000-09-26 -0.0001  0.0010  0.0024  3000-04-16  0.283  2.166  3.480  3000-10-23
Seasons, all years    0.005   2.037  -6.600  0047-03-21
Other 8, all years    0.031   1.760  -5.655  0143-07-24
```

</details>

<details>
<summary>U96 · 2000B ceiling</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0000  0.0675 -0.3901  -241-10-01  0.0000  0.0273  0.1089  -882-09-17  0.000  1.642  7.480  2619-11-23
-2000 -0.0027  0.0706 -0.2799 -1918-09-09 -0.0001  0.0272 -0.0925 -1929-06-06  0.070  1.713  5.141 -1942-09-22
-1900  0.0012  0.0695 -0.2824 -1830-08-28  0.0001  0.0275 -0.0924 -1827-12-14 -0.037  1.669  5.883 -1830-08-24
-1800  0.0045  0.0657 -0.3001 -1772-08-27 -0.0001  0.0274 -0.0957 -1782-06-28 -0.104  1.592  6.316 -1772-08-24
-1700 -0.0010  0.0691  0.2765 -1618-12-18 -0.0000  0.0275 -0.0974 -1640-12-19  0.018  1.693 -5.916 -1618-12-20
-1600 -0.0032  0.0741 -0.3016 -1595-08-22  0.0001  0.0275  0.0975 -1555-09-01  0.083  1.780  6.957 -1595-08-24
-1500 -0.0029  0.0727 -0.2797 -1490-12-29 -0.0000  0.0275 -0.0938 -1437-12-26  0.067  1.772 -5.988 -1441-01-19
-1400  0.0011  0.0684  0.3114 -1380-01-07 -0.0000  0.0276  0.0994 -1352-09-08 -0.023  1.688 -6.574 -1381-12-21
-1300  0.0053  0.0683 -0.2784 -1231-12-06  0.0000  0.0272  0.0944 -1272-09-05 -0.134  1.660 -5.539 -1263-01-19
-1200  0.0013  0.0701 -0.2858 -1157-09-11 -0.0001  0.0277 -0.0975 -1138-12-20 -0.028  1.696 -6.174 -1145-01-19
-1100 -0.0026  0.0734  0.2481 -1062-07-28  0.0001  0.0274  0.1006 -1085-09-10  0.060  1.787 -5.661 -1062-07-25
-1000 -0.0018  0.0715 -0.2737  -922-09-15 -0.0000  0.0273 -0.0933  -935-12-28  0.048  1.712  6.176  -922-09-23
 -900  0.0027  0.0667 -0.2735  -890-09-12 -0.0001  0.0275  0.1089  -882-09-17 -0.069  1.615 -5.590  -884-07-25
 -800 -0.0043  0.0653 -0.2862  -727-09-30  0.0001  0.0274 -0.0932  -778-06-30  0.107  1.619  5.817  -711-09-22
 -700 -0.0039  0.0678  0.2767  -604-12-25  0.0000  0.0274  0.0900  -698-08-14  0.092  1.642 -5.766  -604-12-20
 -600  0.0076  0.0679  0.2707  -523-10-21 -0.0000  0.0275 -0.0922  -575-07-07 -0.182  1.629 -5.916  -523-10-23
 -500  0.0087  0.0665 -0.2532  -436-09-25 -0.0000  0.0275 -0.1060  -472-01-13 -0.214  1.629  5.798  -436-09-23
 -400 -0.0011  0.0633 -0.2298  -317-03-27 -0.0000  0.0272  0.0888  -324-09-02  0.028  1.558 -5.535  -372-07-24
 -300 -0.0156  0.0660 -0.3901  -241-10-01  0.0000  0.0274 -0.0932  -205-01-14  0.379  1.604  7.431  -241-09-23
 -200 -0.0051  0.0705 -0.2875  -161-09-18  0.0000  0.0274  0.0918  -162-01-18  0.125  1.717 -6.240  -113-02-18
 -100  0.0045  0.0739 -0.2779  -062-11-03  0.0000  0.0272  0.0980  -067-12-09 -0.109  1.791  6.443  -063-09-23
    0  0.0113  0.0684  0.2684  0094-01-10 -0.0000  0.0274  0.0997  0082-10-03 -0.276  1.653 -5.809  0048-08-23
  100  0.0065  0.0662  0.2843  0149-12-23 -0.0000  0.0273  0.0925  0178-09-04 -0.157  1.613 -6.432  0149-12-21
  200 -0.0034  0.0712 -0.2765  0261-10-14 -0.0001  0.0271  0.0919  0281-03-13  0.081  1.737  5.940  0293-12-21
  300 -0.0060  0.0709 -0.2983  0301-01-10  0.0001  0.0275 -0.0931  0331-11-12  0.149  1.713  6.142  0300-12-21
  400 -0.0106  0.0680 -0.2558  0420-01-15 -0.0000  0.0273  0.0885  0428-04-02  0.254  1.658  5.844  0420-01-20
  500 -0.0008  0.0655 -0.2915  0504-10-02 -0.0000  0.0271 -0.0970  0587-12-31  0.022  1.623  5.890  0504-10-23
  600  0.0048  0.0670  0.2666  0647-08-17  0.0000  0.0274 -0.1040  0679-02-15 -0.121  1.630 -5.914  0647-08-24
  700  0.0111  0.0710  0.2837  0724-05-19 -0.0000  0.0273  0.1012  0755-10-20 -0.267  1.705 -6.571  0724-05-22
  800  0.0053  0.0709  0.2799  0823-01-16  0.0000  0.0272 -0.0941  0855-01-02 -0.133  1.726 -6.013  0823-01-20
  900 -0.0056  0.0705 -0.2809  0972-12-25  0.0000  0.0272  0.0915  0930-04-05  0.139  1.713 -5.694  0961-11-21
 1000 -0.0101  0.0638  0.2282  1034-01-28 -0.0000  0.0273 -0.0932  1058-01-09  0.242  1.551 -5.245  1080-08-23
 1100 -0.0083  0.0633  0.2301  1198-12-05  0.0000  0.0271 -0.0966  1149-02-23  0.207  1.536 -4.685  1124-02-19
 1200  0.0071  0.0655 -0.2532  1279-01-13 -0.0000  0.0272 -0.1004  1245-01-13 -0.178  1.594 -5.103  1245-11-21
 1300  0.0099  0.0662  0.2937  1301-01-25  0.0000  0.0273 -0.0929  1333-01-19 -0.236  1.617 -5.638  1301-01-20
 1400  0.0039  0.0638 -0.2581  1468-10-29  0.0000  0.0270  0.0931  1432-04-05 -0.100  1.556 -5.301  1497-11-21
 1500 -0.0010  0.0632  0.2229  1596-03-08 -0.0001  0.0272 -0.0912  1578-11-05  0.029  1.542  5.140  1544-07-23
 1600 -0.0065  0.0639 -0.2365  1687-10-27  0.0000  0.0271  0.0995  1635-04-12  0.155  1.543  4.859  1611-04-20
 1700 -0.0051  0.0700  0.2490  1750-09-29  0.0000  0.0271  0.0932  1799-10-04  0.129  1.695 -5.670  1755-02-18
 1800 -0.0060  0.0696 -0.2582  1890-11-14 -0.0000  0.0271 -0.0894  1838-03-01  0.140  1.702 -5.515  1833-03-20
 1900  0.0112  0.0658  0.2626  1993-09-24  0.0000  0.0271 -0.1028  1926-02-08 -0.269  1.600 -6.383  1993-09-23
 2000  0.0063  0.0659  0.2936  2054-01-17 -0.0000  0.0270  0.1000  2002-10-12 -0.158  1.577 -6.130  2054-01-19
 2100  0.0002  0.0714 -0.2929  2121-02-10  0.0000  0.0270 -0.0937  2193-02-08  0.000  1.742 -6.072  2156-03-20
 2200 -0.0089  0.0674 -0.2748  2287-02-06  0.0000  0.0272 -0.0946  2209-02-11  0.212  1.676  5.642  2287-02-18
 2300 -0.0025  0.0683 -0.2821  2306-02-07 -0.0001  0.0270 -0.1032  2396-02-16  0.064  1.658 -5.420  2393-05-20
 2400  0.0023  0.0643  0.2499  2413-12-20  0.0000  0.0271 -0.0993  2412-02-07 -0.060  1.556 -5.761  2413-12-21
 2500  0.0040  0.0606  0.2435  2540-01-18 -0.0000  0.0270 -0.0951  2580-01-13 -0.094  1.467  5.218  2543-02-19
 2600  0.0010  0.0641 -0.3190  2619-11-22 -0.0000  0.0270  0.0909  2698-06-05 -0.026  1.556  7.480  2619-11-23
 2700 -0.0039  0.0637  0.2453  2775-02-20  0.0001  0.0270  0.0880  2702-12-06  0.097  1.558 -5.815  2775-02-19
 2800 -0.0000  0.0625  0.2348  2831-01-10 -0.0001  0.0270  0.0920  2859-09-22 -0.002  1.520 -4.990  2849-12-21
 2900  0.0009  0.0581  0.2240  2965-09-23  0.0000  0.0269  0.0939  2950-11-07 -0.018  1.408 -5.490  2965-09-22
 3000 -0.0084  0.0608  0.1394  3000-06-23  0.0008  0.0262 -0.0616  3000-08-26  0.300  1.487 -3.100  3000-06-20
Seasons, all years    0.046   1.642   7.431  -241-09-23
Other 8, all years   -0.023   1.642   7.480  2619-11-23
```

</details>

<details>
<summary>U256 · 2000B ceiling</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0000  0.0090  0.0522 -1358-02-15 -0.0000  0.0029  0.0176 -1846-09-14  0.000  0.218  1.170  -175-01-19
-2000 -0.0002  0.0126 -0.0462 -1926-05-10 -0.0000  0.0036  0.0137 -1932-01-05  0.004  0.309 -1.078 -1990-05-24
-1900  0.0007  0.0112 -0.0358 -1878-04-17  0.0000  0.0036  0.0176 -1846-09-14 -0.019  0.268  0.823 -1878-04-22
-1800 -0.0003  0.0103  0.0408 -1786-10-05 -0.0000  0.0033  0.0127 -1790-08-27  0.008  0.250 -0.901 -1736-03-21
-1700 -0.0005  0.0089 -0.0394 -1656-12-13  0.0000  0.0034  0.0129 -1610-12-24  0.011  0.219  0.789 -1675-09-23
-1600 -0.0001  0.0094 -0.0393 -1534-01-15 -0.0000  0.0032  0.0153 -1595-09-15  0.003  0.226  0.824 -1533-02-18
-1500 -0.0002  0.0101 -0.0405 -1496-10-15 -0.0000  0.0031  0.0113 -1429-11-19  0.005  0.244 -0.933 -1430-01-19
-1400  0.0012  0.0098  0.0522 -1358-02-15  0.0000  0.0031 -0.0130 -1301-11-30 -0.029  0.235 -1.156 -1358-02-19
-1300  0.0001  0.0083  0.0347 -1266-12-29 -0.0000  0.0030  0.0138 -1274-12-31 -0.003  0.200 -0.799 -1266-12-21
-1200 -0.0007  0.0080 -0.0323 -1171-12-01 -0.0000  0.0030  0.0119 -1109-09-22  0.017  0.193  0.679 -1171-11-21
-1100 -0.0012  0.0090 -0.0349 -1060-12-23  0.0000  0.0029  0.0120 -1061-09-08  0.028  0.219  0.797 -1060-12-20
-1000  0.0009  0.0075  0.0306  -944-01-02 -0.0000  0.0029  0.0124  -906-09-30 -0.021  0.183 -0.673  -945-12-21
 -900  0.0008  0.0068  0.0258  -862-01-05  0.0000  0.0029  0.0121  -858-09-17 -0.019  0.163 -0.562  -823-07-24
 -800  0.0005  0.0079 -0.0360  -775-10-29 -0.0000  0.0028  0.0124  -786-09-02 -0.012  0.193  0.704  -775-10-22
 -700 -0.0012  0.0081 -0.0367  -650-12-05 -0.0000  0.0028  0.0119  -695-10-17  0.029  0.196  0.771  -650-12-21
 -600 -0.0014  0.0084 -0.0326  -585-12-10  0.0000  0.0028  0.0119  -572-10-31  0.035  0.205  0.686  -538-04-21
 -500  0.0013  0.0077  0.0308  -476-08-31 -0.0000  0.0028  0.0141  -492-10-25 -0.032  0.188  0.647  -495-11-22
 -400  0.0009  0.0082 -0.0376  -301-09-10  0.0000  0.0029 -0.0120  -400-01-01 -0.021  0.203 -0.775  -382-11-21
 -300  0.0002  0.0079  0.0325  -239-09-20  0.0000  0.0028  0.0126  -289-11-01 -0.006  0.191  0.715  -265-10-23
 -200 -0.0021  0.0092 -0.0490  -175-01-20 -0.0000  0.0028 -0.0107  -161-11-04  0.050  0.226  1.170  -175-01-19
 -100 -0.0000  0.0090 -0.0355  -062-11-09  0.0000  0.0028  0.0134  -006-10-24  0.001  0.221  0.724  -017-12-21
    0  0.0016  0.0081  0.0333  0032-12-04 -0.0000  0.0028  0.0130  0042-10-17 -0.039  0.196 -0.703  0000-08-23
  100  0.0019  0.0086  0.0395  0125-12-30 -0.0000  0.0028  0.0123  0197-10-30 -0.047  0.211 -0.847  0125-12-21
  200 -0.0015  0.0096 -0.0471  0235-01-01  0.0000  0.0028 -0.0129  0249-01-20  0.036  0.235  1.037  0234-12-21
  300 -0.0026  0.0095  0.0426  0361-11-02 -0.0000  0.0028 -0.0134  0337-01-01  0.063  0.230 -0.899  0361-11-22
  400 -0.0007  0.0095 -0.0368  0457-10-16  0.0000  0.0028  0.0109  0491-12-22  0.016  0.229  0.775  0472-01-19
  500  0.0027  0.0092  0.0362  0534-12-21  0.0000  0.0029 -0.0140  0571-12-31 -0.066  0.223 -0.851  0534-12-21
  600  0.0016  0.0086 -0.0315  0630-09-25 -0.0000  0.0028  0.0122  0694-12-29 -0.040  0.208  0.747  0630-09-23
  700 -0.0013  0.0092 -0.0387  0791-10-17  0.0000  0.0028  0.0120  0755-10-18  0.032  0.223  0.807  0791-10-23
  800 -0.0021  0.0097 -0.0421  0870-10-13 -0.0000  0.0029 -0.0132  0823-01-01  0.051  0.237  0.811  0821-01-19
  900  0.0003  0.0090  0.0387  0931-09-05  0.0000  0.0028 -0.0119  0902-12-25 -0.007  0.218 -0.773  0931-09-23
 1000  0.0016  0.0084  0.0372  1008-10-24  0.0000  0.0028 -0.0116  1010-01-14 -0.038  0.200 -0.883  1008-10-23
 1100  0.0013  0.0079  0.0309  1166-09-20 -0.0000  0.0028  0.0112  1149-03-17 -0.032  0.190 -0.668  1121-12-22
 1200 -0.0020  0.0085  0.0380  1245-07-06  0.0000  0.0028 -0.0115  1237-01-23  0.048  0.208 -0.919  1245-06-21
 1300 -0.0004  0.0083 -0.0315  1328-03-04  0.0000  0.0028 -0.0114  1352-02-29  0.010  0.200 -0.703  1301-01-20
 1400 -0.0003  0.0075 -0.0317  1465-07-15 -0.0000  0.0028 -0.0113  1480-01-28  0.008  0.181  0.682  1464-08-23
 1500  0.0013  0.0082  0.0394  1529-10-08  0.0000  0.0028  0.0106  1520-02-20 -0.031  0.197 -0.793  1529-10-23
 1600  0.0004  0.0081  0.0351  1640-07-22 -0.0000  0.0028  0.0125  1671-11-13 -0.009  0.196 -0.881  1640-07-22
 1700 -0.0005  0.0077 -0.0365  1704-10-25 -0.0000  0.0028 -0.0128  1723-02-02  0.012  0.188  0.863  1704-10-23
 1800 -0.0015  0.0078  0.0302  1813-11-10  0.0000  0.0028  0.0111  1878-01-23  0.036  0.193  0.590  1806-12-22
 1900  0.0008  0.0076 -0.0275  1941-10-30 -0.0000  0.0028 -0.0137  1926-02-10 -0.019  0.185 -0.632  1916-04-20
 2000  0.0009  0.0085  0.0401  2081-01-27  0.0000  0.0029 -0.0136  2053-12-30 -0.022  0.205 -0.736  2081-01-19
 2100  0.0005  0.0081  0.0326  2162-11-12 -0.0000  0.0029 -0.0123  2129-02-16 -0.011  0.196 -0.618  2162-11-22
 2200 -0.0010  0.0087 -0.0284  2298-09-05 -0.0000  0.0029 -0.0115  2209-02-01  0.023  0.212 -0.595  2233-11-22
 2300 -0.0007  0.0083 -0.0375  2346-04-18  0.0000  0.0029  0.0114  2337-02-12  0.017  0.204  0.836  2346-04-20
 2400  0.0003  0.0083  0.0445  2412-01-05 -0.0000  0.0029 -0.0127  2460-02-02 -0.006  0.205 -0.940  2413-11-22
 2500  0.0003  0.0092 -0.0368  2543-02-01 -0.0000  0.0029  0.0119  2583-04-11 -0.006  0.226  0.840  2543-01-20
 2600  0.0004  0.0100 -0.0380  2670-10-18  0.0000  0.0030 -0.0128  2695-02-09 -0.009  0.244  0.737  2670-10-23
 2700  0.0002  0.0112 -0.0472  2722-04-03 -0.0000  0.0032  0.0139  2786-04-19 -0.004  0.274  0.985  2722-03-21
 2800 -0.0007  0.0099 -0.0439  2848-10-10  0.0000  0.0031  0.0118  2834-04-12  0.017  0.239  0.870  2848-10-22
 2900  0.0004  0.0125  0.0490  2993-01-02  0.0000  0.0033 -0.0129  2966-02-01 -0.009  0.302 -1.004  2992-12-21
 3000 -0.0075  0.0158 -0.0284  3000-07-11 -0.0010  0.0032  0.0085  3000-08-30  0.174  0.356  0.553  3000-06-20
Seasons, all years    0.000   0.217   1.037  0234-12-21
Other 8, all years   -0.000   0.218   1.170  -175-01-19
```

</details>

<details>
<summary>U320 · 2000B ceiling</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0000  0.0075  0.0429  2993-01-02 -0.0000  0.0020  0.0122 -1846-09-15  0.000  0.181 -0.980 -1358-02-19
-2000 -0.0003  0.0118 -0.0385 -1959-06-23 -0.0000  0.0029  0.0109 -1939-09-29  0.007  0.288  0.930 -1959-06-23
-1900  0.0009  0.0103  0.0348 -1818-07-26  0.0000  0.0029  0.0122 -1846-09-15 -0.022  0.250 -0.831 -1818-07-24
-1800 -0.0002  0.0091  0.0391 -1786-10-22 -0.0000  0.0026 -0.0110 -1747-09-17  0.006  0.222 -0.915 -1786-10-23
-1700 -0.0004  0.0078 -0.0311 -1666-09-16  0.0000  0.0026  0.0109 -1667-10-05  0.010  0.193  0.739 -1666-08-25
-1600 -0.0002  0.0082 -0.0379 -1534-01-15 -0.0000  0.0024 -0.0094 -1565-12-08  0.006  0.199  0.821 -1534-01-19
-1500 -0.0001  0.0087  0.0379 -1430-01-19 -0.0000  0.0023  0.0103 -1416-10-04  0.004  0.211 -0.915 -1430-01-19
-1400  0.0012  0.0086  0.0409 -1358-02-18  0.0000  0.0023  0.0109 -1384-09-26 -0.030  0.208 -0.980 -1358-02-19
-1300  0.0001  0.0069 -0.0237 -1246-11-15 -0.0000  0.0021  0.0094 -1273-01-01 -0.001  0.166  0.517 -1253-10-23
-1200 -0.0010  0.0062 -0.0246 -1171-11-28 -0.0000  0.0021  0.0089 -1181-10-03  0.023  0.151  0.551 -1171-11-21
-1100 -0.0010  0.0069 -0.0266 -1058-02-08  0.0000  0.0020  0.0100 -1085-09-09  0.025  0.165  0.553 -1058-02-18
-1000  0.0009  0.0055  0.0226  -944-01-05 -0.0000  0.0020  0.0083  -938-10-11 -0.021  0.133 -0.442  -940-12-20
 -900  0.0010  0.0053  0.0215  -867-01-28  0.0000  0.0019  0.0088  -882-09-26 -0.026  0.129 -0.461  -863-12-21
 -800  0.0003  0.0060 -0.0244  -775-10-30 -0.0000  0.0018  0.0085  -786-09-02 -0.006  0.146 -0.501  -783-12-20
 -700 -0.0011  0.0063 -0.0261  -650-12-04 -0.0000  0.0018  0.0081  -679-10-03  0.027  0.155  0.514  -650-11-21
 -600 -0.0013  0.0065 -0.0254  -538-11-15  0.0000  0.0018  0.0080  -540-10-31  0.030  0.158  0.583  -538-11-21
 -500  0.0013  0.0061 -0.0229  -495-12-21 -0.0000  0.0018  0.0085  -492-10-25 -0.031  0.147  0.536  -495-12-21
 -400  0.0009  0.0063 -0.0254  -333-01-29  0.0000  0.0019  0.0084  -396-09-24 -0.022  0.153  0.524  -334-12-20
 -300 -0.0001  0.0060 -0.0233  -207-07-30  0.0000  0.0018  0.0083  -289-11-01  0.002  0.146  0.503  -254-11-21
 -200 -0.0019  0.0072 -0.0313  -176-01-02 -0.0000  0.0018  0.0075  -129-09-25  0.046  0.175  0.731  -175-01-19
 -100 -0.0002  0.0073  0.0256  -056-12-26  0.0000  0.0019  0.0077  -006-10-24  0.004  0.178 -0.566  -034-11-22
    0  0.0018  0.0069  0.0269  0092-11-28 -0.0000  0.0018  0.0079  0042-10-17 -0.044  0.168 -0.588  0092-11-20
  100  0.0015  0.0068 -0.0267  0185-02-26 -0.0000  0.0017  0.0077  0197-10-30 -0.036  0.165  0.615  0141-11-21
  200 -0.0010  0.0080 -0.0351  0235-01-01  0.0000  0.0018  0.0081  0293-10-17  0.023  0.195  0.786  0235-01-20
  300 -0.0030  0.0085 -0.0322  0300-12-13 -0.0000  0.0019  0.0085  0316-02-09  0.072  0.206  0.692  0300-12-21
  400 -0.0000  0.0078 -0.0299  0420-02-05  0.0000  0.0018 -0.0075  0476-10-23  0.001  0.190  0.682  0421-02-18
  500  0.0021  0.0075  0.0271  0533-12-28  0.0000  0.0019 -0.0087  0572-01-01 -0.052  0.181 -0.573  0521-12-21
  600  0.0021  0.0068 -0.0234  0662-12-31 -0.0000  0.0019 -0.0075  0611-06-11 -0.051  0.165  0.508  0662-12-21
  700 -0.0018  0.0074 -0.0302  0794-11-19  0.0000  0.0019  0.0093  0755-10-18  0.042  0.179  0.666  0794-11-22
  800 -0.0017  0.0082 -0.0319  0821-01-29 -0.0000  0.0019 -0.0083  0807-01-07  0.042  0.197  0.742  0821-02-18
  900 -0.0003  0.0076  0.0279  0931-09-06  0.0000  0.0018 -0.0075  0902-12-25  0.007  0.186 -0.640  0931-09-23
 1000  0.0021  0.0071  0.0332  1008-10-02  0.0000  0.0018 -0.0080  1010-01-14 -0.051  0.173 -0.780  1008-09-23
 1100  0.0008  0.0064  0.0236  1166-10-28 -0.0000  0.0019 -0.0080  1153-12-15 -0.020  0.157 -0.558  1198-10-23
 1200 -0.0013  0.0070  0.0309  1245-11-01  0.0000  0.0018 -0.0077  1293-01-05  0.032  0.170 -0.720  1245-06-21
 1300 -0.0010  0.0065 -0.0282  1308-01-10  0.0000  0.0019 -0.0076  1308-12-29  0.024  0.158  0.622  1307-12-22
 1400  0.0001  0.0058  0.0238  1482-07-04 -0.0000  0.0019  0.0079  1444-11-09 -0.003  0.142 -0.509  1482-07-23
 1500  0.0011  0.0059  0.0271  1529-10-08  0.0000  0.0019 -0.0082  1544-01-07 -0.028  0.143 -0.554  1529-09-23
 1600  0.0007  0.0061  0.0222  1608-10-17 -0.0000  0.0019 -0.0080  1663-12-18 -0.016  0.149 -0.513  1608-10-23
 1700 -0.0009  0.0060 -0.0260  1796-10-31 -0.0000  0.0019 -0.0081  1715-01-29  0.021  0.146  0.566  1704-10-23
 1800 -0.0013  0.0059  0.0231  1813-10-03  0.0000  0.0019  0.0069  1859-01-22  0.032  0.142 -0.471  1813-09-23
 1900  0.0005  0.0059 -0.0196  1900-03-26 -0.0000  0.0019 -0.0078  1962-12-03 -0.012  0.144  0.410  1905-03-21
 2000  0.0012  0.0065 -0.0285  2033-11-11  0.0000  0.0019 -0.0089  2053-12-30 -0.030  0.156  0.583  2033-11-22
 2100  0.0002  0.0065  0.0214  2162-12-29 -0.0000  0.0020  0.0077  2169-03-08 -0.005  0.158 -0.457  2162-12-21
 2200 -0.0010  0.0073 -0.0280  2270-11-20 -0.0000  0.0020 -0.0083  2225-01-22  0.024  0.178  0.647  2270-11-22
 2300 -0.0006  0.0067 -0.0270  2346-09-24  0.0000  0.0020 -0.0083  2327-05-13  0.014  0.165  0.660  2346-09-23
 2400  0.0003  0.0069  0.0372  2413-11-06 -0.0000  0.0020 -0.0087  2460-02-01 -0.007  0.168 -0.764  2413-10-23
 2500  0.0004  0.0077 -0.0283  2583-09-04 -0.0000  0.0021  0.0084  2512-12-26 -0.009  0.188  0.676  2583-08-22
 2600  0.0003  0.0089 -0.0304  2670-10-25  0.0000  0.0022 -0.0088  2695-01-30 -0.006  0.218  0.702  2670-10-23
 2700  0.0001  0.0096 -0.0362  2722-04-03 -0.0000  0.0024 -0.0099  2791-01-16 -0.003  0.234  0.808  2730-06-21
 2800 -0.0007  0.0091 -0.0341  2848-10-02  0.0000  0.0023  0.0099  2858-03-30  0.017  0.219  0.793  2848-09-21
 2900  0.0004  0.0117  0.0429  2993-01-02  0.0000  0.0025  0.0087  2930-03-19 -0.009  0.286 -0.917  2992-12-21
 3000 -0.0081  0.0164 -0.0303  3000-07-14 -0.0012  0.0025 -0.0062  3000-05-25  0.182  0.372  0.562  3000-07-22
Seasons, all years    0.000   0.181   0.930 -1959-06-23
Other 8, all years   -0.000   0.182  -0.980 -1358-02-19
```

</details>

<details>
<summary>U400 · 2000B ceiling</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0000  0.0070  0.0401  2918-04-02 -0.0000  0.0016  0.0101 -1846-09-14  0.000  0.170 -0.924  2922-01-20
-2000 -0.0004  0.0115  0.0399 -1991-12-30 -0.0000  0.0026 -0.0093 -1982-09-20  0.009  0.281 -0.883 -1944-12-19
-1900  0.0009  0.0101 -0.0317 -1881-12-31  0.0000  0.0026  0.0101 -1846-09-14 -0.023  0.246  0.732 -1877-12-21
-1800 -0.0001  0.0089  0.0346 -1786-10-21 -0.0000  0.0023 -0.0090 -1747-09-17  0.004  0.215 -0.787 -1786-10-23
-1700 -0.0006  0.0075 -0.0280 -1647-11-14  0.0000  0.0022  0.0090 -1666-12-20  0.015  0.186 -0.570 -1610-12-20
-1600 -0.0003  0.0077 -0.0353 -1534-01-16 -0.0000  0.0020  0.0084 -1531-08-25  0.007  0.187 -0.781 -1548-01-19
-1500  0.0000  0.0082  0.0379 -1430-02-02 -0.0000  0.0019  0.0080 -1440-10-10 -0.001  0.199 -0.905 -1430-01-19
-1400  0.0013  0.0080  0.0341 -1358-02-17  0.0000  0.0018  0.0079 -1384-09-26 -0.031  0.194 -0.803 -1358-02-19
-1300 -0.0001  0.0063  0.0229 -1279-12-14 -0.0000  0.0017  0.0077 -1213-10-17  0.002  0.152  0.512 -1253-10-23
-1200 -0.0011  0.0056 -0.0217 -1171-10-30  0.0000  0.0016  0.0075 -1141-10-03  0.026  0.137  0.470 -1171-10-22
-1100 -0.0008  0.0060 -0.0195 -1090-02-01  0.0000  0.0015  0.0068 -1085-09-09  0.021  0.143  0.440 -1090-02-19
-1000  0.0008  0.0048  0.0165  -940-12-09 -0.0000  0.0014  0.0073  -946-10-17 -0.019  0.117 -0.360  -940-12-20
 -900  0.0012  0.0047  0.0189  -867-02-04  0.0000  0.0014  0.0070  -882-09-28 -0.030  0.116 -0.397  -867-02-19
 -800  0.0002  0.0055 -0.0209  -775-10-29 -0.0000  0.0013  0.0061  -711-10-15 -0.005  0.134  0.446  -743-10-22
 -700 -0.0014  0.0055 -0.0197  -650-12-02 -0.0000  0.0013  0.0064  -679-10-05  0.033  0.134  0.393  -645-04-21
 -600 -0.0010  0.0057 -0.0228  -538-11-06  0.0000  0.0013  0.0057  -540-10-31  0.025  0.137  0.492  -569-03-22
 -500  0.0014  0.0058  0.0224  -418-08-02 -0.0000  0.0013  0.0061  -452-10-11 -0.035  0.142 -0.471  -418-07-24
 -400  0.0007  0.0055 -0.0230  -334-12-30  0.0000  0.0013  0.0059  -380-09-27 -0.018  0.134  0.504  -333-02-18
 -300 -0.0000  0.0053 -0.0184  -208-11-03 -0.0000  0.0013  0.0058  -209-10-16  0.001  0.130  0.401  -255-12-20
 -200 -0.0020  0.0066 -0.0275  -175-01-12 -0.0000  0.0012  0.0056  -153-10-07  0.048  0.160  0.637  -175-01-19
 -100 -0.0002  0.0066  0.0263  -056-12-27  0.0000  0.0012  0.0044  -006-10-24  0.005  0.159 -0.545  -056-12-21
    0  0.0020  0.0065  0.0208  0013-11-02 -0.0000  0.0012  0.0046  0058-01-09 -0.049  0.158 -0.464  0014-10-23
  100  0.0015  0.0063 -0.0248  0185-04-14 -0.0000  0.0013  0.0047  0197-10-30 -0.037  0.153  0.597  0185-04-20
  200 -0.0013  0.0074 -0.0316  0267-03-26  0.0000  0.0012 -0.0046  0249-01-20  0.031  0.179  0.708  0267-03-21
  300 -0.0028  0.0083 -0.0309  0314-02-13 -0.0000  0.0013 -0.0058  0337-01-02  0.069  0.200  0.700  0314-02-19
  400  0.0000  0.0074 -0.0273  0422-04-11  0.0000  0.0013 -0.0047  0476-10-22 -0.001  0.180  0.640  0422-04-20
  500  0.0021  0.0071  0.0278  0521-11-27  0.0000  0.0013 -0.0051  0588-01-02 -0.051  0.171 -0.632  0521-11-22
  600  0.0023  0.0064  0.0228  0611-12-29 -0.0000  0.0013 -0.0046  0604-02-15 -0.056  0.155 -0.514  0612-01-20
  700 -0.0020  0.0071 -0.0260  0794-11-21  0.0000  0.0013  0.0055  0755-10-17  0.049  0.172  0.606  0794-11-22
  800 -0.0018  0.0074 -0.0296  0821-01-28 -0.0000  0.0014 -0.0057  0807-01-06  0.043  0.180  0.668  0821-02-18
  900 -0.0001  0.0073  0.0275  0931-09-07  0.0000  0.0013  0.0050  0914-08-08  0.001  0.177 -0.646  0931-09-23
 1000  0.0020  0.0066  0.0288  1008-10-03  0.0000  0.0013 -0.0061  1074-01-01 -0.049  0.160 -0.643  1008-10-23
 1100  0.0007  0.0058  0.0223  1199-01-11 -0.0000  0.0013 -0.0049  1104-05-01 -0.018  0.142 -0.463  1199-01-20
 1200 -0.0013  0.0065  0.0242  1245-11-01  0.0000  0.0013 -0.0051  1237-01-21  0.032  0.158 -0.547  1245-06-21
 1300 -0.0011  0.0059 -0.0221  1334-03-10  0.0000  0.0013  0.0050  1391-04-15  0.026  0.141  0.484  1341-04-20
 1400  0.0002  0.0054  0.0197  1450-10-30 -0.0000  0.0013 -0.0058  1480-01-28 -0.005  0.133 -0.447  1482-10-23
 1500  0.0013  0.0054  0.0207  1530-01-13  0.0000  0.0013 -0.0051  1544-01-08 -0.033  0.131 -0.444  1529-10-23
 1600  0.0005  0.0054  0.0219  1608-10-23 -0.0000  0.0014 -0.0061  1631-12-19 -0.011  0.131 -0.526  1608-10-23
 1700 -0.0010  0.0054 -0.0205  1796-11-20 -0.0000  0.0014 -0.0056  1739-01-21  0.025  0.132  0.471  1796-11-21
 1800 -0.0011  0.0053  0.0202  1813-10-10  0.0000  0.0014 -0.0056  1834-12-26  0.026  0.129 -0.443  1813-09-23
 1900  0.0004  0.0053 -0.0182  1986-12-02 -0.0000  0.0014 -0.0055  1959-09-28 -0.010  0.127  0.392  1909-05-21
 2000  0.0013  0.0060 -0.0235  2033-11-28  0.0000  0.0014 -0.0062  2050-11-09 -0.031  0.143  0.549  2033-11-22
 2100  0.0002  0.0057  0.0205  2162-12-29 -0.0000  0.0015 -0.0064  2199-11-13 -0.004  0.138 -0.428  2162-12-21
 2200 -0.0012  0.0068 -0.0264  2270-12-06 -0.0000  0.0015 -0.0063  2225-01-21  0.028  0.165  0.624  2270-11-22
 2300 -0.0004  0.0063  0.0253  2333-12-20  0.0000  0.0016  0.0059  2322-10-07  0.011  0.154  0.585  2346-09-23
 2400  0.0005  0.0063  0.0299  2413-11-07 -0.0000  0.0016  0.0070  2417-01-07 -0.012  0.154 -0.658  2413-10-23
 2500  0.0003  0.0072 -0.0262  2583-08-24 -0.0000  0.0017 -0.0062  2536-11-09 -0.008  0.177  0.639  2583-08-22
 2600  0.0001  0.0085  0.0307  2650-11-22  0.0000  0.0018  0.0068  2668-01-09 -0.001  0.209 -0.765  2621-06-21
 2700  0.0002  0.0092 -0.0324  2722-03-26 -0.0000  0.0019 -0.0082  2790-12-31 -0.005  0.226  0.738  2722-03-21
 2800 -0.0006  0.0090 -0.0307  2809-06-18  0.0000  0.0019  0.0075  2866-03-22  0.015  0.218  0.733  2809-06-20
 2900  0.0003  0.0114  0.0401  2918-04-02  0.0000  0.0022 -0.0076  2983-04-23 -0.007  0.278 -0.924  2922-01-20
 3000 -0.0092  0.0171 -0.0290  3000-08-11 -0.0010  0.0020 -0.0052  3000-05-14  0.214  0.394  0.594  3000-07-22
Seasons, all years    0.000   0.170  -0.883 -1944-12-19
Other 8, all years    0.000   0.170  -0.924  2922-01-20
```

</details>

<details>
<summary>W320 · 2000B ceiling</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0000  0.0054 -0.0296  -111-09-20  0.0000  0.0020  0.0107 -1846-09-14  0.000  0.132  0.688  -111-09-23
-2000  0.0001  0.0075  0.0285 -1990-06-03 -0.0000  0.0022  0.0088 -1918-10-05 -0.004  0.181 -0.665 -1990-05-24
-1900  0.0003  0.0060 -0.0251 -1880-07-04  0.0000  0.0021  0.0107 -1846-09-14 -0.007  0.145  0.514 -1833-06-24
-1800 -0.0003  0.0058  0.0212 -1800-03-11 -0.0000  0.0021  0.0085 -1771-11-01  0.008  0.140  0.490 -1783-06-24
-1700 -0.0004  0.0054 -0.0234 -1656-12-15  0.0000  0.0021  0.0097 -1643-09-21  0.009  0.131  0.444 -1666-09-23
-1600 -0.0000  0.0059 -0.0249 -1534-01-27 -0.0000  0.0021  0.0090 -1595-09-15  0.001  0.143 -0.548 -1548-02-19
-1500 -0.0002  0.0059  0.0229 -1475-09-27 -0.0000  0.0021  0.0079 -1416-10-01  0.005  0.143  0.473 -1499-06-24
-1400  0.0010  0.0058  0.0220 -1387-12-29  0.0000  0.0021 -0.0091 -1352-08-17 -0.025  0.139 -0.461 -1368-05-23
-1300  0.0003  0.0049 -0.0164 -1232-09-11 -0.0000  0.0021  0.0101 -1274-12-31 -0.007  0.121 -0.348 -1266-12-21
-1200 -0.0010  0.0051 -0.0219 -1106-11-25 -0.0000  0.0021 -0.0080 -1180-01-07  0.024  0.126  0.481 -1106-11-20
-1100 -0.0005  0.0053 -0.0196 -1059-01-08  0.0000  0.0021 -0.0096 -1077-10-08  0.013  0.131  0.453 -1059-01-19
-1000  0.0003  0.0050  0.0217  -944-01-04 -0.0000  0.0021  0.0088  -962-10-20 -0.008  0.122 -0.450  -945-12-21
 -900  0.0012  0.0048  0.0201  -852-11-05  0.0000  0.0020 -0.0091  -863-12-06 -0.030  0.116 -0.382  -876-10-23
 -800 -0.0001  0.0050 -0.0234  -743-10-22 -0.0000  0.0020  0.0098  -786-09-02  0.001  0.122  0.552  -743-10-22
 -700 -0.0009  0.0050 -0.0181  -695-12-20 -0.0000  0.0021  0.0091  -679-10-11  0.023  0.124  0.417  -695-12-21
 -600 -0.0013  0.0053 -0.0251  -585-12-12  0.0000  0.0020 -0.0085  -580-12-06  0.033  0.128  0.543  -538-11-21
 -500  0.0014  0.0049 -0.0182  -460-12-22 -0.0000  0.0021  0.0104  -492-10-25 -0.034  0.119  0.428  -460-12-21
 -400  0.0010  0.0052  0.0199  -382-10-22  0.0000  0.0020 -0.0085  -310-12-07 -0.024  0.127 -0.433  -382-10-23
 -300 -0.0001  0.0051 -0.0216  -222-12-24  0.0000  0.0020  0.0093  -241-10-25  0.002  0.121  0.507  -222-12-20
 -200 -0.0020  0.0057 -0.0296  -111-09-20 -0.0000  0.0021 -0.0085  -199-05-07  0.049  0.141  0.688  -111-09-23
 -100 -0.0001  0.0052 -0.0234  -064-09-11  0.0000  0.0021  0.0102  -006-10-24  0.002  0.128  0.528  -064-09-23
    0  0.0017  0.0052  0.0225  0094-01-03 -0.0000  0.0021 -0.0088  0074-11-09 -0.042  0.124 -0.443  0094-01-19
  100  0.0018  0.0054 -0.0238  0173-11-12 -0.0000  0.0020  0.0081  0125-09-16 -0.043  0.131 -0.466  0108-05-22
  200 -0.0013  0.0059 -0.0259  0220-10-05  0.0000  0.0020 -0.0101  0289-01-07  0.032  0.142  0.585  0220-09-23
  300 -0.0027  0.0058  0.0218  0361-11-02 -0.0000  0.0021  0.0096  0316-02-09  0.066  0.141 -0.450  0361-11-22
  400 -0.0004  0.0052 -0.0191  0457-10-14  0.0000  0.0020  0.0086  0491-12-22  0.010  0.124  0.418  0455-06-22
  500  0.0026  0.0057  0.0222  0598-11-09  0.0000  0.0020 -0.0087  0512-11-15 -0.064  0.138 -0.527  0506-03-21
  600  0.0017  0.0052  0.0207  0619-12-24 -0.0000  0.0020  0.0083  0631-03-18 -0.041  0.129 -0.455  0619-12-22
  700 -0.0014  0.0054 -0.0212  0715-11-02  0.0000  0.0020  0.0094  0755-10-18  0.035  0.132  0.478  0707-09-24
  800 -0.0019  0.0056 -0.0195  0820-10-08 -0.0000  0.0021 -0.0097  0807-01-06  0.047  0.136  0.421  0861-09-22
  900 -0.0000  0.0055 -0.0245  0910-11-08  0.0000  0.0020 -0.0082  0952-06-08  0.000  0.133 -0.467  0929-11-22
 1000  0.0020  0.0053  0.0252  1008-10-22  0.0000  0.0020 -0.0097  1010-01-14 -0.048  0.128 -0.583  1008-09-23
 1100  0.0006  0.0047  0.0190  1166-10-29 -0.0000  0.0020  0.0086  1145-11-26 -0.016  0.113 -0.440  1198-10-23
 1200 -0.0013  0.0052  0.0250  1245-12-01  0.0000  0.0020 -0.0097  1293-01-05  0.032  0.127 -0.483  1245-11-21
 1300 -0.0009  0.0054 -0.0244  1356-12-02  0.0000  0.0020 -0.0085  1380-12-17  0.022  0.132  0.490  1356-11-21
 1400  0.0003  0.0048 -0.0227  1452-01-20 -0.0000  0.0020 -0.0087  1440-02-10 -0.008  0.116  0.529  1452-01-20
 1500  0.0009  0.0050  0.0241  1529-09-29  0.0000  0.0020 -0.0080  1583-12-26 -0.021  0.121 -0.496  1529-10-23
 1600  0.0005  0.0052  0.0201  1655-10-01 -0.0000  0.0020  0.0088  1611-01-25 -0.013  0.128 -0.444  1640-07-22
 1700 -0.0009  0.0050 -0.0230  1796-10-21 -0.0000  0.0020 -0.0090  1723-02-02  0.021  0.123  0.542  1796-10-22
 1800 -0.0011  0.0052 -0.0227  1815-08-14  0.0000  0.0020 -0.0078  1865-04-23  0.026  0.126  0.503  1815-08-24
 1900  0.0007  0.0047  0.0163  1972-02-16 -0.0000  0.0020  0.0091  1954-11-14 -0.017  0.115 -0.325  1989-05-21
 2000  0.0011  0.0048 -0.0194  2033-11-11  0.0000  0.0020 -0.0095  2053-12-30 -0.026  0.116 -0.418  2054-01-19
 2100  0.0002  0.0051 -0.0182  2178-08-04 -0.0000  0.0020 -0.0089  2101-12-24 -0.004  0.122 -0.383  2195-08-22
 2200 -0.0010  0.0051 -0.0207  2241-01-11 -0.0000  0.0020  0.0093  2241-02-24  0.024  0.124  0.421  2270-07-22
 2300 -0.0006  0.0052 -0.0246  2317-07-15  0.0000  0.0020  0.0079  2392-11-18  0.015  0.124  0.553  2317-07-23
 2400  0.0003  0.0055  0.0268  2413-11-07 -0.0000  0.0020 -0.0093  2444-02-08 -0.006  0.135  0.532  2460-08-21
 2500  0.0003  0.0056 -0.0229  2543-01-04 -0.0000  0.0020 -0.0090  2532-01-21 -0.008  0.137  0.520  2543-01-20
 2600  0.0004  0.0057  0.0233  2616-04-29  0.0000  0.0020  0.0086  2687-01-10 -0.009  0.140 -0.507  2616-04-19
 2700 -0.0002  0.0060 -0.0221  2730-07-20 -0.0000  0.0021  0.0087  2728-10-28  0.005  0.144  0.491  2730-06-21
 2800 -0.0005  0.0058  0.0201  2853-08-15  0.0000  0.0021  0.0080  2840-12-27  0.013  0.139 -0.454  2871-04-19
 2900  0.0005  0.0072  0.0267  2994-01-24 -0.0000  0.0021 -0.0097  2970-01-26 -0.011  0.175 -0.550  2947-05-20
 3000 -0.0002  0.0080 -0.0176  3000-06-14 -0.0006  0.0022 -0.0061  3000-01-09 -0.011  0.180  0.305  3000-06-20
Seasons, all years    0.000   0.132   0.688  -111-09-23
Other 8, all years   -0.000   0.132  -0.665 -1990-05-24
```

</details>

<details>
<summary>W400 · 2000B ceiling</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0000  0.0041  0.0219  2994-10-23  0.0000  0.0014  0.0075  -006-10-24  0.000  0.099 -0.531  2994-10-22
-2000 -0.0000  0.0060  0.0206 -1976-07-06 -0.0000  0.0016  0.0063 -1918-10-04  0.001  0.146  0.447 -1959-06-23
-1900  0.0004  0.0046 -0.0198 -1877-04-09  0.0000  0.0015  0.0071 -1846-09-15 -0.011  0.113 -0.440 -1831-02-18
-1800 -0.0002  0.0044  0.0179 -1708-12-22 -0.0000  0.0015 -0.0064 -1792-12-09  0.005  0.107 -0.385 -1708-12-20
-1700 -0.0006  0.0041  0.0155 -1610-10-31  0.0000  0.0015  0.0066 -1667-10-04  0.015  0.099 -0.333 -1610-11-21
-1600 -0.0000  0.0046 -0.0182 -1535-01-07 -0.0000  0.0015 -0.0063 -1587-08-17  0.001  0.112  0.415 -1537-11-21
-1500  0.0000  0.0046  0.0186 -1475-09-27 -0.0000  0.0015  0.0069 -1416-10-03 -0.001  0.111 -0.372 -1439-10-22
-1400  0.0010  0.0044  0.0151 -1387-12-29  0.0000  0.0015  0.0066 -1384-09-26 -0.026  0.105 -0.320 -1387-12-21
-1300  0.0002  0.0038 -0.0125 -1255-11-17 -0.0000  0.0015  0.0063 -1273-01-01 -0.005  0.092  0.279 -1228-09-23
-1200 -0.0015  0.0042 -0.0173 -1106-11-21  0.0000  0.0015  0.0057 -1171-01-27  0.036  0.104  0.407 -1106-11-20
-1100 -0.0004  0.0038  0.0148 -1025-06-09  0.0000  0.0014 -0.0066 -1031-12-02  0.011  0.092  0.323 -1059-01-19
-1000  0.0006  0.0039  0.0139  -944-01-04 -0.0000  0.0014  0.0063  -962-10-19 -0.015  0.095 -0.322  -978-02-19
 -900  0.0014  0.0041  0.0167  -852-11-09  0.0000  0.0014 -0.0062  -807-10-09 -0.035  0.100 -0.392  -809-01-19
 -800 -0.0003  0.0036 -0.0172  -743-10-29 -0.0000  0.0014  0.0063  -786-09-02  0.006  0.088  0.390  -743-10-22
 -700 -0.0010  0.0039 -0.0152  -669-02-12 -0.0000  0.0014  0.0065  -679-10-10  0.025  0.095  0.330  -693-05-23
 -600 -0.0011  0.0040 -0.0177  -585-12-11  0.0000  0.0014 -0.0059  -555-09-30  0.027  0.098  0.359  -538-11-21
 -500  0.0014  0.0037  0.0147  -446-06-14 -0.0000  0.0014  0.0074  -492-10-25 -0.035  0.089  0.316  -495-12-21
 -400  0.0010  0.0036  0.0132  -337-12-17  0.0000  0.0014  0.0062  -396-10-01 -0.023  0.087 -0.295  -385-12-21
 -300 -0.0003  0.0036  0.0148  -286-06-05  0.0000  0.0014  0.0064  -241-10-25  0.006  0.087 -0.322  -286-05-23
 -200 -0.0021  0.0042 -0.0195  -111-09-20 -0.0000  0.0014 -0.0063  -174-12-28  0.051  0.102  0.426  -111-09-23
 -100  0.0001  0.0039 -0.0153  -090-10-11  0.0000  0.0015  0.0075  -006-10-24 -0.003  0.095  0.312  -090-10-24
    0  0.0017  0.0039  0.0159  0061-10-17 -0.0000  0.0014 -0.0064  0062-01-04 -0.040  0.093 -0.270  0061-11-21
  100  0.0017  0.0037 -0.0151  0173-11-11 -0.0000  0.0014  0.0056  0151-07-10 -0.041  0.090 -0.324  0139-11-22
  200 -0.0015  0.0041 -0.0163  0261-10-19  0.0000  0.0014  0.0069  0293-10-17  0.035  0.100  0.363  0299-12-21
  300 -0.0025  0.0044 -0.0165  0344-05-31 -0.0000  0.0014  0.0069  0365-10-05  0.060  0.108  0.374  0344-05-22
  400 -0.0002  0.0037 -0.0137  0472-08-30  0.0000  0.0014  0.0056  0469-07-05  0.004  0.090  0.293  0419-12-21
  500  0.0025  0.0042  0.0155  0547-12-07  0.0000  0.0014 -0.0057  0524-09-18 -0.061  0.103 -0.333  0598-06-22
  600  0.0016  0.0040  0.0149  0619-12-24 -0.0000  0.0014  0.0056  0602-05-23 -0.038  0.096 -0.317  0611-09-24
  700 -0.0016  0.0040 -0.0146  0715-11-04  0.0000  0.0014  0.0067  0755-10-18  0.038  0.099  0.353  0755-05-22
  800 -0.0020  0.0042 -0.0163  0880-09-20 -0.0000  0.0014 -0.0068  0870-12-23  0.048  0.101  0.344  0826-04-20
  900  0.0000  0.0037 -0.0167  0910-11-01  0.0000  0.0014  0.0058  0944-07-07 -0.001  0.090 -0.346  0993-07-23
 1000  0.0021  0.0039  0.0149  1040-07-12  0.0000  0.0014 -0.0063  1010-01-14 -0.050  0.095 -0.362  1008-06-22
 1100  0.0006  0.0035  0.0155  1177-07-22 -0.0000  0.0014 -0.0057  1198-10-03 -0.015  0.085 -0.380  1177-07-23
 1200 -0.0015  0.0040  0.0180  1245-12-01  0.0000  0.0014 -0.0069  1293-01-05  0.037  0.097  0.343  1215-01-20
 1300 -0.0009  0.0037 -0.0149  1334-01-22  0.0000  0.0014 -0.0056  1332-12-25  0.021  0.090  0.344  1334-01-20
 1400  0.0005  0.0036  0.0187  1482-07-04 -0.0000  0.0014 -0.0056  1459-04-10 -0.012  0.087 -0.395  1482-07-23
 1500  0.0011  0.0035  0.0155  1529-10-07  0.0000  0.0014 -0.0054  1544-01-07 -0.026  0.084 -0.322  1529-09-23
 1600  0.0006  0.0035  0.0157  1608-07-12 -0.0000  0.0014 -0.0059  1663-12-18 -0.015  0.085 -0.324  1608-06-21
 1700 -0.0012  0.0041 -0.0173  1796-10-20 -0.0000  0.0014 -0.0057  1723-02-03  0.029  0.100  0.387  1796-10-22
 1800 -0.0012  0.0041  0.0161  1892-10-07  0.0000  0.0014 -0.0053  1865-04-23  0.029  0.098 -0.298  1892-02-19
 1900  0.0008  0.0036  0.0144  1972-01-19 -0.0000  0.0014  0.0063  1954-11-13 -0.019  0.087 -0.311  1972-01-20
 2000  0.0013  0.0037 -0.0132  2036-01-19  0.0000  0.0014 -0.0066  2053-12-30 -0.031  0.090  0.295  2036-01-20
 2100  0.0000  0.0036 -0.0179  2159-10-17 -0.0000  0.0014  0.0058  2169-03-08  0.000  0.088  0.419  2159-10-23
 2200 -0.0011  0.0039 -0.0170  2206-10-13 -0.0000  0.0014 -0.0061  2220-04-03  0.028  0.095  0.380  2240-10-23
 2300 -0.0004  0.0039 -0.0185  2396-10-23  0.0000  0.0014  0.0057  2380-03-19  0.010  0.096  0.447  2396-10-23
 2400  0.0005  0.0043  0.0216  2413-11-06 -0.0000  0.0014 -0.0064  2444-02-08 -0.012  0.103 -0.441  2413-10-23
 2500  0.0002  0.0043  0.0181  2555-03-23 -0.0000  0.0014 -0.0059  2508-01-17 -0.006  0.105 -0.394  2555-03-20
 2600  0.0003  0.0043 -0.0179  2662-02-02  0.0000  0.0014  0.0062  2679-03-03 -0.006  0.107 -0.385  2655-07-22
 2700 -0.0002  0.0044  0.0183  2774-08-20 -0.0000  0.0015  0.0060  2727-02-25  0.005  0.107  0.372  2712-11-22
 2800 -0.0003  0.0044 -0.0160  2888-08-14  0.0000  0.0015  0.0059  2866-03-17  0.007  0.106  0.376  2888-08-21
 2900  0.0002  0.0054  0.0219  2994-10-23 -0.0000  0.0015  0.0068  2963-07-19 -0.006  0.133 -0.531  2994-10-22
 3000 -0.0025  0.0087 -0.0177  3000-07-10 -0.0005  0.0018 -0.0053  3000-09-20  0.043  0.208  0.335  3000-06-20
Seasons, all years    0.000   0.099   0.447 -1959-06-23
Other 8, all years   -0.000   0.099  -0.531  2994-10-22
```

</details>

<details>
<summary>W480 · 2000B ceiling</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0000  0.0034  0.0218  2997-05-19  0.0000  0.0011  0.0058 -1918-10-03  0.000  0.082 -0.526  2997-05-19
-2000  0.0000  0.0054  0.0199 -1947-12-09 -0.0000  0.0013  0.0058 -1918-10-03 -0.001  0.131  0.439 -1998-07-25
-1900  0.0004  0.0040  0.0147 -1818-06-29  0.0000  0.0012 -0.0056 -1838-08-17 -0.009  0.098 -0.349 -1831-02-18
-1800 -0.0002  0.0038  0.0153 -1768-12-27 -0.0000  0.0012 -0.0048 -1792-12-10  0.005  0.092  0.320 -1767-08-24
-1700 -0.0005  0.0035 -0.0136 -1674-05-11  0.0000  0.0012  0.0045 -1667-10-03  0.013  0.086  0.309 -1627-04-22
-1600 -0.0002  0.0037  0.0154 -1548-02-13 -0.0000  0.0012 -0.0046 -1539-08-09  0.005  0.091  0.318 -1538-09-22
-1500  0.0002  0.0037  0.0170 -1475-09-27 -0.0000  0.0011  0.0053 -1424-10-11 -0.004  0.090 -0.322 -1475-09-23
-1400  0.0010  0.0035  0.0121 -1387-07-19  0.0000  0.0011  0.0049 -1384-09-27 -0.024  0.083  0.276 -1311-10-22
-1300  0.0002  0.0032 -0.0126 -1254-11-26 -0.0000  0.0011  0.0050 -1251-06-19 -0.004  0.077  0.247 -1254-11-21
-1200 -0.0014  0.0036 -0.0136 -1106-10-21  0.0000  0.0011  0.0048 -1173-10-09  0.033  0.089  0.310 -1106-10-22
-1100 -0.0004  0.0030  0.0130 -1026-05-13  0.0000  0.0011  0.0047 -1085-09-08  0.009  0.072 -0.306 -1026-05-23
-1000  0.0004  0.0030  0.0112  -978-02-19 -0.0000  0.0010  0.0050  -978-10-25 -0.010  0.075 -0.273  -978-02-19
 -900  0.0015  0.0035  0.0160  -807-03-08  0.0000  0.0010  0.0041  -898-10-01 -0.037  0.085 -0.360  -807-03-21
 -800 -0.0002  0.0029 -0.0118  -743-10-30 -0.0000  0.0010  0.0044  -786-09-01  0.006  0.072  0.272  -743-10-22
 -700 -0.0011  0.0032 -0.0139  -693-06-08 -0.0000  0.0010  0.0047  -679-10-06  0.027  0.077  0.292  -693-05-23
 -600 -0.0010  0.0032 -0.0147  -538-11-06  0.0000  0.0010  0.0044  -524-10-25  0.024  0.078  0.295  -538-11-21
 -500  0.0014  0.0030  0.0106  -444-05-15 -0.0000  0.0010  0.0056  -492-10-24 -0.033  0.074 -0.232  -444-05-22
 -400  0.0008  0.0028  0.0120  -386-01-20  0.0000  0.0010  0.0041  -396-09-28 -0.021  0.068 -0.285  -386-01-19
 -300 -0.0002  0.0029 -0.0124  -241-10-20  0.0000  0.0010  0.0044  -241-10-25  0.004  0.068 -0.279  -286-06-23
 -200 -0.0019  0.0033 -0.0121  -159-04-27 -0.0000  0.0010  0.0043  -153-10-07  0.047  0.081  0.274  -112-08-23
 -100 -0.0001  0.0029 -0.0118  -090-10-11  0.0000  0.0010  0.0047  -006-10-24  0.002  0.071  0.249  -064-09-23
    0  0.0018  0.0032  0.0130  0061-10-17 -0.0000  0.0010 -0.0040  0002-09-25 -0.042  0.078 -0.250  0077-06-22
  100  0.0016  0.0031  0.0113  0157-12-13 -0.0000  0.0010  0.0037  0146-09-18 -0.040  0.076 -0.261  0157-12-21
  200 -0.0015  0.0033 -0.0121  0261-09-20  0.0000  0.0010 -0.0040  0289-01-07  0.038  0.080  0.283  0282-04-21
  300 -0.0022  0.0036 -0.0124  0343-10-08 -0.0000  0.0010  0.0046  0317-10-11  0.054  0.087  0.288  0342-09-24
  400 -0.0002  0.0031 -0.0125  0472-08-30  0.0000  0.0010  0.0043  0484-02-12  0.005  0.075  0.244  0425-05-21
  500  0.0022  0.0034  0.0129  0571-10-20  0.0000  0.0010 -0.0039  0563-12-28 -0.054  0.084 -0.267  0571-10-23
  600  0.0019  0.0034  0.0118  0618-09-14 -0.0000  0.0010  0.0037  0632-09-18 -0.045  0.083 -0.280  0602-05-22
  700 -0.0016  0.0033 -0.0122  0756-02-28  0.0000  0.0010 -0.0049  0775-01-08  0.039  0.080  0.287  0756-02-19
  800 -0.0020  0.0034 -0.0106  0845-02-04 -0.0000  0.0010 -0.0046  0807-01-06  0.048  0.081  0.228  0861-04-20
  900  0.0001  0.0030  0.0129  0961-07-08 -0.0000  0.0010  0.0042  0974-11-04 -0.004  0.073 -0.287  0990-08-23
 1000  0.0018  0.0032  0.0146  1008-10-03  0.0000  0.0010 -0.0037  1034-01-14 -0.044  0.079 -0.304  1008-10-23
 1100  0.0007  0.0028  0.0131  1196-02-17 -0.0000  0.0010  0.0041  1112-07-12 -0.016  0.068 -0.272  1198-10-23
 1200 -0.0012  0.0032 -0.0143  1215-01-27  0.0000  0.0010 -0.0050  1293-01-05  0.030  0.078  0.311  1215-01-20
 1300 -0.0011  0.0031 -0.0132  1393-01-10  0.0000  0.0010 -0.0041  1317-01-06  0.026  0.074  0.262  1338-08-23
 1400  0.0005  0.0028  0.0117  1482-07-13 -0.0000  0.0010 -0.0041  1480-01-26 -0.012  0.067 -0.251  1482-07-23
 1500  0.0012  0.0029  0.0124  1529-09-28  0.0000  0.0010 -0.0047  1583-12-26 -0.030  0.070 -0.259  1529-09-23
 1600  0.0004  0.0027  0.0102  1608-10-18 -0.0000  0.0010 -0.0044  1631-12-19 -0.010  0.067 -0.231  1608-10-23
 1700 -0.0011  0.0033 -0.0123  1796-10-21 -0.0000  0.0010 -0.0042  1779-01-06  0.026  0.079  0.277  1796-10-22
 1800 -0.0011  0.0033  0.0124  1892-10-07  0.0000  0.0010 -0.0041  1830-04-21  0.028  0.080  0.249  1801-11-22
 1900  0.0007  0.0031  0.0124  1947-12-29 -0.0000  0.0010 -0.0042  1990-01-19 -0.017  0.076 -0.287  1940-01-21
 2000  0.0012  0.0032 -0.0121  2035-12-31  0.0000  0.0010 -0.0046  2038-01-11 -0.030  0.078  0.264  2035-12-22
 2100  0.0001  0.0030 -0.0142  2159-10-17  0.0000  0.0011  0.0050  2121-03-16 -0.002  0.073  0.322  2159-10-23
 2200 -0.0012  0.0034 -0.0159  2241-01-10 -0.0000  0.0011 -0.0047  2289-01-11  0.028  0.084  0.317  2240-10-23
 2300 -0.0004  0.0034 -0.0172  2317-10-27  0.0000  0.0011  0.0041  2364-03-25  0.010  0.084  0.350  2396-10-23
 2400  0.0005  0.0036  0.0187  2413-10-28 -0.0000  0.0011 -0.0045  2444-02-07 -0.013  0.086 -0.420  2413-10-23
 2500  0.0002  0.0036  0.0154  2555-03-23  0.0000  0.0011  0.0049  2557-06-20 -0.006  0.088 -0.323  2555-03-20
 2600  0.0003  0.0036  0.0135  2650-11-21  0.0000  0.0011  0.0044  2679-03-03 -0.006  0.087 -0.313  2650-11-22
 2700 -0.0002  0.0037  0.0173  2776-10-28 -0.0000  0.0012 -0.0051  2799-01-04  0.004  0.091  0.379  2712-11-22
 2800 -0.0003  0.0039  0.0146  2871-06-09  0.0000  0.0012  0.0052  2898-03-19  0.007  0.096  0.308  2888-08-21
 2900  0.0002  0.0049  0.0218  2997-05-19 -0.0000  0.0013  0.0056  2963-07-19 -0.004  0.119 -0.526  2997-05-19
 3000 -0.0017  0.0078 -0.0159  3000-07-09 -0.0004  0.0014 -0.0044  3000-09-19  0.024  0.186  0.297  3000-06-20
Seasons, all years    0.000   0.082   0.416 -1998-06-24
Other 8, all years    0.000   0.082  -0.526  2997-05-19
```

</details>

<details>
<summary>W560 · 2000B ceiling</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0000  0.0030  0.0184  2997-05-18  0.0000  0.0008 -0.0046 -1838-08-17  0.000  0.073 -0.432  2997-05-19
-2000  0.0001  0.0049  0.0172 -1947-12-08 -0.0000  0.0011  0.0046 -1918-10-03 -0.003  0.119  0.369 -1998-07-25
-1900  0.0003  0.0037  0.0146 -1817-05-06  0.0000  0.0010 -0.0046 -1838-08-17 -0.007  0.090 -0.331 -1817-05-24
-1800 -0.0002  0.0033  0.0144 -1768-12-27 -0.0000  0.0010 -0.0041 -1799-03-11  0.004  0.080  0.301 -1767-08-24
-1700 -0.0006  0.0033 -0.0117 -1627-04-24  0.0000  0.0010  0.0037 -1683-10-08  0.015  0.079  0.290 -1627-04-22
-1600 -0.0002  0.0033  0.0134 -1548-02-15 -0.0000  0.0009 -0.0039 -1555-08-08  0.005  0.081  0.287 -1538-09-22
-1500  0.0003  0.0032  0.0150 -1475-09-26 -0.0000  0.0009  0.0043 -1440-10-12 -0.008  0.079 -0.317 -1475-09-23
-1400  0.0008  0.0031 -0.0132 -1311-10-21  0.0000  0.0009 -0.0042 -1392-08-30 -0.020  0.075  0.302 -1311-10-22
-1300  0.0003  0.0028 -0.0103 -1253-09-03 -0.0000  0.0009  0.0039 -1213-10-18 -0.006  0.067  0.213 -1262-03-22
-1200 -0.0014  0.0031 -0.0123 -1106-05-20  0.0000  0.0008  0.0034 -1157-10-04  0.033  0.075  0.278 -1106-05-22
-1100 -0.0004  0.0027  0.0116 -1026-05-15  0.0000  0.0008  0.0037 -1085-09-07  0.010  0.065 -0.277 -1026-05-23
-1000  0.0005  0.0026  0.0105  -911-10-18 -0.0000  0.0008  0.0039  -978-10-26 -0.011  0.063 -0.213  -929-05-23
 -900  0.0016  0.0031  0.0124  -807-05-31  0.0000  0.0008  0.0032  -842-09-13 -0.038  0.076 -0.307  -807-03-21
 -800 -0.0003  0.0026 -0.0103  -743-10-26 -0.0000  0.0007  0.0028  -711-10-18  0.008  0.063  0.220  -743-10-22
 -700 -0.0010  0.0028 -0.0099  -693-06-10 -0.0000  0.0007  0.0038  -679-10-07  0.025  0.069  0.222  -693-05-23
 -600 -0.0010  0.0028 -0.0097  -538-08-12  0.0000  0.0008 -0.0028  -590-03-11  0.025  0.068  0.209  -539-06-23
 -500  0.0014  0.0028  0.0089  -469-08-13 -0.0000  0.0008  0.0039  -492-10-24 -0.034  0.067 -0.198  -469-08-25
 -400  0.0008  0.0025  0.0105  -382-12-08  0.0000  0.0007 -0.0032  -381-01-05 -0.021  0.061 -0.244  -386-01-19
 -300 -0.0002  0.0025 -0.0108  -209-10-15  0.0000  0.0007  0.0033  -209-10-15  0.004  0.058 -0.223  -286-06-23
 -200 -0.0019  0.0029 -0.0111  -159-03-09 -0.0000  0.0007  0.0029  -193-10-09  0.047  0.070  0.233  -159-02-18
 -100 -0.0001  0.0025  0.0095  -018-01-07  0.0000  0.0007  0.0031  -006-10-23  0.002  0.062 -0.218  -019-12-21
    0  0.0017  0.0028  0.0104  0061-10-17 -0.0000  0.0007 -0.0028  0082-02-22 -0.040  0.068 -0.189  0045-05-22
  100  0.0017  0.0028  0.0118  0157-12-14 -0.0000  0.0007  0.0026  0108-04-02 -0.042  0.069 -0.256  0157-12-21
  200 -0.0015  0.0028 -0.0098  0291-01-27  0.0000  0.0007  0.0030  0241-02-07  0.037  0.069  0.226  0299-11-22
  300 -0.0023  0.0033 -0.0116  0376-01-03 -0.0000  0.0007  0.0030  0333-10-06  0.056  0.079  0.224  0302-01-20
  400 -0.0002  0.0027 -0.0095  0472-08-29  0.0000  0.0007  0.0026  0463-03-15  0.004  0.064  0.195  0417-05-22
  500  0.0022  0.0031  0.0101  0571-11-28  0.0000  0.0007 -0.0029  0548-01-04 -0.053  0.075 -0.220  0569-03-20
  600  0.0019  0.0030  0.0099  0611-12-26 -0.0000  0.0007  0.0029  0685-03-24 -0.046  0.073 -0.192  0657-10-23
  700 -0.0016  0.0027 -0.0104  0756-08-15  0.0000  0.0007  0.0030  0795-10-15  0.039  0.067  0.231  0756-08-23
  800 -0.0019  0.0029 -0.0092  0889-04-16 -0.0000  0.0007 -0.0029  0807-01-06  0.047  0.071  0.217  0877-04-19
  900  0.0001  0.0027 -0.0100  0925-04-11  0.0000  0.0007  0.0029  0985-03-07 -0.003  0.064  0.233  0925-04-20
 1000  0.0018  0.0029  0.0111  1008-10-03  0.0000  0.0007  0.0030  1058-02-01 -0.044  0.072 -0.240  1008-11-22
 1100  0.0005  0.0023  0.0101  1198-07-18 -0.0000  0.0007 -0.0029  1105-12-21 -0.012  0.056 -0.223  1151-07-24
 1200 -0.0010  0.0026 -0.0108  1215-01-28  0.0000  0.0007 -0.0035  1216-04-05  0.023  0.065  0.236  1215-01-20
 1300 -0.0013  0.0028 -0.0105  1338-08-03  0.0000  0.0008  0.0033  1392-03-12  0.031  0.068  0.210  1326-08-23
 1400  0.0005  0.0024  0.0101  1435-08-05 -0.0000  0.0007 -0.0029  1419-04-13 -0.013  0.058 -0.223  1482-10-23
 1500  0.0012  0.0026  0.0106  1576-10-05  0.0000  0.0007 -0.0032  1583-12-26 -0.029  0.062 -0.231  1576-09-23
 1600  0.0004  0.0025  0.0085  1608-10-24 -0.0000  0.0007 -0.0030  1631-12-19 -0.010  0.061 -0.204  1608-10-23
 1700 -0.0010  0.0028 -0.0107  1796-10-21 -0.0000  0.0007 -0.0032  1779-01-05  0.025  0.068  0.253  1766-03-20
 1800 -0.0012  0.0029 -0.0102  1878-01-05  0.0000  0.0007  0.0034  1878-03-11  0.028  0.070  0.225  1852-02-19
 1900  0.0007  0.0028  0.0117  1947-12-29 -0.0000  0.0007  0.0028  1910-03-05 -0.017  0.069 -0.232  1948-01-21
 2000  0.0013  0.0029  0.0117  2097-10-06  0.0000  0.0008 -0.0031  2077-12-30 -0.031  0.070 -0.253  2026-10-23
 2100  0.0000  0.0027 -0.0113  2159-10-17 -0.0000  0.0008  0.0035  2121-03-17  0.000  0.065  0.238  2159-10-23
 2200 -0.0012  0.0031 -0.0130  2241-01-13 -0.0000  0.0008 -0.0032  2289-01-11  0.028  0.076  0.262  2206-09-23
 2300 -0.0003  0.0030 -0.0134  2396-10-22  0.0000  0.0008 -0.0036  2328-12-29  0.007  0.073  0.311  2396-10-23
 2400  0.0004  0.0031  0.0161  2413-10-25 -0.0000  0.0008  0.0033  2492-02-26 -0.009  0.075 -0.383  2413-10-23
 2500  0.0003  0.0034  0.0121  2555-03-17  0.0000  0.0009 -0.0044  2532-01-06 -0.008  0.082 -0.261  2529-03-20
 2600  0.0002  0.0032  0.0117  2650-11-21  0.0000  0.0009 -0.0038  2664-12-07 -0.004  0.078 -0.271  2650-11-22
 2700 -0.0001  0.0033  0.0144  2776-10-27 -0.0000  0.0010 -0.0039  2795-10-30  0.003  0.080 -0.290  2792-05-20
 2800 -0.0003  0.0036 -0.0133  2856-08-16  0.0000  0.0010  0.0043  2866-03-18  0.007  0.087 -0.273  2875-05-20
 2900  0.0002  0.0044  0.0184  2997-05-18 -0.0000  0.0011  0.0042  2955-10-31 -0.004  0.108 -0.432  2997-05-19
 3000 -0.0017  0.0068 -0.0143  3000-07-11 -0.0005  0.0012 -0.0029  3000-09-19  0.031  0.165  0.275  3000-06-20
Seasons, all years    0.000   0.073   0.371  2980-09-21
Other 8, all years    0.000   0.073  -0.432  2997-05-19
```

</details>

<details>
<summary>Z256 · 2000B ceiling</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0000  0.0079 -0.0438  -062-11-09  0.0000  0.0028  0.0151 -1846-09-14  0.000  0.192  0.912  -175-01-19
-2000  0.0000  0.0102  0.0386 -1990-05-22 -0.0000  0.0029 -0.0117 -1907-12-19 -0.001  0.247 -0.883 -1990-05-24
-1900  0.0003  0.0083  0.0384 -1817-08-17  0.0000  0.0029  0.0151 -1846-09-14 -0.007  0.197 -0.827 -1817-08-24
-1800 -0.0002  0.0084  0.0339 -1768-10-23 -0.0000  0.0029  0.0107 -1758-08-26  0.005  0.203 -0.791 -1768-10-22
-1700 -0.0004  0.0077 -0.0377 -1656-12-14  0.0000  0.0029  0.0136 -1643-09-21  0.010  0.189  0.795 -1656-12-20
-1600 -0.0000  0.0080 -0.0294 -1530-09-09 -0.0000  0.0029  0.0143 -1595-09-15  0.001  0.193  0.643 -1530-09-22
-1500 -0.0002  0.0081 -0.0302 -1469-11-14 -0.0000  0.0029 -0.0122 -1421-12-19  0.005  0.195 -0.594 -1403-09-22
-1400  0.0011  0.0080 -0.0350 -1325-08-27  0.0000  0.0029  0.0133 -1392-09-22 -0.025  0.193  0.759 -1325-08-24
-1300  0.0003  0.0067  0.0310 -1266-12-21 -0.0000  0.0028 -0.0113 -1253-11-24 -0.007  0.162 -0.733 -1266-12-21
-1200 -0.0009  0.0076 -0.0336 -1106-11-22 -0.0000  0.0029  0.0111 -1157-09-29  0.023  0.183  0.765 -1106-11-20
-1100 -0.0007  0.0078  0.0330 -1020-08-22  0.0000  0.0028 -0.0117 -1098-12-07  0.017  0.189  0.719 -1060-12-20
-1000  0.0005  0.0072  0.0278  -933-09-20 -0.0000  0.0028  0.0114  -906-09-30 -0.012  0.172 -0.592  -993-08-25
 -900  0.0011  0.0066  0.0280  -852-11-13  0.0000  0.0028  0.0124  -858-09-17 -0.026  0.158 -0.564  -852-11-21
 -800  0.0001  0.0075 -0.0361  -743-12-15 -0.0000  0.0028  0.0125  -786-09-02 -0.003  0.182  0.708  -743-10-22
 -700 -0.0010  0.0078 -0.0313  -664-12-12 -0.0000  0.0029  0.0117  -695-10-17  0.025  0.191 -0.611  -621-09-23
 -600 -0.0014  0.0077 -0.0337  -538-12-02  0.0000  0.0028  0.0124  -572-10-31  0.035  0.188  0.564  -538-11-21
 -500  0.0015  0.0071  0.0291  -476-08-31 -0.0000  0.0029  0.0150  -492-10-24 -0.036  0.170  0.616  -495-11-22
 -400  0.0009  0.0082 -0.0390  -301-09-10  0.0000  0.0028 -0.0116  -400-01-01 -0.021  0.201  0.810  -301-09-23
 -300  0.0001  0.0080 -0.0354  -265-10-24  0.0000  0.0028  0.0124  -241-10-25 -0.004  0.194  0.834  -265-10-23
 -200 -0.0022  0.0084 -0.0382  -175-01-20 -0.0000  0.0029  0.0115  -169-10-05  0.053  0.207  0.912  -175-01-19
 -100  0.0000  0.0080 -0.0438  -062-11-09  0.0000  0.0028  0.0148  -006-10-24 -0.001  0.197  0.880  -064-09-23
    0  0.0015  0.0074  0.0317  0094-01-02 -0.0000  0.0029  0.0132  0082-10-05 -0.035  0.178 -0.570  0092-12-20
  100  0.0021  0.0077  0.0306  0125-12-30 -0.0000  0.0028  0.0115  0197-10-30 -0.052  0.189 -0.651  0125-12-21
  200 -0.0017  0.0088 -0.0377  0220-11-25  0.0000  0.0028 -0.0145  0289-01-07  0.042  0.214  0.855  0299-12-21
  300 -0.0022  0.0081 -0.0390  0300-12-12 -0.0000  0.0028  0.0127  0317-10-12  0.054  0.197 -0.760  0361-10-23
  400 -0.0010  0.0078 -0.0310  0455-07-12  0.0000  0.0028 -0.0116  0452-01-28  0.025  0.186  0.642  0455-06-22
  500  0.0031  0.0084  0.0353  0566-11-17  0.0000  0.0028 -0.0131  0571-12-31 -0.076  0.204 -0.677  0534-12-21
  600  0.0013  0.0078 -0.0274  0657-01-22 -0.0000  0.0028  0.0119  0631-03-18 -0.031  0.191 -0.634  0600-12-21
  700 -0.0010  0.0081 -0.0334  0715-10-28  0.0000  0.0028  0.0117  0755-10-18  0.024  0.197 -0.691  0742-10-24
  800 -0.0024  0.0083 -0.0321  0870-10-13 -0.0000  0.0028 -0.0133  0823-01-01  0.057  0.205  0.623  0821-01-19
  900  0.0004  0.0076 -0.0336  0910-11-21  0.0000  0.0028 -0.0119  0902-12-25 -0.010  0.185  0.771  0910-11-22
 1000  0.0015  0.0074  0.0334  1008-06-16  0.0000  0.0028 -0.0118  1010-01-14 -0.036  0.178 -0.688  1008-06-22
 1100  0.0013  0.0075  0.0320  1121-12-24 -0.0000  0.0028  0.0122  1149-03-17 -0.031  0.181 -0.730  1121-12-22
 1200 -0.0019  0.0081  0.0323  1245-06-17  0.0000  0.0028 -0.0120  1261-01-14  0.047  0.197 -0.806  1245-06-21
 1300 -0.0004  0.0078  0.0311  1393-11-19  0.0000  0.0028 -0.0113  1352-02-29  0.010  0.188 -0.701  1301-01-20
 1400 -0.0002  0.0073 -0.0321  1465-07-15 -0.0000  0.0028 -0.0120  1440-02-10  0.004  0.173  0.664  1465-07-23
 1500  0.0012  0.0080  0.0391  1529-10-08  0.0000  0.0028 -0.0106  1592-01-01 -0.030  0.192 -0.780  1529-10-23
 1600  0.0003  0.0081  0.0365  1687-07-13 -0.0000  0.0028  0.0131  1671-11-13 -0.008  0.196 -0.798  1687-07-22
 1700 -0.0006  0.0075  0.0305  1771-01-25 -0.0000  0.0028 -0.0135  1723-02-02  0.014  0.182  0.699  1704-10-23
 1800 -0.0014  0.0075 -0.0296  1815-08-14  0.0000  0.0028  0.0110  1834-12-03  0.035  0.183  0.569  1875-06-21
 1900  0.0010  0.0072  0.0263  1916-02-23 -0.0000  0.0028 -0.0141  1926-02-10 -0.024  0.173 -0.603  1916-04-20
 2000  0.0008  0.0073 -0.0271  2099-10-23  0.0000  0.0028 -0.0127  2053-12-30 -0.020  0.176  0.655  2099-10-23
 2100  0.0005  0.0077  0.0308  2162-11-12 -0.0000  0.0028 -0.0123  2177-02-09 -0.010  0.186  0.640  2177-03-20
 2200 -0.0010  0.0075 -0.0302  2298-09-05 -0.0000  0.0028 -0.0125  2209-02-01  0.025  0.181  0.602  2231-04-20
 2300 -0.0007  0.0075 -0.0309  2346-04-18  0.0000  0.0028 -0.0109  2390-01-06  0.017  0.182  0.642  2346-04-20
 2400  0.0003  0.0075  0.0377  2413-11-17 -0.0000  0.0028 -0.0133  2412-02-09 -0.008  0.182 -0.797  2413-11-22
 2500  0.0002  0.0081 -0.0388  2543-01-21 -0.0000  0.0028 -0.0127  2532-01-21 -0.005  0.198  0.908  2543-01-20
 2600  0.0004  0.0087  0.0304  2603-12-30  0.0000  0.0028 -0.0116  2695-02-08 -0.010  0.212  0.639  2671-11-22
 2700 -0.0001  0.0085 -0.0362  2722-04-04 -0.0000  0.0028  0.0122  2786-04-19  0.002  0.210  0.730  2730-06-21
 2800 -0.0006  0.0083  0.0307  2872-06-01  0.0000  0.0028 -0.0118  2859-08-29  0.014  0.202 -0.691  2872-05-19
 2900  0.0004  0.0098  0.0357  2947-02-13 -0.0000  0.0029 -0.0123  2954-01-31 -0.009  0.236 -0.749  2947-02-19
 3000  0.0013  0.0116  0.0242  3000-03-28 -0.0005  0.0027  0.0075  3000-06-16 -0.042  0.282  0.496  3000-06-20
Seasons, all years    0.000   0.192   0.880  -064-09-23
Other 8, all years    0.000   0.192   0.912  -175-01-19
```

</details>

<details>
<summary>Z320 · 2000B ceiling</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0000  0.0054 -0.0296  -111-09-20  0.0000  0.0020  0.0107 -1846-09-14  0.000  0.132  0.688  -111-09-23
-2000  0.0001  0.0075  0.0285 -1990-06-03 -0.0000  0.0022  0.0088 -1918-10-05 -0.004  0.181 -0.665 -1990-05-24
-1900  0.0003  0.0060 -0.0251 -1880-07-04  0.0000  0.0021  0.0107 -1846-09-14 -0.007  0.145  0.514 -1833-06-24
-1800 -0.0003  0.0058  0.0212 -1800-03-11 -0.0000  0.0021  0.0085 -1771-11-01  0.008  0.140  0.490 -1783-06-24
-1700 -0.0004  0.0054 -0.0234 -1656-12-15  0.0000  0.0021  0.0097 -1643-09-21  0.009  0.131  0.444 -1666-09-23
-1600 -0.0000  0.0059 -0.0249 -1534-01-27 -0.0000  0.0021  0.0090 -1595-09-15  0.001  0.143 -0.548 -1548-02-19
-1500 -0.0002  0.0059  0.0229 -1475-09-27 -0.0000  0.0021  0.0079 -1416-10-01  0.005  0.143  0.473 -1499-06-24
-1400  0.0010  0.0058  0.0220 -1387-12-29  0.0000  0.0021 -0.0091 -1352-08-17 -0.025  0.139 -0.461 -1368-05-23
-1300  0.0003  0.0049 -0.0164 -1232-09-11 -0.0000  0.0021  0.0101 -1274-12-31 -0.007  0.121 -0.348 -1266-12-21
-1200 -0.0010  0.0051 -0.0219 -1106-11-25 -0.0000  0.0021 -0.0080 -1180-01-07  0.024  0.126  0.481 -1106-11-20
-1100 -0.0005  0.0053 -0.0196 -1059-01-08  0.0000  0.0021 -0.0096 -1077-10-08  0.013  0.131  0.453 -1059-01-19
-1000  0.0003  0.0050  0.0217  -944-01-04 -0.0000  0.0021  0.0088  -962-10-20 -0.008  0.122 -0.450  -945-12-21
 -900  0.0012  0.0048  0.0201  -852-11-05  0.0000  0.0020 -0.0091  -863-12-06 -0.030  0.116 -0.382  -876-10-23
 -800 -0.0001  0.0050 -0.0234  -743-10-22 -0.0000  0.0020  0.0098  -786-09-02  0.001  0.122  0.552  -743-10-22
 -700 -0.0009  0.0050 -0.0181  -695-12-20 -0.0000  0.0021  0.0091  -679-10-11  0.023  0.124  0.417  -695-12-21
 -600 -0.0013  0.0053 -0.0251  -585-12-12  0.0000  0.0020 -0.0085  -580-12-06  0.033  0.128  0.543  -538-11-21
 -500  0.0014  0.0049 -0.0182  -460-12-22 -0.0000  0.0021  0.0104  -492-10-25 -0.034  0.119  0.428  -460-12-21
 -400  0.0010  0.0052  0.0199  -382-10-22  0.0000  0.0020 -0.0085  -310-12-07 -0.024  0.127 -0.433  -382-10-23
 -300 -0.0001  0.0051 -0.0216  -222-12-24  0.0000  0.0020  0.0093  -241-10-25  0.002  0.121  0.507  -222-12-20
 -200 -0.0020  0.0057 -0.0296  -111-09-20 -0.0000  0.0021 -0.0085  -199-05-07  0.049  0.141  0.688  -111-09-23
 -100 -0.0001  0.0052 -0.0234  -064-09-11  0.0000  0.0021  0.0102  -006-10-24  0.002  0.128  0.528  -064-09-23
    0  0.0017  0.0052  0.0225  0094-01-03 -0.0000  0.0021 -0.0088  0074-11-09 -0.042  0.124 -0.443  0094-01-19
  100  0.0018  0.0054 -0.0238  0173-11-12 -0.0000  0.0020  0.0081  0125-09-16 -0.043  0.131 -0.466  0108-05-22
  200 -0.0013  0.0059 -0.0259  0220-10-05  0.0000  0.0020 -0.0101  0289-01-07  0.032  0.142  0.585  0220-09-23
  300 -0.0027  0.0058  0.0218  0361-11-02 -0.0000  0.0021  0.0096  0316-02-09  0.066  0.141 -0.450  0361-11-22
  400 -0.0004  0.0052 -0.0191  0457-10-14  0.0000  0.0020  0.0086  0491-12-22  0.010  0.124  0.418  0455-06-22
  500  0.0026  0.0057  0.0222  0598-11-09  0.0000  0.0020 -0.0087  0512-11-15 -0.064  0.138 -0.527  0506-03-21
  600  0.0017  0.0052  0.0207  0619-12-24 -0.0000  0.0020  0.0083  0631-03-18 -0.041  0.129 -0.455  0619-12-22
  700 -0.0014  0.0054 -0.0212  0715-11-02  0.0000  0.0020  0.0094  0755-10-18  0.035  0.132  0.478  0707-09-24
  800 -0.0019  0.0056 -0.0195  0820-10-08 -0.0000  0.0021 -0.0097  0807-01-06  0.047  0.136  0.421  0861-09-22
  900 -0.0000  0.0055 -0.0245  0910-11-08  0.0000  0.0020 -0.0082  0952-06-08  0.000  0.133 -0.467  0929-11-22
 1000  0.0020  0.0053  0.0252  1008-10-22  0.0000  0.0020 -0.0097  1010-01-14 -0.048  0.128 -0.583  1008-09-23
 1100  0.0006  0.0047  0.0190  1166-10-29 -0.0000  0.0020  0.0086  1145-11-26 -0.016  0.113 -0.440  1198-10-23
 1200 -0.0013  0.0052  0.0250  1245-12-01  0.0000  0.0020 -0.0097  1293-01-05  0.032  0.127 -0.483  1245-11-21
 1300 -0.0009  0.0054 -0.0244  1356-12-02  0.0000  0.0020 -0.0085  1380-12-17  0.022  0.132  0.490  1356-11-21
 1400  0.0003  0.0048 -0.0227  1452-01-20 -0.0000  0.0020 -0.0087  1440-02-10 -0.008  0.116  0.529  1452-01-20
 1500  0.0009  0.0050  0.0241  1529-09-29  0.0000  0.0020 -0.0080  1583-12-26 -0.021  0.121 -0.496  1529-10-23
 1600  0.0005  0.0052  0.0201  1655-10-01 -0.0000  0.0020  0.0088  1611-01-25 -0.013  0.128 -0.444  1640-07-22
 1700 -0.0009  0.0050 -0.0230  1796-10-21 -0.0000  0.0020 -0.0090  1723-02-02  0.021  0.123  0.542  1796-10-22
 1800 -0.0011  0.0052 -0.0227  1815-08-14  0.0000  0.0020 -0.0078  1865-04-23  0.026  0.126  0.503  1815-08-24
 1900  0.0007  0.0047  0.0163  1972-02-16 -0.0000  0.0020  0.0091  1954-11-14 -0.017  0.115 -0.325  1989-05-21
 2000  0.0011  0.0048 -0.0194  2033-11-11  0.0000  0.0020 -0.0095  2053-12-30 -0.026  0.116 -0.418  2054-01-19
 2100  0.0002  0.0051 -0.0182  2178-08-04 -0.0000  0.0020 -0.0089  2101-12-24 -0.004  0.122 -0.383  2195-08-22
 2200 -0.0010  0.0051 -0.0207  2241-01-11 -0.0000  0.0020  0.0093  2241-02-24  0.024  0.124  0.421  2270-07-22
 2300 -0.0006  0.0052 -0.0246  2317-07-15  0.0000  0.0020  0.0079  2392-11-18  0.015  0.124  0.553  2317-07-23
 2400  0.0003  0.0055  0.0268  2413-11-07 -0.0000  0.0020 -0.0093  2444-02-08 -0.006  0.135  0.532  2460-08-21
 2500  0.0003  0.0056 -0.0229  2543-01-04 -0.0000  0.0020 -0.0090  2532-01-21 -0.008  0.137  0.520  2543-01-20
 2600  0.0004  0.0057  0.0233  2616-04-29  0.0000  0.0020  0.0086  2687-01-10 -0.009  0.140 -0.507  2616-04-19
 2700 -0.0002  0.0060 -0.0221  2730-07-20 -0.0000  0.0021  0.0087  2728-10-28  0.005  0.144  0.491  2730-06-21
 2800 -0.0005  0.0058  0.0201  2853-08-15  0.0000  0.0021  0.0080  2840-12-27  0.013  0.139 -0.454  2871-04-19
 2900  0.0005  0.0072  0.0267  2994-01-24 -0.0000  0.0021 -0.0097  2970-01-26 -0.011  0.175 -0.550  2947-05-20
 3000 -0.0002  0.0080 -0.0176  3000-06-14 -0.0006  0.0022 -0.0061  3000-01-09 -0.011  0.180  0.305  3000-06-20
Seasons, all years    0.000   0.132   0.688  -111-09-23
Other 8, all years   -0.000   0.132  -0.665 -1990-05-24
```

</details>

<details>
<summary>Z400 · 2000B ceiling</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All -0.0000  0.0041  0.0219  2994-10-23  0.0000  0.0014  0.0075  -006-10-24  0.000  0.099 -0.531  2994-10-22
-2000 -0.0000  0.0060  0.0206 -1976-07-06 -0.0000  0.0016  0.0063 -1918-10-04  0.001  0.146  0.447 -1959-06-23
-1900  0.0004  0.0046 -0.0198 -1877-04-09  0.0000  0.0015  0.0071 -1846-09-15 -0.011  0.113 -0.440 -1831-02-18
-1800 -0.0002  0.0044  0.0179 -1708-12-22 -0.0000  0.0015 -0.0064 -1792-12-09  0.005  0.107 -0.385 -1708-12-20
-1700 -0.0006  0.0041  0.0155 -1610-10-31  0.0000  0.0015  0.0066 -1667-10-04  0.015  0.099 -0.333 -1610-11-21
-1600 -0.0000  0.0046 -0.0182 -1535-01-07 -0.0000  0.0015 -0.0063 -1587-08-17  0.001  0.112  0.415 -1537-11-21
-1500  0.0000  0.0046  0.0186 -1475-09-27 -0.0000  0.0015  0.0069 -1416-10-03 -0.001  0.111 -0.372 -1439-10-22
-1400  0.0010  0.0044  0.0151 -1387-12-29  0.0000  0.0015  0.0066 -1384-09-26 -0.026  0.105 -0.320 -1387-12-21
-1300  0.0002  0.0038 -0.0125 -1255-11-17 -0.0000  0.0015  0.0063 -1273-01-01 -0.005  0.092  0.279 -1228-09-23
-1200 -0.0015  0.0042 -0.0173 -1106-11-21  0.0000  0.0015  0.0057 -1171-01-27  0.036  0.104  0.407 -1106-11-20
-1100 -0.0004  0.0038  0.0148 -1025-06-09  0.0000  0.0014 -0.0066 -1031-12-02  0.011  0.092  0.323 -1059-01-19
-1000  0.0006  0.0039  0.0139  -944-01-04 -0.0000  0.0014  0.0063  -962-10-19 -0.015  0.095 -0.322  -978-02-19
 -900  0.0014  0.0041  0.0167  -852-11-09  0.0000  0.0014 -0.0062  -807-10-09 -0.035  0.100 -0.392  -809-01-19
 -800 -0.0003  0.0036 -0.0172  -743-10-29 -0.0000  0.0014  0.0063  -786-09-02  0.006  0.088  0.390  -743-10-22
 -700 -0.0010  0.0039 -0.0152  -669-02-12 -0.0000  0.0014  0.0065  -679-10-10  0.025  0.095  0.330  -693-05-23
 -600 -0.0011  0.0040 -0.0177  -585-12-11  0.0000  0.0014 -0.0059  -555-09-30  0.027  0.098  0.359  -538-11-21
 -500  0.0014  0.0037  0.0147  -446-06-14 -0.0000  0.0014  0.0074  -492-10-25 -0.035  0.089  0.316  -495-12-21
 -400  0.0010  0.0036  0.0132  -337-12-17  0.0000  0.0014  0.0062  -396-10-01 -0.023  0.087 -0.295  -385-12-21
 -300 -0.0003  0.0036  0.0148  -286-06-05  0.0000  0.0014  0.0064  -241-10-25  0.006  0.087 -0.322  -286-05-23
 -200 -0.0021  0.0042 -0.0195  -111-09-20 -0.0000  0.0014 -0.0063  -174-12-28  0.051  0.102  0.426  -111-09-23
 -100  0.0001  0.0039 -0.0153  -090-10-11  0.0000  0.0015  0.0075  -006-10-24 -0.003  0.095  0.312  -090-10-24
    0  0.0017  0.0039  0.0159  0061-10-17 -0.0000  0.0014 -0.0064  0062-01-04 -0.040  0.093 -0.270  0061-11-21
  100  0.0017  0.0037 -0.0151  0173-11-11 -0.0000  0.0014  0.0056  0151-07-10 -0.041  0.090 -0.324  0139-11-22
  200 -0.0015  0.0041 -0.0163  0261-10-19  0.0000  0.0014  0.0069  0293-10-17  0.035  0.100  0.363  0299-12-21
  300 -0.0025  0.0044 -0.0165  0344-05-31 -0.0000  0.0014  0.0069  0365-10-05  0.060  0.108  0.374  0344-05-22
  400 -0.0002  0.0037 -0.0137  0472-08-30  0.0000  0.0014  0.0056  0469-07-05  0.004  0.090  0.293  0419-12-21
  500  0.0025  0.0042  0.0155  0547-12-07  0.0000  0.0014 -0.0057  0524-09-18 -0.061  0.103 -0.333  0598-06-22
  600  0.0016  0.0040  0.0149  0619-12-24 -0.0000  0.0014  0.0056  0602-05-23 -0.038  0.096 -0.317  0611-09-24
  700 -0.0016  0.0040 -0.0146  0715-11-04  0.0000  0.0014  0.0067  0755-10-18  0.038  0.099  0.353  0755-05-22
  800 -0.0020  0.0042 -0.0163  0880-09-20 -0.0000  0.0014 -0.0068  0870-12-23  0.048  0.101  0.344  0826-04-20
  900  0.0000  0.0037 -0.0167  0910-11-01  0.0000  0.0014  0.0058  0944-07-07 -0.001  0.090 -0.346  0993-07-23
 1000  0.0021  0.0039  0.0149  1040-07-12  0.0000  0.0014 -0.0063  1010-01-14 -0.050  0.095 -0.362  1008-06-22
 1100  0.0006  0.0035  0.0155  1177-07-22 -0.0000  0.0014 -0.0057  1198-10-03 -0.015  0.085 -0.380  1177-07-23
 1200 -0.0015  0.0040  0.0180  1245-12-01  0.0000  0.0014 -0.0069  1293-01-05  0.037  0.097  0.343  1215-01-20
 1300 -0.0009  0.0037 -0.0149  1334-01-22  0.0000  0.0014 -0.0056  1332-12-25  0.021  0.090  0.344  1334-01-20
 1400  0.0005  0.0036  0.0187  1482-07-04 -0.0000  0.0014 -0.0056  1459-04-10 -0.012  0.087 -0.395  1482-07-23
 1500  0.0011  0.0035  0.0155  1529-10-07  0.0000  0.0014 -0.0054  1544-01-07 -0.026  0.084 -0.322  1529-09-23
 1600  0.0006  0.0035  0.0157  1608-07-12 -0.0000  0.0014 -0.0059  1663-12-18 -0.015  0.085 -0.324  1608-06-21
 1700 -0.0012  0.0041 -0.0173  1796-10-20 -0.0000  0.0014 -0.0057  1723-02-03  0.029  0.100  0.387  1796-10-22
 1800 -0.0012  0.0041  0.0161  1892-10-07  0.0000  0.0014 -0.0053  1865-04-23  0.029  0.098 -0.298  1892-02-19
 1900  0.0008  0.0036  0.0144  1972-01-19 -0.0000  0.0014  0.0063  1954-11-13 -0.019  0.087 -0.311  1972-01-20
 2000  0.0013  0.0037 -0.0132  2036-01-19  0.0000  0.0014 -0.0066  2053-12-30 -0.031  0.090  0.295  2036-01-20
 2100  0.0000  0.0036 -0.0179  2159-10-17 -0.0000  0.0014  0.0058  2169-03-08  0.000  0.088  0.419  2159-10-23
 2200 -0.0011  0.0039 -0.0170  2206-10-13 -0.0000  0.0014 -0.0061  2220-04-03  0.028  0.095  0.380  2240-10-23
 2300 -0.0004  0.0039 -0.0185  2396-10-23  0.0000  0.0014  0.0057  2380-03-19  0.010  0.096  0.447  2396-10-23
 2400  0.0005  0.0043  0.0216  2413-11-06 -0.0000  0.0014 -0.0064  2444-02-08 -0.012  0.103 -0.441  2413-10-23
 2500  0.0002  0.0043  0.0181  2555-03-23 -0.0000  0.0014 -0.0059  2508-01-17 -0.006  0.105 -0.394  2555-03-20
 2600  0.0003  0.0043 -0.0179  2662-02-02  0.0000  0.0014  0.0062  2679-03-03 -0.006  0.107 -0.385  2655-07-22
 2700 -0.0002  0.0044  0.0183  2774-08-20 -0.0000  0.0015  0.0060  2727-02-25  0.005  0.107  0.372  2712-11-22
 2800 -0.0003  0.0044 -0.0160  2888-08-14  0.0000  0.0015  0.0059  2866-03-17  0.007  0.106  0.376  2888-08-21
 2900  0.0002  0.0054  0.0219  2994-10-23 -0.0000  0.0015  0.0068  2963-07-19 -0.006  0.133 -0.531  2994-10-22
 3000 -0.0025  0.0087 -0.0177  3000-07-10 -0.0005  0.0018 -0.0053  3000-09-20  0.043  0.208  0.335  3000-06-20
Seasons, all years    0.000   0.099   0.447 -1959-06-23
Other 8, all years   -0.000   0.099  -0.531  2994-10-22
```

</details>

<details>
<summary>K320 · 2000B ceiling</summary>

```text
Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date
  All  0.0000  0.0056 -0.0289  -111-09-20  0.0000  0.0021  0.0110 -1846-09-14 -0.000  0.137 -0.697 -1990-05-24
-2000 -0.0002  0.0078  0.0286 -1990-05-23 -0.0000  0.0022  0.0089 -1918-10-05  0.003  0.187 -0.697 -1990-05-24
-1900  0.0003  0.0061 -0.0247 -1880-07-04  0.0000  0.0021  0.0110 -1846-09-14 -0.007  0.147 -0.508 -1831-02-18
-1800 -0.0003  0.0059 -0.0217 -1783-07-05 -0.0000  0.0021  0.0084 -1705-02-02  0.008  0.145  0.535 -1783-06-24
-1700 -0.0001  0.0056 -0.0225 -1656-12-15  0.0000  0.0021  0.0097 -1643-09-21  0.001  0.135  0.439 -1654-10-23
-1600  0.0004  0.0061  0.0249 -1552-10-14 -0.0000  0.0021  0.0091 -1595-09-15 -0.009  0.147 -0.570 -1552-09-22
-1500  0.0002  0.0062  0.0261 -1475-09-27 -0.0000  0.0021  0.0080 -1416-10-01 -0.005  0.149  0.475 -1469-11-21
-1400  0.0014  0.0060  0.0210 -1368-05-18  0.0000  0.0021 -0.0092 -1352-08-17 -0.035  0.143 -0.485 -1368-05-23
-1300  0.0006  0.0052  0.0181 -1282-12-28 -0.0000  0.0021  0.0101 -1274-12-31 -0.015  0.127 -0.372 -1276-12-20
-1200 -0.0008  0.0054 -0.0196 -1171-11-28  0.0000  0.0021 -0.0080 -1149-08-24  0.019  0.132  0.429 -1106-11-20
-1100 -0.0006  0.0054  0.0196 -1034-12-19  0.0000  0.0021 -0.0096 -1077-10-08  0.014  0.132 -0.453 -1034-12-20
-1000  0.0003  0.0053  0.0204  -944-01-04 -0.0000  0.0021  0.0089  -962-10-20 -0.007  0.130 -0.446  -945-12-21
 -900  0.0009  0.0050  0.0211  -808-02-08  0.0000  0.0021 -0.0091  -863-12-06 -0.023  0.122 -0.394  -809-01-19
 -800 -0.0004  0.0053 -0.0237  -743-10-23 -0.0000  0.0020  0.0099  -786-09-02  0.011  0.130  0.560  -743-10-22
 -700 -0.0012  0.0054 -0.0197  -696-01-30 -0.0000  0.0021  0.0090  -679-10-11  0.030  0.131  0.454  -696-01-20
 -600 -0.0017  0.0055 -0.0252  -538-11-16  0.0000  0.0020 -0.0084  -580-12-06  0.042  0.132  0.561  -538-11-21
 -500  0.0011  0.0049 -0.0193  -460-12-22 -0.0000  0.0021  0.0104  -492-10-25 -0.027  0.118  0.454  -460-12-21
 -400  0.0008  0.0053  0.0204  -382-10-22  0.0000  0.0021 -0.0085  -310-12-07 -0.020  0.130 -0.444  -382-10-23
 -300 -0.0001  0.0051 -0.0223  -222-12-24  0.0000  0.0021 -0.0093  -269-01-22  0.004  0.123  0.516  -222-12-20
 -200 -0.0020  0.0059 -0.0289  -111-09-20 -0.0000  0.0021 -0.0084  -199-05-07  0.047  0.145  0.671  -111-09-23
 -100  0.0002  0.0053 -0.0230  -090-10-11  0.0000  0.0021  0.0103  -006-10-24 -0.005  0.131  0.492  -064-09-23
    0  0.0020  0.0055  0.0255  0094-01-03 -0.0000  0.0021  0.0089  0042-10-18 -0.049  0.132 -0.513  0094-01-19
  100  0.0022  0.0058  0.0231  0111-06-10 -0.0000  0.0020  0.0081  0197-10-30 -0.053  0.140 -0.508  0111-06-23
  200 -0.0008  0.0060 -0.0247  0220-10-05  0.0000  0.0020 -0.0102  0289-01-07  0.020  0.144  0.536  0220-09-23
  300 -0.0023  0.0059 -0.0229  0378-10-28 -0.0000  0.0021  0.0095  0316-02-09  0.057  0.144  0.491  0378-10-23
  400 -0.0001  0.0054 -0.0181  0455-06-26  0.0000  0.0020  0.0086  0491-12-22  0.002  0.129  0.432  0455-06-22
  500  0.0029  0.0061  0.0235  0506-03-21  0.0000  0.0020 -0.0087  0512-11-15 -0.070  0.148 -0.576  0506-03-21
  600  0.0017  0.0055  0.0217  0600-10-01 -0.0000  0.0020  0.0082  0631-03-18 -0.042  0.135 -0.444  0611-09-24
  700 -0.0016  0.0056 -0.0212  0715-11-02  0.0000  0.0020  0.0094  0755-10-18  0.039  0.135  0.430  0732-05-22
  800 -0.0022  0.0058  0.0211  0835-07-08 -0.0000  0.0021 -0.0096  0807-01-06  0.054  0.142  0.472  0882-03-20
  900 -0.0005  0.0056 -0.0242  0942-11-13  0.0000  0.0020 -0.0082  0978-01-14  0.011  0.136 -0.466  0990-08-23
 1000  0.0014  0.0052  0.0217  1008-09-23  0.0000  0.0020 -0.0097  1010-01-14 -0.033  0.126 -0.524  1008-09-23
 1100  0.0002  0.0049  0.0178  1166-10-30 -0.0000  0.0020  0.0086  1145-11-26 -0.004  0.118 -0.402  1198-10-23
 1200 -0.0019  0.0056  0.0236  1245-12-01  0.0000  0.0020 -0.0097  1293-01-05  0.047  0.135 -0.450  1245-06-21
 1300 -0.0014  0.0059 -0.0248  1356-12-01  0.0000  0.0020 -0.0084  1380-12-17  0.033  0.144  0.534  1308-01-20
 1400  0.0001  0.0052 -0.0228  1452-01-20 -0.0000  0.0020 -0.0089  1440-02-10 -0.002  0.124  0.534  1452-01-20
 1500  0.0007  0.0052  0.0229  1529-09-28  0.0000  0.0020 -0.0080  1583-12-26 -0.017  0.127 -0.453  1529-09-23
 1600  0.0007  0.0056  0.0231  1655-10-09 -0.0000  0.0020 -0.0087  1663-12-18 -0.016  0.137 -0.482  1655-10-23
 1700 -0.0005  0.0052 -0.0240  1796-10-21 -0.0000  0.0020 -0.0090  1723-02-02  0.013  0.127  0.568  1796-10-22
 1800 -0.0005  0.0054  0.0205  1892-10-06  0.0000  0.0020 -0.0079  1865-04-23  0.013  0.130  0.452  1815-08-24
 1900  0.0014  0.0050  0.0169  1971-05-05 -0.0000  0.0020 -0.0091  1926-02-10 -0.034  0.122 -0.358  1940-01-21
 2000  0.0019  0.0051 -0.0190  2033-11-11  0.0000  0.0020 -0.0095  2053-12-30 -0.046  0.125 -0.405  2054-01-19
 2100  0.0010  0.0053 -0.0185  2178-08-04 -0.0000  0.0020 -0.0089  2101-12-24 -0.024  0.128 -0.396  2195-08-22
 2200 -0.0003  0.0051  0.0206  2226-05-12 -0.0000  0.0020  0.0094  2241-02-24  0.008  0.123 -0.441  2226-05-21
 2300  0.0000  0.0053 -0.0213  2317-07-15  0.0000  0.0020  0.0078  2392-11-18 -0.001  0.126  0.479  2317-07-23
 2400  0.0005  0.0056  0.0270  2413-11-06 -0.0000  0.0020 -0.0093  2444-02-08 -0.012  0.137 -0.511  2413-10-23
 2500  0.0003  0.0057 -0.0243  2543-01-04 -0.0000  0.0020 -0.0090  2532-01-21 -0.007  0.140  0.544  2543-01-20
 2600  0.0001  0.0060 -0.0240  2662-03-02  0.0000  0.0020  0.0086  2687-01-10 -0.001  0.146 -0.540  2616-04-19
 2700 -0.0010  0.0062 -0.0237  2730-07-20 -0.0000  0.0021  0.0086  2728-10-28  0.023  0.150  0.512  2730-07-22
 2800 -0.0015  0.0062 -0.0213  2888-06-15  0.0000  0.0021  0.0080  2840-12-27  0.036  0.148 -0.493  2871-04-19
 2900 -0.0006  0.0075  0.0266  2994-01-24 -0.0000  0.0021 -0.0096  2970-01-26  0.016  0.182  0.568  2967-07-22
 3000 -0.0011  0.0080 -0.0180  3000-06-14 -0.0006  0.0022 -0.0060  3000-01-09  0.018  0.179  0.311  3000-06-20
Seasons, all years   -0.000   0.137   0.671  -111-09-23
Other 8, all years   -0.000   0.137  -0.697 -1990-05-24
```

</details>
