
**Addendum from the reviewer (after R finished).**
- R's chain is ready: read `_analysis/23-precision/R-chain.md` § "Using the reference". Use `Disk::KeepBending` only where the library's own convention is being reproduced. Say which disk convention each comparison uses.
- **Also decide D's planetary outliers.** Task D compared Sun–planet conjunctions, oppositions and quadratures with NAOJ's printed TT minutes (`_analysis/23-precision/D-naoj.md`; its parsed tables are in `p23/D/` under the shared scratch root, read-only).
  - For every NAOJ event with |library − NAOJ| > 60 s, and for a random 300 of the rest, compute the reference instant with R's chain, using NAOJ's definition: apparent geocentric ecliptic longitude difference.
  - Report library − reference and NAOJ − reference. Say which side JPL supports, by era and by event type.
  - Note the hidden-behind-the-Sun cases separately. Task D's follow-up (D2) is studying deflection there, so read its section in D-naoj.md if it exists, and don't duplicate it.
