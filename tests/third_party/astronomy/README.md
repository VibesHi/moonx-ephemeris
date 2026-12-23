# Astronomy Engine compatibility fixture

[tests/oracle_tests.cpp](../../oracle_tests.cpp) uses Astronomy Engine to check the library's
lunar series, time conversions and coordinate rotations. Only test binaries link this fixture.
Run the compatibility tests from the repository root with `bash tests/run_tests.sh "[oracle]"`.

## What the tests compare

The first test takes 30 000 samples across years −2000…+3000 and another 30 000 in 1900…2100.

- **Moon.** The test sets the library's lunar argument offsets to zero. It compares ecliptic
  longitude, latitude and distance at the same Terrestrial Time (TT) and nutation.
- **Time.** The test compares the TT that each implementation derives from Universal Time (UT)
  at reception.
- **Sun.** At the engine's reception TT, the test applies nutation to the library's fitted solar
  longitude. It checks the resulting longitude, the unchanged latitude and the distance against
  the library's apparent Sun on the true ecliptic of date.

Every build checks angles to 10⁻⁶ arcseconds, distances to 1 metre and reception TT to 1 second.
The native `tests/run_tests.sh` build defines `MDC_ORACLE_STRICT`. In the first test it also
requires exact agreement for the Moon's angles and distance, the Sun's angles and reception TT.
Only the strict build repeats the TT check after shifting UT back by the time light takes to
travel one astronomical unit. That comparison also requires exact agreement.

The second test checks time and unit conversions in `MoonPos` and `SunPos` over 20 000 samples
in 1900…2100. It uses the library's fits at the engine's TT and applies the angle and distance
tolerances in every build. These comparisons cannot establish the
[accuracy of the fits](../../../docs/accuracy.md).

## Build integration

The test builds compile `astronomy.c` as C99. The `extern "C"` guard in `astronomy.h` lets C++
tests include it directly.

- [tests/run_tests.sh](../../run_tests.sh) and [tests/coverage.sh](../../coverage.sh) share
  `tests/.build/astronomy.o`, built with `clang -std=c99 -O2 -g -w`. Coverage excludes the fixture.
- [CI](../../../.github/workflows/tests.yml) builds separate objects for the ASan/UBSan,
  WebAssembly and Android tests. The Android job links the test binary without running it.
- [CMake](../../../CMakeLists.txt) builds the libraries from C++ sources under `src/`.
  [tests/check_exports.sh](../../check_exports.sh) fails if the shared library's symbol table
  contains any `Astronomy_*` symbols, including hidden ones.
- [tests/run_tsan.sh](../../run_tsan.sh) builds the thread safety check without the fixture.
  [tests/run_tidy.sh](../../run_tidy.sh) excludes headers under `tests/third_party/`.

## Provenance

- [Astronomy Engine for C/C++](https://github.com/cosinekitty/astronomy) by Don Cross, tag
  `v2.1.19`. The header `astronomy.h` is unmodified. The implementation `astronomy.c` carries
  [one local patch](patches/0001-remove-nonatomic-global-counter.patch).
- The patch removes `++_CalcMoonCount;` from `CalcMoon`. Concurrent calls would otherwise write
  to the same non-atomic counter, causing a data race. No calculation reads the counter.
- SHA-256 checksums (`shasum -a 256`)

  ```
  388920479d819713963ffd0f8ab0677944f66c6c94239ceddddd3b0d5d064432  astronomy.c  upstream
  9c5eb4e7ec7c7708f42e59fe5ddfc7e6d1c3aae1e0ae8751aa3db59c1d7b9db6  astronomy.c  patched
  83a31011957c2b87e22f0828820f370f1a495aa4d51357bb57d714cde839dc00  astronomy.h  unchanged
  ```

- Both files include the following MIT notice. See also the [project credits](../../../THIRD_PARTY_NOTICES.md).

  ```
  Astronomy Engine for C/C++.
  https://github.com/cosinekitty/astronomy

  MIT License

  Copyright (c) 2019-2023 Don Cross <cosinekitty@gmail.com>

  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files (the "Software"), to deal
  in the Software without restriction, including without limitation the rights
  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
  copies of the Software, and to permit persons to whom the Software is
  furnished to do so, subject to the following conditions:

  The above copyright notice and this permission notice shall be included in all
  copies or substantial portions of the Software.

  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
  SOFTWARE.
  ```

## Updating the fixture

Updating the fixture changes the reference for the tests. The library's calculations stay the
same. Limit local changes to patches required by a project contract. Record each patch under
`patches/`, describe it here and update the patched checksum.

1. Take both files from the same upstream release tag. Record the tag and both upstream checksums
   here. Update the quoted notice if it differs from the one in the files.
2. From this directory, reapply the counter patch with
   `patch astronomy.c < patches/0001-remove-nonatomic-global-counter.patch`.
   Record the SHA-256 checksum of the patched `astronomy.c`.
3. From the repository root, run `tests/run_tests.sh` and the other checks in the
   [contribution guide](../../../CONTRIBUTING.md#change-checklist).

If a comparison fails, isolate the differing fields and sample times. Check the time conversion
and coordinate rotations at those times. Compare compiler settings and check whether the compiler
fuses multiply-add operations. Review the source changes between tags.
