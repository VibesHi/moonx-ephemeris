# Compare the full angular diameters of the Moon and Sun with JPL Horizons Q13
# (QUANTITIES='13').
#
# Inputs, fetched per tests/horizons/README.md into $MDC_HZ_DIR:
#   angdiam_301.txt / angdiam_10.txt — geocentric, TIME_TYPE='TT', 2020-2030 daily.
#
# A single run of horizons_eval returns both distances in au at each TT epoch. This script
# converts both to km with the library's lunar constant kKmPerAu. For the Sun, the library's
# SunSemidiameterAt in src/core.cpp uses kAstronomicalUnitKm (149597870.7 km per au).
#
# Before computing the full diameter as 2*asin(R/d), the script checks the first value on
# each Horizons "Target radii" line against OUR_R for that body. A radius mismatch could
# otherwise look like a distance error.
import math
import os
import re
import subprocess
import sys

HZ = os.environ.get("MDC_HZ_DIR", "/tmp/mdc_horizons")
SP = os.path.join(os.path.dirname(__file__), "horizons_eval")
KM_PER_AU = 1.4959787069098932e8   # kKmPerAu in src/math/utils.h — lunar distance conversion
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
