"""Cross-check counts, boundary cases, changes in convention and the report tables."""
from pathlib import Path
from compare import read, solar_test, date, W
from collections import Counter
import csv, hashlib

root=Path(__file__).parent
for f in csv.DictReader((root/'downloads.tsv').open(),delimiter='\t'):
    data=(W/f['file']).read_bytes()
    assert len(data)==int(f['bytes']) and hashlib.sha256(data).hexdigest()==f['sha256']
events=read()
assert len(events)==26260
for b in 'SL':
    rows=[e for e in events if e['body']==b and -1999<=e['y']]
    jp=[e for e in events if e['body']==b and e['y']<3000]
    def counts(group,ref):
        return (sum(e[ref]!='-' for e in group),
                sum(e[ref]!='-' and e['m']!='-' for e in group),
                sum(e[ref]!='-' and e['m']=='-' and e['y']<3000 for e in group),
                sum(e[ref]=='-' and e['m']!='-' for e in group),
                sum(e[ref]!=e['m'] and '-' not in (e[ref],e['m']) for e in group))
    assert counts(rows,'n')==dict(S=(11898,11890,7,0,7),L=(12064,12062,0,2,5))[b]
    assert counts(rows,'d')==dict(S=(11898,11890,7,0,5),L=(12069,12064,3,0,4))[b]
    assert counts(jp,'j')==dict(S=(11899,11892,7,0,81),L=(12181,12066,115,0,45))[b]
    assert all(e['internal']==e['d'] for e in rows if e['y']==3000)
    print(b,'different date after UT conversion',sum(date(e['ut'])!=e['date'] for e in jp if 'ut' in e))
    if b=='S':
        assert Counter((e['f'],e['d']) for e in rows if e['f']!=e['d'])=={
            ('T','P'):2, ('P','-'):1, ('P','T'):1, ('T','H'):1,
            ('-','P'):1, ('P','A'):1, ('H','A'):1}
        assert sum(e['a']!=e['j'] for e in jp)==23
        assert all(e['ajx'][4]>0 for e in jp if e['aj']=='H')
        assert [e['date'] for e in rows if e['b']!=e['n']]==['2931-12-30']
        assert [e['date'] for e in rows if e['c']!=e['d']]==['2931-12-30']
        assert [e['date'] for e in rows if e['dg']!=e['d']]==['0985-07-20']
        ends=Counter((e['ajx'][7]>0,e['ajx'][8]>0,e['j']) for e in jp if e['aj']=='H')
        assert ends=={(False,False,'H'):520,(True,False,'T'):22,(False,True,'H'):19}
        assert sum(e['aj']!=e['j'] for e in jp)==22
        for e in rows:
            if len({e[s] for s in 'mnd'})==1 or e['y']==3000: continue
            i=solar_test(e)
            print(e['date'],e['m'],e.get('code','-'),e['j'],e['d'],
                  *[f"{e[s+'x'][i]:+.4f}" if s+'x' in e else '—' for s in 'mbfd'])
    else:
        assert [e['date'] for e in rows if e['i']!=e['d']]==['1553-07-25']
        assert all(e['aj']==e['j']==e['a'] for e in jp)
        assert sum(e['c']!=e['j'] for e in jp)==38
        for e in rows:
            if len({e[s] for s in 'mnd'})==1 or e['y']==3000: continue
            codes={e[s] for s in 'mnd'}
            i=0 if '-' in codes else 2 if 'T' in codes else 1
            print(e['date'],e['m'],e.get('code','-'),e['j'],e['d'],e.get('umag','—'),
                  *[f"{e[s+'x'][i]:+.4f}" for s in 'mdi'])
report=(root.parent.parent/'23-precision/W3-eclipses.md').read_text()
for name in ['mag']+[b+s for b in 'SL' for s in ['n','j','d','cases','time','ref','clock','jclock','gamma']]:
    assert (W/(name+'.md')).read_text().strip() in report, name
for e in events:
    if ((e['y']>=-1999 and len({e[s] for s in 'mnd'})>1) or
        (e['y']<3000 and len({e[s] for s in ('m','d','j','aj')})>1)):
        assert e['date'] in report, e['date']
print('Tables, dates, source hashes and counts verified.')
