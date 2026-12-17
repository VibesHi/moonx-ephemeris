"""Stream raw event rows into descriptive tables. Only the standard library."""
from collections import defaultdict
from datetime import date
from math import floor, sqrt
from pathlib import Path
import sys

out = Path(sys.argv[1])
DAY = 86400
eras = [(-2001,-1001),(-1000,-1),(0,999),(1000,1699),(1700,1899),
        (1900,1999),(2000,2100),(2101,2499),(2500,3000)]
windows = [('Full',-2001,3000),('1700…2100',1700,2100),('1900…2100',1900,2100)]
windows += [(f'{a}…{b}',a,b) for a,b in eras]
requested = '−2000…limit'
groups = {y:[key for key,a,b in windows if a<=y<=b] for y in range(-2001,3001)}
families = ['Phases','Sun 30°','Moon 30°','Sun 13','Moon 13','Seasons']
names = ['Aries Taurus Gemini Cancer Leo Virgo Libra Scorpius Ophiuchus Sagittarius Capricornus Aquarius Pisces'.split(),
         ['New','First','Full','Last']]
def label(f,k):
    if f==0: return names[1][k]
    return names[0][k] if f in (3,4) else f'{k*30}°'

def civil(s):
    # 2400 years (6 Gregorian cycles) makes even the oldest date positive.
    d=date.fromordinal(730120+6*146097+floor((s+43200)/DAY))
    return d.year-2400,d.month,d.day

def stamp(s):
    v=round(s+43200)
    y,m,d=civil(v-43200)
    return f'{"-" if y<0 else ""}{abs(y):04}-{m:02}-{d:02} {v//3600%24:02}:{v//60%60:02}:{v%60:02}'

def minute(s):
    return floor((s+30)/60)

class Stats:
    def __init__(self):
        self.n=self.ut=self.tt=self.sum=self.sq=self.peak=self.short=self.day=0
    def add(self,r,e,name,u,l):
        self.n+=1
        self.sum+=e
        self.sq+=e*e
        same=minute(u)==minute(l)
        self.ut+=same
        self.tt+=minute(r)==minute(r+e)
        self.short+=not same and abs(e)<30
        self.day+=(minute(u)+720)//1440!=(minute(l)+720)//1440
        if abs(e)>abs(self.peak):
            self.peak=e
            self.when=(stamp(r)+' '+name).strip()
    def row(self,key):
        n=self.n
        print(f'| {key} | {n:,} | {self.sum/n:+.2f} | {sqrt(self.sq/n):.2f} | {self.peak:+.3f} | {self.when} | {100*self.ut/n:.2f}% | {100*self.tt/n:.2f}% |')

class Rates:
    def __init__(self):
        self.n=0
        self.sq=[0.]*9
        self.worst=[0.]*9
        self.low=100
        self.high=0
    def add(self,e,body,target,rate,miss,mean,check):
        self.low=min(self.low,rate)
        self.high=max(self.high,rate)
        self.n+=1
        pred=(target-body)*24/rate
        for i,v in enumerate((body,target,mean,pred,miss,e-pred-miss,check,body*24/rate,target*24/rate)):
            self.sq[i]+=v*v
            self.worst[i]=max(abs(v),self.worst[i])
    def row(self,key):
        b,t,m,p,s,d,c,x,y=[sqrt(v/self.n) for v in self.sq]
        print(f'| {key} | {b:.3f} | {t:.3f} | {x:.3f} | {y:.3f} | {p:.3f} | {s:.5f} | {self.worst[4]:.5f} | {d:.5f} |')
        print(key,'rate',self.low,self.high,'mean boundary RMS',m,'maxima',self.worst,file=sys.stderr)

def header():
    print('| Group | N | Mean s | RMS s | Worst s | Reference TT at worst | Same UT min | Same TT min |')
    print('|---|---:|---:|---:|---:|---|---:|---:|')

def details(title):
    print(f'\n<details>\n<summary>{title}</summary>\n')
    header()

def close():
    print('\n</details>\n')

