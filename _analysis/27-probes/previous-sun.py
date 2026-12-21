"""Previous Moon crossing compatibility and solar continuation on the same grid.
Pass parent and candidate shared objects. Step by 0.001 Julian century
and advance the arbitrary target by 37 degrees per sample.
"""
from ctypes import CDLL, POINTER, c_double, c_int
from math import isfinite, pi
from struct import pack
import sys

D, I = c_double, c_int
T, S = POINTER(D), POINTER(I)


def lunar(lib, t, a, model):
    w, u, s = D(), D(), I()
    assert lib.mdcMostRecentMoonLongitudeSidereal(t, model, a, w) == 0
    assert lib.mdcMostRecentMoonZodiacConstellation(t, u, s) == 0
    return (pack('d', w.value), pack('d', u.value), s.value)


old, new = map(CDLL, sys.argv[1:])
for lib in (old, new):
    lib.mdcMostRecentMoonLongitudeSidereal.argtypes = [D, I, D, T]
    lib.mdcMostRecentMoonZodiacConstellation.argtypes = [D, T, S]
for prefix in ('Next', 'MostRecent'):
    getattr(new,'mdc'+prefix+'SunLongitude').argtypes = [D,D,T]
    getattr(new,'mdc'+prefix+'SunLongitudeSidereal').argtypes = [D,I,D,T]
    getattr(new,'mdc'+prefix+'SunZodiacConstellation').argtypes = [D,T,S]
moved = count = 0
worst = [0.]*3
for i in range(50001):
    t = (i-40000) * 3155760.
    model = (0,2,3)[i%3]
    a = (i*37%360) * (pi/180)
    before, after = lunar(old,t,a,model), lunar(new,t,a,model)
    moved += sum(x != y for x,y in zip(before,after))
    count += len(before)
    if i<11:
        continue
    for j,args in enumerate([('Longitude',a),('LongitudeSidereal',model,a),('ZodiacConstellation',)]):
        w,u,s,r = D(),D(),I(),I()
        assert getattr(new,'mdcMostRecentSun'+args[0])(t,*args[1:],w,*([s] if j==2 else [])) == 0
        assert isfinite(w.value) and w.value<t
        assert getattr(new,'mdcNextSun'+args[0])(w.value-60,*args[1:],u,*([r] if j==2 else [])) == 0
        assert isfinite(u.value) and s.value==r.value
        worst[j] = max(worst[j],abs(w.value-u.value))
print('Lunar fields', count, 'changes', moved)
print('Each solar family', 50001-11, 'worst seconds', worst)
assert not moved and max(worst)<.01
