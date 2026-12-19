"""Does a one-constant model reproduce Krishnamurti's printed ayanamsa table (1840-2001, whole arcminutes)?

Table: K. S. Krishnamurti, Krishnamurti Padhdhati vol. I, pp. 140-141, read from
codex-research/sources/pages/kp-scan-164.jpg and kp-scan-165.jpg. One cell on p. 140 (1948) and one
(1955) are damaged in the scan; they are filled from their neighbours and marked below.
Run: python3 -I kp_table_fit.py
"""
rows = {}
def put(y0, mins, deg):
    for i, m in enumerate(mins):
        rows[y0 + i] = deg * 60 + m
put(1840, [31,32,33,34,35,36,37,37,38,39, 40,41,42,42,43,44,45,46,47,47, 48,49,50,51,52,52,53,54,55,56, 57,57,58,59], 21)
put(1874, [0,1,2,2,3,4], 22)                       # 1874-1879
put(1880, [5,6,7,8,8,9,10,11,12,13, 13,14,15,16,17,18,18,19,20,21, 22,23,23,24,25,26,27,28,29,30, 31,32,33,33,34,35,36,37,38,38], 22)
put(1920, [39,39,40,41,42,43,44,44,45,46, 47,48,49,49,50,51,52,53,54,54, 55,56,57,58,59,59], 22)  # 1920-1945
put(1946, [0,1,2,3,4,4,5,6,7,8,9,10,10,11], 23)    # 1948 (=02) and 1955 (=08) damaged in the scan, filled by smoothness
put(1960, [12,13,14,15,15,16,17,18,19,20,20,21,22,23, 24,25,25,26,27,28,29,30,30,31,32,33,34,35,
           35,36,37,38,39,40,41,41,42,43,44,45,46,47], 23)
assert sorted(rows) == list(range(1840, 2002)), (min(rows), max(rows), len(rows))
import math
def p_a(t):  # IAU 2006 general precession in longitude, arcsec, t Julian centuries from J2000
    return ((((-0.0000000383*t - 0.000023857)*t + 0.00007964)*t + 1.1054348)*t + 5028.796195)*t
def best(fn, label):
    # fit the constant that minimises the worst residual; fn(year) -> arcsec without constant
    res = [(rows[y]*60 - fn(y)) for y in sorted(rows)]
    c = (max(res) + min(res)) / 2
    worst = max(abs(r - c) for r in res)
    rms = math.sqrt(sum((r-c)**2 for r in res)/len(res))
    print(f"{label:58s} constant {c/3600:9.5f} deg   worst {worst:5.1f}\"  rms {rms:5.1f}\"")
for frac, name in ((0.0, "1 Jan"), (0.5, "1 Jul")):
    best(lambda y, f=frac: p_a(((y + f) - 2000.0)/100.0), f"IAU 2006 p_A at {name}")
    best(lambda y, f=frac: 50.2388475*(y + f), f"KP's own rate 50.2388475\"/yr at {name}")
    best(lambda y, f=frac: 50.2388475*(y+f-1900)+0.000111*(y+f-1900)**2/10000*3600/3600, f"Formula B (rate + 0.000111 t^2) at {name}")
# anchor spot checks (author-printed values)
print("rows:", len(rows), " 1900:", rows[1900]/60, " 2000:", rows[2000]/60, " 2001:", rows[2001]/60)
d = [rows[y+1]-rows[y] for y in range(1840, 2001)]
print("yearly step in table: min %d max %d  mean %.3f arcmin" % (min(d), max(d), sum(d)/len(d)))
print("rate by table 1840->2001: %.4f arcsec/yr" % ((rows[2001]-rows[1840])*60/161))
