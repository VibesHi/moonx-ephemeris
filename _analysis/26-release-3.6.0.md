# 3.6.0 — interval boundaries and local solar maximum

Changes relative to v3.5.0. The sign of an opposition and the choice of a
tithi seed are implementation details. The exception to least separation
at a graze changes the published definition of maximum, so the owner
chose a minor version. All previous arguments and result layouts remain.

## 1. Continuation

A Moon–Sun opposition exposed a rounding asymmetry. From engine second
1679829.2462591585, the first answer was 1701690.4453957253. There the
signed gaps to +π and −π were 0 and 4.44 × 10⁻¹⁶ rad. Treating the two
signs as different targets yielded another opposition at 1701690.4453957258.
The search now considers a single representative of each conjunction
or opposition. The caller can still find two different aspects less
than a second apart.

In the [walk](26-probes/continuation.cpp) between January 2000 and January
2050 the Sun and Mercury through Pluto compete for 0°, 60°, 90°, 120° and
180°. The loop includes the call across the cutoff. Successive answers
for the same pair less than 0.01 s apart were all oppositions. The forward
walk fell from 46,663 calls to 46,657, the backward one from 46,667 to
46,657. Neither repeated an event.

For a custom Moon–Sun target taken from the public positions at engine
second zero, 80 iterations could leave many representable times in the
bracket. Starting at zero, all 10,000 backward calls in the 3.5.0 probe
returned the same event within a microsecond. Starting at 3600 returned
it 25 times. Halving until the endpoints are adjacent gives one event
from either start. Both domain endpoints now work for nine full-span
bodies with targets derived at the endpoint and a start ten seconds
inside. The lower endpoint used to fail in all nine cases.

The [clock probe](26-probes/clock_steps.cpp) samples ΔT one millisecond
either side of all 14 polynomial joins. Eight between −500 and 2050 step
back by 0.116791 / 0.251115 s RMS / worst. The owner chose the earlier
engine time for each repeated TT crossing. The aspect search holds the
pre-step position until TT catches up and uses the same pre-step bracket
from either direction. A fixed bracket matters when rounding puts
adjacent ancient longitudes on alternating sides of a target.
The positions and ΔT polynomials stay unchanged.

For one Moon–Sun angle midway across each repeated interval, searches
from 100 seconds to either side formerly disagreed by 0.116792 / 0.251114 s
RMS / worst. Both now give exactly the earlier time. For a wider check,
take targets 1%, 10%, 25%, 50%, 75%, 90% and 99% of a step before each
join for each available body. Both directions agreed on all 714 pairs
at both optimization levels. Resuming at the event never repeated it.
For 21 searches at the start of small-body coverage in 1600 the preceding
event was unavailable. [Clock results](26-probes/clock_steps.out).

Tithis and new moons cannot repeat in those windows. The nearest of
the 12° boundaries at the eight joins lay 2,413.277 seconds away.
Moonrise also depends on the rotation angle in UT. At one equatorial
site per join selected to put moonrise inside the repeated stretch of
TT, the next rise and lunar day searches advanced from that rise.
No change to the local searches was needed.

Tithi endpoints now use a common mean-grid seed for each 12° boundary,
indexed by lunation and step. If rounding puts an input across the solved
boundary, the adjacent interval reuses that endpoint. In the 2020–2029
walk, feeding the end straight back into the API removed 833 duplicate
steps. Repeating the test over −1999 through 2999 gave 1,854,871 steps,
no repeats, no changes of number at a returned start and no mismatched
adjacent bounds. [Walk output](26-probes/continuation.out).

The [snapshot check](26-probes/snapshot.py) compares every scenario
field and the rest of the file against the previous tag. Of 30 tithi
bounds in 15 scenarios from 1970 to 2126, 24 changed, by 0.319 / 0.954 µs
RMS / worst over the changed values. Every other field matched.
[Individual changes](26-probes/snapshot.out). Regenerating the Moon,
planet, station and ingress references produced identical files.

## 2. Grazes

