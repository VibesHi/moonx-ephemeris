"""Differences in mean lunar apogee directions, varying inclination and node only.
Simon et al. (1994), p.670, section 3.4(b.2), and SOFA iauFaom03.
For the 5.145 degree option see NASA, Moon's orbit, section 4.4.
"""
from math import asin, atan2, cos, pi, radians, remainder, sin, sqrt

AS = pi / 648000
N = 50001


def direction(inc, node, apogee):
    omega = apogee - node
    lon = node + atan2(cos(inc) * sin(omega), cos(omega))
    lat = asin(sin(inc) * sin(omega))
    return lon, lat


for mode in ('fixed inclination', 'SOFA node', 'fixed inclination and SOFA node'):
    totals = [0.] * 3
    peaks = [0.] * 3
    for i in range(N):
        t = i / 1000 - 40
        inclination = radians(5.15668983) - .00008 * t * AS
        node = radians(125.04455501) + AS*t*(-6962890.2665 + t*(7.4722 + t*(.007702 - t*.00005939)))
        apogee = radians(263.35324312) + AS*t*(14648449.3635 + t*(-37.1582 + t*(-.044970 + t*.00018948)))
        a, b = direction(inclination, node, apogee)
        alt = node - (.5431 - .2665)*t*AS if 'SOFA' in mode else node
        c, d = direction(radians(5.145) if 'fixed' in mode else inclination, alt, apogee)
        dl = remainder(c-a, 2*pi)
        arc = 2*asin(sqrt(sin((d-b)/2)**2 + cos(b)*cos(d)*sin(dl/2)**2))
        for j, v in enumerate([dl, d-b, arc]):
            totals[j] += (v/AS)**2
            peaks[j] = max(peaks[j], abs(v/AS))
    for label, total, peak in zip(('lon','lat','sep'), totals, peaks):
        print(f'{mode} {label} N {N} RMS {sqrt(total/N):.8f} worst {peak:.8f} arcsec')
