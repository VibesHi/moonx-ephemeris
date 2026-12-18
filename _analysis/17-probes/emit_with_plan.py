"""gen_planets.emit with per-body overrides: emit_with_plan.py DE441 OUT body=scale:segment:degree ..."""
import sys, os
sys.path.insert(0, os.path.join(os.getcwd(), 'tools/planets'))
import gen_planets as g
for kv in sys.argv[3:]:
    b, v = kv.split('='); sc, length, degree = v.split(':')
    g.TIMING_SCALE[int(b)] = float(sc); g.PLAN[int(b)] = (int(length), int(degree))
g.emit(sys.argv[1], sys.argv[2], 988545.5, 2818795.5)
