"""Assemble the measured tables. Narrative records the original run on 2026-12-17."""
from pathlib import Path
src=Path(__file__).with_name('report.md.in')
s=src.read_text()
for part in ['table','budget','hours','recent','details']:
    assert s.count('@@'+part+'@@')==1
    s=s.replace('@@'+part+'@@',(Path('parts')/part).read_text().rstrip())
assert s.count('<details>')==s.count('</details>')==46
assert s.count('```')%2==0
Path('PM-moon.md').write_text(s.rstrip()+'\n')
