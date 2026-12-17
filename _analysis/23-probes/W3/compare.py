"""One-to-one joins by syzygy, independently of catalogue dates and Saros labels."""
from geometry import W, np, lunar, solar, interpolate, bessel, KJ, A
from fetch import pages
from hashlib import sha256
from collections import Counter
import math, re, sys, subprocess

months='Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec'.split()
kinds={'S':'PATH','L':'NPT'}
files={'S':('5MCSEcatalog.txt','9967c3ae0e8bd761659c14bf18dce044927f114a71b96e722cea31bfcd97a344'),
       'L':('5MKLEcatalog.txt','d47586fc9c1c59338f234b3c6634c31744739887169f58d411ac766f3861fcf2')}


def jd(y,m=1,d=1):
    corr=0
    if (y,m,d)>=(1582,10,15):
        a=(y-(m<3))//100
        corr=2-a+a//4
    if m<3:
        y-=1
        m+=12
    return math.floor(365.25*(y+4716))+math.floor(30.6001*(m+1))+d+corr-1524.5


def date(j):
    y=int((j-2451545)/365.2425)+2000
    while j<jd(y): y-=1
    while j>=jd(y+1): y+=1
    m=max(i for i in range(1,13) if j>=jd(y,i))
    d=math.floor(j-jd(y,m))+1
    if (y,m)==(1582,10) and d>=5: d+=10
    assert jd(y,m,d)<=j<jd(y,m,d)+1
    return f'{y:04d}-{m:02d}-{d:02d}'


def key(body,t):
    v=(t-2451550.1)/29.530589-(.5 if body=='L' else 0)
    assert abs(v-round(v))<.08, (body,t,v)
    return body,round(v)


def nasa():
    for body,(name,pin) in files.items():
        data=(W/name).read_bytes()
        assert sha256(data).hexdigest()==pin
        n=0
        for line in data.decode('latin1').splitlines():
            f=line.split()
            if not f or not f[0].isdigit(): continue
            n+=1
            i=2 if body=='S' else 1
            y,m,d=int(f[i]),months.index(f[i+1])+1,int(f[i+2])
            h,mi,s=map(int,f[i+3].split(':'))
            tt=jd(y,m,d)+(3600*h+60*mi+s)/86400
            k=key(body,tt)
            assert k[1]==int(f[i+5]) and int(f[0])==n
            typ=f[i+7]
            yield k,dict(n=typ[0],code=typ,cat=n,td=tt,ndt=float(f[i+4]),
                         gamma=float(f[10]),mag=float(f[11]),umag=float(f[12]) if body=='L' else 0)
        assert n=={'S':11898,'L':12064}[body]


def japan(partial=False):
    types={'Total':'T','Annular':'A','Annular-Total':'H','Partial':'P','Penumbral':'N'}
    paths=[W/'first.html']+sorted(W.glob('list*.html')) if partial else pages()
    n=0
    for path in paths:
        page=path.read_text('latin1')
        rows=re.findall(r'<tr>(<td .*?)</tr>',page)
        bounds=re.search(r'results. \((\d+)-(\d+)\)',page)
        lo,hi=map(int,bounds.groups()) if bounds else (1,len(rows))
        assert len(rows)==hi-lo+1
        for i,row in enumerate(rows,lo):
            num,dt,beg,peak,end,event,*_=re.findall(r'<td[^>]*>(.*?)</td>',row)
            assert int(num)==i
            y,m,d=map(int,re.search(r'>\s*(-?\d+)-(\d+)-(\d+)<',dt).groups())
            typ,body,_=event.split()
            h,mi=map(int,peak.split(':'))
            ut=jd(y,m,d)+(h*60+mi)/1440
            if ut<2451545-40*36525-64/86400:
                continue
            n+=1
            yield key(body[0],ut),dict(j=types[typ],ut=ut,jpage=path.name,jnum=i)
    if not partial: assert n==24080, n


