"""Packed bytes of the outer bodies at tighter tolerances (gen_planets.study restricted to them)."""
import sys, os
sys.path.insert(0, os.path.join(os.getcwd(), 'tools/planets'))
import gen_planets as g, de441
eph = de441.De441(sys.argv[1])
jd0, span = 988545.5, 2818795.5 - 988545.5
for body, scales in [(5, [0.5, 0.25, 0.2, 0.15]), (6, [1.0, 0.25, 0.15, 0.1]), (7, [0.33, 0.2, 0.15, 0.1]), (8, [1.0, 0.25, 0.2, 0.15])]:
    for sc in scales:
        g.TIMING_SCALE[body] = sc
        tol = g.tolerance(body)
        best = None
        for length in [1280, 2560, 5120]:
            nseg = int(span // length)
            for degree in range(4, 17):
                ints, quantum, worst = g.fit_body(eph, body, jd0, nseg, length, degree, tol)
                if worst > tol: continue
                nbytes = nseg * 3 * sum(g.widths(ints)) // 8
                if best is None or nbytes < best[0]: best = (nbytes, length, degree, worst)
                break
        print('%-8s scale %.2f: %6d bytes (segment %d d, degree %d), worst %.2e au' % (g.NAMES[body], sc, *best))
