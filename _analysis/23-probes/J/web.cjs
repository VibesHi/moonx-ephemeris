// PN/web.cjs extended to include the event searches.
(async () => {
    let sink = 0;
    for (const dir of process.argv.slice(2)) {
        const m = await require(dir+'/tests/.build/wasm_split/core_alone.js')();
        const p = m._malloc(24);
        const row = [dir.split('/').pop()];
        const lon=27.559*Math.PI/180,lat=53.9006*Math.PI/180;
        for (const f of [t=>m._mdcSunEcliptic(t,p,p+8),t=>m._mdcMoonEcliptic(t,p,p+8,p+16),
                 t=>m._mdcNextPhaseAfter(t,p,p+8),t=>m._mdcSunRiseSet(t,lon,lat,p,p+8),
                 t=>m._mdcMoonRiseSet(t,lon,lat,p,p+8)]) {
            const call = (t) => {
                if (f(t)) throw Error('status');
                const v=m.getValue(p,'double');
                if(Number.isFinite(v))sink+=v;
            };
            const n=Number(process.env.N||20000);
            for(let j=0;j<2000;++j) call(820454464+j*13*86400);
            let best = Infinity;
            for(let i=0;i<7;++i) {
                const start = process.hrtime.bigint();
                for(let j=0;j<n;++j) call(820454464+j*27.321582*86400/1000);
                best = Math.min(best, Number(process.hrtime.bigint()-start)/n);
            }
            row.push(Math.round(best));
        }
        console.log(row.join(','));
        m._free(p);
    }
    console.error(sink);
})();
