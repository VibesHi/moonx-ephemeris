#!/usr/bin/env python3
"""Eclipses: the public enumeration against an independent DE441 census and the published lists.

Usage: eclipses.py DATA RAW [--test-cases]
  DATA  the input directory: eclipses/5MCSEcatalog.txt and 5MKLEcatalog.txt (NASA Five Millennium
        Canons, Espenak and Meeus) and eclipses/naoj/*.html (NAOJ eclipse database list pages)
  RAW   OUT/eclipses with api.txt (eclipses_api) and census.txt (eclipse_census)

Greatest eclipses are paired by body and lunation; different kinds stay in the timing statistics.
The census applies the NASA canon conventions to the DE441 sky: penumbral and umbral radii with a
1 % (lunar) enlargement of Earth's parallax, lunar radius ratio 0.272488, solar radius 959.63",
and solar contacts on the WGS84 ellipsoid.
Output: for each body (S solar, L lunar) and reference (d DE441 census at TT, n NASA at TT, j NAOJ
at UT) a "kinds" row: paired N, missed (reference events without a library match), extra
(library events without a reference match), different kind; then timing rows "<body><ref><api>
<subset> N mean RMS worst date" in seconds, api True for the library and False for the DE census
on the same pairs, subset all or modern (1900-2100).
"""
from collections import defaultdict
from hashlib import sha256
import math
from pathlib import Path
import re
import sys

import numpy as np

DAY = 86400
A = 6378.137
E2 = 1-(1-1/298.257223563)**2
RS = np.radians(959.63/3600)*149597870.7/A
KP, KU, KJ = .272488, .272281, .2725076
MONTHS = 'Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec'.split()
CANONS = {'S': ('5MCSEcatalog.txt', '9967c3ae0e8bd761659c14bf18dce044927f114a71b96e722cea31bfcd97a344'),
          'L': ('5MKLEcatalog.txt', 'd47586fc9c1c59338f234b3c6634c31744739887169f58d411ac766f3861fcf2')}


def lunar(plane, k=KP):
    """Kind and contact margins of a lunar eclipse from the fundamental plane rows."""
    x, y, d, z, r, dm, ds = plane.T
    gap = np.arcsin(np.hypot(x, y)/dm)
    pm, ps, s, m = (np.arcsin(u) for u in (1/dm, 1/ds, RS/ds, k/dm))
    pen, umb = 1.01*pm+ps+s, 1.01*pm+ps-s
    # Margins at penumbral, umbral and total contacts, arc length in km
    p, u, t = [(v-gap)*dm*A for v in (pen+m, umb+m, umb-m)]
    return np.select([t >= 0, u > 0, p > 0], ['T', 'P', 'N'], '-'), np.array([p, u, t, 2*m*dm*A]).T


def poly(c, h):
    v = c[-1]
    for b in c[-2::-1]:
        v = b+v*h
    return v


def interpolate(data, kp=KP, ku=KU, rs=RS):
    """Besselian-style elements from the solar census samples at -3, -1.5, 0, +1.5, +3 hours."""
    inv = np.linalg.inv(np.vander([0., -3., -1.5, 1.5, 3.], increasing=True))
    c = np.einsum('ij,njk->ikn', inv, data[:, :5, :5])

    def at(h):
        x, y, d, z, r = poly(c, h)
        p, u = (rs+kp)/r, (rs-ku)/r
        cp, cu = np.sqrt(1-p*p), np.sqrt(1-u*u)
        return x, y, d, (kp+z*p)/cp, (ku-z*u)/cu, p/cp, u/cu
    check = abs(poly(c, .75)-data[:, 5, :5].T)
    assert np.max(check[:2])*A < .001
    return at


