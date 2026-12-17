from fit import *
import pickle
p=pickle.load(open("fit.pkl","rb"))
v=deduct(p['slow'])
q=np.empty((0,20))
for count in [32,48,48,64,64,80,80,64,64,64,64,64,64,64,64,64]:
    a=peaks(v,count,[])
    q=np.vstack((q,a))
    apply(v,a)
    print(len(q),amp(v))
np.save('refine.npy',q)
