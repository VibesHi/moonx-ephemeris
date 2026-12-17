"""Reproduce the numeric report tables. All dates in the main joins are TT."""
from compare import read, kinds, W, A
import math, json, hashlib, sys
from collections import Counter

def table(header, rows):
    def line(values):
        return '| '+' | '.join(map(str,values))+' |'
    return '\n'.join([line(header),line(['---']+['---:']*(len(header)-1))]+[line(x) for x in rows])


def eras(rows):
    for lo in range(-2000,3000,500):
        subset=[e for e in rows if lo<=e['y']<lo+500]
        yield f"{max(lo,min(e['y'] for e in subset))}…{lo+499}",subset
    if any(e['y']<-2000 for e in rows):
        yield '−2001 tail',[e for e in rows if e['y']<-2000]
    if any(e['y']==3000 for e in rows):
        yield '3000',[e for e in rows if e['y']==3000]
    yield '**All**', rows
    yield '1900…2099',[e for e in rows if 1900<=e['y']<2100]


def census(rows,s):
    body=rows[0]['body']
    def counts(group):
        a,b=Counter(e[s] for e in group),Counter(e['m'] for e in group)
        paired=[e for e in group if '-' not in (e['m'],e[s])]
        end=sum(e['y']==3000 and e['m']=='-' and e[s]!='-' for e in group)
        return [' / '.join(str(c[t]) for t in kinds[body]) for c in (a,b)]+[
            len(paired), len(group)-a['-']-len(paired)-end, len(group)-b['-']-len(paired),
            sum(e['m']!=e[s] for e in paired), end]
    return table(['Years',s.upper()+' · '+'/'.join(kinds[body]),'M · '+'/'.join(kinds[body]),
                  'Paired','Miss','Extra','Kind','Past end'],
                 [[label,*counts(g)] for label,g in eras(rows)])


def stats(rows,fn):
    data=[(fn(e),e['date']) for e in rows if fn(e) is not None]
    if not data: return ['0','—','—','—']
    n=len(data)
    worst,dt=max(data,key=lambda d:abs(d[0]))
    return [n,f'{sum(x for x,_ in data)/n:+.2f}',f'{math.sqrt(sum(x*x for x,_ in data)/n):.2f}',f'{worst:+.2f} ({dt})']


def two(rows,name1,first,name2,second):
    header=['Years','N',name1+' mean','RMS','Worst','N',name2+' mean','RMS','Worst']
    return table(header,[[label,*stats(g,first),*stats(g,second)] for label,g in eras(rows)])


def residual(a,b):
    return lambda e: (e[a]-e[b])*86400 if a in e and b in e else None


def matrix(rows,s):
    labels=kinds[rows[0]['body']]+'-'
    return table([s.upper()+' ↓ / M →',*labels],[[u,*[sum(e[s]==u and e['m']==v for e in rows)
                if (u,v)!=('-','-') else '—' for v in labels]] for u in labels])


def cases(rows):
    body=rows[0]['body']
    out=[]
    for e in rows:
        m,j,d,alt=[e[k] for k in ('m','j','d','aj')]
        if len({m,j,d,alt})==1: continue
        if body=='L':
            if '-' in (m,j,d,alt): label,i='Pen',0
            elif 'T' in (m,j,d,alt): label,i='Full',2
            else: label,i='Umb',1
            if j!=alt: why='Residual'
            elif m!=d and j==d: why='Position' if d==e['i'] else 'Radius'
            elif m!=d: why='Position + shadow' if d==e['i'] else 'Radius + shadow'
            else: why='Shadow'
        else:
            if '-' in (m,j,d,alt): label,i='Pen',0
            elif 'P' in (m,j,d,alt): label,i='Core',1
            elif 'T' in (m,j,d,alt): label,i='End',2
            else: label,i='Max',3
            if j!=alt:
                why='Exit' if j=='T' and alt=='H' and e['ajx'][7]>0 else 'Residual'
            elif m!=d:
                why='Shape' if e['f']==d else 'Position'
                if d!=j: why+=' + limb'
            elif e['a']!=alt: why='Centre'
            else: why='Limb'
        fmt=lambda x:f'{x:+.3f}'
        v=fmt(e['ajx'][i])
        if why=='Exit': v=fmt(e['ajx'][7])+' / '+fmt(e['ajx'][8])
        out.append([e['date'],m,e['n'],j,d,alt,label,fmt(e['dx'][i]),v,why])
    return table(['TT date','M','N','J','D','J★','Test','D km','J★ km','Cause'],out)


def manifest():
    rows=[]
    for path in sorted(W.glob('*.json')):
        m=json.loads(path.read_text())
        data=path.with_suffix('').read_bytes()
        assert len(data)==m['size'] and hashlib.sha256(data).hexdigest()==m['sha256']
        rows.append([path.stem,m['date'],str(m['size']),m['sha256'],m['url']])
    return '\n'.join(['file\tfetched_UTC\tbytes\tsha256\tURL']+['\t'.join(r) for r in rows])+'\n'


def main():
    events=read('partial' in sys.argv)
    def save(name,t):
        (W/(name+'.md')).write_text(t+'\n')
    for b in 'SL':
        allrows=[e for e in events if e['body']==b]
        rows=[e for e in allrows if -1999<=e['y']<=3000]
        jrows=[e for e in allrows if e['y']<3000]
        for s,group in [('n',rows),('j',jrows),('d',rows)]:
            save(b+s,census(group,s)+'\n\n'+matrix(group,s))
        save(b+'cases',cases(jrows))
        save(b+'time',two(rows,'M−N',residual('mt','td'),'M−R',residual('mt','r')))
        save(b+'ref',two(rows,'N−R',residual('td','r'),'M−G',residual('mt','gt')))
        def correction(e):
            return e['ndt']-e['dt'] if 'ndt' in e and 'dt' in e else None
        save(b+'clock',two(rows,'ΔT N−M',correction,
                            'M−N UT',lambda e:(e['mt']-e['td'])*86400+correction(e) if correction(e) is not None else None))
        save(b+'jclock',two(jrows,'M−J UT',lambda e:(e['mt']-e['ut'])*86400-e['dt'] if 'ut' in e and 'mt' in e else None,
                            'M−R TT',lambda e:(e['mt']-e['r'])*86400 if 'ut' in e and 'mt' in e else None))
        save(b+'gamma',two(rows,'M−N',lambda e:(e['mg']-abs(e['gamma']))*A if 'gamma' in e else None,
                            'R−N',lambda e:(abs(e['g'])-abs(e['gamma']))*A if 'gamma' in e else None))
        if b=='L':
            save('mag',two(rows,'Pen',lambda e:e['dx'][0]/e['dx'][3]*1e4-e['mag']*1e4 if 'mag' in e else None,
                          'Umb',lambda e:e['dx'][1]/e['dx'][3]*1e4-e['umag']*1e4 if 'mag' in e else None))
        print(b,Counter(e['j'] for e in jrows))
        for s,t in [('m','n'),('m','j'),('m','d'),('j','aj'),('n','d')]:
            group=jrows if s=='j' or t=='j' else rows
            print(s,t,Counter((e[s],e[t]) for e in group if e[s]!=e[t] and e['y']<3000))
    (W/'downloads.tsv').write_text(manifest())


if __name__=='__main__': main()
