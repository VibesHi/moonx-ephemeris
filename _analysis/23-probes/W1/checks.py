"""Diagnostic cases, including recovery of double events and endpoint policy."""
from published import *


def recover():
    c=Counter()
    for block in blocks():
        a,n,lon,z=block
        epoch=engine(a)-z*3600
        data=read(block)
        for line in (W/(name(block)+'.daily')).read_text().splitlines():
            y,b,k,label,case,cause,*times=line.split()
            if label!='scan' or case!='miss': continue
            y,b=int(y),int(b)
            t=float(times[3])
            # Use two 24 h calls starting 0 and 12 h after local midnight.
            u=day*(int(t//day)+.5)
            v=public(epoch+u,lon,y,b)['rs'.index(k)]-epoch
            c[cause,'recovered' if same(t,v) else 'lost']+=1
            if times[0]!='None': c['wanted',cause]+=1
            events=data[y,'L',b,('r' if k=='s' else 's')]
            step=900 if abs(y)>(66 if b else 62) else 3600 if abs(y)>(63 if b else 58) else 10800
            if grid_loss(u-day/2,t,events,step,day)=='short':
                c[cause,'sameBin']+=1
                assert not same(t,v)
                if times[0]!='None': c[cause,'sameBinWanted']+=1
            else: assert cause=='slot' and same(t,v)
    print(c)


def edges():
    for t in (lo,hi-1):
        a=(t-64)/day+2451545
        b=(a,2,0,0)
        create((b,1,False))
        v=read(b)
        c=Counter()
        for y in lats:
            lat=math.radians(y)
            for i in [0,1]:
                pair=public(t,0,y,i)
                for k,tm in zip('rs',pair):
                    ref=next((x for x in v[y,'W',i,k] if 0<=x<day),None)
                    c[i,k,'past']+=tm>hi
                    assert group(ref,tm-t if math.isfinite(tm) else None) in ('hit','absent')
            for k,fn in [('rise',lib.mdcMoonNextRise),('start',lib.mdcNextLunarDayStart)]:
                buf=d()
                assert fn(t,0,lat,C.byref(buf))==0
                ref=next((x for x in v[y,'W',0,'r'] if 0<x<horizon),None)
                if k=='start' and t>0: ref=None
                c[k,'past']+=buf.value>hi
                c[k,group(ref,buf.value-t if math.isfinite(buf.value) else None)]+=1
            value=C.c_int()
            assert lib.mdcLunarDayNumber(t,0,lat,C.byref(value))==0
            m=max(x for x in v[None,'W',2,'n'] if x<0)
            exp=1+sum(m<x<=0 for x in v[y,'W',0,'r'])
            c['day',value.value-exp]+=1
        print(t,stamp(a),c)


def coincidence():
    # Build a deliberate order stress test. Hold the site fixed after selection.
    b=(jd(2025,5,26),3,0,0)
    epoch=engine(b[0])
    def pair(x):
        j=(b[0],3,x,0)
        path=W/'coincidence.roots'
        lib.lists(bytes(DE),bytes(path),epoch,3,x,1,(d*1)(35),2,0,None,None)
        roots=defaultdict(list)
        for row in path.read_text().splitlines():
            p=row.split()
            if p[0] in ('W','L') and (p[1:3]==['2','n'] or p[1:3]==['0','r']):
                roots[p[0]+p[2]].append(float(p[3]))
        m=next(t for t in roots['Wn'] if 0<t<3*day)
        v=d()
        assert lib.mdcMostRecentNewMoon(epoch+m+day,C.byref(v))==0
        return m,near(roots['Wr'],m),v.value-epoch,near(roots['Lr'],m)
    x=30
    for _ in range(7):
        m,r,n,s=pair(x)
        x+=((r-m)+(s-n))*.5/240
    x=round(x,6)
    m,r,n,s=pair(x)
    print('order',x,m,r,n,s)
    assert (r-m)*(s-n)<0
    for u in [min(m,r,n,s)-120,max(m,r,n,s)+120]:
        v=d()
        w=C.c_int()
        t=epoch+u
        assert lib.mdcNextLunarDayStart(t,math.radians(x),math.radians(35),C.byref(v))==0
        assert lib.mdcLunarDayNumber(t,math.radians(x),math.radians(35),C.byref(w))==0
        p=d()
        assert lib.mdcMoonNextRise(t,math.radians(x),math.radians(35),C.byref(p))==0
        if u<m:
            assert abs(p.value-epoch-s)<.01 and abs(v.value-epoch-min(n,s))<.01
        else: assert w.value==1+int(n<s)
        print('query',u,v.value-epoch,w.value,p.value-epoch)


if __name__=='__main__':
    edges()
    coincidence()
    recover()
