from truth import *
from setup import P, sp
import re
# Use the solar evaluator measured in the PS study, including its original Earth tables.
base=sp.check_output(["git","show","21337aa:src/sun/solar_series.cpp"],cwd=P,text=True)
n=6283.07584999140
def vsop():
    for line in (D/"VSOP87B.ear").read_text().splitlines():
        if line.startswith(" VSOP"): continue
        a,b,w=map(float,line.split()[-3:])
        yield int(line[3])-1,int(line[4]),a,b,w
terms=list(vsop())
def existing():
    for coord,axis in enumerate(["Lon","Lat","Rad"]):
        for fix,k,rows in re.findall(r'kEarth'+axis+r'(Fix)?(\d) = \{\{(.*?)\}\};',base,re.S):
            for row in re.findall(r'\{(.*?)\}',rows):
                yield bool(fix),(coord,int(k),*map(float,row.split(",")))
old=[r for fix,r in existing() if not fix]
cor=[r for fix,r in existing() if fix]
assert len(old)==51 and len(cor)==11
def rank(r):
    c,k,a,b,w=r
    return abs(a)*np.sqrt((4**(2*k+1)+1)/(5*(2*k+1)))
extras=sorted([r for r in terms if r[0]<2 and r not in old],key=rank,reverse=True)
def evaluate(rows,t):
    y=np.zeros((len(t),3))
    for c,k,a,b,w in rows:
        y[:,c]+=a*t**k*np.cos(b+w*t)
    return y
def horner(c):
    s="0."
    for v in c[::-1]: s="("+s+"*x+"+str(float(v))+")"
    return s
def fit(t,y,orders):
    # Polynomial amplitudes in x, fitted with a Legendre basis.
    x=(t+1.5)/2.501
    keys=[]; cols=[]
    for w,k in orders.items():
        for i,col in enumerate(np.polynomial.legendre.legvander(x,k).T):
            for j,fn in enumerate([np.cos,np.sin] if w else [np.cos]):
                keys.append((w,i,j))
                cols.append(fn(w*t)*col)
    A=np.array(cols)
    C=np.linalg.solve(A@A.T,A@y)
    p={w:np.zeros((k+1,2,y.shape[1])) for w,k in orders.items()}
    for key,c in zip(keys,C): p[key[0]][key[1],key[2]]=c
    return p
def render(p,names,cut=0.):
    lines=[]
    for w,terms0 in p.items():
        if w: lines.append('{double c=cos('+str(w)+'*t),s=sin('+str(w)+'*t);')
        for k,name in enumerate(names):
            for j,trig in enumerate(("c","s") if w else ("",)):
                coeff=terms0[:,j,k].copy()
                coeff[abs(coeff)<cut]=0
                if not coeff.any(): continue
                expr=horner(np.polynomial.legendre.leg2poly(coeff))
                lines.append(name+"+="+(trig+"*" if trig else "")+expr+";")
        if w: lines.append("}")
    return "\n".join(lines)

def replace_series(rows):
    # Same VSOP evaluator, with its input arrays regenerated.
    txt=""
    for c,axis in enumerate(["Lon","Lat","Rad"]):
        s="kEarth"+axis
        length=1+max(r[1] for r in rows if r[0]==c)
        groups=[]
        for i in range(length):
            block=[r[2:] for r in rows if r[:2]==(c,i)]
            if not block: groups.append("{0,nullptr}");continue
            txt+=f"constexpr VsopTerm {s}{i}[]={{"+",".join("{%s,%s,%s}"%b for b in block)+"};\n"
            groups.append("{%d,%s%d}"%(len(block),s,i))
        txt+=f"constexpr std::array<VsopSeries,{length}> {s}={{{{"+",".join(groups)+"}};\n"
    return base[:base.index("// clang-format off")]+txt+base[base.index("// Index of each coordinate"):]