def read(partial=False):
    events={}
    raw=[s.split() for s in (W/'ref').read_text().splitlines()]
    api={}
    for line in (W/'api').read_text().splitlines():
        body,t,typ,dt,sec=line.split()
        k=key(body,float(t))
        assert k not in api
        api[k]=dict(m=typ,mt=float(t),dt=float(dt))
    for body in 'SL':
        for mode in '012':
            subset=[v for v in raw if v[0]==body and v[2]==mode]
            data=np.array([v[4:] for v in subset],float).reshape(len(subset),-1,7)
            if body=='S':
                outcomes=[solar(interpolate(data)),solar(interpolate(data,KJ,KJ))]
                if mode=='0':
                    outcomes.append(solar(interpolate(data,rs=np.sin(np.radians(959.63/3600))*149597870.7/A)))
            else:
                x=data[:,0,:]
                outcomes=[lunar(x),lunar(x,KJ,.99834),lunar(x,KJ,1.),lunar(x,KJ)]
            for i,v in enumerate(subset):
                k=body,int(v[1])
                t=float(v[3])
                assert k==key(body,t)
                e=events.setdefault(k,dict(body=body,k=k[1],n='-',j='-',m='-',b='-'))
                if mode=='0':
                    x,y=data[i,0,:2]
                    e.update(r=t,g=math.copysign(math.hypot(x,y),y),**api.pop(k,{}))
                elif mode=='1': e.update(gt=t)
                else: e.update(jt=t)
                for label,(classes,edges) in zip(('d','a','c','i'),outcomes):
                    s=label+{'0':'','1':'g','2':'j'}[mode]
                    e[s],e[s+'x']=str(classes[i]),edges[i]
    assert not api
    bk,at=bessel()
    bc,bx=solar(at)
    for k,c,x in zip(bk,bc,bx):
        events['S',k].update(b=str(c),bx=x)
    for data in (nasa(),japan(partial)):
        for k,fields in data:
            e=events[k]
            assert ('j' in fields and e['j']=='-') or ('n' in fields and e['n']=='-')
            e.update(fields)
    # Diagnostic recomputation only, including syzygies absent in the public enumeration.
    text=''.join(f"{e['body']} {e['gt']}\n" for e in events.values())
    diag=subprocess.check_output([W/'public','diagnose'],input=text,text=True).splitlines()
    controls=[]
    for e,line in zip(events.values(),diag,strict=True):
        body,t,typ,g,*x=line.split()
        assert body==e['body'] and abs(float(t)-e['gt'])<.01
        e.update(mx=np.array(x[:4],float),mg=float(g),internal='-NPATH'[int(typ)])
        if body=='S': controls.append((e,x[4:]))
        if e['r']<2816795:
            assert e['m']==e['internal'],e
        if 'td' in e: assert abs(e['td']-e['r'])*86400<400
        if 'ut' in e: assert abs(e['ut']-e['r'])<.55
        if e['m']!='-': assert abs(float(t)-e['mt'])*86400<.5
        e['date']=date(e.get('td',e['r']))
        e['y']=int(e['date'].rsplit('-',2)[0])
    data=np.array([v for _,v in controls],float).reshape(-1,6,7)
    observed,datax=solar(interpolate(data))
    for (e,_),c,x in zip(controls,observed,datax): e.update(f=str(c),fx=x)
    return sorted(events.values(),key=lambda e:e['r'])


def solar_test(e):
    labels = {e[s] for s in 'nmd'}
    return 0 if '-' in labels else 1 if 'P' in labels else 2 if 'T' in labels else 3


def check(events):
    for body in 'SL':
        allrows=[e for e in events if e['body']==body]
        rows=[e for e in allrows if -1999<=e['y']<3000]
        print(body, 'in range',len(rows))
        for s in ('m','n','d','dg','a','b' if body=='S' else 'c'):
            print(s,Counter(e[s] for e in rows))
        for l,r in [('m','n'),('m','d'),('d','dg'),('n','d'),('n','b' if body=='S' else 'i')]:
            print(l,r,Counter((e[l],e[r]) for e in rows if e[l]!=e[r]))
        for e in allrows:
            if len({e[s] for s in ('m','n','d','dg','b' if body=='S' else 'i')})==1: continue
            print(e['date'],body,''.join(e[s] for s in 'mndbja'), e.get('code'),e.get('mag'),e.get('umag'),
                'γ: m-n, r-n (km)',*(round((g-abs(e.get('gamma',0)))*A,2) for g in [e['mg'],abs(e['g'])]))
            for lab in ['m','b','d','dg','a']:
                if lab+'x' in e: print(lab,' '.join(f'{v:.4f}' for v in e[lab+'x'][:4]))
        print('J sample')
        for e in allrows:
            if e['j']!='-' and e['j']!=e['m']:
                print(e['date'],body,''.join(e[s] for s in 'mndja'+('c' if body=='L' else '')),e['dx'][:4].round(3),e['ax'][:4].round(3))


if __name__=='__main__': check(read('partial' in sys.argv))
