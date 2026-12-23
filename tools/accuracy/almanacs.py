#!/usr/bin/env python3
"""Join the published almanac rows to the library and to the independent DE441 roots.

Usage: almanacs.py DATA OUT
  DATA  the input directory (fetch.py almanacs)
  OUT   the build directory: bin/ (build.sh), reference/ (run.sh reference: walk*.txt, seasons.dat
        and moon_apsides.txt) and almanacs/ (usno.csv, ours.txt, relative.txt, relative-de.txt, iae.tsv)

Prints rows "<key> N mean RMS signed-worst <date of worst>" in seconds unless stated:
  USNO <group> <years> 1|2   library minus print, DE on the library clock minus print (phases,
                             seasons, rise/set, new moons); USNO rise/set DE; USNO same minute
                             (rows, library rounding to the printed minute)
  NASA USNO <first year>     NASA's phase list against USNO's, by era: phases, same minute, 1 and 2
                             minutes apart, mean of NASA minus USNO in minutes
  IMCCE UTC <first year>     library minus print for the phases in UTC, by era
  GMST LMST GAST LAST        the library's clocks minus USNO's printed sidereal times
  C04 <first year>           the library's Delta T minus observed (IERS C04 with SOFA's leap
                             seconds), by era
  terms, terms-de            library minus NAOJ's TT solar terms, DE minus the same print
  NAOJ <group> 0|1|2         library minus print, DE minus print, library minus DE (moon, planet,
                             pluto at TT or with the printed Delta T; moon UT, planet UT)
  OPALE|OPALE early|NAOJ perigee|apogee [DE] [km]
                             library minus print, or DE minus print, for the Moon's perigees and
                             apogees at TT, in seconds or, for OPALE, kilometres; early is 1000-1599
  IAE <group>                Indian Astronomical Ephemeris: true ayanamsa (arcseconds) and
                             sidereal sign entries of the Sun and Moon
  IAE tithi                  library minus print for the tithi ends (the golden in
                             tests/goldens/iae_tithi.h); IAE tithi other: the rows printed an hour or
                             more off, scored against the library's end of the tithi they name
  IAE clock                  the same ends within C04, model and observed clocks separately
  IAE inversion              observed-clock bisection minus inversion of the original TT root
  IAE extra                  archived issues, second ends and the Panchang page, separately
  USNO TT phase|season       library minus DE at TT for the DE roots paired with USNO's rows
"""
import bisect
import csv
import datetime
from collections import defaultdict
import json
from pathlib import Path
import re
import subprocess
import sys

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))
import apsides  # noqa: E402
import naoj  # noqa: E402
from usno import PLACES  # noqa: E402

day = 86400
epoch = datetime.datetime(2000, 1, 1, 12)
DATA, OUT = Path(sys.argv[1]), Path(sys.argv[2])
REF, R = OUT/'reference', OUT/'almanacs'
DE = DATA/'de441_rec125225_182977.bin'


def show(key, x, dates):
    x = np.asarray(x)
    i = np.argmax(abs(x))
    print(key, len(x), '%.7g %.7g %.7g' % (x.mean(), np.mean(x*x)**.5, x[i]), dates[i], flush=True)


def probe(mode, rows):
    rows = list(rows)
    data = ''.join(f'{a} {b}\n' for a, b in rows)
    out = subprocess.check_output([OUT/'bin/clocks', mode, DE], input=data.encode())
    return np.array(out.split(), float).reshape(len(rows), -1)


def hms(s):
    h, m, f = map(float, s.split(':'))
    return h*3600+m*60+f


