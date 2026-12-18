#!/usr/bin/env python3
"""Generate planet_data.cpp from JPL DE441 and chiron_data.cpp from JPL Horizons.
See tools/planets/README.md for the downloads and regeneration commands. Requires NumPy.

Fit Chebyshev series to barycentric ICRF positions in au on fixed-length segments. The DE441
series cover Mercury through Pluto, using the Earth-Moon barycentre for Earth. For the four inner
bodies, subtract JPL's approximate Keplerian position (kepler.py) from the DE441 position and fit
the residual. Round coefficients to a per-body quantum and pack them at a fixed width per order.
Each segment for a given body then occupies the same number of bits for direct access by index.

Split the base geocentric direction budget of EPS_ARCSEC arcseconds equally between the body
and Earth. ARCSEC converts arcseconds to radians. The position tolerances in au are
  DE441   0.5 * EPS_ARCSEC * ARCSEC * DMIN_AU[body] * TIMING_SCALE[body]
  Chiron  0.5 * EPS_ARCSEC * ARCSEC * CHIRON_DMIN_AU * CHIRON_SCALE

After rounding the coefficients, `emit` checks each segment against DE441 between fit nodes.
`chiron` checks the rounded fit at the daily Horizons samples. Both commands stop if any
position error exceeds the tolerance.

usage (repo root):
  python3 -I tools/planets/gen_planets.py study DE441_FILE                   # segment/degree candidates
  python3 -I tools/planets/gen_planets.py emit  DE441_FILE OUT.cpp [JD0 JD1]  # write the data TU
  python3 -I tools/planets/gen_planets.py golden DE441_FILE OUT.h JD0 JD1    # raw DE441 test positions
  python3 -I tools/planets/gen_planets.py chiron-study HZ_DIR                # Chiron candidates
  python3 -I tools/planets/gen_planets.py chiron HZ_DIR OUT.cpp              # Chiron's data TU
DE441_FILE: whole 32-day records of linux_m13000p17000.441 (a range download is fine).
HZ_DIR: JPL Horizons' daily vectors of 2060 Chiron, vec_1.txt .. vec_5.txt.
Run tools/planets/fetch_horizons_chiron.sh as shown in the guide's Chiron section.
"""
import hashlib, math, os, sys
import numpy as np
from numpy.polynomial import chebyshev as cheb

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import de441
import kepler

EPS_ARCSEC = 1.0
ARCSEC = math.pi / 648000.0
NAMES = ['Mercury', 'Venus', 'EarthMoonBarycentre', 'Mars', 'Jupiter', 'Saturn', 'Uranus', 'Neptune', 'Pluto']
# Each body's minimum geocentric distance in au, rounded: a position error matters most when the
# body is closest. Earth's entry is the smallest of the others (Venus near inferior conjunction),
# because an error in Earth's position shifts the direction of the nearest body most.
DMIN_AU = [0.55, 0.26, 0.26, 0.37, 3.9, 7.9, 17.2, 28.7, 28.5]
# PLAN gives each body's segment length (days) and Chebyshev degree. Both control truncation
# error. A smaller TIMING_SCALE tightens the tolerance and reduces the rounding step.
# For each length, `study` looks for the lowest degree that meets the tolerance after rounding.
# It reports the qualifying pair with the fewest packed bytes per day.
PLAN = {0: (128, 16), 1: (320, 14), 2: (320, 10), 3: (640, 14), 4: (2560, 12), 5: (2560, 9), 6: (5120, 9),
        7: (5120, 6), 8: (5120, 6)}
CHUNK = 4000  # segments evaluated at once (memory)


# A station occurs when the longitude rate changes sign, so a small rate error can shift its
# time. When a planet moves slowly, a small longitude error can shift the time of a shadow
# boundary or a zodiac sign change. These factors tighten the tolerance for Jupiter through Pluto.
#
# In eleven windows, tests/planets_tests.cpp limits station and shadow timing differences to
# 60 s against the same solver on raw DE441. The ingress test checks sign changes in angular
# units (time difference times longitude rate). See docs/accuracy.md for full-interval timing
# results against an independent reference.
TIMING_SCALE = [1.0, 1.0, 1.0, 1.0, 0.25, 0.2, 0.1, 0.1, 0.1]


def tolerance(body):
    return 0.5 * EPS_ARCSEC * ARCSEC * DMIN_AU[body] * TIMING_SCALE[body]


