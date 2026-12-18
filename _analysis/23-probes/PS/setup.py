"""Run from repository root with python3 -B. Cache inputs and all builds in PS scratch."""
from pathlib import Path
import hashlib, os, shutil, subprocess as sp
D=Path(os.environ.get("PS_OUT") or Path(os.environ["TMPDIR"])/"p23/PS").resolve()
DE=Path(os.environ.get("PS_DE") or Path(os.environ["TMPDIR"])/"de441/de441_rec125225_182977.bin")
P=Path(__file__).resolve().parent
def run(*args,wd=D):
    sp.run(args,cwd=wd,check=True)
def pin(path,digest,url=None):
    if url and not path.exists(): run("curl","-fsSL",url,"-o",path)
    assert hashlib.sha256(path.read_bytes()).hexdigest()==digest
if __name__=="__main__":
    D.mkdir(parents=True,exist_ok=True)
    pin(DE,"e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b")
    pin(D/"VSOP87B.ear","30a05a74b8bf65aeffffea7d329934b648dfbe186a06f6cce12b0d9403f896bb",
        "https://vizier.cfa.harvard.edu/ftp/cats/6/81/VSOP87B.ear")
    pin(D/"sofa.tar.gz","d9c10833cae8b4d9361a0ffda31ec361fd1262362025bec4d4e51a880150ace2",
        "https://www.iausofa.org/s/sofa_c-20231011tar.gz")
    sofa=D/"sofa/20231011/c/src"
    if not (D/"libsofa.a").exists():
        run("tar","-xzf","sofa.tar.gz")
        sources=[f.name for f in sofa.glob("*.c") if f.name!="t_sofa_c.c"]
        run("clang","-std=c99","-O2","-w","-I.","-c",*sources,wd=sofa)
        run("ar","rcs",D/"libsofa.a",*(f[:-2]+".o" for f in sources),wd=sofa)
        run("clang","-std=c99","-O2","-w","-I.","t_sofa_c.c",D/"libsofa.a","-o",D/"validate",wd=sofa)
    run(D/"validate")
    # The study measured 21337aa: take that revision's sources, file list and timing harness.
    base=D/"base"
    if not base.exists():
        base.mkdir()
        tree=sp.run(["git","archive","21337aa","--","src","tests/sources.sh","tests/bench/bench.cpp"],
                    check=True,capture_output=True).stdout
        sp.run(["tar","-xf","-","-C",base],input=tree,check=True)
    core=sp.check_output(["bash","-c",'. tests/sources.sh; echo "$MDC_CORE_SRCS"'],text=True,cwd=base).split()
    (D/"core").write_text(" ".join(core))
    for f in [*core,*(h.relative_to(base) for h in (base/"src").rglob("*.h"))]:
        (D/f).parent.mkdir(exist_ok=True,parents=True)
        shutil.copyfile(base/f,D/f)
    bench=(base/"tests/bench/bench.cpp").read_text()
    (D/"timing.cpp").write_text(bench.split('    Time("mdcGmst"')[0]+next(l for l in bench.splitlines() if 'Time("mdcSunEcliptic"' in l)+
        '\n    printf("%.3f %.12g\\n",gRows[0].nsPerCall,gSink);\n}\n')
    run("clang++","-std=c++17","-O2","-Isrc","-I"+str(sofa),"-shared",P/"ref.cpp",
        "src/math/frames.cpp","src/math/nutation.cpp","src/math/deltat.cpp","libsofa.a","-o","ref.dylib")