def edge(x, y, d, b, c):
    # For an offset n at position angle v, maximize n.r + c*z
    # over the oblate Earth analytically, then minimize over v.
    # c = -tan f1, +tan f2, -tan f2 for penumbra, umbra, antumbra.
    cd, sd = np.cos(d), np.sin(d)
    v = np.arctan2(y, x)
    for _ in range(3):
        co, si = np.cos(v), np.sin(v)
        w = cd*si+sd*c
        s = np.sqrt(1+c*c-E2*w*w)
        v -= (x*si-y*co-E2*w*cd*co/s)/np.maximum(.5, x*co+y*si)
    co, si = np.cos(v), np.sin(v)
    return b+np.sqrt(1+c*c-E2*(cd*si+sd*c)**2)-x*co-y*si


def solar(at):
    """Kind of a solar eclipse: contacts with the ellipsoid and the central line's extent."""
    def outside(h):
        x, y, d, p, u, t1, t2 = at(h)
        return np.array([edge(x, y, d, p, -t1), edge(x, y, d, u, t2), edge(x, y, d, -u, -t2)])
    # Noncentral extrema differ slightly from the axis minimum.
    # Fit a local parabola and evaluate the true function at its vertex.
    step = .01
    m, l, r = outside(0), outside(-step), outside(step)
    h = np.clip(.5*step*(l-r)/np.minimum(l+r-2*m, -1e-12), -.03, .03)
    p, t, a = [outside(v)[i] for i, v in enumerate(h)]

    def path(h):
        x, y, d, _, u, _, t2 = at(h)
        co, si = np.cos(d), np.sin(d)
        b2 = 1-E2*co**2
        q = 1-x*x-y*y/b2
        z = -E2*co*si*y/b2+np.sqrt(np.maximum(q, 0)*(1-E2)/b2)
        return q, u+z*t2
    # Maximize central clearance near greatest eclipse, then bracket
    # both ends of the central line. z is the near-side ellipsoid root.
    q = path(0)[0]
    ql, qr = path(-step)[0], path(step)[0]
    h0 = .5*step*(ql-qr)/(ql+qr-2*q)
    central = path(h0)[0] > 0
    ends = []
    for sign in (-1, 1):
        inside = h0.copy()
        outside_time = sign*3.1
        assert np.all(path(outside_time)[0] < 0)
        for _ in range(37):
            mid = (inside+outside_time)/2
            mask = path(mid)[0] > 0
            inside = np.where(mask, mid, inside)
            outside_time = np.where(mask, outside_time, mid)
        ends.append(inside)
    low = np.minimum(*[path(v)[1] for v in ends])
    left, right = ends
    for _ in range(34):
        h1 = (left*2+right)/3
        h2 = (left+right*2)/3
        up = path(h1)[1] < path(h2)[1]
        left, right = np.where(up, h1, left), np.where(up, right, h2)
    high = path((left+right)/2)[1]
    kind = np.where(central, np.where(high <= 0, 'A', np.where(low <= 0, 'H', 'T')),
                    np.select([t > 0, a > 0, p > 0], ['T', 'A', 'P'], '-'))
    side = [path(v)[1] for v in ends]
    return kind, np.array([p, np.maximum(t, a), low, high, path(0)[1], t, a, *side]).T*A


def jd(y, m=1, d=1):
    """Julian date of 0h; Julian calendar before 1582-10-15, Gregorian from then."""
    corr = 0
    if (y, m, d) >= (1582, 10, 15):
        a = (y-(m < 3))//100
        corr = 2-a+a//4
    if m < 3:
        y -= 1
        m += 12
    return math.floor(365.25*(y+4716))+math.floor(30.6001*(m+1))+d+corr-1524.5


def date(j):
    y = int((j-2451545)/365.2425)+2000
    while j < jd(y):
        y -= 1
    while j >= jd(y+1):
        y += 1
    m = max(i for i in range(1, 13) if j >= jd(y, i))
    d = math.floor(j-jd(y, m))+1
    if (y, m) == (1582, 10) and d >= 5:
        d += 10
    assert jd(y, m, d) <= j < jd(y, m, d)+1
    return f'{y:04d}-{m:02d}-{d:02d}'


