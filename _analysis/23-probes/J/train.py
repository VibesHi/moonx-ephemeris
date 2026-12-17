# Only the training that contributes to J. PS and PM remain read-only.
import os, pickle, sys
from pathlib import Path
import numpy as np
probes=Path(__file__).resolve().parent.parent
if sys.argv[1]=='moon':
    sys.path.insert(0,str(probes/'PM'))
    from fit import model,train,deduct,peaks,apply
    slow=(model(0,[(0,12),(.1,2),(.36903,6)],train)+model(2,[(0,1)],train)
          +model(1,[(1336.85522,9),(1342.22783,10)],train))
    with open('fit.pkl','wb') as f:pickle.dump(dict(slow=slow),f)
    # First six batches of PM/refine.py. Retain the full last batch during selection.
    residual=deduct(slow)
    rows=[]
    for n in (32,48,48,64,64,80):
        a=peaks(residual,n,[])
        rows.append(a)
        apply(residual,a)
    np.save('refine.npy',np.vstack(rows))
else:
    sys.path.insert(0,str(probes/'PS'))
    from truth import truth,j,DE,day,D
    from rangefit import distance
    from fit import train,basis
    from extra import learn
    if sys.argv[1]=='basis':
        # Store only source records necessary to recover the PS carriers, in original order.
        rows=(D/'VSOP87B.ear').read_text().splitlines()
        basis_set=set(basis())
        picked={}
        for i,line in enumerate(rows):
            if line.startswith(" VSOP"):continue
            w=float(line.split()[-1])
            rank=abs(float(line.split()[-3]))*np.sqrt((4**(2*int(line[4])+1)+1)/(5*(2*int(line[4])+1)))
            if w in basis_set and (w not in picked or picked[w][0]<rank):picked[w]=rank,i
        print('\n'.join(rows[i].rstrip() for i in sorted(i for _,i in picked.values())))
    else:
        de=j.De441(DE)
        a=truth(de,np.arange(day(-2000)+.371,day(3001),10.))
        np.save(D/'train',a)
        np.save(D/'rettrain',distance(de,a))
        train()
        learn()
