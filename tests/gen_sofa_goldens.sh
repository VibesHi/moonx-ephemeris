#!/bin/bash
# Regenerate tests/goldens/sofa_astro.h from the OFFICIAL IAU SOFA C release.
# usage: tests/gen_sofa_goldens.sh /path/to/sofa_c-20231011.tar.gz
# The tarball (https://www.iausofa.org, 3 055 571 bytes) is verified against the pinned checksum
# before anything is built; SOFA is compiled in a fresh temp directory and never enters the repo.
set -euo pipefail
cd "$(dirname "$0")/.."
TARBALL="${1:?usage: $0 /path/to/sofa_c-20231011.tar.gz}"
PIN=d9c10833cae8b4d9361a0ffda31ec361fd1262362025bec4d4e51a880150ace2
GOT=$(shasum -a 256 "$TARBALL" | awk '{print $1}')
[ "$GOT" = "$PIN" ] || { echo "SOFA tarball checksum mismatch: $GOT"; exit 1; }
WORK=$(mktemp -d "${TMPDIR:-/tmp}/sofa_gen.XXXXXX") || exit 1
tar -xzf "$TARBALL" -C "$WORK"
SRC="$WORK/sofa/20231011/c/src"
for f in "$SRC"/*.c; do
    case "$(basename "$f")" in t_sofa_c.c) continue ;; esac
    clang -std=c99 -O2 -w -c "$f" -I"$SRC" -o "$WORK/$(basename "$f" .c).o"
done
# SOFA's own validation program must pass on this build before any value is taken from it.
clang -std=c99 -O2 -w -I"$SRC" "$SRC/t_sofa_c.c" "$WORK"/*.o -lm -o "$WORK/t_sofa_c"
"$WORK/t_sofa_c" || { echo "SOFA's t_sofa_c failed on this build; no goldens written"; exit 1; }
clang -std=c99 -O2 -I"$SRC" tests/gen_sofa_goldens.c "$WORK"/*.o -lm -o "$WORK/gen"
"$WORK/gen" > tests/goldens/sofa_astro.h
echo "wrote tests/goldens/sofa_astro.h ($(grep -c '^    {' tests/goldens/sofa_astro.h) rows); temp build left in $WORK"
python3 -I tests/fingerprints.py record sofa_astro  # the sources behind this output
