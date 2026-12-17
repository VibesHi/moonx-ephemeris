# Contributing

Rules for any change that adds or changes a figure, or a statement about what the library
computes, in code comments, tests or documentation.

## Where each kind of statement goes

- [docs/conventions.md](docs/conventions.md): definitions and conventions, the library's contract.
  A change that breaks a statement there is a breaking change, even if every test passes.
- [docs/accuracy.md](docs/accuracy.md): every measured figure, with its era and method.
  conventions.md cites it rather than copying it. A page that repeats a figure (README.md,
  sources.md) must match it, so a re-run measurement is updated there too.
- [docs/sources.md](docs/sources.md): where each result's data and formulas come from.

## Accuracy claims

1. **Measure, or cite a source you read while writing.** Nothing, a figure or a statement about a
   source, rests on memory.
2. **State the era and the comparison method.** A figure without them is not a claim. Event times
   against USNO are either RAW (our instant minus the published, minute-rounded instant) or ROUNDED
   (ours rounded to the minute first, which is what "minute-exact" counts). The two differ by
   design. This applies to every event-time comparison, rise and set included.
3. **Test an attribution outside the goldens' span before you make it.** The goldens cover 1997 and
   2020–2030: enough to measure accuracy, too narrow to find its cause, because causes that differ
   only in their trend look the same over thirty years. The USNO API answers for any year.
4. **Only a published authority, or a measurement made here, is evidence.** Another program's
   output is not: not a fork of this engine, another library or an app. Other software may bound
   our own transforms and approximations against the same model (the test suite compiles
   astronomy-engine for that, and uses Swiss Ephemeris for the house math). It never supports a
   claim of agreement with an authority or with the real sky.
