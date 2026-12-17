"""Recover the astrometric range for the final candidates and distance checks."""
from truth import *
def distance(e,a):
    r=[]
    for j0 in range(0,a.shape[1],32000):
        block=a[:,j0:j0+32000]
        jd=2451545.+block[0]+block[21]/86400
        earth=e.earth(jd)
        dt=block[12]*j.AU_KM/(299792.458*86400)
        for k in range(3):
            s=e.position(j.SUN,jd-dt)
            km=np.linalg.norm(s-earth,axis=1)
            dt=km/(299792.458*86400)
        r.append(km/j.AU_KM)
    return np.concatenate(r)
def retarget(p,extra):
    from fit import basis,keys_for,design
    g=np.load(D/("extra.npz" if extra else "gram.npz"))
    f=basis()
    if extra: f.update({float(w):0 for w in g["w"]})
    idx=[i for i,(w,k,j0) in enumerate(keys_for(f)) if w in p]
    sub={w:d for w,d in f.items() if w in p}
    t=read("train")[0]/365250
    y=(np.load(D/"rettrain.npy")-1)*AS
    h=np.zeros(len(idx))
    for i in range(0,len(t),12000):
        h+=design(t[i:i+12000],sub)@y[i:i+12000]
    G=g["G"][np.ix_(idx,idx)]
    if extra:G+=np.eye(len(idx))*.000001
    for (w,k,j0),v in zip(keys_for(sub),np.linalg.solve(G,h)):p[w][k,j0,2]=v

if __name__=="__main__":
    e=j.De441(DE)
    for name in ("train","grid"):
        a=read(name)
        r=distance(e,a)
        print(name,len(r),np.max(abs(r-a[12]))*j.AU_KM)
        np.save(D/("ret"+name),r)
