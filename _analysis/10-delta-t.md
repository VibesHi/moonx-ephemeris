# ΔT: the exact value makes us *less* accurate — design note (checkpoint: review before coding)

Written 2026-09-03. **Nothing implemented.** This note was opened to specify "embed a measured ΔT
table"; the measurement that was supposed to justify it refuted it instead, and found something
more important. That result is the note.

## What we need, and what the engine gives us

Positions are functions of **TT**. Our public time argument is **UTC**-based. The conversion is
`TT − UTC = 32.184 s + (TAI − UTC)`, and `TAI − UTC` is an integer count of leap seconds — **not a
model, a published fact**. The vendored ephemeris instead uses `ΔT = TT − UT1` from the
Espenak/Meeus polynomial, which is (a) a model, and (b) strictly the wrong quantity for a UTC input,
differing from it by DUT1.

Measured, live, 2026-09-03:

| source | value for 2026 |
|---|---|
| IERS Bulletin C 72 (fetched) | `UTC−TAI = −37 s` **"from 2017 January 1, until further notice"**; no leap second at end-2026 |
| ⇒ exact `TT − UTC` | **69.184 s**, unchanged for nine years |
| Espenak/Meeus, as the engine computes it | **75.052 s** |
| error | **+5.868 s**, and growing (+8.4 s by 2030, +23.8 s by 2050) |

Against real ΔT reconstructed from IERS `finals.all` (20 019 rows) plus the leap-second table, the
polynomial tracked reality to ±0.07 s until about 2005 and has diverged monotonically since — the
Earth stopped slowing as the model assumes:

| year | ΔT (IERS) | E/M model | model error |
|---|---|---|---|
| 1995 | 60.785 | 60.764 | −0.021 |
| 2005 | 64.688 | 64.711 | +0.023 |
| 2015 | 67.644 | 68.992 | +1.348 |
| 2020 | 69.361 | 71.578 | +2.217 |
| 2026 | 69.110 | 75.051 | **+5.941** |

So the model is measurably wrong, the correct value is exactly knowable, and the fix costs 336 bytes
(a 28-entry leap-second table, 1972–2017). Everything says do it.

## The measurement that says don't

Phase instants vs the 545 USNO goldens (2020–2030), identical apparent-elongation Newton, only the
ΔT source changed:

| ΔT source | RAW mean | RMS | minute-exact |
|---|---|---|---|
| Espenak/Meeus (what ships) | **+4.51 s** | 0.2944 min | **93.4 %** |
| exact `TT − UTC` (leap table) | **+10.13 s** | 0.3348 min | **83.7 %** |

**Making the time scale correct makes the published agreement worse by ten points.**

The arithmetic explains it. Our reported instants currently sit +4.51 s late. The ΔT model
overstates TT by 5.87 s, which — by the sign of the composition — pushes reported events *earlier*
by about that much. Remove the error and the events move later by the same amount, landing at
+10.13 s. Therefore, underneath the ΔT error, our chain carries a **≈ +10 s late systematic** that
the wrong ΔT has been partially cancelling.

In elongation terms +10.13 s is 10.13 s × 12.19°/day = **5.1 arcseconds**. That is comfortably
inside the ephemeris' own stated design bound of ±1 arcminute, so it is not a defect in the port or
in our code — it is the truncated VSOP87 + truncated nutation + ILE series doing what it says on the
tin. We have simply been reading a number that flattered us.

**This is the single most important thing in this note: part of our headline 92.8 % / 93.4 %
minute-exact score is two errors cancelling.** Nothing previously written in this repository said
so, because nobody had varied ΔT independently.

## What follows

The naive change — swap in the exact ΔT, keep everything else — is now clearly wrong: it trades a
lucky cancellation for a worse published number, with no gain a user can see. The real options are:

| # | option | effect | cost |
|---|---|---|---|
| A | keep the E/M model, **document the cancellation honestly** | no change; the docs stop over-claiming | small; a docs edit and a register row |
| B | exact ΔT **and** attack the ≈5″ elongation systematic | physically right *and* accurate — the only option that is both | large: needs a better ephemeris or a measured correction, and JPL Horizons to attribute the 5″ between Moon and Sun |
| C | exact ΔT alone | physically right, published agreement 10 points worse | small, and I do not recommend it |
| D | make ΔT caller-supplied (the ERFA/SOFA pattern), defaulting to today's behaviour | lets a caller choose physical correctness; default unchanged | moderate; a v2 surface addition, its own note |

**Recommendation: A now, B as a future phase, and B is blocked on the JPL Horizons run that
acceptance criterion 2 has been waiting for since the accuracy phase.** That run is no longer a
box-ticking exercise: it is the measurement that would tell us whether the ≈5″ sits in the Moon, in
the Sun, or in both — and therefore whether B is a small correction or a new ephemeris.

Option C is what this note was opened to specify. The measurement killed it. Recording that is the
point of measuring first.

## Ancillary findings, worth keeping

- The consumer epoch constant is explained: `TT − UTC` was exactly **64.184 s** from 1999 to 2005,
  which is the offset baked into 2000-01-01T11:58:56Z. It was correct when chosen and has been
  stale by one leap second per step since — 69.184 s today.
- A leap-second table's **expiry is years, not weeks**: IERS pre-announces changes six months ahead
  in Bulletin C, and there has been no change in nine years. Holding the last value stays exact
  until the next announcement. Whatever we do about ΔT, "the data goes stale fast" is not a reason
  against it.
- GMST is unaffected either way. It takes UT, and we feed it UTC; the residual is DUT1, currently
  +0.074 s and bounded by ±0.9 s while leap seconds exist. That approximation is already documented.
