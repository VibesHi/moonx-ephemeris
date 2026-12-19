"""Local circumstances from the NASA/GSFC polynomial Besselian elements.

Times are engine seconds (UT1). Earth radii are equatorial. The z axis
points sunward, with x east and y north on the fundamental plane.
See https://eclipse.gsfc.nasa.gov/SEcat5/beselm.html
"""
import csv
import json
import math
from pathlib import Path
import numpy as np


def midnight(year, month, day):
    # Meeus eq. 7.1, the calendar of NASA's canon.
    if month < 3:
        year -= 1
        month += 12
    a = year // 100
    b = 2-a+a//4 if (year, month, day) >= (1582, 10, 15) else 0
    jd = math.floor(365.25*(year+4716))+math.floor(30.6001*(month+1))+day+b-1524.5
    return (jd-2451545)*86400+64


def catalog(path):
    events = {}
    with open(path) as f:
        for r in csv.DictReader(f):
            y, m, d = (int(r[k]) for k in ('year', 'month', 'day'))
            date = f'{y:04d}-{m:02d}-{d:02d}'
            h, mi, s = map(int, r['td_ge'].split(':'))
            epoch = midnight(y, m, d)
            ge = h*3600+mi*60+s
            t0 = float(r['t0'])*3600
            t0 += round((ge-t0)/86400)*86400
            events[date] = dict(r, origin=epoch+t0-float(r['dt']), peak=epoch+ge-float(r['dt']))
    return events


def overlap(r, d):
    """Area of intersection of discs of radii 1 and r divided by pi."""
    z = np.where(d > 0, d, 1)
    a = np.arccos(np.clip((z*z+1-r*r)/(2*z), -1, 1))
    b = np.arccos(np.clip((z*z+r*r-1)/(2*z*r), -1, 1))
    area = (a+r*r*b-z*np.sin(a))/np.pi
    return np.where(d >= 1+r, 0, np.where(d <= abs(1-r), np.minimum(1, r*r), area))


def bessel(events, sites):
    """For (date, latitude, longitude, height in m), return five UT times,
    magnitude, obscuration, and the five unrefracted shadow-axis altitudes
    and azimuths. Never extrapolate elements outside their tabulated hours.
    """
    rows = [events[k[0]] for k in sites]
    def column(key):
        return np.array([float(r[key]) for r in rows])

    def coefficients(name, degree):
        return [column(name+str(i)) for i in range(degree+1)]

    def poly(c, t):
        p = c[-1]
        for a in c[-2::-1]:
            p = a+t*p
        return p

    x, y = coefficients('x', 3), coefficients('y', 3)
    decl, mu = coefficients('d', 2), coefficients('mu', 2)
    l1, l2 = coefficients('l1', 2), coefficients('l2', 2)
    f1, f2 = column('tan_f1'), column('tan_f2')
    low, high = column('tmin'), column('tmax')
    lat, lon, height = np.array([k[1:] for k in sites], float).T
    sl, cl = np.sin(np.radians(lat)), np.cos(np.radians(lat))
    # WGS84 geodetic position. Rotate the meridian into the shadow frame.
    e2 = 1-(1-1/298.257223563)**2
    n = 1/np.sqrt(1-e2*sl*sl)
    rho, pole = (n+height/6378137)*cl, ((1-e2)*n+height/6378137)*sl
    east = lon-column('dt')*360/86164.0905

    def at(t):
        dec = np.radians(poly(decl, t))
        ha = np.radians(poly(mu, t)+east)
        sd, cd, sh, ch = np.sin(dec), np.cos(dec), np.sin(ha), np.cos(ha)
        a, b = rho*sh, pole*cd-rho*sd*ch
        z = pole*sd+rho*cd*ch
        dist = np.hypot(poly(x, t)-a, poly(y, t)-b)
        return dist, poly(l1, t)-z*f1, poly(l2, t)-z*f2, sd, cd, sh, ch

    a, b = low, high
    for _ in range(52):
        u, v = (2*a+b)/3, (a+2*b)/3
        left = at(u)[0] < at(v)[0]
        a, b = np.where(left, a, u), np.where(left, v, b)
    mid = (a+b)/2
    d, outer, inner = at(mid)[:3]
    present = d <= outer
    central = d <= abs(inner)

    def contact(index, edge):
        def inside(t):
            p = at(t)
            return p[0] <= abs(p[index])
        ok = (present if index == 1 else central) & ~inside(edge)
        a, b = mid, edge
        for _ in range(35):
            t = (a+b)/2
            keep = inside(t)
            a, b = np.where(keep, t, a), np.where(keep, b, t)
        return np.where(ok, (a+b)/2, np.nan)

    t = np.array([contact(1, low), contact(2, low), np.where(present, mid, np.nan),
                  contact(2, high), contact(1, high)])
    sd, cd, sh, ch = at(t)[3:]
    alt = np.degrees(np.arcsin(sl*sd+cl*cd*ch))
    az = np.degrees(np.arctan2(-cd*sh, cl*sd-sl*cd*ch)) % 360
    radius = (outer-inner)/(outer+inner)
    mag = np.maximum(0, (outer-d)/(outer+inner))
    obsc = overlap(radius, 2*d/(outer+inner))
    return np.column_stack(((column('origin')+3600*t).T, mag, obsc, alt.T, az.T))


