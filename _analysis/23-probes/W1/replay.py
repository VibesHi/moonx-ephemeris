"""Boundary checks. Run with python3 -B replay.py P23 (writes only to W1)."""
from data import *
from collections import Counter
from bisect import bisect_right as idx, bisect_left
import json

horizon=30*3600


def era(a):
    return next(i for i,y in enumerate([-1000,0,1000,1700,2101,3001]) if a<jd(y))


def same(u,v): return abs(u-v)<21600


def group(u,v):
    if u is None: return 'absent' if v is None else 'extra'
    if v is None: return 'miss'
    if not same(u,v): return 'later' if v>u else 'earlier'
    if u//day!=v//day: return 'date'
    return 'hit'


def shift(seq,other,t):
    p=bisect_left(other,t-21600)
    if p<len(other) and same(t,other[p]): return other[p]
    return None


def classify_count(r,lr,reset,m,t):
    if not same(reset,m): return 'newMoon'
    reason=set()
    for seq,other,a,b in [(r,lr,reset,m),(lr,r,m,reset)]:
        for u in seq[idx(seq,a):idx(seq,t)]:
            p=shift(seq,other,u)
            if p==None: reason.add('pair')
            elif p<=b: reason.add('order')
            elif p>t: reason.add('query')
    return '+'.join(sorted(reason))


def grid_loss(t,r,ss,step,limit):
    j=idx(ss,r)
    for s in ss[max(0,j-1):j+1]:
        if t<s<t+limit and (s-t)//step==(r-t)//step:
            return 'short'
    if r-t>=limit-step: return 'tail'
    return 'other'


def replay(block):
    a,n,lon,z=block
    start=engine(a)-z*3600
    e=era(a)
    out=W/(name(block)+'.replay')
    stats=Counter()
    v=read(block)
    nm=v[None,'W',2,'n']
    buf=d()
    ln=[]
    for m in nm:
        if start+m+day>hi: continue
        if start+m+day<lo: continue
        assert lib.mdcMostRecentNewMoon(start+m+day,C.byref(buf))==0
        assert same(m,buf.value-start)
        ln.append(buf.value-start)
    g=open(out,'w')
    def trace(*row):
        print(*[round(i,5) if isinstance(i,float) else i for i in row],file=g)
    for y in lats:
        r=v[y,'W',0,'r']
        lr=v[y,'L',0,'r']
        ls=v[y,'L',0,'s']
        lat=math.radians(y)
        x=math.radians(lon)
        step=900 if abs(y)>62 else 3600 if abs(y)>58 else 10800
        # Independently check boundary ordering in the two continuous lists.
        for m,m2 in zip([m for m in nm if lo<=start+m+day<=hi],ln):
            if 0<=m<n*day:
                i=idx(r,m)
                for u in r[i-1:i+1]:
                    j=bisect_left(lr,u-21600)
                    if j<len(lr) and same(lr[j],u) and (u<m)!=(lr[j]<m2):
                        stats['swaps']+=1
                        trace(y,m,'swap',u,m2,lr[j])
        def probes():
            for i in range(n):
                yield (i+.5)*day,'noon'
            for seq,k in [(nm,'n'),(r,'r')]:
                for u in seq:
                    if 0<=u<n*day:
                        for delta in [-120,120]:
                            yield u+delta,k+('+' if delta>0 else '-')
            for prev,u in zip(r,r[1:]):
                if 0<=u<n*day and u-prev>horizon+120:
                    for delta in [-120,120]:
                        yield u-horizon+delta,'in' if delta>0 else 'out'
        for t,k in probes():
            assert lo<=t+start<=hi
            i=idx(r,t)
            j=idx(nm,t)
            u=r[i]
            w=nm[j]
            nr=u if u-t<=horizon else None
            expected=min(u,w) if min(u,w)-t<=horizon else None
            kind='n' if w<u else 'r'
            assert lib.mdcMoonNextRise(t+start,x,lat,C.byref(buf))==0
            rise=None if math.isnan(buf.value) else buf.value-start
            assert lib.mdcNextLunarDayStart(t+start,x,lat,C.byref(buf))==0
            boundary=None if math.isnan(buf.value) else buf.value-start
            btype='-' if boundary is None else 'r' if boundary==rise else 'n'
            if boundary is not None: assert t<=boundary<=t+horizon
            if rise is not None: assert t<rise<=t+horizon
            if i+1<len(r) and r[i+1]<=t+horizon:
                stats['twoRise',k,group(nr,rise)]+=1
            for key,ref,got in [('rise',nr,rise),('start',expected,boundary)]:
                answer=group(ref,got)
                if key=='start' and got!=None and ref!=None and kind!=btype:
                    answer='wrongkind'
                stats[key,k,answer]+=1
                if answer not in ('hit','absent'):
                    lu=lr[idx(lr,t)]
                    lw=next((m for m in ln if m>t),math.inf)
                    if lu-t<=horizon and (rise==None or not same(lu,rise)):
                        cause=grid_loss(t,lu,ls,step,horizon)
                    elif key=='start' and rise==None and lw-t<=horizon:
                        cause='suppressed'
                    elif (u-t<horizon)!=(lu-t<horizon) and same(u,lu):
                        cause='clock30'
                    elif not same(u,lu):
                        cause='query' if (shift(r,lr,u) or math.inf)<=t or (shift(lr,r,lu) or math.inf)<=t else 'pair'
                    elif not same(w,lw):
                        cause='phase'
                    elif answer=='date': cause='date'
                    elif answer=='wrongkind': cause='order'
                    else: cause='other'
                    stats[key+'Cause',cause]+=1
                    trace(y,t,k,key,answer,cause,u,w,lu,lw,rise,boundary)
            if nr is None and expected!=None:
                stats['resetInGap',k,'lost' if boundary==None else 'given']+=1
            if k in ('out','in'): continue
            result=C.c_int()
            assert lib.mdcLunarDayNumber(t+start,x,lat,C.byref(result))==0
            count=1+i-idx(r,nm[j-1])
            err=result.value-count
            stats['count',k,err]+=1
            if k=='noon' and idx(r,t+.5*day)==idx(r,t-.5*day):
                stats['noRiseNoon',err]+=1
            if err:
                m=ln[idx(ln,t)-1]
                assert lib.mdcMostRecentNewMoon(t+start,C.byref(buf))==0 and abs(buf.value-start-m)<.01
                full=1+idx(lr,t)-idx(lr,m)
                # Reconstruct the hourly signs using the continuous library roots.
                # A rise is visible to the grid iff it isn't cancelled by a set
                # in its bin and the previous sample was below the horizon.
                bins=Counter()
                for sgn,seq in [(1,lr),(-1,ls)]:
                    for event in seq[idx(seq,m):idx(seq,t)]:
                        bins[int((event-m)//3600)]+=sgn
                hourly=1+sum(k>0 for k in bins.values())
                assert hourly==result.value,(block,t,y,m,hourly,result.value)
                cause='grid' if full==count else classify_count(r,lr,nm[j-1],m,t)
                if full!=hourly and full!=count: cause+='+grid'
                assert cause
                stats['countCause',cause]+=1
                trace(y,t,k,'count',err,cause,nm[j-1],m,count,full,hourly)
    g.close()
    with (W/(name(block)+'.stats')).open('w') as f:
        json.dump([(list(k) if type(k)==tuple else [k],v) for k,v in stats.items()],f)
    print(out.name,flush=True)


if __name__=='__main__':
    with mp.Pool(5) as pool:
        pool.map(replay,list(blocks()),chunksize=1)
