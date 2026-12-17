"""Train additional free frequencies on the pre-nutation residual only."""
from fit import *
def learn():
    t,y=dataset(read("train"))
    y=y[:,3:6].copy()
    f=basis()
    m=len(keys_for(f))
    g=np.load(D/"gram.npz")
    G0,H0=g["G"],g["H"][:,3:6]
    c=np.linalg.solve(G0,H0)
    residual=y.copy()
    for j in range(0,len(t),12000):
        residual[j:j+12000]-=design(t[j:j+12000],f).T@c
    N=2**21
    amp=np.abs(np.fft.rfft(residual[:,0],N))
    w=np.fft.rfftfreq(N,10/365250)*np.pi*2
    pk=np.where((amp[1:-1]>amp[2:])&(amp[1:-1]>amp[:-2]))[0]+1
    extra={}
    for i in pk[amp[pk].argsort()[::-1]]:
        if not (60<w[i]<45000):continue
        if min(abs(w[i]-v) for v in [*f,*extra])<.95:continue
        extra[float(w[i])]=0
        if len(extra)==240:break
    z=len(keys_for(extra))
    G,H=np.zeros((m+z,m+z)),np.zeros((m+z,3))
    G[:m,:m],H[:m]=G0,H0
    for j in range(0,len(t),12000):
        A=design(t[j:j+12000],f|extra)
        G[m:]+=A[m:]@A.T
        H[m:]+=A[m:]@y[j:j+12000]
    G[:m,m:]=G[m:,:m].T
    print(len(extra),np.linalg.cond(G))
    np.savez(D/"extra",G=G,H=H,w=list(extra))
def improved(count):
    g=np.load(D/"extra.npz")
    f=basis()|{float(w):0 for w in g["w"]}
    keys=keys_for(f)
    G,H=g["G"],g["H"]
    G+=np.eye(len(G))*.000001
    c=np.linalg.solve(G,H)
    weights=np.array([1.,.55,.14])
    energy={w:0. for w in f}
    for (w,k,j),v in zip(keys,c):
        energy[w]+=np.sum((weights*v)**2)/(2*k+1)
    sel=sorted(f,key=lambda w:-energy[w])[:count]
    idx=[i for i,(w,k,j) in enumerate(keys) if w in sel]
    B=np.linalg.solve(G[np.ix_(idx,idx)],H[idx])
    p={w:np.zeros((f[w]+1,2,3)) for w in sel}
    for i,c in zip(idx,B):
        w,k,j=keys[i]
        p[w][k,j]=c
    print(count,"extra frequencies",len(set(p)-set(basis())),flush=True)
    return p
if __name__=="__main__": learn()
