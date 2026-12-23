# Shared source lists for shell scripts, CI jobs and generator builds, and two functions to build and
# run the suite in parallel. CMake uses its own recursive globs to group the same library sources by
# module.
#
# Usage:  . "$(dirname "$0")/sources.sh"      -> $MDC_SRCS, $MDC_TESTS, mdc_compile, mdc_run_suite
# From the workflow (repo root):  . tests/sources.sh

# MDC_CORE_SRCS, MDC_ASTRO_SRCS and MDC_PLANETS_SRCS each list one module's sources.
# MDC_SRCS combines all three lists for the full library.
# See docs/architecture.md for module dependencies.
MDC_CORE_SRCS="src/core.cpp src/mdc.cpp src/sun/sunpos.cpp src/moon/moonpos.cpp \
      src/math/utils.cpp src/math/transform.cpp \
      src/math/deltat.cpp src/math/nutation.cpp src/math/frames.cpp \
      src/moon/lunar_series.cpp src/sun/solar_series.cpp src/math/nutation2000b.cpp"
MDC_ASTRO_SRCS="src/astro/mdc_astro.cpp src/astro/sidereal.cpp src/astro/chart.cpp \
      src/astro/ayanamsa.cpp src/astro/lunar_node.cpp src/astro/aspects.cpp \
      src/astro/eclipses.cpp src/astro/constellations.cpp src/astro/constellation_data.cpp"
MDC_PLANETS_SRCS="src/planets/mdc_planets.cpp src/planets/ephemeris.cpp src/planets/apparent.cpp \
      src/planets/stations.cpp src/planets/planet_data.cpp src/planets/chiron_data.cpp src/planets/asteroid_data.cpp"
MDC_SRCS="$MDC_CORE_SRCS $MDC_ASTRO_SRCS $MDC_PLANETS_SRCS"

# The Catch2 suite. tests/gen_characterization.cpp is deliberately absent: it is a standalone
# generator with its own main(), built only by regen_characterization.sh.
MDC_TESTS="tests/utils_tests.cpp tests/transform_tests.cpp tests/position_tests.cpp \
       tests/phase_tests.cpp tests/moon_apsis_tests.cpp tests/newmoon_tests.cpp tests/riseset_tests.cpp \
       tests/moonday_zodiac_tests.cpp tests/characterization_tests.cpp \
       tests/api_tests.cpp tests/oracle_tests.cpp tests/astro_tests.cpp tests/astro_chart_tests.cpp \
       tests/astro_points_tests.cpp tests/astro_crossings_tests.cpp \
       tests/astro_aspects_tests.cpp tests/astro_eclipses_tests.cpp tests/sun_jpl_tests.cpp \
       tests/moon_jpl_tests.cpp tests/planets_tests.cpp tests/planet_longitude_tests.cpp \
       tests/astro_constellations_tests.cpp"

# How many programs run at once in the functions below. Set JOBS to use fewer processors.
JOBS=${JOBS:-$(getconf _NPROCESSORS_ONLN)}

# Compile the sources named on stdin, one a line, into objects in FOLDER. Fails if any of them fails.
# Usage:  printf '%s\n' $MDC_SRCS | mdc_compile FOLDER compiler flags...
mdc_compile() {
    local folder=$1
    shift
    # shellcheck disable=SC2016 # the inner shell expands these
    xargs -P "$JOBS" -I{} sh -c 'source=$1 object=$2/$(echo "$1" | tr / _).o; shift 2; exec "$@" -c "$source" -o "$object"' \
        _ {} "$folder" "$@"
}

# Run the whole suite in up to eight parts at once and print their output in order. Catch2 divides the
# cases between the parts. Fails if any part fails.
# Usage:  mdc_run_suite FOLDER command...
mdc_run_suite() {
    local folder=$1 parts=$((JOBS < 8 ? JOBS : 8)) status=0 i pids
    shift
    pids=()
    for ((i = 0; i < parts; i++)); do
        "$@" --colour-mode none --shard-count "$parts" --shard-index "$i" > "$folder/part$i.txt" 2>&1 &
        pids+=($!)
    done
    for ((i = 0; i < parts; i++)); do
        wait "${pids[$i]}" || status=1
        cat "$folder/part$i.txt"
    done
    if [ "$status" -eq 0 ]; then
        cat "$folder"/part[0-7].txt | awk -v parts="$parts" '/^All tests passed/ {
            for (i = 2; i <= NF; i++) if ($i == "test") cases += $(i - 1); n++
        } END { printf "All %d test cases passed, in %d parts\n", cases, n; exit n != parts }' || status=1
    else
        echo "The suite FAILED"
    fi
    return $status
}
