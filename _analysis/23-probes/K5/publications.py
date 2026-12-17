"""Join the published rows to the new API run and the independent TT roots."""
import bisect, csv, datetime, os, subprocess, sys
from pathlib import Path
from collections import defaultdict
import numpy as np

P = Path(__file__).resolve().parents[1]
S = Path(os.environ["S"])
O = S/'K/K5'
day = 86400
epoch = datetime.datetime(2000,1,1,12)
def show(key,x,dates):
    x=np.asarray(x)
    i=np.argmax(abs(x))
    print(key,len(x),'%.7g %.7g %.7g'%(x.mean(),np.mean(x*x)**.5,x[i]),dates[i],flush=True)

def probe(mode,rows):
    rows=list(rows)
    data=''.join(f'{a} {b}\n' for a,b in rows)
    out=subprocess.check_output([O/'probe',mode],input=data.encode())
    return np.fromstring(out,sep=' ').reshape(len(rows),-1)

# Reference TT and reference UT on the same rotation model, for each phase/season.
groups=defaultdict(list)
for path in sorted(O.glob('walk[0-9].txt')):
    with path.open() as f:
        for line in f:
            if line[0] not in '01':continue
            r=line.split()
            if r[0]=='1' and int(r[1])%3:continue
            groups[int(r[0])].append(((float(r[4])-2451545)*day,float(r[12])))
def nearest(index,t):
    g=groups[index]
    j=bisect.bisect_left(g,(t-day,))
    assert abs(g[j][0]-t)<day
    return g[j]
groups={k:sorted(v) for k,v in groups.items()}
rows=list(csv.DictReader((O/'B/events.csv').open()))
sys.path.insert(0,str(P/'B'))
from fetch import PLACES
del sys.modules['fetch']
sys.path.pop(0)
sites=[r for r in rows if r['site']]
payload=''.join(f"{r['ours']} {PLACES[r['site']][1]} {PLACES[r['site']][0]} {int(r['event'].startswith('Sun'))}\n" for r in sites)
offset=np.fromstring(subprocess.check_output([O/'almanac',S.parent/'de441/de441_rec125225_182977.bin'],input=payload.encode()),sep=' ')
show('USNO rise/set DE',offset+[float(r['residual']) for r in sites],[r['usno'] for r in sites])
clock=np.load(S/'W4/usno.npy')
v=probe('clock',clock[:,:2])
for i,key in enumerate(['GMST','LMST','GAST','LAST']):
    show(key,(v[:,i]-clock[:,i+2]+day/2)%day-day/2,clock[:,0])
c04=np.loadtxt(S/'W4/c04.txt')
v=probe('c04',zip((c04[:,4]-51544.5)*day+64,c04[:,7]))
for lo,hi in [(1962,1971),(1972,1999),(2000,2019),(2020,2026)]:
    mask=(c04[:,0]>=lo)&(c04[:,0]<=hi)
    show('C04 '+str(lo),v[mask,4],c04[mask,4])
for tag in ['phase','season','rise/set','new']:
    data=[]
    for r in rows:
        moon=r['event'] in ['New Moon','First Quarter','Full Moon','Last Quarter']
        if tag=='new':
            if r['event']!='New Moon': continue
        elif tag!=('rise/set' if r['site'] else 'phase' if moon else 'season'):continue
        err=float(r['residual'])
        t=float(r['ours'])-64
        ref=nearest(int(not moon),t)[1] if not r['site'] else t
        data.append((int(r['usno'][:4]),err,err+ref-t,r['usno']))
    for lo,hi in [(1700,2100),(1700,1899),(1900,1999),(2000,2055),(2056,2100),(2100,2100)]:
        g=[r for r in data if lo<=r[0]<=hi]
        if not g:continue
        for j in range(1,2+int(tag!='rise/set')):
            show(f'USNO {tag} {lo}-{hi} {j}',[r[j] for r in g],[r[3] for r in g])
    print('USNO same minute',tag,len(data),sum(-30<=r[1]<30 for r in data))

# NAOJ printed TT terms, and D's separate annual tables.
grid=np.loadtxt(O/'seasons.dat')
terms=[r.split('\t') for r in (S/'W4/terms.tsv').read_text().splitlines()]
assert len(grid)==len(terms)+1
v=grid[:-1,1]+grid[:-1,2]-np.array([float(r[1]) for r in terms])
assert max(abs(v))<31
for label,x in [('terms',v),('terms-de',v-grid[:-1,3])]:show(label,x,[r[0] for r in terms])
ours=defaultdict(list)
ut_by_tt={}
for y,b,k,u,dt in np.loadtxt(O/'ours.txt'):
    ours[int(y),int(b),int(k)].append(u+dt)
    ut_by_tt[u+dt]=u
ids='Moon Mercury Venus Earth Mars Jupiter Saturn Uranus Neptune Pluto'.split()
kinds=['Conjunction','Eastern Quadrature','Opposition','Western Quadrature','Inferior Conjunction','Superior Conjunction']
planet_roots={}
for row in np.loadtxt(O/'relative-de.txt'):
    planet_roots[int(row[2])]=((row[4]-2451545)*day,row[12])
