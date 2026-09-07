# Semidiameter verification against JPL Horizons (QUANTITIES='13', target angular diameter) —
# the 3.1.0 additions' authority run (_analysis/15 sections 3 and 7).
#
# Inputs, fetched per tests/horizons/README.md into $MDC_HZ_DIR:
#   angdiam_301.txt / angdiam_10.txt — geocentric, TIME_TYPE='TT', 2020-2030 daily.
# Our side: the SAME distances the shipping series produce at pinned TT, from ONE run of the
# existing horizons_eval binary (it emits both bodies' distances per JD); the semidiameter is
# then 2*asin(R/d) with this library's radii and its own km-per-au constant (kKmPerAu,
# src/math/utils.h) so the chain matches the shipped conversion exactly.
#
# Horizons' angular diameter embeds Horizons' own target radius, stated in the result header
# ("Target radii"). Measured 2026-09-07 those radii are IDENTICAL to ours (1737.4, 695 700 km);
# the script ASSERTS that equality rather than printing two indistinguishable rows — if Horizons
# ever revises a radius, the run fails loudly instead of misreporting the constant term as a
# distance error (or vice versa).
import math
import os
import re
import subprocess
import sys

HZ = os.environ.get("MDC_HZ_DIR", "/tmp/mdc_horizons")
SP = os.path.join(os.path.dirname(__file__), "horizons_eval")
KM_PER_AU = 1.4959787069098932e8   # src/math/utils.h kKmPerAu — the library's own constant
OUR_R = {"301": 1737.4, "10": 695700.0}
ARCSEC = 180.0 / math.pi * 3600.0
DIST_COL = {"301": 3, "10": 6}     # horizons_eval CSV: moon_dist_au / sun_dist_au


def parse(path):
    with open(path) as f:
        text = f.read()
    m = re.search(r"Target radii\s*:\s*([0-9.]+)", text)
    radius = float(m.group(1)) if m else None
    rows = []
    body = text.split("$$SOE")[1].split("$$EOE")[0]
    for line in body.strip().splitlines():
        parts = [p.strip() for p in line.split(",")]
        # CSV row: JD, then one or two flag columns (solar/lunar presence markers, possibly
        # populated), then the angular diameter. Take the LAST non-empty field — robust against
        # either flag being set — and the first as the JD.
        jd = float(parts[0])
        diam = float([p for p in parts if p][-1])
        rows.append((jd, diam))
    return radius, rows


def main():
    parsed = {body: parse(os.path.join(HZ, f"angdiam_{body}.txt")) for body in ("301", "10")}
    for body, (radius, _) in parsed.items():
        assert radius == OUR_R[body], (
            f"Horizons target radius for {body} is {radius}, library ships {OUR_R[body]} — "
            f"reconcile before trusting any residual below")
    jds_moon = [jd for jd, _ in parsed["301"][1]]
    jds_sun = [jd for jd, _ in parsed["10"][1]]
    assert jds_moon == jds_sun, "the two fetches cover different epoch grids"

    ev = subprocess.run([SP], input="\n".join(f"{jd:.9f}" for jd in jds_moon), text=True,
                        capture_output=True, check=True)
    lines = ev.stdout.strip().splitlines()[1:]
    assert len(lines) == len(jds_moon), (
        f"evaluator returned {len(lines)} rows for {len(jds_moon)} JDs — stale binary or "
        f"malformed input; a silent zip would misalign every epoch after the gap")

    status = 0
    for body in ("301", "10"):
        rows = parsed[body][1]
        col = DIST_COL[body]
        resid = []
        for (jd, hz_diam), line in zip(rows, lines):
            d_km = float(line.split(",")[col]) * KM_PER_AU
            resid.append(2.0 * math.asin(OUR_R[body] / d_km) * ARCSEC - hz_diam)
        n = len(resid)
        mean = sum(resid) / n
        rms = math.sqrt(sum(x * x for x in resid) / n)
        worst = max(resid, key=abs)
        name = "Moon" if body == "301" else "Sun"
        print(f"{name:4s} diam vs Horizons (radii identical both sides): "
              f"mean {mean:+.4f}\" RMS {rms:.4f}\" worst {worst:+.4f}\"  (n={n})")
    return status


if __name__ == "__main__":
    sys.exit(main())
