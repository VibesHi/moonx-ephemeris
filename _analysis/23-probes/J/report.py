"""Regenerate J tables from the scratch measurements."""
from pathlib import Path
import numpy as np
import os,re
T=Path(os.environ['T'])
here=Path(__file__).resolve().parent
builds=['today','candidate','small']
heads=['Today','Candidate','Fallback']
arc=648000/np.pi
def read(name,n):return np.memmap(T/name,float,'r').reshape(-1,n)
def rows(name,n):return [read(b+'/'+name,n) for b in builds]
pos=rows('positions',42)
ref=read('ref',27)[8:-8]
controls=read('controls',21)
tt=np.arange(len(ref))-1460970.
assert np.array_equal(pos[1][:,6:40],pos[2][:,6:40])
assert np.max(abs(controls[:,-2:]-pos[1][:,6:8]))<1e-7
def year(y):
    d=np.datetime64(f'{y:05d}-01-01' if y<0 else f'{y:04d}-01-01')
    return int((d-np.datetime64('2000-01-01')).astype(int))-.5
def cuts(t,span):
    bounds=list(range(-2000,3001,span))+[3001]
    if span==500:bounds.remove(3000)
    idx=np.searchsorted(t,[year(y) for y in bounds])
    yield 'all',slice(None)
    for y,a,b in zip(bounds,idx,idx[1:]):
        if b>a:yield str(y),slice(a,b)
def measure(t,x):
    i=np.argmax(abs(x))
    return len(x),np.mean(x),np.sqrt(np.mean(x*x)),x[i],2451545+t[i]
def fmt(t,x):
    n,m,r,w,j=measure(t,x)
    return f'{m:+.5g} / {r:.6g} / {w:+.6g} @ {j:.7f}'.rstrip('0').rstrip('.')
def summary(t,x):
    n,m,r,w,j=measure(t,x)
    return f'{r:.5g} / {abs(w):.5g}'
def table(header,body):
    def line(v):return '| '+' | '.join(map(str,v))+' |'
    return '\n'.join([line(header),line(['---']*len(header)),*map(line,body)])
def series(title,t,labels,cols,span=500):
    text=[title+'    '+'    '.join(labels)]
    for y,sl in cuts(t,span):
        text.append(f'{y:>5} {len(t[sl]):>8}    '+'    '.join(fmt(t[sl],c[sl]) for c in cols))
    return '\n'.join(text)
def block(title,parts):
    return '<details>\n<summary>'+title+'</summary>\n\n~~~text\n'+'\n\n'.join(parts)+'\n~~~\n\n</details>'
def timer():
    allweb={}
    for i in range(1,4):
        for line in (T/f'web.{i}').read_text().splitlines():
            b,*v=line.split(',')
            allweb.setdefault(b,[]).append(list(map(float,v)))
    names=['Native text B','Native constants B','Native total B','WASM core B']
    apis=['SunEcliptic','MoonEcliptic','NextPhaseAfter','SunRiseSet','MoonRiseSet']
    names += [p+' mdc'+s for p in ['Native','Node'] for s in apis]
    values=[]
    for b in builds:
        p=T/b
        sec=(p/'sections').read_text()
        size=[sum(map(int,re.findall('Section __'+key+r': (\d+)',sec))) for key in ['text','const']]
        size+=[sum(size),(p/'tests/.build/wasm_split/core_alone.wasm').stat().st_size]
        assert 'split: OK' in (p/'split.log').read_text()
        assert len(allweb[b])==3 and len(list(p.glob('libmdc.*.so')))==2
        native=[list(map(float,(p/f'bench.{i}').read_text().split(',')[1:6])) for i in range(1,4)]
        extra=[dict(line.split() for line in (p/f'search.{i}').read_text().splitlines()) for i in range(1,4)]
        values.append([*size,*np.median(native,axis=0),*np.median(allweb[b],axis=0),
                       *np.median([list(map(float,v.values())) for v in extra],axis=0)])
    names+=['mdc'+k for k in extra[0]]
    def cost(label,row):
        a,b,c=row
        return [label,f'{a:,.0f}',f'{b:,.0f} ({b/a:.3f}×)',f'{c:,.0f} ({c/a:.3f}×)']
    a=[cost(label,row) for label,row in zip(names,np.array(values).T)]
    return [table(['Measure',*heads],part) for part in [a[:14],a[14:]]]
