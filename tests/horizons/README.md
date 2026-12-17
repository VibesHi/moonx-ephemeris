# JPL Horizons comparison rig

The measurement behind [_analysis/11-jpl-horizons.md](../../_analysis/11-jpl-horizons.md) — audit
G40, acceptance criterion 2. Not part of `run_tests.sh`: it needs network access to
`ssd.jpl.nasa.gov` and takes minutes, so it is run deliberately, not on every build.

## Why it is shaped this way

**Horizons is queried at Terrestrial Time** (`TIME_TYPE='TT'`), and our side is evaluated at the
same TT. No ΔT model enters the residual. That separation is the whole point: ΔT is audit G57 and
is measured on its own ([_analysis/10](../../_analysis/10-delta-t.md)) — conflating the two is what
made note 10's first conclusion wrong.

**Two spans, not one.** CONTRIBUTING.md rule 3 forbids attributing a discrepancy without testing
outside the goldens' span, and this rig is where that rule bites hardest: before 3.2.0 the narrow
span alone reported a flattering 0.84″ for the Moon, while the wide span revealed the error was a
parabola reaching 14″ at 1700 (3.2.0's DE441 correction removed it: ≤ 1.3″ in every century). Never
quote a figure from the narrow run alone.

## Running it

```bash
# 1. Fetch. Needs unsandboxed network (ssd.jpl.nasa.gov is TLS-blocked in the sandbox).
mkdir -p "$MDC_HZ_DIR"
for body in 301 10; do                      # 301 = Moon, 10 = Sun
  curl -sS -o "$MDC_HZ_DIR/jd_$body.txt" \
   "https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND='$body'&EPHEM_TYPE=OBSERVER\
&CENTER='500@399'&START_TIME='2020-01-01'&STOP_TIME='2030-01-01'&STEP_SIZE='1%20d'\
&TIME_TYPE='TT'&QUANTITIES='31,20'&ANG_FORMAT=DEG&CSV_FORMAT=YES&EXTRA_PREC=YES&CAL_FORMAT=JD"
done
# wide_301.txt / wide_10.txt: same URL with START_TIME='1700-01-01' STOP_TIME='2300-01-01'
# STEP_SIZE='11 d' — 11 days aliases poorly with both the 27.32 d anomalistic and 29.53 d
# synodic months, so lunar phase coverage stays even.
# angdiam_301.txt / angdiam_10.txt (3.1.0 semidiameter verification, _analysis/15): same URL with
# QUANTITIES='13' (target angular diameter). The result header's "Target radii" line states the
# radius Horizons embeds — read it; horizons_angdiam_compare.py reports the residual both against
# our radii and against Horizons', which separates any constant term mechanically. (Measured
# 2026-09-07: the radii are identical on both sides — 1737.4 km, 695 700 km.)

# 2. Build the evaluator against the shipping series.
clang++ -std=c++17 -O2 -I. tests/horizons/horizons_eval.cpp \
    src/moon/lunar_series.cpp src/sun/solar_series.cpp \
    src/math/deltat.cpp src/math/nutation.cpp src/math/frames.cpp -o tests/horizons/horizons_eval

# 3. Compare.
MDC_HZ_DIR=... python3 tests/horizons/horizons_compare.py
MDC_HZ_DIR=... python3 tests/horizons/horizons_angdiam_compare.py   # the semidiameter run
```

`horizons_compare.py` expects `horizons_eval` beside itself (the build line above puts it there;
it is gitignored), or adjust `SP` in the script.

## Illumination and RA/Dec (added 2026-12-03)

`mdcPhaseInfo`'s illuminated fraction and `mdcMoonEquatorial`'s RA/Dec, against Horizons' own
`Illu%` and apparent RA/Dec, at the same Terrestrial Time:

```bash
# 1. Fetch (unsandboxed, as above): the Moon, QUANTITIES='2,10' (apparent RA/Dec, Illu%).
curl -sS -o "$MDC_HZ_DIR/q2_10_narrow.txt" \
 "https://ssd.jpl.nasa.gov/api/horizons.api?format=text&COMMAND='301'&EPHEM_TYPE=OBSERVER\
&CENTER='500@399'&START_TIME='2020-01-01'&STOP_TIME='2030-01-01'&STEP_SIZE='1%20d'\
&TIME_TYPE='TT'&QUANTITIES='2,10'&ANG_FORMAT=DEG&CSV_FORMAT=YES&EXTRA_PREC=YES&CAL_FORMAT=JD"
# q2_10_wide.txt: same URL with START_TIME='1700-01-01' STOP_TIME='2300-01-01' STEP_SIZE='11 d'.

# 2. Build against the shipping core.
bash -c '. tests/sources.sh; clang++ -std=c++17 -O2 -I. tests/horizons/horizons_illum_eq_eval.cpp \
    $MDC_CORE_SRCS -o "$TMPDIR/horizons_illum_eq_eval"'

# 3. Compare.
python3 -I tests/horizons/horizons_illum_eq_compare.py "$TMPDIR/horizons_illum_eq_eval" \
    "$MDC_HZ_DIR/q2_10_wide.txt" --by-century
```

Measured 2026-12-03 (the result header names DE441; `Illu%` is printed to 5 decimals):

| span | illumination, ours − JPL | RA·cos δ | δ |
|---|---|---|---|
| 2020–2030, 1 d (n = 3 654) | RMS 0.0017 pp, worst +0.0029 pp | RMS 1.37″, worst −4.66″ | RMS 4.31″, worst +9.77″ |
| 1700–2300, 11 d (n = 19 923) | RMS 0.0017 pp, worst −0.0031 pp, the same in every century | RMS 1.38″, worst −5.43″ | RMS 4.47″, worst +9.91″ |

The δ figure is mostly the mean-obliquity frame pairing ([docs/accuracy.md](../../docs/accuracy.md)
§5.2), not position error.

## What the residuals do and do not contain

| | contains | does NOT contain |
|---|---|---|
| Moon | series error **+ the light-time term we omit** (G11) | ΔT, topocentric parallax |
| Sun | series error, full apparent chain incl. the 499 s retardation | ΔT, solar parallax |

Both sides are **geocentric** in the runs above. Topocentric outputs (G17/G18/G56) were measured
on 2026-09-03 with `horizons_topo_eval.cpp`: `CENTER='coord@399'`, `QUANTITIES='4'`,
`APPARENT='AIRLESS'`, three sites over 2026 at 6 h steps, altitude RMS 0.45′–1.45′
([_analysis/11](../../_analysis/11-jpl-horizons.md) §9). Its comparison script was not committed.
