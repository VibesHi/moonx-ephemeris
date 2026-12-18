"""Reduce the W4 probe's unrounded comparisons. All files outside W4 are read-only."""
from collections import defaultdict
import math
import subprocess
import datetime as dt
import hashlib
import json

import numpy as np
from fetch import P,W,usno

DE441=P.parent/'de441/de441_rec125225_182977.bin'  # the probe's sun, moon and seasons modes read it

D=86400
epoch=dt.datetime(2000,1,1,12)
def engine(d):
    return int((d-epoch).total_seconds())+64

def probe(mode,rows):
    data=''.join(f'{a} {b}\n' for a,b in rows)
    out=subprocess.check_output([W/'probe',mode,DE441],input=data.encode())
    arr=np.fromstring(out,sep=' ').reshape(len(rows),-1)
    assert np.isfinite(arr).all()
    return arr

def manifest(group,files):
    stuff=[]
    for f in files:
        spec=json.loads((W/(f.name+'.meta')).read_bytes())
        assert spec['sha256']==hashlib.sha256(f.read_bytes()).hexdigest()
        assert spec['status']==200 and spec['size']==f.stat().st_size
        stuff.append((spec['url'],spec['size'],spec['sha256']))
    assert len(set(u for u,_,_ in stuff))==len(stuff)
    b=''.join(f'{u}\t{s}\t{h}\n' for u,s,h in sorted(stuff)).encode()
    (W/(group+'.tsv')).write_bytes(b)
    print(group,len(stuff),sum(s for _,s,_ in stuff),hashlib.sha256(b).hexdigest())

def fmt(x):
    return f'{x:+.5g}' if x else '0'

def table(group,values,dates,limit=None):
    v=np.asarray(values)
    i=np.argmax(abs(v))
    extra=f' {np.count_nonzero(abs(v)<=limit)} |' if limit else ''
    return f'| {group} | {len(v):,} | {fmt(np.mean(v))} | {np.mean(v**2)**.5:.5g} | {fmt(v[i])} | {dates[i]} |'+extra

def hms(s):
    h,m,f=map(float,s.split(':'))
    return h*3600+m*60+f

def clocks():
    files=[]
    rows=[]
    ref=[]
    names=['gmst','lmst','gast','last']
    dates=[]
    years=[]
    moving=[]
    anomalous=[]
    for key,day,t,lon,n,mag,unit in usno():
        f=W/(key+'.json')
        files.append(f)
        data=json.loads(f.read_bytes())
        assert data['geometry']['coordinates']==[lon,0]
        start=dt.datetime.fromisoformat(f'{day}T{t}')
        assert len(data['properties']['data'])==n
        for i,r in enumerate(data['properties']['data']):
            printed=dt.datetime(r['year'],r['month'],r['day'])+dt.timedelta(seconds=hms(r['ut1time']))
            date=start+dt.timedelta(**{unit:i*mag})
            if printed!=date:
                assert printed-date==dt.timedelta(days=1)
                assert (key,i) in [('west1872',3549),('west1992',6470),('hour1800',1573),('hour2000',3775)]
                neigh=data['properties']['data'][i-1:i+2]
                for q in names:
                    u,v,w=[hms(z[q]) for z in neigh]
                    assert abs(math.remainder(u-2*v+w,D))<.02
                print('label',date,printed,r)
                anomalous.append(len(rows))
            v=[hms(r[q]) for q in names]
            rows.append((engine(date),lon))
            ref.append(v)
            moving.append(lon<0)
            dates.append(f'{date.date()} {date.time()} {lon}°')
            years.append(date.year)
    manifest('USNO',files)
    def residual(a,b):
        return (a-b+D/2)%D-D/2
    years=np.array(years)
    ref=np.array(ref)
    dates=np.array(dates)
    result=probe("clock",rows)
    lib=result[:,:4]
    assert np.all((lib>=0)&(lib<D))
    v=residual(lib,ref)
    idx=np.array(moving)
    wrap=probe('clock',[(t,lon+360) for t,lon in rows if lon<0])[:,:4]
    assert np.all((wrap>=0)&(wrap<D))
    print("max wrapped vs direct",abs(residual(lib[idx],wrap)).max(axis=0))
    print('wrap counts west, east (LM, LA)',[(np.sum(ref[:,k-1]+np.array(rows)[:,1]*240<0),
        np.sum(ref[:,k-1]+np.array(rows)[:,1]*240>=D)) for k in (1,3)])
    lines=[]
    # Show the effect of taking the four inconsistent date fields literally.
    literal=residual(probe('clock',[(rows[i][0]+D,rows[i][1]) for i in anomalous])[:,:4],ref[anomalous])
    print('literal vs scheduled',literal,v[anomalous])
    spans=[(1800,1899),(1900,1999),(2000,2050),(1800,2050)]
    for i,name in enumerate(names):
        for lo,hi in spans:
            k=(years>=lo)&(years<=hi)
            lines.append(table(f'{name.upper()} {lo}–{hi}',v[k,i],dates[k]))
        if i%2:
            for lo,hi in spans:
                k=(years[idx]>=lo)&(years[idx]<=hi)
                lines.append(table(name.upper()+f' wrap {lo}–{hi}',residual(wrap,ref[idx])[k,i],dates[idx][k]))
    for i,name in enumerate(['SOFA GMST06','SOFA GST06A']):
        for lo,hi in spans:
            k=(years>=lo)&(years<=hi)
            lines.append(table(name+f' {lo}–{hi}',residual(result[k,i+4],ref[k,2*i]),dates[k]))
    (W/'usno.md').write_text('\n'.join(lines))
    np.save(W/'usno.npy',np.c_[rows,ref,v])