by_kind=defaultdict(list)
for i,(_,b,k,ut,dt) in enumerate(np.loadtxt(O/'relative.txt'),1):
    ref,reference_ut=planet_roots[i]
    assert abs(ref-(ut+dt))<12
    by_kind[int(b),int(k)].append((ref,reference_ut))
data=defaultdict(list)
for name in ['TT','UT','pluto']:
    for r in csv.DictReader((S/f'D/{name}.tsv').open(),delimiter='\t'):
        y=int(r['date'][:-6])
        b=ids.index(r.get('body','Pluto'))
        t=float(r.get('naoj_s') or r['naoj_ut_s'])+float(r['naoj_dt_s'])
        if b:
            k=kinds.index(r['event'])
            events=by_kind[b,k]
            i=bisect.bisect_left(events,(t-day,))
            ref,ref_ut=events[i]
        else:
            k=10+['New Moon','First Quarter','Full Moon','Last Quarter'].index(r['event'])
            ref,ref_ut=nearest(0,t)
        u=min(ours[y,b,k],key=lambda q:abs(q-t))
        assert abs(u-t)<1800 and abs(ref-t)<1800
        if name=='UT':
            api_ut=ut_by_tt[u]
            printed=float(r['naoj_s'])
            data['moon UT' if not b else 'planet UT'].append((api_ut-printed,ref_ut-printed,api_ut-ref_ut,r['date']))
            continue
        data['moon' if not b else 'planet' if b<9 else 'pluto'].append((u-t,ref-t,u-ref,r['date']))
for name,g in data.items():
    for i in range(3):show('NAOJ '+name+' '+str(i),[r[i] for r in g],[r[3] for r in g])

# IAE, with all rows including known anomalies. Compare DE on the same model clock.
for group in ['True','sun','moon']:
    rows=[r.split() for r in (S/f'W4/{group}.tsv').read_text().splitlines()]
    pos=1 if group=='True' else 3
    dates=[r[pos]+' '+r[pos+1] for r in rows]
    printed=np.array([(datetime.datetime.fromisoformat(d)-epoch).total_seconds()+64-19800 for d in dates])
    if group=='True':
        v=probe('ayan',zip(printed,np.zeros(len(rows))))[:,0]-[float(r[3]) for r in rows]
        ok=np.array([r[0]!='2026' or r[1]<'2027-02-13' for r in rows])
        show('IAE true',v,dates)
        show('IAE true screened',v[ok],np.array(dates)[ok])
    else:
        api=probe(group,zip(printed-(6 if group=='moon' else 14)*day,[r[5] for r in rows]))
        mask=np.array([r[6]!='99' for r in rows])
        # The IAE footer times are printed to 0.1 minute. Code 99 marks an illegible cell.
        de=api[:,0]-printed-api[:,5]
        show('IAE '+group+' readable', (api[:,0]-printed)[mask],np.array(dates)[mask])
        show('IAE '+group+' readable DE',de[mask],np.array(dates)[mask])
        mask &= abs(de)<60
        for label,x in [('api',api[:,0]-printed),('DE',api[:,0]-printed-api[:,5]),('TT',api[:,5])]:
            show('IAE '+group+' '+label,x,dates)
            show('IAE '+group+' '+label+' screened',x[mask],np.array(dates)[mask])

# Reuse W3's unmodified input parsers and physical geometry, without its obsolete
# internal classifier diagnostic. Never request data or write in W3.
sys.path.insert(0,str(P/'W3'))
import compare as c
events=defaultdict(dict)
for line in (O/'after.api').read_text().splitlines():
    body,jd,kind,delta,_=line.split()
    events[c.key(body,float(jd))].update(m=kind,mt=float(jd),delta=float(delta))
for k,fields in c.nasa():events[k].update(fields)
for k,fields in c.japan(True):events[k].update(fields)
for body in 'SL':
    raw=[s.split() for s in (S/'W3/ref').read_text().splitlines() if s[0]==body and s.split(None,3)[2]=='0']
    values=np.array([r[4:] for r in raw],float).reshape(len(raw),-1,7)
    kinds=(c.solar(c.interpolate(values)) if body=='S' else c.lunar(values[:,0,:]))[0]
    for r,kind in zip(raw,kinds):
        e=events[body,int(r[1])]
        e.update(d=str(kind),ref=float(r[3]))
        e['date']=c.date(e.get('td',e['ref']))
        e['year']=int(e['date'][:-6])
    for key in ['d','n','j']:
        g=[e for (b,k),e in events.items() if b==body and 'ref' in e and
           (('j' in e or e['ref']<=c.jd(3000)) if key=='j' else (e['year']>=-1999 and k<=12372))]
        pairs=[e for e in g if 'm' in e and e.get(key,'-')!='-']
        print('kinds',body,key,len(pairs),sum(e.get(key,'-')!='-' for e in g)-len(pairs),
              sum('m' in e for e in g)-len(pairs),sum(e['m']!=e[key] for e in pairs))
        def residual(e,api):
            a=e['mt'] if api else e['ref']
            if key=='j':return (a-e['ut'])*day-e['delta']
            return (a-e['ref' if key=='d' else 'td'])*day
        for mode in ([True] if key=='d' else [True,False]):
            for tag,group in [('all',pairs),('modern',[e for e in pairs if 1900<=e['year']<=2100])]:
                show(body+key+str(mode)+tag,[residual(e,mode) for e in group],[e['date'] for e in group])
