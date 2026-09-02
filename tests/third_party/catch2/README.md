# Vendored: Catch2 v3.16.0 (amalgamated)

- Source: https://github.com/catchorg/Catch2, tag `v3.16.0` (released 2026-08-25), files
  `extras/catch_amalgamated.hpp` + `extras/catch_amalgamated.cpp`, downloaded 2026-09-02.
- License: Boost Software License 1.0 (header of both files).
- The `.cpp` provides `main()` — the suite defines no main of its own.
- Do not edit these files. To upgrade: replace both with the same-named files from a newer tag,
  update this note, re-run `tests/run_tests.sh`.
- Chosen over GoogleTest/doctest after a maintenance/usage review on 2026-09-02: #2 community
  usage (JetBrains C++ surveys), monthly releases through Aug 2026, and the official two-file
  amalgamated distribution fits this repo's zero-dependency, vendor-everything model.