def events():
    main=defaultdict(Stats)
    sub=defaultdict(Stats)
    rates=defaultdict(Rates)
    last={}
    worst={}
    for i in range(10):
        with (out/f'walk{i}.txt').open() as stream:
            for line in stream:
                f,k,num,t,jd,e,b,x,v,m,c,h,u,mean=map(float,line.split())
                f,k=int(f),int(k)
                assert h==0 and v>0 and abs(c)<0.00015
                r=(jd-2451545)*DAY
                if f in last:
                    old,j=last[f]
                    assert k==(j+1)%(4,12,12,13,13)[f]
                    assert 0<r-old<(10,34,3,50,4)[f]*DAY
                last[f]=r,k
                y=civil(r)[0]
                name=label(f,k)
                if y>=-2000:
                    main[requested,f].add(r,e,name,u,t-64)
                    if f==1 and k%3==0: main[requested,5].add(r,e,name,u,t-64)
                for era in groups[y]:
                    main[era,f].add(r,e,name,u,t-64)
                    sub[era,f,k].add(r,e,'',u,t-64)
                    if f==1 and k%3==0:
                        main[era,5].add(r,e,name,u,t-64)
                rates['Full',f].add(e,b,x,v,m,mean,c)
                if 1900<=y<=2100: rates['1900…2100',f].add(e,b,x,v,m,mean,c)
                if abs(e)==abs(main['Full',f].peak): worst[f]=line.strip()
                if f>=3 and k in (7,12):
                    rates[label(f,k),f].add(e,b,x,v,m,mean,c)
    header()
    for era in ('Full',requested,'1700…2100','1900…2100'):
        for f in [0,1,5,2,3,4]:
            s=main[era,f]
            s.row(era+' · '+families[f])
            print(era,f,'UT matches',s.ut,'flips with |e|<30',s.short,'day flips',s.day,file=sys.stderr)
    for f in range(5): print('worst',worst[f],file=sys.stderr)
    for f in [0,1,5,2,3,4]:
        details(families[f]+' by era')
        for era,_,_ in windows[3:]:
            main[era,f].row(era)
        close()
    print('### Position and rate checks\n')
    print('| Group | Body ″ | Target ″ | Body s | Target s | Combined s | Solver s | Max solver s | Unexplained s |')
    print('|---|---:|---:|---:|---:|---:|---:|---:|---:|')
    for era in ['Full','1900…2100','Scorpius','Pisces']:
        for f in range(5):
            if (era,f) in rates: rates[era,f].row(era+' · '+families[f])
    for f in range(5):
        details(families[f]+' by individual crossing and era')
        for era,_,_ in windows:
            for k in range((4,12,12,13,13)[f]):
                sub[era,f,k].row(era+' · '+label(f,k))
        close()

def local():
    kinds=['Sunrise','Sunset','Moonrise','Moonset']
    sites=['0°','45°N','35°S']
    stats=defaultdict(Stats)
    years=set()
    for i in range(4):
        with (out/f'local{i}.txt').open() as stream:
            for line in stream:
                j,y,id,k,l,u,r,e=map(float,line.split())
                j,y,k=int(j),int(y),int(k)+2*(id==301)
                years.add(y)
                for era in groups[y]:
                    stats[era,k].add(r,e,sites[j],u,l)
                    stats[era,k,j].add(r,e,'',u,l)
    assert years==set(range(1700,2101))|{i+j for i in range(-2000,3000,50) for j in (0,1)}|{2998,2999}
    print('Local years',len(years),file=sys.stderr)
    header()
    for era,_,_ in windows[:2]:
        for k,name in enumerate(kinds):
            stats[era,k].row(era.replace('Full','All sampled')+' · '+name)
    sums=defaultdict(lambda:[0]*7)
    for i in range(4):
        for line in (out/f'altitude{i}.txt').read_text().splitlines():
            g,j,*vals=map(float,line.split())
            sums[g,j]=[x+y for x,y in zip(sums[g,j],vals)]
    print('\n| Event | Total | From height | Solver | Unexplained | Sidereal time | With GAST |')
    print('|---|---:|---:|---:|---:|---:|---:|')
    for g,era in enumerate(['All sampled','1700…2100','−2000…−1049']):
        for k,name in enumerate(kinds):
            n,*vals=sums[g,k]
            s=stats[['Full','1700…2100','-2001…-1001'][g],k]
            assert s.n==n and abs(s.sq-vals[0])<0.0001
            print(f'| {era} · {name} | ' + ' | '.join(f'{sqrt(v/n):.5f}' for v in vals)+' |')
    for k,name in enumerate(kinds):
        details(name+' by era and site')
        for era,a,b in windows:
            label=f'{min(y for y in years if a<=y<=b)}…{max(y for y in years if a<=y<=b)}'
            stats[era,k].row(label+' · pooled')
            for j,site in enumerate(sites):
                stats[era,k,j].row(label+' · '+site)
        close()

if __name__=='__main__':
    if len(sys.argv)==2 or sys.argv[2]=='events': events()
    if len(sys.argv)==2 or sys.argv[2]=='local':
        with (out/'local.md').open('w') as f:
            sys.stdout=f
            local()
