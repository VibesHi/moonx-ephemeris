"""Re-measure PS's pre-existing C720 binary as a diagnostic only. All J builds are portable."""
from pathlib import Path
import numpy as np
import sys, os, re, ctypes
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parent/'PS'))
from measure import check,wrap,AS
T=Path(os.environ['T'])
ref=np.memmap(T/'ref',float,'r').reshape(-1,27)[8:-8]
base=np.memmap(T/'today/positions',float,'r').reshape(-1,42)
best=np.memmap(T/'candidate/positions',float,'r').reshape(-1,42)
tt=np.arange(len(ref))-1460970.
ut=tt-base[:,41]/86400.
lib=ctypes.CDLL(sys.argv[1])
(l,b,r),n=check(lib,ut)
dl=wrap(l-ref[:,0])*AS
debiased=dl-base[:,6]
fields=[dl,debiased,debiased+best[:,6],(b-ref[:,1])*AS,r*149597870.7-ref[:,2]]
# PM argument model. Vary only the truncation.
source=(here/'src/math/nutation2000b.cpp').read_text()
rows=re.findall(r'\{\{([^{}]+)\}, \{([^}]+)\}\}',source)
assert len(rows)==77
sizes=[5,12,24,30,34,40,50,77]
out=np.empty((len(tt),2*len(sizes)))
for k in range(0,len(tt),24000):
    q=slice(k,k+24000)
    t=tt[q]/36525.
    args=np.array([
        485868.249036+t*(1717915923.2178+t*(31.8792+t*(.051635-.00024470*t))),
        1287104.79305+t*(129596581.0481+t*(-.5532+t*(.000136-.00001149*t))),
        335779.526232+t*(1739527262.8478+t*(-12.7512+t*(-.001037+.00000417*t))),
        1072260.70369+t*(1602961601.2090+t*(-6.3706+t*(.006593-.00003169*t))),
        450160.398036+t*(-6962890.5431+t*(7.4722+t*(.007702-.00005939*t)))])%1296000/AS
    p=e=0
    for i,(m,c) in enumerate(rows,1):
        a,b,d,h,j,f=map(int,c.split(','))
        z=np.array(list(map(int,m.split(','))))@args
        u,v=np.sin(z),np.cos(z)
        p=p+(a+b*t)*u+d*v
        e=e+(h+j*t)*v+f*u
        if i in sizes:
            col=2*sizes.index(i)
            out[q,col]=(p*1e-7-.000135)*(1+.4697e-6-2.7774e-6*t)-ref[q,6]*AS
            out[q,col+1]=(e*1e-7+.000388)*(1-2.7774e-6*t)-ref[q,7]*AS
assert np.max(abs(out[:,-2:]-best[:,6:8]))<1e-7
np.column_stack([*fields,out]).tofile(T/'controls')
print('PS C720',n,np.std(dl),np.sqrt(np.mean(dl*dl)),np.max(abs(dl)))
print('prefix',np.sqrt(np.mean(out*out,axis=0)))
