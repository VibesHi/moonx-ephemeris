"""Generate in scratch, compile, size, and optionally measure one real core per strategy."""
from hashlib import sha256
from pathlib import Path
import pickle, re, subprocess as sp, sys, glob
import numpy as np
data=pickle.load(open('fit.pkl','rb'))
source=Path('src/moon/lunar_series.cpp').read_text(encoding='utf-8')
nut=Path('src/math/nutation2000b.cpp').read_text(encoding='utf-8')

# PM-moon.md records this snapshot. run.sh copies src/ into scratch without Git metadata.
BASELINE='21337aac4d523573d39427ce4d64e463f5de81be'
def check_baseline():
    for path,text,digest in (
        ('src/moon/lunar_series.cpp',source,'65819c9d706a9e6cb6a6632220d1b1fc1c0150b837724d66dfca4caa3fc92221'),
        ('src/math/nutation2000b.cpp',nut,'a25ab57730c70c121dd215f6bc93694086c301ff81b3d32e2e8fecd55d63f234'),
    ):
        if sha256(text.encode()).hexdigest()!=digest:
            raise ValueError(f'PM variants require src/ from {BASELINE}. {path} differs.')

def split_once(s,marker):
    count=s.count(marker)
    if count!=1:
        raise ValueError(f'lunar_series.cpp: expected exactly one {marker!r}, found {count}')
    return s.split(marker,1)

def replace_once(s,old,new):
    before,after=split_once(s,old)
    return before+new+after

def num(a):return repr(float(a))
def poly(a):
    s=num(a[-1])
    for q in a[-2::-1]:s=f'({num(q)} + u*{s})'
    return s
def rows(slow):
    s=''
    for j,f,ph,a in data[slow]:
        arg='sin' if ph else 'cos'
        factor=f'{arg}(kTwoPi * {num(f*25)} * u)*' if f else ''
        s+=f'    {["dl","db","dr"][j]} += {factor}{poly(a)};\n'
    return s

def more(count):
    s=''
    for i,r in enumerate(data['extra'][:count]):
        s+='    { double c,s; Term(ctx,'+','.join(str(int(v)) for v in r[:4])+',c,s);'
        for var,coef,val in zip(['dl','db','dr'],r[4:7],['s','s','c']):
            if coef:s+=f' {var}+={num(coef)}*{val};'
        s+=' }\n'
    return s

def psi(n):
    if n=='B':return 'double dp,de; Nutation2000BFull(tt,dp,de);'
    if n==0:return 'double dp,de; Nutation2000B(tt,dp,de);'
    # IERS 2003 argument polynomials (SOFA fal03/falp03/faf03/fad03/faom03).
    args=[
        '485868.249036+t*(1717915923.2178+t*(31.8792+t*(.051635-.00024470*t)))',
        '1287104.79305+t*(129596581.0481+t*(-.5532+t*(.000136-.00001149*t)))',
        '335779.526232+t*(1739527262.8478+t*(-12.7512+t*(-.001037+.00000417*t)))',
        '1072260.70369+t*(1602961601.2090+t*(-6.3706+t*(.006593-.00003169*t)))',
        '450160.398036+t*(-6962890.5431+t*(7.4722+t*(.007702-.00005939*t)))']
    s='double dp = -1350.; double t = tt/36525.;\n'
    for i,v in enumerate(args):s+=f'double a{i}=({v})/kArcsecPerRad;\n'
    a=re.findall(r'\{\{([^{}]+)\}, \{([^}]+)\}\}',nut)
    assert len(a)==77
    for m,c in a[:n]:
        mul=list(map(int,m.split(',')))
        p,q,r=map(int,c.split(',')[:3])
        ang='+'.join(f'{v}*a{i}' for i,v in enumerate(mul) if v)
        s+=f'{{double z={ang};dp+=({p}+({q})*t)*sin(z)+({r})*cos(z);}}\n'
    return s+'dp*=1e-7*(1.+.4697e-6-2.7774e-6*t);'

