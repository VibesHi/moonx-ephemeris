from fit import *
from build import build,bench
from measure import measure
# Vectorized small terms. Angles are reduced in fp64, dominant terms use scalar libm.
def poly(fn,odd):
    c=np.polynomial.Chebyshev.interpolate(lambda x: fn(x*np.pi),11,domain=[-1,1]).convert(kind=np.polynomial.Polynomial)
    s=str(float(c.coef[10+odd]))+"f"
    for v in c.coef[8+odd::-2]:
        if abs(v)>1e-10:s="("+s+"*u+"+str(float(v))+"f)"
    return s
def grouped(p,vector,cut,portable):
    head={}
    groups={}
    for w,r in p.items():
        if not w or len(r)>5 or np.max(abs(r))>8:
            head[w]=r
            continue
        d=len(r)-1
        while d>0 and np.max(np.abs(r[d]*[1,.9,.45]))<cut:d-=1
        c=np.zeros_like(r[:d+1])
        for i in range(2):
            for j in range(3):
                z=np.polynomial.legendre.leg2poly(r[:d+1,i,j])
                c[:len(z),i,j]=z
        groups.setdefault(d,[]).append((w,c.reshape(-1)))
    s=render(head,["L","B","R"],1e-6)
    if vector:
        s+="""
    using Pair=double __attribute__((ext_vector_type(2)));
    using Quad=float __attribute__((ext_vector_type(4)));
    Quad sumL={},sumB={},sumR={};
    float arg=float(x);
"""
    for d,rows in sorted(groups.items()):
        h=6*(d+1)
        if vector:
            while len(rows)%4: rows.append((0,np.zeros(h)))
            s+="\n{struct Term {Pair a,b; Quad p["+str(h)+"];};\nstatic constexpr Term table[]={\n"
            for j in range(0,len(rows),4):
                ws,z=zip(*rows[j:j+4])
                v=[str(w/(2*np.pi)) for w in ws]
                s+="{{%s,%s},{%s,%s},{"%tuple(v)+",".join("{"+",".join(str(float(f)) for f in line)+"}" for line in np.array(z).T)+"}},\n"
            s+="""};
#pragma clang loop unroll(disable)
    for(const Term& e:table){
        Pair a=e.a*t,b=e.b*t;
        a-=__builtin_elementwise_roundeven(a); b-=__builtin_elementwise_roundeven(b);
        Quad q=2.f*__builtin_convertvector(__builtin_shufflevector(a,b,0,1,2,3),Quad);
        Quad u=q*q;
        Quad c=COS,sn=q*SIN;
""".replace("COS",poly(np.cos,0)).replace("SIN",poly(np.sin,1))
        else:
            s+="\n{struct Term {double w; float p["+str(h)+"];};\nstatic constexpr Term table[]={\n"
            s+="".join("{"+str(w)+",{"+",".join(str(float(v)) for v in coeff)+"}},\n" for w,coeff in rows)
            s+="""};
    for(const Term& e:table){
        double c=cos(e.w*t),sn=sin(e.w*t),arg=x;
"""
        for i in range(6):
            expr="e.p[%d]"%(d*6+i)
            for k in reversed(range(d)): expr="("+expr+"*arg+e.p[%d])"%(k*6+i)
            s+=("sum" if vector else "")+"LBR"[i%3]+"+="+("c" if i<3 else "sn")+"*"+expr+";\n"
        s+="}}\n"
    if vector:
        for v in "LBR":s+=v+"+="+"+".join("sum"+v+"["+str(j)+"]" for j in range(4))+";\n"
    if portable:
        s=s.replace("double c=cos(e.w*t),sn=sin(e.w*t),arg=x;",
            "double z=e.w*t/kTwoPi,q=2*(z-std::nearbyint(z)),u=q*q,arg=x;double c="+poly(np.cos,0)+",sn=q*"+poly(np.sin,1)+";")
    return s
def make(count=128,method="direct",vector=True,cut=.001,full=False,extra=False,ret=False,portable=False,packed=False):
    mode=2 if method=="emb" else 1 if method=="direct" else 0
    if extra:
        from extra import improved
        p=improved(count)
    else:
        p=choose(count,mode)
    src='#include "../math/nutation2000b.h"\n#include "../moon/lunar_series.h"\n'
    src+=base.split("SolarEcliptic ApparentSunEcliptic")[0]
    src+="""
SolarEcliptic ApparentSunEcliptic(double ut){
    double t0=TerrestrialTimeDays(ut);
    double tt=TIME;
    double t=tt/365250.,x=(t+1.5)/2.501,L=0,B=0,R=0;
""".replace("TIME","t0-1/kSpeedOfLightAuPerDay" if method=="shift" else "t0")
    if ret:
        from rangefit import retarget
        retarget(p,extra)
    body=grouped(p,vector,cut,portable)
    if packed:
        body="using Half=_Float16 __attribute__((ext_vector_type(4)));\n"+body.replace("Quad p[","Half p[")
        body=re.sub(r'e\.p\[\d+\]',r'__builtin_convertvector(\g<0>,Quad)',body)
    src+=body
    src+="""
    double dp,de;
    NUT(tt,dp,de);
    double l=4.895+6283.32*t+(L+dp)*kArcsecToRad,b=B*kArcsecToRad,r=1+R*kArcsecToRad;
""".replace("NUT","Nutation2000BFull" if full else "Nutation2000B")
    if mode==2:
        src+="""
    const auto m=CalcLunarSeries(tt/36525,LunarArgumentCorrection(tt/36525));
    double d=m.lonRad+dp*kArcsecToRad-l;
    double a=m.distAu/82.3005682214972154;
    double y=a*cos(m.latRad)*sin(d),z=r*sin(b)+a*sin(m.latRad),h=r*cos(b)+a*cos(m.latRad)*cos(d);
    l+=atan2(y,h); r=sqrt(h*h+y*y+z*z); b=asin(z/r);
"""
    if method in ("emb","scalar"):src+="l-=20.4898*kArcsecToRad/r;\n"
    return src+finish
def spec(name):
    kind=re.match("[A-Za-z]+",name)[0]
    count=int(name[len(kind):])
    return dict(count=count,method={"G":"scalar","E":"emb","H":"shift"}.get(kind,"direct"),
                vector=kind not in ("S","P"),full=kind in ("U","W","Z","K"),extra=kind in ("X","W","Y","Z","C","K"),
                ret=kind in ("Y","Z","P","F","C","K"),portable=kind=="P",packed=kind in ("C","K"),
                cut=.00025 if kind in ("X","W","Y","Z","C","K") else .001)
if __name__=="__main__":
    for name in sys.argv[2:]:
        if sys.argv[1]!="test":build(name,make(**spec(name)))
        if sys.argv[1]!="quick":measure(name)
        if sys.argv[1]=="quick":bench([name])
