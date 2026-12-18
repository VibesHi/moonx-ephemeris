#!/usr/bin/env python3
"""Regenerate tests/goldens/horizons_ingress.h for the test of mdcNextPlanetZodiacIngress.
Find sign changes of Mercury..Pluto and 2060 Chiron in JPL Horizons' hourly apparent ecliptic
longitude of date (quantity 31) from 1990-01-01 up to but excluding 2050-01-01 TT.

Run both commands from the repo root, starting with an empty directory DIR.
  tests/fetch_horizons_ingress.sh DIR
  python3 -I tests/gen_horizons_ingress.py DIR

The fetch script requests one observer table per body and piece with this query.
  https://ssd.jpl.nasa.gov/api/horizons.api?format=text&EPHEM_TYPE=OBSERVER&CENTER='500@399'
  &TIME_TYPE='TT'&QUANTITIES='31'&ANG_FORMAT=DEG&CSV_FORMAT=YES&EXTRA_PREC=YES&CAL_FORMAT=JD
  &COMMAND='<command>'&START_TIME='JD <start>'&STOP_TIME='JD <stop>'&STEP_SIZE='1 h'
It saves each table as q31h_<body>_<piece>.txt. The command is the body number (1, 2, 4..9) or
'2060;' for Chiron (body 2060). The range includes two extra days at each end for the fit.
Piece 0 starts at JD 2447890.5 TT. Each piece spans 2500 days except the last, which ends at
JD 2469809.5 TT. Pieces 1..8 each start at the preceding piece's last hour. The generator merges
rows by JD.

The generator records each matching file's name and SHA-256 digest in the golden. It does not
verify the digests, the set of pieces or hourly coverage. It checks that all tables give the same
prediction end date on their "EOP coverage" lines and records that date for the test's frame model:
Horizons' frame of date is IAU 1976/1980, corrected to the measured pole up to that date and held
at its last correction after it (the Horizons manual).

A sign change is a change of floor(longitude / 30 deg) between consecutive hours (the longitude is
unwrapped first, so 359 -> 0 is a crossing of 0 deg). If a body crosses a boundary and returns
between samples, the hourly comparison misses both crossings.

For each change, the generator fits a degree-4 polynomial by least squares to 12 hourly longitudes
on each side of the crossing. The crossing time is when the fit reaches the boundary within that
hour. The golden records the derivative there as the rate (arcsec/day). The test multiplies the
time difference by this rate and subtracts the frame offset to compare longitudes."""
import datetime, glob, hashlib, os, re, subprocess, sys
import numpy as np

HALF = 12  # hours
BODIES = [1, 2, 4, 5, 6, 7, 8, 9, 2060]
START, STOP = 2447892.5, 2469807.5  # 1990-01-01 .. 2050-01-01 TT


def eop_prediction_end(raw):
    """The JD (0h) of the 'PREDICTS-> YYYY-MON-DD' date in a table's EOP coverage line."""
    m = re.search(r'EOP coverage.*PREDICTS-> (\d{4})-([A-Z]{3})-(\d{2})', raw)
    d = datetime.datetime.strptime('%s-%s-%s' % (m.group(1), m.group(2).title(), m.group(3)), '%Y-%b-%d')
    return 2451544.5 + (d - datetime.datetime(2000, 1, 1)).days


def table(raw):
    body = raw.split('$$SOE')[1].split('$$EOE')[0].strip().splitlines()
    return [(float(l.split(',')[0]), float(l.split(',')[3])) for l in body]


