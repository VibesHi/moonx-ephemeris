# _analysis/17 probes: planet sign changes

Rigs behind [_analysis/17](../17-planet-ingress.md). Build from the repo root in bash; `$D` is the
DE441 range file of `tools/planets/README.md`, `$HZ` an empty directory for Horizons' tables.

| file | gives |
|---|---|
| `fetch_horizons_ingress.sh` | Horizons' hourly apparent longitudes (quantity 31), 1990–2050, nine bodies (unsandboxed) |
| `../../tests/gen_horizons_ingress.py` | the golden `tests/goldens/horizons_ingress.h` from them |
| `../../tools/planets/gen_ingresses.cpp` | every sign change in windows, packed or (`-DRAW_BACKEND`) exact DE441 |
| `ingress_sequence_check.py` | §4.1: each crossing leaves the sign the previous one entered; triples; closest pairs |
| `ingress_packed_vs_raw.py` | §4.2: packed against exact DE441, one to one, time and longitude |
| `ingress_vs_horizons.py` | §4.4: against Horizons, offset by era, residual after the frame model |
| `stations_near_boundaries.cpp` | §4.3: every station's distance to the nearest boundary |
| `rate_envelope.cpp` | §3: the largest longitude rate per body (the jump's bound) |
| `ingress_timing.cpp` | §4.6: cost per call |
| `outer_study.py`, `emit_with_plan.py` | §6: bytes at tighter tolerances; a data file with a different plan |

```bash
P=_analysis/17-probes
$P/fetch_horizons_ingress.sh $HZ && python3 -I tests/gen_horizons_ingress.py $HZ
bash -c ". tests/sources.sh; clang++ -std=c++17 -O2 -I. \$MDC_CORE_SRCS \$MDC_PLANETS_SRCS \
    tools/planets/gen_ingresses.cpp -o gi_packed; clang++ -std=c++17 -O2 -DRAW_BACKEND -I. \$MDC_CORE_SRCS \
    src/planets/apparent.cpp src/planets/stations.cpp tools/planets/ephemeris_raw.cpp \
    tools/planets/gen_ingresses.cpp -o gi_raw"
./gi_packed 989000.5 2818000.5 > packed.txt; ./gi_raw $D 989000.5 2818000.5 > raw.txt
python3 -I $P/ingress_packed_vs_raw.py packed.txt raw.txt
./gi_packed 2447892.5 2469807.5 > modern.txt && python3 -I $P/ingress_sequence_check.py modern.txt
python3 -I $P/ingress_vs_horizons.py modern.txt
# the C++ probes: clang++ -std=c++17 -O2 -I. $P/<probe>.cpp $MDC_CORE_SRCS $MDC_PLANETS_SRCS
# option B of section 6:
python3 -I $P/emit_with_plan.py $D cand/planet_data.cpp 5=0.2:2560:9 6=0.1:5120:9 7=0.1:5120:6 8=0.1:5120:6
```
