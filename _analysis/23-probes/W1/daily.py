"""Event ledger, same-kind matching across midnight, and absence checks."""
from replay import *
from bisect import bisect_left as ix


def near(times,t):
    j=ix(times,t-21600)
    if j<len(times) and same(times[j],t): return times[j]


def differ(seq1,seq2,low,high):
    for t in seq1[ix(seq1,low):ix(seq1,high)]:
        u=near(seq2,t)
        if u is None: yield 'miss',t,None
        elif t//day!=u//day: yield 'date',t,u
    for u in seq2[ix(seq2,low):ix(seq2,high)]:
        t=near(seq1,u)
        if t is None: yield 'extra',None,u
        elif not low<=t<high: yield 'dateIn',t,u


def scan(block,y,b):
    a,n,x,z=block
    start=engine(a)-z*3600
    f=(lib.mdcMoonRiseSet,lib.mdcSunRiseSet)[b]
    r,s=d(),d()
    res={'r':[],'s':[]}
    for i in range(-1,n+1):
        t=start+day*i
        assert f(t,math.radians(x),math.radians(y),C.byref(r),C.byref(s))==0
        for k,tm in [('r',r.value),('s',s.value)]:
            if math.isfinite(tm):
                assert t<=tm<t+day
                res[k].append(tm-start)
    return res


def describe(seq,t):
    u=near(seq,t)
    if u==None: return None
    return round(u,5)


def check(block):
    a,n,x,z=block
    v=read(block)
    end=n*day
    log=open(W/(name(block)+'.daily'),'w')
    def trace(*row):
        print(*[round(i,5) if isinstance(i,float) else i for i in row],file=log)
    totals=[]
    for y in lats:
        merged=[]
        for b in (0,1):
            api=scan(block,y,b)
            order=[]
            for k,other in [('r','s'),('s','r')]:
                c=Counter(days=n)
                w,s,f,l=[v[y,m,b,k] for m in 'WSFL']
                if b: s=w
                q=api[k]
                for t in w[ix(w,0):ix(w,end)]:
                    u=near(q,t)
                    if u!=None:
                        order.append((t,u))
                        merged.append((t,u,b,k))
                for label,u1,u2 in [('geo',w,s),('frame',s,f),('pos',f,l),('scan',l,q),('all',w,q)]:
                    for case,t,u in differ(u1,u2,0,end):
                        c[label+case]+=1
                        q0=t if t!=None else u
                        cause=''
                        if label=='scan' and case=='miss':
                            i=int(t//day)
                            step=900 if abs(y)>(66 if b else 62) else 3600 if abs(y)>(63 if b else 58) else 10800
                            if any(i*day<=p<t for p in q[max(0,ix(q,t)-1):ix(q,t)]):
                                cause='slot'
                            elif grid_loss(i*day,t,v[y,'L',b,other],step,day)=='short':
                                cause='short'
                            else: cause='other'
                            c[cause]+=1
                        if label=='all':
                            states=[describe(obj,q0) for obj in [w,s,f,l,q]]
                            prop=[None if value==None else int(value//day) for value in states]
                            cause='+'.join(k1 for k1,m1,m2 in zip(['geo','frame','pos','scan'],prop,prop[1:]) if m1!=m2)
                            c[case+'_'+cause]+=1
                        trace(y,b,k,label,case,cause or '-',*[describe(obj,q0) for obj in [w,s,f,l,q]])
                count=Counter(int(t//day) for t in w if 0<=t<end)
                got=Counter(int(t//day) for t in q if 0<=t<end)
                assert max(count.values(),default=0)<=2 and max(got.values(),default=0)<=1
                c['ref']=sum(count.values())
                c['api']=sum(got.values())
                c['absent']=n-len(count)
                c['double']=sum(t==2 for t in count.values())
                for i,nref in count.items():
                    if nref!=2: continue
                    p,r=w[ix(w,i*day):ix(w,i*day)+2]
                    first=near(q,p)
                    second=near(q,r)
                    c['doubleFirst']+=first!=None
                    c['doubleSecond']+=second!=None
                    if b==0 and k=='r' and first!=None:
                        t=engine(a)-z*3600
                        fn=lib.mdcMoonNextRise
                        out=d()
                        for wait in [0,2]:
                            assert fn(t+first+wait,math.radians(x),math.radians(y),C.byref(out))==0
                            tag='next'+str(wait)
                            if same(out.value-t,r): c[tag+'ok']+=1
                            elif same(out.value-t,p):
                                c[tag+'repeat']+=1
                                c[tag+'equal']+=out.value==t+first
                                trace(y,b,k,'repeat',wait,first,out.value-t,(out.value-(t+first))*1.e6)
                            else:
                                c[tag+'other']+=1
                                trace(y,b,k,'walk',wait,p,r,first,out.value-t)
                c['fn']=len(count.keys()-got.keys())
                c['fp']=len(got.keys()-count.keys())
                for i in sorted(count.keys() | got.keys()):
                    diff=got[i]-count[i]
                    if diff:
                        c['sum']+=diff
                        c['ss']+=diff*diff
                        c['bad']+=1
                        trace(y,b,k,'day',i,diff)
                totals.append((y,b,k,c))
            order.sort()
            for (p,r),(q,s) in zip(order,order[1:]):
                if r>=s:
                    totals[-1][-1]['inversions']+=1
                    trace(y,b,'both','order',p,r,q,s)
        merged.sort()
        for i,(t,u,b,k) in enumerate(merged):
            for j in range(i+1,min(i+5,len(merged))):
                p,r,b2,k2=merged[j]
                if p-t>=day/2: break
                if b==b2: continue
                totals[-1][-1]['crossPairs']+=1
                if u>=r:
                    totals[-1][-1]['crossWrong']+=1
                    states=[]
                    for m in 'SFL':
                        one=near(v[y,'W' if b and m=='S' else m,b,k],t)
                        two=near(v[y,'W' if b2 and m=='S' else m,b2,k2],p)
                        states.append(None if one==None or two==None else two-one)
                    trace(y,b,k,'cross',b2,k2,t,p,u,r,*states)
    log.close()
    with (W/(name(block)+'.days')).open('w') as f:
        json.dump(totals,f)
    print(name(block),flush=True)


def validate():
    maxerr=(0,)
    largest=(0,)
    n=0
    for b in blocks():
        v=read(b)
        err,t=v['check']
        maxerr=max(maxerr,(err,b,t))
        if not (W/(name(b,2)+'.roots')).exists(): continue
        alt=read(b,2)
        for k,u in list(v.items()):
            if k=='check': continue
            x=[t for t in u if 0<=t<b[1]*day]
            y=[t for t in alt[k] if 0<=t<b[1]*day]
            assert len(x)==len(y),(b,k,len(x),len(y))
            n+=len(x)
            for p,q in zip(x,y):
                assert p//day==q//day
                largest=max(largest,(abs(p-q),b,str(k),p))
    print('Interpolation',maxerr,'half-step roots',n,largest)


if __name__=='__main__':
    with mp.Pool(4) as pool:
        pool.map(check,list(blocks()),chunksize=1)
    validate()