finish="""
    l-=floor(l/kTwoPi)*kTwoPi;
    return {l*180/kPi,b*180/kPi,r,VsopSphereToRect(l,b,r)};
}
} // namespace mdc
"""
# Fukushima-Williams angles in the IAU 2006 convention. Bias inverse at J2000 from iauPmat06.
fw="""
    auto q=EarthHeliocentricEqj(tt);
    double X=-(q.x+7.07836869e-8*q.y-8.05621421e-8*q.z),
           Y=-(-7.07836896e-8*q.x+q.y-3.30594317e-8*q.z),
           Z=-(8.05621398e-8*q.x+3.30594374e-8*q.y+q.z);
    const double x=tt/36525;
    double g=GAM*kArcsecToRad,phi=PHI*kArcsecToRad,psi=PSI*kArcsecToRad;
    double u=X*cos(g)+Y*sin(g), v=Y*cos(g)-X*sin(g);
    double y=v*cos(phi)+Z*sin(phi),z=Z*cos(phi)-v*sin(phi);
    double dp,de; Nutation2000B(tt,dp,de);
    double r=sqrt(u*u+y*y+z*z);
    double l=atan2(y,u)+psi+dp*kArcsecToRad,b=asin(z/r);
""".replace("GAM",horner([-.052928,10.556378,.4932044,-.00031238,-.000002788,.000000026])).replace(
    "PHI",horner([84381.412819,-46.811016,.0511268,.00053289,-.00000044,-.0000000176])).replace(
    "PSI",horner([-.041775,5038.481484,1.5584175,-.00018522,-.000026452,-.0000000148]))
def app(code,method,frame=False):
    if method=="shift" and not frame:return code
    src=code.split("SolarEcliptic ApparentSunEcliptic")[0]+"SolarEcliptic ApparentSunEcliptic(double ut){\n"
    if method=="range":
        return src+"""
    double tt=TerrestrialTimeDays(ut);
    double r=CalcEarthSeries(tt/kDaysPerMillennium).radiusAu;
    return GeometricSunEcliptic(tt-r/kSpeedOfLightAuPerDay);
}
}
"""
    src+="double tt=TerrestrialTimeDays("+("ut-1/kSpeedOfLightAuPerDay" if method=="shift" else "ut")+");\n"
    src+=fw if frame else """
    auto geo=GeometricSunEcliptic(tt);
    double l=geo.lonDeg*kPi/180,b=geo.latDeg*kPi/180,r=geo.distAu;
"""
    if method=="scalar": src+="l-=20.4898*kArcsecToRad/r;\n"
    return src+finish
def traditional(name):
    if name=="Now":return base
    if name=="FixR":return app(base,"range")
    if name=="Ab":return app(base,"scalar")
    if name=="FW":return app(base,"shift",True)
    if name=="FA":return app(base,"scalar",True)
    if name=="Raw": return base.replace("+ EarthLongitudeCorrection(t)","").replace("+ EarthLatitudeCorrection(t)","")
    k={"V24":24,"V72":72,"V200":200,"Full":len(terms),"VFit":48}.get(name,0)
    rows=terms if name=="Full" else old+extras[:k]
    code=replace_series(rows) if k else base
    if k: code=code.replace("+ EarthLongitudeCorrection(t)","").replace("+ EarthLatitudeCorrection(t)","")
    if name in ("V24","V72","V200","Full","Raw"): return code
    a=read("train")
    t=a[0]/365250
    y=wrap(a[16:18].T-evaluate(rows+([] if k else cor),t)[:,:2])
    slow={0.:5}
    local={n:5,2*n:4,3*n:3,4*n:2,77713.7714681205:3,84334.66158130829:2}
    planets={}
    for c,i,amp,b,w in sorted(terms,key=rank,reverse=True):
        if c==2 or w<2 or min(abs(w-v) for v in [*local,*planets])<2: continue
        planets[w]=2 if len(planets)<12 else 1
        if len(planets)==32:break
    orders={"Sec":slow,"Per":local,"SP":slow|local,"Plan":planets,"Mix":slow|local|planets,
            "VFit":slow|local|planets,"MixA":slow|local|planets}[name]
    p=fit(t,y,orders)
    code=code.replace("const double lon = series","double lon = series").replace("const double lat = series","double lat = series")
    code=code.replace("    const Vector3 ecl =","    double x=(t+1.5)/2.501;\n"+render(p,["lon","lat"],.001/AS)+"\n    const Vector3 ecl =")
    return app(code,"scalar",True) if name in ["MixA","VFit"] else code
classic="Now Raw Ab FixR FW FA Sec Per SP Plan Mix MixA V24 V72 V200 VFit Full".split()
if __name__=="__main__":
    from build import build
    from measure import measure
    for name in sys.argv[1:] or classic:
        build(name,traditional(name))
        measure(name)
