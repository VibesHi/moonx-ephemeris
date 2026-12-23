#!/bin/bash
# Run one group of accuracy sweeps and print its tables in the form docs/accuracy.md uses.
# Usage:  tools/accuracy/run.sh DATA OUT GROUP
#   DATA   the verified input directory (fetch.py)
#   OUT    the build directory (build.sh); raw outputs go to OUT/GROUP/
#   GROUP  reference, houses, eclipses, almanacs (after reference, whose outputs it reads) or
#          tests (after eclipses): the reference values that tests/ pins inline
# Independent sweeps run in parallel. Each sweep's wall time is written to OUT/GROUP/times.txt.
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
DATA=$(cd "${1:?usage: run.sh DATA OUT GROUP}" && pwd)
OUT=$(cd "${2:?usage: run.sh DATA OUT GROUP}" && pwd)
GROUP=${3:?usage: run.sh DATA OUT GROUP}
python3 -I -B "$HERE/fetch.py" --verify "$DATA" "$GROUP"
R=$OUT/$GROUP
mkdir -p "$R"
: > "$R/times.txt"
# Invalidate the previous run before replacing any of its results. A failed
# or interrupted sweep must never certify old data against a fresh build.
: > "$R/sources.tsv"
if [ ! -s "$OUT/sources.tsv" ]; then
    echo "run.sh: incomplete build, run build.sh first" >&2
    exit 1
fi
sources=$(cat "$OUT/sources.tsv")
test -n "$sources"
same_build() { # group: fail unless that group's outputs come from this build
    if [ "$(cat "$OUT/$1/sources.tsv")" != "$sources" ]; then
        echo "run.sh: $GROUP reads the $1 group's outputs, which come from an older build; run $1 first" >&2
        exit 1
    fi
}
DE=$DATA/de441_rec125225_182977.bin
CHIRON=$DATA/horizons/chiron.txt
B=$OUT/bin
export PYTHONDONTWRITEBYTECODE=1
PYTHON=${PYTHON:-python3}  # the IAE step needs PyMuPDF; set PYTHON to an interpreter that has it

sweep() { # name command...: run one sweep, its stderr in R/name.log, and record its wall time
    local name=$1 start=$SECONDS
    shift
    if ! "$@" 2> "$R/$name.log"; then
        echo "run.sh: sweep $name failed; see $R/$name.log" >&2
        return 1
    fi
    echo "$name $((SECONDS - start)) s" >> "$R/times.txt"
}
PIDS=()
later() { "$@" & PIDS+=($!); }  # start in the background
finish() { # wait for every background job; fail if any failed
    local pid status=0
    for pid in "${PIDS[@]}"; do wait "$pid" || status=1; done
    PIDS=()
    return $status
}

# Chains of dependent sweeps.
octants() {
    sweep octant-roots "$B/octant_roots" "$DE" > "$R/roots.txt"
    sweep new-moons "$B/new_moons" "$R" roots > "$R/n.stats"
    sweep definitions "$B/definitions" "$R/roots.txt" > "$R/definitions.txt"
}
site45() {
    sweep daily-grid "$B/daily_grid" "$DE" > "$R/daily_grid.bin"
    sweep continuous-events "$B/continuous_events" "$DE" "$R/daily_grid.bin" "$R" > "$R/events.txt"
    sweep site-45n "$B/site_45n" "$R" > "$R/site_45n.txt"
}
planets() {
    sweep rates "$B/rates" "$DE" "$CHIRON" "$R/brackets" > "$R/rates.txt"
    sweep stations "$B/stations" "$DE" "$CHIRON" "$R/brackets" "$R/turns" > "$R/stations.txt"
    sweep ingresses "$B/ingresses" "$DE" "$CHIRON" "$R/turns" > "$R/ingresses.txt"
    sweep planet-longitudes "$B/planet_longitudes" "$DE" "$CHIRON" "$DATA/asteroids" "$R/turns" \
        > "$R/planet_longitudes.txt"
}

case $GROUP in
reference)
    later sweep calendar "$B/calendar" "$DATA/helpers" "$DE" > "$R/calendar.txt"
    later sweep phase-angle "$B/phase_angle" "$DE" "$DATA/helpers" > "$R/phase_angle.txt"
    later sweep positions "$B/positions" "$DE" 4 > "$R/positions.txt"
    later sweep chiron "$B/chiron" "$DE" "$CHIRON" > "$R/chiron.txt"
    later sweep ranges "$B/ranges" > "$R/ranges.txt"
    later sweep sky-daily "$B/local_sky" "$DE" daily > "$R/r.stats"
    later sweep sky-horizons "$B/local_sky" "$DE" "$DATA/horizons/sky" > "$R/h.stats"
    for i in 0 1 2 3 4 5 6 7 8 9; do
        later sweep crossings$i "$B/crossings" "$DE" $((5 * i - 40)) $((5 * i - 35)) > "$R/walk$i.txt"
    done
    later octants
    later sweep sidereal "$B/sidereal_signs" "$DE" > "$R/sidereal.txt"
    later sweep sign-intervals "$B/sign_intervals" "$DE" "$OUT/cds" > "$R/sign-intervals.txt"
    later sweep local-events env TMPDIR="$R" "$B/local_events" "$DE" > "$R/local.txt"
    later sweep stress python3 -I -B "$HERE/lunar_day_stress.py" "$DE" "$OUT" > "$R/stress.txt"
    later site45
    later planets
    later sweep nodes "$B/nodes" "$DE" > "$R/nodes.txt"
    later sweep apogee "$B/apogee" "$DE" > "$R/apogee.txt"
    later sweep asteroids "$B/asteroids" "$DATA/asteroids" > "$R/asteroids.txt"
    later sweep moon-sun-angle "$B/moon_sun_angle" "$DE" > "$R/moon_sun_angle.txt"
    later sweep moon-apsides "$B/moon_apsides" "$DE" > "$R/moon_apsides.txt"
    later sweep moon-aspects "$B/moon_aspects" > "$R/moon_aspects.txt"
    later sweep void-intervals "$B/moon_aspects" "$DE" "$OUT/cds" > "$R/void.txt"
    later sweep annual-offsets "$B/annual_offsets" > "$R/annual_offsets.txt"
    later sweep frame "$B/frame" "$DE" "$CHIRON" "$OUT/cds" > "$R/frame.txt"
    later sweep clocks "$B/clocks" > "$R/sofa.dat"
    later sweep seasons sh -c 'echo "-126230400000 0" | "$1" seasons "$2"' - "$B/clocks" "$DE" > "$R/seasons.dat"
    finish
    ;;
