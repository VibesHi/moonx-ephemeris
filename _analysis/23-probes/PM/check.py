import sys
import numpy as np
sys.path.insert(0,sys.argv[1])
import de441
e=de441.De441(sys.argv[2])
ref=np.fromfile('check.bin').reshape(-1,5,3)
t=np.arange(e.jd0+1.375,e.jd1,4)
assert len(ref)==len(t)
err=np.zeros(5)
for i in range(0,len(t),20000):
    u=t[i:i+20000]
    p,v=e.position,e.velocity
    a=np.stack([p(9,u),v(9,u),p(2,u),v(2,u),p(10,u)],axis=1)
    err=np.maximum(err,abs(a-ref[i:i+len(u)]).max(axis=(0,2)))
print(len(ref),err)
assert max(err)<1e-6
