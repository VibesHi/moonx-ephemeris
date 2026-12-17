# K1 · Reproducing the Sun, Moon and Earth orientation includes

## What this means

A public checkout can now rebuild all four files from three public downloads. Two clean
rebuilds in a minimal tree with no `_analysis` and no generated includes matched the files
installed in `src/` byte for byte. **Only the four header comments changed in the library.**
The native test log is byte-identical with the baseline seed. Native and WASM core size
deltas are both **0 B**.

## Reproduction and safeguards

I ran [the original driver](../23-probes/J/train.sh) from the minimal tree with its inputs
set. It failed at the copy of `_analysis/23-probes/J/VSOP87B.subset`. It also required the
private fitting scripts. The new [driver](../../tools/sunmoon/generate.py) reads the full
public Earth file and recovers the same ordered set of 480 initial frequencies and polynomial
degrees. No subset, trained coefficients or saved normal equations are inputs. It builds and
validates SOFA from the pinned ZIP so the caller needs no prebuilt SOFA library or headers.

The [README](../../tools/sunmoon/README.md) lists the downloads, sizes, hashes, commands,
reference conventions and SOFA acknowledgement. [tests/README.md](../../tests/README.md)
points to it. I used the local copies of the three public files and checked their SHA-256
digests. The download commands themselves were not part of the run. The SOFA release page
identified the ZIP link, but the web reader could not open the binary.

Python 3.12.12, NumPy 2.4.2 with Accelerate, Apple clang 21.0.0, macOS 27.2 arm64.
The driver selects single-threaded BLAS before importing NumPy. Changing the BLAS reduction
order changed the last digits of the rotation coefficients in a separate check. Use this
toolchain for exact comparison. No fast-math options were used.

The minimal tree held the generator, `tools/planets/de441.py` and the required public
`src/{math,moon,sun}` sources and headers. I ran once with a new output path containing
spaces (18.59 s) and again from this tree with an empty output directory (27.54 s).
The installation run in the task copy took 19.37 s. All runs included SOFA compilation,
`t_sofa_c` validation, both fits, both orientation files and the compiled spot check.

```bash
# From the task copy, with Python 3.12.12 and NumPy 2.4.2 active
S="$TMPDIR/p23"  # any scratch directory holding the shared inputs
K="$S/K/K1"
out=$(mktemp -d "$K/replay.XXXXXX") || exit 1
python3 -I -B tools/sunmoon/generate.py "$S/../de441/de441_rec125225_182977.bin" \
  "$S/sofa_dl/sofa_c-20231011.zip" "$S/PS/VSOP87B.ear" "$out"
```

The driver rejects nonempty destinations, paths under `src/` (also through a symlink)
and wrong digests for each of the three inputs. All six negative checks failed as intended
without creating output. The abbreviated option `--i` was rejected too. Default runs left
the input tree unchanged. Only a separate `--install` request copies the four generated
files to the source tree. I also ran that flag in the minimal tree. All four files
appeared and matched, and every pre-existing source file retained its SHA-256 digest.
No characterization golden was regenerated.

## Proof of identical bodies

The starting merged library is in the index of the task copy. `git diff -U0 -- src` gives
one hunk per file, each `@@ -1 +1,4 @@`. All eight comparisons below succeeded, including
the final newline of each body.

```bash
set -eo pipefail
out="$K/clean"
for f in sun/solar_fit.inc moon/lunar_fit.inc math/terms.inc math/origins.inc; do
    cmp "$out/$f" "src/$f"
    git show ":src/$f" | tail -n +2 | cmp - <(tail -n +5 "src/$f")
done
```

| File | Body bytes | SHA-256 of either body |
|---|---:|---|
| `sun/solar_fit.inc` | 41,787 | `0a4f6c13fce6bd70b08f080efc85994577cfc0d3f4079d874407356873262a05` |
| `moon/lunar_fit.inc` | 32,244 | `e025469d3bfff609bcc576347c5b20a1e273a1b1cf74d43d23fb0d3815fa5455` |
| `math/terms.inc` | 1,187 | `34ebec60802558e64d361202101b24c02ee51b6b58880348db36f5342a98f250` |
| `math/origins.inc` | 1,182 | `5ad121aef3b4a63524a0fc15bd77fd59161aa55ce752944aed4ad9f89149c03b` |

