# Probes behind `_analysis/16-astrology-extension.md`

Every number in note 16's Phase-0/1 record comes from one of these files, run on 2026-10-19
(Apple clang 17, arm64 M4 Max; emscripten 6.0.3; numpy). They are **measurement rigs, not
gates** — nothing here is built by `run_tests.sh`, and the shipped library is untouched. They are
committed because the last time figures were quoted from a scratch harness that was later
deleted, the numbers outlived their reproducibility (docs/performance.md, opening paragraph).

Most probes use the test-only copy of astronomy-engine v2.1.19 under
`tests/third_party/astronomy/` for comparison.

## Layout and commands

The scripts take one work directory `W` holding `W/probe` (binaries), `W/hz` and `W/hzvec`
(Horizons downloads, not committed — several MB, re-fetchable).

```bash
W=$TMPDIR/p16; mkdir -p $W/probe; cp _analysis/16-probes/* $W/probe/
AE=tests/third_party/astronomy
clang -std=c99 -O2 -c $AE/astronomy.c -o $W/probe/astro.o
clang++ -std=c++17 -O2 -I$AE $W/probe/planets_ae.cpp $W/probe/astro.o -o $W/probe/planets_ae
bash -c ". tests/sources.sh; for p in frame_probe charts_probe; do clang++ -std=c++17 -O2 -I. -I$AE \
    $W/probe/\$p.cpp \$MDC_SRCS $W/probe/astro.o -o $W/probe/\$p; done"
for p in bench_ae bench_ecl; do clang++ -std=c++17 -O2 -I$AE $W/probe/$p.cpp $W/probe/astro.o -o $W/probe/$p; done

# Horizons: ssd.jpl.nasa.gov is TLS-intercepted inside the agent sandbox — run unsandboxed.
$W/probe/fetch_planets.sh $W/hz        # 8 barycentres: narrow q31 daily 2020-2030, wide q1 every 100 d
$W/probe/fetch_vectors.sh $W/hzvec     # heliocentric ecliptic-J2000 vectors, 10 d, Jupiter..Pluto
$W/probe/fetch_bvectors.sh $W/hzvec    # barycentric vectors, 10 d, Uranus..Pluto

python3 $W/probe/compare_planets.py $W     # §1.1  AE planets vs DE441
python3 $W/probe/stations.py $W            # §1.2  station instants, AE vs DE441
$W/probe/frame_probe                       # §0.4  frame check
$W/probe/charts_probe                      # §0.5  Sun and Moon longitudes, ascendant and midheaven
$W/probe/bench_ae; $W/probe/bench_ecl      # §1.3  cost proxies
python3 $W/probe/cheb_spike.py  $W         # §1.5  heliocentric Chebyshev fit sizes
python3 $W/probe/cheb_spike2.py $W bvec 7,8,9   # §1.5  barycentric
```

For the §1.4 size benchmark, compile C and C++ with `-Oz` and disable C++ exceptions and RTTI.
Keep the Emscripten module and environment settings fixed. Vary `PX_LEVEL` and the corresponding
exports from `size_proxy.cpp`.

```bash
emcc -std=c99 -Oz -c $AE/astronomy.c -o astro_oz.o
for L in 0 1 2; do em++ -std=c++17 -Oz -fno-exceptions -fno-rtti -DPX_LEVEL=$L -I$AE \
  _analysis/16-probes/size_proxy.cpp astro_oz.o -o px$L.js -s MODULARIZE=1 -s WASM=1 \
  -s EXPORT_NAME=Px -s 'ENVIRONMENT=web,node' -s "EXPORTED_FUNCTIONS=[...]"; done   # list per level in the file
```

For comparison, the baseline build of `$MDC_SRCS` with the same compiler flags and the core
exports produced a WASM module of 39 620 bytes.

## Known limits of these rigs (also in note 16 §8)

- `stations.py` samples both ephemerides daily and refines each station with the same degree-4
  fit, so the *difference* isolates the ephemeris; the absolute instants carry the method's own
  error on both sides.
- The Chebyshev spike measures the fit of DE441 **vectors**, converted to an angle by dividing by
  a conservative minimum geocentric distance. It does not include the geocentric conversion,
  light-time or aberration of a real implementation.
- The size proxy compiles astronomy-engine's code, not ours; it over-counts what a transcription
  would add wherever the engine duplicates machinery this library already has.
