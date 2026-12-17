"""Produce the report's tables from cached responses. No network access."""
from collections import Counter, defaultdict
from dataclasses import replace
from hashlib import sha256
from math import fsum, sqrt
import json

from compare import BODIES, KINDS, D, YEARS, match, check_longitudes, check_japan, enumerate_events
from fetch import table_url, PLUTO_YEARS

ERAS = [(-2000, -1050), (-1000, -50), (0, 950), (1000, 1850), (1900, 1949),
        (1950, 1999), (2000, 2049), (2050, 2100), (2150, 2950)]
DENSE = (1900, 2100)
ALL = (-2000, 2950)
assert [y for lo, hi in ERAS for y in YEARS if lo <= y <= hi] == YEARS
CODE = {0: 'Conj', 1: 'East', 2: 'Opp', 3: 'West', 4: 'Inf', 5: 'Sup',
        10: 'New', 11: 'First', 12: 'Full', 13: 'Last'}


def period(span):
    if span == ALL:
        return 'All 296 years'
    return ('%d…%d' % span).replace('-', '−')


def subset(pairs, span):
    lo, hi = span
    return [p for p in pairs if lo <= p.ref.y <= hi]


def split(pairs):
    return [('Planets', [p for p in pairs if p.ref.b]), ('Moon', [p for p in pairs if not p.ref.b])]


def stats(data, value=lambda p: p.err, detail=True):
    n = len(data)
    if not n:
        return '0 | — | — | — | — | —'
    v = [value(p) for p in data]
    worst = max(data, key=lambda p: abs(value(p)))
    ref = worst.ref
    when = f'{ref.date} {ref.time}'
    if detail:
        when += (f' {BODIES[ref.b]}' if ref.b else '') + f' {CODE[ref.k]}'
    hits = sum(abs(x) <= 30 for x in v)
    return (f'{n:,} | {fsum(v)/n:+.2f} | {sqrt(fsum(x*x for x in v)/n):.2f} | '
            f'{value(worst):+.2f} | {when} | {100*hits/n:.2f}%')


def head(field, scale='TT'):
    return [f'| {field} | N | Mean (s) | RMS (s) | Worst (s) | NAOJ {scale} at worst | Within ±30 s |',
            '|:---|---:|---:|---:|---:|:---|---:|']


def by_era(pairs):
    lines = head('Years and group')
    for span in (DENSE, ALL, *ERAS):
        for label, ps in split(subset(pairs, span)):
            lines.append(f'| {period(span)} · {label} | {stats(ps)} |')
    return lines


def details(pairs):
    lines = []
    for span in (DENSE, ALL, *ERAS):
        rows = subset(pairs, span)
        lines += ['<details>', f'<summary>{period(span)} · {len(rows):,} events</summary>', '']
        lines += head('Body and event')
        for b in (1, 2, 4, 5, 6, 7, 8, 0):
            for k in ([4, 5] if b in [1, 2] else [0, 1, 2, 3] if b else [10, 11, 12, 13]):
                data = [p for p in rows if (p.ref.b, p.ref.k) == (b, k)]
                lines.append(f'| {BODIES[b]} · {CODE[k]} | {stats(data, detail=False)} |')
        lines += ['', '</details>', '']
    return lines


def by_event(pairs, spans=(DENSE, ALL), kinds=(4, 5, 0, 1, 2, 3, 10, 11, 12, 13)):
    lines = head('Event')
    for span in spans:
        rows = subset(pairs, span)
        for k in kinds:
            data = [p for p in rows if p.ref.k == k]
            lines.append(f'| {period(span)} · {KINDS[k]} | {stats(data)} |')
    return lines


def station_list(stations):
    bodies = [b for b in BODIES if b]
    lines = ['| Years | ' + ' | '.join(BODIES[b] for b in bodies) + ' | Total |',
             '|:---|' + '---:|' * 8]
    for span in (DENSE, ALL, *ERAS):
        c = Counter(e.b for e in stations if span[0] <= e.y <= span[1])
        lines.append(f'| {period(span)} | ' + ' | '.join(str(c[b]) for b in bodies) + f' | {c.total()} |')
    lines += ['', '<details>', '<summary>Station dates and times by planet, TT as printed</summary>', '',
              'Each entry is MM-DD hh:mm in the year at left. A dash means no station that year.', '',
              '| Year | ' + ' | '.join(BODIES[b] for b in bodies) + ' |', '|---:|' + ':---|' * 7]
    times = defaultdict(list)
    for e in stations:
        times[e.y, e.b].append(f'{e.date[-5:]} {e.time}')
    for y in YEARS:
        lines.append(f'| {y} | ' + ' | '.join(', '.join(times[y, b]) or '—' for b in bodies) + ' |')
    return lines + ['', '</details>']


def write(name, lines):
    (D/(name + '.md')).write_text('\n'.join(lines).strip() + '\n')


def tt_tables():
    pairs, stations, _ = match(YEARS)
    diagnostic = check_longitudes(pairs)
    write('by-era', by_era(pairs))
    write('by-event', by_event(pairs))
    write('planet-eras', by_event(pairs, ERAS, (4, 5, 0, 1, 2, 3)))
    write('details', details(pairs))
    write('stations', station_list(stations))
    print(len(pairs), 'TT matches,', len(stations), 'stations')
    print(Counter(e.time for e in stations + [p.ref for p in pairs] if e.time.startswith('24')))
    for p in sorted(diagnostic, key=lambda p: -abs(p.err))[:8]:
        print(p.ref, p.err, diagnostic[p])
    return pairs


