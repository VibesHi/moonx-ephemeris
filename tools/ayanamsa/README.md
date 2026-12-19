# Annual ayanamsa tables

Run from the repository root with Python 3. The two fixed inputs are the numerical
transcriptions in this directory. The generator verifies their SHA-256 digests and
writes the [offsets](../../src/astro/ayanamsa_tables.inc) and the [test rows](../../tests/goldens/annual_ayanamsa.h).

```bash
python3 -I tools/ayanamsa/gen_tables.py
```

[Krishnamurti](kp.tsv) gives Gregorian year, degrees and minutes.
[Raman](raman.tsv) also gives seconds. Both were entered twice, checked against
the page images and compared by year. The library stores successive offsets above
20° in whole arcseconds. The tests keep separate sexagesimal fields as printed.

## Source images

The linked scans are for checking the transcriptions. Each digest identifies the
JPEG page used. The repository contains no page images.

| Source and page | SHA-256 |
|---|---|
| K. S. Krishnamurti, *Krishnamurti Padhdhati* I, [p. 140](https://archive.org/details/in.ernet.dli.2015.128044/page/n164/mode/1up) | `3fba6cbbd94f1d680dfd700d4ddf7db106ebc662a896b45a32208d04639c8862` |
| [p. 141](https://archive.org/details/in.ernet.dli.2015.128044/page/n165/mode/1up), including the continuation rule | `a5ae4cc47e5313aff0ea1765eefb9043e7edadebdcaecf8aca0b582409ddd60c` |
| B. V. Raman, *Hindu Predictive Astrology*, Table IV, [p. 287](https://archive.org/details/hindu-predictive-astrology-b.-v.-raman/page/n302/mode/1up) | `9c5cec6ee02c5208f7a23a7cff446e068b37b4a5d0b25a9ef35c12ea4017f262` |
| B. V. Raman, *A Manual of Hindu Astrology*, 1972, [p. 54](https://archive.org/details/ISVP_a-manual-of-hindu-astrology-by-venkat-raman-english-raman-publications-banglore/page/n56/mode/2up) | `66efa82ac1698c956198ffa341804b8d5b30cefec0fa143b2e9582e8183fb0d7` |

Krishnamurti's damaged digits read 21° in 1854 and 22° in 1934. The 1948 and 1955
minutes read 02 and 08. In each case the adjacent rows and steps of zero or one
minute fix the value. In Raman the two readings agree after resolving the faint
21″ in 1903, 21° in 1912, 08″ in 1923 and 24′ in 2000. The repeated 50, 50, 51
arcsecond steps resolve 1923. For 1932 the printed 7′ is preserved in the input and
test row. The library uses 27′ between the 1931 and 1933 entries of 26′51″ and 28′31″.
See the [conventions](../../docs/conventions.md) for the epoch and interpolation.
