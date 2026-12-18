"""Reader for JPL's DE441 binary ephemeris (Linux byte order), as JPL distributes it at
https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/ — header.441 (text) describes the layout:
KSIZE 2036 (so 8 144-byte records), NCOEFF 1018, 32-day records, coefficient pointers in GROUP 1050,
constants in GROUP 1040/1041. Positions are Chebyshev series per record and sub-interval, in km,
ICRF, TDB; planets and the Earth-Moon barycentre about the solar-system barycentre, the Moon about
the Earth.

The optional check() compares position and velocity components of a target relative to its centre
with JPL's testpo.441. It skips epochs outside the loaded records, nutations and librations.

A data file may be the whole ephemeris or any run of whole records cut from it (a range download);
each record carries its own start and end JD, so the reader needs no offset.
"""
import numpy as np

NCOEFF = 1018
# GROUP 1050 of header.441: per block, (first coefficient, 1-based; coefficients per component;
# sub-intervals). Blocks: Mercury, Venus, EMB, Mars, Jupiter, Saturn, Uranus, Neptune, Pluto, Moon
# (geocentric), Sun.
LAYOUT = [(3, 14, 4), (171, 10, 2), (231, 13, 2), (309, 11, 1), (342, 8, 1), (366, 7, 1), (387, 6, 1),
          (405, 6, 1), (423, 6, 1), (441, 13, 8), (753, 11, 2)]
AU_KM = 149597870.7        # GROUP 1041, AU
EMRAT = 81.3005682214972154  # GROUP 1041, EMRAT (Earth / Moon mass)
MERCURY, VENUS, EMB, MARS, JUPITER, SATURN, URANUS, NEPTUNE, PLUTO, MOON, SUN = range(11)


class De441:
    def __init__(self, path):
        raw = np.fromfile(path, dtype='<f8')
        if raw.size % NCOEFF:
            raise ValueError('%s: not a whole number of %d-coefficient records' % (path, NCOEFF))
        rec = raw.reshape(-1, NCOEFF)
        # Header records (if present) are not data: a data record spans exactly 32 days.
        rec = rec[np.abs(rec[:, 1] - rec[:, 0] - 32.0) < 1e-9]
        if not len(rec) or np.any(np.diff(rec[:, 0]) != 32.0):
            raise ValueError('%s: data records are not one contiguous 32-day run' % path)
        self.rec, self.jd0, self.jd1 = rec, rec[0, 0], rec[-1, 1]

    def _block(self, block, jd, derivative=False):
        jd = np.atleast_1d(np.asarray(jd, dtype=float))
        if np.any(jd < self.jd0) or np.any(jd > self.jd1):
            raise ValueError('epoch outside the records read (JD %.1f .. %.1f)' % (self.jd0, self.jd1))
        i = np.minimum(((jd - self.jd0) // 32).astype(int), len(self.rec) - 1)
        first, n, nsub = LAYOUT[block]
        span = 32.0 / nsub
        u = jd - self.rec[i, 0]
        k = np.minimum((u // span).astype(int), nsub - 1)
        x = 2.0 * (u - k * span) / span - 1.0
        start = first - 1 + k * 3 * n
        idx = start[:, None, None] + np.arange(3)[None, :, None] * n + np.arange(n)[None, None, :]
        c = self.rec[i[:, None, None], idx]                       # (epochs, 3, n)
        t = np.empty((len(jd), n))
        t[:, 0], t[:, 1] = 1.0, x
        for m in range(2, n):
            t[:, m] = 2.0 * x * t[:, m - 1] - t[:, m - 2]
        if not derivative:
            return np.einsum('ecn,en->ec', c, t)
        d = np.zeros((len(jd), n))
        d[:, 1] = 1.0
        for m in range(2, n):
            d[:, m] = 2.0 * t[:, m - 1] + 2.0 * x * d[:, m - 1] - d[:, m - 2]
        return np.einsum('ecn,en->ec', c, d) * (2.0 / span)      # km per day

    def position(self, block, jd):
        """Block's position, km: barycentric for planets, EMB and Sun; geocentric for the Moon."""
        return self._block(block, jd)

    def velocity(self, block, jd):
        return self._block(block, jd, derivative=True)

    def earth(self, jd):
        """The Earth's barycentric position, km: EMB minus the Moon's share."""
        return self.position(EMB, jd) - self.position(MOON, jd) / (1.0 + EMRAT)


def check(eph, testpo_path):
    """Compare one component per testpo.441 row within the loaded date range.
    Use only seven-field rows starting with 441 where both target and centre codes are at most 13.

    Return (count, worst), the number of rows compared and the largest absolute difference.
    This single maximum mixes position differences in au and velocity differences in au/day.
    """
    def state(target, jd):
        if target == 12:
            return np.zeros(6)
        if target == 3:
            p, v = eph.earth(jd), eph.velocity(EMB, jd) - eph.velocity(MOON, jd) / (1.0 + EMRAT)
        elif target == 10:
            p = eph.earth(jd) + eph.position(MOON, jd)
            v = eph.velocity(EMB, jd) - eph.velocity(MOON, jd) / (1.0 + EMRAT) + eph.velocity(MOON, jd)
        else:
            block = {1: 0, 2: 1, 4: 3, 5: 4, 6: 5, 7: 6, 8: 7, 9: 8, 11: 10, 13: 2}[target]
            p, v = eph.position(block, jd), eph.velocity(block, jd)
        return np.concatenate([p[0], v[0]]) / AU_KM
    n, worst = 0, 0.0
    for line in open(testpo_path):
        f = line.split()
        if len(f) != 7 or f[0] != '441':
            continue
        jd, t, c, x, value = float(f[2]), int(f[3]), int(f[4]), int(f[5]), float(f[6])
        if not (eph.jd0 <= jd <= eph.jd1) or t > 13 or c > 13:
            continue                         # nutations and librations are not read here
        got = state(t, jd)[x - 1] - state(c, jd)[x - 1]
        worst = max(worst, abs(got - value))
        n += 1
    return n, worst
