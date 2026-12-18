# Constellation boundaries

`gen_constellations.py` writes the IAU constellation boundaries (Delporte 1930, equinox B1875.0)
to [`src/astro/constellation_data.cpp`](../../src/astro/constellation_data.cpp). It restores the
coordinates in Roman's 357 search bands to whole seconds of time for right ascension and whole
arcminutes for declination. See the
[constellation references](../../docs/references.md#charts-constellations-and-counting-conventions).

## Inputs

Download both files from the Harvard mirror of CDS. The generator rejects either file if its
SHA-256 differs from the value below.

| file | catalogue | URL | bytes | SHA-256 |
|---|---|---|---|---|
| `data.dat` | VI/42, Roman (1987) | `https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/42/data.dat` | 10 710 | `daf9e2b39ec57446d862a445276ae2ea50490ee455540972906098f5f9187957` |
| `bound_18.dat` | VI/49, Davenhall & Leggett (1989) | `https://vizier.cfa.harvard.edu/VizieR/ftp/cats/VI/49/bound_18.dat` | 40 690 | `3f563d0e3002a410afbc551791db6297cbfc3d291a20deb18f1fd7b4df60d7b8` |

The tests use two more files from the same catalogues, which the generator does not read: the
eight worked examples in VI/42 `ReadMe` (3 902 bytes), and the J2000 boundaries in VI/49
`bound_20.dat.gz` (121 254 bytes, SHA-256
`879cd6e7a1c908f1e19a5f5fe8cc75fb1d1077564e3890f9152a3680affe9aac`).

## Regenerate

Use Python 3; no third-party packages are required. From the repository root, run this command
with `DIR` replaced by the download directory.

```bash
python3 -I -B tools/constellations/gen_constellations.py DIR/data.dat DIR/bound_18.dat src/astro/constellation_data.cpp
python3 -I tests/fingerprints.py record constellation_data
```

The second command records the generator's sources in `tests/fingerprints.py`, whose check fails
the test run when the generator changes and the file is not regenerated.

The generator stops if any check fails.

- Roman's right ascensions must lie within 0.2 s of a whole second of time and declinations
  within 0.01′ of a whole arcminute.
- The generator checks restored right ascensions and declinations separately against the B1875
  vertices in VI/49. Each coordinate must match, but the matches may come from different vertices.
- At the midpoint of each of the 1 563 retained VI/49 boundary segments, the generator samples
  two points, 0.01″ on either side. Roman's search must return the polygon's constellation at
  exactly one point.

The output must be byte-identical to the committed file. Then run `tests/run_tests.sh` (see the
[test guide](../../tests/README.md)); the
[constellation tests](../../tests/astro_constellations_tests.cpp) check the lookup against the
VI/42 worked examples and the VI/49 J2000 boundaries listed under [Inputs](#inputs).
