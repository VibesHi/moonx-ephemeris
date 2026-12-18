"""PDF page indices here are zero-based. The report uses the printed numbers.

Supply two independent text extracts of the IAE "TRUE AYANAMSA FOR 5h 29m"
table beside the ZIPs in W, or set IAE_EXTRACTS to the directory containing
iae-2026-pages.txt (printed p. 419) and iae-2027-pages.txt (printed p. 423).
For example, on macOS use tests/gen_iae_pdfpages.swift on the respective
PDFs with page ranges 424 425 and 429 430. Keep the heading and all 164
cells in printed row order, including repeated dates.
"""
import calendar
import datetime as dt
import os
import re
import zipfile
from pathlib import Path
import numpy as np
import pymupdf
from stats import probe,table,W,engine,epoch,D

signs='mesha vrisha mithuna karkata simha kanya tula vrischika dhanus makara kumbha mina'.split()
aliases={'kartaka':'karkata','kumba':'kumbha','sdhanus':'dhanus'}
number={k:30*i for i,k in enumerate(signs)}
angle=r'(\d{1,2}) 24 (\d\d) (\d\d\.\d)'
event=r'([a-z]+)(\d+),(\d+)h(\d+)m?\.(\d)m?'
def extract():
    ay,months,events,anchors=[],[],[],[]
    for year,page,start,skip in [(2024,423,385,6),(2025,420,382,5),
                                 (2026,424,386,5),(2027,429,391,6)]:
        z=zipfile.ZipFile(W/f'{year}.zip')
        assert len(z.namelist())==1
        doc=pymupdf.open(stream=z.read(z.namelist()[0]),filetype='pdf')
        s=' '.join(doc[page].get_text().split())
        a=re.findall(angle,s)
        assert len(a)==164
        if year>=2026:
            src=Path(os.environ.get('IAE_EXTRACTS',W))
            old=(src/f'iae-{year}-pages.txt').read_text().split('TRUE AYANAMSA FOR 5h 29m')[-1]
            assert a==re.findall(angle,' '.join(old.split()))
        obs={}
        for i,(day,m,sec) in enumerate(a):
            date=dt.datetime(year,1,1,5,29)+dt.timedelta(days=3*(i//4+40*(i%4)))
            assert date.day==int(day)
            v=24*3600+int(m)*60+float(sec)
            assert obs.setdefault(date,v)==v
        assert len(obs)==161
        ay.extend((year,date,v) for date,v in sorted(obs.items()))
        means=re.findall(r'24⁰(\d\d)′(\d\d)″\.(\d\d)',s)
        assert len(means)==2
        for k,(m,sec,frac) in enumerate(means):
            anchors.append((year,dt.datetime(year+k,1,1)-dt.timedelta(days=1),
                            24*3600+int(m)*60+float(sec+'.'+frac)))
        for j in range(15):
            i=start+2*j
            p=doc[i]
            full=''.join(p.get_text().lower().split())
            # First Gregorian date from facing calendar (July 2027 also printed at right).
            mon=(j-1)%12+1
            r=calendar.month_abbr[mon]+r'\D{0,7}(\d{2})'
            header=doc[i-1].get_text() if (year,j)!=(2027,7) else p.get_text()
            day=int(re.search(r,' '.join(header.split()))[1])
            date=dt.datetime(year+(j-1)//12,mon,day)
            if j: assert (date-previous).days in (30,31)
            previous=date
            m,sec=re.search(r"ayanamsaon1st:?24[0˚°](\d\d)[/'](\d\d)",full).groups()
            months.append((year,date+dt.timedelta(hours=5,minutes=29),24*3600+int(m)*60+int(sec)))
            foot=''.join(p.get_text(clip=(0,p.rect.height*.8,p.rect.width,p.rect.height)).lower().split())
            moon=foot.split('moonenters')[-1].split('sunenter')[0]
            # One missing separator, one whole-minute value and one missing hour.
            moon=moon.replace('dhanus1122h','dhanus11,22h').replace('mesha27,33h8m','mesha27,33h8.0m')
            moon=moon.replace('makara19,41m.3','makara19,99h41m.3')
            sun=re.findall('sunenters[:-]*nir(?:ayana|\\.)?'+event,foot)
            assert len(sun)==1,(year,i,sun)
            lunar=re.findall(event,moon)
            assert len(lunar) in (13,14),(year,i,moon)
            assert len(lunar)==moon.count('h0')+sum(moon.count('h'+v) for v in '123456789')
            for body,rows in [('sun',sun),('moon',lunar)]:
                for s,n,h,m,tenth in rows:
                    sign=number[aliases.get(s,s)]
                    assert int(m)<60 and (int(h)<34 or h=='99')
                    stamp=date+dt.timedelta(days=int(n)-1,hours=int(h)%99,minutes=int(m),seconds=6*int(tenth))
                    events.append((year,body,i-skip,stamp,sign,int(h)))
    return ay,months,events,anchors

def measure():
    ay,months,events,anchors=extract()
    lines=[]
    for group,rows in [('True',ay),('Header',months),('Mean',anchors)]:
        y=np.array([row[0] for row in rows])
        dates=np.array([row[1].date().isoformat() for row in rows])
        # Year.0 precession constants at January 0 TT. δT inversion to well under 1 s.
        def instant(d):
            if group!='Mean':return engine(d)-19800
            t=engine(d)
            for _ in range(3):
                delta=probe('delta',[(t,0)])[0,0]
                t=engine(d)-delta
            return t
        res=probe('ayan',[(instant(row[1]),0) for row in rows])[:,int(group=='Mean')]-[r[2] for r in rows]
        for yr in [2024,2025,2026,2027,0]:
            mask=y==yr if yr else y>0
            lines.append(table(group+' '+str(yr or 'all'),res[mask],dates[mask]))
        if group=='True':
            for mask,name in [((y==2026)&(dates<'2027-02-13'),'2026 before step'),
                              ((y==2026)&(dates>='2027-02-13'),'2026 tail'),
                              ((y==2027)&(dates>='2027-02-12')&(dates<='2027-04-25'),'2027 nearest')]:
                lines.append(table(name,res[mask],dates[mask]))
        for year in range(2024,2028):
            v=res[y==year]
            print(group,year,'above 0.06',np.sum(abs(v)>.06),'max',v[np.argmax(abs(v))])
        with (W/(group+'.tsv')).open('w') as f:
            for row,err in zip(rows,res):print(*row,err,file=f)
    (W/'iae_angles.md').write_text('\n'.join(lines))
    # Enumerate tropical boundaries, then solve the moving offset in each interval.
    offsets=[]
    t=engine(dt.datetime(2023,12,15))
    while t<engine(dt.datetime(2028,3,23)):
        tropical,sign,when,err=probe('offset',[(t,0)])[0]
        if offsets: assert (sign-offsets[-1][1])%360==30 and offsets[-1][2]<tropical
        offsets.append((tropical,sign,when,err))
        t=tropical+60
    print('offset count, worst tropical residual',len(offsets),max(abs(r[3]) for r in offsets))
    lines=[]
    by_sign=[]
    for body in ['sun','moon']:
        records=[r for r in events if r[1]==body]
        for l,r in zip(records,records[1:]):
            if l[0]==r[0] and (r[4]-l[4])%360!=30: print('sign skip',l,r)
        printed=np.array([engine(r[3])-19800 for r in records])
        # Start inside the preceding sign. A sign recurs only once in the match window.
        lib=probe(body,[(p-(6 if body=='moon' else 14)*D,r[4]) for r,p in zip(records,printed)])
        years=np.array([r[0] for r in records])
        dates=np.array([str(r[3])+' '+str(r[4])+'°' for r in records])
        ok=np.array([r[-1]!=99 for r in records])
        diff=lib[:,0]-printed
        assert np.max(abs(diff))<2*D
        print(body,'total',len(records),'rolled',sum(24<=r[-1]<99 for r in records),
              'max root seconds',np.max(abs(lib[:,2])))
        if body=='moon':
            alt=np.array([min((t for _,s,t,_ in offsets if s==r[4]),key=lambda t:abs(p-t))
                          for r,p in zip(records,printed)])
            print('largest difference between solvers',abs(alt-lib[:,0]).max())
            assert np.max(abs(alt-lib[:,0]))<.01
        with (W/(body+'.tsv')).open('w') as f:
            for row,v,out in zip(records,diff,lib):
                print(*row,v,epoch+dt.timedelta(seconds=out[0]+19800-64),*out[1:],file=f)
                if abs(v)>120: print('large',row,round(v,1))
        for yr in [2024,2025,2026,2027,0]:
            ix=(years==yr if yr else years>0)&ok
            label=str(yr or 'all')
            lines.append(table(body+' '+label,diff[ix],dates[ix],3))
            if body=='moon':
                lines.append(table('offset '+label,(alt-printed)[ix],dates[ix],3))
        for i,s in enumerate(signs):
            ix=np.array([r[4]==30*i for r in records])&ok
            by_sign.append(table(f'{body} {s.title()} {30*i}°',diff[ix],dates[ix],3))
        # Effects of a clock assumption and of matching the nutation in both terms.
        extra=[]
        approx=np.where(years==2024,70,69)
        for yr in [2024,2025,2026,2027,0]:
            ix=(years==yr if yr else years>0)&ok
            label=str(yr or 'all')
            for key,vals in [('ΔT shift',lib[:,1]-approx),('nutation',lib[:,3]),('TT−DE',lib[:,5])]:
                extra.append(table(key+' '+label,vals[ix],dates[ix]))
            if body=='moon':
                extra.append(table('app−geo '+label,lib[ix,4],dates[ix]))
                extra.append(table('TT−geo '+label,(lib[:,5]+lib[:,4])[ix],dates[ix]))
        (W/(body+'_effects.md')).write_text('\n'.join(extra))
        # R apparent minus printed, with the issue's year-level ΔT as a sensitivity check.
        independent=diff+lib[:,1]-lib[:,5]-approx
        outliers=abs(independent)>60
        print('DE within minute',body,ok.sum()-np.sum(outliers&ok),'worst inside',max(abs(independent[~outliers&ok])))
        for yr in [2024,2025,2026,2027,0]:
            ix=(years==yr if yr else years>0)&ok&~outliers
            if body=='moon':
                lines.append(table('moon subset '+str(yr or 'all'),diff[ix],dates[ix],3))
            lines.append(table(body+' TT estimate '+str(yr or 'all'),(diff+lib[:,1]-approx)[ix],dates[ix],3))
        if body=='moon':
            odd=[]
            for r,v,z in zip(records,diff,independent):
                if abs(z)>60 and r[-1]!=99:
                    odd.append(f'| {r[0]} p. {r[2]} | {r[3]} | {r[4]}° | {v:+.1f} | {z:+.1f} |')
            (W/'odd.md').write_text('\n'.join(odd))
        print(body, 'unique events',len(set(lib[:,0].round(1))), 'unique printed',len(set(printed[ok])))
        print('signs',np.unique([r[4] for r in records],return_counts=True))
    (W/'iae_events.md').write_text('\n'.join(lines))
    (W/'iae_signs.md').write_text('\n'.join(by_sign))

if __name__=='__main__': measure()
