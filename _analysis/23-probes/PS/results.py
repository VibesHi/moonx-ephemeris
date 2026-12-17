"""Generate the comparison and the appendices under PS_OUT."""
from study import names,groups
from measure import *
from statistics import median
import re
def load(n,ext): return json.loads((D/(n+"."+ext)).read_text())
s={n:load(n,"api") for n in names}
cost={n:load(n,"cost") for n in names}
B=load("budget","json")
era=[whole]+list(B)[:51]
def stats_for(n):
    v=cost[n]; total=sum(v["size"])
    return total,median(v["O2"]),s[n][whole]["l"][2]
def front(options):
    return [n for n in options if not any(all(a<=b for a,b in zip(stats_for(m),stats_for(n)))
            and stats_for(m)!=stats_for(n) for m in options)]
ceiling=groups[-1]
ps=[n for n in names if n not in ceiling]
pf=front(ps)
uf=front(ceiling)
print(len(names),"PS",*pf,"ceiling",*uf)
def cell(v,prec):return f"{v[2]:.{prec}f} / {abs(v[3]):.{prec}f}"
def row(n):
    v=s[n][whole]
    t,c=cost[n]["size"]
    data=(D/"Os"/(n+".size")).read_text()
    const=list(map(int,re.findall(r'Section __const:\s*(\d+)',data)))
    assert sum(const)==c
    ns=[round(median(cost[n][o])) for o in ("O2","Os")]
    label=("★ " if n in pf else "△ " if n in uf else "· " if n in ceiling else "")+n
    annual=[s[n][key]["l"][2] for key in era[1:-1]]
    return f'| {label} | {cell(v["l"],6)} | {max(annual):.5f} | {cell(v["b"],5)} | {cell(v["t"],3)} | {v["q"][2]:.3f} / {v["s"][2]:.3f} | {t} + {c} | {t+c} | {ns[0]} / {ns[1]} |'
tab=["| Build | λ ″ | Max century RMS λ ″ | β ″ | All crossings s | Seasons / other RMS s | Text + const B | Total B | O2 / Os ns |",
     "|---|---:|---:|---:|---:|---:|---:|---:|---:|"]
(D/"table.md").write_text("\n".join(tab+[row(n) for n in names])+"\n")
def label(key):return "All" if key==whole else key.split("..")[0]
def d(v):
    date=v[4].split("T")[0]
    return date
def field(v,places,width):
    return " ".join(f"{z:{width}.{places}f}" for z in v[1:4])+" "+f"{d(v):>11}"
def block(title,header,rows):
    return "<details>\n<summary>"+title+"</summary>\n\n```text\n"+header+"\n"+"\n".join(rows)+"\n```\n\n</details>\n"
app=[]
for n in names:
    a=s[n]
    for k in era:
        l,b,t,q,o=[a[k][c] for c in "lbtqs"]
        assert l[0]==b[0]==B[k]["lorbit"][0]
        assert q[0]+o[0]==t[0]==(60012 if k==whole else 12 if k=="3000..3001" else 1200)
        for v in [l,b,t,q,o]:
            assert abs(v[1])<=v[2]<=abs(v[3])
    head="Start    λ mean    RMS   peak        date   β mean    RMS   peak        date   t mean   RMS   peak        date"
    lines=[]
    for k in era:
        l,b,t=[a[k][c] for c in "lbt"]
        lines.append(f'{label(k):>5} {field(l,4,7)} {field(b,4,7)} {field(t,3,6)}')
    lines+=["Seasons, all years  "+field(a[whole]["q"],3,7),"Other 8, all years  "+field(a[whole]["s"],3,7)]
    app.append(block(n+(" · 2000B ceiling" if n in ceiling else ""),head,lines))
(D/"cases.md").write_text("\n".join(app))
def budget():
    out=[]
    for c,title in [("orbit","Orbit"),("frame","Frame"),("geo","Geometric sum"),("light","Reference light time"),
                    ("aberr","Reference aberration"),("fixed","Fixed light time error"),("proxy","Aberration proxy error"),
                    ("shortcut","Combined shortcut error"),("nut","Nutation error")]:
        head="Start        λ mean       RMS      peak        date       β mean       RMS      peak        date"
        rows=[f'{label(k):>5}  {field(B[k]["l"+c],7,10)}  {field(B[k]["b"+c],7,10)}' for k in era]
        out.append(block(title,head,rows))
    out.append(block("Scalar correction residual and effect of ignoring the Moon",
       "Start    Scalar mean       RMS      peak        date      EMB mean       RMS      peak        date",
       [f'{label(k):>5}  {field(B[k]["simple"],7,10)}  {field(B[k]["emb"],7,10)}' for k in era]))
    return "\n".join(out)
(D/"stages.md").write_text(budget())
print('diagnostics',np.max([a['public'] for a in s.values()],axis=0),np.max([a['checks'] for a in s.values()],axis=0))