def comparison(title,t,cols):
    return [title,f'{len(t):,}',*[summary(t,c) for c in cols]]
def wrap(a):return (a+np.pi)%(2*np.pi)-np.pi
positions=[]
for i,what in enumerate(['Sun λ ″','Sun β ″','Sun km','Moon λ ″','Moon β ″','Moon km']):
    positions.append(comparison(what,tt,[p[:,i] for p in pos]))
pdetail=[]
for i,name in [(0,'Sun'),(3,'Moon')]:
    pdetail.append(block(name+' by Gregorian century',
        [series(h,tt,['λ ″','β ″','km'],[p[:,j] for j in range(i,i+3)],100) for h,p in zip(heads,pos)]))
events=[];detail=[];solver=[];exposure=[]
for k,what in [(0,'Principal phases'),(5,'Odd octants'),(2,'Sun 30°'),(1,'Moon 30°'),(4,'Sun'),(3,'Moon')]:
    e=read(f'events{k}',4)
    a=rows(f'answer{k}',5)
    assert all(len(x)==len(e) for x in a)
    t=e[:,1]
    if k in (3,4):
        sections=[(what+'rise',e[:,2]==0),(what+'set',e[:,2]==1)]
    else:
        sections=[(what,slice(None))]
    if k==2:sections.append(('Seasons',e[:,2]%3==0))
    for label,q in sections:
        events.append(comparison(label,t[q],[x[q,0] for x in a]))
        exposure.append([label,len(t[q]),int(np.sum(a[0][q,3]==0))])
        detail.append(series(label,t[q],heads,[x[q,0] for x in a]))
        solver.append(series(label,t[q],heads,[x[q,1] for x in a]))
    if k in (0,5):
        for j in range(4):
            q=e[:,2]==j
            detail.append(series(f'{90*j+(45 if k==5 else 0)}° phase',t[q],heads,[x[q,0] for x in a]))
    if k==2:
        for j in range(4):
            q=e[:,2]==3*j
            detail.append(series(f'{90*j}° Sun',t[q],heads,[x[q,0] for x in a]))
    assert all(np.max(abs(x[:,1]))<.00012 for x in a[1:])
    assert all(np.max(abs(x[:,2]))<.00016 for x in a)
lun=rows('lunardays',4)
for label,i,q in [('Lunar-day API',1,slice(None)),('Separate new moon',2,lun[0][:,3]==0),('Separate moonrise',2,lun[0][:,3]==1)]:
    t=lun[0][q,0]
    events.append(comparison(label,t,[x[q,i] for x in lun]))
    detail.append(series(label,t,heads,[x[q,i] for x in lun]))
closure=rows('closure',6)
for i,label in enumerate(['Moon target','Sun sidereal','Moon sidereal','Sun constellation','Moon constellation'],1):
    solver.append(series(label+' ″',closure[0][:,0],heads,[x[:,i] for x in closure]))
for name in ['solar','lunar']:
    sol=read('candidate/'+name+'.peak',2)
    solver.append(series(name+' peak, s',sol[:,0],['candidate'],[sol[:,1]]))
orientation=read('candidate/orientation',3)
solver.append(series('FW and horizon checks',tt,['max matrix error','GAST ″','GAST with 06A inputs ″'],orientation.T))
ps=[]
for i,n in enumerate(['C720 λ','C720 λ before nutation','C720 λ + shared','C720 β','C720 km']):
    ps.append(series(n,tt,[''],[controls[:,i]]))
