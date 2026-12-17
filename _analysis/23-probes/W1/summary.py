"""Condense the saved event and query ledgers. Inputs are all local."""
from daily import *


def dist(n,total,sq):
    return f'{n} {total/n:+.7f} {math.sqrt(sq/n):.6f}'


daily=defaultdict(Counter)
replay=defaultdict(Counter)
bad=defaultdict(dict)
for block in blocks():
    a,n,x,z=block
    e=era(a)
    for y,b,k,c in json.loads((W/(name(block)+'.days')).read_text()):
        for i in [e,'all',(b,k),('lat',abs(y)),('zone',z)]:
            daily[i].update(c)
    for key,c in json.loads((W/(name(block)+'.stats')).read_text()):
        k=tuple(key)
        for group in [e,'all',('zone',z)]: replay[group][k]+=c
    def worst(label,delta,where):
        for gr in [e,'all']:
            if abs(delta)>abs(bad[gr].get(label,(0,))[0]):
                bad[gr][label]=(delta,where)
    for row in (W/(name(block)+'.daily')).read_text().splitlines():
        y,b,k,tag,t,diff,*etc=row.split()
        if tag=='day':
            worst('day',int(diff),(stamp(a+int(t)),x,y,b,k))
        elif tag=='cross':
            status=''.join('?' if p=='None' else '+' if float(p)>0 else '-' for p in etc[4:])
            daily['all'][status]+=1
            worst('cross',float(etc[1])-float(etc[0]),(stamp(a+float(etc[0])//day),x,y))
        elif tag=='repeat':
            worst('repeat',1,(stamp(a+float(diff)//day),x,y))
            worst('repeatMicroseconds',float(etc[-1]),(stamp(a+float(diff)//day),x,y))
    for row in (W/(name(block)+'.replay')).read_text().splitlines():
        y,u,k,typ,err,*etc=row.split()
        if k=='swap': continue
        t=float(u)
        point=(stamp(a+t//day),x,y,k,t%day,err)
        worst(typ,int(err) if typ=='count' else 1,point)
        if typ=='count':
            replay['bylat']['count',abs(int(y)),int(err)]+=1
            worst('num'+k,int(err),point)
        else:
            replay['why'][typ,k,etc[0]]+=1
            if k not in ('in','out'): worst(typ+'Normal',1,point)
for i in [*range(6),'all',(0,'r'),(0,'s'),(1,'r'),(1,'s'),*[('lat',y) for y in sorted(set(map(abs,lats)))],
          *[('zone',k) for k in (0,-3.5,5.5)]]:
    c=daily[i]
    if type(i)==int:
        print('order',i,c['crossPairs'],c['crossWrong'],c['next0ok'],c['next0repeat'])
    print('daily',i,*[c[k] for k in ['days','ref','api','absent','double','allmiss','allextra','alldate',
         'alldateIn','fn','fp','inversions','short','slot','bad','sum']],dist(c['days'],c['sum'],c['ss']))
print(daily['all'])
for i in [*range(6),'all']:
    c=replay[i]
    print('era',i,bad[i])
    for key in ['count','rise','start','twoRise','noRiseNoon','resetInGap']:
        hist=Counter()
        for k,m in c.items():
            if k[0]==key: hist[k[-1]]+=m
        n=sum(hist.values())
        if key in ['count','noRiseNoon']:
            print(key,dist(n,sum(v*m for v,m in hist.items()),sum(v*v*m for v,m in hist.items())),hist)
        else:
            err=n-hist['hit']-hist['absent']
            print(key,dist(n,err,err),hist)
for key in ['count','rise','start','twoRise','resetInGap','riseCause','startCause','countCause','swaps']:
    print(key,{k[1:]:v for k,v in sorted(replay['all'].items()) if k[0]==key})
print(replay['bylat'])
print(replay['why'])