> **2026-12-22.** The depth rule described here was replaced. The maximum is the least separation, kept
> between the innermost contacts. See [note 28](28-release-3.6.0-review.md#local-solar-maximum).

The apparent radii change during a local eclipse. At a graze the
closest approach of the centres can occur outside the interval when
the limbs satisfy the contact condition. The owner chose the deepest
point of the innermost phase in that case. The depth is the absolute
difference of semidiameters minus separation for internal contacts,
or their sum minus separation for external contacts. The solver
maximizes that function on the contact interval. The tests reconstruct
depth independently from the public horizontal directions, geocentric
ranges and the observer's WGS84 position.

The [comparison](26-probes/solar_changes.py) checks status, times,
magnitudes, obscurations, horizontal positions and masks. At the 89
sea-level USNO inputs from 1999–2026, 11,896 greatest-eclipse inputs
from −1999 through 2999, and the 14 below-horizon or miss inputs, every
result matched 3.5.0, including one previously unmatched global eclipse.
The [full solar sweep](26-probes/solar.out) reproduced the earlier
output byte for byte.

For 1999-08-11, 2017-08-21, 2023-10-14 and 2024-04-08, bisect along
the meridian toward both path edges. Check for a hit and a miss
before bisecting. In the first experiment all four northern endpoints
at 89° N were still inside the partial phase. That selected 16 polar
controls in place of outer-edge sites. The repeated experiment continues
across the pole along the opposite meridian. Keep the final
interior latitude after 38 bisections for the inner phase. For the
outer phase, move 10⁻⁶, 10⁻⁵, 10⁻⁴ and 10⁻³ degrees inward after 36
bisections. Four more sites in 1999 and 2023 test the switch between
least separation and greatest depth. Within one second of a contact,
check which side contains closest approach with a centred five-point
derivative of squared separation at 16-second spacing. The cubic term
of the three-point fit had placed closest approach on the wrong side
in these cases. Keep the ordinary solution if the rule agrees.

| Phase | Changed / sampled | Time shift RMS / worst s among changes | Largest absolute magnitude change | Largest absolute area change |
|---|---:|---:|---:|---:|
| Inner | 8 / 8 | 0.117850 / 0.233608 | 9.73 × 10⁻⁸ | 2.42 × 10⁻⁷ |
| Outer | 6 / 32 | 2.818863 / 4.216051 | 2.81 × 10⁻⁷ | 1.80 × 10⁻¹⁰ |
| Rule boundary | 4 / 4 | 8.108747 / 11.498484 | 3.38 × 10⁻⁶ | 8.59 × 10⁻⁹ |

All contact times and masks remained unchanged. [Per-site differences](26-probes/solar_changes.out).

## 3. Additional printed times and checks

The [almanac measurements](26-probes/tithi.out) preserve the original
1,416 first ends in 2024–2027 and score 68 second ends separately.
The 2018–2022 archive provides 1,855 ends. On 2018-12-27 the print
skips K 6. No time was supplied for it. On 2019-10-21 the end of K 8
on p. 406 reads 29 h 52.5 min IST. The raw maximum discrepancy of
1,620.563 s falls only to 1,618.429 s on the observed clock. The
comparison includes this row and prints a separate statistic excluding
it. The five times on the English Panchang page for March 22–25, 2022
all agree to the printed minute. [Source recipes](../tests/README.md#indian-astronomical-ephemeris-tithi-ends).

An extra response in a copy of the USNO inputs previously replaced
a verified Dallas observation under the same date, location and
height. Verification, the solar generator and the sweep now reject
unlisted files and duplicate observations. The solar comparison counts
occupy checked table rows, so single-digit changes are checked with
their labels. Declared outputs and recorded fingerprints must cover
the same files. In a separate failure test, omitting the houses binary
used to leave a current build marker beside failed outputs. A group
now receives its marker only after the sweeps and rendering succeed.

An interrupted rebuild could still leave an older binary with the new
source record. The builder now invalidates its record first and publishes
it only after linking and checking the sources again. A forced object
write failure left the old houses executable in place. The runner rejected
it before use. Swapping the record while running the 775-cusp Dalton
comparison also prevented publication. A fingerprint group may declare
only one partial output per file because its recorded lines omit the
section identifier.

The ephemeris generator now retains compact fortnight letters and
checks doubled letters for agreement. Regenerating all nine issues
left every printed end unchanged. The observed-clock solver restricts
each trial to the daily C04 segment containing the TT root. The first
version extended the segment's slope throughout the two-hour window
on each side of print, even across a day boundary. Of 2,927 covered
prints in 2018–2022 and 2024–2026, 467 windows crossed a sample
boundary. Running both solvers on the same input changed two roots.
The RMS and worst changes over all covered roots were 0.0062 and
0.2384 µs. The [inversion check](26-probes/tithi.out) now gives
0.331 / 1.192 µs RMS / worst. No quoted almanac figure moved.

## 4. Reproduction

Build both versions separately with the same native compiler settings.
From each source root, in Bash, set `LIB` to a distinct shared-library
output path, `WALK` to the path of [continuation.cpp](26-probes/continuation.cpp)
and `CLOCK_STEPS` to [clock_steps.cpp](26-probes/clock_steps.cpp) from 3.6.0.

```bash
. tests/sources.sh
clang++ -std=c++17 -O2 -I. $MDC_SRCS -dynamiclib -o "$LIB"
clang++ -std=c++17 -O2 -I. "$WALK" "$LIB" -o "$LIB.walk"
"$LIB.walk"
clang++ -std=c++17 -O2 -I. "$CLOCK_STEPS" "$LIB" -o "$LIB.steps"
"$LIB.steps"
```

From the 3.6.0 root, use the two library paths and the verified accuracy
data directory. The snapshot check needs the local v3.5.0 tag.

```bash
python3 -I -B _analysis/26-probes/solar_changes.py "$OLD" "$NEW" "$DATA/eclipses/local"
python3 -I -B _analysis/26-probes/snapshot.py
```

The [accuracy recipes](../tools/accuracy/README.md) reproduce the
solar and tithi figures. The [size and timing methods](../docs/performance.md)
specify the flags, workload dates and sampling.

## 5. Cost

[Raw size and timing measurements](26-probes/performance.out) compare
the previous tag with 3.6.0. For the core, core plus astro and full
builds respectively, the native changes were +208, −2,596 and −1,964
bytes. The WebAssembly changes were +69, +746 and +1,187 bytes.

The harness uses 2,000 warm-up calls and the best of seven batches of
20,000 calls at each optimization level. The timed grid starts on
2025-12-31 with spacing 0.027321582 day. The solar case cycles over
the next 32 eclipses at Greenwich. Both release timing runs followed
the accuracy work and ran sequentially. The baseline ran during the
review. The longer tithi calculation uses fixed mean-grid seeds shared
by all queries for a given boundary.

| Call | 3.5.0 −O2 / −Os µs | 3.6.0 −O2 / −Os µs |
|---|---:|---:|
| Tithi | 7.302 / 9.190 | 8.056 / 10.172 |
| Previous Moon aspect | 71.601 / 97.874 | 73.395 / 99.000 |
| Next Moon aspect | 72.878 / 96.884 | 72.918 / 98.479 |
| Local solar eclipse | 131.899 / 157.349 | 133.233 / 157.409 |
