"""Check internal links, table shape, documented calls, unchanged ABI and benchmark rows."""
from pathlib import Path
import re,sys,subprocess
out=Path(sys.argv[1])
protected={'conventions.md','sources.md'}
pages=[Path('README.md'),*Path('docs').glob('*.md')]
for f in pages:
    body=f.read_text()
    if f.name in protected:
        assert body==subprocess.check_output(['git','show',':'+str(f)],text=True)
        continue
    assert '_analysis' not in body
    for link in re.findall(r'\]\(([^ )]+)',body):
        if link.startswith('http'):continue
        rel,_,fragment=link.partition('#')
        dest=f.parent/rel if rel else f
        assert dest.exists(),(str(f),link)
        if fragment:
            anchors=[re.sub(r'[^\w -]','',s.lower()).replace(' ','-') for s in re.findall(
                r'^#+ (.*)$',dest.read_text(),re.M)]
            assert fragment in anchors,(str(f),link)
    size=0
    for i,line in enumerate(body.splitlines(),1):
        if not line.startswith('|'):
            size=0
            continue
        if not size:size=line.count('|')
        assert size==line.count('|'),(str(f),i)
headers=list(Path('src').glob('mdc*.h'))
def signature(s):
    return re.sub(r'\s+',' ',re.sub(r'/\*.*?\*/','',s,flags=re.S))
names=set()
for f in headers:
    assert signature(f.read_text())==signature(subprocess.check_output(['git','show',':'+str(f)],text=True))
    names.update(re.findall(r'MDC_API int (mdc\w+)',f.read_text()))
assert len(names)==51
assert not names-set(re.findall(r'mdc\w+',Path('docs/api.md').read_text()))
bench=[s for s in Path('docs/performance.md').read_text().splitlines() if s.startswith('| `mdc')]
assert len(bench)==55
for i,flag in enumerate(['O2','Os']):
    logs=[s for s in (out/(flag+'.txt')).read_text().splitlines() if s.startswith('mdc')]
    for row,line in zip(bench,logs,strict=True):
        assert line.split()[0] in row.split('|')[1]
        cell=row.split('|')[2+i].strip()
        assert re.fullmatch(r'[0-9.]+ (ns|µs)',cell)
        if '--exact' in sys.argv:
            assert cell==' '.join(line.split()[-2:]).replace('us','µs')
print('OK: internal links, table widths, protected files, header code, 51 API names, 110 timing cells')
