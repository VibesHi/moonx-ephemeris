from pathlib import Path
import numpy as np
from build import variants
import re
def read(n,k=1):
    y=np.fromfile(n)
    assert np.isfinite(y).all(),n
    return y if k==1 else y.reshape(-1,k)
def rms(y):return np.sqrt(np.mean(y*y))
def measure(t,y):
    assert len(t)==len(y)
    i=np.argmax(abs(y))
    return (np.mean(y),rms(y),y[i],t[i]+2451545.)
def fmt(a):
    mean,r,w,d=a
    return f'{mean:+.5g}/{r:.5g}/{w:+.5g}@{d:.6f}'.rstrip('0').rstrip('.')
def cut(t,edges):
    s=t.searchsorted((np.array(edges)-2000)*365.25)
    if edges[-1]==3000:s[-1]=len(t)
    return list(zip(edges[:-1],map(slice,s[:-1],s[1:])))
eras=list(range(-2000,3001,500))
modern=list(range(1700,2301,100))
tt=np.arange(-1461000.,365251.)
ph=read('phase.bin',5)
sg=read('sign.bin',5)
rs=read('rise.bin',5)
horizon=read('horizon.bin',3)
sun=read('sun.bin')
ref=read('daily.bin',10)[10:-10]
assert len(tt)==len(ref)==1826251
for t,n in [(ph,247371),(sg,802112),(rs,1764407)]:
    assert len(t)==n and np.all(np.diff(t[:,1])>0)
for i,n in ((ph,4),(sg,12)):assert (np.diff(i[:,2])%n==1).all()
def blocks(t,values,edges=eras,include=True):
    out=[]
    for year,s in ([('all',slice(None))] if include else [])+cut(t,edges):
        out.append(f'{year:>5} {len(t[s]):>8}  '+'  '.join(fmt(measure(t[s],v[s])) for v in values))
    return '\n'.join(out)
def fold(name,body):
    return '<details>\n<summary>'+name+'</summary>\n\n```text\n'+body+'\n```\n\n</details>\n'
def group(name,t,values,edges=eras,include=True):
    return name+'\n'+blocks(t,values,edges,include)
def pos(v):return read(v+'.pos',3)
def speed(v):
    y=np.loadtxt(v+'.ns')
    assert y.shape==(7,8)
    return np.median(y[:,:7].min(1))
def size(v):
    return sum(map(int,re.findall('Section __(?:text|const): (\\d+)',Path(v+'.size').read_text())))
def combo(y):
    a=648000/np.pi
    return np.sqrt((np.cos(ref[:,4]/a)*y[:,0])**2+y[:,1]**2+(a*y[:,2]/ref[:,5])**2)
def part(v):
    y=pos(v)
    e=read(v+'.ph',2)
    s=read(v+'.sg')
    r=read(v+'.rs')
    p,m=e.T
    z=combo(y)
    h=r-horizon[:,1]
    sub=[group('position    λ  β  range  joint',tt,[*y.T,z]),
         group('phase       API  Moon-only',ph[:,1],[p,m]),
         group('sign        API',sg[:,1],[s]),
         group('rise        shared  true axes  WGS84',rs[:,1],[r,r-horizon[:,0],h])]
    if v in ['base','Q608']:
        sub.append(group('phase       API minus two linear terms  one extra correction',ph[:,1],[p-m-sun,read(v+'.polish')]))
    metrics=np.array([rms(k) for k in [*y.T,z,p,m,s,r,h]])
    return fold(v,'\n\n'.join(sub)),metrics
def hourly():
    q=read('hourly.bin',4).reshape(10,6,4)
    out=[]
    for k,name in enumerate(('base','Q608')):
        out.append(name+'   λ  β  range')
        for i in [-1,*range(10)]:
            n=(182625*24*(10 if i<0 else 1))+int(i in (-1,9))
            s=[]
            for j in range(3*k,3*k+3):
                x=q[:,j,:] if i<0 else q[i:i+1,j,:]
                s.append(fmt([x[:,0].sum()/n,np.sqrt(x[:,1].sum()/n),*x[abs(x[:,2]).argmax(),2:]]))
            out.append(f'{("all" if i<0 else eras[i]):>5} {n:>8}  '+'  '.join(s))
    return '\n'.join(out)
