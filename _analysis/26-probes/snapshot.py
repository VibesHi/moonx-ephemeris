"""Review the snapshot against v3.5.0 by scenario and field, and check the older IAE sample."""
import re
import subprocess
from pathlib import Path


def versions(name):
    file = 'tests/goldens/' + name + '.h'
    return subprocess.check_output(['git', 'show', 'v3.5.0:' + file], text=True), Path(file).read_text()


def block(data, name):
    return data.split(name + '[] = {')[1].split('};')[0]


old, new = versions('iae_tithi')
assert block(old, 'kRows') == block(new, 'kRows')
old, new = versions('engine_characterization')
a, b = [block(doc, 'kCharScenarios') for doc in (old, new)]
assert old.replace(a, '') == new.replace(b, '')
fields = Path('tests/characterization_common.h').read_text().split('struct CharScenario {')[1].split('};')[0]
names = re.findall(r'\w+', re.sub(r'//[^\n]*|\b(?:int|double|const|char)\b', '', fields))
errors = []
for one, two in zip(a.strip().splitlines(), b.strip().splitlines(), strict=True):
    before, after = [line.strip(' {},').split(', ') for line in (one, two)]
    for key, x, y in zip(names, before, after, strict=True):
        if x != y:
            assert key in ('tithiStart', 'tithiEnd')
            delta = float(y)-float(x)
            errors.append(delta)
            print(before[0], key, x, y, 'delta seconds', delta)
print('changed fields', len(errors), 'RMS', (sum(d*d for d in errors)/len(errors))**.5, 'max', max(map(abs, errors)))
