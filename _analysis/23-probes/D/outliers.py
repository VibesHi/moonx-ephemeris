"""Re-solve D on a local copy. Run after tables.py, from the repository root."""
from collections import Counter, defaultdict
import csv
from hashlib import sha256
from math import fsum, sqrt
from pathlib import Path
import random
import subprocess

from compare import BODY, KIND, BODIES
from tables import ERAS, D, CODE, period, write

P = Path(__file__).parent
S = D.parent/'sofa'
FIELDS = 'base off floor star rate angle early late'.split()
GEOM = 'sep radius bend apparent dl db den limit farther'.split()
FIELDS += GEOM + ['ref_'+k for k in GEOM]
SEED = 230417


def build():
    archive = D.parent/'sofa_dl/sofa_c-20231011.zip'
    assert sha256(archive.read_bytes()).hexdigest() == '375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538'
    subprocess.run([S/'build/t_sofa_c'], check=True)
    source = Path('src/planets/apparent.cpp')
    original = source.read_text()
    old = 'const Vector3 deflected = Vec(p.x + w * peq.x, p.y + w * peq.y, p.z + w * peq.z);'
    new = old.replace('deflected', 'stock') + '\n    const Vector3 deflected = probe::bend(stock, p, q, e, em, Dot(q, qpe));'
    assert original.count(old) == 1
    sources = subprocess.check_output(['bash', '-c', '. tests/sources.sh; printf "%s" "$MDC_SRCS"'], text=True).split()
    sources.remove(str(source))
    copy = P/'apparent-copy.cpp'
    with copy.open('x') as out:
        out.write(original.replace(old, new))
    try:
        subprocess.run(['clang++','-std=c++17','-O2','-Isrc','-Isrc/planets',
                        '-I'+str(S/'x/sofa/20231011/c/src'), *sources, P/'deflection.cpp',
                        S/'build/libsofa_c.a','-o',D/'deflection'], check=True)
    finally:
        copy.unlink()  # only the file opened with exclusive creation above


def events():
    for name in ['TT', 'pluto']:
        with (D/(name+'.tsv')).open() as f:
            for r in csv.DictReader(f, delimiter='\t'):
                body = r.get('body', 'Pluto')
                if body == 'Moon':
                    continue
                stamp = int(r['naoj_s'] if name=='TT' else r['naoj_ut_s']) + float(r['naoj_dt_s'])
                y = int(r['date'].rsplit('-', 2)[0])
                era = next(i for i, (low, high) in enumerate(ERAS) if low <= y <= high)
                previous = float(r['residual_s' if name=='TT' else 'tt_residual_s'])
                yield dict(date=r['date'], time=r['time'], b=BODY[body], k=KIND[r['event']],
                           era=era, stamp=stamp, original=previous)


def measure():
    rows = list(events())
    query = ''.join(f"{r['b']} {r['k']} {r['stamp']}\n" for r in rows)
    data = subprocess.check_output([D/'deflection'], input=query, text=True)
    for r, line in zip(rows, data.splitlines(), strict=True):
        r.update(zip(FIELDS, map(float,line.split()), strict=True))
        assert abs(r['base']-r['original']) < 0.001, r
        assert r['early']*r['late'] <= 0 or abs(r['base']) > 30, r
        r['ratio'] = r['sep']/r['radius']
        assert abs(r['base'] + 24*r['angle']/r['rate']) < 0.01
        if r['den'] >= 6e-6:
            assert abs(r['floor'] - r['base']) < 0.001
        # Size of the miss, in longitude, at the minute centre and its bin endpoints.
        r['subarc'] = int(abs(r['angle']) < 1)
        if r['farther'] and r['ratio'] <= 2:
            r['group'] = 'disc' if r['ratio'] <= 1 else 'near'
        elif r['subarc'] and abs(r['original']) > 60:
            r['group'] = 'slow'
        else:
            r['group'] = 'other'
        r['sample'] = 'outlier' if abs(r['original'])>60 else 'pool' if abs(r['original'])<=30 else 'middle'
        r['pair'] = ''
    return rows


def controls(rows):
    # Draw without replacement within each exact stratum until exhausted, then reshuffle.
    # No eligible Mars conjunctions in the three earliest eras: same body/event, all eras.
    pools = defaultdict(list)
    for i, r in enumerate(rows):
        if r['sample']=='pool':
            for era in (r['era'], None):
                pools[r['b'],r['k'],era].append(i)
    rng = random.Random(SEED)
    decks = defaultdict(list)
    pairs = []
    for r in rows:
        if r['sample']!='outlier':
            continue
        key = (r['b'],r['k'],r['era'])
        if not pools[key]:
            assert key[:2]==(4,0)
            key = (4,0,None)
        deck = decks[key]
        if not deck:
            deck.extend(pools[key])
            rng.shuffle(deck)
        i = deck.pop()
        n = len(pairs)+1
        r['pair'] = n
        pairs.append((r, dict(rows[i], sample='control', pair=n)))
    return pairs


