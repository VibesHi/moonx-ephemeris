"""Merge blocks, check counts, write the tables in the PN scratch directory."""
from collections import defaultdict
import csv
import math
import os
from pathlib import Path
import sys

scratch = Path(os.environ['TMPDIR']) / 'p23' / 'PN'
separate = '--separate' in sys.argv
out = scratch if separate else scratch/'results'
def folder(name):
    if separate and name in ('horizon','check'): return scratch/'horizon-check'
    return scratch/name if separate else out

def calendar(d):
    # Gregorian inverse of the JDN in measure.cpp. Day zero is J2000 noon.
    a = math.floor(d+.5)+2451545+32044
    b = (4*a+3)//146097
    c = a-146097*b//4
    e = (4*c+3)//1461
    f = c-1461*e//4
    m = (5*f+2)//153
    y = 100*b+e-4800+m//10
    sign = '-' if y<0 else ''
    return f'{sign}{abs(y):04d}-{m+3-12*(m//10):02d}-{f-(153*m+2)//5+1:02d}'
assert calendar(0)=='2000-01-01' and calendar(-1460970.5)=='-2000-01-01'
assert calendar(-730485.5)=='0000-01-01'
terms = [5,8,10,13,16,20,30,40,77]
eras = ['A','B','C','D','E','F','All']
data = defaultdict(list)
for task in ('grid','events','horizon','check'):
    for r in csv.DictReader((folder(task)/(task+'.csv')).open()):
        assert int(r['extra'])==int(r['missing'])==0
        metric=r['metric']
        for i in [int(r['era']),6]:
            data[metric,i,int(r['N'])].append(r)
            for site in ('s45','m45','s70','m70','roots45','rootm45','roots70','rootm70'):
                if metric in (site+'rise',site+'set'):
                    data[site,i,int(r['N'])].append(r)
def stat(metric,i=6,n=5):
    rows=data[metric,i,n]
    def total(field):
        return math.fsum(float(r[field]) for r in rows)
    count=int(total('n'))
    peak=max(rows,key=lambda r:(abs(float(r['peak'])),-float(r['date'])))
    return count,total('sum')/count,math.sqrt(total('sq')/count),float(peak['peak']),float(peak['date']),peak['metric']

with (out/'summary.csv').open('w') as stream:
    w=csv.writer(stream)
    w.writerow(['metric','era','N','n','mean','RMS','signed_worst','date','days_from_J2000','source'])
    for key in sorted(data):
        a,b,c,d,e,f=stat(*key)
        if key[2]==77 and not key[0].startswith('sofa'): assert b==c==d==0
        w.writerow([*key,a,b,c,d,calendar(e) if d else '-',e,f])

def row(*cells):
    print('| '+' | '.join(map(str,cells))+' |')
def head(*labels):
    row(*labels)
    row(*(['---']*len(labels)))
def pair(metric,n,scale=1):
    a,b,c,d,e,f=stat(metric,6,n)
    return f'{scale*c:.4g} / {scale*abs(d):.4g}' if c else '0 / 0'
def detail(metric,i,n,scale):
    a,b,c,d,e,f=stat(metric,i,n)
    if not c: return '0 / 0 / 0'
    suffix = (' R' if f.endswith('rise') else ' S') if metric[-3:] in ('m45','s45','m70','s70') else ''
    return f'{scale*b:+.3g} / {scale*c:.4g} / {scale*d:+.4g} on {calendar(e)}{suffix}'
metrics=['psi','eps','gast','sun','moon','season','solar15','elong','phase','s45','m45','s70','m70']
for i in range(7):
    for m in metrics:
        assert len({stat(m,i,n)[0] for n in terms})==1
    for m in metrics[-4:]:
        for n in terms: assert stat('root'+m,i,n)[0]==stat(m,i,n)[0]
    assert stat('psi',i)[0]==8*stat('gast',i)[0]
assert [stat(m)[0] for m in ('psi','sun','solar15','season','phase')]==[14612624,1826250,120003,20001,247371]
with (out/'main.md').open('w') as main:
    sys.stdout=main
    head('N','Δψ (mas)','Δε (mas)')
    for n in terms: row(n,detail('psi',6,n,1000),detail('eps',6,n,1000))
    print()
    head('N','Sun λ (mas)','15° crossings (s)','Seasons (s)','Elongation (µas)','Quarter times (ms)','GAST if shortened (ms)')
    for n in terms:
        row(n,*[pair(m,n,s) for m,s in [('sun',1000),('solar15',1),('season',1),('elong',1e6),('phase',1e3),('gast',1e3)]])
    print()
    for prefix in ('root',''):
        head('N','Sun 45°','Moon 45°','Sun 70°','Moon 70°')
        for n in terms: row(n,*[pair(prefix+m,n,1000) for m in metrics[-4:]])
        print()
    print()
    if (folder('cost')/'final.csv').exists():
        head('Build','Pair','Sun','Moon','Phase','Sun R/S','Moon R/S','`__text`','`__const`','WASM')
        for r in csv.DictReader((folder('cost')/'final.csv').open()):
            row(r['build'],*[f'{float(r[k]):.0f}' for k in ('kernel','sun','moon','phase','sunrs','moonrs')],r['text'],r['const'],r['wasm'])
with (out/'eras.md').open('w') as appendix:
    sys.stdout=appendix
    head('Era','TT days','UT epochs','15°','Seasons','Quarters','Sun 45°','Moon 45°','Sun 70°','Moon 70°')
    for i,era in enumerate(eras):
        row(era,*[f'{stat(m,i)[0]:,}' for m in ['gast','sun','solar15','season','phase',*metrics[-4:]]])
    groups=[
        ('Nutation and apparent sidereal time',[('Δψ (mas)','psi',1e3),('Δε (mas)','eps',1e3),('GAST if shortened (ms)','gast',1e3)]),
        ('Public longitudes and elongation',[('Sun (mas)','sun',1e3),('Moon (mas)','moon',1e3),('Elongation (µas)','elong',1e6)]),
        ('Solar and phase events',[('15° crossings (s)','solar15',1),('Seasons (s)','season',1),('Quarters (ms)','phase',1e3)]),
        ('Refined crossings at 45°N',[('Sun (ms)','roots45',1e3),('Moon (ms)','rootm45',1e3)]),
        ('Refined crossings at 70°N',[('Sun (ms)','roots70',1e3),('Moon (ms)','rootm70',1e3)]),
        ('Returned rise and set at 45°N',[('Sun (ms)','s45',1e3),('Moon (ms)','m45',1e3)]),
        ('Returned rise and set at 70°N',[('Sun (ms)','s70',1e3),('Moon (ms)','m70',1e3)])]
    for title,group in groups:
        print(f'\n<details>\n<summary>{title}</summary>\n')
        head('Era','N',*[v[0] for v in group])
        for i,era in enumerate(eras):
            for n in terms[:-1]:
                row(era,n,*[detail(m,i,n,scale) for _,m,scale in group])
        print('\n</details>')