def budget():
    b=read('budget.bin',24).reshape(-1,8,3)
    y=pos('base')
    lt=pos('LT')-y-b[:,3]
    assert np.max(abs(y-b[:,2]+b[:,3]-b[:,4]))<1e-8
    out=[]
    for j,key in enumerate(['raw minus geometric SOFA','fit increment','fitted minus geometric SOFA','apparent minus geometric','five linear minus 06A','fitted minus old reference','old reference minus SOFA']):
        out.append(group(key+'     '+('λ' if j==4 else 'λ  β' if j in (3,6) else 'λ  β  range'),tt,list(b[:,j].T)[:1 if j==4 else 2 if j in (3,6) else 3]))
    out.append(group('fitted geometric with +0.85″ restored    λ',tt,[b[:,2,0]+.85]))
    out.append(group('retiming minus reference light effect    λ  β',tt,lt.T[:2]))
    out.append(group('nutation controls    06A  polynomial five minus 06A  full B minus 06A',tt,[ref[:,8],pos('nut5')[:,0]-y[:,0]+b[:,4,0],pos('nutB')[:,0]-y[:,0]+b[:,4,0]]))
    out.append(group('TDB−TT seconds  retarded minus geometric km',tt,[ref[:,7],ref[:,6]]))
    out.append(group('phase    ΔT seconds  Sun-only seconds',ph[:,1],[ph[:,1]*86400-ph[:,0]+64,sun]))
    return '\n\n'.join(out)
def moderns():
    out=[]
    z=read('budget.bin',24).reshape(-1,8,3)
    for k,y in [('geometric',z[:,2])]+[(v,pos(v)) for v in ['base','LT','fitLT','G11','Q608']]:
        out.append(group(k+'   λ  β  range',tt,y.T,modern,False)+'\n'+blocks(tt,y.T,[2020,2031],False))
    return '\n\n'.join(out)
names=[v for v in variants if Path(v+'.ns').exists()]
assert len(names)==44
cost=np.array([[size(v),speed(v)] for v in names])
results=[];detail=[]
for v in names:
    body,metrics=part(v)
    results.append(metrics)
    detail.append(body)
results=np.array(results)
ratio=np.max(cost/cost[0],axis=1)
# Ignore roundoff between the two identical rotation implementations.
quality=np.round(results[:,3],7)
def pareto(a):return ['●' if not np.any(np.all(a<=r,axis=1)&np.any(a<r,axis=1)) else '' for r in a]
flags=pareto(np.column_stack((cost,quality)))
front=pareto(np.column_stack((ratio,quality)))
table=['| Model | Front | Core B | ns | Cost × | λ″ | β″ | km | Joint″ | Phase s | Moon s | Sign s | Rise s | WGS s |',
       '|:--|:--:|'+'--:|'*12]
for i in np.argsort(ratio):
    v=names[i]
    name=f'**{v}**' if v in ('base','Q608','A80') else v
    mark='★' if front[i] else flags[i]
    table.append(f'| {name} | {mark} | {cost[i,0]:.0f} | {cost[i,1]:.1f} | {ratio[i]:.3f} | '+' | '.join(f'{r:.4f}' if r<1 else f'{r:.3f}' for r in results[i])+' |')
    print(v,mark,ratio[i],quality[i])
best=np.argmin(np.where(ratio<=2,quality,np.inf))
print('Best in this run:',names[best])
out=Path('parts')
out.mkdir(exist_ok=True)
for k,s in [('table','\n'.join(table)),('hours',hourly()),('budget',fold('Error components and reference conventions',budget())),('recent',fold('Centuries 1700–2300 and a separate 2020–2031 window',moderns())),('details','\n'.join(detail))]:
    (out/k).write_text(s)