def write_tsv(name, rows):
    with (D/(name+'.tsv')).open('w') as f:
        out = csv.DictWriter(f, fieldnames=rows[0].keys(), delimiter='\t', lineterminator='\n')
        out.writeheader()
        out.writerows(rows)


def label(r):
    return ('Pluto' if r['b']==9 else BODIES[r['b']]) + ' ' + CODE[r['k']]


def metrics(rs, key, change=False):
    vals = [r[key] - (r['base'] if change else 0) for r in rs]
    n = len(rs)
    i = max(range(n), key=lambda j: abs(vals[j]))
    worst = rs[i]
    return (f"{fsum(vals)/n:+.4f} | {sqrt(fsum(x*x for x in vals)/n):.4f} | "
            f"{vals[i]:+.4f} | {worst['date']} {worst['time']} {label(worst)}")


def summary(rows, pairs):
    cases, controls = map(list, zip(*pairs))
    for r, c in pairs:
        assert abs(r['base'])>60 and abs(c['base'])<=30
        assert (r['b'],r['k']) == (c['b'],c['k'])
    variants = [('base','Stock'), ('off','Off'), ('floor','Floor'), ('star','Star')]
    totals = ['| Sample | Run | N | Mean (s) | RMS (s) | Worst (s) | Worst at | Mean shift (s) | RMS shift (s) | Largest shift (s) | Largest shift at |',
              '|:---|:---|---:|---:|---:|---:|:---|---:|---:|---:|:---|']
    eras = ['| Years | Disc | Near | Slow | Other | Total | Controls on disc | Controls near |',
            '|:---|---:|---:|---:|---:|---:|---:|---:|']
    for i, span in enumerate(ERAS):
        matching = [(r,c) for r,c in pairs if r['era']==i]
        a = Counter(r['group'] for r,c in matching)
        b = Counter(c['group'] for r,c in matching)
        eras.append(f"| {period(span)} | {a['disc']} | {a['near']} | {a['slow']} | {a['other']} | "
                    f"{len(matching)} | {b['disc']} | {b['near']} |")
    write('classes',eras)
    for name, group in [('Outliers',cases), ('Controls',controls),
                        ('Mercury–Neptune',[r for r in rows if r['b']!=9]),
                        ('Pluto',[r for r in rows if r['b']==9])]:
        for i in [None, *range(len(ERAS))]:
            rs = [r for r in group if i is None or r['era']==i]
            if not rs or (name=='Pluto' and i is not None):
                continue
            era = '2009…2027' if name=='Pluto' else period(ERAS[i]) if i is not None else 'all'
            for key, title in variants:
                change = metrics(rs,key,True) if key!='base' else '— | — | — | —'
                totals.append(f'| {name} {era} | {title} | {len(rs)} | {metrics(rs,key)} | {change} |')
    write('variants',totals)
    print('Outliers by group',Counter(r['group'] for r in cases))
    print('Distinct controls',len({(r['b'],r['k'],r['stamp']) for r in controls}))
    print('Same era', sum(r['era']==c['era'] for r,c in pairs))
    print('Below 1 arcsec (centre, throughout bin, anywhere in bin)',
          sum(r['subarc'] for r in cases),sum(max(abs(r[k]) for k in ('early','late'))<1 for r in cases),
          sum(min(abs(r[k]) for k in ('early','late'))<1 for r in cases))
    for key, title in variants:
        print(title, 'outliers still over 60 s', sum(abs(r[key])>60 for r in cases),
              'within 30 s', sum(abs(r[key])<=30 for r in cases))


def appendix(pairs):
    lines = []
    for i, span in enumerate(ERAS):
        lines += ['<details>',f'<summary>Pairs for outliers in {period(span)}</summary>','',
                  '| Pair | NAOJ TT | Event | Group | Sep (°) | Radius (″) | Bend (″) | δλ (″) | Rate (°/day) | Miss (″) | Stock (s) | ΔOff (s) | ΔFloor (s) | ΔStar (s) |',
                  '|---:|:---|:---|:---|' + '---:|'*10]
        for case, control in pairs:
            if case['era'] != i:
                continue
            for prefix,r in [('O',case),('C',control)]:
                shifts = ' | '.join(f"{r[k]-r['base']:+.4f}" for k in ('off','floor','star'))
                group = '—' if prefix=='C' and r['group']=='other' else r['group']
                lines.append(f"| {prefix}{r['pair']} | {r['date']} {r['time']} | {label(r)} | {group} | "
                             f"{r['sep']/3600:.6f} | {r['radius']:.2f} | {r['bend']:.6f} | {r['dl']:+.6f} | "
                             f"{r['rate']:+.5f} | {r['angle']:+.4f} | {r['base']:+.4f} | {shifts} |")
        lines += ['', '</details>', '']
    write('pairs',lines)


if __name__ == '__main__':
    build()
    rows = measure()
    pairs = controls(rows)
    write_tsv('geometry', rows)
    write_tsv('matched', [r for pair in pairs for r in pair])
    summary(rows, pairs)
    appendix(pairs)
    print(len(rows), len(pairs), max(abs(r['original']-r['base']) for r in rows))
