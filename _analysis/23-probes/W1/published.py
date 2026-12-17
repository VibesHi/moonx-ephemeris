"""Direct list checks. No remote access. Read B's one-day files in place."""
from daily import *
from hashlib import sha256


def output(src):
    with (W/'sources.tsv').open('w') as f:
        print('name','UTC','bytes','SHA256','url',sep='\t',file=f)
        for row in sorted(src):
            print(*row,sep='\t',file=f)
    p=(W/'sources.tsv').read_bytes()
    print('sources',len(src),len(p),sha256(p).hexdigest())
    # The compact input index omits the repeated URLs. The complete URL manifest
    # can be generated without contacting either publisher.
    digest=''.join(f'{name}\t{date}\t{size}\t{sha}\n' for name,date,size,sha,url in sorted(src))
    (W/'inputs.tsv').write_text(digest)
    expected=Path(__file__).with_name('inputs.tsv')
    if expected.exists() and digest!=expected.read_text():
        print('Input dates or bytes differ. Review new sources.tsv before comparing numbers.')


def public(t,x,y,b):
    r,s=d(),d()
    assert [lib.mdcMoonRiseSet,lib.mdcSunRiseSet][b](t,math.radians(x),math.radians(y),C.byref(r),C.byref(s))==0
    return [r.value,s.value]


