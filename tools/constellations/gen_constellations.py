#!/usr/bin/env python3
"""Generate the astro module's constellation data: the IAU boundaries, in Roman's (1987) search order.

The boundaries are the IAU's, published by Delporte (1930) as arcs of constant right ascension and
declination in the equinox B1875.0. Every value is a whole second of time (RA) or a whole arcminute
(declination).

Sources, both from CDS (tools/constellations/README.md: where to fetch them, and their SHA-256):
  VI/42 data.dat      Roman, N. G. 1987, PASP 99, 695: the boundaries as 357 bands (RA low, RA high
                      in hours, southern declination in degrees, constellation). For a B1875 position,
                      the first matching band gives the constellation. A band matches if
                      RA low <= RA < RA high and Dec low <= Dec. Printed to 1e-4 h and 1e-4 deg, so
                      RA is rounded by up to 0.18 s of time (2.7" of arc).
  VI/49 bound_18.dat  Davenhall & Leggett 1989: every boundary vertex in B1875, to 1e-5 h and 1e-5 deg.

The generator restores each of Roman's values to the nearest whole second or arcminute, rejecting
values more than 0.2 s or 0.01' away. It checks both RA limits against the set of VI/49 vertex RAs
and each southern declination against the set of VI/49 vertex declinations. The coordinates can
come from different vertices.

The generator skips repeated points and the internal Octans closure along 0 h. At the midpoint of
each remaining VI/49 segment, it samples one point on each side of the boundary. The search must
return the polygon's constellation at exactly one of the two points.

Constellations are numbered 0..87 by IAU abbreviation, case-insensitive alphabetical order.

usage (repo root):
  python3 -I -B tools/constellations/gen_constellations.py DATA_DAT BOUND_18_DAT src/astro/constellation_data.cpp
"""
import hashlib, math, sys

ROMAN_SHA256 = 'daf9e2b39ec57446d862a445276ae2ea50490ee455540972906098f5f9187957'
BOUND18_SHA256 = '3f563d0e3002a410afbc551791db6297cbfc3d291a20deb18f1fd7b4df60d7b8'
ZODIAC = ['Ari', 'Tau', 'Gem', 'Cnc', 'Leo', 'Vir', 'Lib', 'Sco', 'Oph', 'Sgr', 'Cap', 'Aqr', 'Psc']


def pinned(path, sha):
    digest = hashlib.sha256(open(path, 'rb').read()).hexdigest()
    if digest != sha:
        raise SystemExit('%s: SHA-256 %s is not the pinned file' % (path, digest))
    return digest


def whole(value, scale, tol, what):
    x = value * scale
    n = round(x)
    if abs(x - n) > tol:
        raise SystemExit('%s %r is not within %g of a whole unit' % (what, value, tol))
    return int(n)


def parse_roman(path):
    rows = []
    for line in open(path):
        f = line.split()
        if not f:
            continue
        if len(f) != 4:
            raise SystemExit('bad row: %r' % line)
        rows.append((whole(float(f[0]), 3600, 0.2, 'RA'), whole(float(f[1]), 3600, 0.2, 'RA'),
                     whole(float(f[2]), 60, 0.01, 'Dec'), f[3]))
    return rows


def parse_bound18(path):
    pts = []
    for line in open(path):
        if len(line.strip()) < 20:
            continue
        # Bytes 1-8 F8.5 RA (h), 10-18 F9.5 Dec (deg), 20-23 A4 constellation (SER1/SER2: Serpens' halves).
        # Printed to 1e-5, so restored to whole units like Roman's. Kept: the polygon's own name.
        pts.append((whole(float(line[0:8]), 3600, 0.05, 'VI/49 RA'), whole(float(line[9:18]), 60, 0.01, 'VI/49 Dec'),
                    line[19:23].strip().upper()))
    return pts


def lookup(rows, ra_s, dec_m):
    for ra_lo, ra_hi, dec_lo, name in rows:
        if dec_lo > dec_m or ra_hi <= ra_s or ra_lo > ra_s:
            continue
        return name
    return None


