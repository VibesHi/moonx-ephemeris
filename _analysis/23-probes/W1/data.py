"""Run with python3 -B. The first argument is the shared p23 directory."""
import csv
import ctypes as C
from collections import defaultdict
from pathlib import Path
import math
import sys
import multiprocessing as mp
from fetch import lats, starts

P=Path(sys.argv[1])
W=P/'W1'
DE=P.parent/'de441/de441_rec125225_182977.bin'
day=86400
lo=-40*36525*day
hi=10*36525*day
d=C.c_double
ptr=C.POINTER(d)
lib=C.CDLL(str(W/'events.so'))
lib.lists.argtypes=[C.c_char_p,C.c_char_p,d,C.c_int,d,C.c_int,ptr,C.c_int,C.c_int,ptr,ptr]
lib.lists.restype=None
lib.model.argtypes=[d]
lib.model.restype=d
for fn in [lib.mdcMoonRiseSet,lib.mdcSunRiseSet]:
    fn.argtypes=[d,d,d,ptr,ptr]
for fn in [lib.mdcMoonNextRise,lib.mdcNextLunarDayStart]:
    fn.argtypes=[d,d,d,ptr]
lib.mdcMostRecentNewMoon.argtypes=[d,ptr]
lib.mdcLunarDayNumber.argtypes=[d,d,d,C.POINTER(C.c_int)]


def jd(y,m=1,t=1):
    a=(14-m)//12
    y+=4800-a
    return t+(153*(m+12*a-3)+2)//5+365*y+y//4-y//100+y//400-32045.5


def stamp(j):
    y=int((j-2451545)/365.2425)+2000
    while j<jd(y): y-=1
    while j>=jd(y+1): y+=1
    m=max(k for k in range(1,13) if j>=jd(y,k))
    return f'{y:04d}-{m:02d}-{int(j-jd(y,m))+1:02d}'


def engine(j): return (j-2451545)*day+64


def blocks():
    years=sorted(set(range(-2000,3000,50)) | set(range(2010,2029)) | {-1999,1,2999})
    for y in years:
        a=max(jd(y),math.ceil((lo-64)/day+2451545.5)-.5)
        b=min(jd(y+1),math.floor((hi-64)/day+2451545.5)-.5)
        yield (a,int(b-a),0,0)
    for y in [-1999,-1000,1,1000,1900,2025,2999]:
        for lon,zone in [(77,5.5),(-60,-3.5)]:
            yield (jd(y),int(jd(y+1)-jd(y)),lon,zone)


def name(block,fine=1,h=False):
    a,n,lon,zone=block
    return ('h' if h else 'd')+f'{int(a)}_{n}_{lon}_{zone}_{fine}'


def observed(a,lat,body):
    f=W/f'h_{body}_{lat}_{a}_40.txt'
    data=f.read_text()
    assert 'RTS-only print  : GEO' in data and 'TT ' in data
    assert 'Step-size       : 1 minutes' in data and 'RTS elevation   : 0.000' in data
    if '$$SOE\nNo ephemeris meets criteria.' in data:
        assert '$$EOE' in data
        return
    assert 'Date_________JDTT' in data
    for row in csv.reader(data.split('$$SOE')[1].split('$$EOE')[0].strip().splitlines()):
        tt=(float(row[0])-a)*day
        dt=float(row[6])-(float(row[7]) if row[7].strip()!='n.a.' else 0)
        yield row[2].strip(),tt-dt,dt,float(row[4]),float(row[5])


def create(job):
    block,fine,h=job
    a,n,x,z=block
    epoch=engine(a)-z*3600
    file=W/(name(block,fine,h)+'.roots')
    clock={}
    if h:
        for b in (301,10):
            for y in lats:
                for _,t,dt,_,_ in observed(a,y,b):
                    clock[t]=dt
    vec=lambda seq: (d*len(seq))(*seq)
    lib.lists(bytes(DE),bytes(file),epoch,n,x,len(lats),vec(lats),fine,
              len(clock),vec(sorted(clock)),vec([clock[t] for t in sorted(clock)]))
    print(file.name,flush=True)


def read(block,fine=1,h=False):
    out=defaultdict(list)
    y=None
    with (W/(name(block,fine,h)+'.roots')).open() as f:
        for row in f:
            k,*v=row.split()
            if k=='site': y=int(float(v[0]))
            elif k=='check': out['check']=[float(i) for i in v]
            else: out[y,k,int(v[0]),v[1]].append(float(v[2]))
    for key,v in out.items():
        if key!='check': assert all(b-a>43200 for a,b in zip(v,v[1:])),(key,v[:3])
    return out


if __name__=='__main__':
    if sys.argv[2]=='annual':
        jobs=[(b,1,False) for b in blocks()]
    elif sys.argv[2]=='fine':
        jobs=[(b,2,False) for b in blocks()]
    elif sys.argv[2]=='h':
        jobs=[((a,40,0,0),1,h) for a in starts for h in (True,False)]
    with mp.Pool(5) as pool:
        pool.map(create,jobs,chunksize=1)
