"""Run after setup.py, truth.py, rangefit.py, fit.py, extra.py in that order."""
from series import traditional,classic
from direct import spec,make
from build import bench,build
from events import events,astro
from measure import measure
from setup import D
import sys
groups=[
    classic,
    "H128 G128 E96 E128 S96 S112 S128 P128 P192 P256".split(),
    "D32 D64 D96 D128 D160 D192 D224 D256 D320 D400 D480 F192 F256".split(),
    "X320 X400 X480 X560 Y256 Y320 Y400 Y480 Y560 Y640 Y720".split(),
    "C192 C256 C320 C480 C640 C720".split(),
    "U96 U256 U320 U400 W320 W400 W480 W560 Z256 Z320 Z400 K320".split()]
names=sum(groups,[])
if __name__=="__main__":
    if len(sys.argv)==1:
        objs=astro()
        for name in names:
            build(name,traditional(name) if name in classic else make(**spec(name)))
            measure(name)
            events(name,objs)
    elif sys.argv[1]!="bench":raise ValueError("specify bench or no arguments")
    bench(names)
    for opt in ("O2","Os"):
        from subprocess import check_output
        print("closing baseline",opt,check_output([D/opt/"Now"]).decode())
