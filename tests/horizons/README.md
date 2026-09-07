# JPL Horizons comparison rig

The measurement behind [_analysis/11-jpl-horizons.md](../../_analysis/11-jpl-horizons.md) — audit
G40, acceptance criterion 2. Not part of `run_tests.sh`: it needs network access to
`ssd.jpl.nasa.gov` and takes minutes, so it is run deliberately, not on every build.

## Why it is shaped this way

**Horizons is queried at Terrestrial Time** (`TIME_TYPE='TT'`), and our side is evaluated at the
same TT. No ΔT model enters the residual. That separation is the whole point: ΔT is audit G57 and
is measured on its own ([_analysis/10](../../_analysis/10-delta-t.md)) — conflating the two is what
made note 10's first conclusion wrong.

**Two spans, not one.** conventions.md rule 3 forbids attributing a discrepancy without testing
outside the goldens' span, and this rig is where that rule bites hardest: the narrow span alone
reports a flattering 0.84″ for the Moon, while the wide span reveals the error is a parabola
reaching 14″ at 1700. Never quote a figure from the narrow run alone.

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
    src/math/deltat.cpp src/math/nutation.cpp src/math/frames.cpp -o /tmp/horizons_eval

# 3. Compare.
MDC_HZ_DIR=... python3 tests/horizons/horizons_compare.py
MDC_HZ_DIR=... python3 tests/horizons/horizons_angdiam_compare.py   # the semidiameter run
```

`horizons_compare.py` expects `horizons_eval` beside itself, or adjust `SP` in the script.

## What the residuals do and do not contain

| | contains | does NOT contain |
|---|---|---|
| Moon | series error **+ the light-time term we omit** (G11) | ΔT, topocentric parallax |
| Sun | series error, full apparent chain incl. the 499 s retardation | ΔT, solar parallax |

Both sides are **geocentric**. Nothing here bounds topocentric outputs (G17/G18/G56) — those are
still bounded only against the retained oracle.