## Independent reference check

I compiled [check.cpp](../../tools/sunmoon/check.cpp) against the installed library sources
before and after generation, and compared its results with [R's reference](../23-probes/R/refchain.cpp)
using the shared DE441 slice and SOFA 2023-10-11. For the Sun and Moon I used apparent
positions of bodies 10 and 301, with geometric Moon range. For nutation I used the reference
longitude and true obliquity minus `iauObl06`, and for rotation `iauGst06a` minus `iauEra00`.

Every row covers **N = 1,001** epochs at TT days `nearbyint(-1461000 + 1826.25 i)` from J2000,
`i = 0…1000`, approximately −2000 to +3000. The columns apply to **both before and after**.
All 9,009 signed residuals agreed byte for byte at 17 significant digits. The independent
reference includes solar light bending for the Moon and iterates light time to convergence.
The generator's own off-grid check uses the training convention described in the README,
so its last digits can differ. The maxima below are sample maxima.

| Quantity | RMS | Largest absolute difference |
|---|---:|---:|
| Sun longitude | 0.012313″ | 0.044118″ |
| Sun latitude | 0.004132″ | 0.012750″ |
| Sun distance | 5.238 km | 22.439 km |
| Moon longitude | 0.137020″ | 0.555889″ |
| Moon latitude | 0.068087″ | 0.309176″ |
| Moon distance | 0.164129 km | 0.581097 km |
| Nutation in longitude | 0.000582″ | 0.001828″ |
| Nutation in obliquity | 0.000486″ | 0.001241″ |
| GAST minus ERA | 0.001452″ | 0.008818″ |

## Gates and budget

- `bash tests/run_tests.sh` before and after gave 168 cases, 146 passed, 22 failed, exit 42.
  Both runs had 246,969 assertions, 219,373 passed and 27,596 failed. The same 11 characterization,
  10 K2 and one K4 cases failed. With `--rng-seed 2594322081` the complete new log matched the
  original 6,509,995 bytes by `cmp`, SHA-256
  `f26e1c69f8a5ee063a3e9f3a77eb0113570d9ce787b4c7e3a49019bb75d09893`.
- `bash tests/check_exports.sh` passed. Only public symbols were exported, with all 28 core
  functions, clean C11 headers and separate module links.
- `EM_CACHE="$K/em_cache" bash tests/check_wasm_split.sh` passed with a private cache.
  Core alone and core from all sources were byte-identical. Full WASM was 2,213,158 B.
  I also ran the CI WASM suite with Emscripten 6.0.3-git and Node 26.5.0. It returned 42 with
  the same 22 failing names, 146 passed, 246,957 assertions and 27,592 failed assertions.
- The CI Android NDK 28.0.13004108 gate compiled and linked the shipping sources with
  `-O2 -fno-exceptions` and `-shared` for `aarch64-linux-android21` and `x86_64-linux-android21`.
  The arm64 test executable linked with `-llog`. This was a link check only.
- With `MDC_CORE_SRCS` at `-std=c++17 -Os -ffunction-sections -fdata-sections -Wl,-dead_strip -shared`,
  `size -m` gave 39,568 B text + 28,720 B and 304 B constants = **68,592 B → 68,592 B (0 B)**.
  All three section dumps matched by `cmp`. Core WASM matched the baseline binary by `cmp`,
  **65,876 B → 65,876 B (0 B)**. No runtime call changed, so no per-call timings were needed.
- The generator's C++17 builds passed `-Wall -Wextra -Werror -pedantic-errors`.
  `git diff --check` passed.

## Open questions

None. The change is uncommitted in the private task copy. There were no Git writes or remote updates.
