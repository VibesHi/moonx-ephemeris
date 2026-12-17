// Use the same public positions and input stride as bench.cpp with one
// longitude read per call. Check whether WASM changes the speed decision.
const dir = require('node:path').resolve(
    require('node:os').tmpdir(), 'p23', 'PN', process.argv[2] || 'results');
(async () => {
    let sink = 0;
    for (const id of ['stock','once','twice77',5,8,10,13,16,20,30,40,77]) {
        const m = await require(dir+'/'+id+'.js')();
        const p = m._malloc(24);
        const row = [id];
        for (const f of [m._mdcSunEcliptic,m._mdcMoonEcliptic]) {
            const call = (t) => {
                if (f(t,p,p+8,p+16)) throw Error('status');
                sink += m.getValue(p,'double');
            };
            for(let j=0;j<2000;++j) call(820454464+j*13*86400);
            let best = Infinity;
            for(let i=0;i<7;++i) {
                const start = process.hrtime.bigint();
                for(let j=0;j<20000;++j) call(820454464+j*27.321582*86400/1000);
                best = Math.min(best, Number(process.hrtime.bigint()-start)/20000);
            }
            row.push(Math.round(best));
        }
        console.log(row.join(','));
        m._free(p);
    }
    console.error(sink);
})();
