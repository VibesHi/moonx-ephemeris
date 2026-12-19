"""Usage: python3 -I asteroid_route.py CACHE_DIR
Compare JPL SB441 type 2 Sun-centred SPK records to geometric Horizons ICRF vectors."""
import sys
import hashlib
from pathlib import Path
import subprocess
import time
from urllib.parse import urlencode
import numpy as np

def get(path, url, *args):
    if not path.exists():
        time.sleep(1)
        raw = subprocess.check_output(["curl", "-fsS", "--max-time", "180", *args, url])
        if "horizons.api" in url and b"$$EOE" not in raw:
            raise ValueError(raw[:600])
        path.write_bytes(raw)
    print(path.name, hashlib.sha256(path.read_bytes()).hexdigest(), flush=True)


def check(cache):
    cache.mkdir(parents=True, exist_ok=True)
    for num, addr in enumerate((7645161, 58091845, 53047205, 78270689), 1):
        block = cache/f"kernel{num}.bin"
        low = 8*(addr-1)
        get(block,"https://ssd.jpl.nasa.gov/ftp/eph/small_bodies/asteroids_de441/sb441-n16.bsp",
            "--range", f"{low}-{low+10400031}")
        data = np.fromfile(block, dtype="<f8")
        print(data.size, data[-4:])
        init, length, size, n = data[-4:]
        assert data.size==1300004 and size*n==1300000
        args=dict(format="text",COMMAND=f"'{num};'",CENTER="'500@10'",EPHEM_TYPE="VECTORS",
                  REF_PLANE="FRAME",REF_SYSTEM="ICRF",OUT_UNITS="AU-D",VEC_TABLE="1",VEC_CORR="NONE",
                  TIME_TYPE="TDB",CSV_FORMAT="YES",CAL_FORMAT="JD",START_TIME="'JD 2305447.5'",
                  STOP_TIME="'JD 2634166.5'",STEP_SIZE="'900'")
        path=cache/f"probe{num}.txt"
        get(path,"https://ssd.jpl.nasa.gov/api/horizons.api?"+urlencode(args))
        x = np.array([[float(z) for z in [s[0]]+s[2:5]] for s in
                      (l.split(",") for l in path.read_text().split("$$SOE")[1].split("$$EOE")[0].strip().splitlines())])
        t=(x[:,0]-2451545)*86400
        records=data[:-4].reshape(-1,int(size))[np.floor((t-init)/length).astype(int)]
        a=(t-records[:,0])/records[:,1]
        assert max(abs(a))<=1
        pos=np.polynomial.chebyshev.chebval(a,records[:,2:].reshape(len(t),3,-1).T,tensor=False).T
        delta=np.linalg.norm(pos/149597870.7-x[:,1:],axis=1)
        print(num,len(t),x[0,0],x[-1,0],np.sqrt(np.mean(delta**2)),delta.max(),flush=True)
if __name__=="__main__":
    check(Path(sys.argv[1]))
