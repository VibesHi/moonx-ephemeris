# ΔT: why we keep the model — and a wrong conclusion, retracted

Written 2026-09-03, **rewritten the same day after the first version's conclusion was refuted by a
wider measurement.** Nothing implemented. The retraction is the most useful part of this note, so
it comes first.

## Retraction

The first version of this note claimed:

> underneath the ΔT error, our chain carries a ≈ +10 s late systematic that the wrong ΔT has been
> partially cancelling … part of our headline minute-exact score is two errors cancelling.

**That was wrong.** It came from comparing only 1997 and 2020–2030 — the span our golden file
happens to cover — and attributing the residual to our positions without testing that attribution.
Extending the comparison beyond the goldens refutes it: there is no positional systematic, and
nothing is cancelling.

The error was mine and it was methodological: I treated the golden set as if it defined truth,
instead of asking what convention the golden set itself embeds.

## The measurement that settles it

USNO phase data fetched live for 1960, 1980 and 2050 — years deliberately **outside** our golden
file — plus the goldens, with only the ΔT source varied:

| era | shipped Espenak/Meeus | exact TT − UTC |
|---|---|---|
| 1960 | +3.01 s | +3.01 s |
| 1980 | −2.80 s | −3.05 s |
| 1997 | −5.18 s | −5.25 s |
| 2020–2024 | +3.52 s | +7.32 s |
| 2025–2030 | +5.34 s | +12.48 s |
| 2050 | **−0.60 s** | **+24.17 s** |

Read the two columns:

- With the **model**, the bias oscillates inside ±5 s across ninety years with **no trend**. Our
  positions are good, and there is no secular error to explain.
- With the **exact** value, the bias is identical to the model's before ~2005 and then grows
  monotonically, reaching +24 s by 2050 — tracking the model's own divergence exactly.

The conclusion is forced: **USNO's published phase times embed a ΔT consistent with the
Espenak/Meeus model.** For past dates, where ΔT is measured, both agree and so do we. For future
dates, where nobody can know ΔT, USNO must predict it — and their prediction follows the same
long-term model. Matching the model is therefore matching the almanac, not a lucky cancellation.

Cross-checked that the finding is not an artefact of my solver: three independent phase finders on
the same ephemeris (my Newton on apparent elongation, `Astronomy_SearchMoonQuarter`, and
`Astronomy_SearchMoonPhase`) all show the *same* era-to-era pattern, differing only by the constant
~40 s offset the geometric-longitude finders carry (audit G16, independently confirmed here).

## What this means for the decision

Keep the Espenak/Meeus model. **Not** because "wrong is better", but because it is the convention the
published almanacs use, and this library's job is to publish the same minutes they do. That is a
real reason, and it is the opposite of the reason the previous version of this note gave.

The honest caveat, which belongs in the accuracy docs: for **future** dates, every published phase
time — USNO's and ours — carries a ΔT prediction that will not match the eventual reality. For 2050
that component is about 24 s. It is not an error in either engine; it is what predicting Earth
rotation decades ahead costs. For past and near dates it is under a second.

| # | option | verdict |
|---|---|---|
| A | keep the model, document the almanac convention and the future-prediction caveat | **recommended** |
| B | exact TT − UTC | physically truer instants, but diverges from every published almanac — up to 24 s by 2050. Only defensible if a consumer needs the physical instant rather than the published one, and none has asked |
| C | expose ΔT as caller-supplied (ERFA/SOFA pattern), default unchanged | the principled way to serve both, if a consumer ever needs B. Its own note, not now |

## Kept from the first version (these stand)

- IERS Bulletin C 72, fetched: `UTC−TAI = −37 s` "from 2017 January 1, until further notice", and
  no leap second at end-2026 — unchanged for nine years. So a leap-second table's expiry is
  **years, not weeks**: six months' notice, and holding the last value stays exact until then.
- Real ΔT rebuilt from IERS `finals.all` (20 019 rows) plus that table: the model tracked reality to
  ±0.07 s until ~2005 and is +5.94 s off by 2026, +23.8 s by 2050. All of that is true; it simply
  does not imply what the first version said it implied.
- The consumer epoch's 64.184 s is exactly `TT − UTC` for 1999–2005, which is when it was chosen.
- GMST is unaffected: it takes UT, we feed UTC, residual DUT1 is +0.074 s today and bounded by
  ±0.9 s while leap seconds exist.

## Method note, for the next person

The golden file covers 1997 and 2020–2030. That is enough to *measure* accuracy and far too narrow
to *attribute* it: two hypotheses that differ only in their slope look identical over thirty years.
Any future claim about a systematic must be tested outside the goldens' span before it is believed.
The USNO API answers for any year, so there is no excuse.
