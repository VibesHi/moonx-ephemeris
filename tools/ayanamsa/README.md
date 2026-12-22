# Annual ayanamsa tables

Three books print the ayanamsa for each year. This directory holds those numbers as transcribed
from the page images. The generator checks the SHA-256 digest of each transcription and writes
two files: the [Krishnamurti and Raman tables](../../src/astro/ayanamsa_tables.inc) that the
library interpolates, and the [printed rows of all three books](../../tests/goldens/annual_ayanamsa.h)
for the tests. Run it from the repository root with Python 3.

```bash
python3 -I tools/ayanamsa/gen_tables.py
```

[Krishnamurti](kp.tsv) gives Gregorian year, degrees and minutes.
[Raman](raman.tsv) also gives seconds. Both were entered twice, checked against
the page images and compared by year. The library stores successive offsets above
20° in whole arcseconds. The tests keep separate sexagesimal fields as printed.

## Fagan–Bradley

The library does not use this table. It takes the 1950.0 position on p. 13 of the
same book and adds IAU 2006 precession, as
[the conventions](../../docs/conventions.md) describe. The table is test data: it shows
[how far that definition is from the book's yearly positions](../../docs/accuracy.md#faganbradley-offsets).

[fagan.tsv](fagan.tsv) transcribes Table III, pp. 142–143, of Fagan and Firebrace,
[*Primer of Sidereal Astrology*](https://books.google.com/books/about/Primer_of_Sidereal_Astrology.html?id=QO4x3xSDfVIC),
ISBN 9780866904278. Its SHA-256 is
`504f1a8691a799348666cb5ac2893d608723e318a51bf1cc70424dd819b7058e`. The columns are the
Besselian year, the printed page, the column and row on that page counted from one, then the
degrees, minutes and tenths of an arcsecond of the mean vernal point within Pisces. For
example, 63 in the last column means 6.3″.

The table heading and p. 137 give the span as 1800–2000, which is the 201 rows kept here. The
book also prints 15 later rows, for 2001–2015, whose yearly steps follow a different pattern.
To check the digits, read Table III down each column and take care with 1902, 1940 and 1978 at
the foot of p. 142. The rows were read twice, the second time in shuffled order from separate
images of each row, and the two readings agree.

The steps into 1859, 1860, 1868, 1870 and 2000 are 49.2″, 51.3″, 49.3″, 51.3″ and 49.4″, where
the other steps are 50.2″ or 50.3″. The test rows keep them as printed. The example on
p. 138 uses the Table V correction for 34° where its own rule gives the one for 24°21′. That
does not affect Table III.

The hashes below identify the source PDF and the 300 dpi PNG images
used to check it. Regeneration needs only the TSV files above.

| Source | SHA-256 |
|---|---|
| Source PDF | `c12c84a2fdd2ddcba06be06d8647ad5783948bb707869004f5a29914cd58e543` |
| PDF p. 1, title | `41dd1b1c07a1fd140a6bce8999f5bc7cf666746c25982827e81481c364885935` |
| PDF p. 18, printed p. 13 | `34fd0cdf02c4c459076fc961670a62560de881389426587ebaa408947716a248` |
| PDF p. 20, printed p. 16 | `ea8684c58366607be4a57a68482fb161f511b011d0bd2e06a2bb6d1fd79eebac` |
| PDF p. 139, printed p. 137 | `6968b3045b19c18c8fcc7623ff4d0a81d065c9679f91e80cf57e3c3a267ccfa6` |
| PDF p. 140, printed p. 138 | `33ca06ca443d4a9673707f5efa8ba89c63989b37fc2f7713b3a5bf8a9464709e` |
| PDF p. 144, printed p. 142 | `86636bd6881ab42c3f213b8360637452399758feace8bf3a53f418e2b3338f77` |
| PDF p. 145, printed p. 143 | `87ff5abf230c513bf99a80c5ecd0895904bafbbfcdd66e229002d8eb4942e46f` |
| PDF p. 146, printed p. 144 | `814b75c8d493d4aef7911bcc112600f45d76a185d59d7710efe85a53d001f5b4` |
| PDF p. 147, printed p. 145 | `635bff1a9471538ae451f497b6f576ab3902b70fb3984c35c7c6bf8fc4d17213` |
| PDF p. 149, back | `90bbd8b346f74cbb189ac188a9816916621c9b763075021dc69722299beabe75` |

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