def check_against_vi49(rows, pts):
    ras = {p[0] for p in pts}
    decs = {p[1] for p in pts}
    for ra_lo, ra_hi, dec_lo, name in rows:
        for v in (ra_lo, ra_hi):
            if v not in ras:
                raise SystemExit('no VI/49 vertex has RA %d s (%s)' % (v, name))
        if dec_lo not in decs:
            raise SystemExit("no VI/49 vertex has Dec %d' (%s)" % (dec_lo, name))
    # Join each polygon's last vertex to its first. Skip repeated points and the internal Octans closure.
    # At each remaining segment's midpoint, sample 0.01" on either side of the boundary.
    # Exactly one sample must match the polygon's constellation.
    eps_s, eps_m = 0.01 / 15.0, 0.01 / 60.0
    checked = 0
    i = 0
    while i < len(pts):
        j = i
        while j < len(pts) and pts[j][2] == pts[i][2]:
            j += 1
        poly = pts[i:j]
        cst = 'SER' if pts[i][2].startswith('SER') else pts[i][2]  # Roman names both halves of Serpens Ser
        for k in range(len(poly)):
            (r0, d0, _), (r1, d1, _) = poly[k], poly[(k + 1) % len(poly)]
            if (r0, d0) == (r1, d1):
                continue
            if abs(d0 - d1) < 1e-6:
                span = (r1 - r0 + 86400.0) % 86400.0
                if span > 43200.0:
                    span -= 86400.0
                rm = (r0 + 0.5 * span) % 86400.0
                sides = [(rm, d0 + eps_m), (rm, d0 - eps_m)]
            else:
                if cst == 'OCT' and r0 in (0.0, 86400.0) and r1 in (0.0, 86400.0):
                    continue  # VI/49's extra Octans points along 0 h to the pole, inside Octans
                dm = 0.5 * (d0 + d1)
                dr = eps_s / max(math.cos(math.radians(dm / 60.0)), 1e-6)
                sides = [((r0 + dr) % 86400.0, dm), ((r0 - dr) % 86400.0, dm)]
            got = [lookup(rows, r, d) for r, d in sides]
            inside = [g is not None and g.upper() == cst for g in got]
            if inside.count(True) != 1:
                raise SystemExit('segment of %s at (%.2f s, %.2f\') .. (%.2f s, %.2f\'): search gives %s'
                                 % (cst, r0, d0, r1, d1, got))
            checked += 1
        i = j
    return checked


def main(roman_path, bound18_path, out):
    digest = pinned(roman_path, ROMAN_SHA256)
    pinned(bound18_path, BOUND18_SHA256)
    rows = parse_roman(roman_path)
    names = sorted({r[3] for r in rows}, key=str.lower)
    if len(rows) != 357 or len(names) != 88:
        raise SystemExit('expected 357 bands and 88 constellations, got %d and %d' % (len(rows), len(names)))
    segments = check_against_vi49(rows, parse_bound18(bound18_path))
    index = {n: i for i, n in enumerate(names)}
    zodiac = [index[z] for z in ZODIAC]
    lines = ['// GENERATED by tools/constellations/gen_constellations.py — do not edit.',
             '// The IAU constellation boundaries (Delporte 1930), equinox B1875.0, as the 357 bands of Roman',
             '// (1987, PASP 99, 695; CDS VI/42 data.dat, SHA-256 %s)' % digest,
             "// with each value restored to Delporte's whole second of time or arcminute, and checked against",
             "// Davenhall & Leggett's B1875 vertices (CDS VI/49 bound_18.dat): %d boundary segments." % segments,
             '#include "constellation_data.h"', '', 'namespace mdc::astro', '{', '',
             '// IAU abbreviations, case-insensitive alphabetical: the public constellation index.',
             'const char* const kConstellationAbbrev[kConstellationCount] = {']
    for i in range(0, len(names), 11):
        lines.append('    ' + ' '.join('"%s",' % n for n in names[i:i + 11]))
    lines += ['};', '',
              '// Aries ... Pisces with Ophiuchus between Scorpius and Sagittarius: the 13-sign zodiac index.',
              'const unsigned char kZodiacConstellation[kZodiacSignCount] = {%s};' % ', '.join(map(str, zodiac)), '',
              "// {RA low, RA high} in seconds of time, Dec low in arcminutes, constellation; in Roman's order.",
              'const ConstellationBand kConstellationBands[kConstellationBandCount] = {', '    // clang-format off']
    for ra_lo, ra_hi, dec_lo, name in rows:
        lines.append('    {%5d, %5d, %5d, %2d}, // %s' % (ra_lo, ra_hi, dec_lo, index[name], name))
    lines += ['    // clang-format on', '};', '', '} // namespace mdc::astro', '']
    with open(out, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(lines))
    print('wrote %s: %d bands, %d constellations, %d VI/49 segments checked, zodiac indices %s'
          % (out, len(rows), len(names), segments, zodiac))


if __name__ == '__main__':
    if len(sys.argv) != 4:
        raise SystemExit(__doc__)
    main(sys.argv[1], sys.argv[2], sys.argv[3])
