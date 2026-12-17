"""Re-solve D's entire planet inventory, retaining a seeded control flag."""
import csv, math, random, subprocess, sys
from pathlib import Path
from types import SimpleNamespace

out = Path(sys.argv[1])
ids = 'x Mercury Venus Earth Mars Jupiter Saturn Uranus Neptune Pluto'.split()
kinds = ['Conjunction','Eastern Quadrature','Opposition','Western Quadrature',
         'Inferior Conjunction','Superior Conjunction']
short = ['Conj','East','Opp','West','Inf','Sup']
rows = []
inputs = []
for file in ['TT.tsv','pluto.tsv']:
    with (out.parent/'D'/file).open() as f:
        for r in csv.DictReader(f, delimiter='\t'):
            b = r.get('body','Pluto')
            if b=='Moon':
                continue
            k = kinds.index(r['event'])
            stamp = float(r.get('naoj_s') or r['naoj_ut_s']) + float(r['naoj_dt_s'])
            engine = float(r['mdc_ut_s']) + 64
            diff = float(r.get('residual_s') or r['tt_residual_s'])
            assert abs(engine-64-stamp+float(r['mdc_dt_s'])-diff)<0.00005
            index = len(rows)
            rows.append(SimpleNamespace(i=index, date=r['date'], time=r['time'],
                        year=int(r['date'][:-6]), stamp=stamp, b=b, kind=short[k], gap=diff))
            inputs.append(f'{index} {ids.index(b)} {k if k<4 else 0} {int(k==4)} {engine}\n')
with (out/'pairs.txt').open('w') as f:
    subprocess.run([out/'timing', sys.argv[2]], input=''.join(inputs), text=True, stdout=f, check=True)
results = (out/'pairs.txt').read_text().splitlines()
assert len(results)==len(rows)==7402
for r, line in zip(rows, results):
    family,k,i,t,jd,lib,body,sun,rate,miss,check,hidden,ut,local = map(float,line.split())
    assert i==r.i and family==5 and abs(miss)<0.001
    r.jd,r.lib,r.nao,r.hidden = jd,lib,r.stamp-(jd-2451545)*86400,bool(hidden)
    assert abs(r.lib-r.nao-r.gap)<0.00006
    r.body,r.sun,r.rate,r.check=body,sun,rate,check
    r.predicted=(sun-body)*24/rate
    r.local=(sun-body)*24/local
    r.event=f'{r.date} {r.b} {r.kind}'
    r.closer=abs(r.lib)<abs(r.nao)
    r.L=abs(lib)<=30
    r.N=abs(r.nao)<=30
    r.big=abs(r.gap)>60

long=rows[:-37]
big=[r for r in long if r.big]
rest=[r for r in long if not r.big]
control=random.Random(230041).sample(rest,300)
assert len(big)==541 and not any(r.big for r in rows[-37:])
with (out/'decisions.tsv').open('w') as f:
    print('date time body type outlier control hidden JD_TT lib_ref_s NAOJ_ref_s rate_deg_d body_as Sun_as prediction_s'.replace(' ','\t'),file=f)
    sample={r.i for r in control}
    for r in rows:
        print(r.date,r.time,r.b,r.kind,int(r.big),int(r.i in sample),int(r.hidden),r.jd,
              r.lib,r.nao,r.rate,r.body,r.sun,r.predicted,sep='\t',file=f)

def rms(a):
    return math.sqrt(sum(x*x for x in a)/len(a))

def summary(rs,key):
    a=[getattr(r,key) for r in rs]
    i=max(range(len(a)),key=lambda i:abs(a[i]))
    return f'{sum(a)/len(a):+.2f} / {rms(a):.2f} / {a[i]:+.2f} @ {rs[i].event}'

def header():
    print('| Group | N | Library − R (s) | NAOJ − R (s) | Closer L / N | Within 30 s L / N |')
    print('|---|---:|---|---|---:|---:|')

def row(name,rs):
    if not rs: return
    n=len(rs)
    l=sum(r.closer for r in rs)
    print(f'| {name} | {n} | {summary(rs,"lib")} | {summary(rs,"nao")} | {l} / {n-l} | {sum(r.L for r in rs)} / {sum(r.N for r in rs)} |')

eras=[(-2000,-1050),(-1000,-50),(0,950),(1000,1850),(1900,1949),
      (1950,1999),(2000,2049),(2050,2100),(2150,2950)]
def split(rs, both=False):
    for a,b in eras:
        part=[r for r in rs if a<=r.year<=b]
        if both:
            for name in short:
                row(f'{a}…{b} · {name}',[r for r in part if r.kind==name])
        else:
            row(f'{a}…{b}',part)
    if not both:
        for name in short:
            row(name,[r for r in rs if r.kind==name])

header()
for label,rs in [('Over 60 s',big),('Random controls',control),('All remaining',rest),
                 ('All long-term',long),('1900…2100',[r for r in long if 1900<=r.year<=2100]),
                 ('Pluto¹',rows[-37:])]:
    row(label,rs)
for label,rs in [('Outliers',big),('All long-term',long)]:
    for state in [True,False]:
        row(label+' · '+('hidden' if state else 'clear'),[r for r in rs if r.hidden==state])
for label,rs in [('Outliers by era and type',big),('Random controls by era and type',control),
                 ('Hidden outliers by era and type',[r for r in big if r.hidden]),
                 ('Clear outliers by era and type',[r for r in big if not r.hidden]),
                 ('All long-term events by era, type and planet',long),
                 ('Outliers by era × type',big),('All long-term events by era × type',long)]:
    print(f'\n<details>\n<summary>{label}</summary>\n')
    header()
    split(rs,'×' in label)
    if 'planet' in label or label.startswith('Outliers by era and'):
        for b in ids:
            row(b,[r for r in rs if r.b==b])
    print('\n</details>')
for label,rs in [('Outliers',big),('Random controls',control)]:
    print(f'\n<details>\n<summary>{label} individually, in D’s order</summary>\n')
    print('| NAOJ TT | Event | Hidden | L − R (s) | N − R (s) | Closer |')
    print('|---|---|:---:|---:|---:|:---:|')
    for r in sorted(rs,key=lambda r:r.i):
        print(f'| {r.date} {r.time} | {r.b} {r.kind} | {"yes" if r.hidden else ""} | {r.lib:+.2f} | {r.nao:+.2f} | {"L" if r.closer else "N"} |')
    print('\n</details>')
for label,rs in [('all',long),('outliers',big),('controls',control),
                 ('clear',[r for r in big if not r.hidden]),('hidden',[r for r in big if r.hidden]),
                 ('early',[r for r in big if r.year<0]),('recent',[r for r in big if 1900<=r.year<=2100])]:
    diffs=[r.predicted-r.lib for r in rs]
    alt=[r.local-r.lib for r in rs]
    print(label,len(rs),'both',sum(r.N and r.L for r in rs),'neither',sum(not r.N and not r.L for r in rs),
          'closer L',sum(r.closer for r in rs),'L in',sum(r.L for r in rs),'N in',sum(r.N for r in rs),
          'rate residual rms/max',rms(diffs),max(map(abs,diffs)),
          'local',rms(alt),max(map(abs,alt)),
          'solar only rms',rms([24*r.sun/r.rate for r in rs]),'max check',max(abs(r.check) for r in rs),file=sys.stderr)
