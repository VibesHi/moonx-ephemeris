"""JPL's approximate planetary orbits: E. M. Standish, "Keplerian Elements for Approximate Positions of
the Major Planets" (JPL Solar System Dynamics), Table 2a, valid 3000 BC - 3000 AD, mean ecliptic and
equinox of J2000. The planets module stores DE441 MINUS this orbit for the four inner bodies, because
the difference is far smoother than the position (_analysis/16 section 10). KeplerIcrf in
src/planets/ephemeris.cpp is the same computation in C++; the two must agree to rounding. The C++
evaluator is checked against raw DE441 end to end by tests/planets_tests.cpp
(planets_packed_series_reproduce_de441).

The orbits are heliocentric; DE441's positions are barycentric, so the stored difference also carries
the Sun's motion about the barycentre, which is smooth (Jupiter's 12-year period dominates it).
Rotated to the ICRF equator with JPL's epsilon = 23.43928 deg; au.
"""
import numpy as np

# body block (de441.py) -> a (au), e, I, L, long.peri, long.node (deg), then their rates per century
TABLE_2A = {
    0: [0.38709843, 0.20563661, 7.00559432, 252.25166724, 77.45771895, 48.33961819,
        0.00000000, 0.00002123, -0.00590158, 149472.67486623, 0.15940013, -0.12214182],   # Mercury
    1: [0.72332102, 0.00676399, 3.39777545, 181.97970850, 131.76755713, 76.67261496,
        -0.00000026, -0.00005107, 0.00043494, 58517.81560260, 0.05679648, -0.27274174],   # Venus
    2: [1.00000018, 0.01673163, -0.00054346, 100.46691572, 102.93005885, -5.11260389,
        -0.00000003, -0.00003661, -0.01337178, 35999.37306329, 0.31795260, -0.24123856],  # EM bary
    3: [1.52371243, 0.09336511, 1.85181869, -4.56813164, -23.91744784, 49.71320984,
        0.00000097, 0.00009149, -0.00724757, 19140.29934243, 0.45223625, -0.26852431],    # Mars
}
EPSILON_DEG = 23.43928


def position_icrf(block, jd):
    """JPL's procedure from the page above, evaluated at TDB Julian date(s) `jd`; (n, 3) au."""
    el = TABLE_2A[block]
    t = (np.atleast_1d(np.asarray(jd, dtype=float)) - 2451545.0) / 36525.0
    a, e, inc, mlon, lper, lnode = [el[i] + el[i + 6] * t for i in range(6)]
    omega = np.radians(lper - lnode)
    m = np.radians(np.mod(mlon - lper + 180.0, 360.0) - 180.0)
    inc, lnode = np.radians(inc), np.radians(lnode)
    ecc = m + e * np.sin(m)
    for _ in range(8):  # Newton on Kepler's equation: converged to rounding after 5 for e < 0.21
        ecc = ecc - (ecc - e * np.sin(ecc) - m) / (1.0 - e * np.cos(ecc))
    xp, yp = a * (np.cos(ecc) - e), a * np.sqrt(1.0 - e * e) * np.sin(ecc)
    co, so, cn, sn, ci, si = np.cos(omega), np.sin(omega), np.cos(lnode), np.sin(lnode), np.cos(inc), np.sin(inc)
    x = (co * cn - so * sn * ci) * xp + (-so * cn - co * sn * ci) * yp
    y = (co * sn + so * cn * ci) * xp + (-so * sn + co * cn * ci) * yp
    z = (so * si) * xp + (co * si) * yp
    eps = np.radians(EPSILON_DEG)
    return np.stack([x, np.cos(eps) * y - np.sin(eps) * z, np.sin(eps) * y + np.cos(eps) * z], axis=1)
