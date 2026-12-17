"""Combine disjoint bins by count and sum of squares. Keep signed worst and TT JD."""
from collections import defaultdict
from pathlib import Path
import math,sys

folder=Path(sys.argv[1])
for filename in ('positions.txt','r.stats','h.stats','n.stats','i.stats'):
    groups=defaultdict(list)
    for line in (folder/filename).read_text().splitlines():
        era,name,n,total,square,peak,date,*rest=line.split()
        groups[name].append((int(n),float(total),float(square),float(peak),date))
    for name,g in groups.items():
        n=sum(r[0] for r in g)
        v=max(g,key=lambda r:abs(r[3]))
        print(name,n,'%.6g %.6g %.6g'%(sum(r[1] for r in g)/n,math.sqrt(sum(r[2] for r in g)/n),v[3]),v[4])

import numpy as np
relative=np.loadtxt(folder/'relative-de.txt')
assert len(relative)==len((folder/'relative.txt').read_text().splitlines())
def stat(key,x,dates):
    i=np.argmax(abs(x))
    print(key,len(x),x.mean(),np.mean(x*x)**.5,x[i],dates[i])
for k in [-1,0,1,2,3]:
    r=relative if k<0 else relative[relative[:,1]==k]
    stat('relative'+str(k),r[:,5],r[:,4])
data=np.loadtxt(folder/'seasons.dat')
for lo,hi in [(-2001,-1000),(-1000,0),(0,1000),(1000,1700),(1700,1900),(1900,2000),
              (2000,2056),(2056,2101),(2101,2500),(2500,3001)]:
    y=data[:,1]/(86400*365.2425)+2000
    r=data[(y>=lo)&(y<hi)]
    stat('delta'+str(lo),r[:,2],2451545+r[:,1]/86400)
