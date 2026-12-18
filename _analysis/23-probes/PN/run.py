"""From repo root: python3 _analysis/23-probes/PN/run.py [grid events horizon check cost]

Set TMPDIR to a scratch directory. Builds and results go under $TMPDIR/p23/PN/.
For grid, events, horizon and check (including the default run), set SOFA_ZIP
to the unmodified IAU SOFA ANSI C 2023-10-11 long-name ZIP from tools/sunmoon/README.md.
It defaults to $TMPDIR/p23/sofa_dl/sofa_c-20231011.zip. Run cost or trace alone
without SOFA.
"""
import hashlib
import io
import json
import math
import os
from pathlib import Path
import re
import shutil
import subprocess as sp
import sys
import zipfile

here = Path(__file__).resolve().parent
root = here.parents[2]
assert all(name in ('grid','events','horizon','check','cost','trace') for name in sys.argv[1:])
if not os.environ.get('TMPDIR'):
    sys.exit('Set TMPDIR to a scratch directory')
scratch = Path(os.environ['TMPDIR']).resolve() / 'p23/PN'
sofa_zip = Path(os.environ.get('SOFA_ZIP', scratch.parent / 'sofa_dl/sofa_c-20231011.zip')).resolve()
out = scratch / ('-'.join(sys.argv[1:]) or 'results')
out.mkdir(parents=True, exist_ok=True)
src = out / 'src'
shutil.copytree(root / 'src', src, dirs_exist_ok=True)
os.chdir(out)
os.environ.update(TMPDIR=str(out), CLANG_MODULE_CACHE_PATH=str(out / 'modules'))
lists = sp.check_output(['bash', '-c', '. "$1"; echo "$MDC_CORE_SRCS"; echo "$MDC_ASTRO_SRCS"; echo "$MDC_PLANETS_SRCS"',
                         '_', root / 'tests/sources.sh'], text=True).splitlines()
core, astro, planets = [x.split() for x in lists]
subjects = sys.argv[1:] or ['grid', 'events', 'horizon', 'check', 'cost']
cases = [5, 8, 10, 13, 16, 20, 30, 40, 77]
files = sorted(p for p in src.rglob('*') if p.is_file())
manifest = ''.join(hashlib.sha256(p.read_bytes()).hexdigest()+'  '+str(p.relative_to(out))+'\n' for p in files)
Path('sources.sha256').write_text(manifest)
print('src', len(files), sum(p.stat().st_size for p in files), hashlib.sha256(manifest.encode()).hexdigest(), flush=True)

full = Path('src/math/nutation2000b.cpp')
stock = Path('src/math/nutation.cpp')
moon = Path('src/moon/lunar_series.cpp')
sun = Path('src/sun/solar_series.cpp')
F, S, M, U = [p.read_text() for p in (full, stock, moon, sun)]
rows = [list(map(int, re.findall(r'-?\d+', s))) for s in F.splitlines() if s.startswith('    {{')]
assert len(rows) == 77 and all(len(c)==11 for c in rows)
def amplitude(i):
    c = rows[i]
    return max(math.hypot(c[5],c[7]), math.hypot(c[8],c[10]))
order = sorted(range(77), key=amplitude, reverse=True)
print('rows', [i+1 for i in order], flush=True)
def indices(n):
    return 'constexpr unsigned char rankPN[] = {' + ','.join(map(str,order[:n])) + '};\n'
def variant(n, single=True):
    # Preserve the full evaluator, including its summation order. Only the test
    # executable uses a variable count. All timed and sized builds have fixed N.
    f,s,m,u = F,S,M,U
    if single:
        m = M.replace('Nutate(eqm, tt, PrecessDir::From2000)', 'Rotate(NutationRot(tilt, PrecessDir::From2000), eqm)')
        u = U.replace('    const Vector3 eqd = Nutate(eqm, tt, PrecessDir::From2000);\n    const EarthTilt tilt = EarthTiltAt(tt);',
                      '    const EarthTilt tilt = EarthTiltAt(tt);\n    const Vector3 eqd = Rotate(NutationRot(tilt, PrecessDir::From2000), eqm);')
        assert m != M and u != U
    if n:
        s = '#include "nutation2000b.h"\n' + S[:S.index('// IAU 2000B nutation')] + S[S.index('EarthTilt EarthTiltAt'):]
        if n == 77:
            s = s.replace('Nutation2000B(tt,', 'Nutation2000BFull(tt,')
        else:
            body = F[F.index('void Nutation2000BFull'):F.rindex('} // namespace mdc')]
            body = body.replace('Nutation2000BFull(', 'Nutation2000B(')
            if n == 'runtime':
                body = body.replace('    const double t =', '    if (countPN == 77) return Nutation2000BFull(tt, dpsiArcsec, depsArcsec);\n    const double t =')
                body = 'thread_local int countPN = 77;\n' + indices(77) + body
                count = 'countPN'
            else:
                body = indices(n) + body
                count = str(n)
            body = body.replace('auto it = kTerms.rbegin(); it != kTerms.rend(); ++it', f'int i = {count}; i-- > 0;')
            body = body.replace('const Term& k = *it;', 'const Term& k = kTerms[rankPN[i]];')
            f += '\nnamespace mdc {\n' + body + '}\n'
    for path, content in zip((full,stock,moon,sun), (f,s,m,u)):
        path.write_text(content)

