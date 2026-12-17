"""Dalton p. 51, second column, LST 18:04:22. All 35 latitudes.
Units: tenth of a degree within Capricorn/Aquarius/Taurus/Gemini,
and minutes within Aries for H1. Printed repeated prefixes expanded.
"""
import csv,math,statistics,subprocess,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'E'))
from compare import implied_meridian
values=[
(261,252,87,73,60),(260,250,87,75,62),(258,248,88,78,63),(257,245,89,80,65),
(255,243,91,82,66),(253,241,92,85,68),(252,238,93,87,70),(250,236,94,90,71),
(249,233,95,93,73),(247,231,97,95,75),(245,228,98,98,76),(243,225,99,101,78),
(241,222,101,104,80),(239,219,102,108,82),(237,216,104,111,84),(235,212,106,115,87),
(233,209,108,119,89),(231,205,110,123,91),(228,201,112,127,94),(226,197,114,131,96),
(223,192,117,136,98),(220,188,120,140,101),(218,183,123,145,104),(215,178,126,151,107),
(212,173,129,156,110),(209,168,133,161,113),(206,162,138,167,117),(203,156,142,174,120),
(199,149,147,181,124),(195,142,153,188,128),(191,134,160,196,132),(187,125,168,205,136),
(182,116,177,215,141),(177,106,187,226,146),(171,95,200,238,152)]
out=Path(sys.argv[1])
seconds=18*3600+262
inputs=''.join(f'{seconds} {lat}\n' for lat in range(22,57))
answers=subprocess.check_output([out/'houses'],input=inputs,text=True).splitlines()
residuals=[]
for lat,(line,printed) in enumerate(zip(answers,values,strict=True),22):
    for h,got,obs,offset in zip([11,12,1,2,3],map(float,line.split()[1:]),printed,[270,300,0,30,60]):
        expected=offset+obs/(60 if h==1 else 10)
        residual=60*(got-expected)
        assert abs(math.remainder(implied_meridian(got,lat,h)-seconds/240,360))<1e-8
        residuals.append(residual)
        print(lat,h,expected,got,residual)
def summary(a):
    print(len(a),statistics.mean(a),math.sqrt(statistics.mean(x*x for x in a)),max(a,key=abs))
summary(residuals)
with (out/'houses.csv').open() as f:
    residuals.extend(float(row['arcmin']) for row in csv.DictReader(f) if row['house']!='10')
summary(residuals)
