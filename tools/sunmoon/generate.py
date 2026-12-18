#!/usr/bin/env python3
"""Rebuild and check the Sun, Moon and Earth orientation includes."""
import argparse
import ctypes as ct
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import sys
import zipfile

# Set the reduction order before loading NumPy.
for variable in ("VECLIB_MAXIMUM_THREADS", "OPENBLAS_NUM_THREADS", "MKL_NUM_THREADS", "OMP_NUM_THREADS"):
    os.environ[variable] = "1"

HERE = Path(__file__).resolve().parent
SRC = HERE.parents[1] / "src"
sys.dont_write_bytecode = True
sys.path[:0] = [str(HERE), str(HERE.parent / "planets")]

import numpy as np
import de441
import emit
import lunar
import solar

DE441 = "e2db998d8ae82ecc6e635011e77380a5e012aa2f1a8d35e4a5a0d7b671316f5b"
SOFA = "375729d8c0a254fd27c55484de5c8b83cccef351e1ef19d9cf7f26f5485e5538"
VSOP = "30a05a74b8bf65aeffffea7d329934b648dfbe186a06f6cce12b0d9403f896bb"
FILES = {
    "sun/solar_fit.inc": "Apparent Sun, 216 frequencies, with retarded range.",
    "moon/lunar_fit.inc": "Apparent Moon, slow terms and 304 periodic terms fitted to DE441 over the lunar series, with reception range.",
    "math/terms.inc": "Angle differences for the 77 position nutation terms in nutation2000b.cpp.",
    "math/origins.inc": "GAST minus ERA in radians, fitted to IAU SOFA.",
}
ARRAY = np.ctypeslib.ndpointer(np.float64, flags="C_CONTIGUOUS")
# The README's spot-check table: label, decimals and unit of each printed column.
SPOT_CHECK = [("Sun longitude", 6, "″"), ("Sun latitude", 6, "″"), ("Sun distance", 3, " km"),
              ("Moon longitude", 6, "″"), ("Moon latitude", 6, "″"), ("Moon distance", 6, " km"),
              ("Nutation in longitude", 6, "″"), ("Nutation in obliquity", 6, "″"), ("GAST minus ERA", 6, "″")]
ROOT = HERE.parents[1]


def write(out, name, body):
    header = (f"    // {FILES[name]}\n"
              "    // tools/sunmoon/generate.py — generated, do not edit.\n"
              f"    // The generator uses the DE441 slice (SHA-256 {DE441}),\n"
              "    // IAU SOFA 2023-10-11 and VSOP87B Earth rows (solar frequency seeds only).\n")
    (out / name).write_text(header + body, encoding="utf-8")


def verify(path, expected):
    with path.open("rb") as stream:
        actual = hashlib.file_digest(stream, "sha256").hexdigest()
    if actual != expected:
        raise SystemExit(f"{path}: SHA-256 {actual}, expected {expected}")


def build_sofa(work, sources):
    """Compile the pinned C sources unchanged and run the supplied validation."""
    subprocess.run(["clang++", "-x", "c", "-std=c99", "-O2", "-fPIC", "-I.", "-c",
                    *(p.name for p in sources)], cwd=work, check=True)
    objects = [p.with_suffix(".o").name for p in sources if p.name != "t_sofa_c.c"]
    subprocess.run(["clang++", "t_sofa_c.o", *objects, "-lm", "-o", "validate"], cwd=work, check=True)
    subprocess.run([work / "validate"], cwd=work, check=True)
    return objects


def build(work, out, name, *extra):
    # Compile local copies of the three include sites. This keeps the compiler's
    # quoted-include search independent of any files already installed in src/.
    output = work / (name + ".so")
    flags = ["-std=c++17", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic-errors",
             "-shared", "-fPIC", "-pthread", "-I.", "-I", SRC]
    for folder in ("moon", "math", "sun"):
        flags.extend(["-I", out / folder, "-I", SRC / folder])
    subprocess.run(["clang++", *flags, HERE / (name + ".cpp"), "lunar_series.cpp",
                    "nutation2000b.cpp", SRC / "math/frames.cpp", SRC / "math/nutation.cpp",
                    SRC / "math/utils.cpp", *extra, "-o", output], cwd=work, check=True)
    return ct.CDLL(str(output))


def reference(work, out, archive):
    extracted = []
    with zipfile.ZipFile(archive) as bundle:
        for name in bundle.namelist():
            if name.startswith("sofa/20231011/c/src/") and name.endswith((".c", ".h")):
                path = work / Path(name).name
                path.write_bytes(bundle.read(name))
                extracted.append(path)
    objects = build_sofa(work, sorted(p for p in extracted if p.suffix == ".c"))
    # Training calls only CalcLunarSeries and LunarArgumentFit. Satisfy
    # the include in the unused MoonBeforeNutation until its fit is available.
    placeholder = work / "lunar_fit.inc"
    placeholder.write_text("    (void)u;\n")
    lib = build(work, out, "reference", *objects)
    placeholder.unlink()
    for path in extracted:
        path.unlink()
    for name in [*objects, "t_sofa_c.o", "validate"]:
        (work / name).unlink()
    lib.epochs.argtypes = lib.rotation.argtypes = [ct.c_int, ARRAY, ARRAY]
    lib.solar.argtypes = [ct.c_int, ARRAY, ARRAY, ARRAY, ARRAY, ARRAY]
    lib.lunar.argtypes = [ct.c_int, ARRAY, ARRAY, ARRAY, ct.c_bool]
    lib.project.argtypes = [ARRAY, ct.c_int, ARRAY, ARRAY, ct.c_bool]
    lib.epochs.restype = lib.rotation.restype = lib.solar.restype = None
    lib.lunar.restype = lib.project.restype = None
    return lib


