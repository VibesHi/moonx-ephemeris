import ctypes as ct, sys
import numpy as np
from setup import D, DE, P
sys.path.insert(0,str(P.parents[2]/"tools/planets"))
import de441 as j
AS=648000/np.pi
def wrap(x): return (x+np.pi)%(2*np.pi)-np.pi
def ptr(x):
    assert x.dtype==np.float64 and x.flags.c_contiguous
    return ct.c_void_p(x.ctypes.data)
def day(y):
    return float((np.datetime64(f"{int(y):05d}-01-01" if y<0 else f"{int(y):04d}-01-01")-np.datetime64("2000-01-01")).astype(int))-.5
def truth(e,tt):
    lib=ct.CDLL(str(D/"ref.dylib"))
    lib.epochs.restype=lib.project.restype=None
    data=np.empty((len(tt),22))
    data[:,0]=tt
    for start in range(0,len(tt),24000):
        t=np.ascontiguousarray(tt[start:start+24000])
        d=np.empty_like(t)
        lib.epochs(len(t),ptr(t),ptr(d))
        jd=2451545.+t+d/86400
        C=299792.458*86400
        emb=e.position(j.EMB,jd)
        earth=emb-e.position(j.MOON,jd)/(1+j.EMRAT)
        vel=(e.velocity(j.EMB,jd)-e.velocity(j.MOON,jd)/(1+j.EMRAT))/C
        s=e.position(j.SUN,jd)
        g=s-earth
        p=g
        for k in range(3):
            p=e.position(j.SUN,jd-np.linalg.norm(p,axis=1)/C)-earth
        f=e.position(j.SUN,jd-1/173.1446326846693)-earth
        x=np.column_stack([g/j.AU_KM,p/j.AU_KM,vel,f/j.AU_KM,(s-emb)/j.AU_KM])
        o=np.empty((len(t),20))
        lib.project(len(t),ptr(t),ptr(x),ptr(o))
        data[start:start+len(t),1:21]=o
        data[start:start+len(t),21]=d
    return data.T.copy()
def read(name="grid"): return np.load(D/(name+".npy"),mmap_mode="r")
def apparent(a): return a[5]+a[11]
if __name__=="__main__":
    e=j.De441(DE)
    first,last=day(-2000),day(3001)
    for name,t in (("train",np.arange(first+.371,last,10.)),("grid",np.arange(first,last+1))):
        a=truth(e,t)
        print(name,a.shape, t[0],t[-1],np.abs(a[21]).max(),np.max(np.abs(wrap(a[1]-a[14])))*AS,flush=True)
        np.save(D/name,a if name=="train" else a[:,:-1])
    lon=np.unwrap(apparent(a))
    speed=np.diff(lon)
    step=np.pi/6
    m=np.arange(np.ceil(lon[0]/step),np.ceil(lon[-1]/step))
    h=m*step
    assert np.all((speed>.015)&(speed<.019))
    k=np.searchsorted(lon,h)-1
    te=t[k]+(h-lon[k])/speed[k]
    for i in range(3):
        ev=truth(e,te)
        err=wrap(apparent(ev)-(m%12)*step)
        print(i,len(te),np.max(abs(err))*AS,flush=True)
        te=te-err/speed[k]
    assert np.max(abs(err))*AS<.00001
    np.save(D/"events",np.vstack((ev,m%12,speed[k])))
