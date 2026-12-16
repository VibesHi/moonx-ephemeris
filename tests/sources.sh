# THE source list. Sourced by every build path — the test/coverage/tidy/exports/tsan/regen scripts
# and the CI workflow — so that adding or removing a translation unit is a ONE-LINE change here.
#
# WHY THIS FILE EXISTS. The list used to be duplicated in seven places, each carrying a comment
# telling the next person to keep it in step by hand. It drifted twice, and both times the drift was
# invisible locally and only surfaced in CI:
#   2026-09-02  vendoring astronomy-engine broke the ASan/UBSan job, which was red on origin before
#               anyone noticed, because it was the seventh copy.
#   2026-09-03  removing v1 broke the same job again — the copy still named src/mcapi.cpp,
#               src/mcobject.cpp and tests/api_tests.cpp after they were deleted.
# A hand-synchronised list across seven files is not a convention, it is a defect with a comment
# attached. There is one copy now.
#
# Usage:  . "$(dirname "$0")/sources.sh"      -> $MDC_SRCS, $MDC_TESTS
# From the workflow (repo root):  . tests/sources.sh

# The shipped library: every translation unit under src/, and nothing else. No vendored code —
# the ephemeris (math/deltat, math/nutation, math/frames, moon/lunar_series, sun/solar_series) is
# this repo's own transcription, under astronomy-engine's notice in LICENSE, and astronomy-engine
# itself survives only as a test-only oracle.
#
# Since 3.2.0 the library has modules (_analysis/16 section 11). Each list below is one module; a
# client links the modules it needs, and the CORE never depends on another module (check_exports.sh
# builds it alone to prove it). MDC_SRCS is EVERY shipping source, so every gate covers every module.
MDC_CORE_SRCS="src/core.cpp src/mdc.cpp src/sun/sunpos.cpp src/moon/moonpos.cpp \
      src/math/utils.cpp src/math/transform.cpp \
      src/math/deltat.cpp src/math/nutation.cpp src/math/frames.cpp \
      src/moon/lunar_series.cpp src/sun/solar_series.cpp src/math/nutation2000b.cpp"
MDC_ASTRO_SRCS="src/astro/mdc_astro.cpp src/astro/sidereal.cpp src/astro/chart.cpp \
      src/astro/ayanamsa.cpp src/astro/lunar_node.cpp src/astro/aspects.cpp \
      src/astro/eclipses.cpp src/astro/constellations.cpp src/astro/constellation_data.cpp"
MDC_PLANETS_SRCS="src/planets/mdc_planets.cpp src/planets/ephemeris.cpp src/planets/apparent.cpp \
      src/planets/stations.cpp src/planets/planet_data.cpp src/planets/chiron_data.cpp"
MDC_SRCS="$MDC_CORE_SRCS $MDC_ASTRO_SRCS $MDC_PLANETS_SRCS"

# The Catch2 suite. tests/gen_characterization.cpp is deliberately absent: it is a standalone
# generator with its own main(), built only by regen_characterization.sh.
MDC_TESTS="tests/utils_tests.cpp tests/transform_tests.cpp tests/position_tests.cpp \
       tests/phase_tests.cpp tests/newmoon_tests.cpp tests/riseset_tests.cpp \
       tests/moonday_zodiac_tests.cpp tests/characterization_tests.cpp \
       tests/v2_tests.cpp tests/oracle_tests.cpp tests/astro_tests.cpp tests/astro_chart_tests.cpp \
       tests/astro_points_tests.cpp tests/astro_crossings_tests.cpp \
       tests/astro_aspects_tests.cpp tests/astro_eclipses_tests.cpp tests/sun_jpl_tests.cpp \
       tests/moon_jpl_tests.cpp tests/planets_tests.cpp tests/astro_constellations_tests.cpp"
