"""Emit the numerical tables for W5. Pass the W5 scratch directory."""
from pathlib import Path
import sys
from collections import defaultdict

root=Path(sys.argv[1])
rows={}
eras=list("ABCDEFGH*")
planets=dict(zip("1 2 4 5 6 7 8 9 2002060".split(),
                 "Mercury Venus Mars Jupiter Saturn Uranus Neptune Pluto Chiron".split()))
signs="ARI TAU GEM CNC LEO VIR LIB SCO OPH SGR CAP AQR PSC".split()
for file in "rates nodes cycles boundaries anchor events control joins".split():
    for line in (root/(file+".txt")).read_text().splitlines():
        metric,k,e,n,m,r,w,date,jd=line.split()
        if file=="nodes" and metric=="flip":metric="nodeFlip"
        if file=="rates" and metric=="sparse":metric="thinRates"
        assert (metric,k,e) not in rows,(metric,k,e)
        rows[metric,k,e]=int(n),float(m),float(r),float(w),date
for (metric,k,e),row in rows.items():
    if e=="*":
        splits=[rows[metric,k,i] for i in eras[:-1] if (metric,k,i) in rows]
        assert sum(a[0] for a in splits)==row[0]
        assert abs(sum(a[0]*a[2]**2 for a in splits)/row[0]-row[2]**2)<1e-8*(row[2]**2+1e-20)
        assert max(abs(a[3]) for a in splits)==abs(row[3])
for metric in ("rate","station","pre","post","retro","direct","FK","SunFK","MoonFK"):
    n=rows[metric,"all","*"][0]
    assert sum(rows[metric,k,"*"][0] for k in (signs if "FK" in metric else planets))==n
turns=defaultdict(list)
for row in (root/"turns").read_text().splitlines():
    k,t,lon,api,kind=row.split()
    turns[k].append((float(t),int(kind)))
for k,v in turns.items():
    assert len(v)==rows["station",k,"*"][0]
    assert all(r[1]!=s[1] and s[0]-r[0]>19 for r,s in zip(v,v[1:]))
assert len((root/"brackets").read_text().splitlines())==sum(map(len,turns.values()))==92818
assert "edge" in (root/"cycles.log").read_text()
assert (root/"cycles.log").read_text().count("edge ")==5
assert not any(k=="missing" for k,s,e in rows)

def line(*cells):
    print("| "+" | ".join(map(str,cells))+" |")

def table(*cells):
    print()
    line(*cells)
    line(*(["---"]*len(cells)))

def section(name):
    print("\n<!-- W5 "+name+" -->")

def num(x):
    return f"{x:.5g}".replace("-","−")

def stat(metric,k,e):
    if (metric,k,e) not in rows:
        return "—"
    n,m,r,w,d=rows[metric,k,e]
    if d.startswith("-"):
        d="−"+d[1:].zfill(10)
    return f"{n:,} · {num(m)} / {num(r)} / {num(w)} ({d})"

def group(name,metrics,items=None,split=True,totals=True):
    section(name)
    if items is None: items={"all":"All"}
    table("Series" if not split else "Series · era",*metrics)
    for k,item in items.items():
        for e in (eras if split else ["*"]):
            if not totals and e=="*": continue
            fields=[stat(m,part[0] if part else k,e) for m,*part in (key.split() for key in metrics.values())]
            if any(f!="—" for f in fields):
                line(item+(" · "+e if e!="*" else ""),*fields)

group("rate",{"Rate (″/day)":"rate","At least 3° (″/day)":"clear"},planets,False)
group("rateEra",{"Rate (″/day)":"rate","With 2000B (″/day)":"matched","At least 3° (″/day)":"clear"},planets,True,False)
group("solar",{"All (″/day)":"rate","Below 0.27°":"disk","0.27° to below 3°":"near","At least 3°":"clear"})
group("join",{"Join samples (″/day)":"joins","Beyond 3°":"farJoin","After minus before":"jump"})
group("node",{"Mean λ (″)":"mean lon","Mean rate (″/day)":"mean rate","True λ (″)":"true lon","True rate (″/day)":"true rate"})
group("nodeChecks",{"Mean λ with 2000B (″)":"same lon","Mean rate with 2000B (″/day)":"same rate","True rate if signs differ (″/day)":"nodeFlip node"})
group("moving",{"Rotating λ (″)":"rot lon","Rotating rate (″/day)":"rot rate","Own derivative (″/day)":"own rate"})
group("station",{"Station (s)":"station","With 2000B (s)":"stationB","Station λ (″)":"longitude"},planets,False)
group("stationPool",{"Station (s)":"station","With 2000B (s)":"stationB","Station λ (″)":"longitude"})
group("stationEra",{"Station (s)":"station","With 2000B (s)":"stationB","Station λ (″)":"longitude"},planets,True,False)
cycle={"Pre-shadow (s)":"pre","Retrograde (s)":"retro","Direct (s)":"direct","Post-shadow (s)":"post"}
group("cycle",cycle,planets,False)
group("cyclePool",cycle)
group("cycleEra",cycle,planets,True,False)
group("pair",{"Retrograde λ (″)":"C-R","Direct λ (″)":"C-D","Vs standalone (s)":"pair","Shadow closure (″)":"closure"})
group("arcs",{"FK4 only (″)":"arcs","SOFA date + FK4 (″)":"combined","Sign offset (″)":"offset"})
section("labels")
table("Era","Directions","88 regions, FK4 only","88 regions, SOFA date + FK4","13 signs, FK4 only")
for e in eras:
    line("All" if e=="*" else e,f'{rows["track","all",e][0]:,}',*(round(rows[m,"all",e][0]*rows[m,"all",e][1]) for m in ("track","trackBoth","zodiac")))
group("frames",{"FK4 only (″)":"FK","VI/49 chart (″)":"CDS","SOFA date only (″)":"SOFA","SOFA date + FK4 (″)":"both"})
group("sign",{"Start (″)":"FK","Sun (s)":"SunFK","Moon (s)":"MoonFK"},dict(zip(signs,signs)),False)
for mode in ("FK","CDS","both","1950","DE"):
    m={"Sun (s)":"Sun"+mode,"Moon (s)":"Moon"+mode}
    if mode!="DE":m={"Start (″)":mode,**m}
    group("pool"+mode,m)
    if mode!="1950":group("sign"+mode,m,dict(zip(signs,signs)),True,False)
group("solarChecks",{"±1 h minus short derivative (″/day)":"stencil","Library minus ±1 h control (″/day)":"hour","R step check (″/day)":"shrink"})
group("checks",{"W5 vs R derivative (″/day)":"diff","Root step check (s)":"check","Chiron thinning (s)":"sparse 2002060"})
section("end")
