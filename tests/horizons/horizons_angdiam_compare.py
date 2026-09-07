# Semidiameter verification against JPL Horizons (QUANTITIES='13', target angular diameter) —
# the 3.1.0 additions' authority run (_analysis/15 section 3).
#
# Inputs, fetched per tests/horizons/README.md into $MDC_HZ_DIR:
#   angdiam_301.txt / angdiam_10.txt — geocentric, TIME_TYPE='TT', 2020-2030 daily
# Our side: the SAME distances the shipping series produce at pinned TT, obtained from the
# existing horizons_eval binary (moon_dist_au / sun_dist_au columns); the semidiameter is then
# asin(R/d) with THIS library's radii (1737.4 km; 695 700 km IAU 2015 B3 nominal).
#
# Horizons' angular diameter embeds Horizons' own target radius, which its result header states
# ("Target radii"). The script parses that radius and reports the residual twice: against our
# radii (the shipped quantity) and against Horizons' radius on our distance — the difference
# between the two rows IS the radius-constant term, mechanically separated from any distance error.
import math
import os
import re
import subprocess
import sys

HZ = os.environ.get("MDC_HZ_DIR", "/tmp/mdc_horizons")
SP = os.path.join(os.path.dirname(__file__), "horizons_eval")
AU_KM = 149597870.7
OUR_R = {"301": 1737.4, "10": 695700.0}
ARCSEC = 180.0 / math.pi * 3600.0


def parse(path):
    text = open(path).read()
    m = re.search(r"Target radii\s*:\s*([0-9.]+)", text)
    radius = float(m.group(1)) if m else None
    rows = []
    body = text.split("$$SOE")[1].split("$$EOE")[0]
    for line in body.strip().splitlines():
        parts = [p.strip() for p in line.split(",")]
        # CSV_FORMAT=YES, CAL_FORMAT=JD: JD, flags, ang-diam(arcsec)
        jd = float(parts[0])
        diam = float([p for p in parts[2:] if p][0])
        rows.append((jd, diam))
    return radius, rows


def main():
    jds = None
    ours = {}
    for body in ("301", "10"):
        radius, rows = parse(os.path.join(HZ, f"angdiam_{body}.txt"))
        if jds is None:
            jds = [jd for jd, _ in rows]
        ev = subprocess.run([SP], input="\n".join(f"{jd:.9f}" for jd, _ in rows), text=True,
                            capture_output=True, check=True)
        lines = ev.stdout.strip().splitlines()[1:]
        col = 3 if body == "301" else 6   # moon_dist_au / sun_dist_au
        dist_au = [float(line.split(",")[col]) for line in lines]
        stats = {}
        for label, r_km in (("our radius", OUR_R[body]), (f"horizons radius {radius}", radius)):
            if r_km is None:
                continue
            resid = []
            for (jd, hz_diam), d_au in zip(rows, dist_au):
                our_diam = 2.0 * math.asin(r_km / (d_au * AU_KM)) * ARCSEC
                resid.append(our_diam - hz_diam)
            n = len(resid)
            mean = sum(resid) / n
            rms = math.sqrt(sum(x * x for x in resid) / n)
            worst = max(resid, key=abs)
            stats[label] = (mean, rms, worst, n)
        name = "Moon" if body == "301" else "Sun"
        for label, (mean, rms, worst, n) in stats.items():
            print(f"{name:4s} diam vs Horizons ({label}): mean {mean:+.4f}\" RMS {rms:.4f}\" "
                  f"worst {worst:+.4f}\"  (n={n})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
