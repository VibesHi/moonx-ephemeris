# Vendored: Catch2 v3.16.0 (amalgamated)

The test suite builds Catch2 from two vendored files, so it needs no separate Catch2 installation.
The `.cpp` provides `main()` — the suite defines no main of its own.

- Source: [Catch2 v3.16.0](https://github.com/catchorg/Catch2/tree/v3.16.0/extras), files
  `extras/catch_amalgamated.hpp` and `extras/catch_amalgamated.cpp`. Neither file has local patches.
- License: Boost Software License 1.0 (header of both files).
- To upgrade, replace both files with their counterparts from the same newer tag. Update the
  version, source link and SHA-256 checksums, then run `tests/run_tests.sh`.

## SHA-256 checksums

```text
d4cc143ea76ae212204363922d8adf376d66a1fda5a33ac73f93a7d1c119f4e0  catch_amalgamated.hpp
1fe7f10334e0ae5494419cfa84c270f15235eada0fc02bdb493d1def537601f3  catch_amalgamated.cpp
```
