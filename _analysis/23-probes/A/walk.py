import sys, subprocess
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor

out = Path(sys.argv[1])
def segment(i):
    a = 5*i - 40
    with (out / f'walk{i}.txt').open('w') as f:
        subprocess.run([out/'timing', sys.argv[2], str(a), str(a+5)], stdout=f, check=True)

with ThreadPoolExecutor(4) as pool:
    list(pool.map(segment, range(10)))
