"""Annual local-event replay on the sphere using W1's cached TT and UT1 roots."""
from bisect import bisect_right as idx
from collections import Counter
import ctypes as C
import math
import multiprocessing as mp
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'W1'))
import data

D=86400
lib=C.CDLL(str(Path(sys.argv[1])/'K/K5/B/mdc.so'))
for fn in [lib.mdcMoonNextRise,lib.mdcNextLunarDayStart]:
    fn.argtypes=[C.c_double]*3+[C.POINTER(C.c_double)]
lib.mdcLunarDayNumber.argtypes=[C.c_double]*3+[C.POINTER(C.c_int)]

def replay(block):
    a,n,lon,z=block
    start=data.engine(a)-z*3600
    roots=data.read(block)
    resets=roots[None,'W',2,'n']
    stats=Counter()
    for y in data.lats:
        r=roots[y,'S',0,'r']
        probes=[((j+.5)*D,True) for j in range(n)]
        probes.extend((u+offset,True) for seq in [r,resets] for u in seq if 0<=u<n*D for offset in [-120,120])
        probes.extend((u-108000+offset,False) for v,u in zip(r,r[1:]) if 0<=u<n*D and u-v>108120 for offset in [-120,120])
        for t,checkcount in probes:
            args=t+start,math.radians(lon),math.radians(y)
            i=idx(r,t)
            j=idx(resets,t)
            u=r[i]
            w=resets[j]
            rise=C.c_double()
            boundary=C.c_double()
            assert not lib.mdcMoonNextRise(*args,C.byref(rise))
            assert not lib.mdcNextLunarDayStart(*args,C.byref(boundary))
            for key,ref,got in [('rise',u,rise.value),('start',min(u,w),boundary.value)]:
                if ref>t+108000:
                    correct=math.isnan(got)
                else:
                    correct=abs(got-start-ref)<21600 and (got-start)//D==ref//D
                    if key=='start':correct &= (w<u)==(boundary.value!=rise.value)
                stats[key,int(not correct)]+=1
                if key=='start' and w<=t+108000<u:stats['reset',int(not correct)]+=1
            if checkcount:
                number=C.c_int()
                assert not lib.mdcLunarDayNumber(*args,C.byref(number))
                stats['number',number.value-(1+i-idx(r,resets[j-1]))]+=1
    return stats

if __name__=='__main__':
    total=Counter()
    with mp.Pool(5) as pool:
        for index,result in enumerate(pool.imap(replay,list(data.blocks()))):
            total.update(result)
            print(index,result,flush=True)
    print(total)
