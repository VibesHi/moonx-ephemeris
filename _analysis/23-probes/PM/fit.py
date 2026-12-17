"""Fit only to half-integer TT days. Run in scratch once ref.cpp has completed."""
import ctypes as ct
from itertools import product
from pathlib import Path
import numpy as np
import re
dll=ct.CDLL('./fit.dylib')
ptr=np.ctypeslib.ndpointer(np.float64,flags='C_CONTIGUOUS')
dll.project.argtypes=[ptr,ct.c_int,ptr,ptr,ct.c_bool]
dll.ile.argtypes=[ct.c_int,np.ctypeslib.ndpointer(np.int32,flags='C_CONTIGUOUS'),ptr,ptr,ct.c_bool]
n=1826250
x=(np.arange(n)+.5)*(2/n)-1
t=25*x-15
train=np.fromfile('train.bin').reshape(n,3)
cheb=np.polynomial.chebyshev
def model(j,terms,goal):
    # Solve small Gram system blockwise.
    def design(u):
        z=[]
        for f,d in terms:
            a=cheb.chebvander(u,d)
            if f:
                arg=2*np.pi*f*(25*u[:,None])
                z.extend((a*np.cos(arg),a*np.sin(arg)))
            else:z.append(a)
        return np.column_stack(z)
    gram=rhs=0
    for i in range(0,n,32768):
        lo=slice(i,i+32768)
        b=design(x[lo])
        gram+=b.T@b
        rhs+=b.T@goal[lo,j]
    q=np.linalg.solve(gram,rhs)
    rows=[]
    for f,d in terms:
        for ph in range(1+int(bool(f))):
            a=cheb.cheb2poly(q[:d+1]);q=q[d+1:]
            rows.append((j,f,ph,a))
    return rows

def deduct(rows):
    v=train.copy()
    for j,f,ph,a in rows:
        phi=(2*np.pi*25*f)*x
        v[:,j]-=np.polynomial.polynomial.polyval(x,a)*(np.sin(phi) if ph else np.cos(phi))
    return v

def amp(a):
    return np.sqrt(np.mean(a*a,axis=0))
def spectrum(y):
    return np.abs(np.fft.rfft(y,axis=0))*2/len(y)

def extend(y):
    # Exclude every term already in AddSol or AddN. Also exclude pure sign reversals.
    src=Path('src/moon/lunar_series.cpp').read_text()
    old=set()
    for s in re.findall(r'Add(?:Sol|N)\(ctx,([^;]+)\);',src):
        p=tuple(map(int,s.split(',')[-4:]))
        old.update([p,tuple(-v for v in p)])
    print('existing +/-',len(old))
    spec=spectrum(y)
    selected=[]
    for p in product(range(-4,5),range(-3,4),range(-4,5),range(-6,7)):
        f=np.dot(p,[1325.55241,99.99736,1342.22783,1236.85309])
        if f<.1 or f>=18262.5 or p in old:continue
        i=round(f*50)
        if np.max(spec[i-1:i+2]*[1,2,.55])>.015:selected.append(p)
    idx=np.array(selected,dtype='i')
    c=np.zeros((3,len(idx),5))
    dll.ile(len(idx),idx,c,y,False)
    c=c.sum(0)
    c[:,:3]/=c[:,[3,3,4]]
    c[abs(idx[:,2])%2==0,1]=0
    c[np.ix_(abs(idx[:,2])%2==1,[0,2])]=0
    z=np.linalg.norm(c[:,:3]*[1,2,.55],axis=1)
    ids=np.argsort(-z)
    print('ILE',len(idx),np.sum(z>.02),idx[ids[:6]],c[ids[:6],:3])
    return np.column_stack((idx[ids],c[ids]))

def apply_ile(v,r):
    dll.ile(len(r),np.ascontiguousarray(r[:,:4],dtype='i'),np.ascontiguousarray(r[:,4:]),v,True)

def peaks(y,limit,prior):
    # Select local maxima, optimize within the bin using block demodulation.
    # Quadratic sine/cosine envelopes. Prefer frequencies with coherent power.
    scores=np.linalg.norm(spectrum(y)*[1,2,.5],axis=1)
    peaks=np.where((scores>np.roll(scores,1))&(scores>np.roll(scores,-1)))[0]
    peaks=peaks[peaks>24]
    chosen=[]
    for k in peaks[np.argsort(-scores[peaks])]:
        if all(abs(k-b)>2 for b in chosen) and all(abs(k-50*b)>1.65 for b in prior):
            chosen.append(k)
            if len(chosen)==limit+24:break
    fs=np.array(chosen)/50
    corr=np.empty((len(fs),50,2,3))
    dll.project(y,len(fs),fs,corr,False)
    z=(corr[:,:,0]-1j*corr[:,:,1])*(2/36525)
    u=np.arange(-49,50,2)/50
    shifts=np.arange(-80,81)/100
    basis=np.exp(-1j*np.pi*shifts[:,None]*u)
    b=np.column_stack([np.ones(50),u,u**2])
    pinv=np.linalg.pinv(b)
    rows=[]
    for j,f in enumerate(fs):
        q=basis@(z[j]*[1,2,.50])
        k=np.linalg.norm(q,axis=1).argmax()
        df=shifts[k]
        coef=pinv@(z[j]*basis[k,:,None])/np.sinc(df/50)
        energy=np.mean(abs(b@coef)**2,axis=0)
        coef[:,energy<.003*max(energy)]=0
        # Keep latitude-only lines separate for compact SIMD packing.
        if (energy*[1,4,.25]).argmax()==1:coef[:,[0,2]]=0
        else:coef[:,1]=0
        rows.append((np.sqrt(energy@[1,4,.25]),f+df/50,*np.r_[coef.real,-coef.imag].flat))
    return np.array(sorted(rows,reverse=True)[:limit])

def apply(v,a):
    dll.project(v,len(a),a[:,1].copy(),a[:,2:].copy(),True)

if __name__=='__main__':
    import pickle
    const=-train[:,0].mean()
    meanrange=train[:,2].mean()
    print('bias',const,meanrange)
    sec=model(0,[(0,10)],train)+model(2,[(0,1)],train)
    lp=model(0,[(0,12),(.1,2),(.36903,6)],train)+model(2,[(0,1)],train)
    tilt=model(1,[(1336.85522,9),(1342.22783,10)],train)
    slow=lp+tilt
    y=deduct(slow)
    print('slow',amp(y))
    extra=extend(y)
    answers=dict(sec=sec,lp=lp,tilt=tilt,slow=slow,extra=extra,meanrange=meanrange,offset=const)
    for count in (0,32):
        v=y.copy()
        if count:apply_ile(v,extra[:count])
        print('after ILE',count,amp(v))
        allrows=np.empty((0,20))
        for step in (32,48,80,96,128,160,192):
            a=peaks(v,step,allrows[:,1])
            allrows=np.vstack([allrows,a])
            apply(v,a)
            print('batch',len(allrows),amp(v),'leading',a[:4,:2],flush=True)
        answers[count]=allrows
        with open('fit.pkl','wb') as f:pickle.dump(answers,f)
