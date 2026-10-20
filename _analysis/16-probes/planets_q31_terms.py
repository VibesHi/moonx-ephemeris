#!/usr/bin/env python3
"""What the apparent-place residual against Horizons (quantity 31) is made of (_analysis/16 §22.4).
Input: planets_horizons_check's --q31-rows output (body, JD, Horizons lon, lat, our Sun's lon in deg,
then ours - Horizons: dlon*cos(lat), dlat in arcsec). Fits
  dlon*cos(lat) = c + e cos(lon) sin(lat) + aberration-like terms in (lon - sun)   (equinox; obliquity)
  dlat          = -e' sin(lon) + ...                                                (obliquity)
then, on the longitude remainder, the amplitude at chosen periods and the part every body shares
at the same epoch (a frame term) against the per-body rest (the data).
usage: python3 -I planets_q31_terms.py q31.txt"""
import sys
import numpy as np

r = np.loadtxt(sys.argv[1])
jd, lam, bet, sun, dl, db = r[:, 1], np.radians(r[:, 2]), np.radians(r[:, 3]), np.radians(r[:, 4]), r[:, 5], r[:, 6]
el = lam - sun
fits = (('dlon', np.column_stack([np.ones_like(lam), np.cos(lam) * np.sin(bet), np.cos(el), np.sin(el)]), dl,
         'constant, cos(lon)sin(lat), cos(el), sin(el)'),
        ('dlat', np.column_stack([-np.sin(lam), np.sin(bet) * np.sin(el), np.sin(bet) * np.cos(el)]), db,
         '-sin(lon), sin(lat)sin(el), sin(lat)cos(el)'))
for name, m, y, cols in fits:
    c, *_ = np.linalg.lstsq(m, y, rcond=None)
    print('%s = %s over [%s]; RMS %.4f" -> %.4f"' % (name, np.round(c, 4), cols, np.sqrt(np.mean(y ** 2)),
                                                    np.sqrt(np.mean((y - m @ c) ** 2))))
    if name == 'dlon':
        rest = y - m[:, :2] @ c[:2]
t = jd - 2451545.0
for period in [13.66, 27.55, 31.81, 121.75, 182.62, 365.25, 6798.4]:
    w = 2 * np.pi / period
    c, *_ = np.linalg.lstsq(np.column_stack([np.cos(w * t), np.sin(w * t)]), rest, rcond=None)
    print('period %8.2f d: amplitude %.4f"' % (period, np.hypot(*c)))
u, inv = np.unique(jd, return_inverse=True)
common = np.bincount(inv, rest) / np.bincount(inv)
print('longitude after the equinox and obliquity terms: RMS %.4f"; shared by every body %.4f"; per body %.4f"'
      % (np.sqrt(np.mean(rest ** 2)), np.sqrt(np.mean(common ** 2)), np.sqrt(np.mean((rest - common[inv]) ** 2))))