def sidereal():
    """USNO's printed GMST, LMST, GAST and LAST: rows (engine time, east longitude, four clocks).
    Four rows carry a date one day after the requested sequence; the sequence decides."""
    rows = []
    requests = []
    for site, lon, t in [('east', 151.2093, '00:00:00'), ('west', -78.4678, '23:59:59')]:
        d, end = datetime.date(1800, 1, 1), datetime.date(2051, 1, 1)
        while d < end:
            n = min(8766, (end-d).days)
            requests.append((site+str(d.year), d, t, lon, n, 'days'))
            d += datetime.timedelta(days=n)
    for y in [1800, 1850, 1900, 1950, 2000, 2050]:
        hours = (datetime.date(y+1, 1, 1)-datetime.date(y, 1, 1)).days*24
        requests.append(('hour'+str(y), datetime.date(y, 1, 1), '00:00:00', -179.9999, hours, 'hours'))
    names = ['gmst', 'lmst', 'gast', 'last']
    for key, d, t, lon, n, unit in requests:
        data = json.loads((DATA/'usno/sidereal'/(key+'.json')).read_bytes())
        assert data['geometry']['coordinates'] == [lon, 0]
        start = datetime.datetime.fromisoformat(f'{d}T{t}')
        assert len(data['properties']['data']) == n
        for i, r in enumerate(data['properties']['data']):
            printed = datetime.datetime(r['year'], r['month'], r['day'])+datetime.timedelta(seconds=hms(r['ut1time']))
            date = start+datetime.timedelta(**{unit: i})
            if printed != date:
                assert printed-date == datetime.timedelta(days=1)
                assert (key, i) in [('west1872', 3549), ('west1992', 6470), ('hour1800', 1573), ('hour2000', 3775)]
            rows.append([int((date-epoch).total_seconds())+64, lon]+[hms(r[q]) for q in names])
    return np.array(rows, float)


# Reference TT, reference UT on the same rotation model, and library minus DE at TT, for each
# phase (0) and season (1).
groups = defaultdict(list)
for path in sorted(REF.glob('walk[0-9].txt')):
    with path.open() as f:
        for line in f:
            if line[0] not in '01':
                continue
            r = line.split()
            if r[0] == '1' and int(r[1]) % 3:
                continue
            groups[int(r[0])].append(((float(r[4])-2451545)*day, float(r[12]), float(r[5])))
groups = {k: sorted(v) for k, v in groups.items()}


def nearest(index, t):
    g = groups[index]
    j = bisect.bisect_left(g, (t-day,))
    assert abs(g[j][0]-t) < day
    return g[j]


rows = list(csv.DictReader((R/'usno.csv').open()))
sites = [r for r in rows if r['site']]
payload = ''.join(f"{r['ours']} {PLACES[r['site']][1]} {PLACES[r['site']][0]} {int(r['event'].startswith('Sun'))}\n"
                  for r in sites)
offset = np.array(subprocess.check_output([OUT/'bin/almanac', DE], input=payload.encode()).split(), float)
show('USNO rise/set DE', offset+[float(r['residual']) for r in sites], [r['usno'] for r in sites])
clock = sidereal()
v = probe('clock', clock[:, :2])
for i, key in enumerate(['GMST', 'LMST', 'GAST', 'LAST']):
    show(key, (v[:, i]-clock[:, i+2]+day/2) % day-day/2, clock[:, 0])
c04 = np.loadtxt(DATA/'iers/c04.txt')
v = probe('c04', zip((c04[:, 4]-51544.5)*day+64, c04[:, 7]))
# UT1 and TT at the daily UTC samples, with SOFA DAT and C04 DUT1.
observed_ut = (c04[:, 4]-51544.5)*day+64+c04[:, 7]
observed_tt = observed_ut+v[:, -1]
# The last era runs to the file's last day, so a newer download extends it.
for lo, hi in [(1962, 1971), (1972, 1999), (2000, 2019), (2020, int(c04[-1, 0]))]:
    mask = (c04[:, 0] >= lo) & (c04[:, 0] <= hi)
    show('C04 '+str(lo), v[mask, 4], c04[mask, 4])
print('C04 end %04d-%02d-%02d' % tuple(int(x) for x in c04[-1, :3]), flush=True)
for tag in ['phase', 'season', 'rise/set', 'new']:
    data = []
    for r in rows:
        moon = r['event'] in ['New Moon', 'First Quarter', 'Full Moon', 'Last Quarter']
        if tag == 'new':
            if r['event'] != 'New Moon':
                continue
        elif tag != ('rise/set' if r['site'] else 'phase' if moon else 'season'):
            continue
        err = float(r['residual'])
        t = float(r['ours'])-64
        ref = nearest(int(not moon), t)[1] if not r['site'] else t
        data.append((int(r['usno'][:4]), err, err+ref-t, r['usno']))
    for lo, hi in [(1700, 2100), (1700, 1899), (1900, 1999), (2000, 2055), (2056, 2100), (2100, 2100)]:
        g = [r for r in data if lo <= r[0] <= hi]
        if not g:
            continue
        for j in range(1, 2+int(tag != 'rise/set')):
            show(f'USNO {tag} {lo}-{hi} {j}', [r[j] for r in g], [r[3] for r in g])
    print('USNO same minute', tag, len(data), sum(-30 <= r[1] < 30 for r in data))

