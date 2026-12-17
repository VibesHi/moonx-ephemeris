"""Direct solar fit on the mean ecliptic of date, before nutation."""
import numpy as np

import de441

ARCSEC = 648000 / np.pi
LIGHT_SPEED = 299792.458 * 86400  # km/day
BLOCK = 12000


def targets(lib, ephemeris, tt):
    """Apparent longitude and latitude (rad), geometric and retarded ranges (au)."""
    values = np.empty((len(tt), 4))
    for start in range(0, len(tt), 24000):
        t = tt[start:start + 24000]
        dt = np.empty_like(t)
        lib.epochs(len(t), t, dt)
        jd = 2451545.0 + t + dt / 86400
        earth = ephemeris.earth(jd)
        velocity = (ephemeris.velocity(de441.EMB, jd)
                    - ephemeris.velocity(de441.MOON, jd) / (1 + de441.EMRAT)) / LIGHT_SPEED
        geo = ephemeris.position(de441.SUN, jd) - earth
        km = np.linalg.norm(geo, axis=1)
        for _ in range(3):
            retarded = ephemeris.position(de441.SUN, jd - km / LIGHT_SPEED) - earth
            km = np.linalg.norm(retarded, axis=1)
        projected = np.empty((len(t), 3))
        lib.solar(len(t), t, geo / de441.AU_KM, retarded / de441.AU_KM, velocity, projected)
        values[start:start + len(t), :3] = projected
        values[start:start + len(t), 3] = km / de441.AU_KM
    return values.T.copy()


def frequencies(path):
    """Rank the Earth rows by amplitude over the interval. Keep one frequency
    per tight cluster and represent the spread by polynomial amplitudes.
    """
    ranked = []
    for line in path.read_text(encoding="ascii").splitlines():
        if line.startswith(" VSOP"):
            continue
        amplitude, _, w = map(float, line.split()[-3:])
        power = 2 * int(line[4]) + 1
        ranked.append((abs(amplitude) * np.sqrt((4**power + 1) / (5 * power)), w))

    n = 6283.07584999140  # radians per Julian millennium
    orders = {0.: 6, n: 6, 2*n: 5, 3*n: 4, 4*n: 3, 5*n: 2, 3.523118349: 2}
    for _, w in sorted(ranked, key=lambda row: row[0], reverse=True):
        if min(abs(w - v) for v in orders) < 1.9:
            continue
        if w < 16:
            degree = 2 if w < 4 else 1
        elif w in (77713.7714681205, 84334.66158130829):
            degree = 4
        else:
            degree = sum(len(orders) < limit for limit in (35, 100, 250))
        orders[w] = degree
        if len(orders) == 480:
            return orders
    raise ValueError("insufficient VSOP87B frequencies")


def keys(orders):
    return [(w, k, phase) for w, d in orders.items() for k in range(d + 1)
            for phase in range(2 if w else 1)]


def design(t, orders):
    legendre = np.polynomial.legendre.legvander((t + 1.5) / 2.501, max(orders.values())).T
    matrix = np.empty((len(keys(orders)), len(t)))
    start = 0
    for w, degree in orders.items():
        phases = (np.cos, np.sin) if w else (np.cos,)
        end = start + (degree + 1) * len(phases)
        for j, fn in enumerate(phases):
            matrix[start + j:end:len(phases)] = fn(w * t) * legendre[:degree + 1]
        start = end
    return matrix


def extra_frequencies(t, residual, orders, coefficients):
    for i in range(0, len(t), BLOCK):
        residual[i:i + BLOCK] -= design(t[i:i + BLOCK], orders).T @ coefficients
    size = 2**21
    amp = np.abs(np.fft.rfft(residual[:, 0], size))
    freq = np.fft.rfftfreq(size, 10 / 365250) * np.pi * 2
    peaks = np.where((amp[1:-1] > amp[2:]) & (amp[1:-1] > amp[:-2]))[0] + 1
    extra = {}
    for i in peaks[amp[peaks].argsort()[::-1]]:
        w = float(freq[i])
        if 60 < w < 45000 and min(abs(w - v) for v in [*orders, *extra]) >= .95:
            extra[w] = 0
            if len(extra) == 240:
                return extra
    raise ValueError("insufficient peaks in solar residual")


def normal_equations(t, y, orders, previous=None):
    """Extend the Gram matrix with just the rows for the new frequencies."""
    n = len(keys(orders))
    gram, rhs = np.zeros((n, n)), np.zeros((n, 3))
    start = 0
    if previous is not None:
        start = len(previous[0])
        gram[:start, :start], rhs[:start] = previous
    for i in range(0, len(t), BLOCK):
        matrix = design(t[i:i + BLOCK], orders)
        gram[start:] += matrix[start:] @ matrix.T
        rhs[start:] += matrix[start:] @ y[i:i + BLOCK]
    gram[:start, start:] = gram[start:, :start].T
    return gram, rhs


def fit(lib, ephemeris, tt, vsop):
    lon, lat, geometric, retarded = targets(lib, ephemeris, tt)
    t = tt / 365250
    residual = (lon - (4.895 + 6283.32 * t) + np.pi) % (2 * np.pi) - np.pi
    y = np.column_stack((residual, lat, geometric - 1)) * ARCSEC
    orders = frequencies(vsop)
    gram, rhs = normal_equations(t, y, orders)
    orders.update(extra_frequencies(t, y.copy(), orders, np.linalg.solve(gram, rhs)))
    gram, rhs = normal_equations(t, y, orders, (gram, rhs))
    gram += np.eye(len(gram)) * 1e-6

    # Rank by weighted energy, accounting for the Legendre norms. Preserve
    # energy order for emission and the original column order for solving.
    basis = keys(orders)
    energy = dict.fromkeys(orders, 0.)
    for (w, k, _), row in zip(basis, np.linalg.solve(gram, rhs)):
        energy[w] += np.sum(([1., .55, .14] * row)**2) / (2 * k + 1)
    selected = sorted(orders, key=energy.get, reverse=True)[:216]
    subset = {w: d for w, d in orders.items() if w in selected}
    indices = [i for i, (w, _, _) in enumerate(basis) if w in subset]
    gram = gram[np.ix_(indices, indices)]
    coefficients = np.linalg.solve(gram, rhs[indices])

    # The selection used geometric range. Fit retarded range on the same basis.
    distance = (retarded - 1) * ARCSEC
    rhs = np.zeros(len(indices))
    for i in range(0, len(t), BLOCK):
        rhs += design(t[i:i + BLOCK], subset) @ distance[i:i + BLOCK]
    coefficients[:, 2] = np.linalg.solve(gram, rhs)
    result = {w: np.zeros((orders[w] + 1, 2, 3)) for w in selected}
    for (w, k, phase), row in zip(keys(subset), coefficients):
        result[w][k, phase] = row
    return result