def c04():
    files=[W/'c04.txt']
    data=np.loadtxt(files[0])
    dates=[]
    rows=[]
    for y,m,d,h,mjd,_,_,dut,*_ in data:
        date=dt.datetime(int(y),int(m),int(d))
        assert not h and (date-dt.datetime(1858,11,17)).days==mjd==37665+len(rows)
        dates.append(str(date.date()))
        rows.append((engine(date),dut))
    dates=np.array(dates)
    a=probe("c04",rows)
    print("public requery vs fixed TT",abs(a[:,2:4]-a[:,:2]).max(axis=0))
    w=np.c_[data[:,7],a[:,0],a[:,1],a[:,4],a[:,5:8]]
    lines=[]
    for i,name in enumerate(['DUT1','LMST','LAST','ΔT error','Asc 51°','MC','Asc 70°']):
        for l,h in [(1962,1971),(1972,1999),(2000,2019),(2020,2026),(1962,2026)]:
            mask=(data[:,0]>=l)&(data[:,0]<=h)
            lines.append(table(name+f' {l}–{h}',w[mask,i],dates[mask]))
    (W/'c04.md').write_text('\n'.join(lines))
    np.save(W/'iers.npy',np.c_[rows,a])

def sofa():
    data=defaultdict(list)
    for line in (W/'sofa.dat').read_text().splitlines():
        e,name,n,mean,rms,worst,date,x,y=line.split()
        i=int(e)
        if i<10:
            era='start…-1501' if i==0 else f'{i*500-2000}…{i*500-1501}' if i<9 else '2500…end'
        else:
            era=['All','1500…2500'][i-10]
        date=date.replace('T',' ')
        if name.startswith(('Asc','polar','MC','LM','LA','RAMC','stable')):
            date+=f' {float(x)}°'
        if name.startswith(('Asc','polar','stable')):
            date+=f', {float(y):g}°'
        data[name].append((era,int(n),float(mean),float(rms),float(worst),date))
    for group,names in [('rotation',['GM82','LM82','GA06B','LA06B']),
                        ('models',['82-06','B-A','tiltB-A']),
                        ('obliquity',['mean','true']),
                        ('charts',['RAMC','MC','Asc','polar']),
                        ('chartsA',['MC-A','Asc-A','polar-A','stable-A']),
                        ('days',['day-GM','day-GA']),
                        ('modern',['GM06','LM06','GA06A','LA06A'])]:
        lines=[]
        for name in names:
            assert len(data[name])==12
            assert data[name][10][1]==sum(v[1] for v in data[name][:10])
            for era,n,mean,rms,worst,date in data[name]:
                lines.append(f'| {name} {era} | {n:,} | {fmt(mean)} | {rms:.5g} | {fmt(worst)} | {date} |')
        (W/(group+'.md')).write_text('\n'.join(lines))

if __name__=='__main__':
    clocks()
    c04()
    sofa()