# The library's phase times beside USNO's list, with NASA's and IMCCE's lists as printed.
moons = sorted((float(r['ours'])-64, float(r['residual']), r['usno']) for r in rows
               if r['event'] in ['New Moon', 'First Quarter', 'Full Moon', 'Last Quarter'])
ours, residual = np.array([m[:2] for m in moons]).T
years = np.array([int(m[2][:4]) for m in moons])


def listed(name):
    """The time in the list nearest to each of the library's, in UT or UTC seconds."""
    t = np.array([float(line.split()[0])-2451545 for line in (R/name).open()])*day
    i = np.searchsorted(t, ours)
    near = np.where(ours-t[i-1] < t[i]-ours, t[i-1], t[i])
    assert max(abs(near-ours)) < 3600
    return near


apart = np.rint((listed('NASA.txt')-(ours-residual))/60)
for lo, hi in [(1900, 1999), (2000, 2055), (2056, 2100)]:
    x = apart[(years >= lo) & (years <= hi)]
    assert max(abs(x)) <= 2
    print('NASA USNO', lo, len(x), *(sum(abs(x) == n) for n in range(3)), '%.4f' % x.mean(), flush=True)
x = ours-listed('IMCCE.txt')
for lo, hi in [(1972, 2004), (2005, 2019), (2020, 2026), (2027, 2035), (2036, 2055), (2056, 2100)]:
    mask = (years >= lo) & (years <= hi)
    show(f'IMCCE UTC {lo}', x[mask], [m[2] for m, use in zip(moons, mask) if use])

# NAOJ's TT solar terms, every one after the supported start, against the season sweep.
grid = np.loadtxt(REF/'seasons.dat')
tt0 = grid[0, 1]+grid[0, 2]
terms = [r for r in naoj.terms(DATA) if r[1] > tt0-day]
assert len(grid) == len(terms)+1 and all(r[2] == a for r, a in zip(terms, grid[:-1, 0]))
v = grid[:-1, 1]+grid[:-1, 2]-np.array([float(r[1]) for r in terms])
assert max(abs(v)) < 31
for label, x in [('terms', v), ('terms-de', v-grid[:-1, 3])]:
    show(label, x, [r[3] for r in terms])

# NAOJ's annual tables: library roots from naoj_events, DE roots from the full relative-angle
# replay (planets) and the phase walks (Moon).
ours = defaultdict(list)
ut_by_tt = {}
for y, b, k, u, dt in np.loadtxt(R/'ours.txt'):
    ours[int(y), int(b), int(k)].append(u+dt)
    ut_by_tt[u+dt] = u
planet_roots = {}
for row in np.loadtxt(R/'relative-de.txt'):
    planet_roots[int(row[2])] = ((row[4]-2451545)*day, row[12])
by_kind = defaultdict(list)
for i, (_, b, k, ut, dt) in enumerate(np.loadtxt(R/'relative.txt'), 1):
    ref, reference_ut = planet_roots[i]
    assert abs(ref-(ut+dt)) < 12
    by_kind[int(b), int(k)].append((ref, reference_ut))