def check(work, out, lib, ephemeris):
    evaluator = build(work, out, "check", "solar_series.cpp", SRC / "math/deltat.cpp")
    evaluator.evaluate.argtypes = [ct.c_int, ARRAY, ARRAY]
    evaluator.evaluate.restype = None
    tt = np.rint(np.linspace(-1461000, 365250, 1001))
    n = len(tt)
    actual = np.empty((n, 9))
    evaluator.evaluate(n, tt, actual)
    lon, lat, _, distance = solar.targets(lib, ephemeris, tt)
    moon = np.empty((n, 3))
    lib.lunar(n, tt, ephemeris.rec, moon, False)
    rotation = np.empty((n, 4))
    lib.rotation(n, tt, rotation)
    _, dp, de, angle = rotation.T * solar.ARCSEC
    expected = np.column_stack((lon * solar.ARCSEC + dp, lat * solar.ARCSEC, distance * de441.AU_KM,
                                moon[:, 0] + dp, moon[:, 1:], dp, de, angle))
    error = actual - expected
    error[:, [0, 3]] = (error[:, [0, 3]] + 648000) % 1296000 - 648000
    if not np.isfinite(error).all():
        raise ValueError("nonfinite reference or fit")
    print(f"{n} TT epochs against DE441 and SOFA, as in the README's spot-check table:")
    rows = []
    for (label, decimals, unit), column in zip(SPOT_CHECK, error.T):
        rms, worst = np.sqrt(np.mean(column**2)), np.max(abs(column))
        rows.append(f"| {label} | {rms:.{decimals}f}{unit} | {worst:.{decimals}f}{unit} |")
        print(rows[-1])
    return rows


def main():
    parser = argparse.ArgumentParser(description=__doc__, allow_abbrev=False)
    parser.add_argument("de441_slice", type=Path)
    parser.add_argument("sofa_zip", type=Path)
    parser.add_argument("vsop87b_earth", type=Path)
    parser.add_argument("out_dir", type=Path, help="new or empty directory outside src/")
    parser.add_argument("--install", action="store_true", help="also copy the four checked includes to src/")
    args = parser.parse_args()
    out = args.out_dir.resolve()
    if any(p.exists() and p.samefile(SRC) for p in (out, *out.parents)):
        parser.error("choose an output directory outside src/ and use --install to update src/")
    if out.exists() and (not out.is_dir() or any(out.iterdir())):
        parser.error("the output directory must be new or empty")
    verify(args.de441_slice, DE441)
    verify(args.sofa_zip, SOFA)
    verify(args.vsop87b_earth, VSOP)
    work = out / ".build"
    work.mkdir(parents=True)
    sources = {"moon": "lunar_series.cpp", "sun": "solar_series.cpp", "math": "nutation2000b.cpp"}
    for folder, source in sources.items():
        (out / folder).mkdir()
        shutil.copyfile(SRC / folder / source, work / source)
    write(out, "math/terms.inc", emit.differences(work / "nutation2000b.cpp"))
    print("Building and validating IAU SOFA", flush=True)
    lib = reference(work, out, args.sofa_zip)
    ephemeris = de441.De441(args.de441_slice)
    tt = np.arange(-1460970.5 + .371, 365607.5, 10.)
    print("Fitting GAST minus ERA", flush=True)
    rotation = np.empty((len(tt), 4))
    lib.rotation(len(tt), tt, rotation)
    write(out, "math/origins.inc", emit.origins(rotation))
    print("Fitting the Sun", flush=True)
    write(out, "sun/solar_fit.inc", emit.solar(solar.fit(lib, ephemeris, tt, args.vsop87b_earth)))
    print("Fitting the Moon", flush=True)
    write(out, "moon/lunar_fit.inc", emit.lunar(*lunar.fit(lib, ephemeris)))
    rows = check(work, out, lib, ephemeris)
    for name in [*sources.values(), "reference.so", "check.so"]:
        (work / name).unlink()
    work.rmdir()
    if args.install:
        for name in FILES:
            shutil.copyfile(out / name, SRC / name)
    # Record the sources behind the four includes and the README table, once both match the checkout.
    readme = set((HERE / "README.md").read_text(encoding="utf-8").splitlines())
    missing = [row for row in rows if row not in readme]
    if missing:
        print("fingerprint not recorded: update the README's spot-check table with the rows above.")
        return
    # Not recorded, with the reason printed, when an include differs from src/ (no --install).
    same = [arg for name in FILES for arg in ("--same", out / name, SRC / name)]
    expect = out / ".expect.tsv"
    expect.write_text("".join(f"tools/sunmoon/README.md\t{row}\n" for row in rows), encoding="utf-8")
    sys.stdout.flush()
    subprocess.run([sys.executable, "-I", ROOT / "tests" / "fingerprints.py", "record", "sunmoon_fit", *same,
                    "--expect", expect])
    expect.unlink()


if __name__ == "__main__":
    main()