def usno(folder):
    """Use the UT1 date of each printed contact, including midnight crossings."""
    data = {}
    codes = {'Eclipse Begins': 0, 'Annularity Begins': 1, 'Totality Begins': 1,
             'Maximum Eclipse': 2, 'Annularity Ends': 3, 'Totality Ends': 3,
             'Eclipse Ends': 4}
    for path in sorted(Path(folder).glob('*.json')):
        obj = json.loads(path.read_bytes())
        p = obj['properties']
        lon, lat = obj['geometry']['coordinates']
        height = int(obj['geometry']['height'][:-1])
        # A local event may begin on the day before NASA's global peak.
        date = path.name.split('_')[0]
        row = np.full(17, np.nan)
        for event in p['local_data']:
            name = event['phenomenon']
            if name in ('Sunrise', 'Sunset'):
                continue
            j = codes[name]
            h, m, s = map(float, event['time'].split(':'))
            diff = int(event['day'])-p['day']
            if abs(diff) > 1:
                diff = -1 if diff > 0 else 1
            row[j] = midnight(p['year'], p['month'], p['day'])+diff*86400+h*3600+m*60+s
            row[7+j] = float(event['altitude'])
            row[12+j] = float(event['azimuth'])
        row[5] = float(p['magnitude'])
        row[6] = float(p['obscuration'].rstrip('%'))/100
        data[date, lat, lon, height] = row
    return data

# Local geometry is meaningful even if the whole event is below the horizon.
# Pairs of sites on a 10-degree grid chosen with the Besselian elements,
# one below the horizon and one outside the penumbra per eclipse.
DARK = {'1999-08-11': (20, -140), '2017-08-21': (30, 150), '2018-07-13': (-80, 130),
        '2023-10-14': (50, 170), '2024-04-08': (20, 70), '2025-03-29': (60, -110),
        '2026-08-12': (60, 100)}


def additional_sites():
    return [(date, *pair, 0) for date, night in DARK.items()
            for pair in [night, (-70, -130) if date == '2018-07-13' else (-80, -180)]]


def greatest(events):
    return [(date, float(r['lat_dd_ge']), float(r['lng_dd_ge']), 0)
            for date, r in events.items() if int(r['year']) <= 2999]


def report(name, a, b):
    residual = a-b
    residual[:, 12:] = (residual[:, 12:]+180) % 360-180
    for field, part in [('time', slice(5)), ('mag', 5), ('area', 6),
                        ('alt', slice(7, 12)), ('az', slice(12, 17))]:
        v = residual[:, part]
        v = v[np.isfinite(v)]
        print(name+field, len(v), '%.10g %.10g %.10g' % (v.mean(), np.mean(v*v)**.5, v[np.argmax(abs(v))]),
              name, flush=True)


def validate(events, data):
    sites = list(data)
    fixture = np.array(list(data.values()))
    predicted = bessel(events, sites)
    # Every published value must have a prediction in the elements' valid span.
    assert np.all(np.isfinite(predicted[np.isfinite(fixture)]))
    report('validation', predicted, fixture)
    raised = [k for k in sites if k[-1]]
    report('height', np.array([data[k] for k in raised]), np.array([data[k[:3]+(0,)] for k in raised]))
    for k in raised:
        dt = (data[k]-data[k[:3]+(0,)])[:5]
        print('site'+k[0], k[-1], np.isfinite(dt).sum(), np.nanmean(dt*dt)**.5, np.nanmax(abs(dt)))


def library(binary, events, sites):
    import subprocess
    data = ''.join(f"{events[day]['peak']} {lat} {lon}\n" for day, lat, lon, _ in sites)
    p = subprocess.run([binary, 'local'], text=True, input=data, capture_output=True, check=True)
    return np.array([s.split() for s in p.stdout.splitlines()], float)


def compare(folder, binary):
    events = catalog(folder/'elements.csv')
    data = usno(folder)
    validate(events, data)
    sites = [k for k in data if not k[-1]]
    got = library(binary, events, sites)
    want = np.array([data[k] for k in sites])
    assert np.all(got[:, 0] == 0) and np.all(np.isfinite(got[:, 2:][np.isfinite(want)]))
    report('usno', got[:, 2:], want)
    # USNO prints visible events only. Compare every listed event and count extra bits.
    bits = np.array([1, 2, 4, 8, 16])
    mask = np.isfinite(want[:, :5])
    up = (got[:, 1, None].astype(int) & bits) != 0
    print('flags', mask.sum(), (mask & ~up).sum(), (up & ~mask).sum())
    for name, grid in [('global', greatest(events)), ('night', additional_sites())]:
        ref = bessel(events, grid)
        got = library(binary, events, grid)
        ok = (got[:, 0] == 0)
        seen = np.isfinite(got[:, 4]) & ok
        paired = seen & np.isfinite(ref[:, 2])
        inner = np.isfinite(got[:, 3]) != np.isfinite(ref[:, 1])
        print('pairs'+name, len(grid), np.sum(~ok), np.sum(paired),
              np.sum(ok & (seen != np.isfinite(ref[:, 2]))), np.sum(paired & inner))
        if name == 'night':
            assert np.all(ok) and np.all(got[:, 1] == 0)
            assert np.array_equal(seen, np.isfinite(ref[:, 2]))
        report(name, got[paired, 2:], ref[paired])
        if name == 'global':
            recent = paired & np.array([1900 <= int(events[k[0]]['year']) <= 2100 for k in grid])
            report('modern', got[recent, 2:], ref[recent])


if __name__ == '__main__':
    import sys
    compare(Path(sys.argv[1]), sys.argv[2])
