"""Train compact of-date series. Save sufficient statistics to refit any subset."""
from series import *
def dataset(a):
    t=a[0]/365250
    centre=4.895+6283.32*t
    vals=[]
    for l,b,r in [(1,2,12),(5,6,12),(9,10,13)]:
        vals.extend((wrap(a[l]-centre),a[b],a[r]-1))
    return t,np.column_stack(vals)*AS
def basis():
    # Tight clusters are represented by polynomial amplitudes at one carrier.
    f={0.:7,n:6,2*n:5,3*n:4,4*n:3,5*n:2,3.523118349:3}
    for _,_,_,_,w in sorted(terms,key=rank,reverse=True):
        if min(abs(w-v) for v in f)<1.9:continue
        f[w]=4 if w in [77713.7714681205,84334.66158130829] else 3 if len(f)<35 else 2 if len(f)<100 else 1 if len(f)<250 else 0
        if len(f)>=480:break
    for w in f:
        if w<16: f[w]=6 if not w else 2 if w<4 else 1
    return f
def keys_for(f):
    return [(w,k,j) for w,d in f.items() for k in range(d+1) for j in range(2 if w else 1)]
def design(t,f):
    L=np.polynomial.legendre.legvander((t+1.5)/2.501,max(f.values())).T
    A=np.empty((len(keys_for(f)),len(t)))
    m=0
    for w,d in f.items():
        for j,fn in enumerate([np.cos,np.sin] if w else [np.cos]):
            stride=2 if w else 1
            A[m+j:m+stride*(d+1):stride]=fn(w*t)*L[:d+1]
        m+=(d+1)*(2 if w else 1)
    return A
def train():
    t,y=dataset(read("train"))
    f=basis()
    m=len(keys_for(f))
    print("basis",len(f),m,flush=True)
    G,H=np.zeros((m,m)),np.zeros((m,9))
    for j in range(0,len(t),12000):
        A=design(t[j:j+12000],f)
        G+=A@A.T
        H+=A@y[j:j+12000]
    print("condition",np.linalg.cond(G))
    np.savez(D/"gram",G=G,H=H)
def choose(count,mode=1):
    f=basis()
    keys=keys_for(f)
    g=np.load(D/"gram.npz")
    G,H=g["G"],g["H"][:,3*mode:3*mode+3]
    C=np.linalg.solve(G,H)
    weights=np.array([1.,.55,.14])
    energy={w:0. for w in f}
    for (w,k,j),c in zip(keys,C):
        energy[w]+=np.sum((weights*c)**2)/(2*k+1)
    sel=sorted(f,key=lambda w:-energy[w])[:count]
    orders={w:f[w] for w in sel}
    idx=[i for i,(w,k,j) in enumerate(keys) if w in sel]
    B=np.linalg.solve(G[np.ix_(idx,idx)],H[idx])
    p={w:np.zeros((k+1,2,3)) for w,k in orders.items()}
    for i,c in zip(idx,B):
        w,k,j=keys[i]
        p[w][k,j]=c
    return p
if __name__=="__main__":
    train()
    a=read()
    t,y=dataset(a[:,::37])
    for m in [1,2]:
        for count in [32,64,96,128,160,192,224,256,320,400,480]:
            p=choose(count,m)
            A=design(t,{w:len(v)-1 for w,v in p.items()})
            B=np.concatenate([v[:,:(2 if w else 1)].reshape(-1,3) for w,v in p.items()])
            e=y[:,3*m:3*m+3]-A.T@B
            print(m,count,len(B),np.sqrt(np.mean(e**2,axis=0)),np.max(abs(e),axis=0),flush=True)