houses)
    sweep houses python3 -I -B "$HERE/houses.py" "$OUT" > "$R/houses.txt"
    sweep partition "$B/houses" partition > "$R/partition.txt"
    ;;
eclipses)
    later sweep census "$B/eclipse_census" "$DE" > "$R/census.txt"
    later sweep api "$B/eclipses_api" > "$R/api.txt"
    later sweep solar python3 -I -B "$HERE/solar.py" "$DATA/eclipses/local" "$B/eclipses_api" > "$R/solar.txt"
    later sweep edges "$B/solar_edges" > "$R/edges.txt"
    finish
    sweep compare python3 -I -B "$HERE/eclipses.py" "$DATA" "$R" > "$R/eclipses.txt"
    ;;
almanacs)
    for f in walk0.txt walk9.txt roots.txt seasons.dat moon_apsides.txt; do
        if [ ! -f "$OUT/reference/$f" ]; then
            echo "run.sh: almanacs needs the reference group's outputs; run that group first" >&2
            exit 1
        fi
    done
    same_build reference
    cp "$OUT/reference/roots.txt" "$R/roots.txt"
    phases() {
        sweep lists python3 -I -B "$HERE/lists.py" "$DATA" "$R"
        sweep nasa "$B/new_moons" "$R" roots NASA > "$R/n.stats"
        sweep imcce "$B/new_moons" "$R" IMCCE > "$R/i.stats"
    }
    relative() {
        sweep relative "$B/relative" > "$R/relative.txt"
        awk '{printf "%d %d %d %d %.12f\n", NR, $2, ($3 >= 4 ? 0 : $3), ($3 == 4), $4 + 64}' "$R/relative.txt" |
            sweep relative-de "$B/crossings" "$DE" > "$R/relative-de.txt"
    }
    stations() {
        sweep stations-in python3 -I -B "$HERE/naoj.py" stations "$DATA" > "$R/stations.in"
        sweep stations "$B/right_ascension" "$DE" < "$R/stations.in" > "$R/ra.txt"
    }
    naoj_events() {
        sweep years python3 -I -B "$HERE/naoj.py" years > "$R/years.txt"
        sweep naoj-events "$B/naoj_events" < "$R/years.txt" > "$R/ours.txt"
    }
    later sweep usno python3 -I -B "$HERE/usno.py" "$DATA" "$B/usno.so" "$R/usno.csv" > "$R/usno.txt"
    later sweep twilight "$B/twilight" > "$R/twilight.txt"
    later sweep daynames python3 -I -B "$HERE/daynames.py" "$DATA" "$B/usno.so" > "$R/daynames.txt"
    later sweep iae "$PYTHON" -I -B "$HERE/iae.py" "$DATA" > "$R/iae.tsv"
    later phases
    later relative
    later stations
    later naoj_events
    finish
    sweep publications python3 -I -B "$HERE/almanacs.py" "$DATA" "$OUT" > "$R/almanacs.txt"
    ;;
tests)
    if [ ! -f "$OUT/eclipses/census.txt" ]; then
        echo "run.sh: tests needs the eclipses group's outputs; run that group first" >&2
        exit 1
    fi
    same_build eclipses
    sweep eclipse-cases python3 -I -B "$HERE/eclipses.py" "$DATA" "$OUT/eclipses" --test-cases > "$R/eclipses.txt"
    sweep lunar-day "$B/lunar_day_case" "$DE" > "$R/lunar_day.txt"
    sweep constellations "$B/constellation_starts" "$OUT/cds/bound_20.dat" > "$R/constellations.txt"
    ;;
*)
    echo "run.sh: unknown group $GROUP" >&2
    exit 1
    ;;
esac
python3 -I -B "$HERE/tables.py" "$GROUP" "$R"
if [ "$(cat "$OUT/sources.tsv")" != "$sources" ]; then
    echo "run.sh: build changed during $GROUP, run the group again" >&2
    exit 1
fi
# Publish the captured build, even if a new build starts after the check.
pending=$(mktemp "$R/sources.XXXXXX") || exit 1
printf '%s\n' "$sources" > "$pending"
mv "$pending" "$R/sources.tsv"