def usno():
    sources=[]
    stats=defaultdict(Counter)
    examples={}
    seen=set()
    with (P/'B'/'manifest.tsv').open() as f:
        for row in csv.DictReader(f,delimiter='\t'):
            path=P/'B'/row['name']
            if '/rstt/oneday?' not in row['url'] or not path.exists(): continue
            data=path.read_bytes()
            assert len(data)==int(row['bytes']) and sha256(data).hexdigest()==row['sha256']
            sources.append((path.name,row['fetched_utc'],len(data),row['sha256'],row['url']))
            obj=json.loads(data)
            x,y=obj['geometry']['coordinates']
            body=obj['properties']['data']
            assert body['tz']==0 and not body['isdst']
            year=body['year']
            a=jd(year,body['month'],body['day'])
            assert stamp(a) in path.name
            start=engine(a)
            seen.add((x,y,a))
            e=min(year//100,20)
            c=stats[e]
            c['days']+=1
            for b,key in enumerate(['moondata','sundata']):
                tab=body[key]
                scans=[public(start+t,x,y,b) for t in (0,-43200,43200)]
                order=[]
                for j,k in enumerate(['Rise','Set']):
                    def time_of(line):
                        h,m=map(int,line['time'].split(':'))
                        return (h*60+m)*60
                    ref=[time_of(row) for row in tab if row['phen']==k]
                    assert sorted(ref)==ref
                    got=scans[0][j]
                    actual=[] if math.isnan(got) else [got-start]
                    all_times=[]
                    for pair in scans:
                        t=pair[j]-start
                        if -30<=t<day-30 and near(all_times,t)==None:
                            all_times=sorted(all_times+[t])
                    assert len(ref)==len(all_times) and all(same(t,u) for t,u in zip(ref,all_times))
                    c['N']+=1
                    c['events']+=len(ref)
                    c['empty']+=not ref
                    c['fn']+=int(bool(ref) and not actual)
                    c['fp']+=int(not ref and bool(actual))
                    if ref and actual:
                        assert same(ref[0],actual[0])
                        order.append((ref[0],actual[0]))
                    diff=len(actual)-len(ref)
                    c['sum']+=diff
                    c['ss']+=diff**2
                    if diff:
                        examples.setdefault(e,(path.name,b,k,diff))
                        print('B',path.name,b,k,ref,actual,all_times)
                if len(order)==2: assert (order[0][0]<order[1][0])==(order[0][1]<order[1][1])
    assert len(seen)==len(sources)
    print('USNO',len(sources),sum(s[2] for s in sources),len({r[2] for r in seen}),examples)
    print('B by era',dict(stats))
    return sources


def noon(a,y,j,model,obs,c):
    # Require 30 h of coverage after the query. Start day counts only after
    # an independent new moon within the observed block.
    epoch=engine(a)
    nm=j[None,'W',2,'n']
    nm2=model[None,'W',2,'n']
    sets=[obs,j[y,'W',0,'r'],model[y,'W',0,'r'],model[y,'L',0,'r']]
    for i in range(1,38):
        t=(i+.5)*day
        nr=[]
        for r in sets:
            p=idx(r,t)
            nr.append(r[p] if p<len(r) and r[p]-t<=horizon else None)
        m=nm[idx(nm,t)-1]
        w=nm[idx(nm,t)]
        expected=w if w-t<=horizon and (nr[0]==None or w<nr[0]) else nr[0]
        for label,fn,ref in [('rise',lib.mdcMoonNextRise,nr[0]),('start',lib.mdcNextLunarDayStart,expected)]:
            v=d()
            assert fn(t+epoch,0,math.radians(y),C.byref(v))==0
            u=None if math.isnan(v.value) else v.value-epoch
            case=group(ref,u)
            if label=='start' and u!=None and ref!=None and (u==got_rise)!=(ref==nr[0]):
                case='wrongkind'
            if label=='rise': got_rise=u
            c[label,case]+=1
            if case not in ['hit','absent']:
                print('noon',stamp(a+i),y,label,case,nr,w,u)
        if m<0: continue
        counts=[]
        for r,ms in zip(sets,[nm,nm,nm2,nm2]):
            counts.append(1+idx(r,t)-idx(r,ms[idx(ms,t)-1]))
        value=C.c_int()
        assert lib.mdcLunarDayNumber(t+epoch,0,math.radians(y),C.byref(value))==0
        c['count',value.value-counts[0]]+=1
        if value.value!=counts[0]:
            print('noon',stamp(a+i),y,'count',counts,value.value)


def horizons():
    sources=[]
    for a in starts:
        block=(a,40,0,0)
        j=read(block,h=True)
        model=read(block)
        c=Counter()
        replay=Counter()
        worst=[]
        # TT query has guards. Score the same 38 complete UT1 days for all six surveys.
        low,high=day,39*day
        for y in lats:
            for b,body in enumerate((301,10)):
                file=W/f'h_{body}_{y}_{a}_40.txt'
                buf=file.read_bytes()
                url,date=file.with_suffix('.url').read_text().splitlines()
                sources.append((file.name,date,len(buf),sha256(buf).hexdigest(),url))
                rows=list(observed(a,y,body))
                q=scan(block,y,b)
                order=[]
                for k,other in [('r','s'),('s','r')]:
                    obs=[t for mark,t,dt,alt,diam in rows if mark==k]
                    if b==0 and k=='r': noon(a,y,j,model,obs,replay)
                    for mark,t,dt,alt,diam in rows:
                        if mark==k:
                            assert (alt*60+diam/120+34>0)==(mark=='r')
                    native=j[y,'H',b,k]
                    common=j[y,'W',b,k]
                    w=model[y,'W',b,k]
                    own=model[y,'L',b,k]
                    c['markers']+=len(obs)
                    valid=[t for t in obs if low<=t<high]
                    c['events']+=len(valid)
                    c['moon' if b==0 else 'sun']+=len(valid)
                    for t in valid:
                        match=near(native,t)
                        if match!=None:
                            assert abs(t-match)<120
                            worst.append((abs(t-match),y,b,k,t,t-match))
                        if int(t//day)!=int((t-120)//day): c['bracket']+=1
                        if near(q[k],t)!=None: order.append((t,near(q[k],t)))
                    # Presence, signed multiplicity residual and printed-day comparisons.
                    for i in range(1,39):
                        u,v=[ix(seq,(i+1)*day)-ix(seq,i*day) for seq in [obs,q[k]]]
                        c['N']+=1
                        c['empty']+=u==0
                        c['double']+=u>1
                        c['fn']+=u>0 and v==0
                        c['fp']+=u==0 and v>0
                        c['sum']+=v-u
                        c['ss']+=(v-u)**2
                        if v!=u and 'first' not in c: c['first']=(stamp(a+i),y,b,k,v-u)
                    for typ,left,right in [('marker',obs,native),('limb',native,common),
                            ('clock',common,w),('theory',w,own),('scan',own,q[k]),
                            ('raw',obs,q[k]),('fixed',w,q[k])]:
                        for case,t,u in differ(left,right,low,high):
                            c[typ+case]+=1
                            if typ=='scan' and case=='miss':
                                step=900 if abs(y)>(66 if b else 62) else 3600 if abs(y)>(63 if b else 58) else 10800
                                s0=(t//day)*day
                                if grid_loss(s0,t,model[y,'L',b,other],step,day)=='short':
                                    c['short']+=1
                                else:
                                    assert any(s0<=p<t for p in q[k])
                                    c['slot']+=1
                            print('H',stamp(a),y,b,k,typ,case,*[describe(seq,t if t!=None else u)
                                  for seq in [obs,native,common,w,own,q[k]]])
                order.sort()
                assert all(x[1]<z[1] for x,z in zip(order,order[1:]))
        first=next(observed(a,0,301))
        print('noons',stamp(a),replay)
        print('H era',stamp(a),dict(c),'max native',max(worst),'dt',lib.model(engine(a))-first[2])
    print('Horizons',len(sources),sum(s[2] for s in sources))
    return sources


if __name__=='__main__':
    files=usno()
    if 'usno' not in sys.argv:
        output(files+horizons())