def ut_tables(tt):
    ut, _, headers = match(YEARS, 'ut')
    check_japan(ut)
    print('UT', len(ut), 'labels', Counter(label for dt, label in headers.values()))
    # Validate that the two printed minutes fit the stated shift. Join by
    # unrounded library instant, so that year boundaries cannot shift the pairing.
    by_id = lambda ps: {(p.ref.key, p.ut): p for p in ps}
    t, u = by_id(tt), by_id(ut)
    assert len(t) == len(tt) and len(u) == len(ut)
    shared = t.keys() & u.keys()
    print(len(shared), 'common', [t[i].ref for i in t.keys()-shared], [u[i].ref for i in u.keys()-shared])
    gaps = [t[i].ref.stamp - u[i].ref.stamp - headers[t[i].ref.y][0] for i in shared]
    print('Paired minute shift less stated ΔT, min/max', min(gaps), max(gaps))
    assert max(map(abs, gaps)) <= 60.05
    shift = lambda p: headers[p.ref.y][0] - p.dt
    residual = lambda p: p.ut - p.ref.stamp
    lines = head('Years and group', 'UT')
    for span in (DENSE, ALL, *ERAS):
        for label, ps in split(subset(ut, span)):
            lines.append(f'| {period(span)} · {label} | {stats(ps, residual)} |')
    write('ut', lines)
    lines = head('Years')
    for span in (DENSE, ALL, *ERAS):
        lines.append(f'| {period(span)} | {stats(subset(tt, span), shift)} |')
    write('shift', lines)
    rows = ['| Year | NAOJ setting | NAOJ ΔT (s) | MDC ΔT range (s) | Mean UT shift (s) |',
            '|---:|:---|---:|---:|---:|']
    for y, (dt, label) in headers.items():
        vals = [p.dt for p in tt if p.ref.y == y]
        rows.append(f'| {y} | {label} | {dt:.1f} | {min(vals):.2f}…{max(vals):.2f} | '
                    f'{dt-fsum(vals)/len(vals):+.2f} |')
    write('annual', rows)
    for mode, ps in [('TT', tt), ('UT', ut)]:
        with (D/(mode+'.tsv')).open('w') as f:
            print('date\ttime\tbody\tevent\tnaoj_s\tmdc_ut_s\tmdc_dt_s\tnaoj_dt_s\tresidual_s', file=f)
            for p in ps:
                e = p.ref
                print(e.date, e.time, BODIES[e.b], KINDS[e.k], e.stamp, p.ut, p.dt,
                      0 if mode=='TT' else headers[e.y][0], p.err if mode=='TT' else residual(p),
                      sep='\t', file=f)
    return headers


def pluto(annual):
    ps, _, headers = match(PLUTO_YEARS, 'pluto')
    assert all(headers[y][0] == annual[y][0] for y in PLUTO_YEARS)
    dt = lambda p: headers[p.ref.y][0]
    corrected = [replace(p, ref=replace(p.ref, stamp=p.ref.stamp + dt(p))) for p in ps]
    check_longitudes(corrected)
    rows = head('Pluto, 2009…2027', 'UT')
    for label, func in [('TT', lambda p: p.err - dt(p)),
                        ('UT', lambda p: p.ut - p.ref.stamp),
                        ('UT shift', lambda p: dt(p) - p.dt)]:
        for k in (0, 2):
            events = [p for p in ps if p.ref.k == k]
            rows.append(f'| {label} · {CODE[k]} | {stats(events, func, False)} |')
    write('pluto', rows)
    with (D/'pluto.tsv').open('w') as f:
        print('date\ttime\tevent\tnaoj_ut_s\tmdc_ut_s\tmdc_dt_s\tnaoj_dt_s\ttt_residual_s', file=f)
        for p in ps:
            print(p.ref.date, p.ref.time, KINDS[p.ref.k], p.ref.stamp, p.ut, p.dt, dt(p),
                  p.err - dt(p), sep='\t', file=f)


def provenance():
    def load(key):
        body = (D/f'{key}.html').read_bytes()
        meta = json.loads((D/f'{key}.json').read_text())
        assert len(body) == meta['size'] and sha256(body).hexdigest() == meta['sha256']
        assert meta['status'] == 200
        return meta, body

    text = ['| Page | Fetched (UTC) | Bytes | SHA-256 |', '|:---|:---|---:|:---|']
    for key in ['glossary', 'phenomena-ja', 'moon', 'time', 'fy2026', 'py2026', 'standard',
                *(f'pluto{y}' for y in PLUTO_YEARS)]:
        m, _ = load(key)
        text.append(f"| [{key}]({m['url']}) | {m['date'][:10]} | {m['size']} | {m['sha256']} |")
    write('sources', text)
    rows = ['| Year | TT bytes | TT SHA-256 | UT bytes | UT SHA-256 |', '|---:|---:|:---|---:|:---|']
    digests = {mode: sha256() for mode in ('tt', 'ut')}
    totals = Counter()
    dates = set()
    for y in YEARS:
        row = f'| {y} |'
        for mode, digest in digests.items():
            m, body = load(f'{mode}{y}')
            assert m['url'] == table_url(y, mode)
            dates.add(m['date'][:10])
            totals[mode] += len(body)
            digest.update(body)
            row += f" {len(body)} | {m['sha256']} |"
        rows.append(row)
    print(dates, totals, {k: v.hexdigest() for k, v in digests.items()})
    write('sizes', rows)


if __name__ == '__main__':
    enumerate_events()
    pluto(ut_tables(tt_tables()))
    provenance()