def key(body, t):
    """Body and lunation number (new moon 0 near 2000-01-06; full moons k + 1/2)."""
    v = (t-2451550.1)/29.530589-(.5 if body == 'L' else 0)
    assert abs(v-round(v)) < .08, (body, t, v)
    return body, round(v)


def nasa(folder):
    for body, (name, pin) in CANONS.items():
        data = (folder/name).read_bytes()
        assert sha256(data).hexdigest() == pin
        n = 0
        for line in data.decode('latin1').splitlines():
            f = line.split()
            if not f or not f[0].isdigit():
                continue
            n += 1
            i = 2 if body == 'S' else 1
            y, m, d = int(f[i]), MONTHS.index(f[i+1])+1, int(f[i+2])
            h, mi, s = map(int, f[i+3].split(':'))
            tt = jd(y, m, d)+(3600*h+60*mi+s)/86400
            k = key(body, tt)
            assert k[1] == int(f[i+5]) and int(f[0]) == n
            typ = f[i+7]
            fields = dict(n=typ[0], code=typ, cat=n, td=tt, ndt=float(f[i+4]))
            if body == 'L':
                fields['shadow'] = [float(v) for v in f[10:13]] + [
                    60*float(v) if v != '-' else math.nan for v in f[13:16]]
            yield k, fields
        assert n == {'S': 11898, 'L': 12064}[body]


def japan(folder):
    types = {'Total': 'T', 'Annular': 'A', 'Annular-Total': 'H', 'Partial': 'P', 'Penumbral': 'N'}
    for path in [folder/'first.html']+sorted(folder.glob('list*.html')):
        page = path.read_text('latin1')
        rows = re.findall(r'<tr>(<td .*?)</tr>', page)
        bounds = re.search(r'results. \((\d+)-(\d+)\)', page)
        lo, hi = map(int, bounds.groups()) if bounds else (1, len(rows))
        assert len(rows) == hi-lo+1
        for i, row in enumerate(rows, lo):
            num, dt, beg, peak, end, event, *_ = re.findall(r'<td[^>]*>(.*?)</td>', row)
            assert int(num) == i
            y, m, d = map(int, re.search(r'>\s*(-?\d+)-(\d+)-(\d+)<', dt).groups())
            typ, body, _ = event.split()
            h, mi = map(int, peak.split(':'))
            ut = jd(y, m, d)+(h*60+mi)/1440
            if ut < 2451545-40*36525-64/86400:
                continue
            yield key(body[0], ut), dict(j=types[typ], ut=ut)


def show(key, x, dates):
    x = np.asarray(x)
    i = np.argmax(abs(x))
    print(key, len(x), '%.7g %.7g %.7g' % (x.mean(), np.mean(x*x)**.5, x[i]), dates[i], flush=True)


def join(data, raw):
    """Events by (body, lunation): library (m, mt, delta), NASA (n, td), NAOJ (j, ut) and the
    census (d, ref, margins in km)."""
    events = defaultdict(dict)
    for line in (raw/'api.txt').read_text().splitlines():
        body, t, kind, delta, _, *details = line.split()
        e = events[key(body, float(t))]
        e.update(m=kind, mt=float(t), delta=float(delta))
        if details:
            e.update(details=list(map(float, details[:6])), checks=int(details[6]))
    for k, fields in nasa(data):
        events[k].update(fields)
    for k, fields in japan(data/'naoj'):
        events[k].update(fields)
    census = [s.split() for s in (raw/'census.txt').read_text().splitlines()]
    for body in 'SL':
        rows = [r for r in census if r[0] == body]
        values = np.array([r[4:] for r in rows], float).reshape(len(rows), -1, 7)
        kinds, margins = solar(interpolate(values)) if body == 'S' else lunar(values[:, 0, :])
        for r, kind, margin in zip(rows, kinds, margins):
            e = events[body, int(r[1])]
            e.update(d=str(kind), ref=float(r[3]), margins=margin)
            e['date'] = date(e.get('td', e['ref']))
            e['year'] = int(e['date'][:-6])
    return events


