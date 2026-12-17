Your task ID is E. Read `_analysis/23-precision/README.md` first and follow its rules.

**Goal:** give the house systems a citable definition, and check them independently against published values. No astronomical authority publishes houses. So the definitions come from the systems' own literature, and the published values come from printed tables of houses.

1. **Definitions.** For each house system the library offers (read `src/astro/chart.cpp` and `docs/conventions.md`), find the original description, or a scholarly one, that states the definition. Confirm that it matches the library's.
   - Cite the edition, page and URL.
   - Quote at most one sentence from each.
2. **Published values.** Find public-domain printed tables of houses for Placidus. Examples: Raphael's Tables of Houses for Northern Latitudes; Heindel, *Simplified Scientific Tables of Houses* (1919), at https://archive.org/download/Book1964LouisMacNeiceAstrology/Book_1919_%20Heindel_Simplified%20scientific%20tables%20of%20houses.pdf
   - Confirm from the book itself which system each table uses, and which obliquity it assumes.
3. **A sample comparison.**
   - Transcribe 3–5 latitudes × 24 sidereal times from the scan. OCR is fine as a first pass, but check every transcribed value twice against the image.
   - Compute the same cusps with the library's house code at the table's sidereal time, latitude and obliquity. You may call internal functions from a copy of `src/astro/chart.cpp`.
   - Report the agreement relative to the table's printed precision, and list every disagreement larger than one printed unit.

Write `_analysis/23-precision/E-houses.md`.
