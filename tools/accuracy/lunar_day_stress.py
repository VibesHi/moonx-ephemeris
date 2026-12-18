#!/usr/bin/env python3
"""Lunar-day stress test: next moonrise, next lunar-day start and lunar-day number around every
rise, reset and the end of the 30 h search window, against independent DE441 roots.

136 one-year blocks (every 50th year from -2000, 2010-2028, -1999, 1 and 2999 at longitude 0, and
seven years at 77 E and 60 W in local time), 17 latitudes, the spherical rise convention.
Usage: lunar_day_stress.py DE441_SLICE OUT   (OUT holds the stress_roots library from build.sh)
Prints one Counter per block and the total: (query, 0/1 wrong) for 'rise', 'start' and 'reset',
and ('number', library minus reference day) for the day numbers.
"""
from bisect import bisect_right as idx
from collections import Counter, defaultdict
import ctypes as C
import math
import multiprocessing as mp
from pathlib import Path
import sys

D = 86400
LO, HI = -40 * 36525 * D, 10 * 36525 * D
LATS = [68, -68, 0] + [s * a for a in (35, 55, 60, 64, 66, 70, 78) for s in (1, -1)]
DE, OUT = (Path(p).resolve() for p in sys.argv[1:3])
lib = C.CDLL(str(OUT / "bin" / "stress_roots.so"))
_ptr = C.POINTER(C.c_double)
lib.lists.argtypes = [C.c_char_p, C.c_char_p, C.c_double, C.c_int, C.c_double, C.c_int, _ptr]
lib.lists.restype = None
for fn in [lib.mdcMoonNextRise, lib.mdcNextLunarDayStart]:
    fn.argtypes = [C.c_double] * 3 + [_ptr]
lib.mdcLunarDayNumber.argtypes = [C.c_double] * 3 + [C.POINTER(C.c_int)]


def jd(y, m=1, t=1):
    """Julian date of 0h on day t of month m of Gregorian year y."""
    a = (14 - m) // 12
    y += 4800 - a
    return t + (153 * (m + 12 * a - 3) + 2) // 5 + 365 * y + y // 4 - y // 100 + y // 400 - 32045.5


def engine(j):
    return (j - 2451545) * D + 64


def blocks():
    years = sorted(set(range(-2000, 3000, 50)) | set(range(2010, 2029)) | {-1999, 1, 2999})
    for y in years:
        a = max(jd(y), math.ceil((LO - 64) / D + 2451545.5) - .5)
        b = min(jd(y + 1), math.floor((HI - 64) / D + 2451545.5) - .5)
        yield (a, int(b - a), 0, 0)
    for y in [-1999, -1000, 1, 1000, 1900, 2025, 2999]:
        for lon, zone in [(77, 5.5), (-60, -3.5)]:
            yield (jd(y), int(jd(y + 1) - jd(y)), lon, zone)


def path(block):
    a, n, lon, zone = block
    return OUT / "stress" / f"d{int(a)}_{n}_{lon}_{zone}.roots"


def create(block):
    a, n, lon, zone = block
    lats = (C.c_double * len(LATS))(*LATS)
    lib.lists(bytes(DE), bytes(path(block)), engine(a) - zone * 3600, n, lon, len(LATS), lats)


def read(block):
    out = defaultdict(list)
    y = None
    with path(block).open() as f:
        for row in f:
            k, *v = row.split()
            if k == "site":
                y = int(float(v[0]))
            else:
                out[y, k, int(v[0]), v[1]].append(float(v[2]))
    for key, v in out.items():
        assert all(b - a > 43200 for a, b in zip(v, v[1:])), (key, v[:3])
    return out


def replay(block):
    a, n, lon, z = block
    start = engine(a) - z * 3600
    roots = read(block)
    resets = roots[None, 'W', 2, 'n']
    stats = Counter()
    for y in LATS:
        r = roots[y, 'S', 0, 'r']
        probes = [((j + .5) * D, True) for j in range(n)]
        probes.extend((u + offset, True) for seq in [r, resets] for u in seq if 0 <= u < n * D for offset in [-120, 120])
        probes.extend((u - 108000 + offset, False) for v, u in zip(r, r[1:]) if 0 <= u < n * D and u - v > 108120
                      for offset in [-120, 120])
        for t, checkcount in probes:
            args = t + start, math.radians(lon), math.radians(y)
            i = idx(r, t)
            j = idx(resets, t)
            u = r[i]
            w = resets[j]
            rise = C.c_double()
            boundary = C.c_double()
            assert not lib.mdcMoonNextRise(*args, C.byref(rise))
            assert not lib.mdcNextLunarDayStart(*args, C.byref(boundary))
            for key, ref, got in [('rise', u, rise.value), ('start', min(u, w), boundary.value)]:
                if ref > t + 108000:
                    correct = math.isnan(got)
                else:
                    correct = abs(got - start - ref) < 21600 and (got - start) // D == ref // D
                    if key == 'start':
                        correct &= (w < u) == (boundary.value != rise.value)
                stats[key, int(not correct)] += 1
                if key == 'start' and w <= t + 108000 < u:
                    stats['reset', int(not correct)] += 1
            if checkcount:
                number = C.c_int()
                assert not lib.mdcLunarDayNumber(*args, C.byref(number))
                stats['number', number.value - (1 + i - idx(r, resets[j - 1]))] += 1
    return stats


if __name__ == "__main__":
    (OUT / "stress").mkdir(exist_ok=True)
    jobs = list(blocks())
    with mp.Pool() as pool:
        pool.map(create, [b for b in jobs if not path(b).exists()], chunksize=1)
        total = Counter()
        for index, result in enumerate(pool.imap(replay, jobs)):
            total.update(result)
            print(index, result, flush=True)
    print(total)
