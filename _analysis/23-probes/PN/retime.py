"""Repeat the fixed executables after size builds and concurrent scans finish."""
import csv
import os
from pathlib import Path
import statistics
import subprocess
import sys

directory = Path(sys.argv[1] if len(sys.argv) > 1 else 'results')
if not directory.is_absolute():
    directory = Path(os.environ['TMPDIR']) / 'p23' / 'PN' / directory
rows = list(csv.DictReader((directory/'cost.csv').open()))
assert len(rows)==12
times = {r['build']:[] for r in rows}
for rep in range(3):
    with (directory/f'times{rep}.csv').open('w') as log:
        for r in (rows if rep!=1 else rows[::-1]):
            label=r['build']
            value=subprocess.check_output([directory/('bench-'+label)],text=True).strip()
            print(label,value,sep=',',file=log,flush=True)
            numbers=list(map(float,value.split(',')))
            assert numbers[-1]==float(r['sink'])
            times[label].append(numbers[:-1])
    print('finished pass',rep+1,flush=True)
with (directory/'final.csv').open('w') as f:
    w=csv.DictWriter(f, fieldnames=rows[0].keys())
    w.writeheader()
    for r in rows:
        for k,v in zip(list(r)[4:-1],zip(*times[r['build']])):
            r[k]=statistics.median(v)
        w.writerow(r)
