# Constellation boundaries

`gen_constellations.py` writes [`src/astro/constellation_data.cpp`](../../src/astro/constellation_data.cpp):
the IAU constellation boundaries (Delporte 1930, equinox B1875.0) as the 357 search bands of Roman's
table, with every value restored to Delporte's whole second of time or arcminute. Design and
measurements: [_analysis/22](../../_analysis/22-constellations.md).

## Inputs

From CDS, read on 2026-12-16 through its Harvard mirror (the main site, `cdsarc.cds.unistra.fr`, was
unavailable that day). The generator refuses any file whose SHA-256 differs.

| file | catalogue | URL | bytes | SHA-256 |
|---|---|---|---|---|
| `data.dat` | VI/42, Roman (1987) | `https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/42/data.dat` | 10 710 | `daf9e2b39ec57446d862a445276ae2ea50490ee455540972906098f5f9187957` |
| `bound_18.dat` | VI/49, Davenhall & Leggett (1989) | `https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/49/bound_18.dat` | 40 690 | `3f563d0e3002a410afbc551791db6297cbfc3d291a20deb18f1fd7b4df60d7b8` |

Read but not used by the generator: VI/42 `ReadMe` (3 902 B, the eight worked examples, now in
`tests/astro_constellations_tests.cpp`) and `program.c` (5 455 B, the reference search and its
precession); VI/49 `ReadMe` (5 912 B) and `bound_20.dat.gz` (121 254 B, SHA-256
`879cd6e7a1c908f1e19a5f5fe8cc75fb1d1077564e3890f9152a3680affe9aac`; the year-2000 boundaries behind the
J2000 test values, probes in `_analysis/22-probes/`).

## Regenerate

Put the downloads in an empty directory of their own, then from the repository root:

```bash
python3 -I -B tools/constellations/gen_constellations.py DIR/data.dat DIR/bound_18.dat src/astro/constellation_data.cpp
```

It checks, and stops on any failure:
- each of Roman's values lies within 0.2 s of time or 0.01′ of a whole unit;
- each restored value is one of Davenhall and Leggett's 1875 vertices;
- along every one of their 1 563 boundary segments, Roman's search gives the constellation on
  exactly one side, 0.01″ off the line.

The output must be byte-identical to the committed file. Then run `tests/run_tests.sh`.
