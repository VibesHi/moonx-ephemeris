import subprocess as sp
from pathlib import Path
import numpy as np
import sys
from build import variants
names=sys.argv[1:] or [n for n in variants if Path(n+'.size').exists()]
rng=np.random.default_rng(23)
speeds={k:[] for k in names}
for j in range(7):
    for v in rng.permutation(names):
        out=sp.check_output(['./'+v],text=True)
        speeds[v].append(list(map(float,out.split())))
for k,a in speeds.items():
    np.savetxt(k+'.ns',a)
    b=np.min(np.array(a)[:,:7],axis=1)
    print(k,np.round(np.median(b),2),np.round(b,1))