data = defaultdict(list)
for mode, years in [('tt', naoj.YEARS), ('ut', naoj.YEARS), ('pluto', naoj.PLUTO_YEARS)]:
    for year in years:
        label, events = naoj.annual(DATA, year, mode)
        shift = 0 if mode == 'tt' else naoj.delta(label)
        for y, b, k, date, _, stamp in events:
            if k == 6:
                continue
            t = float(stamp)+shift
            if b:
                events_k = by_kind[b, k]
                i = bisect.bisect_left(events_k, (t-day,))
                ref, ref_ut = events_k[i]
            else:
                ref, ref_ut = nearest(0, t)[:2]
            u = min(ours[y, b, k], key=lambda q: abs(q-t))
            assert abs(u-t) < 1800 and abs(ref-t) < 1800
            if mode == 'ut':
                api_ut = ut_by_tt[u]
                data['moon UT' if not b else 'planet UT'].append((api_ut-stamp, ref_ut-stamp, api_ut-ref_ut, date))
                continue
            data['moon' if not b else 'planet' if b < 9 else 'pluto'].append((u-t, ref-t, u-ref, date))
for name, g in data.items():
    for i in range(3):
        show('NAOJ '+name+' '+str(i), [r[i] for r in g], [r[3] for r in g])

# Perigees and apogees. OPALE's lists must match a run of consecutive events and every NAOJ row
# an event of its own. OPALE is split at 1600, before which its ephemeris leaves DE441.
rows = [line.split() for line in (REF/'moon_apsides.txt').open()]
events = [(int(k), float(t)*day, float(r)*day, float(km), float(ref)) for k, t, r, km, ref in rows]
times = [e[1] for e in events]
opale, table = apsides.opale(DATA), apsides.naoj(DATA)
for name, printed in [('OPALE early', opale), ('OPALE', opale), ('NAOJ', table)]:
    index = [bisect.bisect_left(times, r[1]-600) for r in printed]
    assert all(events[i][0] == r[0] and abs(times[i]-r[1]) < 600 for i, r in zip(index, printed))
    assert index == list(range(index[0], index[0]+len(index))) if printed is opale else len(set(index)) == len(index)
    for kind, label in enumerate(['perigee', 'apogee']):
        g = [(events[i], r) for i, r in zip(index, printed)
             if r[0] == kind and (printed is table or (r[3] < '1600') == name.endswith('early'))]
        dates = [r[3] for _, r in g]
        for j, suffix in [(1, ''), (2, ' DE')]:
            show(f'{name} {label}{suffix}', [e[j]-r[1] for e, r in g], dates)
            if printed is opale:
                show(f'{name} {label}{suffix} km', [e[j+2]-r[2] for e, r in g], dates)

# IAE, with all rows including known anomalies. Compare DE on the same model clock.
iae = [line.split('\t') for line in (R/'iae.tsv').read_text().splitlines()]
for group in ['True', 'sun', 'moon']:
    if group == 'True':
        rows = [r for r in iae if r[0] == 'ayanamsa']
        dates = [r[2] for r in rows]
    else:
        rows = [r for r in iae if r[0] == group]
        dates = [r[3] for r in rows]
    printed = np.array([(datetime.datetime.fromisoformat(d)-epoch).total_seconds()+64-19800 for d in dates])
    if group == 'True':
        v = probe('ayan', zip(printed, np.zeros(len(rows))))[:, 0]-[float(r[3]) for r in rows]
        ok = np.array([r[1] != '2026' or r[2] < '2027-02-13' for r in rows])
        show('IAE true', v, dates)
        show('IAE true screened', v[ok], np.array(dates)[ok])
    else:
        api = probe(group, zip(printed-(6 if group == 'moon' else 14)*day, [r[4] for r in rows]))
        mask = np.array([r[5] != '99' for r in rows])
        # The IAE footer times are printed to 0.1 minute. Code 99 marks an illegible cell.
        de = api[:, 0]-printed-api[:, 5]
        show('IAE '+group+' readable', (api[:, 0]-printed)[mask], np.array(dates)[mask])
        show('IAE '+group+' readable DE', de[mask], np.array(dates)[mask])
        mask &= abs(de) < 60
        for label, x in [('api', api[:, 0]-printed), ('DE', api[:, 0]-printed-api[:, 5]), ('TT', api[:, 5])]:
            show('IAE '+group+' '+label, x, dates)
            show('IAE '+group+' '+label+' screened', x[mask], np.array(dates)[mask])

