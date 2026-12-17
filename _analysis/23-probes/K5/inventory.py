"""Run in the uncommitted review checkout. Compare index to working tree.
The index includes both protected drafts. Group wrapped prose into claims, but
retain every table row and every header comment separately. Keep the original
source lines and the actual affected paths so the mapping is auditable.
"""
import csv, re, subprocess, sys
from pathlib import Path
out=Path(sys.argv[1])
files=['README.md',*map(str,sorted(Path('docs').glob('*.md'))),
       'src/mdc.h','src/mdc_astro.h','src/mdc_planets.h']
def git(*args):
    return subprocess.check_output(['git',*args],text=True)
history=git('log','-p','--format=%h %s','--',*files)
(out/'history.patch').write_text(history)
changed=git('diff','--name-only','4730a62^','4730a62','--','src').splitlines()
def blocks(f,lines):
    i=0
    while i<len(lines):
        s=lines[i].strip()
        if f.endswith('.h'):
            if not s.startswith('/*') or 'NOLINT' in s:
                i+=1
                continue
            j=i+1
            while '*/' not in lines[j-1]:j+=1
        elif not s or s.startswith('|---'):
            i+=1
            continue
        else:
            j=i+1
            if s.startswith('```'):
                while j<len(lines) and not lines[j].startswith('```'):j+=1
                j+=1
            elif not s.startswith(('#','|')):
                while j<len(lines) and lines[j].strip() and not re.match(r'^([#|]|- |\d+\. |```)',lines[j]):
                    j+=1
        yield i,j,'\n'.join(lines[i:j])
        i=j
# Assign evidence to each claim family. "Changed" refers to the producing path,
# not the truth of every statement (e.g. the units of a refitted coordinate).
rules=[
 ('size|performance|speed|timing|[µμ]s| ns|bytes|wasm|[Bb]ench','performance','build.sh / O2.txt Os.txt *.size split.log','src/'),
 ('eclips|shadow cone|penumbr|greatest|hybrid','accuracy','K4 / after.api published2.txt','src/astro/eclipses'),
 ('station|retrograd|planet|chiron|mercury|venus|pluto|jupiter|uranus|saturn|neptune|barycent','accuracy','R W5 K2 / positions cycles rates ingress chiron','src/planets/'),
 ('constell|13.sign|B1875|Ophiuchus','moon-days-and-zodiac','W5 A / frame.txt events.md','src/math/frames'),
 ('lunar.day|moon day|day number','moon-days-and-zodiac','K3 / local.txt meridian.txt','src/core'),
 ('rise|set time|sunset|limb|horizon|parallax|azimuth|refraction|polar','rise-set','K3 W1 W2 / local.txt r.stats h.stats','src/core'),
 ('house|cusp|ascen[dt]ant|placidus|ayanam|node|aspect|Lahiri|chart','api','E W4 W5 / checks frame nodes sofa.dat','src/astro/mdc_astro'),
 ('phase|lunation|octant|quarter|illumina|earthshine|elongation|new moon','phases-and-new-moon','A B D W2 / events.md n.stats i.stats summary.txt','src/core'),
 ('ingress|zodiac|sign change|crossing','moon-days-and-zodiac','A W4 / events.md sidereal.txt','src/astro/crossings'),
 ('nutation|2000B|obliquity|precession|equatorial|ecliptic of date|sidereal time','time-and-coordinates','J W4 / frame.txt sofa.dat','src/math/'),
 ('ΔT|delta.t|UT1|UTC|domain|epoch|unix|GMST|LMST','time-and-coordinates','B W4 / published2.txt and math/deltat.cpp math/transform.cpp',''),
 ('sun|solar|VSOP|season|Earth','sun-position','PS J K1 / positions.txt seasons.dat','src/sun/'),
 ('moon|lunar|Brown|ILE','moon-position','PM J K1 / positions.txt','src/moon/'),
 (r'C\+\+|thread|status|argument|compile|module|memory|CMake|export|link|header','architecture','sources.sh check_exports.sh CMakeLists.txt','')]
with (out/'claims.tsv').open('w',newline='') as stream:
    writer=csv.writer(stream,delimiter='\t')
    writer.writerow(['source','lines','source revisions','old text','producing paths changed in 4730a62',
                     'disposition','evidence','new text locations'])
    for f in files:
        original=git('show',':'+f).splitlines()
        blame=subprocess.check_output(
            ['git','blame','--line-porcelain','--contents','-','--',f],text=True,input='\n'.join(original)+'\n')
        revisions=[m[:7] if not m.startswith('0000000') else 'draft' for m in re.findall(
            r'^([0-9a-f]{40}) \d+ \d+',blame,re.M)]
        assert len(revisions)==len(original)
        current=Path(f).read_text()
        for i,j,old in blocks(f,original):
            origins=sorted(set(revisions[i:j]))
            # Retain row context for naked figures under a heading or body label.
            if old.startswith('#'):heading=old
            context=f+' '+old
            if f.startswith('docs/'):context+=' '+heading
            matches=[(page,why,path) for regex,page,why,path in rules if re.search(regex,context,re.I)]
            if not matches:matches=[('README','file contents / git history','')]
            paths=sorted({p for _,_,prefix in matches if prefix for p in changed if p.startswith(prefix) and not p.endswith('.inc')})
            if origins==['4730a62']:paths=[]
            disposition=('reviewer draft' if f in ('docs/sources.md','docs/conventions.md') else
                         'unchanged' if old in current else 'see replacement' if matches[0][0]!='README' else 'navigation or historical detail retired')
            targets={f,'docs/accuracy.md'}|{'docs/'+page+'.md' for page,_,_ in matches}
            if '4730a62' in origins:targets.add('docs/api.md')
            writer.writerow([f,f'{i+1}-{j}',','.join(origins),old,', '.join(paths) or 'no identified change',
                             disposition,' | '.join(why for _,why,_ in matches),' '.join(sorted(targets))])
for f in files:
    print(f,len(list(blocks(f,git('show',':'+f).splitlines()))))