def positions(eph, body, jd):
    p = eph.position(body, jd) / de441.AU_KM
    return p - kepler.position_icrf(body, jd) if body in kepler.TABLE_2A else p


def fit_body(eph, body, jd0, nseg, length, degree, tol):
    """-> (integer coefficients (nseg, 3, degree+1), quantum, worst error after rounding, au)."""
    nodes = np.cos(np.pi * (np.arange(2 * (degree + 1)) + 0.5) / (2 * (degree + 1)))  # Chebyshev-Gauss
    vfit = cheb.chebvander(nodes, degree)
    pinv = np.linalg.pinv(vfit)
    check = np.linspace(-1.0, 1.0, 4 * (degree + 1) + 1)[1:-1] + 0.5 / (4 * (degree + 1))  # between nodes
    check = check[np.abs(check) < 1.0]
    vchk = cheb.chebvander(check, degree)
    quantum = 0.25 * tol / (degree + 1)  # rounding adds at most 0.125 tol per coordinate
    ints = np.empty((nseg, 3, degree + 1), dtype=np.int64)
    worst = 0.0
    for s0 in range(0, nseg, CHUNK):
        s = np.arange(s0, min(nseg, s0 + CHUNK))
        mid = jd0 + (s + 0.5) * length
        jd = (mid[:, None] + 0.5 * length * nodes[None, :]).ravel()
        val = positions(eph, body, jd).reshape(len(s), len(nodes), 3)
        coef = np.einsum('kn,snc->sck', pinv, val)
        q = np.round(coef / quantum).astype(np.int64)
        ints[s] = q
        jdc = (mid[:, None] + 0.5 * length * check[None, :]).ravel()
        truth = positions(eph, body, jdc).reshape(len(s), len(check), 3)
        approx = np.einsum('tk,sck->stc', vchk, q * quantum)
        worst = max(worst, float(np.linalg.norm(approx - truth, axis=2).max()))
    return ints, quantum, worst


def widths(ints):
    """Bits per Chebyshev order (sign included), shared by the three components and all segments."""
    return [int(math.ceil(math.log2(np.abs(ints[:, :, k]).max() + 1))) + 1 for k in range(ints.shape[2])]


