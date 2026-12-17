import fit, pickle, numpy as np
from fit import train, model, deduct, peaks, apply
train[:,:2]-=np.fromfile("retime.bin").reshape(-1,2)
lp=model(0,[(0,12),(.1,2),(.36903,6)],train)+model(2,[(0,1)],train)
tilt=model(1,[(1336.85522,9),(1342.22783,10)],train)
v=deduct(lp+tilt)
a=np.empty((0,20))
for n in (32,48,48,64,64,80):
    q=peaks(v,n,[])
    apply(v,q)
    a=np.vstack((a,q))
with open('retime.pkl','wb') as f:pickle.dump(dict(ret=lp+tilt,freq=a,offset=train[:,0].mean()),f)
