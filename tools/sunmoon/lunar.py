"""Fit the lunar series' residuals from the DE441 reference in apparent direction and reception range."""
import numpy as np

DAYS = 50 * 36525
WEIGHTS = [1., 2., .5]  # longitude and latitude in arcseconds, distance in km


def slow_model(x, target, axis, terms):
    """Fit polynomial envelopes in a Chebyshev basis, one coordinate at a time."""
    gram = rhs = 0
    for i in range(0, len(x), 32768):
        block = slice(i, i + 32768)
        u = x[block]
        columns = []
        for freq, degree in terms:
            poly = np.polynomial.chebyshev.chebvander(u, degree)
            if freq:
                arg = 2 * np.pi * freq * (25 * u[:, None])
                columns.extend((poly * np.cos(arg), poly * np.sin(arg)))
            else:
                columns.append(poly)
        matrix = np.column_stack(columns)
        gram += matrix.T @ matrix
        rhs += matrix.T @ target[block, axis]

    coefficients = np.linalg.solve(gram, rhs)
    rows = []
    for freq, degree in terms:
        for phase in range(2 if freq else 1):
            poly = np.polynomial.chebyshev.cheb2poly(coefficients[:degree + 1])
            coefficients = coefficients[degree + 1:]
            rows.append((axis, freq, phase, poly))
    return rows


def peaks(lib, residual, limit):
    # Select separated local maxima within this batch. The next batch may
    # revisit a neighbourhood once its strongest component has been removed.
    spectrum = np.abs(np.fft.rfft(residual, axis=0)) * 2 / len(residual)
    scores = np.linalg.norm(spectrum * WEIGHTS, axis=1)
    maxima = np.where((scores > np.roll(scores, 1)) & (scores > np.roll(scores, -1)))[0]
    maxima = maxima[maxima > 24]
    chosen = []
    for k in maxima[np.argsort(-scores[maxima])]:
        if all(abs(k - previous) > 2 for previous in chosen):
            chosen.append(k)
            if len(chosen) == limit + 24:
                break

    # Demodulate in 50 one-century blocks. Refine each bin by maximizing
    # coherent power over the blocks at 0.0002 cycle/century spacing.
    frequencies = np.array(chosen) / 50
    corr = np.empty((len(frequencies), 50, 2, 3))
    lib.project(residual, len(frequencies), frequencies, corr, False)
    z = (corr[:, :, 0] - 1j * corr[:, :, 1]) * (2 / 36525)
    u = np.arange(-49, 50, 2) / 50
    shifts = np.arange(-80, 81) / 100
    basis = np.exp(-1j * np.pi * shifts[:, None] * u)
    matrix = np.column_stack([np.ones(50), u, u**2])
    pinv = np.linalg.pinv(matrix)
    rows = []
    for j, freq in enumerate(frequencies):
        k = np.linalg.norm(basis @ (z[j] * WEIGHTS), axis=1).argmax()
        shift = shifts[k]
        coef = pinv @ (z[j] * basis[k, :, None]) / np.sinc(shift / 50)
        energy = np.mean(abs(matrix @ coef)**2, axis=0)
        coef[:, energy < .003 * max(energy)] = 0
        # Store either latitude alone or longitude and distance together.
        if (energy * [1, 4, .25]).argmax() == 1:
            coef[:, [0, 2]] = 0
        else:
            coef[:, 1] = 0
        rows.append((np.sqrt(energy @ [1, 4, .25]), freq + shift / 50,
                     *np.r_[coef.real, -coef.imag].flat))
    return np.array(sorted(rows, reverse=True)[:limit])


def fit(lib, ephemeris):
    tt = np.arange(DAYS) + .5 - 1461000
    x = (np.arange(DAYS) + .5) * (2 / DAYS) - 1
    residual = np.empty((DAYS, 3))
    lib.lunar(DAYS, tt, ephemeris.rec, residual, True)
    slow = (slow_model(x, residual, 0, [(0, 12), (.1, 2), (.36903, 6)])
            + slow_model(x, residual, 2, [(0, 1)])
            + slow_model(x, residual, 1, [(1336.85522, 9), (1342.22783, 10)]))
    for axis, freq, phase, coef in slow:
        phi = (2 * np.pi * 25 * freq) * x
        residual[:, axis] -= np.polynomial.polynomial.polyval(x, coef) * (
            np.sin(phi) if phase else np.cos(phi))

    batches = []
    for count in (32, 48, 48, 64, 64, 80):
        if batches:
            batch = batches[-1]
            lib.project(residual, len(batch), batch[:, 1].copy(), batch[:, 2:].copy(), True)
        batches.append(peaks(lib, residual, count))
    # Rank the full final batch before taking its first 48 rows.
    return slow, np.vstack(batches)[:304]