def pack(ints, w):
    """Little-endian bit stream of 64-bit words: segment, then x, y, z, then order 0..N."""
    stride = 3 * sum(w)
    nseg = ints.shape[0]
    total = nseg * stride
    words = np.zeros((total + 63) // 64 + 1, dtype=np.uint64)
    bit = 0
    flat = ints.reshape(nseg, -1)
    order_w = np.tile(np.array(w), 3)
    for col in range(flat.shape[1]):
        width = int(order_w[col])
        vals = (flat[:, col] & ((1 << width) - 1)).astype(np.uint64)
        offs = np.arange(nseg, dtype=np.uint64) * np.uint64(stride) + np.uint64(bit)
        word, shift = offs >> np.uint64(6), offs & np.uint64(63)
        np.bitwise_or.at(words, word, vals << shift)
        spill = (shift + np.uint64(width)) > np.uint64(64)
        np.bitwise_or.at(words, word[spill] + np.uint64(1), vals[spill] >> (np.uint64(64) - shift[spill]))
        bit += width
    return words, stride


def study(path):
    eph = de441.De441(path)
    jd0, span = eph.jd0, eph.jd1 - eph.jd0
    for body in range(9):
        tol = tolerance(body)
        best = None
        for length in [8, 16, 32, 64, 128, 160, 320, 640, 1280, 2560, 5120]:
            nseg = int(span // length)
            if nseg < 4:
                continue
            for degree in range(4, 17):
                ints, quantum, worst = fit_body(eph, body, jd0, nseg, length, degree, tol)
                if worst > tol:
                    continue
                bytes_per_day = 3 * sum(widths(ints)) / 8.0 / length
                if best is None or bytes_per_day < best[0]:
                    best = (bytes_per_day, length, degree, worst)
                break  # the lowest degree that meets the tolerance at this length
        if best is None:
            print('%-20s nothing met %.2e au' % (NAMES[body], tol))
            continue
        bpd, length, degree, worst = best
        print('%-20s segment %5d d, degree %2d: %8.1f KB per 5 000 years, worst %.2e au (tol %.2e)'
              % (NAMES[body], length, degree, bpd * 5000 * 365.25 / 1024, worst, tol))


def emit(path, out, jd0=None, jd1=None):
    eph = de441.De441(path)
    jd0 = eph.jd0 if jd0 is None else jd0
    jd1 = eph.jd1 if jd1 is None else jd1
    digest = hashlib.sha256(open(path, 'rb').read()).hexdigest()
    lines, table, report = [], [], []
    total = 0
    for body in range(9):
        length, degree = PLAN[body]
        nseg = int(math.ceil((jd1 - jd0) / length))
        if jd0 + nseg * length > eph.jd1:
            raise SystemExit('%s: the records end before the last segment' % NAMES[body])
        tol = tolerance(body)
        if degree > 16:
            raise SystemExit('%s: degree %d exceeds kMaxDegree (planet_data.h)' % (NAMES[body], degree))
        ints, quantum, worst = fit_body(eph, body, jd0, nseg, length, degree, tol)
        if worst > tol:
            raise SystemExit('%s: worst %.3e au exceeds the tolerance %.3e au' % (NAMES[body], worst, tol))
        w = widths(ints)
        words, stride = pack(ints, w)
        total += words.nbytes
        name = NAMES[body]
        report.append('//   %-20s segment %4d d, degree %2d, %6d segments, quantum %.3e au, %8d bytes, worst %.3e au'
                      ' (%.3f" at %.2f au; tolerance %.3e au)'
                      % (name, length, degree, nseg, quantum, words.nbytes, worst, worst / ARCSEC / DMIN_AU[body],
                         DMIN_AU[body], tol))
        lines.append('constexpr std::array<unsigned char, %d> k%sWidths = {{%s}};'
                     % (len(w), name, ', '.join(str(x) for x in w)))
        lines.append('constexpr std::array<std::uint64_t, %d> k%sWords = {{' % (len(words), name))
        for i in range(0, len(words), 6):
            lines.append('    ' + ', '.join('0x%016xu' % int(x) for x in words[i:i + 6]) + ',')
        lines.append('}};')
        table.append('    Series(%.1f, %d.0, %d, %d, %.17e, %d, k%sWidths.data(), k%sWords.data(), %s),'
                     % (jd0, length, nseg, degree, quantum, stride, name, name,
                        'true' if body in kepler.TABLE_2A else 'false'))
    with open(out, 'w') as f:
        f.write('// GENERATED by tools/planets/gen_planets.py from JPL DE441 — do not edit.\n'
                '// Source: %s (SHA-256 %s), whole 32-day records JD %.1f .. %.1f of\n'
                '// https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/linux_m13000p17000.441\n'
                '// Coverage: TDB JD %.1f .. %.1f. Budget: %.2f" geocentric, half to the body, half to the Earth.\n'
                '// Total %d bytes of packed coefficients.\n%s\n'
                '#include "planet_data.h"\n\n#include <array>\n#include <cstdint>\n\nnamespace mdc::planets\n{\n\nnamespace\n{\n\n'
                '// clang-format off\n%s\n// clang-format on\n\n} // namespace\n\n'
                'extern const std::array<Series, kDe441SeriesCount> kSeries = {{\n%s\n}};\n\n} // namespace mdc::planets\n'
                % (os.path.basename(path), digest, eph.jd0, eph.jd1, jd0, jd1, EPS_ARCSEC, total, '\n'.join(report),
                   '\n'.join(lines), '\n'.join(table)))
    print('\n'.join(report))
    print('wrote %s: %d bytes of coefficients' % (out, total))


def golden(path, out, jd0, jd1, per_body=250, modern=50):
    """Raw DE441 barycentric ICRF positions (au) at seeded random epochs, for the C++ tests: per body
    `per_body` over [jd0, jd1) and `modern` over 2000-2030 (where it lies inside)."""
    eph = de441.De441(path)
    digest = hashlib.sha256(open(path, 'rb').read()).hexdigest()
    rng = np.random.default_rng(20261020)
    rows = []
    for body in range(9):
        jd = rng.uniform(jd0, jd1, per_body)
        lo, hi = max(jd0, 2451544.5), min(jd1, 2462502.5)
        if hi > lo:
            jd = np.concatenate([jd, rng.uniform(lo, hi, modern)])
        p = eph.position(body, jd) / de441.AU_KM
        rows += ['    {%d, %.9f, %.17e, %.17e, %.17e},' % (body, j, *v) for j, v in zip(jd, p)]
    # Derive the JD of data record 0 from the 32-day record range in README.md.
    record0 = 979984.5 - 125225 * 32
    first = int((eph.jd0 - record0) / 32)
    last = int((eph.jd1 - record0) / 32) - 1
    extra = ' + %d in [%s, %s)' % (modern, lo, hi) if hi > lo and modern else ''
    with open(out, 'w') as f:
        f.write('// GENERATED by tools/planets/gen_planets.py golden with fixed random seed 20261020. Do not edit.\n'
                '// JPL DE441 linux_m13000p17000.441, data records %d..%d (TDB JD %s..%s).\n'
                '// Mercury to Pluto (Earth-Moon barycentre for Earth) in planet_data.h order, barycentric ICRF (au).\n'
                '// Per body, %d uniform TDB JDs in [%s, %s)%s.\n'
                '// Input SHA-256 %s\n'
                '#pragma once\n\nnamespace de441_planets\n{\nstruct Row { int series; double jdTdb, x, y, z; };\n'
                '// clang-format off\nconstexpr Row kRows[] = {\n%s\n};\n// clang-format on\n} // namespace de441_planets\n'
                % (first, last, eph.jd0, eph.jd1, per_body, jd0, jd1, extra, digest, '\n'.join(rows)))
    print('wrote %s (%d rows)' % (out, len(rows)))


# 2060 Chiron is not in DE441. The Horizons solution used here spans 1600-01-01 to 2500-01-01 TDB.
# Fit its daily barycentric ICRF positions using 7.4 au, about Chiron's least distance from Earth,
# as the budget distance and 0.01 as the timing factor. The segment lengths in `chiron-study`
# divide the span exactly so the last segment ends at the final sample.
CHIRON_DMIN_AU = 7.4
CHIRON_SCALE = 0.01
CHIRON_PLAN = (1501, 13)
CHIRON_SEGMENTS = [1387, 1501, 4161, 4503, 5767]


def chiron_tolerance():
    return 0.5 * EPS_ARCSEC * ARCSEC * CHIRON_DMIN_AU * CHIRON_SCALE


def read_chiron(hz_dir):
    """-> (JD TDB, positions au (n, 3), [(file, SHA-256)], solution id) from vec_1..5.txt. The five
    chunks are separate downloads: if JPL re-solved the orbit between them they would mix two
    integrations, so all five must carry the same solution id and date."""
    rows, sums, solutions = {}, [], set()
    for k in range(1, 6):
        name = 'vec_%d.txt' % k
        raw = open(os.path.join(hz_dir, name), 'rb').read()
        sums.append((name, hashlib.sha256(raw).hexdigest()))
        text = raw.decode('ascii')
        ref = date = None
        for line in text.splitlines():
            if 'soln ref.=' in line:
                ref = line.split('soln ref.=')[1].split(',')[0].strip()
            if 'Soln.date:' in line:
                date = line.split('Soln.date:')[1].split()[0]
        solutions.add((ref, date))
        for line in text.split('$$SOE')[1].split('$$EOE')[0].strip().splitlines():
            f = [x.strip() for x in line.split(',')]
            rows[float(f[0])] = (float(f[2]), float(f[3]), float(f[4]))  # chunk joins repeat a day
    jd = np.array(sorted(rows))
    if np.any(np.diff(jd) != 1.0):
        raise SystemExit('Chiron vectors are not one daily run')
    if len(solutions) != 1 or None in next(iter(solutions)):
        raise SystemExit('Chiron chunks do not share one orbit solution: %s' % sorted(solutions, key=str))
    return jd, np.array([rows[j] for j in jd]), sums, next(iter(solutions))[0]


def fit_chiron(jd, pos, length, degree, tol):
    """Least squares on the daily samples of each segment, rounded; -> (ints, quantum, worst au at any sample)."""
    nseg = int(round((jd[-1] - jd[0]) / length))
    if jd[0] + nseg * length != jd[-1]:
        raise SystemExit('Chiron: %d d segments do not divide the span' % length)
    quantum = 0.25 * tol / (degree + 1)
    ints = np.empty((nseg, 3, degree + 1), dtype=np.int64)
    worst = 0.0
    for s in range(nseg):
        a = jd[0] + s * length
        m = (jd >= a) & (jd <= a + length)
        v = cheb.chebvander(2.0 * (jd[m] - a) / length - 1.0, degree)
        c = np.linalg.lstsq(v, pos[m], rcond=None)[0]
        q = np.round(c / quantum).astype(np.int64)
        ints[s] = q.T
        worst = max(worst, float(np.linalg.norm(v @ (q * quantum) - pos[m], axis=1).max()))
    return ints, quantum, worst


def chiron_study(hz_dir):
    jd, pos, _, _ = read_chiron(hz_dir)
    tol = chiron_tolerance()
    for length in CHIRON_SEGMENTS:
        for degree in range(4, 17):  # kMaxDegree (planet_data.h) is 16
            ints, quantum, worst = fit_chiron(jd, pos, length, degree, tol)
            if worst <= tol:
                print('segment %5d d, degree %2d: %6d bytes, worst %.2e au (tol %.2e)'
                      % (length, degree, ints.shape[0] * 3 * sum(widths(ints)) // 8, worst, tol))
                break
        else:
            print("segment %5d d: nothing up to degree 16 meets %.2e au" % (length, tol))


def chiron(hz_dir, out):
    jd, pos, sums, solution = read_chiron(hz_dir)
    length, degree = CHIRON_PLAN
    tol = chiron_tolerance()
    ints, quantum, worst = fit_chiron(jd, pos, length, degree, tol)
    if worst > tol:
        raise SystemExit('Chiron: worst %.3e au exceeds the tolerance %.3e au' % (worst, tol))
    w = widths(ints)
    words, stride = pack(ints, w)
    nseg = ints.shape[0]
    report = ('//   segment %d d, degree %d, %d segments, quantum %.3e au, %d bytes, worst %.3e au at any daily sample\n'
              '//   (%.4f" at %.1f au; tolerance %.3e au)' % (length, degree, nseg, quantum, words.nbytes, worst,
                                                              worst / ARCSEC / CHIRON_DMIN_AU, CHIRON_DMIN_AU, tol))
    body = ['constexpr std::array<unsigned char, %d> kChironWidths = {{%s}};' % (len(w), ', '.join(str(x) for x in w)),
            'constexpr std::array<std::uint64_t, %d> kChironWords = {{' % len(words)]
    for i in range(0, len(words), 6):
        body.append('    ' + ', '.join('0x%016xu' % int(x) for x in words[i:i + 6]) + ',')
    body.append('}};')
    with open(out, 'w') as f:
        f.write('// GENERATED by tools/planets/gen_planets.py chiron from JPL Horizons — do not edit.\n'
                '// 2060 Chiron, JPL small-body solution %s: daily barycentric ICRF positions, TDB JD %.1f .. %.1f\n'
                '// (1600-01-01 .. 2500-01-01, JPL\'s integration span), from\n%s\n%s\n'
                '#include "planet_data.h"\n\n#include <array>\n#include <cstdint>\n\nnamespace mdc::planets\n{\n\n'
                'namespace\n{\n\n// clang-format off\n%s\n// clang-format on\n\n} // namespace\n\n'
                'extern const Series kChironSeries(%.1f, %d.0, %d, %d, %.17e, %d,\n'
                '                                   kChironWidths.data(), kChironWords.data(), false);\n\n'
                '} // namespace mdc::planets\n'
                % (solution, jd[0], jd[-1], '\n'.join('//   %s %s' % s for s in sums), report, '\n'.join(body),
                   jd[0], length, nseg, degree, quantum, stride))
    print(report)
    print('wrote %s: %d bytes of coefficients' % (out, words.nbytes))


if __name__ == '__main__':
    if len(sys.argv) >= 3 and sys.argv[1] == 'study':
        study(sys.argv[2])
    elif len(sys.argv) in (4, 6) and sys.argv[1] == 'emit':
        emit(sys.argv[2], sys.argv[3], *(float(x) for x in sys.argv[4:6]))
    elif len(sys.argv) == 6 and sys.argv[1] == 'golden':
        golden(sys.argv[2], sys.argv[3], float(sys.argv[4]), float(sys.argv[5]))
    elif len(sys.argv) == 3 and sys.argv[1] == 'chiron-study':
        chiron_study(sys.argv[2])
    elif len(sys.argv) == 4 and sys.argv[1] == 'chiron':
        chiron(sys.argv[2], sys.argv[3])
    else:
        raise SystemExit(__doc__)
