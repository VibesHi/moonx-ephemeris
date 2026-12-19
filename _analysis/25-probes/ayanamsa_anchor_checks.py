"""Spot checks of the authors' printed ayanamsa anchors against a precession model anchored at one printed value.
Anchors read from codex-research/report.md (section 1) and the page scans it cites. Run: python3 -I ayanamsa_anchor_checks.py
"""
def p_a(t):  # IAU 2006 general precession in longitude (arcsec), t Julian centuries TT from J2000
    return ((((-0.0000000383*t - 0.000023857)*t + 0.00007964)*t + 1.1054348)*t + 5028.796195)*t
def jc(jd): return (jd - 2451545.0) / 36525.0
def dms(s): return f"{int(s//3600)}d{int((s%3600)//60):02d}m{s%60:05.2f}s"
# Besselian years: B1950.0 = JD 2433282.4235, B2000.0 = 2451544.5333 (Meeus, Astronomical Algorithms)
b1950, b2000, b1900 = 2433282.4235, 2451544.5333, 2415020.3135
print("Fagan-Bradley: Primer p.14 mean ayanamsa at B1950.0 = 24d02m31.36s; Table III 1950 row 5d57m28.6s, 2000 row 5d15m35.9s")
a1950 = 24*3600 + 2*60 + 31.36
print("  Table III 2000 row  -> ayanamsa", dms(360*3600 - (335*3600 + 15*60 + 35.9)))
pred = a1950 + p_a(jc(b2000)) - p_a(jc(b1950))
print("  IAU 2006 from B1950.0 to B2000.0 ->", dms(pred), " minus Table III:", f"{pred - (360*3600 - (335*3600+15*60+35.9)):+.2f} arcsec")
tab_1800 = None
print("Raman rule (Y-397)*50 1/3 arcsec vs Table IV rows (Hindu Predictive Astrology p.287, read from raman-table.jpg)")
for y, tab in ((1900, 21*3600+0*60+50), (1912, 21*3600+10*60+54), (1950, 21*3600+42*60+47), (2000, 22*3600+24*60+44)):
    rule = (y - 397) * 50 - (-(y-397)) * 0  # placeholder to keep integer part
    rule = (y - 397) * (50 + 1/3)
    print(f"  {y}: table {dms(tab)}  rule {dms(rule)}  rule - table {rule - tab:+.1f} arcsec")
print("Raman, IAU 2006 anchored at the table's 1900 value, vs table 1950/2000:")
for y, tab in ((1950, 21*3600+42*60+47), (2000, 22*3600+24*60+44)):
    jd = 2451545.0 + (y - 2000) * 365.25
    pred = (21*3600+50) + p_a(jc(jd)) - p_a(jc(2451545.0 - 100*365.25))
    print(f"  {y}: model {dms(pred)}  model - table {pred - tab:+.1f} arcsec")