def make(slow='',ile=0,fft=0,nut=0,light='',off=0,dist=False,fast=True,raw=False,mode='vector'):
    check_baseline()
    if not fast and not raw and not light and not off and not dist:return source
    s='#include "../math/nutation2000b.h"\n'+source
    if raw:s=replace_once(s,'return EclipticGeoMoon(tt, LunarArgumentCorrection(tt / 36525.0));','return EclipticGeoMoon(tt, {});')
    block='    const double u=(centuriesTt+15.)/25.; double dl=0,db=0,dr=0;\n'
    if slow=='ret':
        data['ret']=pickle.load(open('retime.pkl','rb'))['ret']
    if slow:block+=rows(slow)
    if ile:block+=more(ile)
    if fft:
        from pack import generate
        terms=np.load('refine.npy') if mode=='compact' else data[32 if ile else 0]
        if slow=='ret':terms=pickle.load(open('retime.pkl','rb'))['freq']
        assert len(terms)>=fft
        body,call=generate(terms[:fft],mode)
        marker='LunarSeries CalcLunarSeries('
        s=replace_once(s,marker,body+'\n'+marker)
        block+=call
    if off:block+='dl+='+num(off)+';\n'
    if dist:block+='dr+='+num(data["meanrange"])+';\n'
    block+='out.lonRad+=dl/kArcsecPerRad;out.latRad+=db/kArcsecPerRad;out.distAu+=dr/kKmPerAu;\n'
    if slow!='ret':
        marker='    return out;\n}\n\nMoonEcliptic EclipticGeoMoon(double tt)'
        s=replace_once(s,marker,block+marker)
    if light:
        # Keep geometric range, change direction only.
        if light=='exact':
            extra='double T=(tt-series.distAu*kKmPerAu/(86400.*299792.458))/36525.;auto ret=CalcLunarSeries(T,LunarArgumentCorrection(T));series.lonRad=ret.lonRad;series.latRad=ret.latRad;'
        if light=='fixed':extra='series.lonRad-=.702847/kArcsecPerRad;'
        if slow=='ret':
            extra+=' double centuriesTt=tt/36525.; auto& out=series;\n'+block
        s=replace_once(s,'const LunarSeries series = CalcLunarSeries(tt / 36525.0, offsets);','LunarSeries series = CalcLunarSeries(tt / 36525.0, offsets);'+extra)
    if fast:
        s=split_once(s,'    // ECM spherical ->')[0]+psi(nut)+'''
    return {360.*Frac((series.lonRad+dp/kArcsecPerRad)/kTwoPi),series.latRad*kRadToDeg,series.distAu};
}
} // namespace mdc
'''
    return s

offset=.702847-data['offset']
variants={
    'base':dict(fast=False),'raw':dict(fast=False,raw=True),'direct':{},
    'range':dict(dist=True),'bias':dict(off=.85),'LT':dict(light='exact'),
    'G11':dict(light='exact',off=.85,dist=True),'fitLT':dict(light='exact',off=offset,dist=True),
    'mean':dict(off=-data['offset'],dist=True),'nut5':dict(nut=5),'nutB':dict(nut='B'),
    'sec':dict(slow='sec'),'long':dict(slow='lp'),'tilt':dict(slow='tilt'),
    'slow':dict(slow='slow'),'S5':dict(slow='slow',nut=5),
    'I32':dict(ile=32),'I96':dict(ile=96),'SI':dict(slow='slow',ile=32,nut=5),
    'P80':dict(fft=80),'S80':dict(slow='slow',fft=80),'A80':dict(slow='slow',fft=80,nut=5),
    'M80':dict(slow='slow',ile=32,fft=80,nut=5),
}
for i in [8,16,32,64,128,160,192,224,256,288,320,352,384,416,448,480,512,544,608,672,736]:
    variants['F'+str(i)]=dict(slow='slow',fft=i,nut=12)
    variants['M'+str(i)]=dict(slow='slow',ile=32,fft=i,nut=12)

for i in [128,256,384,416,480,512,544,576,608,640,672,736,800,928]:
    variants['Q'+str(i)]=dict(slow='slow',fft=i,nut=12,mode='compact')
variants['Q5']=dict(slow='slow',fft=544,nut=5,mode='compact')
variants['Q24']=dict(slow='slow',fft=544,nut=24,mode='compact')
variants['Rslow']=dict(slow='ret',light='exact',nut=5)
variants['R256']=dict(slow='ret',light='exact',nut=12,fft=256,mode='compact')
variants['portable']=dict(slow='slow',fft=80,nut=5,mode='scalar')
for count in (128,608):
    variants['B'+str(count)]=dict(slow='slow',fft=count,nut='B',mode='compact')
variants['N30']=dict(slow='slow',fft=480,nut=30,mode='compact')
def build(v):
    cpp=Path('src/moon/'+v+'.cpp')
    cpp.write_text(make(**variants[v]))
    common=['clang++','-std=c++17','-Isrc',str(cpp)]
    sp.run(common+['-O2','measure.o',*sorted(glob.glob('opt/*.o')),'-o',v],check=True)
    sp.run(common+['-Os','-ffunction-sections','-fdata-sections','-Wl,-dead_strip','-shared',*sorted(glob.glob('small/*.o')),'-o',v+'.dylib'],check=True)
    sizes=sp.check_output(['size','-m',v+'.dylib'],text=True)
    Path(v+'.size').write_text(sizes)
    total=sum(map(int,re.findall('Section __(?:text|const): (\\d+)',sizes)))
    output=sp.check_output(['./'+v],text=True)
    print(v,total,min(map(float,output.split()[:7])),flush=True)

if __name__=='__main__':
    action=sys.argv[1]
    for v in sys.argv[2:]:
        if action in ['build','both','test']:build(v)
        if action in ['run','both','test']:
            sp.run(['./'+v,v]+(['pos'] if action=='test' else []),check=True)
            print(v,'done',flush=True)
