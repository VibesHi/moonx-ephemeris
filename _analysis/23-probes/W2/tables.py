"""Convert the probes' sufficient statistics to Markdown and hash the inputs."""
from pathlib import Path
import collections
import hashlib
import math
import sys

out = Path(sys.argv[1])
areas=['<−1000','−1000…−1','0…999','1000…1699','1700…1899','1900…2100','≥2101','All']
values=collections.defaultdict(dict)
for source in ['h','r','dg','i','b']:
    f = out/(source+'.stats')
    if not f.exists():
        continue
    for line in f.read_text().splitlines():
        i,key,n,sm,sq,v,jd,where,x = line.split()
        values[key][int(i)]=(int(n),float(sm),float(sq),float(v),float(jd),where,float(x))


def date(jd):
    # Gregorian inverse, astronomical years. Round to the nearest second.
    count = round((jd+.5)*86400)
    day,sec = divmod(count,86400)
    a = day+32044
    b = (4*a+3)//146097
    c = a-146097*b//4
    d = (4*c+3)//1461
    e = c-1461*d//4
    m = (5*e+2)//153
    year = 100*b+d-4800+m//10
    return (('-' if year<0 else '')+f'{abs(year):04d}-{m+3-12*(m//10):02d}-{e-(153*m+2)//5+1:02d}'
            +f' {sec//3600:02d}:{(sec//60)%60:02d}:{sec%60:02d}')


def get(key,i=7):
    rows = values[key]
    if i!=7:
        return rows.get(i)
    peak=max(rows.values(),key=lambda x:abs(x[3]))
    return tuple(map(sum,list(zip(*rows.values()))[:3]))+peak[3:]


def row(key,i=7):
    n,sm,sq,v,jd,where,x=get(key,i)
    return [f'{n:,}',f'{sm/n:.5g}',f'{math.sqrt(sq/n):.5g}',f'{v:+.6g}',date(jd),
            where if where!='-' else '']


def table(header,rows):
    print('| '+' | '.join(header)+' |')
    print('|'+'---|'*len(header))
    for cells in rows:
        print('| '+' | '.join(map(str,cells))+' |')
    print()


def groups():
    # Key prefixes correspond to the comparison methods described in the report.
    yield 'Apparent equatorial directions and tilt in arcseconds', [
        a+'.'+q for a in ('H.eq','H.axes','H.true','R.eq','R.mean','R.true','R.poly','R.tilt')
        for q in ('x','arc','y','sep')]
    for axis in ['M','S']:
        for src in ['H','U','R']:
            keys=[src+'.'+axis+cut+'.'+q for cut in ('','.H','.Z','.V','.B','.D') for q in ('y','x','sep')]
            yield f'{src} · {"Moon" if axis=="M" else "Sun"} horizontal angles in arcseconds',keys
    yield 'Clock, rotation and Horizons controls', ['H.clock','R.rotation','H.from2.sep','H.checkM.sep',
        'H.checkS.sep']+['H.'+s+b for s in 'NSQCP' for b in 'MS']
    for src in ('H','R'):
        yield src+' · parallax in arcseconds', [src+'.'+q+'.'+c
            for q in ('linear','sphere','solar','linearH','sphereH','solarH','solarZ')
            for c in ('y','x','sep')]+[src+'.'+q+'.sep' for q in ('ball','ell','add')]
    for keys in [('H.pa','U.pa'),('R.pa','R.geom','R.geo','R.shift')]:
        yield 'Limb in degrees · '+', '.join(keys),[q+c for q in keys
            for c in ('','.H','.Z','.V','.B','.D','.A','.L','.O','.clear')]
    yield 'Display quantities', [s+'.'+k for s in ['H','R']
        for k in ('lit','lon','cycle','prec','same','fold','moon','sun')]+[
        'H.triangle','H.reverse','H.complement','R.retarded','R.range']
    yield 'Independent sector boundaries in seconds', ['D.edge','D.even','D.odd']+['D.k'+str(k) for k in range(8)]
    yield 'Almanac checks in seconds', ['G.edge','G.ut','G.clock','G.list','I.edge','I.list','G.newUT','G.ageUT']
    yield 'New moons and age', [s+'.'+k for s in 'DGI' for k in ('new','age','jump1','jump60')]+[
        'D.solver','D.self','B.move','B.seed']


def details():
    for title,keys in groups():
        print(f'<details><summary>{title}</summary>\n')
        rows=[]
        for key in keys:
            for i in [7,*range(7)]:
                if get(key,i):
                    rows.append([key,areas[i],*row(key,i)])
        table(['Measure','Era','N','Mean','RMS','Worst','TT at worst','Site or k'],rows)
        print('</details>\n')
    print('<details><summary>Counts by era</summary>\n')
    for s in 'DGI':
        for q in ['oct','miss']:
            rows=[]
            for i in [7,*range(7)]:
                a=get(s+'.'+q+'1',i)
                if a:
                    rows.append([areas[i],a[0]]+[int(get(s+'.'+q+str(t),i)[1]) for t in (1,10,60,600,3600)])
            table([s+'.'+q,'N','1 s','10 s','60 s','600 s','3600 s'],rows)
    keys=['H.oct','H.flip','R.oct','R.flip','D.branch','D.notZero','D.atWrong','D.before','D.after','B.changed']
    table(['Era',*keys],[[areas[i]]+[f'{int(get(k,i)[1])}/{get(k,i)[0]}' for k in keys] for i in [7,*range(7)]])
    print('</details>\n')


def manifest():
    entries=[]
    rows=[]
    for group,paths in [('GSFC',sorted(out.glob('na*.raw'),key=lambda f:int(f.stem[2:]))),
                        ('OPALE',[out/f'im{i}.raw' for i in range(-2001,2101)])]:
        assert len(paths)==(50 if group=='GSFC' else 4102)
        digest=hashlib.sha256()
        size=0
        for f in paths:
            raw=f.read_bytes()
            digest.update(raw)
            size+=len(raw)
            entries.append(f)
        rows.append([group,size,digest.hexdigest()])
    for name in ('index','imcap','geo301','geo10','rev','north301','north10','south301','south10',
                 'tropic301','tropic10','bgeo301','bgeo10','brev','bcancer301','bcancer10','bcapricorn301','bcapricorn10'):
        f=out/(name+'.raw')
        data=f.read_bytes()
        rows.append([name,len(data),hashlib.sha256(data).hexdigest()])
        entries.append(f)
    with (out/'sources.tsv').open('w') as log:
        for f in entries:
            url,t,status=f.with_suffix('.url').read_text().splitlines()
            assert status=='200'
            data=f.read_bytes()
            print(f.stem,t,url,len(data),hashlib.sha256(data).hexdigest(),sep='\t',file=log)
    data=(out/'sources.tsv').read_bytes()
    rows.append(['sources.tsv',len(data),hashlib.sha256(data).hexdigest()])
    table(['Input','Bytes','SHA-256'],rows)


if __name__=='__main__':
    what=sys.argv[2]
    if what=='details':
        details()
    elif what=='manifest':
        manifest()
    else:
        for key in sys.argv[2:]:
            print(key,*row(key),get(key)[-1],get(key)[3],get(key)[4],int(get(key)[1]))
