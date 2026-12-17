"""C++17 statements for the four include sites in the library."""
import re

import numpy as np


def braces(values):
    return "{" + ", ".join(map(str, values)) + "}"


def horner(coefficients, variable):
    expr = repr(float(coefficients[-1]))
    for value in coefficients[-2::-1]:
        expr = f"({float(value)} + {variable} * {expr})"
    return expr


def table(items, axes, variable):
    """Pack eight independent frequencies per block. Scale each coordinate
    by a power of two shared across the group, retaining double phases.
    """
    width = 8
    turns = np.array([freq for freq, _ in items])
    amplitudes = np.stack([coef for _, coef in items])
    degree = amplitudes.shape[1] - 1
    n = len(axes)
    peaks = np.max(abs(amplitudes), axis=(0, 1, 2))
    scales = 2.**np.floor(np.log2(32767 / np.maximum(peaks, 1e-10)))
    packed = np.rint(amplitudes * scales).astype(int).reshape(len(items), -1)
    if np.max(abs(packed)) > 32767:
        raise ValueError("amplitude overflow")
    pad = -len(items) % width
    turns = np.pad(turns, (0, pad))
    packed = np.pad(packed, ((0, pad), (0, 0)))

    lines = ["    {",
             f"        struct Block {{ double turns[{width}]; std::int16_t amp[{packed.shape[1]}][{width}]; }};",
             "        static constexpr Block terms[] = {"]
    for i in range(0, len(items), width):
        lines.append("            {" + braces(map(float, turns[i:i + width])) + ", {")
        for row in packed[i:i + width].T:
            lines.append("                " + braces(row) + ",")
        lines.append("            }},")
    lines.append(f"""        }};
        float sums[{n}][{width}] = {{}};
        for (const Block& b : terms)
        {{
            for (int j = 0; j < {width}; ++j)
            {{
                const double angle = b.turns[j] * {variable};
                const float z = static_cast<float>(angle - std::nearbyint(angle));
                const float w = z * z;
                const float c = .99999944f + w * (-19.73903432f + w * (64.93061147f +
                    w * (-85.29594601f + w * (58.91242234f - w * 21.28277633f))));
                const float s = z * (6.28318347f + w * (-41.34148026f + w * (81.59765525f +
                    w * (-76.59489967f + w * (41.26979637f - w * 12.37227203f)))));""")

    def envelope(i, phase):
        expr = f"b.amp[{(degree * 2 + phase) * n + i}][j]"
        for h in range(degree - 1, -1, -1):
            expr = f"(b.amp[{(h * 2 + phase) * n + i}][j] + arg * {expr})"
        return expr

    for i in range(n):
        lines.append(f"                sums[{i}][j] += c * {envelope(i, 0)} + s * {envelope(i, 1)};")
    lines.extend(["            }", "        }", f"        for (int j = 0; j < {width}; ++j)", "        {"])
    for i, name in enumerate(axes):
        lines.append(f"            {name} += sums[{i}][j] / {scales[i]};")
    lines.extend(["        }", "    }"])
    return "\n".join(lines) + "\n"


def solar(fit):
    lines = ["    const float arg = static_cast<float>(x);"]
    groups = {}
    for w, coef in fit.items():
        # Keep the secular, high-degree and large terms in double precision.
        if not w or len(coef) > 5 or np.max(abs(coef)) > 3:
            if w:
                lines.append(f"    {{double c=cos({w}*t),s=sin({w}*t);")
            for axis, name in enumerate("LBR"):
                for phase, factor in enumerate(("c*", "s*") if w else ("",)):
                    a = coef[:, phase, axis].copy()
                    a[abs(a) < 1e-6] = 0
                    if a.any():
                        expr = "0."
                        for value in np.polynomial.legendre.leg2poly(a)[::-1]:
                            expr = f"({expr}*x+{float(value)})"
                        lines.append(f"    {name}+={factor}{expr};")
            if w:
                lines.append("    }")
            continue
        d = len(coef) - 1
        while d > 0 and np.max(abs(coef[d] * [1, .9, .45])) < .0005:
            d -= 1
        powers = np.zeros_like(coef[:d + 1])
        for phase in range(2):
            for axis in range(3):
                a = np.polynomial.legendre.leg2poly(coef[:d + 1, phase, axis])
                powers[:len(a), phase, axis] = a
        groups.setdefault(d, []).append((w / (2 * np.pi), powers))
    return "\n".join(lines) + "\n" + "".join(table(groups[d], "LBR", "t") for d in sorted(groups))


