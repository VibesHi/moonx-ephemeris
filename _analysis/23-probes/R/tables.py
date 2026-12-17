"""Build the numerical section of R-chain.md from check and measure output."""
from pathlib import Path
import sys
import hashlib
import numpy as np

raw = Path(sys.argv[1])
bodies = {301: "Moon", 10: "Sun", 1: "Mercury", 2: "Venus", 4: "Mars", 5: "Jupiter",
          6: "Saturn", 7: "Uranus", 8: "Neptune", 9: "Pluto"}
planets = {10*i+10: name for i, name in bodies.items() if i<10}
centuries = range(-2000,3000,100)


def date(jd, with_time=True):
    # Gregorian, March-based 400-year cycles, with astronomical year zero.
    minutes = round((jd+0.5)*1440)
    day, minute = divmod(minutes,1440)
    era, rem = divmod(day-1721120,146097)
    year = (rem-rem//1460+rem//36524-rem//146096)//365
    doy = rem-(365*year+year//4-year//100)
    month = (5*doy+2)//153
    dom = doy-(153*month+2)//5+1
    y = year+era*400+(month>=10)
    text = f"{'-' if y<0 else ''}{abs(y):04}-{(month+2)%12+1:02}-{dom:02}"
    return text+(f" {minute//60:02}:{minute%60:02}" if with_time else "")


assert date(2451545)=="2000-01-01 12:00" and date(1721059.5)=="0000-01-01 00:00"
assert date(2634166.5)=="2500-01-01 00:00" and date(2305447.75)=="1600-01-01 06:00"


def row(*cells):
    print("| "+" | ".join(map(str,cells))+" |")


def header(*cells):
    print()
    row(*cells)
    row(*(["---"]*len(cells)))


def collapse(title):
    print(f"\n<details>\n<summary>{title}</summary>")


def end():
    print("\n</details>")


def fmt(v):
    # Keep milliarcsecond-level numbers readable, including small mean biases.
    return f"{v:.5g}" if abs(v)>=10000 else f"{v:.4g}"


def cell(mean,rms,extreme,jd,clock=True):
    return f"{fmt(mean)} / {fmt(rms)} / {fmt(extreme)} @ {date(jd,clock)}"


def summary(a,k,clock=False):
    x = a[:,k]
    i = np.argmax(abs(x))
    return cell(x.mean(),np.sqrt(np.mean(x*x)),x[i],a[i,0],clock)


files = []


def read(name,epochs):
    files.append(name)
    x = np.loadtxt(raw/(name+'.res'),ndmin=2)
    assert np.isfinite(x).all() and np.array_equal(x[:,0],epochs), name
    assert x[:,2].max()<1 and np.max(np.abs(x[:,3:5]))<1, name
    info = (raw/(name+'.txt')).read_bytes().split(b'$$SOE')[0]
    assert all(t in info for t in (b'JDTT',b'GEOCENTRIC',b'DE441',b'AIRLESS',b'ICRF-a-app'))
    if x.shape[1]==16:
        assert b'JPL#171' in info
    return x


print("## Horizons checks\n")
print("Every cell reads **mean / RMS / worst @ TT date**. Q1 and Q45 are unsigned sky "
      "separations in mas. Δλ and Δβ are signed mas after rotating Q45. Δr is in metres. "
      "These rows use chain minus Horizons. ‘Disk’ counts hidden rays included in N.")
for period,start,stop,step,title in (
        ('modern',2415020.5,2488434.5,10,'1900 through 2100'),
        ('wide',979985.5,2828079.5,157,'Full local slice')):
    print(f"\n### {title}, every {step} days")
    epochs = np.arange(start,stop,step)
    header('Target','N','Disk','Q1 (mas)','Q45 (mas)','Δr (m)')
    tables = {}
    for i,name in bodies.items():
        x = tables[name] = read(period+str(i),epochs)
        row(name,len(x),int(sum(x[:,9])),summary(x,1),summary(x,2),summary(x,5))
    collapse("Apparent ecliptic components and the effect of keeping deflection inside the disk")
    header('Target','N','Δλ (mas)','Δβ (mas)','Q45 separation if bending kept everywhere (mas)')
    for name,x in tables.items():
        row(name,len(x),summary(x,3),summary(x,4),summary(x,6))
    end()

ch = np.vstack([read('first',[2305447.75]),read('chiron',np.arange(2305448.5,2634166.5,5)),
                read('last',[2634164.5,2634165.5,2634166.5])])
assert len(ch)==65748 and np.all(np.diff(ch[:,0])>0)
print("\n## Chiron by civil century\n")
print("Library minus Horizons. Angular cells are in **mas**, distance in **km**. "
      "The first table uses Q45 and Q20 directly. The second uses Q1 and Q20 with "
      "the library’s disk convention. The 2000B column also substitutes SOFA’s 2000B Δψ. "
      "The final column checks the Q1 reduction with "
      "the Horizons disk convention against Q45. The last bin includes the upper endpoint.")
bins = np.minimum(2400,np.array([int(date(j)[0:4])//100*100 for j in ch[:,0]]))
for control in (False,True):
    header('Start','N','Disk',*(['Δλ (mas)','Δβ (mas)','Δr (km)'] if not control else
                               ['Δλ, bending kept (mas)','Δβ, bending kept (mas)','Δλ, also 2000B (mas)','Q45 check (mas)']))
    for c in [*range(1600,2500,100),'All']:
        x = ch if c=='All' else ch[bins==c]
        row(c,len(x),int(sum(x[:,9])),*(summary(x,k,True) for k in ((13,14,15,2) if control else (10,11,12))))

data = np.loadtxt(raw/'quarters')
assert data.shape==(50*83,7) and np.isfinite(data).all()
assert np.isclose(data[data[:,1]==17,-1].min(),990545.53952215,rtol=0,atol=1e-7)
assert np.isclose(data[data[:,1]==18,-1].max(),2816795.05059667,rtol=0,atol=1e-7)
def group(c):
    if c=='All':
        return data
    if c=='Modern':
        return data[(data[:,0]==1900)|(data[:,0]==2000)]
    return data[data[:,0]==c]


def values(c,k):
    x = group(c)
    x = x[x[:,1]==k]
    assert len(x)==(50 if c=='All' else 2 if c=='Modern' else 1)
    assert np.all(x[:,2]==146100+(x[:,0]==2900))
    n,s,ss = x[:,2:5].sum(axis=0)
    w = x[np.argmax(abs(x[:,5]))]
    return int(n),s,ss,w[5],w[6]


def metrics(c,*fields):
    cells = []
    for k in fields:
        n,s,ss,w,jd = values(c,k)
        cells.append(cell(s/n,(ss/n)**0.5,w,jd))
    return [n,*cells]


print("\n## Library results for the full domain\n")
print("Angles are in **arcseconds** and distances in **km** from here on. Each cell gives "
      "**mean / RMS / signed worst @ TT date and time**. The Moon’s geometric row matches "
      "its position convention. The apparent row measures the gap to the direction of arrival. "
      "Planet rows keep bending behind the Sun. Solar β is internal.")
objects = {0:'Moon, geometric',5:'Moon, apparent',13:'Sun',**planets}
for c,title in [('All','All 50 Julian centuries'),('Modern','Julian centuries starting 1900 and 2000')]:
    print(f"\n### {title}")
    header('Body','N','λ (″)','β (″)','Distance (km)')
    for k,name in objects.items():
        row(name,*metrics(c,k,k+1,k+2))
    header('Moon','N','RA (″)','Dec (″)')
    for k,name in [(3,'Geometric'),(8,'Apparent'),(11,'True obliquity test, geometric')]:
        row(name,*metrics(c,k,k+1))
    header('Isolated angle','N','Δλ (″)')
    row('Geometric − apparent Moon',*metrics(c,10))
    row('2000B − 2006/2000A Δψ',*metrics(c,16))
    collapse("Planet control using SOFA’s classical P03 angles and 2000B")
    header('Body','N','λ (″)','β (″)')
    for k,name in planets.items():
        row(name,*metrics(c,k+3,k+4))
    end()

print("\n## Library results by Julian century\n")
print("The first column is the nominal start year in engine time. The 2900 bin includes the "
      "endpoint at +10 centuries. Times are TT rounded to the nearest minute. All cells retain "
      "the sign of the largest absolute residual.")
daily = np.loadtxt(raw/'daily')
fields = [*range(10),13,14,15]+[k+i for k in planets for i in range(3)]
def grid(x):
    a = x[np.isin(x[:,1],fields)]
    return a[np.lexsort((a[:,1],a[:,0]))]
fine,coarse = grid(data),grid(daily)
assert np.array_equal(fine[:,:2],coarse[:,:2]) and len(fine)==50*len(fields)
change = np.abs(np.sqrt((fine[:,4]/fine[:,2])/(coarse[:,4]/coarse[:,2]))-1)
assert np.max(change)<0.0014 and np.all(abs(fine[:,5])>=abs(coarse[:,5]))
print(f"\nAcross the {len(fine):,} primary component-by-century comparisons, the largest "
      f"relative change in RMS from daily to six-hour sampling was {100*np.max(change):.3f}%. "
      "This check excludes the alternate disk and frame controls.")
for k,name in objects.items():
    print(f"\n### {name}")
    header('Start','N','λ (″)','β (″)','Distance (km)')
    for c in centuries:
        row(c,*metrics(c,k,k+1,k+2))
    if k in (0,5):
        print(f"\n#### {name} equatorial coordinates")
        header('Start','N','RA (″)','Dec (″)')
        for c in centuries:
            row(c,*metrics(c,k+3,k+4))
    if k in planets:
        collapse(f"{name} against the default Horizons disk convention, including hidden positions")
        header('Start','Disk','N','λ (″)','β (″)')
        for c in [*centuries,'All']:
            row(c,int(values(c,k+7)[1]),*metrics(c,k+5,k+6))
        end()

print("\n## Horizons response manifest\n")
print("Original text responses. The linked queries reproduce the "
      "parameters. A later request may change the header time, hash or small-body solution.")
header('Cached file and query','UTC fetch date','Bytes','SHA-256')
for name in files:
    url,stamp = (raw/(name+'.url')).read_text().splitlines()
    data = (raw/(name+'.txt')).read_bytes()
    row(f"[{name}.txt]({url})",stamp[:10],len(data),chr(96)+hashlib.sha256(data).hexdigest()+chr(96))
