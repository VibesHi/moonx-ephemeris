"""Cross-check published output, TT timing, retarded distance, near-maximum sampling."""
from measure import *
if __name__=="__main__":
    a,e=read(),read("events")
    r=np.load(D/"retgrid.npy")
    for name in ("Now","C320","C720","Y320","Y640","Z400"):
        lib=ct.CDLL(str(D/(name+".dylib")))
        (l,b,r0),n=check(lib,a[18])
        dl=wrap(l-apparent(a))*AS
        m=json.loads((D/(name+".api")).read_text())
        assert abs(np.mean(dl**2)**.5-m[whole]["l"][2])<1e-6
        print(name,n,"daily",stats(a[0],distance=(r0-r)*j.AU_KM)[whole],flush=True)
        if name not in ("Now","Z400"):
            dn=dl-(a[19]-a[11])*AS
            print("residual with nutation removed",stats(a[0],longitude=dn)[whole])
        v=np.load(D/(name+".dt.npy"))
        old=np.load(D/"Now.dt.npy")
        for y,z in [(-2000,3001),(1900,2100),(2020,2031)]:
            k=(e[0]>=day(y))&(e[0]<day(z))
            print(name,y,z,"within 5s",int(np.sum(abs(v[k])<=5)),"same TT minute",
                  int(np.sum(np.round((e[0][k]*86400+v[k])/60)==np.round(e[0][k]*1440))),
                  "shift",stats(e[0],seconds=v-old)[str(y)+".."+str(z)])
    ut=day(2026)
    inputs=np.array([ut]);tt=np.empty(1)
    lib.times(1,ptr(inputs),ptr(tt))
    print("2026 model",(tt[0]-ut)*86400)
    print("TDB",stats(a[0],s=a[21])[whole])
    print("s/arcsec",np.min(86400/AS/e[23]),np.max(86400/AS/e[23]))
    # Subday check around daily peaks. One common grid spanning +/- 1 day.
    de=j.De441(DE)
    for name in ("Now","C720","Z400"):
        lib=ct.CDLL(str(D/(name+".dylib")))
        m=json.loads((D/(name+".api")).read_text())
        t0=np.array([float((np.datetime64(w[key][4])-np.datetime64('2000-01-01T12:00:00')).astype(int))/86400
                     for w in list(m.values())[:51] for key in ["l","b"]])
        t=np.unique((t0[:,None]+np.arange(-48,49)/48).ravel())
        t=t[(t>=day(-2000))&(t<day(3001))]
        ref=truth(de,t)
        (l,b,_),_=check(lib,ref[18])
        print(name,"half-hour check",stats(t,l=wrap(l-apparent(ref))*AS,b=(b-ref[6])*AS)[whole])