def run(args, **kw):
    sp.run(args, check=True, **kw)

def sofa():
    archive = sofa_zip.read_bytes()
    if hashlib.sha256(archive).hexdigest() != '375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538':
        sys.exit(f'SOFA ZIP SHA-256 mismatch: {sofa_zip}')
    with zipfile.ZipFile(io.BytesIO(archive)) as bundle:
        Path('nut00b.c').write_bytes(bundle.read('sofa/20231011/c/src/nut00b.c'))
    Path('sofa.h').write_text('#include <math.h>\n')
    Path('sofam.h').write_text('''#define DJ00 2451545.0
#define DJC 36525.0
#define TURNAS 1296000.0
#define D2PI 6.283185307179586476925287
#define DAS2R 4.848136811095359935899141e-6
#define DMAS2R (DAS2R/1e3)
''')
    run(['clang','-O2','-c','nut00b.c','-o','sofa.o'])

cxx = ['clang++','-std=c++17','-Isrc']
if subjects == ['trace']:
    # Isolate a conspicuous peak in the public 45 N series. Print the
    # last bracket on the copy, without changing its stopping rule.
    variant('runtime')
    p = Path('src/core.cpp')
    target = 'return (x > a && x < b) ? x : (a + b) / 2;'
    assert p.read_text().count(target)==1
    p.write_text('#include <cstdio>\n'+p.read_text().replace(target,
        'std::printf("a %.13f b %.13f x %.13f interior %d\\n",a,b,x,x>a&&x<b); '+target))
    Path('trace.cpp').write_text('''#include "mdc.h"
#include <cstdio>
namespace mdc {extern thread_local int countPN;}
int main() {
    for (int n=77;n>=40;n-=37) {
        mdc::countPN=n;
        double r,s,t=7540.5*86400+64;
        mdcSunRiseSet(t,0,3.14159265358979323846/4,&r,&s);
        std::printf("%d sunrise %.9f\\n",n,r-t);
    }
}
''')
    run(cxx+['-O2',*core,'trace.cpp','-o','trace'])
    run(['./trace'])
if any(task in subjects for task in ('grid','events','horizon','check')):
    sofa()
    run(cxx+['-O2','-Dmdc=original','-c',str(stock),'-o','stock.o'])
    variant('runtime')
    run(cxx + ['-O2', here/'measure.cpp', 'sofa.o','stock.o'] + [p for p in core+astro if p!=str(full)] + ['-o','measure'])
    for task in ('grid','events','horizon','check'):
        if task in subjects:
            print(task, flush=True)
            with open(task+'.csv','w') as stream:
                run(['./measure',task], stdout=stream)

def sizes(name):
    log = sp.check_output(['size','-m',name],text=True)
    Path(name+'.size').write_text(log)
    return [int(re.search('Section '+key+r':\s*(\d+)',log)[1]) for key in ['__text','__const']]

def web(label, sources):
    exports = ['_'+x for x in re.findall(r'MDC_API int (mdc[A-Za-z]+)',Path('src/mdc.h').read_text())]
    exports += ['_malloc','_free']
    run(['em++','-std=c++17','-Oz','-fno-exceptions','-fno-rtti','-I.',*sources,'-o',label+'.js',
         '-s','MODULARIZE=1','-s','WASM=1','-s','EXPORT_NAME=Mdc','-s','ENVIRONMENT=web,node',
         '-s','EXPORTED_RUNTIME_METHODS=["getValue","setValue"]','-s','EXPORTED_FUNCTIONS='+json.dumps(exports)])
    return Path(label+'.wasm').read_bytes()

if 'cost' in subjects:
    os.environ['EM_CACHE'] = str(out/'em_cache')
    cache = scratch.parents[1]/'em_cache'
    if cache.exists() and not Path('em_cache').exists():
        shutil.copytree(cache, 'em_cache')
    choice = [('stock',0,False), ('once',0,True), ('twice77',77,False)]
    choice += [(str(n),n,True) for n in cases]
    columns = 'build,text,const,wasm,kernel,sun,moon,phase,sunrs,moonrs,sink'
    print(columns,flush=True)
    with open('cost.csv','w') as stream:
        print(columns,file=stream)
        for label,n,single in choice:
            variant(n,single)
            lib = label+'.dylib'
            run(cxx+['-Os','-ffunction-sections','-fdata-sections','-Wl,-dead_strip','-shared',*core,'-o',lib])
            binary = web(label,core)
            if label in ('stock','77'):
                assert web('all-'+label,core+astro+planets)==binary
            run(cxx+['-O2',*( ['-DPN_FULL'] if n==77 else []),*core,here/'bench.cpp','-o','bench-'+label])
            times = sp.check_output(['./bench-'+label],text=True).strip()
            line = ','.join(map(str,[label,*sizes(lib),len(binary),times]))
            print(line,file=stream,flush=True)
            print(line,flush=True)
