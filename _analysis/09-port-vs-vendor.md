# Porting the ephemeris instead of vendoring it — design note

> **STATUS: APPROVED AND IMPLEMENTED, 2026-09-03** (`62a41bf`). The invariant held: the
> characterization golden regenerates **bit-identical** and no tolerance moved. Suite 109 cases /
> 11 763 assertions; tidy 0; the exports gate now reports **no `Astronomy_*` symbols in the shipped
> library at all**; TSan 0 races; `grep -rn Astronomy_ src/` is empty.
>
> Two estimates in this note were wrong in the honest direction and are worth recording:
> - **Size of the port.** Estimated ~440 lines; the delivered implementation is **1 259** across
>   five files. The estimate counted the series drivers but not the machinery they need (the lunar
>   context, the VSOP evaluator, the rotation composition).
> - **Binary cost.** Predicted "unchanged (±52 KB is already what the linker keeps)". Measured, the
>   dead-stripped full-API binary went **90 136 → 71 704 bytes — 18 KB smaller**, because we carry
>   Earth's VSOP terms rather than all eight planets' tables.
>
> Verification exceeded the bar this note set. The oracle compared our implementation against the
> retained engine at pinned Terrestrial Time over 400 000 samples per stage and found **exactly zero
> difference — bit for bit, on every compared double**, not merely inside the 1e-6 arcsec gate. Each
> stage also shipped a negative control: a mutated copy of the port carrying the same class of
> one-digit error this repository has actually shipped (a nutation amplitude off by one unit, the
> D11 obliquity sign, a ΔT slope's last digit), asserted to FAIL. It did. That is what makes the
> zero meaningful rather than the signature of a harness comparing nothing.

Written 2026-09-03 after the owner objected to carrying a 13 063-line third-party file in `src/`.
This is a STRUCTURE change and, by the project's phase rule, it cannot be mixed with an accuracy
change — it was its own phase with its own invariant.

## First, a retraction

The accuracy phase's plan overstated the case for vendoring. **Another codebase's unverified
output proves nothing about this one.** Our standard is to measure every number here against
USNO, JPL or a compiled oracle. We removed the unsupported claims from the
plan, the audit and the docs (`17c53ae`). What remains as genuine support for vendoring is only:
astronomy-engine is calibrated by its author against NOVAS/DE405, and this repo measured the result
itself. The first is a claim about someone else's testing; only the second is ours.

## What we are actually carrying, measured

| | |
|---|---|
| vendored file | 13 063 lines, 261 functions |
| functions reachable from our three entry points | **19** |
| functions never reachable | 242 (**96 % of the file**) |
| binary cost after dead-strip | +52 KB (the linker already discards the unreachable 96 %) |

The three entry points are `Astronomy_EclipticGeoMoon`, `Astronomy_SunPosition` and
`Astronomy_TimeFromDays`. Everything else — planets other than Earth, eclipses, transits, the Pluto
gravity simulator, star catalogs, constellations, magnitudes, seasons, apsides, its own rise/set
searches — is dead weight in the source tree.

The astronomy we actually depend on, by size:

| piece | lines |
|---|---|
| `CalcMoon` — the ILE/Brown lunar series | 133 |
| Earth VSOP87 coefficient arrays (7 of the 52 in the file) | 72 |
| `iau2000b` nutation — IAU 2000B **truncated to its five largest lunisolar terms**, not its full 77 (corrected 2026-09-03: this row said "77 terms" while scoping the port, which was wrong — the vendored code evaluated five, and so does ours) | 46 |
| precession, mean obliquity, `e_tilt`, frame rotations | ~100 |
| ΔT (Espenak/Meeus polynomial) and the time constructors | ~90 |
| **total** | **~440** |

So the repository carries **13 063 lines to use about 440.**

## Why "just write it ourselves" was rejected before, and why that reason is now gone

The original fix plan (§1) offered Option B — extend the series in place — and rejected it as
"hand-written astronomy with no oracle in-repo". That objection was correct **then**. It is not
correct now, and the difference is the whole point of this note:

1. There is a USNO golden suite (595 phase instants, 40 rise/set location-days) that did not exist
   when the option was rejected.
2. The characterization golden pins every output exactly.
3. **astronomy-engine can be kept as a test-only oracle.** Moved to `tests/third_party/` beside
   Catch2, it never ships, but a test can assert our own implementation against it at 1e-9 over
   millions of samples. That is a far stronger check than the "compare a few values by hand" that
   Option B originally implied — and it is exactly how the phase already validated the corrected
   illuminated fraction.

Transcription risk is the real one: this repo has already been bitten by exactly that, twice — the
Sun's mean-anomaly epoch in the old lunar series was mistyped by 0.2° (audit G51), and the obliquity
cubic term had a flipped sign (D11). Both survived for years. The mitigation is mechanical rather
than careful: the oracle test would have caught both in one run.

## What changes if we port

**Gained**
- `src/` becomes 100 % code this project owns, cites and measures — which is the repository's
  stated contract, currently violated by a 13 k-line file nobody here has read.
- A real file and API split (`moon/`, `sun/`, `math/nutation.*`) instead of one god file.
- The local patch disappears: we would not port a diagnostic counter, so the data race and the
  re-apply-on-upgrade ritual both cease to exist.
- Review surface drops by 96 %; `clang-tidy` and coverage stop needing vendored-code carve-outs.

**Lost**
- Upstream fixes stop arriving for free. Mitigated by keeping the oracle: a single test run against
  a newer upstream tells us whether anything moved.
- Someone here owns the astronomy. That is the honest cost, and it is a real one.
- One phase of work (estimate below), with a real chance of a transcription bug that the oracle
  catches but only if the oracle test is written first.

**Unchanged**
- Accuracy. This is a transcription, not a re-derivation: the ported series must agree with the
  oracle to numerical noise, and the existing USNO tolerances stay exactly where they are. If any
  measured number moves, the port is wrong — that is the invariant, and it is the same shape as the
  refactor phase's "characterization never moves".
- Shipped binary size (±52 KB is already what the linker keeps).

## Shape, if approved

```
src/moon/moonpos.{h,cpp}      ILE/Brown lunar series — our own, cited term by term
src/sun/sunpos.{h,cpp}        Earth VSOP87 series + light-time -> apparent solar longitude
src/math/nutation.{h,cpp}     IAU 2000B nutation + precession + true obliquity
src/math/deltat.{h,cpp}       ΔT model, with the question of §"open" below
tests/third_party/astronomy/  the vendored engine, TEST-ONLY, never compiled into the library
tests/oracle_tests.cpp        our implementation vs the oracle, dense sampling, 1e-9
```

Order of work, each step keeping the suite green: oracle test first (against the still-vendored
engine), then port one series at a time behind it, then move the vendored file out of `src/`, then
delete the build carve-outs it required.

Estimate: comparable to the accuracy phase — days, not hours — dominated by writing the oracle
tests and by verification, not by typing the coefficients.

## Open question this note does NOT decide

ΔT. If we port, the Espenak/Meeus polynomial comes with us and so does its drift (+5.87 s in 2026,
+23.8 s by 2050 — audit G57). Porting is the natural moment to decide between keeping it, exposing
a caller-supplied ΔT (the ERFA/SOFA pattern: the library refuses to guess), or embedding a measured
constant with a stated expiry. Live evidence for that decision, fetched 2026-09-03 from IERS
Bulletin C 72: `UTC-TAI = -37 s` **"from 2017 January 1, until further notice"**, and no leap second
at the end of 2026 — the quantity has not moved in nine years, and Bulletin C is issued only twice a
year. A single hardcoded constant would therefore have been accurate to within ±0.9 s for that whole
period, against the polynomial's present 5.87 s error. That deserves its own note.
