"""Compare old sidereal options against the parent or the local v3.5.0 baseline.
Usage: python3 -I -B this-file.py baseline.dylib candidate.dylib
"""
from ctypes import CDLL, c_double, c_int, byref
import math
import struct
import sys


def run(lib, name, args, outputs):
    fields = [c_double() if k=='d' else c_int() for k in outputs]
    code = getattr(lib, 'mdc'+name)(*[c_double(v) if type(v)==float else v for v in args],
                                   *map(byref, fields))
    assert code == 0, (name,args,code)
    return tuple(b'absent' if math.isnan(f.value) else struct.pack(k, f.value)
                 for f,k in zip(fields,outputs))


def main():
    before, after = map(CDLL,sys.argv[1:])
    for name,types in [('Ayanamsa', 'd'),
                            ('NextSunLongitudeSidereal', 'd'),('NextMoonLongitudeSidereal', 'd'),
                            ('MostRecentMoonLongitudeSidereal', 'd'),
                            ('MostRecentSunLongitudeSidereal', 'd'),
                            ('ZodiacPosition', 'idd'), ('MoonSignBounds', 'idd'), ('SunSignBounds', 'idd')]:
        if not hasattr(before,'mdc'+name):
            continue
        n=0
        for model in (0,2,3):
            for i in range(5001):
                t=(i-4000)*31557600.
                target=(i*37%360)*math.pi/180.
                if name=='Ayanamsa':
                    args=(t,model)
                elif name=='ZodiacPosition':
                    args=(t,target,1,model)
                elif name.endswith('SignBounds'):
                    args=(t,1,model)
                else:
                    args=(t,model,target)
                assert run(before,name,args,types)==run(after,name,args,types), (name,args)
                n+=1
        print(name,n,'calls,',n*len(types),'fields identical')


if __name__=='__main__':
    main()
