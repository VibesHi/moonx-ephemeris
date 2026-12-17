from setup import D, P, run, sp
import sys, re, json, statistics
def build(name,code):
    src=D/"src/sun"/(name+".cpp")
    src.write_text(code)
    for opt in ("O2","Os"):
        obj=D/opt
        obj.mkdir(exist_ok=True)
        args=["clang++","-std=c++17","-"+opt,"-I.","-Isrc"]
        if opt=="Os": args+=["-ffunction-sections","-fdata-sections"]
        objects=[]
        def compile(f):
            f=D/f
            o=obj/(f.stem+".o")
            if not o.exists() or o.stat().st_mtime_ns<f.stat().st_mtime_ns:
                run(*args,"-c",f,"-o",o)
            return o
        for f in (D/"core").read_text().split():
            objects.append(compile(src if "solar_series.cpp" in f else f))
        if opt=="O2":
            run("clang++","-shared",*objects,compile(P/"check.cpp"),"-o",D/(name+".dylib"))
        else:
            lib=obj/(name+".dylib")
            run("clang++","-shared","-Wl,-dead_strip",*objects,"-o",lib)
            m=sp.check_output(["size","-m",lib],text=True)
            (obj/(name+".size")).write_text(m)
            size=[sum(map(int,re.findall(r'Section .*?__'+key+r'\s*:\s*(\d+)',m))) for key in ["text","const"]]
            print(name,size,flush=True)
        run("clang++",*objects,compile("timing.cpp"),"-o",obj/name)

def bench(names):
    for name in names:
        m=(D/"Os"/(name+".size")).read_text()
        size=[sum(map(int,re.findall(r'Section .*?__'+key+r'\s*:\s*(\d+)',m))) for key in ["text","const"]]
        assert min(size)>0
        row=dict(size=size)
        for opt in ("O2","Os"):
            runs=[float(sp.check_output([D/opt/name]).split()[0]) for _ in range(3)]
            row[opt]=runs
        print(name,size,*(statistics.median(row[o]) for o in ("O2","Os")),flush=True)
        (D/(name+".cost")).write_text(json.dumps(row))
if __name__=="__main__": bench(sys.argv[1:])
