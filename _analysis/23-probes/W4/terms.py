"""Join a full, independent enumeration to the cached NAOJ years. No HTTP."""
from collections import Counter
import html
import hashlib
import json
import re
import sys
import numpy as np
from stats import W,manifest,table,D

def seconds(year,month=1,day=1,hour=0,minute=0):
    # Julian before the reform. Astronomical year numbers, including zero.
    a=(14-month)//12
    y=year+4800-a
    m=month+12*a-3
    jdn=365*y+y//4+(153*m+2)//5+day
    jdn+=y//400-y//100-32045 if (year,month,day)>=(1582,10,15) else -32083
    return (jdn-2451545)*D-43200+hour*3600+minute*60

assert seconds(2000,1,1,12)==0 and seconds(1582,10,15)-seconds(1582,10,4)==D
assert seconds(1)-seconds(0)==366*D

def read(f):
    y=int(f.stem[4:])
    s=f.read_text()
    assert re.search(fr'Celestial Phenomena in\s+{y}</h3>',s)
    assert 'LST:UT+0<sup>h</sup>' in s and '&Delta;T = 0.0<sup>s</sup> (Input)' in s
    for name,val in [('coord',1),('dtm',99),('jg',2)]:
        options=s.split(f'name="{name}"')[1].split('</select>')[0]
        assert f'selected="selected" value="{val}"' in options
    for row in s.split('<tr><td>')[1:]:
        data=[html.unescape(v).strip() for v in re.findall(r'<td>(.*?)</td>','<td>'+row)]
        date,time,body,event,ref,note=data
        assert body=='Sun' and event=='24 Solar Terms' and not ref
        angle=int(re.search(r'λ =\s*(\d+)°',note)[1])
        year,month,day=map(int,date.rsplit('-',2))
        h,m=map(int,time.split(':'))
        assert year==y and (0<=h<24 or (h,m)==(24,0))
        yield y,seconds(y,month,day,h,m),angle,f'{date} {time} {angle}°'

def main(preview):
    files=sorted(W.glob('term*.html'),key=lambda f:int(f.stem[4:]))
    if not preview:
        assert [int(f.stem[4:]) for f in files]==list(range(-2001,3000))
        manifest('NAOJ',files)
    grid=np.loadtxt(W/'seasons.dat')
    target,ut,delta,de=grid.T
    tt=ut+delta
    assert np.all(np.diff(target)%360==15) and np.all((np.diff(tt)>14*D)&(np.diff(tt)<17*D))
    assert seconds(-2001)<tt[0]<seconds(-2000) and seconds(3000)<tt[-1]<seconds(3001)
    records=[row for f in files for row in read(f)]
    print('annual counts',Counter(Counter(r[0] for r in records).values()))
    print('outside lower edge',sum(r[1]<tt[0]-D for r in records))
    records=[r for r in records if r[1]>tt[0]-D]
    yr,ts,angles,dates=map(np.array,zip(*records))
    jj=np.searchsorted(tt,ts-D)
    assert np.all(jj<len(grid)) and np.all(np.diff(jj)>0)
    assert np.all(angles==target[jj]) and np.all(abs(tt[jj]-ts)<D)
    if not preview:
        assert (jj==np.arange(len(grid)-1)).all()
    print(len(files),'years',len(ts),'rows',records[0],records[-1],sum('24:00' in v for v in dates))
    v=tt[jj]-ts
    # MDC TT - NAOJ, MDC TT - DE, DE TT - NAOJ
    lines=[]
    spans=[(-2001,-1501)]+[(lo,lo+499) for lo in range(-1500,3000,500)]+[(1900,2100),(-2001,2999)]
    for name,vec in [('NAOJ',v),('DE',de[jj]),('DE−NAOJ',v-de[jj])]:
        for lo,hi in spans:
            k=(yr>=lo)&(yr<=hi)
            if np.any(k):
                lines.append(table(name+f' {lo}…{hi}',vec[k],dates[k],30))
        print(lines[-1])
    byangle=[table(f'{a}°',v[angles==a],dates[angles==a],30) for a in range(0,360,15)]
    for name,data in [('terms',lines),('angles',byangle)]:
        (W/(name+'.md')).write_text('\n'.join(data))
    with (W/'terms.tsv').open('w') as f:
        for i,j in enumerate(jj):
            print(dates[i],ts[i],ut[j],delta[j],v[i],de[j],sep='\t',file=f)
    print('modern',lines[10])
    print('minutes',Counter(np.floor((v+30)/60).astype(int)).most_common(10))
    print('boundaries',grid[0],grid[-1])
    # Read D's already-cached default clock, without issuing any UT requests.
    clock={}
    for y in sorted(set(range(-2000,2951,50))|set(range(1900,2101))):
        path=W.parent/'D'/f'ut{y}.html'
        info=json.loads(path.with_suffix('.json').read_bytes())
        assert info['sha256']==hashlib.sha256(path.read_bytes()).hexdigest()
        text=path.read_text()
        clock[y]=float(re.search(r'&Delta;T =\s*([-\d.]+)<sup>s</sup>',text)[1])
    shift=np.array([clock.get(y,np.nan) for y in yr])-delta[jj]
    lines=[]
    for lo,hi in spans+[(2026,2026),(2100,2100)]:
        k=(yr>=lo)&(yr<=hi)&np.isfinite(shift)
        if np.any(k):
            label=str(lo) if lo==hi else f'{max(lo,-2000)}…{min(hi,2950)}'
            lines.append(table(label,shift[k],dates[k]))
    (W/'term_clock.md').write_text('\n'.join(lines))

if __name__=='__main__':main('--preview' in sys.argv)