def statistics(events):
    for body in 'SL':
        for ref in ['d', 'n', 'j']:
            # NASA and the census: -1999 through the last lunation reachable from a supported
            # start; NAOJ: its whole list, which ends in 2999.
            group = [e for (b, k), e in events.items() if b == body and 'ref' in e and
                     (('j' in e or e['ref'] <= jd(3000)) if ref == 'j' else (e['year'] >= -1999 and k <= 12372))]
            pairs = [e for e in group if 'm' in e and e.get(ref, '-') != '-']
            print('kinds', body, ref, len(pairs), sum(e.get(ref, '-') != '-' for e in group)-len(pairs),
                  sum('m' in e for e in group)-len(pairs), sum(e['m'] != e[ref] for e in pairs))

            def residual(e, api):
                a = e['mt'] if api else e['ref']
                if ref == 'j':
                    return (a-e['ut'])*DAY-e['delta']
                return (a-e['ref' if ref == 'd' else 'td'])*DAY
            for mode in ([True] if ref == 'd' else [True, False]):
                for tag, subset in [('all', pairs), ('modern', [e for e in pairs if 1900 <= e['year'] <= 2100])]:
                    show(body+ref+str(mode)+tag, [residual(e, mode) for e in subset], [e['date'] for e in subset])


    paired = [e for e in events.values() if 'shadow' in e and 'details' in e]
    for band, subset in [('full', paired), ('modern', [e for e in paired if 1900 <= e['year'] <= 2100])]:
        for i, name in enumerate(('gamma', 'pen', 'umb', 'P', 'U', 'T')):
            rows = [(e['details'][i]-e['shadow'][i], e['date']) for e in subset]
            show('lunar'+band+name, *zip(*[(x, d) for x, d in rows if math.isfinite(x)]))
    print('visibility', len(paired), sum(e['checks'] for e in paired))


# The cases tests/astro_eclipses_tests.cpp pins: solar eclipses, by lunation, whose kind rests on
# a contact margin of under 11 km on the ellipsoid, a solar near miss, and the two lunar extremes
# in [1000, 1020), found below.
SOLAR_CASES = [-33903, -10194, -6032, -4465, -804, 6010, 10929, 11057]
NEAR_MISS = -24109
CODES = {'N': 1, 'P': 2, 'A': 3, 'T': 4, 'H': 5}


def test_cases(events):
    """Print the census peak (TT JD), its kind as the library's code, and the date."""
    def show_case(name, e, note):
        print(name, '%.9f' % e['ref'], CODES[e['d']], e['date'], note)
    for k in SOLAR_CASES:
        e = events['S', k]
        contact = 'penumbral' if e['d'] == 'P' else 'central'
        show_case('mdcNextSolarEclipse', e, f"{contact} margin {e['margins'][int(e['d'] != 'P')]:.1f} km"
                  + ('; absent from the canon' if 'n' not in e else ''))
    window = [e for (b, k), e in events.items() if b == 'L' and 1000 <= e['year'] < 1020 and 'n' in e]
    show_case('mdcNextLunarEclipse', max(window, key=lambda e: abs(e['td']-e['ref'])), 'largest NASA - DE441 offset')
    show_case('mdcNextLunarEclipse', max(window, key=lambda e: abs(e['mt']-e['ref'])), 'largest library - DE441 offset')
    e = events['S', NEAR_MISS]
    assert e['d'] == '-' and 'm' not in e
    print('miss', '%.9f' % e['ref'], e['date'], f"penumbral margin {e['margins'][0]:.1f} km")


if __name__ == '__main__':
    joined = join(Path(sys.argv[1])/'eclipses', Path(sys.argv[2]))
    test_cases(joined) if '--test-cases' in sys.argv else statistics(joined)
