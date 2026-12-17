"""Independent TT anchors for the clock diagnostic, not inputs to the UT1 scores."""
import csv
import ctypes as C
import math
from pathlib import Path
import sys
import numpy as np
from measure import P, S, D

sys.path.insert(0, "tools/planets")
import de441

DAY = 86400
C_DAY = 299792.458 * DAY
J2000 = 2451545.0


def solve(root, ephemeris, rows, phase):
    lib = C.CDLL(str((root / "sofa.so").resolve()))
    vec = np.ctypeslib.ndpointer(np.float64, flags="C_CONTIGUOUS")
    lib.iauDtdb.argtypes, lib.iauDtdb.restype = [D]*6, D
    lib.iauEcm06.argtypes, lib.iauEcm06.restype = [D, D, vec], None
    lib.iauAb.argtypes, lib.iauAb.restype = [vec, vec, D, D, vec], None
    lib.iauNut06a.argtypes, lib.iauNut06a.restype = [D, D, C.POINTER(D), C.POINTER(D)], None
    target = np.array([(P if phase else S).index(r["event"])*math.pi/2 for r in rows])
    # Seed with the published minute treated numerically as TT. The TT root
    # itself is independent of the model and of the choice of seed.
    printed = np.array([round(float(r["ours"])-float(r["residual"]))-64 for r in rows])

    def norm(a):
        return np.linalg.norm(a, axis=1)

    def angle(tt):
        jd = J2000 + tt/DAY
        tdb = jd + np.array([lib.iauDtdb(t, 0, 0, 0, 0, 0) for t in jd])/DAY
        earth = ephemeris.earth(tdb)
        v = (ephemeris.velocity(de441.EMB, tdb)
             - ephemeris.velocity(de441.MOON, tdb)/(1+de441.EMRAT)) / C_DAY
        bm1 = np.sqrt(1-norm(v)**2)
        s = norm(ephemeris.position(de441.SUN, tdb)-earth)/de441.AU_KM
        ecm = np.empty((len(jd), 3, 3))
        for i, t in enumerate(jd):
            lib.iauEcm06(t, 0, ecm[i])

        def longitude(body):
            tx = tdb
            for _ in range(4):
                geo = ephemeris.position(body, tx)
                if body == de441.MOON:
                    geo += ephemeris.earth(tx)
                geo -= earth
                tx = tdb - norm(geo)/C_DAY
            p = np.ascontiguousarray(geo/norm(geo)[:, None])
            app = np.empty_like(p)
            for i in range(len(jd)):
                lib.iauAb(p[i], v[i], s[i], bm1[i], app[i])
            ecl = np.einsum("ijk,ik->ij", ecm, app)
            return np.arctan2(ecl[:, 1], ecl[:, 0])

        lam = longitude(de441.SUN)
        if phase:
            a = longitude(de441.MOON) - lam  # nutation cancels
        else:
            psi, eps = D(), D()
            for i, t in enumerate(jd):
                lib.iauNut06a(t, 0, C.byref(psi), C.byref(eps))
                lam[i] += psi.value
            a = lam
        return (a-target+math.pi) % (2*math.pi) - math.pi

    x = printed.astype(float)
    a = angle(x)
    slope = (angle(x+100)-a)/100
    assert (slope > 0).all()
    x -= a/slope
    x -= angle(x)/slope
    check = abs(angle(x)/slope)
    print("Maximum final root correction (s)", check.max())
    assert check.max() < 0.003
    for r, shift in zip(rows, x-printed, strict=True):
        # TT_MDC - TT_anchor and TT_anchor - printed_UT1, respectively.
        r["tt_diff"] = float(r["residual"]) + float(r["model"]) - shift
        r["effective"] = shift


def main(root, path):
    with (root/"events.csv").open() as f:
        rows = [r for r in csv.DictReader(f) if not r["site"]]
    eph = de441.De441(path)
    for names in [P, S]:
        subset = [r for r in rows if r["event"] in names]
        solve(root, eph, subset, names == P)
    with (root/"clock.csv").open("w") as out:
        w = csv.DictWriter(out, fieldnames=rows[0])
        w.writeheader()
        w.writerows(rows)


if __name__ == "__main__":
    main(Path(sys.argv[1]), sys.argv[2])