nut=[series('Linear 5',tt,['Δψ','Δε'],[pos[0][:,6],pos[0][:,7]]),
     series('Linear 77',tt,['Δψ','Δε'],[(ref[:,i+19]-ref[:,i])*arc for i in (6,7)])]
for i,n in enumerate([5,12,24,30,34,40,50,77]):
    nut.append(series(f'Polynomial {n}',tt,['Δψ','Δε'],[controls[:,5+2*i],controls[:,6+2*i]]))
p=pos[1];b=pos[0]
frame=[series('Lahiri error ″',tt,['today','shared','change'],[b[:,8],p[:,8],p[:,8]-b[:,8]])]
starts=wrap(p[:,9:22]-b[:,9:22])*arc
meanstarts=starts-(p[:,8]-b[:,8])[:,None]
for i in range(13):
    frame.append(series(f'Boundary {i} change ″',tt,['frame only','frame + nutation'],[meanstarts[:,i],starts[:,i]]))
for j,label in enumerate(['Sun','Moon']):
    diff=p[:,22+j]!=b[:,22+j]
    frame.append(series(label+' classification changed',tt,['0/1'],[diff.astype(float)]))
    frame.append('Changed JD TT    '+' '.join(str(int(v+2451545)) for v in tt[diff]))
planet=[];pd=[]
for i,label in enumerate('Mercury Venus Mars Jupiter Saturn Uranus Neptune Pluto'.split()):
    h=24+2*i
    old=b[:,h];new=p[:,h]
    fw=new+b[:,8]-p[:,8]
    alt=old+p[:,8]-b[:,8]
    planet.append(comparison(label,tt,[old,alt,fw,new]))
    pd.append(series(label+' λ ″',tt,['today','old frame + shared','FW + linear','FW + shared'],[old,alt,fw,new]))
    pd.append(series(label+' β ″',tt,['today','FW'],[b[:,h+1],p[:,h+1]]))
ch=[np.loadtxt(T/id/'chiron.res') for id in builds]
assert np.array_equal(ch[1][:,13],ch[2][:,13])
tch=ch[0][:,0]-2451545.
pd.append(series('Chiron λ ″',tch,['today','FW + shared','shared vs Q45'],[ch[0][:,13]/1000,ch[1][:,13]/1000,ch[1][:,10]/1000],100))
pd.append(series('Chiron β ″',tch,['today','FW + shared'],[ch[0][:,14]/1000,ch[1][:,14]/1000],100))
clock=[series('Clock in seconds',tt,['ΔT','TT inversion'],[p[:,41],p[:,40]])]
parts={
    'ACCURACY':table(['RMS / largest absolute error','N',*heads],positions+events),
    'PLANETS':table(['λ ″, RMS / largest absolute error','N','Today','Old frame + shared','FW + linear','FW + shared'],planet),
    'EXPOSURE':table(['Reference event','Total','Internal starts'],exposure),
    'DAILY':'\n\n'.join(pdetail),
    'DETAIL':block('Events by era, including the phase kinds and individual seasons',detail),
    'SOLVER':block('Residuals at returned roots and additional search checks',solver),
    'PS':block('PS C720 controls',ps),
    'NUT':block('Nutation against 06A in arcseconds',nut),
    'FRAME':block('Ayanamsa and all 13 constellation boundaries',frame),
    'PD':block('Planetary residuals by era and the Chiron check',pd),
    'CLOCK':block('Clock model and inversion by era',clock),
    'CH0':summary(tch,ch[0][:,13]/1000),'CH1':summary(tch,ch[1][:,13]/1000),
    'CH2':summary(tch,ch[1][:,10]/1000),'CHN':f'{len(tch):,}'}
parts['BUDGET'],parts['OTHER']=timer()
parts['LINEAR']=' | '.join(f'{np.sqrt(np.mean(((ref[:,i+19]-ref[:,i])*arc)**2)):.6f}' for i in (6,7))
doc=(here/'report.md.in').read_text()
for k,v in parts.items():doc=doc.replace('{{'+k+'}}',v)
assert '{{' not in doc
print(doc.rstrip())
