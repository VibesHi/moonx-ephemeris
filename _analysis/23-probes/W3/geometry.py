"""NASA-style thresholds on the independent R sky and on published Bessel elements."""
import csv
import numpy as np
from fetch import W

A = 6378.137
E2 = 1-(1-1/298.257223563)**2
RS = np.radians(959.63/3600)*149597870.7/A
KP, KU, KJ = .272488, .272281, .2725076


def lunar(plane, k=KP, scale=None):
    x,y,d,z,r,dm,ds = plane.T
    gap = np.arcsin(np.hypot(x,y)/dm)
    pm,ps,s,m = (np.arcsin(u) for u in (1/dm,1/ds,RS/ds,k/dm))
    if scale is None:
        pen,umb = 1.01*pm+ps+s, 1.01*pm+ps-s
    else:
        pen,umb = [1.02*(scale*pm+ps+a) for a in (s,-s)]
    # Margins at penumbral, umbral and total contacts, arc length in km
    p,u,t = [(v-gap)*dm*A for v in (pen+m,umb+m,umb-m)]
    return np.select([t>=0,u>0,p>0],['T','P','N'],'-'), np.array([p,u,t,2*m*dm*A]).T


def poly(c,h):
    v=c[-1]
    for b in c[-2::-1]:
        v=b+v*h
    return v


def bessel():
    with (W/'eclipse_besselian_from_mysqldump2.csv').open() as f:
        rows = list(csv.DictReader(f))
    def col(k):
        return np.array([float(r[k]) for r in rows])
    coefficients = [[col(name+str(i)) for i in range(n)]
                    for name,n in zip(('x','y','d','l1','l2'),(4,4,3,3,3))]
    t0 = np.array([sum(int(v)/60**i for i,v in enumerate(r['td_ge'].split(':')))
                   for r in rows])-col('t0')
    t0 = (t0+12)%24-12
    t1,t2 = col('tan_f1'),col('tan_f2')
    def at(h):
        x,y,d,l1,l2 = (poly(c,h+t0) for c in coefficients)
        return x,y,np.radians(d),l1,-l2,t1,t2
    return col('luna_num').astype(int), at


def interpolate(data, kp=KP, ku=KU, rs=RS):
    inv = np.linalg.inv(np.vander([0.,-3.,-1.5,1.5,3.],increasing=True))
    c = np.einsum('ij,njk->ikn',inv,data[:,:5,:5])
    def at(h):
        x,y,d,z,r = poly(c,h)
        p,u = (rs+kp)/r, (rs-ku)/r
        cp,cu = np.sqrt(1-p*p),np.sqrt(1-u*u)
        return x,y,d,(kp+z*p)/cp,(ku-z*u)/cu,p/cp,u/cu
    check = abs(poly(c,.75)-data[:,5,:5].T)
    assert np.max(check[:2])*A < .001
    return at


def edge(x,y,d,b,c):
    # For an offset n at position angle v, maximize n.r + c*z
    # over the oblate Earth analytically, then minimize over v.
    # c = -tan f1, +tan f2, -tan f2 for penumbra, umbra, antumbra.
    cd,sd=np.cos(d),np.sin(d)
    v=np.arctan2(y,x)
    for _ in range(3):
        co,si=np.cos(v),np.sin(v)
        w=cd*si+sd*c
        s=np.sqrt(1+c*c-E2*w*w)
        v -= (x*si-y*co-E2*w*cd*co/s)/np.maximum(.5,x*co+y*si)
    co,si=np.cos(v),np.sin(v)
    return b+np.sqrt(1+c*c-E2*(cd*si+sd*c)**2)-x*co-y*si


def solar(at):
    def outside(h):
        x,y,d,p,u,t1,t2=at(h)
        return np.array([edge(x,y,d,p,-t1),edge(x,y,d,u,t2),edge(x,y,d,-u,-t2)])
    # Noncentral extrema differ slightly from the axis minimum.
    # Fit a local parabola and evaluate the true function at its vertex.
    step=.01
    m,l,r=outside(0),outside(-step),outside(step)
    h=np.clip(.5*step*(l-r)/np.minimum(l+r-2*m,-1e-12),-.03,.03)
    p,t,a=[outside(v)[i] for i,v in enumerate(h)]
    def path(h):
        x,y,d,_,u,_,t2=at(h)
        co,si=np.cos(d),np.sin(d)
        b2=1-E2*co**2
        q=1-x*x-y*y/b2
        z=-E2*co*si*y/b2+np.sqrt(np.maximum(q,0)*(1-E2)/b2)
        return q,u+z*t2
    # Maximize central clearance near greatest eclipse, then bracket
    # both ends of the central line. z is the near-side ellipsoid root.
    q=path(0)[0]
    ql,qr=path(-step)[0],path(step)[0]
    h0=.5*step*(ql-qr)/(ql+qr-2*q)
    central=path(h0)[0]>0
    ends=[]
    for sign in (-1,1):
        inside=h0.copy()
        outside_time=sign*3.1
        assert np.all(path(outside_time)[0]<0)
        for _ in range(37):
            mid=(inside+outside_time)/2
            mask=path(mid)[0]>0
            inside=np.where(mask,mid,inside)
            outside_time=np.where(mask,outside_time,mid)
        ends.append(inside)
    low=np.minimum(*[path(v)[1] for v in ends])
    left,right=ends
    for _ in range(34):
        h1=(left*2+right)/3
        h2=(left+right*2)/3
        up=path(h1)[1]<path(h2)[1]
        left,right=np.where(up,h1,left),np.where(up,right,h2)
    high=path((left+right)/2)[1]
    kind=np.where(central, np.where(high<=0,'A',np.where(low<=0,'H','T')),
                  np.select([t>0,a>0,p>0],['T','A','P'],'-'))
    side=[path(v)[1] for v in ends]
    return kind, np.array([p,np.maximum(t,a),low,high,path(0)[1],t,a,*side]).T*A
