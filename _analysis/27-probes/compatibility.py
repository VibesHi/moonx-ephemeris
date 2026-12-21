"""Compare old C declarations and layouts, status samples and snapshot fields.
From the repository root, pass the v3.5.0, pre-expansion and candidate
native shared libraries built with the same flags in that order.
"""
import ctypes as c
import json
from pathlib import Path
import re
import subprocess
import sys
from math import sqrt


def get(rev, path):
    return subprocess.check_output(['git', 'show', rev+':'+path], text=True) if rev else Path(path).read_text()


def declarations(rev):
    headers = [get(rev, 'src/mdc'+suffix+'.h') for suffix in ('', '_astro', '_planets')]
    unit = '\n'.join(headers).replace('#include "mdc.h"', '')
    def clang(mode):
        return subprocess.check_output(['clang', '-std=c11', '-x', 'c', '-fsyntax-only',
                                        '-Xclang', mode, '-'], input=unit, text=True)
    ast = json.loads(clang('-ast-dump=json'))
    functions = {}
    for decl in ast['inner']:
        name = decl.get('name', '')
        if decl['kind']=='FunctionDecl' and name.startswith('mdc'):
            args = [(arg['name'], arg['type']['qualType']) for arg in decl.get('inner', [])
                    if arg['kind']=='ParmVarDecl']
            functions[name] = (decl['type']['qualType'], args)
    records = {}
    for block in clang('-fdump-record-layouts-complete').split('*** Dumping AST Record Layout'):
        match = re.search(r'\| struct (Mdc\w+)\n', block)
        if match:
            records[match[1]] = block.strip()
    assert functions and records
    assert len(functions) == sum(h.count("MDC_API int mdc") for h in headers)
    return functions, records


def statuses(lib, fun, args):
    # Fixed scalar inputs, valid writable buffers, null pointers one by one,
    # and out-of-range arguments. Never pass a count larger than one.
    proc = getattr(lib, fun)
    proc.restype = c.c_int
    proc.argtypes = [c.c_void_p if '*' in t else {'double': c.c_double, 'int': c.c_int}[t]
                     for _, t in args]
    cases = {}
    for seed in (0, 1):
        for change in [-1, *range(len(args))]:
            buffers = []
            values = []
            for i,(name,typ) in enumerate(args):
                if '*' in typ:
                    buf = (c.c_double * 512)()
                    buffers.append(buf)
                    if typ.startswith('const int'):
                        c.cast(buf,c.POINTER(c.c_int))[0] = 10
                    values.append(None if i==change else c.addressof(buf))
                elif typ=='int':
                    values.append(-1 if i==change else (0 if name=='model' else seed))
                else:
                    values.append(float('nan') if i==change else float(seed))
            cases[seed, change] = proc(*values)
    return cases


def snapshot(rev):
    s = get(rev, 'tests/goldens/engine_characterization.h')
    blocks = re.split(r'(?=^inline const )', s, flags=re.M)[1:]
    return {re.search(r' (kChar\w+)', b)[1]:b.strip() for b in blocks}


def compare_snapshot(rev):
    orig, now = snapshot(rev), snapshot(None)
    assert orig.keys() <= now.keys()
    fields = get(rev, 'tests/characterization_common.h').split('struct CharScenario {')[1].split('};')[0]
    names = re.findall(r'\w+',re.sub(r'//[^\n]*|\b(?:int|double|const|char)\b', '', fields))
    differences = {}
    n = 0
    for block, value in orig.items():
        if block != 'kCharScenarios':
            assert now[block] == value, block
            continue
        def data(s):
            return [line.strip(' {},').split(', ') for line in s.splitlines()[1:-1]]
        for a,b in zip(data(value),data(now[block]),strict=True):
            for field,x,y in zip(names,a,b,strict=True):
                n += 1
                if x!=y:
                    print(a[0],field,x,y)
                    assert rev=='v3.5.0' and field in ('tithiStart','tithiEnd')
                    differences.setdefault(field,[]).append(float(y)-float(x))
    print(rev,len(orig),'prior blocks,',len(now)-len(orig),'added,',n,'scenario fields')
    for key,ds in differences.items():
        print(key,len(ds),'RMS / worst seconds',sqrt(sum(x*x for x in ds)/len(ds)),max(map(abs,ds)))


def main():
    current = c.CDLL(sys.argv[3])
    api, layouts = declarations(None)
    for rev, path in zip(('v3.5.0','670c6e5'),sys.argv[1:3],strict=True):
        base = c.CDLL(path)
        old, records = declarations(rev)
        assert old.keys() <= api.keys()
        total = 0
        for f,(sig,args) in sorted(old.items()):
            assert sig == api[f][0], f
            left, right = statuses(base,f,args), statuses(current,f,args)
            assert left == right, (f,left,right)
            total += len(left)
        assert len(old)==68 and len(records)==7
        changes = 0
        for f in ('mdcAyanamsa','mdcNextMoonLongitudeSidereal','mdcNextSunLongitudeSidereal',
                  'mdcMostRecentMoonLongitudeSidereal','mdcMostRecentSunLongitudeSidereal'):
            if f not in old:
                continue
            for lib, expected in ((base, 5), (current, 0)):
                out = c.c_double()
                inputs = (0.,1) if f=='mdcAyanamsa' else (0.,1,1.)
                assert getattr(lib,f)(*inputs, c.byref(out))==expected, f
            changes += 1
        print(rev,changes,'model 1 calls newly supported at engine zero')
        for k, value in records.items():
            assert layouts[k] == value, k
        print(rev,len(old),'unchanged signatures,',len(records),'unchanged C layouts,',total,'matching status samples')
        print('new functions',sorted(api.keys()-old.keys()))
        print('new types',sorted(layouts.keys()-records.keys()))
        compare_snapshot(rev)


if __name__ == '__main__':
    main()
