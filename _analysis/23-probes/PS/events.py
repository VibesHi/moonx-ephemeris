from measure import *
from setup import run,sp,shutil,Path
def astro():
    files=sp.check_output(["bash","-c",'. tests/sources.sh; echo "$MDC_ASTRO_SRCS"'],text=True).split()
    obj=[]
    for f in files+[P/"events.cpp"]:
        if isinstance(f,str):
            shutil.copyfile(f,D/f)
            f=D/f
        o=D/"O2"/(f.stem+".o")
        run("clang++","-std=c++17","-O2","-Isrc","-c",f,"-o",o)
        obj.append(o)
    return obj
def events(name,objs):
    core=[D/"O2"/(Path(f).stem+".o") for f in (D/"core").read_text().split() if "solar_series.cpp" not in f]
    libfile=D/(name+"-astro.dylib")
    run("clang++","-shared",*core,*objs,D/"O2"/(name+".o"),"-o",libfile)
    lib=ct.CDLL(str(libfile))
    a=read("events")
    out=np.empty((len(a[0]),3))
    n=lib.crossings(len(a[0]),ptr(a[18]),ptr(a[22]),ptr(out))
    assert n==len(out)
    tt,ut,residual=out.T
    dt=(tt-a[0])*86400
    rmax=float(abs(residual).max()*AS)
    assert max(abs(dt))<2200 and rmax<.0004,(name,max(abs(dt)),rmax)
    m=json.loads((D/(name+".json")).read_text())
    offset=dt-(ut-a[18])*86400
    diff=abs(m[whole]["t"][2]-np.mean(dt**2)**.5)
    assert diff<.001
    for key,mask in [("t",a[22]>=0),("q",a[22]%3==0),("s",a[22]%3!=0)]:
        for k,v in stats(a[0,mask],**{key:dt[mask]}).items(): m[k].update(v)
    m["public"]=[n,rmax,float(np.max(abs(offset))),float(diff)]
    np.save(D/(name+".dt"),dt)
    (D/(name+".api")).write_text(json.dumps(m))
    print(name,m[whole]["t"],m["public"],flush=True)
if __name__=="__main__":
    objs=astro()
    for name in sys.argv[1:]:events(name,objs)
