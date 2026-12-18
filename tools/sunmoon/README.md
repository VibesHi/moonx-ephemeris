# tools/sunmoon — the Sun, Moon and Earth orientation includes

[generate.py](generate.py) rebuilds four files used by the core library. The generator fits the
apparent Sun directly and fits the residuals of the library's lunar series. Both use JPL DE441
at the geocentre, with the IAU 2006 frame and IAU 2006/2000A nutation from SOFA as the reference.
The SOFA routines and the VSOP87B Earth file are used only during generation and verification.
Neither is shipped with the library.

| Output relative to `src/` | Contents |
|---|---|
| `sun/solar_fit.inc` | 216 frequencies for longitude, latitude and retarded distance |
| `moon/lunar_fit.inc` | slow terms and 304 harmonics fitted to residuals in apparent lunar direction and geometric range at reception |
| `math/terms.inc` | 22 intermediate angle differences and 77 pairs indexing the position nutation arguments |
| `math/origins.inc` | GAST minus Earth rotation angle (ERA) in radians for the horizon calculation |

## Inputs

Use the following three downloads unchanged. The driver checks all three SHA-256 digests before
compiling or fitting. It reads the DE441 slice with [the planet tools' reader](../planets/de441.py)
and uses the library sources in the same checkout. None of the four output files is needed to start.

| Download | Bytes | SHA-256 |
|---|---:|---|
| [JPL DE441](https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/linux_m13000p17000.441), bytes 1019848688–1490189119 inclusive | 470,340,432 | `e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b` |
| [IAU SOFA ANSI C, 2023-10-11](https://www.iausofa.org/2023-10-11c), [long-name ZIP](https://www.iausofa.org/s/sofa_c-20231011.zip) | 3,686,708 | `375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538` |
| [CDS VI/81, VSOP87B.ear](https://vizier.cfa.harvard.edu/ftp/cats/6/81/VSOP87B.ear) | 343,406 | `30a05a74b8bf65aeffffea7d329934b648dfbe186a06f6cce12b0d9403f896bb` |

The DE441 slice contains data records 125225 through 182977. The full file starts with two header
records. Each record occupies 8,144 bytes and each data record covers 32 days.

## Regenerate and compare

Run in Bash from the repository root with Python 3.11 or later and `clang++` on PATH.
Install NumPy in the active Python environment. The `-I` option skips user site packages.
The reference environment for `cmp` uses Python 3.12.12, NumPy 2.4.2 (Accelerate) and Apple
clang 21.0.0 on arm64 macOS 27.2.

```bash
set -e
d=$(mktemp -d "${TMPDIR:-/tmp}/sunmoon.XXXXXX") || exit 1
curl -fL --range 1019848688-1490189119 --max-filesize 470340432 -o "$d/de441.bin" \
  https://ssd.jpl.nasa.gov/ftp/eph/planets/Linux/de441/linux_m13000p17000.441
curl -fL -o "$d/sofa.zip" https://www.iausofa.org/s/sofa_c-20231011.zip
curl -fL -o "$d/VSOP87B.ear" https://vizier.cfa.harvard.edu/ftp/cats/6/81/VSOP87B.ear

python3 -I -B tools/sunmoon/generate.py "$d/de441.bin" "$d/sofa.zip" "$d/VSOP87B.ear" "$d/out"
for f in sun/solar_fit.inc moon/lunar_fit.inc math/terms.inc math/origins.inc; do
    cmp "$d/out/$f" "src/$f"
done
```

Choose a new or empty output directory outside `src/`. The driver compiles the SOFA C sources
from the ZIP, runs SOFA's `t_sofa_c`, generates the files and compiles them for the spot check below.
A successful run leaves just the four includes under the output directory. The comparisons are
silent on success. To also replace the four files in `src/`, run with the explicit install flag
and a fresh output directory.

```bash
python3 -I -B tools/sunmoon/generate.py "$d/de441.bin" "$d/sofa.zip" "$d/VSOP87B.ear" "$d/install" --install
```

The driver limits BLAS to one thread. Other math libraries, BLAS implementations or compiler
versions can change the last digits of the least-squares solutions. Use the same toolchain for
a byte comparison and inspect the residuals before installing a different build.

## How the fits work

At each reception time in TT, SOFA's `iauDtdb` supplies the offset to TDB. Earth is the
Earth–Moon barycentre minus the Moon's mass fraction times the geocentric Moon vector. The
reference calculation iterates light time three times, applies aberration with `iauAb` and
rotates the direction with `iauEcm06`.
The direction fits stop at the mean equinox of date. The library adds nutation in longitude
once at reception. The reference omits gravitational ray bending and Shapiro delay.

- **Sun.** [solar.py](solar.py) takes 182,658 samples every ten days starting 0.371 day after
  midnight TT on −2000-01-01. It subtracts `4.895 + 6283.32 t` radians from longitude, with
  `t` in Julian millennia from J2000. It starts with seven preset frequencies, including zero,
  and adds well-separated frequencies from VSOP87B until it has 480 candidates. After the
  initial fit, it adds 240 frequencies from peaks in the Fourier spectrum of the longitude
  residual. It ranks frequencies by the weighted energy of their fitted Legendre amplitudes
  and refits the top 216, using retarded range for the final distance fit.
- **Moon.** [lunar.py](lunar.py) fits the residual from `CalcLunarSeries` with
  `LunarArgumentCorrection` at 1,826,250 daily epochs starting at TT day −1460999.5 from J2000.
  After fitting slow terms, it measures residual peaks in 50 one-century blocks, fits quadratic
  sine and cosine amplitudes and repeats on the residual. It keeps the first 304 harmonics.
- **Packing.** [emit.py](emit.py) keeps large solar terms and the slow lunar terms in double
  precision. The other terms use phases in turns and signed 16-bit amplitudes scaled by powers
  of two. Both fits are evaluated by the same C++ code used in the library.
- **Orientation.** The 77 rows in [nutation2000b.cpp](../../src/math/nutation2000b.cpp) supply
  the multipliers for `terms.inc`. The library uses IERS polynomial arguments and the IAU 2006
  adjustment for positions. The rotation fit uses SOFA's `iauPn06a` and `iauGst06` minus
  `iauEra00` on the solar grid, with nutation and the lunar node as inputs. UT1 cancels.

## Accuracy spot check

[check.cpp](check.cpp) evaluates the generated files at 1,001 equally spaced TT dates rounded
to whole days, from JD 990545 to 2816795 (about −2000 to +3000). These dates lie off both
training grids. The driver prints RMS and largest absolute differences from the
[DE441 and SOFA calculation](reference.cpp), including `iauPn06a` nutation. These are sample
errors against the model. They do not bound physical uncertainty over five millennia. The
library's accuracy figures are in [docs/accuracy.md](../../docs/accuracy.md#positions).

| Quantity | RMS | Largest absolute difference |
|---|---:|---:|
| Sun longitude | 0.012313″ | 0.044118″ |
| Sun latitude | 0.004132″ | 0.012750″ |
| Sun distance | 5.238 km | 22.439 km |
| Moon longitude | 0.137020″ | 0.555792″ |
| Moon latitude | 0.068087″ | 0.309176″ |
| Moon distance | 0.164129 km | 0.581097 km |
| Nutation in longitude | 0.000582″ | 0.001828″ |
| Nutation in obliquity | 0.000486″ | 0.001241″ |
| GAST minus ERA | 0.001452″ | 0.008818″ |

## [SOFA acknowledgement](https://www.iausofa.org/terms-and-conditions)

Software Routines from the IAU SOFA Collection were used. Copyright © International Astronomical
Union Standards of Fundamental Astronomy ([www.iausofa.org](https://www.iausofa.org/)).
