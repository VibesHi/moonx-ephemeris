#!/usr/bin/env python3
"""Compare Sun and Moon positions with JPL Horizons at matched Terrestrial Time (TT).

Horizons is queried with TIME_TYPE='TT'. The library evaluates both bodies at the
same TT, so differences between DeltaT models do not enter the residuals.
Directions refer to the true ecliptic and equinox of date.

The main USNO phase table (kUsnoPhases) covers 1997 and 2020-2030. The Horizons
comparison uses two spans to check for trends beyond those years, as CONTRIBUTING.md asks
before a discrepancy is attributed:
  narrow  2020-2030, daily
  wide    1700-2300, every 11 days

The 11-day step samples different parts of both the 27.32-day sidereal month and
the 29.53-day synodic month.
"""
import os
import subprocess

AU_KM = 149597870.7
SP = os.path.dirname(os.path.abspath(__file__))
HZ = os.environ.get("MDC_HZ_DIR", os.path.join(SP, "hz"))


def read_horizons(path):
    """JD(TT) -> (apparent ecliptic lon deg, lat deg, range au), of date."""
    rows, inblock = {}, False
    for line in open(path):
        if line.startswith("$$SOE"):
            inblock = True
            continue
        if line.startswith("$$EOE"):
            break
        if not inblock:
            continue
        f = [c.strip() for c in line.split(",")]
        if len(f) < 7 or not f[0]:
            continue
        rows[round(float(f[0]), 6)] = (float(f[3]), float(f[4]), float(f[5]))
    return rows


def wrap_arcsec(d):
    while d > 180.0:
        d -= 360.0
    while d < -180.0:
        d += 360.0
    return d * 3600.0


def stats(name, vals, unit):
    n = len(vals)
    mean = sum(v for v, _ in vals) / n
    rms = (sum(v * v for v, _ in vals) / n) ** 0.5
    worst, at = max(vals, key=lambda p: abs(p[0]))
    yr = 2000 + (at - 2451545.0) / 365.25
    return (f"{name:<24} mean {mean:+9.4f}  RMS {rms:8.4f}  "
            f"max {worst:+10.4f} {unit:<6} @ year {yr:7.1f}")


def evaluate(jds):
    """Map each JD(TT) to the longitude, latitude and range columns for the Moon, Sun
    and shifted Moon.
    """
    proc = subprocess.run([os.path.join(SP, "horizons_eval")],
                          input="\n".join(f"{j:.9f}" for j in jds),
                          capture_output=True, text=True, check=True)
    out = {}
    for line in proc.stdout.splitlines()[1:]:
        f = line.split(",")
        out[round(float(f[0]), 6)] = tuple(float(x) for x in f[1:])
    return out


def residuals(moon, sun, ours):
    """-> dict of label -> list of (residual, jd)."""
    r = {k: [] for k in ("mlon", "mlat", "mdist", "slon", "slat", "sdist")}
    # The fitted lunar direction at the requested TT already includes light time and aberration.
    # Ignore the last three columns, which sample the same model one light time earlier.
    for jd, (mlon, mlat, mdist, slon, slat, sdist, *_) in ours.items():
        if jd not in moon or jd not in sun:
            continue
        hm, hs = moon[jd], sun[jd]
        r["mlon"].append((wrap_arcsec(mlon - hm[0]), jd))
        r["mlat"].append((wrap_arcsec(mlat - hm[1]), jd))
        r["mdist"].append(((mdist - hm[2]) * AU_KM, jd))
        r["slon"].append((wrap_arcsec(slon - hs[0]), jd))
        r["slat"].append((wrap_arcsec(slat - hs[1]), jd))
        r["sdist"].append(((sdist - hs[2]) * AU_KM, jd))
    return r


def report(title, moon_path, sun_path):
    moon, sun = read_horizons(moon_path), read_horizons(sun_path)
    jds = sorted(set(moon) & set(sun))
    ours = evaluate(jds)
    r = residuals(moon, sun, ours)
    yrs = [2000 + (j - 2451545.0) / 365.25 for j in jds]
    print(f"\n=== {title} ===")
    print(f"{len(jds)} epochs, years {yrs[0]:.1f} .. {yrs[-1]:.1f} (TT)")
    print("\n  Moon  (ours: apparent direction with light time and aberration, "
          "geometric range at reception)")
    for key, label, unit in (("mlon", "ecliptic longitude", "arcsec"),
                             ("mlat", "ecliptic latitude", "arcsec"),
                             ("mdist", "geocentric distance", "km")):
        print("   " + stats(label, r[key], unit))
    print("\n  Sun   (ours: apparent direction with light time and aberration, retarded range)")
    for key, label, unit in (("slon", "ecliptic longitude", "arcsec"),
                             ("slat", "ecliptic latitude", "arcsec"),
                             ("sdist", "geocentric distance", "km")):
        print("   " + stats(label, r[key], unit))
    return r, jds


def by_century(r, jds):
    print("\n  RMS residuals by century:")
    print(f"    {'century':<10}{'n':>6}{'moon lon':>12}{'moon lat':>11}{'moon dist':>12}"
          f"{'sun lon':>11}{'sun dist':>11}")
    buckets = {}
    for key in r:
        for val, jd in r[key]:
            c = int((2000 + (jd - 2451545.0) / 365.25) // 100 * 100)
            buckets.setdefault(c, {}).setdefault(key, []).append(val)
    for c in sorted(buckets):
        b = buckets[c]
        def rms(k):
            v = b.get(k, [])
            return (sum(x * x for x in v) / len(v)) ** 0.5 if v else float("nan")
        print(f"    {c:<10}{len(b.get('mlon', [])):>6}{rms('mlon'):>11.3f}\""
              f"{rms('mlat'):>10.3f}\"{rms('mdist'):>10.1f}km"
              f"{rms('slon'):>10.3f}\"{rms('sdist'):>9.1f}km")


if __name__ == "__main__":
    report("NARROW: 2020-2030 daily",
           os.path.join(HZ, "jd_301.txt"), os.path.join(HZ, "jd_10.txt"))
    rw, jw = report("WIDE: 1700-2300, every 11 days",
                    os.path.join(HZ, "wide_301.txt"), os.path.join(HZ, "wide_10.txt"))
    by_century(rw, jw)
