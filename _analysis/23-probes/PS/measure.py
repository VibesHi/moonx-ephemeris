from truth import *
import json
years=list(range(-2000,3001,100))
bins=[(y,min(y+100,3001)) for y in years]+[(-2000,3001),(1700,2300),(1900,2100),(2020,2031),(-2000,-1500)]
def date(t):
    return str(np.datetime64('2000-01-01T12:00:00')+np.timedelta64(round(t*86400),'s'))
def stats(epochs,**series):
    out={}
    for y,z in bins:
        sl=slice(*np.searchsorted(epochs,[day(y),day(z)]))
        def measures(x):
            v=x[sl]
            if not len(v): return []
            i=abs(v).argmax()
            return [len(v),float(v.mean()),float(np.mean(v*v)**.5),float(v[i]),date(epochs[sl][i])]
        out[str(y)+".."+str(z)]={k:measures(x) for k,x in series.items()}
    return out
whole="-2000..3001"
def check(lib,ut,stride=1):
    out=np.empty((len(ut),3))
    n=lib.check(len(ut),stride,ptr(ut),ptr(out))
    assert n>0 and np.all(np.isfinite(out)),n
    return out.T,n
def budget(a,lib,ld,bd):
    g=np.empty((len(ld),2))
    lib.geom(len(ld),ptr(a[0]),ptr(g))
    b={}
    for i,c in enumerate("lb"):
        orbit=wrap(g[:,i]-(a[19] if not i else 0)-a[14+i])*AS
        frame=wrap(a[14+i]-a[1+i])*AS
        light=wrap(a[3+i]-a[1+i])*AS
        aberr=wrap(a[5+i]-a[3+i])*AS
        fixed=wrap(a[7+i]-a[3+i])*AS
        nut=(a[20]-a[11])*AS if not i else np.zeros(len(ld))
        total=(ld,bd)[i]
        shortcut=total-orbit-frame-nut
        for key,x in zip(["orbit","frame","geo","light","aberr","fixed","proxy","shortcut","nut","total"],
                         [orbit,frame,orbit+frame,light,aberr,fixed,shortcut-fixed,shortcut,nut,total]):
            b[c+key]=x
    b["simple"]=(-20.4898/a[12])-b["llight"]-b["laberr"]
    b["emb"]=wrap(a[9]-a[1])*AS
    s=stats(a[0],**b)
    (D/"budget.json").write_text(json.dumps(s))
    for k,v in s[whole].items(): print(k,*v)
def measure(name):
    a,e=read(),read("events")
    lib=ct.CDLL(str(D/(name+".dylib")))
    (l,b,r),n=check(lib,a[18],113)
    dl=wrap(l-apparent(a))*AS
    db=(b-a[6])*AS
    if name=="Now": budget(a,lib,dl,db)
    res=stats(a[0],l=dl,b=db,r=(r-a[12])*149597870.7,ret=(r-np.load(D/"retgrid.npy"))*149597870.7)
    ut=e[18].copy()
    for i in range(4):
        (ll,_,_),ne=check(lib,ut)
        error=wrap(ll-e[22]*np.pi/6)
        if i!=3: ut-=error/e[23]
    residual=float(np.max(abs(error))*AS)
    assert residual<.00001,(name,residual)
    tt=np.empty_like(ut)
    lib.times(len(ut),ptr(ut),ptr(tt))
    dt=(tt-e[0])*86400
    for key,mask in [("t",e[22]>=0),("q",e[22]%3==0),("s",e[22]%3!=0)]:
        for k,v in stats(e[0,mask],**{key:dt[mask]}).items(): res[k].update(v)
    res["checks"]=[n,ne,residual]
    (D/(name+".json")).write_text(json.dumps(res))
    print(name,*[str((round(v[2],5),round(v[3],5))) for v in res[whole].values()],n,ne,residual,flush=True)
if __name__=="__main__":
    for name in sys.argv[1:]: measure(name)