def lunar(slow, rows):
    axes = ("dl", "db", "dr")
    out = "    const float arg = static_cast<float>(u);\n"
    for axis, freq, phase, coef in slow:
        trig = "sin" if phase else "cos"
        factor = f"{trig}(kTwoPi * {float(freq * 25)} * u) * " if freq else ""
        out += f"    {axes[axis]} += {factor}{horner(coef, 'u')};\n"
    groups = {}
    for row in rows:
        a = row[2:].reshape(2, 3, 3).transpose(1, 0, 2).copy()
        key = (1,) if np.any(a[:, :, 1]) else (0, 2)
        fixed = np.linalg.norm(a[1:] * [1., 2., .55]) < .005
        if fixed:
            a[0] += a[2] / 3  # Mean of the quadratic on [-1, 1].
            a = a[:1]
        groups.setdefault((key, fixed), []).append((25 * row[1], a[:, :, key]))
    for (key, _), group in groups.items():
        out += table(group, [axes[i] for i in key], "u")
    return out


def differences(source):
    """Construct the arguments of kTerms as differences of stored angles.
    Start with 0, l, l', F + Omega, D, Omega, as in PositionNutation.
    """
    rows = re.findall(r"\{\{([^{}]+)\}, \{[^}]+\}\}", source.read_text(encoding="utf-8"))
    targets = [tuple(map(int, row.split(","))) for row in rows]
    if len(targets) != 77 or any(len(t) != 5 for t in targets):
        raise ValueError("expected 77 rows of five Delaunay multipliers")
    pool = [(0, 0, 0, 0, 0), (1, 0, 0, 0, 0), (0, 1, 0, 0, 0),
            (0, 0, 1, 0, 1), (0, 0, 0, 1, 0), (0, 0, 0, 0, 1)]

    def diff(a, b):
        return tuple(x - y for x, y in zip(a, b))

    steps = []
    while True:
        pairs = {diff(a, b): (i, j) for i, a in enumerate(pool) for j, b in enumerate(pool)}
        left = set(targets) - pairs.keys()
        if not left:
            break

        def score(z):
            gain = sum(int(diff(a, z) in left) + int(diff(z, a) in left) for a in pool)
            return gain, -sum(map(abs, z))

        candidates = [z for z in pairs if z not in pool]
        pick = max(candidates, key=score)
        if not score(pick)[0]:
            pick = min(candidates, key=lambda z: min(sum(map(abs, diff(t, z))) for t in left))
        steps.append(pairs[pick])
        pool.append(pick)
        if len(pool) > 256:
            raise ValueError("angle index overflow")

    out = f"    constexpr int kPositionTerms = {len(targets)};\n"
    for name, items in [("steps", steps), ("pairs", [pairs[t] for t in targets])]:
        out += f"    static constexpr unsigned char {name}[][2] = {{\n"
        for i in range(0, len(items), 8):
            out += "        " + ", ".join(map(braces, items[i:i + 8])) + ",\n"
        out += "    };\n"
    return out


def origins(rotation):
    """Fit GAST minus ERA in radians, retaining the two nutation angles as inputs."""
    tt, dpsi, deps, angle = rotation.T
    t = tt / 36525
    x = (t + 15) / 25
    om = (450160.398036 + t * (-6962890.5431 + t * (7.4722 + t * (.007702 - .00005939*t)))) * np.pi / 648000
    terms = [(10, np.ones_like(dpsi), "1.0"), (5, dpsi, "tilt.dpsi * kArcsecToRad"),
             (5, deps, "tilt.deps * kArcsecToRad"), (5, np.sin(om), "std::sin(om)"),
             (5, np.cos(om), "std::cos(om)")]
    ch = np.polynomial.chebyshev
    matrix = np.column_stack([ch.chebvander(x, k) * w[:, None] for k, w, _ in terms])
    coefficients = np.linalg.lstsq(matrix, angle, rcond=None)[0]
    out = ""
    for k, _, key in terms:
        poly = ch.cheb2poly(coefficients[:k + 1])
        coefficients = coefficients[k + 1:]
        out += f"    angle += {key} * {horner(poly, 'x')};\n"
    return out
