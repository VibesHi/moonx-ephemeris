# Bias/scatter of the eclipse residual per half-century, 1800-2200 (reuses compare_eclipses.py parser).
# usage: python3 -I eclipse_bias_by_halfcentury.py <nasa dir> <eclipse_probe> <compare_eclipses.py>
import sys, math, subprocess, importlib.util
spec = importlib.util.spec_from_file_location('ce', sys.argv[3]); 
src = open(sys.argv[3]).read().split("inp = ")[0]   # reuse the parser part only
g = {'sys': sys, 'math': math}; sys.argv = [sys.argv[0], sys.argv[1], sys.argv[2]]
exec(src, g)
rows = [r for r in g['rows'] if 1800 <= r[2] < 2200]
out = subprocess.run([sys.argv[2]], input='\n'.join('%s %.6f' % (r[0], r[1]) for r in rows), capture_output=True, text=True).stdout.split('\n')
from collections import defaultdict
b = defaultdict(list)
for r, o in zip(rows, out):
    f = o.split(); b[(r[0], (r[2] // 50) * 50)].append((float(f[2]) - float(f[1])) * 86400)
for k in sorted(b):
    v = b[k]; m = sum(v) / len(v); sd = math.sqrt(sum((x - m) ** 2 for x in v) / len(v))
    print('%s %d-%d n=%3d mean %+7.1f s  sd %5.1f s' % (k[0], k[1], k[1] + 50, len(v), m, sd))