# Score the four samples separately. Ask two hours before every printed
# time, including the end printed an hour late on 2024-07-04.
golden = (Path(__file__).resolve().parents[2]/'tests'/'goldens'/'iae_tithi.h').read_text()
tithi, samples = [], []
for name in ('kRows', 'kArchive', 'kSecond', 'kPanchang'):
    block = golden.split(f'constexpr Row {name}[] = {{')[1].split('};')[0]
    for row in block.strip().splitlines():
        tithi.append(tuple(map(int, row.strip(' {},').split(','))))
        samples.append(name)
samples = np.array(samples)
tithi_dates = np.array([f'{y}-{m:02d}-{d:02d}' for y, m, d, *_ in tithi])
printed = np.array([(datetime.datetime(y, m, d)-epoch).total_seconds()+64-19800+h*3600+t*6 for y, m, d, n, h, t in tithi])
api = probe('tithi', zip(printed, np.full(len(tithi), -7200)))
assert np.array_equal(api[:, 0], [r[3] for r in tithi])
ends = api[:, 1]
primary = samples == 'kRows'
other = primary & (tithi_dates == '2024-07-04')
first = primary & ~other
show('IAE tithi', (ends-printed)[first], tithi_dates[first])
show('IAE tithi other', (ends-printed)[other], tithi_dates[other])
for year in range(2024, 2028):
    mask = first & np.char.startswith(tithi_dates, str(year))
    show(f'IAE tithi {year}', (ends-printed)[mask], tithi_dates[mask])

# Keep the solved apparent elongation at its TT instant. Invert the
# observed clock by interpolation, without predicting beyond C04.
tt = ends+probe('delta', zip(ends, np.zeros(len(ends))))[:, 0]
observed = np.interp(tt, observed_tt, observed_ut, left=np.nan, right=np.nan)
inside = np.isfinite(observed)
# Independently solve the same ends by evaluating both longitudes on the
# interpolated observed clock. Use the UTC day containing each root.
indices = np.searchsorted(observed_tt, tt[inside]).clip(1, len(observed_tt)-1)-1
delta = observed_tt-observed_ut
slope = np.diff(delta)/np.diff(observed_ut)
payload = ''.join(f"{printed[j]} {tithi[j][3]} {observed_ut[i]} {observed_ut[i+1]} {delta[i]} {slope[i]}\n"
                  for j, i in zip(np.flatnonzero(inside), indices))
direct = np.array(subprocess.check_output([OUT/'bin/clocks', 'observed'], input=payload.encode()).split(), float)
assert np.max(np.abs(direct-observed[inside])) < .00001
show('IAE inversion', direct-observed[inside], tithi_dates[inside])
observed[inside] = direct
for year in ('2024', '2025', '2026', 'all'):
    mask = inside & first
    if year != 'all':
        mask &= np.char.startswith(tithi_dates, year)
    for label, series in [('model', ends), ('observed', observed)]:
        show(f'IAE clock {label} {year}', (series-printed)[mask], tithi_dates[mask])
show('IAE clock other', (observed-printed)[inside & other], tithi_dates[inside & other])
print('IAE uncovered', np.count_nonzero(primary & ~inside))
archive = samples == 'kArchive'
suspect = archive & (tithi_dates == '2019-10-21') & (api[:, 0] == 23)
for label, mask in [('archive', archive), ('screened', archive & ~suspect),
                    ('second', samples == 'kSecond'), ('panchang', samples == 'kPanchang')]:
    show(f'IAE extra {label}', (ends-printed)[mask], tithi_dates[mask])
    mask = mask & inside
    for clock, series in [('model', ends), ('observed', observed)]:
        show(f'IAE extra {label} {clock}', (series-printed)[mask], tithi_dates[mask])

# The full USNO-era phases and seasons at TT: library minus DE at the paired DE roots.
for tag, index, names in [('phase', 0, ['New Moon', 'First Quarter', 'Full Moon', 'Last Quarter']),
                          ('season', 1, ['March equinox', 'June solstice', 'September equinox',
                                         'December solstice'])]:
    paired = [r for r in csv.DictReader((R/'usno.csv').open()) if not r['site'] and r['event'] in names]
    show('USNO TT '+tag, [nearest(index, float(r['ours'])-64)[2] for r in paired], [r['usno'] for r in paired])
