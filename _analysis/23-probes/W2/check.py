"""Internal consistency checks on the measured grids and complete phase lists."""
from tables import get,groups,values,math

for _,keys in groups():
    for key in keys:
        assert values[key],key
        for n,total,square,peak,*rest in values[key].values():
            assert n>0 and abs(total)<=abs(n*peak)+1e-8 and square<=n*peak**2+1e-7
for i in range(7):
    for body in ('H.M','H.S','U.M','U.S','R.M','R.S'):
        for q in ('x','y','sep'):
            whole=get(body+'.'+q,i)
            bands=[get(body+'.'+band+'.'+q,i) for band in 'VHZBD']
            assert sum(x[0] for x in bands)==whole[0]
            assert math.isclose(sum(x[2] for x in bands),whole[2],rel_tol=1e-10)
    assert get('D.edge',i)[0]==sum(get('D.k'+str(k),i)[0] for k in range(8))
    assert get('D.atWrong',i)[1]<=get('D.notZero',i)[1]
for tag in 'DGI':
    assert get(tag+'.miss3600')[1]==get(tag+'.oct3600')[1]==0
    assert get(tag+'.miss86400')[1]==0
    assert get(tag+'.new')[0]==get(tag+'.age')[0]==get(tag+'.k0')[0]
    assert get(tag+'.edge')[0]==get(tag+'.oct1')[0]
assert get('H.eq.sep')[0]==69980 and get('R.eq.sep')[0]==1826251
assert get('D.oct60')[1]==get('D.miss60')[1]==0
assert get('D.before')[1]==get('D.after')[1]==0
print("W2 grid, era, phase and reset checks passed")