def ingresses(rows):
    """[(JD TT, longitude deg)] hourly -> [(JD TT, sign entered 0..11, 1 if retrograde, rate "/day)]."""
    jd = np.array([r[0] for r in rows])
    lon = np.degrees(np.unwrap(np.radians([r[1] for r in rows])))
    k = np.floor(lon / 30.0)
    out = []
    for i in np.nonzero(k[1:] != k[:-1])[0]:
        if i - HALF + 1 < 0 or i + HALF + 1 > len(jd):
            continue
        boundary = 30.0 * max(k[i], k[i + 1])
        lo, hi = i - HALF + 1, i + HALF + 1
        x = (jd[lo:hi] - jd[i]) * 24.0 / HALF  # centred and scaled: well conditioned
        c = np.polynomial.polynomial.polyfit(x, lon[lo:hi] - boundary, 4)
        roots = np.polynomial.polynomial.polyroots(c)
        roots = roots[(np.abs(roots.imag) < 1e-9) & (roots.real >= -1e-9) & (roots.real <= 1.0 / HALF + 1e-9)].real
        assert len(roots) == 1, (jd[i], roots)
        when = jd[i] + roots[0] * HALF / 24.0
        if not START <= when < STOP:
            continue
        rate = np.polynomial.polynomial.polyval(roots[0], np.polynomial.polynomial.polyder(c)) * 24.0 / HALF * 3600
        retro = 1 if k[i + 1] < k[i] else 0
        sign = int((boundary / 30.0 - retro) % 12)
        out.append((when, sign, retro, rate))
    return out


if __name__ == '__main__':
    src = sys.argv[1]
    rows, sums, eop = [], [], set()
    bounds, solutions = [], set()
    for b in BODIES:
        merged = {}
        for name in sorted(glob.glob(os.path.join(src, 'q31h_%d_*.txt' % b))):
            raw = open(name, 'rb').read()
            sums.append('%s %s' % (os.path.basename(name), hashlib.sha256(raw).hexdigest()))
            text = raw.decode('ascii')
            header = text[:text.index('$$SOE')]
            request = re.search(r'^Ephemeris +/ *\S+ +([^/\n]*\d\d:\d\d:\d\d[^/\n]*)', header, re.M)
            if request:
                sums.append('  Requested ' + request.group(1).strip())
            if b == 2060:
                ref = re.search(r'soln ref\. *= *([^,\s]+)', header)
                if not ref:
                    ref = re.search(r'Target body name:.*\{source: *([^}\s]+)', header)
                if ref:
                    solutions.add(ref.group(1))
            eop.add(eop_prediction_end(text))
            merged.update(table(text))  # the pieces share their end hours
        if merged:
            bounds.extend((min(merged), max(merged)))
        naif = 2002060 if b == 2060 else b
        rows += ['    {%d, %.6f, %d, %d, %.3f},' % (naif, *g) for g in ingresses(sorted(merged.items()))]
    assert len(eop) == 1, eop
    out = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'goldens', 'horizons_ingress.h')
    with open(out, 'w') as f:
        f.write('// GENERATED by tests/gen_horizons_ingress.py from JPL Horizons, centre 500@399. Do not edit.\n'
                '// Mercury..Pluto (DE441, except Earth) and 2060 Chiron (%s), hourly quantity 31.\n'
                '// Apparent ecliptic longitude of date tabulated for JD %s .. %s TT.\n'
                '// Ingresses in JD [%s, %s) TT. Input SHA-256 digests and recorded request times.\n%s\n'
                '// Columns: NAIF body, crossing JD (TT), sign entered (0 Aries .. 11 Pisces), 1 if retrograde,\n'
                '// Horizons\' longitude rate there (arcsec/day).\n'
                '#pragma once\n\nnamespace horizons_ingress\n{\n'
                '// The end of Horizons\' Earth-orientation predictions (its tables\' "EOP coverage ... PREDICTS->"),\n'
                '// JD: from there on it holds its last frame correction.\n'
                'constexpr double kEopPredictionEndJd = %.1f;\n'
                'struct Ingress { int body; double jdTt; int sign; int retrograde; double rateArcsecPerDay; };\n'
                '// clang-format off\nconstexpr Ingress kIngresses[] = {\n%s\n};\n// clang-format on\n'
                '} // namespace horizons_ingress\n'
                % (', '.join(sorted(solutions)) or 'solution not stated', min(bounds), max(bounds), START, STOP,
                   '\n'.join('//   ' + s for s in sums), eop.pop(), '\n'.join(rows)))
    print('wrote %s (%d sign changes)' % (out, len(rows)))
    # Record the sources behind this output (tests/fingerprints.py).
    subprocess.run([sys.executable, '-I', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'fingerprints.py'),
                    'record', 'horizons_ingress'], check=True)
